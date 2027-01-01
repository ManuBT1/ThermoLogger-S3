#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <DHT.h>
#include <SD_MMC.h>
#include <Wire.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <RTClib.h>
#include <Adafruit_SHT31.h>
#include <Adafruit_NeoPixel.h>
#include <PubSubClient.h>
#include <esp_sntp.h>
#include <esp_system.h>
#include <esp_ota_ops.h>
#include <esp_partition.h>
#include <esp_task_wdt.h>
#include <esp_timer.h>
#include <sys/time.h>
#include <vector>
#include <deque>
#include <atomic>
#include <algorithm>
#include "board_pins.h"
#include "storage.h"
#include "config.h"
#include "calibration_csv.h"
#include "thermal.h"
#include "web_ui.h"

constexpr char VERSION[]="1.8.4";
namespace net183 {bool recoverSnapshot();}
bool networkPaused();
float onlineValue(int index);
uint32_t onlineEpoch(int index);
void joinOnline(uint32_t t,float& air,float& water);
constexpr char TZ[]="CET-1CEST,M3.5.0,M10.5.0/3";
constexpr time_t VALID_EPOCH=1704067200; // 2024-01-01
constexpr time_t MAX_EPOCH=2145916799; // 2037; Arduino 2.x time_t compatibility
constexpr unsigned QUEUE_LIMIT=144;
SemaphoreHandle_t stateMu,sdMu;
struct Lock{SemaphoreHandle_t m;Lock(SemaphoreHandle_t a):m(a){xSemaphoreTake(m,portMAX_DELAY);}~Lock(){xSemaphoreGive(m);}Lock(const Lock&)=delete;};
Config cfg;
Preferences prefs;
std::atomic<bool> mqttOnline{false};
String brokerHost; WebServer web(80); WiFiClient net; PubSubClient mqtt(net);
OneWire owW(PIN_WATER),owA(PIN_AIR); DallasTemperature dsW(&owW),dsA(&owA);
RTC_DS3231 rtc; Adafruit_SHT31 sht; Adafruit_NeoPixel rgb(1,PIN_RGB,NEO_GRB+NEO_KHZ800);
struct State {float dhtRaw[4]={NAN,NAN,NAN,NAN};float channels[14]={};float w=NAN,a=NAN,rh=NAN;bool rtc=false,sd=false,sht=false;unsigned pending=0,lost=0,restarts=0;uint32_t lastSample=0;time_t lastSaved=0,lastWrite=0;double k=NAN,mae=NAN,trend6=NAN,trend24=NAN;unsigned modelN=0;bool alarms[5]={};bool forecastAlarm=false;String source="ungültig";String day;};
State st;
void rtcClockAdjusted();
Config getCfg(){Lock g(stateMu);return cfg;}
State getState(){Lock g(stateMu);return st;}
StorageManager storage;
StorageDiag sdDiag;
struct HardwareJobs {int sdPending=0;bool sdBusy=true,ledPending=false,ledBusy=false;unsigned sdId=0,ledId=0;String sdState="Startinitialisierung",ledState="Noch kein Test angefordert";} jobs;
StorageDiag sdDiagnostic(){Lock g(stateMu);return sdDiag;}
void storageChanged(const StorageDiag& value){Lock g(stateMu);sdDiag=value;st.sd=value.ready&&value.readWriteOK;}
fs::FS& storageFS(){return storage.fs();}
volatile bool ntpSynced=false; time_t requestedTime=0; bool restartRequested=false; uint32_t restartAt=0;
bool validTime(time_t t){return t>=VALID_EPOCH&&t<=MAX_EPOCH;}
void ntpCB(struct timeval*){ntpSynced=true;}
String dayKey(time_t t){struct tm tmv;localtime_r(&t,&tmv);char b[12];strftime(b,sizeof b,"%Y-%m-%d",&tmv);return b;}
bool dayValid(const String& d){if(d.length()!=10||d[4]!='-'||d[7]!='-')return false;for(int i=0;i<10;i++)if(i!=4&&i!=7&&!isDigit(d[i]))return false;return true;}
time_t dayStart(const String& d){if(!dayValid(d))return 0;struct tm t={};t.tm_year=d.substring(0,4).toInt()-1900;t.tm_mon=d.substring(5,7).toInt()-1;t.tm_mday=d.substring(8,10).toInt();t.tm_isdst=-1;time_t v=mktime(&t);return validTime(v)&&dayKey(v)==d?v:0;}
time_t nextDay(time_t t){struct tm a;localtime_r(&t,&a);a.tm_mday++;a.tm_hour=0;a.tm_min=0;a.tm_sec=0;a.tm_isdst=-1;return mktime(&a);}
String rawPath(const String& d){return "/data/"+d+".csv";}
String reportPath(const String& d){return "/reports/"+d+".json";}
String num(double v,int n=3){return isfinite(v)?String(v,n):String("");}
void jnum(JsonObject j,const char* key,double v){if(isfinite(v))j[key]=v;else j[key]=nullptr;}
struct LogEntry { uint32_t seq,seconds; char msg[88]; };
static LogEntry liveLog[64];
static uint32_t logSeq=0;
static bool logWatched=false;
static SemaphoreHandle_t logMutex=nullptr;
void logLine(const String& msg){
 if(!logMutex)return;
 Lock lock(logMutex);
 LogEntry& e=liveLog[logSeq%64];
 e.seconds=uint32_t(esp_timer_get_time()/1000000ULL);
 snprintf(e.msg,sizeof e.msg,"%s",msg.c_str());
 e.seq=++logSeq;
}
void event(const String& msg){
 logLine(msg);
 Serial.println(msg);if(!getState().sd)return;Lock g(sdMu);
 if(!getState().sd)return;
 File f=storageFS().open("/events.log",FILE_APPEND);
 String line=String((long)time(nullptr))+";"+msg+"\n";
 bool ok=f&&f.print(line)==line.length();if(f){f.flush();f.close();}
 if(!ok)storage.fail("Ereignisprotokoll nicht schreibbar");
}
String password(){char b[20];snprintf(b,sizeof b,"TL-%08lx%04lx",(unsigned long)esp_random(),(unsigned long)(esp_random()&0xffff));return b;}
bool configOK=false;
extern bool checking;
bool stagedConfig=false;
long savedWifiProof=-1;
// Empty NVS only. Never print generated or stored credentials to a log.
String setupSecret(const char* label,unsigned minimum,unsigned maximum){
 for(;;){
  Serial.println(label);
  String value;
  for(;;){
   if(!Serial.available()){delay(20);continue;}
   int ch=Serial.read();
   if(ch=='\r')continue;
   if(ch=='\n')break;
   if(ch>0&&value.length()<=maximum)value+=char(ch);
  }
  if(value.length()>=minimum&&value.length()<=maximum)return value;
 }
}
void loadConfig(){if(!prefs.begin("thermologger",false)||!net183::recoverSnapshot())return;cfg.apPass=password();cfg.adminPass=password();String raw=prefs.getString("config","");if(!raw.length()&&prefs.isKey("config"))return;if(raw.length()){DynamicJsonDocument d(8192);Config c=cfg;if(!deserializeJson(d,raw)&&d["apPass"].is<String>()&&d["adminPass"].is<String>()&&updateConfig(d.as<JsonObjectConst>(),c)){cfg=c;savedWifiProof=d["wifiProof"]|-1L;}else return;}
 if(raw.isEmpty()){
  cfg.apPass=setupSecret("USB: AP-Passwort setzen (8-63 Bytes, LF)",8,63);
  cfg.adminPass=setupSecret("USB: Admin-Passwort setzen (10-64 Bytes, LF)",10,64);
 }
 DynamicJsonDocument d(8192);configJson(d.to<JsonObject>(),cfg,true);String out;serializeJson(d,out);if(raw.isEmpty()){size_t saved=prefs.putString("config",out);if(!saved)return;}configOK=true;st.restarts=prefs.getUInt("boots",0)+1;prefs.putUInt("boots",st.restarts);}
