#pragma once
#include "annual183.h"
#include <esp_heap_caps.h>
#include <atomic>
namespace journal {
QueueHandle_t inbox=nullptr;
std::atomic<bool> drain{false};
std::atomic<uint32_t> buffered{0},lastWrite{0},flushSeconds{300};
uint32_t queued(){return buffered.load()+(inbox?uxQueueMessagesWaiting(inbox):0);}
std::atomic<uint32_t> lost{0},errors{0},usedPct{0};
std::atomic<bool> paused{true},cleanup{false},reading{false};
void capture(const Config& c,time_t now,float w,float a,float rh,float rawH,const float* ch,const float* dht,const float* ds){
 if(!validTime(now))return;

 Sample s={};s.t=now;s.step=c.measure;
 s.enabled=(c.waterEnabled?1:0)|(c.airEnabled?2:0)|(c.humidity?4:0)|(c.airEnabled&&c.humidity?8:0);
 s.value[0]=w;s.value[1]=a;s.value[2]=rh;s.value[3]=therm::dew(a,rh);
 for(int i=0;i<14;i++)s.value[i+4]=ch[i];
 for(int i=0;i<6;i++)if(c.extra[i].enabled)s.enabled|=1u<<(4+i);
 if(c.dhtIn)s.enabled|=15u<<10;
 if(c.dhtOut)s.enabled|=15u<<14;
 float offsets[]={c.offW,c.offA,c.offH,0,0,0,0,0,0,c.offInT,c.offInH,c.offOutT,c.offOutH};
 for(int i=0;i<6;i++)offsets[i+3]=c.extra[i].offset;
 memcpy(s.offset,offsets,sizeof offsets);
 s.original[0]=ds[0];s.original[1]=ds[1];s.original[2]=rawH;
 for(int i=0;i<6;i++)s.original[i+3]=ds[i+2];
 for(int i=0;i<4;i++)s.original[i+9]=dht[i];
 s.crc=checksum(s);
 if(!inbox||xQueueSend(inbox,&s,0)!=pdTRUE)++lost;
}
String path(const String& d,char kind){return "/arc1/"+d+"."+String(kind);}
int dateNum(String d){d.replace("-","");return d.toInt();}
template<class T> bool get(File& f,T& r){
 return f.read((uint8_t*)&r,sizeof r)==sizeof r&&valid(r);
}
void worker(void*);
Annual *ring=nullptr;
Annual fallback[2],recent={};
unsigned capacity=2;
std::atomic<uint32_t> overflow{0},scanYear{0},scanBad{0},scanGaps{0},scanDup{0},scanTorn{0},probeUs{0};
uint32_t onlineTime[2]={};float onlineReading[2]={};
void insertOnline(uint32_t t,float air,float water){
 Lock guard(stateMu);
 float v[]={air,water};
 for(int i=0;i<2;i++)if(t>onlineTime[i]&&isfinite(v[i])){onlineTime[i]=t;onlineReading[i]=v[i];}
}
bool latest(int slot,float& value,uint32_t& epoch){
 Lock guard(stateMu);
 if(slot<0||slot>=Slots||!recent.fields[slot].count)return false;
 value=recent.fields[slot].mean/1000.f;epoch=recent.t;return true;
}
String annualPath(int year){return "/annual/"+String(year)+".bin";}
bool headerOK(File& f,int y){
 Header actual,h=header(y);
 return f&&get(f,actual)&&!memcmp(&actual,&h,sizeof h);
}
// Caller holds sdMu. Reopen after close and verify every byte, including replayed rows.
bool appendAnnual(Annual* rows,unsigned count,int year){
 auto& fs=storageFS();String path=annualPath(year);
 if(!fs.exists("/annual")&&!fs.mkdir("/annual"))return false;
 bool exists=fs.exists(path);
 File f=fs.open(path,exists?"r+":"w+");
 if(!f)return false;
 if(!exists){
  Header h=header(year);
  if(f.write((uint8_t*)&h,sizeof h)!=sizeof h)return false;
 }else if(!headerOK(f,year))return false;
 const size_t n=exists?(f.size()-sizeof(Header))/sizeof(Annual):0;
 size_t pos=sizeof(Header)+n*sizeof(Annual);
 unsigned skip=0;
 if(n){
  Annual last;
  if(!f.seek(pos-sizeof last)||!get(f,last))return false;
  while(skip<count&&rows[skip].t<=last.t)++skip;
  if(skip>n)return false;
  for(unsigned i=0;i<skip;i++){
   if(!f.seek(pos-(skip-i)*sizeof last)||!get(f,last)||memcmp(&last,rows+i,sizeof last))return false;
  }
 }
 if(skip<count){
  size_t bytes=(count-skip)*sizeof(Annual);
  if(!f.seek(pos)||f.write((uint8_t*)(rows+skip),bytes)!=bytes)return false;
 }
 f.close();f=fs.open(path,FILE_READ);
 if(!headerOK(f,year)||!f.seek(pos-skip*sizeof(Annual)))return false;
 for(unsigned i=0;i<count;i++){
  Annual verify;
  if(!get(f,verify)||memcmp(&verify,rows+i,sizeof verify))return false;
 }
 return true;
}
void scanStep(){
 static AnnualScan scan={};static size_t pos=0,end=0;static uint32_t generation=0;
 unsigned y=scanYear.load();
 if(!y)return;
 if(y==1){
  scan={};pos=0;generation=storage.generation();
  uint32_t start=micros();bool ok=storage.test();
  probeUs=micros()-start;
  if(!ok){scanBad=1;scanYear=0;return;}
  scanYear=2024;return;
 }
 if(generation!=storage.generation()){++scanBad;scanYear=0;pos=0;return;}
 String p=annualPath(y);
 auto& fs=storageFS();
 if(fs.exists(p)){
  File f=fs.open(p,FILE_READ);
  if(!headerOK(f,y))++scan.bad;
  else{
   if(!pos){
    end=f.size();pos=sizeof(Header);
    if((end-pos)%sizeof(Annual))++scan.incomplete;
   }
   if(!f.seek(pos))++scan.bad;
   else{
    for(int i=0;i<32&&pos+sizeof(Annual)<=end;i++){
     Annual r;
     if(f.read((uint8_t*)&r,sizeof r)!=sizeof r){++scan.bad;pos=end;break;}
     scan.inspect(r);pos+=sizeof r;
    }
    if(pos+sizeof(Annual)<=end)return;
   }
  }
 }
 pos=0;scan.last=0;scanBad=scan.bad;scanTorn=scan.incomplete;scanGaps=scan.gaps;scanDup=scan.duplicates;
 scanYear=y<2037?y+1:0;
}
String action183;
struct Retention {
 unsigned year=0,current=0;uint32_t generation=0;size_t pos=0,end=0;
 AnnualScan scan={};uint32_t tick=0;
 bool latched=false;
 void finish(String reason){
  action183=String((long)time(nullptr))+" · Jahr "+String(year)+" · "+String(end)+" B · "+reason;
  year=0;latched=true;
 }
 void step(time_t now){
  if(checking||!cleanup.load()||reading.load()||scanYear.load()||networkPaused())return;
  if(!year&&tick&&millis()-tick<60000)return;
  auto d=sdDiagnostic();auto& fs=storageFS();
  if(!d.ready||!d.readWriteOK||!d.totalBytes||d.usedBytes>d.totalBytes)return;
  unsigned today=dayKey(now).substring(0,4).toInt();
  if(!year){
   tick=millis();
   if(d.usedBytes<d.totalBytes-d.totalBytes/10){
    if(latched&&d.usedBytes<d.totalBytes*89/100&&prefs.putBool("annualLatch",false))latched=false;
    return;
   }
   if(latched)return;
   if(getState().source!="NTP"){action183="Zeit nicht per NTP bestätigt · Löschung gesperrt";return;}
   generation=storage.generation();current=today;end=0;pos=sizeof(Header);scan={};
   for(unsigned y=2024;y<today;y++)if(fs.exists(annualPath(y))){year=y;break;}
   if(!year){finish("Kein abgeschlossenes Loggerjahr verfügbar");return;}
  }
  if(generation!=storage.generation()||current!=today||getState().source!="NTP"){finish("Medium oder Zeit geändert");return;}
  String p=annualPath(year);
  File f=fs.open(p,FILE_READ);
  if(!headerOK(f,year)){finish("Fremde oder ungültige Datei geschützt");return;}
  if(!end)end=f.size();
  if(end<=sizeof(Header)||f.size()!=end||(end-sizeof(Header))%sizeof(Annual)||!f.seek(pos)){finish("Unvollständig oder verändert");return;}
  for(int i=0;i<32&&pos<end;i++){
   Annual a;
   if(!get(f,a)||dayKey(a.t).substring(0,4).toInt()!=int(year)){finish("Prüfung fehlgeschlagen");return;}
   scan.inspect(a);pos+=sizeof a;
  }
  if(pos<end)return;
  f.close();
  bool mmc=d.mode=="sdmmc";
  uint64_t total=mmc?SD_MMC.totalBytes():SD.totalBytes(),used=mmc?SD_MMC.usedBytes():SD.usedBytes();
  if(!candidate183(year,current,used,total,total==d.totalBytes&&!scan.bad&&!scan.duplicates)||!cleanup.load()||reading.load()||networkPaused()||!prefs.putBool("annualLatch",true)){
   finish("Keine sichere Freigabe");return;
  }
  if(!fs.remove(p)){finish("Löschen fehlgeschlagen");return;}
  uint64_t after=mmc?SD_MMC.usedBytes():SD.usedBytes();
  usedPct=after*100/total;
  finish(after<used?"Gelöscht · neu geprüft "+String(usedPct.load())+" %":"Entfernt · Belegung prüfen");
 }
};
// One archive reader, one web consumer. No SD access from public requests.
Annual previewRow={};
std::atomic<bool> previewReady{false};
void restoreStep(uint32_t now){
 static unsigned year=0,oldest=0;
 static size_t cursor=0;
 if(previewReady.load()||reading.load()||networkPaused())return;
 if(!year){
  year=dayKey(now).substring(0,4).toInt();
  oldest=dayKey(now-604800).substring(0,4).toInt();
 }
 if(year<oldest)return;
 Annual a={};
 {
  Lock guard(sdMu);
  File f=storageFS().open(annualPath(year),FILE_READ);
  if(!headerOK(f,year)){--year;cursor=0;return;}
  if(!cursor)cursor=(f.size()-sizeof(Header))/sizeof(Annual);
  for(unsigned k=0;k<12;k++){
   if(!cursor){--year;return;}
   --cursor;
   if(!f.seek(sizeof(Header)+cursor*sizeof(Annual))||!get(f,a)){a.t=0;}
   if(a.t&&a.t<now-604800){year=oldest-1;return;}
   if(a.t&&a.t%3600==0&&a.t<now-now%3600)break;
   a.t=0;
  }
 }
 if(!cursor)--year;
 if(!a.t)return;
 float air=NAN,water=NAN;joinOnline(a.t,air,water);
 for(int i=0;i<2;i++){
  float v=i?water:air;
  if(isfinite(v)&&!a.fields[N+i].count){
   a.fields[N+i].mean=lroundf(v*1000);a.fields[N+i].count=1;
  }
 }
 previewRow=a;previewReady.store(true);
}
void worker(void*){
 Retention retention;retention.latched=prefs.getBool("annualLatch",false);
 unsigned head=0,count=0;
 Bucket bucket={};uint32_t retry=0;
 for(;;){
  vTaskDelay(pdMS_TO_TICKS(40));
  Sample s;
  while(xQueueReceive(inbox,&s,0)==pdTRUE){
   if(s.t<bucket.t){++lost;continue;}
   if(bucket.t&&s.t>=bucket.t+300){
    {
     Lock guard(stateMu);
     for(int i=0;i<2;i++)if(onlineTime[i]>=bucket.t&&onlineTime[i]<bucket.t+300){
      bucket.enabled|=1u<<(N+i);bucket.stats[N+i].add(onlineReading[i]);
     }
    }
    if(count==capacity){head=(head+1)%capacity;--count;++overflow;++lost;}
    Annual& out=ring[(head+count)%capacity];out=bucket.finish();
    {Lock g(stateMu);recent=out;}
    buffered=++count;bucket={};
   }
   bucket.add(s);
  }
  time_t now=time(nullptr);
  if(!validTime(now)||!getState().sd){
   paused=true;if(scanYear.load()){++scanBad;scanYear=0;}continue;
  }
  static uint32_t checked=0;
  if(!checked||millis()-checked>=10000||paused.load()){
   StorageDiag d=sdDiagnostic();
   paused=!d.ready||!d.totalBytes||d.usedBytes>=d.totalBytes;
   usedPct=d.totalBytes?d.usedBytes*100/d.totalBytes:0;checked=millis();
  }
  if(!paused.load()&&!scanYear.load()&&count<2)restoreStep(now);
  if(scanYear.load()&&!networkPaused()){Lock guard(sdMu);scanStep();}
  if(cleanup.load()&&!networkPaused()){
   String msg;
   {Lock guard(sdMu);String before=action183;retention.step(now);if(before!=action183)msg=action183;}
   if(msg.length())event("Jahresarchiv "+msg);
  }
  if(paused.load()||!count||(count<2&&!drain.load())||(retry&&millis()-retry<15000))continue;
  Annual pair[]={ring[head],ring[(head+1)%capacity]};
  int year=dayKey(pair[0].t).substring(0,4).toInt();
  unsigned take=count>1&&dayKey(pair[1].t).substring(0,4).toInt()==year?2:1;
  Lock guard(sdMu);
  if(!getState().sd)continue;
  if(!appendAnnual(pair,take,year)){++errors;retry=millis();continue;}
  head=(head+take)%capacity;count-=take;buffered=count;retry=0;lastWrite=now;
 }
}
void start(){
 cleanup=prefs.getBool("annualClean",false);
 const bool ps=psramFound();
 const uint32_t flags=ps?MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT:MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT;
 unsigned n=capacity183(heap_caps_get_free_size(flags),ps?131072:122880);
 while(n>2&&!ring){
  ring=(Annual*)heap_caps_calloc(n,sizeof(Annual),flags);
  if(ring)capacity=n;
  n/=2;
 }
 if(!ring)ring=fallback;
 inbox=xQueueCreate(12,sizeof(Sample));
 if(!inbox||xTaskCreatePinnedToCore(worker,"archive",12288,nullptr,1,nullptr,0)!=pdPASS){
  if(inbox)vQueueDelete(inbox);
  inbox=nullptr;++errors;
 }
}
}
