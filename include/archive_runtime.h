#pragma once
#include "archive_core.h"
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
 flushSeconds=c.interval<5?60*c.interval:300;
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
// Every committed record is checked after close. A torn tail is overwritten in place.
template<class T> bool put(const String& p,size_t index,T& r){
 r.crc=checksum(r);
 auto& fs=storageFS();
 File f=fs.open(p,fs.exists(p)?"r+":"w+");
 size_t pos=index*sizeof(T);
 if(!f||f.size()<pos||f.size()>pos+sizeof(T)||!f.seek(pos))return false;
 if(f.write((uint8_t*)&r,sizeof r)!=sizeof r)return false;
 f.close();f=fs.open(p,FILE_READ);T v;
 return f&&f.seek(pos)&&f.read((uint8_t*)&v,sizeof v)==sizeof v&&!memcmp(&r,&v,sizeof r);
}
template<class T> bool get(File& f,T& r){
 return f.read((uint8_t*)&r,sizeof r)==sizeof r&&valid(r);
}
struct Writer {
 String day;size_t rows=0;uint32_t last=0;
 bool append(Sample& s){return appendBatch(&s,1);}
 // Replay a verified prefix after a short write. Never replace an unrelated row.
 bool appendBatch(Sample* batch,size_t count){
  if(!count)return true;
  Sample& s=batch[0];
  String d=dayKey(s.t),p=path(d,'r');
  if(day!=d){
   if(storageFS().exists(path(d,'d')))return false;
   File f=storageFS().open(p,FILE_READ);rows=f?f.size()/sizeof s:0;last=0;
   if(rows){Sample prev;if(!f.seek((rows-1)*sizeof s)||!get(f,prev))return false;last=prev.t;}
   day=d;
  }
  size_t skip=0;
  for(size_t i=0;i<count;i++){
   if(dayKey(batch[i].t)!=d||(i&&batch[i].t<=batch[i-1].t))return false;
   batch[i].crc=checksum(batch[i]);
   if(batch[i].t<=last)++skip;
  }
  if(skip>rows)return false;
  auto& fs=storageFS();
  File f=fs.open(p,fs.exists(p)?"r+":"w+");
  if(!f||f.size()<rows*sizeof s||f.size()>=(rows+1)*sizeof s)return false;
  if(skip){
   if(!f.seek((rows-skip)*sizeof s))return false;
   for(size_t i=0;i<skip;i++){
    Sample v;if(!get(f,v)||memcmp(&v,batch+i,sizeof v))return false;
   }
  }
  if(skip==count)return true;
  size_t bytes=(count-skip)*sizeof s;
  if(!f.seek(rows*sizeof s))return false;
  day="";
  if(f.write(reinterpret_cast<uint8_t*>(batch+skip),bytes)!=bytes)return false;
  f.close();f=fs.open(p,FILE_READ);
  if(!f||!f.seek(rows*sizeof s))return false;
  for(size_t i=skip;i<count;i++){
   Sample v;if(!get(f,v)||memcmp(&v,batch+i,sizeof v))return false;
  }
  day=d;rows+=count-skip;last=batch[count-1].t;return true;
 }
};
// Incremental replay. A ten-minute record commits its raw cursor and rolling checksum.
struct Fold {
 String day;Block bucket={},daily={};uint32_t pos=0,chain=0,blocks=0,tenHash=0,last=0;
 bool commit(){
  if(!bucket.count)return true;
  bucket.source=pos;bucket.chain=chain;
  if(!put(path(day,'t'),blocks,bucket))return false;
  tenHash=hash(&bucket,sizeof bucket,tenHash);daily.merge(bucket);++blocks;bucket={};return true;
 }
 bool openDay(const String& d){
  *this=Fold();day=d;
  File f=storageFS().open(path(d,'t'),FILE_READ);
  while(f&&f.available()>=int(sizeof(Block))){
   Block b;if(!get(f,b)||b.source!=pos+b.count||dayKey(b.t)!=d||b.t<=last)return false;
   pos=b.source;chain=b.chain;last=b.t+599;daily.merge(b);++blocks;tenHash=hash(&b,sizeof b,tenHash);
  }
  return true;
 }
 bool run(time_t now){
  File f=storageFS().open(path(day,'r'),FILE_READ);
  if(!f||pos*sizeof(Sample)>f.size()||!f.seek(pos*sizeof(Sample)))return false;
  for(int i=0;i<32&&f.available()>=int(sizeof(Sample));i++){
   Sample s;if(!get(f,s)||s.t<=last||dayKey(s.t)!=day)return false;
   if(bucket.count&&s.t>=bucket.t+600&&!commit())return false;
   bucket.add(s);chain=hash(&s,sizeof s,chain);++pos;last=s.t;
  }
  if(f.available()>=int(sizeof(Sample)))return true;
  if(day<dayKey(now)){
   if(f.available()||!commit()||!daily.count)return false;
   daily.t=dayStart(day);daily.source=blocks;daily.chain=tenHash;
   if(!put(path(day,'d'),0,daily))return false;
   day="";
  }
  return true;
 }
};
// Verify the complete source in bounded chunks before expiring either tier.
struct Verify {
 String day;uint32_t pos=0,chain=0;bool raw=false;
 bool run(int today){
  auto& fs=storageFS();String p=path(day,raw?'r':'t');
  File f=fs.open(p,FILE_READ);size_t size=raw?sizeof(Sample):sizeof(Block);
  if(!f||!f.size()||f.size()%size||!f.seek(pos*size))return false;
  for(int i=0;i<32&&f.available();i++){
   if(raw){Sample s;if(!get(f,s))return false;chain=hash(&s,sizeof s,chain);}
   else{Block b;if(!get(f,b))return false;chain=hash(&b,sizeof b,chain);}
   ++pos;
  }
  if(f.available())return true;
  f.close();
  File summary=fs.open(path(day,'d'),FILE_READ);Block d;
  if(!summary||!get(summary,d)||summary.available()||dayKey(d.t)!=day)return false;
  if(raw){
   File ten=fs.open(path(day,'t'),FILE_READ);Block b={};uint32_t h=0,n=0;
   if(!ten)return false;
   while(ten.available()){if(!get(ten,b)||++n>150)return false;h=hash(&b,sizeof b,h);}
   if(n!=d.source||h!=d.chain||pos!=b.source||chain!=b.chain||pos!=d.count)return false;
  }else if(pos!=d.source||chain!=d.chain||fs.exists(path(day,'r')))return false;
  if(cleanup&&!reading&&expired(dateNum(day),today,raw?2:10)&&!fs.remove(p))return false;
  day="";return true;
 }
};
void worker(void*){
 static Writer writer;static Fold live,old;static Verify verify;
 // Allocate once. On small heaps fall back to verified single-record writes.
 Sample single;
 Sample* batch=static_cast<Sample*>(malloc(60*sizeof(Sample)));
 const unsigned capacity=batch?60:1;
 if(!batch)batch=&single;
 unsigned count=0;uint32_t first=0,retry=0;
 uint32_t generation=~0u,checked=0,scan=0;time_t cursor=VALID_EPOCH;
 for(;;){
  vTaskDelay(pdMS_TO_TICKS(40));
  time_t now=time(nullptr);
  Sample next;
  while(count<capacity&&xQueuePeek(inbox,&next,0)==pdTRUE){
   if(count&&dayKey(batch[0].t)!=dayKey(next.t))break;
   xQueueReceive(inbox,&next,0);
   if(count&&next.t<=batch[count-1].t){++lost;continue;}
   if(!count)first=millis();
   batch[count++]=next;buffered=count;
  }
  if(!validTime(now)||!getState().sd){paused=true;continue;}
  Lock guard(sdMu);
  if(!getState().sd)continue;
  auto& fs=storageFS();
  if(generation!=storage.generation()){
   writer=Writer();live=Fold();old=Fold();verify=Verify();cursor=VALID_EPOCH;
   if(!fs.exists("/arc1")&&!fs.mkdir("/arc1")){paused=true;++errors;continue;}
   generation=storage.generation();checked=0;
  }
  if(!checked||uint32_t(millis()-checked)>60000){
   bool mmc=sdDiagnostic().mode=="sdmmc";
   uint64_t total=mmc?SD_MMC.totalBytes():SD.totalBytes(),used=mmc?SD_MMC.usedBytes():SD.usedBytes();
   paused=full(used,total);usedPct=total?used*100/total:100;checked=millis();
  }
  String today=dayKey(now);
  if(!paused){
   bool wrote=false;
   if(count&&(drain.load()||count==capacity||dayKey(batch[0].t)!=today||
     uint32_t(millis()-first)>=flushSeconds.load()*1000u)){
    if(retry&&uint32_t(millis()-retry)<15000)continue;
    if(!writer.appendBatch(batch,count)){
     ++errors;retry=millis();
     if(writer.day==dayKey(batch[0].t)&&writer.last>=batch[0].t){
      // A backward clock correction can overlap existing records. Preserve newer rows.
      unsigned stale=0;
      while(stale<count&&batch[stale].t<=writer.last)++stale;
      lost+=stale;count-=stale;buffered=count;
      memmove(batch,batch+stale,count*sizeof(Sample));
     }
     continue;
    }
    wrote=true;retry=0;lastWrite=now;count=0;buffered=0;
    if(uxQueueMessagesWaiting(inbox))continue;
   }
   if(live.day.length()&&live.day!=today){
    if(!live.run(now)){++errors;live.day="";}
   }else if(writer.day==today&&(wrote||!live.day.length())){
    if((live.day.isEmpty()&&!live.openDay(today))||!live.run(now)){++errors;live.day="";}
   }else if(live.day.length()&&live.last<writer.last){
    if(!live.run(now)){++errors;live.day="";}
   }
   if(old.day.length()){if(!old.run(now)){++errors;old.day="";}continue;}
  }
  if(verify.day.length()){
   if(!cleanup||reading)verify=Verify();
   else if(!verify.run(dateNum(today))){++errors;verify=Verify();}
   continue;
  }
  if(uint32_t(millis()-scan)<250)continue;
  scan=millis();String d=dayKey(cursor);
  if(d>=today){cursor=VALID_EPOCH;continue;}
  cursor=nextDay(cursor);
  if(d==live.day||(d==writer.day&&d==today))continue;
  bool raw=fs.exists(path(d,'r'));
  File check=fs.open(path(d,'d'),FILE_READ);
  bool done=check&&check.size()==sizeof(Block);check.close();
  if(!done){
   if(raw&&!paused&&!old.openDay(d)){++errors;old.day="";}
  }else if(cleanup&&!reading&&expired(dateNum(d),dateNum(today),raw?2:10)&&(raw||fs.exists(path(d,'t')))){
   verify=Verify();verify.day=d;verify.raw=raw;
  }
 }
}
void start(){
 cleanup=prefs.getBool("arcClean",false);
 inbox=xQueueCreate(12,sizeof(Sample));
 if(!inbox||xTaskCreatePinnedToCore(worker,"archive",12288,nullptr,1,nullptr,0)!=pdPASS){
  if(inbox)vQueueDelete(inbox);
  inbox=nullptr;++errors;
 }
}
}