// Pending calibration records are committed atomically with configuration.
bool saveConfig(const Config& c,int number=0,String from="",String to="",long wifiProof=-1){
 if(checking)return false; // Preserve all persistent settings during probation, including older firmware fallback.
 DynamicJsonDocument d(8192), previous(8192);
 String raw=prefs.getString(stagedConfig?"otaStage":"config","");
 if(!configOK||deserializeJson(previous,raw))return false;
 configJson(d.to<JsonObject>(),c,true);
 if(wifiProof<0)wifiProof=previous["wifiProof"]|-1L;
 if(wifiProof>=0)d["wifiProof"]=wifiProof;
 JsonArray pending=d.createNestedArray("calPending");
 for(JsonVariantConst v:previous["calPending"].as<JsonArrayConst>())pending.add(v);
 Config before=getCfg();
 unsigned long seq=previous["calSeq"]|0UL;
 bool ok=true;time_t stamp=time(nullptr);
 auto record=[&](const String& channel,float from,float to){
  if(from==to)return;
  if(!validTime(stamp)||seq==ULONG_MAX){ok=false;return;}
  auto line=calibration::change((long)stamp,++seq,channel.c_str(),from,to);
  String copy(line.c_str());
  if(!line.size()||copy.length()!=line.size()||!pending.add(copy))ok=false;
 };
 record("water",before.offW,c.offW);record("air",before.offA,c.offA);
 record("humidity_pct",before.offH,c.offH);
 record("dht_in_c",before.offInT,c.offInT);record("dht_in_rh",before.offInH,c.offInH);
 record("dht_out_c",before.offOutT,c.offOutT);record("dht_out_rh",before.offOutH,c.offOutH);
 for(int i=0;i<6;i++)record("ds"+String(i+1),before.extra[i].offset,c.extra[i].offset);
 if(number){
  if(!validTime(stamp)||seq==ULONG_MAX)return false;
  char row[100];
  int n=snprintf(row,sizeof row,"R%ld;%lu;%d;%s;%s\n",(long)stamp,++seq,number,from.c_str(),to.c_str());
  if(n<=0||n>=int(sizeof row)||!pending.add(String(row)))return false;
 }
 d["calSeq"]=seq;
 String out;serializeJson(d,out);
 if(!ok||d.overflowed()||out.length()!=measureJson(d)||out.length()>3999)return false;
 // Keep the known-good config readable even by an older bootloader fallback.
 // Defer calibration edits: their sequence numbers must not be replayed.
 if(checking){
  if(seq!=(previous["calSeq"]|0UL)||!prefs.putString("otaStage",out)||prefs.getString("otaStage","")!=out)return false;
  stagedConfig=true;
 }else if(!prefs.putString("config",out)||prefs.getString("config","")!=out)return false;
 Lock g(stateMu);cfg=c;return true;
}
// Only the web loop accesses the persistent queue; SD operations use sdMu.
void flushCalibration(){
 if(checking||!configOK||!getState().sd)return;
 DynamicJsonDocument d(8192);
 if(deserializeJson(d,prefs.getString("config","")))return;
 JsonArray pending=d["calPending"].as<JsonArray>();
 if(pending.isNull()||!pending.size())return;
 String line=pending[0].as<String>();
 if(!line.length())return;
 {
  Lock g(sdMu);
  if(!getState().sd)return;
  if(line[0]=='R'){
   if(!calibration::append(storageFS(),"/replacements.csv",line.c_str()+1,"epoch_utc;sequence;channel;old_rom;new_rom\n"))return;
  }else if(!calibration::append(storageFS(),"/calibration-history.csv",line.c_str()))return;
 }
 pending.remove(0);
 String out;serializeJson(d,out);
 if(!d.overflowed()&&out.length()==measureJson(d)&&out.length()<=3999)
  prefs.putString("config",out);
}
struct Acc {double sum=0;float lo=NAN,hi=NAN;unsigned n=0;void add(float v){if(!isfinite(v))return;sum+=v;n++;lo=isfinite(lo)?std::min(lo,v):v;hi=isfinite(hi)?std::max(hi,v):v;}float mean()const{return n?sum/n:NAN;}};
struct Row {float raw[10]={};float offsets[10]={};bool calibration=false;float channels[14]={};bool extras=false;time_t t=0;int minutes=10;float w=NAN,a=NAN,wlo=NAN,whi=NAN,alo=NAN,ahi=NAN,rh=NAN,dew=NAN,volume=0;unsigned nw=0,na=0,nh=0,expected=0;};
const char HEADER[]="epoch_utc;interval_min;water_c;air_c;water_min_c;water_max_c;air_min_c;air_max_c;rh_pct;dew_c;water_n;air_n;rh_n;expected_n;volume_m3";
String encode(const Row& r){return String((long)r.t)+";"+r.minutes+";"+num(r.w)+";"+num(r.a)+";"+num(r.wlo)+";"+num(r.whi)+";"+num(r.alo)+";"+num(r.ahi)+";"+num(r.rh)+";"+num(r.dew)+";"+r.nw+";"+r.na+";"+r.nh+";"+r.expected+";"+num(r.volume)+"\n";}
bool decode(String s,Row& r){s.trim();String f[15];int p=0;for(int i=0;i<15;i++){int q=s.indexOf(';',p);if(i<14&&q<0)return false;if(i==14&&q>=0)return false;f[i]=q<0?s.substring(p):s.substring(p,q);p=q+1;}r.t=f[0].toInt();r.minutes=f[1].toInt();if(!validTime(r.t)||r.minutes<=0||r.minutes>60||!f[14].length())return false;auto parseFloatField=[&](int i)->float{if(!f[i].length())return NAN;char* end;float v=strtof(f[i].c_str(),&end);return *end?NAN:v;};r.w=parseFloatField(2);r.a=parseFloatField(3);r.wlo=parseFloatField(4);r.whi=parseFloatField(5);r.alo=parseFloatField(6);r.ahi=parseFloatField(7);r.rh=parseFloatField(8);r.dew=parseFloatField(9);r.nw=f[10].toInt();r.na=f[11].toInt();r.nh=f[12].toInt();r.expected=f[13].toInt();r.volume=parseFloatField(14);return r.expected>0&&r.expected<=3600&&isfinite(r.volume);}
// All SD access is serialized. File scans are bounded to one calendar day.
template<class F> void scanDay(const String& d,F cb){Lock g(sdMu);File f=storageFS().open(rawPath(d),FILE_READ);if(!f)return;time_t last=0;while(f.available()){Row r;if(decode(f.readStringUntil('\n'),r)&&r.t>last&&dayKey(r.t-1)==d){last=r.t;cb(r);}}f.close();}
String cachedDay;time_t cachedLast=0;
bool mountSD(){
 Config c=getCfg();Lock g(sdMu);cachedDay="";cachedLast=0;
 return storage.begin({c.sdMode,c.sdProfile,c.sdMHz,c.spiClk,c.spiMiso,c.spiMosi,c.spiCs});
}
#include "channel_storage.h"
#include "archive_runtime.h"
bool appendRow(const Row& r){String d=dayKey(r.t-1),path=rawPath(d);Lock g(sdMu);if(cachedDay!=d){cachedDay=d;cachedLast=0;File old=storageFS().open(path,FILE_READ);if(old){while(old.available()){Row z;if(decode(old.readStringUntil('\n'),z)&&z.t>cachedLast)cachedLast=z.t;}old.close();}}if(r.t<=cachedLast)return r.t!=cachedLast||(appendExtra(d,r)&&appendCalibration(d,r));File f=storageFS().open(path,FILE_APPEND);if(!f)return false;bool ok=true;if(f.size()==0){String h=String(HEADER)+"\n";ok=f.print(h)==h.length();}else { // isolate an incomplete last line after power failure
 File check=storageFS().open(path,FILE_READ);if(check&&check.size()&&check.seek(check.size()-1)&&check.read()!='\n')ok=f.print('\n')==1;check.close();}
 String s=encode(r);ok=ok&&f.print(s)==s.length();f.flush();f.close();
 // Do not dequeue a row until its entire tail can be read after closing.
 if(ok){File verify=storageFS().open(path,FILE_READ);ok=verify&&verify.size()>=s.length()&&verify.seek(verify.size()-s.length())&&verify.readString()==s;verify.close();}
 if(ok){cachedLast=r.t;storageFS().remove(reportPath(d));return appendExtra(d,r)&&appendCalibration(d,r);}else cachedDay="";return ok;}
