#pragma once
#include "feed_policy.h"
#include "feed_roots.h"
#include <esp_http_client.h>
#include <esp_tls.h>
namespace feeds {
struct Options {double lat,lon;uint8_t station;bool active[2];};
Options options={49.89746,11.32889,0,{true,true}};
struct Health{
 Point last;uint32_t success,due;int code;unsigned failures;
 uint32_t durationMs,lastAttemptMs;int errorCode,tlsError,tlsFlags,tlsTransportCode,httpStatus,transportErrno;
 bool attempted,tlsDetails;
};
Health stats[2]={};
uint32_t revision=0;
bool taskReady=false;
std::atomic<bool> fetching{false};
const char* const stations[]={"hollfeld-24240503","guentersthal-24222002","pettstadt-24208806"};
bool sane(const Options& o){return isfinite(o.lat)&&isfinite(o.lon)&&fabs(o.lat)<=90&&fabs(o.lon)<=180&&o.station<3;}
struct Pair{Point p[2];uint32_t hash[2];};
uint32_t sig(const Point& p){return journal::hash(&p,sizeof p);}
String indexName(uint32_t ts){return "/annual/"+dayKey(ts).substring(0,4)+".idx";}
unsigned offset(uint32_t ts){
 tm t={};time_t value=ts;localtime_r(&value,&t);
 // Jan 1 00:00 Berlin always uses CET. UTC arithmetic keeps both autumn hours.
 t.tm_mon=0;t.tm_mday=1;t.tm_hour=t.tm_min=t.tm_sec=0;t.tm_isdst=0;
 return (ts-uint32_t(mktime(&t)))/900*sizeof(Pair);
}
// Supplemental sparse index for late arrivals. Never rewrite a completed annual record.
bool store(int channel,Point p){
 if(!getState().sd)return false;
 String file=indexName(p.t);unsigned pos=offset(p.t);
 if(pos>=366u*96*sizeof(Pair))return false;
 for(;;){
  if(networkPaused())return false;
  {
   Lock sd(sdMu);if(!getState().sd)return false;
   auto& fs=storageFS();
   if(!fs.exists("/annual")&&!fs.mkdir("/annual"))return false;
   File f=fs.open(file,fs.exists(file)?"r+":"w+");if(!f)return false;
   if(f.size()<pos+sizeof(Pair)){
    static const uint8_t zeros[4096]={};
    size_t size=f.size(),n=std::min(sizeof zeros,pos+sizeof(Pair)-size);
    if(!f.seek(size)||f.write(zeros,n)!=n)return false;
   }else{
    Pair v={};if(!f.seek(pos)||f.read((uint8_t*)&v,sizeof v)!=sizeof v)return false;
    if(v.p[channel].t)return v.p[channel].t==p.t&&v.hash[channel]==sig(v.p[channel]);
    unsigned start=pos+channel*sizeof(Point);
    uint32_t h=sig(p);
    if(!f.seek(pos+offsetof(Pair,hash)+channel*4)||f.write((uint8_t*)&h,4)!=4||
       !f.seek(start)||f.write((uint8_t*)&p,sizeof p)!=sizeof p)return false;
    f.close();f=fs.open(file,FILE_READ);
    return f&&f.seek(pos)&&f.read((uint8_t*)&v,sizeof v)==sizeof v&&v.hash[channel]==h&&!memcmp(&p,&v.p[channel],sizeof p);
   }
  }
  delay(2);
 }
}
struct Reply{
 Point* points;int count=0;uint32_t now,start;int channel;
 char row[180]={};unsigned len=0;bool tag=false,entity=false,inside=false;
 char element[12]={};unsigned tagLen=0;
 char* json=nullptr;size_t bytes=0;
 uint32_t durationMs=0;int errorCode=0,tlsError=0,tlsFlags=0,tlsTransportCode=0,httpStatus=0,transportErrno=0;
 bool tlsDetails=false;
 void add(Point p){
  if(count<673&&accept(p,now))points[count++]=p;
 }
 void input(char c){
  if(c=='<'){tag=true;tagLen=0;return;}
  if(tag){
   if(c=='>'){
    tag=false;element[tagLen]=0;
    if(!strncmp(element,"tr",2)){len=0;inside=true;entity=false;}
    if(!strcmp(element,"/tr")&&inside){row[len]=0;add(parseGauge(row));inside=false;}
    c=' ';
   }else{if(tagLen<sizeof(element)-1)element[tagLen++]=tolower((unsigned char)c);return;}
  }
  if(!inside)return;
  if(c=='&')entity=true;
  if(entity){if(c!=';')return;entity=false;c=' ';}
  if(isspace((unsigned char)c)){if(!len||row[len-1]==' ')return;c=' ';}
  if(len<sizeof(row)-1)row[len++]=c;
 }
};
esp_err_t receive(esp_http_client_event_t* ev){
 Reply& r=*static_cast<Reply*>(ev->user_data);
 // ESP-IDF 4.4 supplies the TLS error handle on disconnect. Read only
 // numeric error metadata, not request headers, URLs or response contents.
 if(ev->event_id==HTTP_EVENT_DISCONNECTED&&ev->data){
  int tls=0,flags=0;
  esp_err_t err=esp_tls_get_and_clear_last_error((esp_tls_error_handle_t)ev->data,&tls,&flags);
  if(err||tls||flags){r.tlsDetails=true;r.tlsTransportCode=int(err);r.tlsError=tls;r.tlsFlags=flags;}
 }
 if(networkPaused()||millis()-r.start>20000)return ESP_FAIL;
 if(ev->event_id!=HTTP_EVENT_ON_DATA)return ESP_OK;
 if(ev->data_len<0)return ESP_FAIL;
 r.bytes+=ev->data_len;
 if(r.bytes>(r.channel?1048576u:8191u))return ESP_FAIL;
 if(r.channel){for(int i=0;i<ev->data_len;i++)r.input(((char*)ev->data)[i]);}
 else memcpy(r.json+r.bytes-ev->data_len,ev->data,ev->data_len);
 return ESP_OK;
}
int request(Reply& r,const Options& o,bool history){
 String url;
 if(r.channel){
  url="https://www.gkd.bayern.de/de/fluesse/wassertemperatur/regnitz/"+String(stations[o.station])+"/messwerte/tabelle";
  if(history){
   time_t start=r.now-604800,end=r.now;tm a={},b={};localtime_r(&start,&a);localtime_r(&end,&b);
   char q[64];strftime(q,sizeof q,"?beginn=%d.%m.%Y",&a);url+=q;strftime(q,sizeof q,"&ende=%d.%m.%Y",&b);url+=q;
  }
 }else{
  url="https://api.open-meteo.com/v1/forecast?latitude="+String(o.lat,5)+"&longitude="+String(o.lon,5)+
   "&timeformat=unixtime&timezone=UTC&forecast_days=1&temperature_unit=celsius&current=temperature_2m";
  if(history)url+="&past_days=7&hourly=temperature_2m";
 }
 esp_http_client_config_t config={};config.url=url.c_str();config.timeout_ms=5500;
 config.cert_pem=feedRoots;config.disable_auto_redirect=true;config.event_handler=receive;config.user_data=&r;
 r.start=millis();
 auto client=esp_http_client_init(&config);
 if(!client){r.durationMs=millis()-r.start;r.errorCode=ESP_ERR_NO_MEM;return -2;}
 esp_http_client_set_header(client,"Accept-Encoding","identity");
 auto result=esp_http_client_perform(client);
 r.errorCode=int(result);r.httpStatus=esp_http_client_get_status_code(client);
 r.transportErrno=esp_http_client_get_errno(client);
 esp_http_client_cleanup(client);
 r.durationMs=millis()-r.start;
 int status=r.httpStatus;
 if(result!=ESP_OK||r.bytes>(r.channel?1048576u:8191u)||millis()-r.start>20000)return -1;
 if(status!=200)return status;
 if(!r.channel){
  DynamicJsonDocument data(10500);
  if(deserializeJson(data,r.json,r.bytes))return -3;
  auto current=data["current"];
  if(current["temperature_2m"].is<float>())r.add({current["time"].as<uint32_t>(),current["temperature_2m"].as<float>()});
  auto hours=data["hourly"]["time"].as<JsonArray>(),values=data["hourly"]["temperature_2m"].as<JsonArray>();
  if(hours.size()==values.size())for(size_t i=0;i<hours.size();i++)
   if(values[i].is<float>())r.add({hours[i].as<uint32_t>(),values[i].as<float>()});
 }
 return r.count?200:-3;
}
void worker(void*){
 HistoryClock historyClock[2];uint32_t seen=0;bool linked=false;int turn=0;
 for(;;){
  delay(1000);
  bool ok=WiFi.status()==WL_CONNECTED;
  time_t now=time(nullptr);
  if(!ok){linked=false;continue;}
  if(networkPaused()||!validTime(now)||!configOK||ESP.getFreeHeap()<95000||ESP.getMaxAllocHeap()<30000)continue;
  Options opt;uint32_t rev;int i=turn++%2;
  {
   Lock lock(stateMu);opt=options;rev=revision;
   if(!linked||seen!=rev){seen=rev;linked=true;for(int k=0;k<2;k++){stats[k].due=0;historyClock[k].completed=0;}}
   if(!opt.active[i]||(stats[i].due&&int32_t(millis()-stats[i].due)<0))continue;
  }
  if(!network184::claimWorker())continue;
  fetching=true;
  bool history=historyClock[i].due(now);
  Reply reply;reply.points=(Point*)calloc(673,sizeof(Point));reply.channel=i;reply.now=now;
  if(!i)reply.json=(char*)calloc(8192,1);
  const uint32_t attemptMs=millis();
  const bool canceled=networkPaused(),allocationFailed=!reply.points||(!i&&!reply.json);
  int code=canceled||allocationFailed?-2:request(reply,opt,history);
  if(canceled)reply.errorCode=ESP_ERR_INVALID_STATE;
  else if(allocationFailed)reply.errorCode=ESP_ERR_NO_MEM;
  free(reply.json);
  Point latest={};bool written=true;
  if(code==200){
   for(int j=0;j<reply.count;j++)if(reply.points[j].t>latest.t)latest=reply.points[j];
   if(latest.t&&!networkPaused())journal::insertOnline(latest.t,i?NAN:latest.value,i?latest.value:NAN);
   for(int j=0;j<reply.count;j++){
    if(networkPaused()){written=false;break;}
    if(!history&&reply.points[j].t+1800<uint32_t(now))continue;
    if(!store(i,reply.points[j])){written=false;break;}
    if(!(j%8))delay(2);
   }
  }
  free(reply.points);
  historyClock[i].finish(now,history,code,written);
  {
   Lock lock(stateMu);auto& h=stats[i];
   if(revision==rev){
    h.code=code==200&&!written?-4:code;
    h.attempted=true;h.lastAttemptMs=attemptMs;h.durationMs=reply.durationMs;
    h.errorCode=reply.errorCode;h.tlsError=reply.tlsError;h.tlsFlags=reply.tlsFlags;
    h.tlsTransportCode=reply.tlsTransportCode;h.httpStatus=reply.httpStatus;h.transportErrno=reply.transportErrno;
    h.tlsDetails=reply.tlsDetails;
    if(code==200){
     if(h.failures)logLine("Online-Abruf wieder erfolgreich");
     h.success=now;h.failures=0;if(latest.t>=h.last.t)h.last=latest;
    }else{
     if(!h.failures)logLine("Online-Abruf fehlgeschlagen");
     if(h.failures<UINT_MAX)++h.failures;
    }
    h.due=millis()+std::min(900000u,backoff(h.failures));
   }
  }
  fetching=false;
  network184::releaseWorker();
 }
}
void get(){
 if(!auth())return;
 DynamicJsonDocument d(2304);Options o;Health h[2];
 {Lock lock(stateMu);o=options;memcpy(h,stats,sizeof h);}
 d["ready"]=taskReady;d["busy"]=fetching.load();d["lat"]=o.lat;d["lon"]=o.lon;d["station"]=o.station;
 JsonArray a=d.createNestedArray("feeds");
 for(int i=0;i<2;i++){
  auto r=a.createNestedObject();r["enabled"]=o.active[i];r["code"]=h[i].code;
  r["success"]=h[i].success;r["time"]=h[i].last.t;
  if(h[i].last.t)r["value"]=h[i].last.value;
  r["failures"]=h[i].failures;
  if(h[i].attempted){
   r["durationMs"]=h[i].durationMs;r["errorCode"]=h[i].errorCode;r["httpStatus"]=h[i].httpStatus;
   r["transportErrno"]=h[i].transportErrno;
   if(h[i].tlsDetails){r["tlsError"]=h[i].tlsError;r["tlsFlags"]=h[i].tlsFlags;r["tlsTransportCode"]=h[i].tlsTransportCode;}
   else{r["tlsError"]=nullptr;r["tlsFlags"]=nullptr;r["tlsTransportCode"]=nullptr;}
   const int32_t left=int32_t(h[i].due-millis());r["nextRetrySeconds"]=left>0?(uint32_t(left)+999)/1000:0;
  }else{
   r["durationMs"]=nullptr;r["errorCode"]=nullptr;r["httpStatus"]=nullptr;r["transportErrno"]=nullptr;
   r["tlsError"]=nullptr;r["tlsFlags"]=nullptr;r["tlsTransportCode"]=nullptr;r["nextRetrySeconds"]=nullptr;
  }
 }
 jsonResponse(d);
}
void set(){
 if(!auth())return;
 if(networkPaused()||fetching||restartRequested){error(409,"Abruf oder Update aktiv");return;}
 DynamicJsonDocument d(512);
 if(!web.header("Content-Type").startsWith("application/json")||deserializeJson(d,web.arg("plain"))||
 !d["lat"].is<double>()||!d["lon"].is<double>()||!d["station"].is<uint8_t>()||
 !d["weather"].is<bool>()||!d["river"].is<bool>()){error(400,"Quelle prüfen");return;}
 Options next={d["lat"].as<double>(),d["lon"].as<double>(),d["station"].as<uint8_t>(),{d["weather"].as<bool>(),d["river"].as<bool>()}};
 if(!sane(next)){error(400,"Koordinaten oder Station ungültig");return;}
 if(prefs.putBytes("feeds183",&next,sizeof next)!=sizeof next){error(500,"NVS voll");return;}
 {Lock lock(stateMu);
 if(options.lat!=next.lat||options.lon!=next.lon)stats[0]=Health{};
 if(options.station!=next.station)stats[1]=Health{};
 options=next;++revision;}
 get();
}
void init(){
 Options o={};
 if(prefs.getBytesLength("feeds183")==sizeof o&&prefs.getBytes("feeds183",&o,sizeof o)==sizeof o&&sane(o))options=o;
 web.on("/api/feeds",HTTP_GET,get);web.on("/api/feeds",HTTP_POST,set);
 taskReady=xTaskCreatePinnedToCore(worker,"source",12288,nullptr,1,nullptr,0)==pdPASS;
}
}
float onlineValue(int i){
 Lock lock(stateMu);i-=18;
 if(i<0||i>1||!feeds::options.active[i]||!feeds::stats[i].last.t)return NAN;
 return feeds::stats[i].last.value;
}
bool feedBusy(){return feeds::fetching.load();}
uint32_t onlineEpoch(int i){
 Lock lock(stateMu);return i>=18&&i<=19?feeds::stats[i-18].last.t:0;
}
void joinOnline(uint32_t t,float& air,float& water){
 if(t%900)return;
 Lock lock(sdMu);if(!getState().sd)return;
 File f=storageFS().open(feeds::indexName(t),FILE_READ);
 feeds::Pair pair={};unsigned pos=feeds::offset(t);
 if(!f||f.size()<pos+sizeof pair||!f.seek(pos)||f.read((uint8_t*)&pair,sizeof pair)!=sizeof pair)return;
 for(int i=0;i<2;i++)if(pair.p[i].t==t&&feeds::sig(pair.p[i])==pair.hash[i])
  (i?water:air)=pair.p[i].value;
}