struct DayStats {Acc w,a,rh,dew;double wSec=0,aSec=0,frostHours=0,frostDegree=0,first=NAN,last=NAN,volume=NAN;bool mixed=false;time_t firstT=0,lastT=0;unsigned rows=0;float wmin=NAN,wmax=NAN,amin=NAN,amax=NAN;};
void minmax(float& lo,float& hi,float a,float b){if(isfinite(a))lo=isfinite(lo)?std::min(lo,a):a;if(isfinite(b))hi=isfinite(hi)?std::max(hi,b):b;}
String dayReport(const String& d,bool persist,time_t start=0,time_t stop=0){time_t begin=dayStart(d);if(!begin)return "{}";time_t end=nextDay(begin);if(start){begin=start;end=stop;persist=false;}DayStats s;scanDay(d,[&](const Row& r){if(r.t<=begin||r.t>end)return;s.rows++;double seconds=std::min(double(r.t-begin),double(r.minutes)*60);double w=seconds*std::min(1.0,double(r.nw)/r.expected),a=seconds*std::min(1.0,double(r.na)/r.expected);if(isfinite(r.w)&&w>0){s.w.sum+=r.w*w;s.wSec+=w;minmax(s.wmin,s.wmax,r.wlo,r.whi);if(!s.firstT){s.first=r.w;s.firstT=r.t;}s.last=r.w;s.lastT=r.t;}if(isfinite(r.a)&&a>0){s.a.sum+=r.a*a;s.aSec+=a;minmax(s.amin,s.amax,r.alo,r.ahi);if(r.a<0){s.frostHours+=a/3600;s.frostDegree+=-r.a*a/3600;}}s.rh.add(r.rh);s.dew.add(r.dew);if(!isfinite(s.volume))s.volume=r.volume;else if(fabs(s.volume-r.volume)>.001)s.mixed=true;});DynamicJsonDocument j(1536);JsonObject o=j.to<JsonObject>();o["day"]=d;o["rows"]=s.rows;o["hours"]=double(end-begin)/3600;o["coverageW"]=100*std::min(1.0,s.wSec/(end-begin));o["coverageA"]=100*std::min(1.0,s.aSec/(end-begin));jnum(o,"water",s.wSec?s.w.sum/s.wSec:NAN);jnum(o,"air",s.aSec?s.a.sum/s.aSec:NAN);jnum(o,"wmin",s.wmin);jnum(o,"wmax",s.wmax);jnum(o,"amin",s.amin);jnum(o,"amax",s.amax);jnum(o,"rh",s.rh.mean());jnum(o,"dew",s.dew.mean());jnum(o,"frostHours",s.aSec?s.frostHours:NAN);jnum(o,"frostDegree",s.aSec?s.frostDegree:NAN);double span=double(s.lastT-s.firstT)/3600;double energy=s.volume>0&&!s.mixed&&span>0?therm::deltaEnergy(s.volume,s.first,s.last):NAN;jnum(o,"delta",span>0?s.last-s.first:NAN);jnum(o,"energy",energy);jnum(o,"power",span>0?energy/span:NAN);jnum(o,"volume",s.mixed?NAN:s.volume);o["energySpanHours"]=span;o["complete"]=s.wSec>=(end-begin)*.98&&s.aSec>=(end-begin)*.98;String out;serializeJson(j,out);if(persist&&s.rows){Lock g(sdMu);String p=reportPath(d);File f=storageFS().open(p+".tmp",FILE_WRITE);if(f){bool ok=f.print(out)==out.length();f.close();if(ok){storageFS().remove(p);storageFS().rename(p+".tmp",p);}}}return out;}
String getReport(const String& d){if(d!=dayKey(time(nullptr))){Lock g(sdMu);File f=storageFS().open(reportPath(d),FILE_READ);if(f){String out=f.readString();f.close();DynamicJsonDocument j(1536);if(!deserializeJson(j,out))return out;}}return dayReport(d,d<dayKey(time(nullptr)));}
void fitModel(){time_t now=time(nullptr);if(!validTime(now)||!getState().sd){Lock g(stateMu);st.k=st.mae=st.trend6=st.trend24=NAN;st.modelN=0;return;}therm::Fit fit;double errors=0;unsigned tests=0;time_t first=0,previous=0,block=0;double startW=0,integral=0,airIntegral=0,oldW=0,oldA=0;double k=NAN;struct Trend{double sx=0,sy=0,sxx=0,sxy=0;unsigned n=0;void add(double x,double y){sx+=x;sy+=y;sxx+=x*x;sxy+=x*y;n++;}double slope(){double den=n*sxx-sx*sx;return n>=4&&den>0?(n*sxy-sx*sy)/den:NAN;}} t6,t24;time_t trainEnd=now-24*3600;time_t from=now-8*86400;for(time_t d=dayStart(dayKey(from));d&&d<=now;d=nextDay(d)){scanDay(dayKey(d),[&](const Row& r){if(r.t<from||r.t>now)return;if(!isfinite(r.w)||!isfinite(r.a)||r.nw<r.expected*.7||r.na<r.expected*.7){previous=0;return;}if(r.t>=now-24*3600)t24.add(double(r.t-now)/3600,r.w);if(r.t>=now-6*3600)t6.add(double(r.t-now)/3600,r.w);if(!first)first=r.t;if(!previous||r.t-previous>r.minutes*60+2||r.t<=previous){block=r.t;startW=r.w;integral=airIntegral=0;}else{double dt=double(r.t-previous)/3600;integral+=((oldW-oldA)+(r.w-r.a))*.5*dt;airIntegral+=(oldA+r.a)*.5*dt;double h=double(r.t-block)/3600;if(h>=6){if(r.t<=trainEnd)fit.add(integral,r.w-startW);else if(block>=trainEnd){k=fit.k();if(isfinite(k)){errors+=fabs(therm::forecast(startW,airIntegral/h,k,h)-r.w);tests++;}}block=r.t;startW=r.w;integral=airIntegral=0;}}previous=r.t;oldW=r.w;oldA=r.a;});vTaskDelay(pdMS_TO_TICKS(5));}k=fit.k();if(!first||now-first<48*3600)k=NAN;Lock g(stateMu);st.k=k;st.trend6=t6.slope();st.trend24=t24.slope();st.modelN=fit.n;st.mae=tests&&isfinite(k)?errors/tests:NAN;}
void modelTask(void*){for(;;){if(!networkPaused())fitModel();vTaskDelay(pdMS_TO_TICKS(600000));}}
void setClock(time_t t,const char* source,bool rtcOK){if(!validTime(t))return;struct timeval v={t,0};settimeofday(&v,nullptr);if(rtcOK){rtc.adjust(DateTime((uint32_t)t));rtcClockAdjusted();}{Lock g(stateMu);st.source=source;}logLine(String("Uhr gestellt: ")+source);}
std::deque<Row> queue;
void queueStatus(){Lock g(stateMu);st.pending=queue.size();}
void enqueue(const Row& r){if(queue.size()>=QUEUE_LIMIT){queue.pop_front();logLine("RAM-Puffer voll: ältester Messwert verloren");Lock g(stateMu);st.lost++;}queue.push_back(r);queueStatus();}
#include "hardware_runtime.h"
#include "sensor_runtime.h"
#include "rtc_runtime.h"
DHT insideProbe(15,DHT22),outsideProbe(16,DHT22);
#include "segment_logger.h"
void loggerTask(void*){
 Acc channels[14],rawTemps[10];
 Config initial=getCfg();
 if(initial.dhtIn)insideProbe.begin();
 if(initial.dhtOut)outsideProbe.begin();

 bool watched=esp_task_wdt_add(NULL)==ESP_OK; if(logMutex){Lock lock(logMutex);logWatched=watched;}
 Wire.begin(PIN_SDA,PIN_SCL,100000);Wire.setTimeOut(50);bool rtcOK=false;checkRTC(rtcOK);if(rtcStatus.readable&&rtcStatus.valid&&!rtcStatus.osf&&!validTime(time(nullptr)))setClock(rtcStatus.epoch,"RTC",false);
 scanTemperatureSensors();serviceLED(getCfg(),millis(),time(nullptr));
 bool initialSD=mountSD();lastSDCheck=millis();sdRetry.recovered(lastSDCheck);if(!initialSD)sdRetry.failed(lastSDCheck);
 {Lock g(stateMu);jobs.sdBusy=false;jobs.sdState=initialSD?"Start: OK":"Start: fehlgeschlagen; automatischer Wiederanlauf aktiv";}logLine("Start Firmware "+String(VERSION)+" Reset="+String((int)esp_reset_reason()));
 uint32_t lastRequest=millis()-30000,conversion=0,lastProbe=millis()-60000;bool converting=false,shtOK=false,lastHumidity=false;uint32_t lastReport=millis()-60000;String previousDay,oldWaterRom,oldAirRom;int backfill=1;time_t slot=0;int slotMinutes=0,slotMeasure=0;float slotVolume=0;float oldOffW=0,oldOffA=0,oldOffH=0;ExtraSensorConfig oldExtra[6];float oldDhtT[2]={},oldDhtH[2]={};int oldDhtGen[2]={};bool oldHumidity=false,oldWaterEnabled=true,oldAirEnabled=true;Acc aw,aa,ah,ad;therm::Alarm alarms[5];int lastW=-1,lastA=-1;bool known=false,lastPred=false;
 for(;;){if(watched)esp_task_wdt_reset();Config c=getCfg();for(int i=0;i<5;i++)if(i<2?!c.airEnabled:!c.waterEnabled){alarms[i].active=false;alarms[i].pending=false;}uint32_t ms=millis();time_t now=time(nullptr),manual=0;{Lock g(stateMu);manual=requestedTime;requestedTime=0;}if(manual){setClock(manual,"Browser",rtcOK);slot=0;aw=Acc();aa=Acc();ah=Acc();ad=Acc();for(auto& x:channels)x=Acc();for(auto& x:rawTemps)x=Acc();now=time(nullptr);}if(ntpSynced){ntpSynced=false;if(validTime(now)){if(rtcOK){rtc.adjust(DateTime((uint32_t)now));rtcClockAdjusted();}{Lock g(stateMu);st.source="NTP";}}}
 if(c.humidity!=lastHumidity||ms-lastProbe>=60000){lastProbe=ms;lastHumidity=c.humidity;if(c.humidity){shtOK=sht.begin(0x44);if(!shtOK)shtOK=sht.begin(0x45);}else shtOK=false;{Lock g(stateMu);st.sht=shtOK;}}
 serviceRTC(rtcOK,ms);serviceStorage(ms);ms=millis();now=time(nullptr);serviceLED(c,ms,now);
 // Log radio changes and periodic signal snapshots separately from measurement CSV.
 static uint32_t wifiPoll=0,wifiLogged=0;static int lastChannel=-1,lastConnected=-1;
 if(lastChannel<0||uint32_t(ms-wifiPoll)>=5000){
  wifiPoll=ms;int connected=WiFi.status()==WL_CONNECTED?1:0;int channel=WiFi.channel();
  if((lastChannel!=channel||lastConnected!=connected||uint32_t(ms-wifiLogged)>=300000)){
   String reason=lastChannel<0?"Start":lastConnected!=connected?"Verbindungsstatus":lastChannel!=channel?"Kanalwechsel":"Intervall";
   logLine(String("WLAN ")+reason+";Kanal="+String(channel)+";STA="+String(connected)+";RSSI="+(connected?String(WiFi.RSSI()):String("n/a")));
   lastChannel=channel;lastConnected=connected;wifiLogged=ms;
  }
 }

 if(validTime(now)){int step=c.interval*60;time_t current=now-now%step;bool changed=oldWaterEnabled!=c.waterEnabled||oldAirEnabled!=c.airEnabled||slotMinutes!=c.interval||slotMeasure!=c.measure||slotVolume!=c.volume||oldOffH!=c.offH||oldHumidity!=c.humidity;
 for(int i=0;i<6;i++){
  const auto& x=c.extra[i];auto& old=oldExtra[i];
  if(x.rom!=old.rom||x.enabled!=old.enabled||x.offset!=old.offset||x.bus!=old.bus){
   if(current==slot){channels[i]=Acc();rawTemps[i+2]=Acc();old=x;}
  }
 }
 if(current==slot){
  for(int b=0;b<2;b++){
   float t=b?c.offOutT:c.offInT,h=b?c.offOutH:c.offInH;int generation=b?c.dhtGenOut:c.dhtGenIn;
   if(t!=oldDhtT[b]||h!=oldDhtH[b]||generation!=oldDhtGen[b]){
    for(int k=0;k<4;k++)channels[6+4*b+k]=Acc();
    rawTemps[8+b]=Acc();oldDhtT[b]=t;oldDhtH[b]=h;oldDhtGen[b]=generation;
   }
  }
  if(oldWaterRom!=effectiveRom(c,0)||oldOffW!=c.offW){aw=Acc();rawTemps[0]=Acc();oldWaterRom=effectiveRom(c,0);oldOffW=c.offW;}
  if(oldAirRom!=effectiveRom(c,1)||oldOffA!=c.offA){aa=Acc();ad=Acc();rawTemps[1]=Acc();oldAirRom=effectiveRom(c,1);oldOffA=c.offA;}
 }
 if(slot&&(!changed)&&current>slot){Row r;r.t=slot+step;r.minutes=slotMinutes;r.w=aw.mean();r.a=aa.mean();r.wlo=aw.lo;r.whi=aw.hi;r.alo=aa.lo;r.ahi=aa.hi;r.rh=ah.mean();r.dew=ad.mean();r.nw=aw.n;r.na=aa.n;r.nh=ah.n;r.expected=std::max(1,step/slotMeasure);r.volume=slotVolume;r.calibration=true;for(int i=0;i<10;i++)r.raw[i]=rawTemps[i].mean();r.offsets[0]=oldOffW;r.offsets[1]=oldOffA;r.offsets[8]=oldDhtT[0];r.offsets[9]=oldDhtT[1];for(int i=0;i<6;i++)r.offsets[i+2]=oldExtra[i].offset;for(int i=0;i<14;i++)r.channels[i]=channels[i].mean();
 r.extras=c.dhtIn||c.dhtOut;
 for(auto& x:c.extra)r.extras|=x.enabled;
 enqueue(r);}
 if(!slot||current!=slot||changed){slot=current;oldDhtT[0]=c.offInT;oldDhtT[1]=c.offOutT;oldDhtH[0]=c.offInH;oldDhtH[1]=c.offOutH;oldDhtGen[0]=c.dhtGenIn;oldDhtGen[1]=c.dhtGenOut;for(int i=0;i<6;i++)oldExtra[i]=c.extra[i];slotMinutes=c.interval;slotMeasure=c.measure;slotVolume=c.volume;oldOffW=c.offW;oldOffA=c.offA;oldOffH=c.offH;oldHumidity=c.humidity;oldWaterEnabled=c.waterEnabled;oldAirEnabled=c.airEnabled;oldWaterRom=effectiveRom(c,0);oldAirRom=effectiveRom(c,1);aw=Acc();aa=Acc();ah=Acc();ad=Acc();for(auto& x:channels)x=Acc();for(auto& x:rawTemps)x=Acc();}
 }else{slot=0;aw=Acc();aa=Acc();ah=Acc();ad=Acc();for(auto& x:channels)x=Acc();for(auto& x:rawTemps)x=Acc();}
 segment183::drain();
 serviceSensorScan(converting);
 if(!converting&&ms-lastRequest>=uint32_t(c.measure)*1000){lastRequest=ms;dsW.requestTemperatures();dsA.requestTemperatures();conversion=millis();converting=true;}
 // Sample time after both requests. The loop timestamp may predate conversion.
 if(converting&&uint32_t(millis()-conversion)>=800U){converting=false;float w=c.waterEnabled?readAssigned(effectiveRom(c,0),0):NAN,a=c.airEnabled?readAssigned(effectiveRom(c,1),1):NAN,rh=NAN;readExtraSensors(c);
 float ch[14],dhtRaw[4],rawH=NAN,ds[8]={w,a};
 {Lock g(stateMu);for(int i=0;i<6;i++){ds[i+2]=sensors.extra[i].raw;ch[i]=sensors.extra[i].value;if(slot)rawTemps[i+2].add(sensors.extra[i].raw);}}
 for(int b=0;b<2;b++){
  bool enabled=b?initial.dhtOut:initial.dhtIn;
  DHT& probe=b?outsideProbe:insideProbe;
  float t=enabled?probe.readTemperature():NAN,h=enabled?probe.readHumidity():NAN;
  dhtRaw[b*2]=t;dhtRaw[b*2+1]=h;
  if(slot)rawTemps[8+b].add(t);
  if(isfinite(t))t+=b?c.offOutT:c.offInT;
  if(isfinite(h))h=constrain(h+(b?c.offOutH:c.offInH),0.0f,100.0f);
  int i=6+b*4;
  ch[i]=t;ch[i+1]=h;ch[i+2]=therm::dew(t,h);ch[i+3]=therm::absoluteHumidity(t,h);
 }
 if(slot){rawTemps[0].add(w);rawTemps[1].add(a);}
 if(slot)for(int i=0;i<14;i++)channels[i].add(ch[i]);
 if(isfinite(w))w+=c.offW;if(isfinite(a))a+=c.offA;if(c.humidity&&shtOK){rh=sht.readHumidity();rawH=rh;if(isfinite(rh))rh=constrain(rh+c.offH,0.0f,100.0f);else {shtOK=false;Lock g(stateMu);st.sht=false;}}if(slot){aw.add(w);aa.add(a);ah.add(rh);ad.add(therm::dew(a,rh));}int vw=c.waterEnabled?(isfinite(w)?1:0):2,va=c.airEnabled?(isfinite(a)?1:0):2;if(!known||vw!=lastW)logLine(vw==2?"Sensor Wasser deaktiviert":vw?"Sensor Wasser OK":"Sensor Wasser Fehler");if(!known||va!=lastA)logLine(va==2?"Sensor Luft deaktiviert":va?"Sensor Luft OK":"Sensor Luft Fehler");known=true;lastW=vw;lastA=va;
 if(slot)journal::capture(c,now,w,a,rh,rawH,ch,dhtRaw,ds);
 if(slot)segment183::capture(c,now,w,a,rh,rawH,ch,dhtRaw,ds);
 float values[]={a,a,w,w,w};float thresholds[]={c.airWarn,c.airFrost,c.waterWarn,c.waterCritical,c.waterFrost};const char* names[]={"Luft Vorwarnung","Luft Frost","Wasser Vorwarnung","Wasser kritisch","Wasser Frostgefahr"};for(int i=0;i<5;i++)if(alarms[i].update(values[i],thresholds[i],i<2?c.airHyst:c.waterHyst,ms,c.alarmDelay*60000UL))event(String(names[i])+(alarms[i].active?" EIN":" AUS"));State prev=getState();double crossing=therm::crossing(w,a,prev.k,c.waterCritical);bool pred=c.waterEnabled&&c.airEnabled&&c.predAlarm&&prev.sd&&isfinite(prev.k)&&isfinite(w)&&isfinite(a)&&isfinite(crossing)&&crossing>0&&crossing<=72;if(pred!=lastPred){event(pred?"Prognosealarm EIN":"Prognosealarm AUS");lastPred=pred;}{Lock g(stateMu);memcpy(st.channels,ch,sizeof ch);memcpy(st.dhtRaw,dhtRaw,sizeof dhtRaw);st.w=w;st.a=a;st.rh=rh;st.lastSample=millis();for(int i=0;i<5;i++)st.alarms[i]=alarms[i].active;st.forecastAlarm=pred;}}
 if(getState().sd&&!queue.empty()){Row r=queue.front();if(appendRow(r)){queue.pop_front();{Lock g(stateMu);st.lastSaved=r.t;st.lastWrite=time(nullptr);st.pending=queue.size();}}else{{Lock g(sdMu);storage.fail("Messdaten nicht vollständig geschrieben oder rückgelesen");}sdRetry.failed(millis());logLine("SD Schreibfehler; Datensatz bleibt im RAM-Puffer");}}
 if(getState().sd&&validTime(now)&&queue.empty()&&ms-lastReport>=60000){lastReport=ms;String today=dayKey(now);if(previousDay!=today){if(previousDay.length())dayReport(previousDay,true);previousDay=today;backfill=1;}if(backfill<=31){time_t d=dayStart(today);for(int i=0;i<backfill;i++)d=dayStart(dayKey(d-1));String key=dayKey(d);bool exists;{Lock g(sdMu);exists=storageFS().exists(rawPath(key))&&!storageFS().exists(reportPath(key));}if(exists)dayReport(key,true);backfill++;}}
 vTaskDelay(pdMS_TO_TICKS(25));}}
bool portalRedirect();
#include "public_dashboard.h"
bool auth(){
 if(!adminCredentials()){web.requestAuthentication(BASIC_AUTH,"ThermoLogger");return false;}
 const String path=web.uri();
 if(web.method()==HTTP_POST){
  bool ota=path.startsWith("/api/ota/");
  bool readOnly=path=="/api/wifi/diagnose"||path=="/api/wifi/scan";
  if(networkPaused()&&!ota){web.send(409,"text/plain; charset=utf-8","Update-Modus aktiv");return false;}
  if(checking&&!ota&&!readOnly){web.send(409,"text/plain; charset=utf-8","24-Stunden-Bewährungsphase: Einstellungen bleiben für den Rückfall unverändert.");return false;}
 }else if(networkPaused()&&(path=="/api/history"||path=="/api/day"||path=="/api/files"||path=="/api/download"||path=="/api/archive"||path=="/api/annual"||path=="/api/system/report")){
  web.send(503,"text/plain; charset=utf-8","Update-Modus aktiv");return false;
 }
 return true;
}
void jsonResponse(JsonDocument& doc){String out;serializeJson(doc,out);web.sendHeader("Cache-Control","no-store");web.send(200,"application/json",out);}
void error(int code,const char* s){web.send(code,"text/plain; charset=utf-8",s);}
namespace network184 { static const char* internetStatus(); }
void status(){if(!auth())return;Config c=getCfg();State s=getState();time_t now=time(nullptr);DynamicJsonDocument d(4096);JsonObject j=d.to<JsonObject>();j["version"]=VERSION;j["name"]=c.name;j["waterName"]=c.waterName;j["airName"]=c.airName;j["waterEnabled"]=c.waterEnabled;j["airEnabled"]=c.airEnabled;j["epoch"]=validTime(now)?(long)now:0;j["day"]=validTime(now)?dayKey(now):"";j["source"]=s.source;j["rtc"]=s.rtc;j["sd"]=s.sd;j["sht"]=s.sht;j["humidityEnabled"]=c.humidity;j["pending"]=s.pending;j["lost"]=s.lost;j["boots"]=s.restarts;j["uptime"]=millis()/1000;j["lastSaved"]=s.lastSaved;j["heap"]=ESP.getFreeHeap();j["flash"]=ESP.getFlashChipSize();j["psram"]=ESP.getPsramSize();j["apIP"]=WiFi.softAPIP().toString();j["staIP"]=WiFi.localIP().toString();j["mqtt"]=mqttOnline.load();bool fresh=s.lastSample&&uint32_t(millis()-s.lastSample)<uint32_t(c.measure+15)*1000;j["fresh"]=fresh;j["networkPaused"]=networkPaused();j["wifiConnected"]=WiFi.status()==WL_CONNECTED;j["internetStatus"]=network184::internetStatus();j["wifiChannel"]=WiFi.channel();if(WiFi.status()==WL_CONNECTED)j["wifiRssi"]=WiFi.RSSI();else j["wifiRssi"]=nullptr;StorageDiag sd=sdDiagnostic();if(sd.ready&&sd.totalBytes>0&&sd.usedBytes<=sd.totalBytes){j["sdTotalBytes"]=sd.totalBytes;j["sdFreeBytes"]=sd.totalBytes-sd.usedBytes;}else{j["sdTotalBytes"]=nullptr;j["sdFreeBytes"]=nullptr;}
 colorJson(j,c);j["dashboard"]=c.dashboard;j["statistics"]=c.statistics;j["displayOrder"]=c.displayOrder;
 j["inside"]=c.inside;j["outside"]=c.outside;j["dhtIn"]=c.dhtIn;j["dhtOut"]=c.dhtOut;
 JsonArray draw=j.createNestedArray("dhtRaw");for(float x:s.dhtRaw){if(fresh&&isfinite(x))draw.add(x);else draw.add(nullptr);}
 JsonArray ch=j.createNestedArray("channels"),names=j.createNestedArray("probes");
 for(auto& x:c.extra)names.add(x.enabled?x.name:"");
 for(float x:s.channels){if(fresh&&isfinite(x))ch.add(x);else ch.add(nullptr);}
 float w=fresh&&c.waterEnabled?s.w:NAN,a=fresh&&c.airEnabled?s.a:NAN,rh=fresh?s.rh:NAN;jnum(j,"water",w);jnum(j,"air",a);jnum(j,"difference",w-a);jnum(j,"rh",rh);jnum(j,"dew",therm::dew(a,rh));jnum(j,"frostPoint",therm::frostPoint(a,rh));jnum(j,"absHumidity",therm::absoluteHumidity(a,rh));jnum(j,"vaporDeficit",therm::vapor(w)-therm::vapor(a)*rh/100);jnum(j,"k",s.sd&&c.waterEnabled&&c.airEnabled?s.k:NAN);jnum(j,"mae",s.sd&&c.waterEnabled&&c.airEnabled?s.mae:NAN);jnum(j,"trend6",c.waterEnabled?s.trend6:NAN);jnum(j,"trend24",c.waterEnabled?s.trend24:NAN);j["modelN"]=s.modelN;j["volume"]=c.volume;j["target"]=c.target;j["cop"]=c.cop;j["critical"]=c.waterCritical;j["waterWarn"]=c.waterWarn;j["waterFrost"]=c.waterFrost;j["forecastAlarm"]=s.forecastAlarm&&c.waterEnabled&&c.airEnabled;JsonArray al=j.createNestedArray("alarms");for(int i=0;i<5;i++)al.add((i<2?c.airEnabled:c.waterEnabled)&&s.alarms[i]);jnum(j,"heatCapacity",c.volume>0?therm::capacity(c.volume):NAN);jsonResponse(d);}
// Optional local quarter-hour boundary. Reject nonexistent DST times.
time_t historyBoundary(const String& date,const String& hhmm,bool end){
 time_t base=dayStart(date);if(!base)return 0;
 if(!hhmm.length())return end?nextDay(base):base;
 if(hhmm.length()!=5||hhmm[2]!=':')return 0;
 for(int i=0;i<5;i++)if(i!=2&&!isDigit(hhmm[i]))return 0;
 int h=hhmm.substring(0,2).toInt(),m=hhmm.substring(3).toInt();
 if(h>23||m>59||m%15)return 0;
 struct tm t;localtime_r(&base,&t);t.tm_hour=h;t.tm_min=m;t.tm_sec=0;t.tm_isdst=-1;
 time_t v=mktime(&t);struct tm check;localtime_r(&v,&check);
 if(!validTime(v)||dayKey(v)!=date||check.tm_hour!=h||check.tm_min!=m)return 0;
 return v;
}
#include "archive_web.h"
struct Bin{double w=0,a=0,rh=0;unsigned nw=0,na=0,nh=0;};
void history(){if(!auth())return;if(journal::busy()){error(503,"Speicherschutz aktiv");return;}if(!getState().sd){error(503,"SD nicht verfügbar");return;}time_t from=historyBoundary(web.arg("from"),web.arg("fromTime"),false),to=historyBoundary(web.arg("to"),web.arg("toTime"),true);if(!from||!to||to<=from){error(400,"Ungültiger Zeitraum");return;}if(to-from>94*86400){error(400,"Maximal 93 Kalendertage pro Diagramm");return;}long limit=ESP.getMaxAllocHeap()<100000?200:500;long width=std::max(60L*std::max(1,getCfg().interval),((long)(to-from)+limit-1)/limit);width=((width+59)/60)*60;size_t n=(to-from+width-1)/width;if(ESP.getMaxAllocHeap()<n*sizeof(Bin)+4096){error(503,"RAM knapp");return;}std::vector<Bin> bins(n);for(time_t day=dayStart(dayKey(from));day<to;day=nextDay(day)){scanDay(dayKey(day),[&](const Row&r){if(r.t<=from||r.t>to)return;size_t i=(r.t-1-from)/width;if(i>=n)return;auto&b=bins[i];if(isfinite(r.w)){b.w+=r.w;b.nw++;}if(isfinite(r.a)){b.a+=r.a;b.na++;}if(isfinite(r.rh)){b.rh+=r.rh;b.nh++;}});delay(1);}String out;if(!out.reserve(n*64+128)){error(503,"RAM knapp");return;}out="{\"from\":"+String((long)from)+",\"to\":"+String((long)to)+",\"step\":"+String(width)+",\"points\":[";for(size_t i=0;i<n;i++){auto&b=bins[i];if(i)out+=",";out+="[";out+=String((long)(from+i*width+std::min<long>(width,to-from-i*width)/2));out+=",";out+=b.nw?num(b.w/b.nw):"null";out+=",";out+=b.na?num(b.a/b.na):"null";out+=",";out+=b.nh?num(b.rh/b.nh):"null";out+="]";}out+="]}";web.send(200,"application/json",out);}
void report(){if(!auth())return;if(!getState().sd){error(503,"SD nicht verfügbar");return;}String day=web.arg("date");if(!dayStart(day)){error(400,"Ungültiges Datum");return;}time_t a=historyBoundary(day,web.arg("fromTime"),false),b=historyBoundary(day,web.arg("toTime"),true);
 if(!a||b<=a){error(400,"Ungültige Uhrzeit");return;}
 String result=a==dayStart(day)&&b==nextDay(a)?getReport(day):dayReport(day,false,a,b);
 if(web.hasArg("fromTime")||web.hasArg("toTime")){
  DynamicJsonDocument doc(2048);
  if(deserializeJson(doc,result)){error(500,"Bericht fehlerhaft");return;}
  doc["from"]=a;doc["to"]=b;jsonResponse(doc);return;
 }
 web.send(200,"application/json",result);}
void fileList(){
 if(!auth())return;
 if(!getState().sd||journal::busy()){error(503,"Speicher derzeit nicht verfügbar");return;}
 web.setContentLength(CONTENT_LENGTH_UNKNOWN);web.send(200,"application/json","");
 String out="[";bool first=true;
 File dir;uint32_t gen;
 {Lock g(sdMu);gen=storage.generation();dir=storageFS().open("/data");}
 while(dir){
  bool done=false;
  {
   Lock g(sdMu);
   if(gen!=storage.generation()){web.client().stop();return;}
   for(int i=0;i<24;i++){
    File f=dir.openNextFile();if(!f){done=true;dir.close();break;}
    String n=f.name();int slash=n.lastIndexOf('/');if(slash>=0)n=n.substring(slash+1);
    if(n.endsWith(".csv")&&dayValid(n.substring(0,n.length()-4))){
     if(!first)out+=",";first=false;out+='"';out+=n.substring(0,10);out+='"';
    }
   }
  }
  if(out.length()){web.sendContent(out);out="";}
  if(done||!web.client().connected())break;
  delay(1);
 }
 web.sendContent("]");web.sendContent("");
}
void download(){if(!auth())return;String name=web.arg("date");bool events=name=="events";bool swaps=name=="replacements",changes=swaps||name=="calibration-history";if(!events&&!changes&&!dayStart(name)){error(400,"Ungültiges Datum");return;}if(!getState().sd){error(503,"SD nicht verfügbar");return;}String path=swaps?"/replacements.csv":changes?"/calibration-history.csv":events?"/events.log":web.arg("segments")=="1"?"/segments-"+name+".csv":web.arg("calibration")=="1"?calibrationPath(name):web.arg("extra")=="1"?extraPath(name):rawPath(name);size_t size=0;uint32_t generation=0;{Lock g(sdMu);generation=storage.generation();File f=storageFS().open(path);if(f){size=f.size();f.close();}}if(!size){error(404,"Keine Datei");return;}web.sendHeader("Content-Disposition","attachment; filename=\""+name+(changes?".csv":events?".log":web.arg("segments")=="1"?"-segments.csv":web.arg("calibration")=="1"?"-calibration.csv":web.arg("extra")=="1"?"-extra.csv":".csv")+"\"");web.setContentLength(size);web.send(200,events?"text/plain":"text/csv","");size_t pos=0;uint8_t buf[2048];WiFiClient client=web.client();client.setTimeout(2);while(pos<size&&client.connected()){size_t got=0;{Lock g(sdMu);if(generation!=storage.generation())break;File f=storageFS().open(path);if(f&&f.seek(pos)){int k=f.read(buf,std::min(sizeof buf,size-pos));if(k>0)got=k;}f.close();}if(!got||client.write(buf,got)!=got)break;pos+=got;delay(1);}}
void configGet(){if(!auth())return;DynamicJsonDocument d(8192);configJson(d.to<JsonObject>(),getCfg(),false);jsonResponse(d);}
extern std::atomic<bool> discover;
extern std::atomic<bool> mqttOnline;
String boundRom(const Config& c,int i){
 if(i>=2)return c.extra[i-2].rom;
 String rom=i?c.airRom:c.waterRom;
 return rom.length()?rom:prefs.getString(i?"primaryA":"primaryW","");
}
namespace wifiTrial { static bool pending(); static void disable(); }
namespace network184 { static bool busy(); }
void configPost(){if(!auth())return;
 if(networkPaused()||wifiTrial::pending()||network184::busy()){error(409,"WLAN-Prüfung oder Update läuft");return;}
 if(!web.hasHeader("Content-Type")||!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 if(web.arg("plain").isEmpty()){error(400,"JSON erforderlich");return;}if(web.arg("plain").length()>8192){error(413,"Zu groß");return;}DynamicJsonDocument d(8192);if(deserializeJson(d,web.arg("plain"))||!d.is<JsonObject>()){error(400,"Ungültiges JSON");return;}Config old=getCfg(),c=old;if(!updateConfig(d.as<JsonObjectConst>(),c)){error(400,"Einstellungen außerhalb des zulässigen Bereichs");return;}if(c.dhtGenIn!=old.dhtGenIn||c.dhtGenOut!=old.dhtGenOut){error(409,"Wechselnummer nur durch Fühlertausch ändern");return;}if(c.ssid!=old.ssid||c.wifiPass!=old.wifiPass||c.ipMode!=old.ipMode||c.ip!=old.ip||c.gateway!=old.gateway||c.mask!=old.mask||c.dns1!=old.dns1||c.dns2!=old.dns2||(old.mode=="ap"&&c.mode!="ap")){
  error(409,"Zuerst WLAN-Verbindung prüfen");return;
 }
 bool reboot=c.dhtIn!=old.dhtIn||c.dhtOut!=old.dhtOut||c.haControl!=old.haControl||c.name!=old.name||c.apPass!=old.apPass||c.adminPass!=old.adminPass||c.ntp!=old.ntp||c.ota!=old.ota||c.mqtt!=old.mqtt||c.broker!=old.broker||c.port!=old.port||c.mqttUser!=old.mqttUser||c.mqttPass!=old.mqttPass||c.topic!=old.topic;bool hardware=c.sdMode!=old.sdMode||c.sdProfile!=old.sdProfile||c.sdMHz!=old.sdMHz||c.spiClk!=old.spiClk||c.spiMiso!=old.spiMiso||c.spiMosi!=old.spiMosi||c.spiCs!=old.spiCs;

 
 if(checking&&reboot){error(409,"Neustart erst nach der Firmwareprüfung möglich");return;}
 if(hardware){bool busy;{Lock g(stateMu);busy=jobs.sdBusy||jobs.sdPending;}if(busy){error(409,"SD-Auftrag läuft; Hardwareeinstellungen danach speichern");return;}}
 // A stale settings form must never undo a recorded replacement.
 for(int i=0;i<8;i++){
  String prior=boundRom(old,i),next=boundRom(c,i);
  if(prior.length()&&prior!=next){error(409,"Belegten Kanal über Fühler ersetzen ändern. Einstellungen neu laden.");return;}
  if(next.length())for(int k=0;k<i;k++)if(sensor_policy::same(next.c_str(),boundRom(c,k).c_str())){
   error(409,"Adresse bereits vergeben");return;
  }
 }
 if(!saveConfig(c)){error(500,"Speichern fehlgeschlagen. Während der Firmwareprüfung ist die Kalibrierung gesperrt. Uhrzeit und Speicher prüfen.");return;}
 discover=true;if(hardware&&!reboot){Lock g(stateMu);jobs.sdPending=1;jobs.sdBusy=true;jobs.sdId++;jobs.sdState="Konfiguration gespeichert; Neuinitialisierung wartet";}web.send(200,"application/json",reboot?"{\"restart\":true}":"{\"restart\":false}");if(c.mode=="ap"&&old.mode!="ap")wifiTrial::disable();if(reboot){restartRequested=true;restartAt=millis()+2000;}}
// DHT22 has no readable unique serial number. Register a physical replacement
// explicitly with an optimistic generation check. Names and CSV slots stay stable.
void dhtReplace(){
 if(!auth())return;
 StaticJsonDocument<256> d;
 if(!web.header("Content-Type").startsWith("application/json")||web.arg("plain").length()>256||
    deserializeJson(d,web.arg("plain"))||!d["channel"].is<int>()||!d["generation"].is<int>()){
  error(400,"Ungültige Anfrage");return;
 }
 int channel=d["channel"],expected=d["generation"];
 if(channel<0||channel>1){error(400,"Ungültiger DHT-Kanal");return;}
 Config c=getCfg();int& generation=channel?c.dhtGenOut:c.dhtGenIn;
 if(expected!=generation||generation>=1000000||!(channel?c.dhtOut:c.dhtIn)){
  error(409,"DHT-Zuordnung geändert oder deaktiviert");return;
 }
 State current=getState();
 if(!current.lastSample||uint32_t(millis()-current.lastSample)>uint32_t(c.measure+15)*1000||
    !isfinite(current.dhtRaw[2*channel])||!isfinite(current.dhtRaw[2*channel+1])){
  error(409,"Warte auf gültigen Messwert des Ersatzfühlers");return;
 }
 String from="DHT"+String(generation),to="DHT"+String(generation+1);generation++;
 if(channel){c.offOutT=0;c.offOutH=0;}else{c.offInT=0;c.offInH=0;}
 if(!saveConfig(c,9+channel,from,to)){error(500,"Tausch fehlgeschlagen: Uhr und Speicher prüfen");return;}
 {Lock g(stateMu);for(int i=0;i<4;i++)st.channels[6+4*channel+i]=NAN;}
 web.send(200,"application/json","{\"saved\":true}");
}
void timePost(){if(!auth())return;DynamicJsonDocument d(256);if(deserializeJson(d,web.arg("plain"))||!d["epoch"].is<long>()){error(400,"Ungültige Zeit");return;}time_t t=d["epoch"].as<long>();if(!validTime(t)){error(400,"Zeit außerhalb des Bereichs 2024–2037");return;}{Lock g(stateMu);requestedTime=t;}web.send(202,"application/json","{\"queued\":true}");}
#include "sensor_web.h"
#include "curve_web.h"
#include "rtc_web.h"
void hardwareGet(){
 if(!auth())return;StorageDiag s;HardwareJobs h;{Lock g(stateMu);s=sdDiag;h=jobs;}
 Config c=getCfg();DynamicJsonDocument d(8192);JsonObject j=d.to<JsonObject>();
 j["board"]="ESPS3 RE:1.0 / UICPAL (Profil; keine elektronische Boardkennung)";
 j["mode"]=s.mode;j["profile"]=s.profile;j["ready"]=s.ready;j["mounted"]=s.mounted;j["readWriteOK"]=s.readWriteOK;
 j["clk"]=s.clk;j["cmdMosi"]=s.cmd;j["d0Miso"]=s.d0;j["cs"]=s.cs;j["mhz"]=s.mhz;j["card"]=s.card;
 j["cardBytes"]=s.cardBytes;j["totalBytes"]=s.totalBytes;j["usedBytes"]=s.usedBytes;
 j["attempts"]=s.attempts;j["failures"]=s.failures;j["tests"]=s.tests;
 j["lastCheckMs"]=s.lastCheckMs;j["lastOKMs"]=s.lastOKMs;j["error"]=s.error;j["lastError"]=s.lastError;j["trace"]=s.trace;
 j["sdJobId"]=h.sdId;j["sdBusy"]=h.sdBusy||h.sdPending;j["sdResult"]=h.sdState;
 j["rgbPin"]=c.rgbPin;j["rgbType"]=c.rgbType;j["rgbOrder"]=c.rgbOrder;j["rgbBrightness"]=c.rgbBrightness;
 j["ledBusy"]=h.ledBusy;j["ledJobId"]=h.ledId;j["ledResult"]=h.ledState;
 jsonResponse(d);
}
void requestSD(int command){
 if(!auth())return;unsigned id;bool busy;
 {Lock g(stateMu);busy=jobs.sdBusy||jobs.sdPending;if(!busy){jobs.sdPending=command;jobs.sdBusy=true;jobs.sdState="wartet";jobs.sdId++;}id=jobs.sdId;}
 if(busy){error(409,"SD-Auftrag läuft bereits");return;}
 web.send(202,"application/json",String("{\"queued\":true,\"jobId\":")+id+"}");
}
void ledTestPost(){
 if(!auth())return;unsigned id;bool busy;
 {Lock g(stateMu);busy=jobs.ledBusy;if(!busy){jobs.ledBusy=true;jobs.ledPending=true;jobs.ledState="wartet";jobs.ledId++;}id=jobs.ledId;}
 if(busy){error(409,"LED-Test läuft bereits");return;}
 web.send(202,"application/json",String("{\"queued\":true,\"jobId\":")+id+"}");
}
#include "ota_runtime.h"
#include "portal.h"
#include "ha_runtime.h"
void startAP(const Config&c){
 apStarted=WiFi.softAPConfig(IPAddress(192,168,4,1),IPAddress(192,168,4,1),IPAddress(255,255,255,0))&&WiFi.softAP(c.name.c_str(),c.apPass.c_str());
 if(!apStarted)logLine("WLAN Access Point konnte nicht gestartet werden");
}
void liveData(){
 if(!auth())return;
 if(!logMutex){error(503,"Diagnose nicht verfügbar");return;}
 uint32_t cursor=strtoul(web.arg("after").c_str(),nullptr,10);
 State s=getState();
 String out;
 if(!out.reserve(2400)){error(503,"RAM");return;}
 out=String("Laufzeit ")+String(millis()/1000)+" s | Heap "+String(ESP.getFreeHeap()/1024)+" KiB | SD "+(s.sd?"OK":"Fehler")+" | Puffer "+String(s.pending)+" | Verloren "+String(s.lost)+" | Wasser "+num(s.w,2)+" °C | Luft "+num(s.a,2)+" °C";
 {
  out+=String(" | FW ")+VERSION+" Build "+__DATE__+" "+__TIME__+
   " | Archiv RAM "+String(journal::queued())+" | Archiv verloren "+String(journal::lost.load())+
   " | Archivfehler "+String(journal::errors.load())+" | Archiv zuletzt (UTC epoch) "+String(journal::lastWrite.load())+
   " | Reset "+String(int(esp_reset_reason()))+" | Heap-Min "+String(ESP.getMinFreeHeap()/1024)+" KiB"+
   " | SD zuletzt (UTC epoch) "+(validTime(s.lastWrite)?String((long)s.lastWrite):String("–"))+
   " | WLAN "+(WiFi.status()==WL_CONNECTED?WiFi.localIP().toString()+" "+String(WiFi.RSSI())+" dBm":String("getrennt"));
  Lock lock(logMutex);
  out+=logWatched?" | Logger-Watchdog aktiv\n":" | Logger-Watchdog nicht angemeldet\n";
  if(cursor>logSeq){out+="0 Gerät neu gestartet\n";cursor=0;}
  if(logSeq-cursor>64){cursor=logSeq-64;out+=String(cursor)+" Ältere Meldungen überschrieben\n";}
  for(int n=0;n<12&&cursor<logSeq;n++){
   const LogEntry& e=liveLog[cursor++%64];
   out+=String(e.seq)+" +"+String(e.seconds)+" s  "+e.msg+"\n";
  }
 }
 web.sendHeader("Cache-Control","no-store");
 web.send(200,"text/plain; charset=utf-8",out);
}
#include "wifi_trial.h"
#include "feed_runtime.h"
#include "network184_diag.h"
#include "diag184.h"
void setup(){startTrial();logMutex=xSemaphoreCreateMutex();Serial.begin(115200);delay(300);stateMu=xSemaphoreCreateMutex();sdMu=xSemaphoreCreateMutex();esp_task_wdt_init(30,true);storage.onChange(storageChanged);loadConfig();setenv("TZ",TZ,1);tzset();Serial.printf("ThermoLogger %s flash=%u psram=%u\n",VERSION,ESP.getFlashChipSize(),ESP.getPsramSize());WiFi.persistent(false);WiFi.mode(cfg.mode=="ap"?WIFI_AP:WIFI_AP_STA);startAP(cfg);WiFi.setSleep(false);WiFi.setAutoReconnect(false);wifiTrial::proof=savedWifiProof;wifiTrial::init(cfg);if(cfg.ntp&&cfg.mode!="ap"){sntp_set_time_sync_notification_cb(ntpCB);configTzTime(TZ,"pool.ntp.org","time.cloudflare.com");}mqttInit();registerPortal();net183::routes();network184::routes();diag184::routes();web.on("/api/wifi",HTTP_GET,wifiTrial::get);web.on("/api/wifi",HTTP_POST,wifiTrial::post);web.on("/api/live",HTTP_GET,liveData);web.on("/healthz",HTTP_GET,[]{web.send(200,"text/plain","ok");});web.on("/admin",HTTP_GET,[]{if(!portalRedirect()&&auth()){web.sendHeader("Cache-Control","no-store, max-age=0");web.send_P(200,"text/html; charset=utf-8",WEB_UI);}});web.on("/api/status",HTTP_GET,status);web.on("/api/restart",HTTP_POST,[]{if(!auth())return;if(web.header("X-Thermo")!="restart"){error(400,"Bestätigung erforderlich");return;}bool busy;{Lock g(stateMu);busy=jobs.sdBusy||jobs.sdPending||jobs.ledBusy;}if(wifiTrial::pending()||checking||networkPaused()||update.active||restartRequested||busy){error(409,"Neustart derzeit nicht möglich");return;}web.send(202,"application/json","{\"restart\":true}");restartRequested=true;restartAt=millis()+2000;});web.on("/api/ota/readiness",HTTP_GET,otaReadinessGet);web.on("/api/ota/upload",HTTP_POST,otaWebUploadResult,otaWebUpload);web.on("/api/ota/begin",HTTP_POST,otaBegin);web.on("/api/ota/chunk",HTTP_POST,otaChunk);web.on("/api/ota/finish",HTTP_POST,otaFinish);journal::routes();web.on("/api/history",HTTP_GET,history);web.on("/api/day",HTTP_GET,report);web.on("/api/files",HTTP_GET,fileList);web.on("/api/download",HTTP_GET,download);web.on("/api/config",HTTP_GET,configGet);web.on("/api/config",HTTP_POST,configPost);web.on("/api/curves",HTTP_GET,curvesGet);web.on("/api/curves",HTTP_POST,curvesPost);web.on("/api/time",HTTP_POST,timePost);web.on("/api/rtc",HTTP_GET,rtcGet);web.on("/api/rtc/test",HTTP_POST,rtcTestPost);web.on("/api/sensors",HTTP_GET,sensorsGet);web.on("/api/sensors/replace",HTTP_POST,replaceSensor);web.on("/api/dht-replace",HTTP_POST,dhtReplace);web.on("/api/sensors/scan",HTTP_POST,sensorsScanPost);web.on("/api/hardware",HTTP_GET,hardwareGet);web.on("/api/sd/reinit",HTTP_POST,[]{requestSD(1);});web.on("/api/sd/test",HTTP_POST,[]{requestSD(2);});web.on("/api/led/test",HTTP_POST,ledTestPost);web.onNotFound([](){if(!portalRedirect())error(404,"Nicht gefunden");});const char* headers[]={"X-Thermo","X-SHA256","Content-Type"};web.collectHeaders(headers,3);web.on("/api/ota/confirm",HTTP_POST,confirmTrial);feeds::init();web.begin();xTaskCreate(monitorHTTP,"httpcheck",5120,nullptr,1,nullptr);journal::start();xTaskCreatePinnedToCore(loggerTask,"logger",16384,nullptr,2,nullptr,1);xTaskCreatePinnedToCore(modelTask,"model",8192,nullptr,1,nullptr,0);}
void loop(){pollPortal();kiosk::sample();serviceLocalName();handleWeb();net183::service();network184::service();diag184::service();static uint32_t lastCalFlush=0;if(!trial&&!networkPaused()&&!update.active&&!restartRequested&&millis()-lastCalFlush>=5000){lastCalFlush=millis();flushCalibration();}serviceTrial();if(restartRequested){
 journal::drain=true;
 int32_t overdue=int32_t(millis()-restartAt);
 if(overdue>=0&&(!journal::queued()||overdue>=3000))ESP.restart();
}if(!networkPaused()&&!net183::scanning)wifiTrial::service(getCfg());else wifiTrial::drainEvents();serviceMqttCommand();delay(5);}
