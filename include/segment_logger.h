#pragma once
#include "segments183.h"
namespace segment183 {
// Keep closed segments in a bounded queue. Never mix offsets after a card outage.
struct Completed {
 Segment s;
 uint8_t id;
 const char* cause;
};
static Completed pending[52];
static Segment active[13];
static uint8_t head=0,used=0;
static uint32_t lost=0;
static void capture(const Config& c,uint32_t t,float w,float a,float rh,float rawH,const float* ch,const float* dht,const float* ds){
 auto consume=[&](int i,bool enabled,uint32_t source,float correction,float raw,float corrected){
  auto& previous=active[i];
  if(previous.start&&t<previous.start){previous=Segment();++lost;}
  if(previous.start&&(!enabled||previous.split(t,source,correction))){
   const char* why=!enabled?"disabled":previous.source!=source?"replacement":previous.offset!=correction?"offset":"interval";
   if(previous.end>t)previous.end=t;
   if(used<52){
    auto& p=pending[(head+used++)%52];p.s=previous;p.id=i;p.cause=why;
   }else{++lost;logLine("Teilintervall-Puffer voll");}
   previous=Segment();
  }
  if(enabled)previous.sample(t,60*c.interval,source,correction,raw,corrected);
 };
 auto rom=[](const String& r){return journal::hash(r.c_str(),r.length());};
 consume(0,c.waterEnabled,rom(c.waterRom),c.offW,ds[0],w);
 consume(1,c.airEnabled,rom(c.airRom),c.offA,ds[1],a);
 consume(2,c.humidity,0,c.offH,rawH,rh);
 for(int i=0;i<6;i++)consume(i+3,c.extra[i].enabled,rom(c.extra[i].rom),c.extra[i].offset,ds[2+i],ch[i]);
 consume(9,c.dhtIn,c.dhtGenIn,c.offInT,dht[0],ch[6]);
 consume(10,c.dhtIn,c.dhtGenIn,c.offInH,dht[1],ch[7]);
 consume(11,c.dhtOut,c.dhtGenOut,c.offOutT,dht[2],ch[10]);
 consume(12,c.dhtOut,c.dhtGenOut,c.offOutH,dht[3],ch[11]);
}
static void drain(){
 static uint32_t last=0;
 if(!used||journal::paused.load()||millis()-last<100||!getState().sd)return;
 last=millis();
 const auto& item=pending[head];const auto& x=item.s;
 const char* channels[]={"water","air","sht","ds1","ds2","ds3","ds4","ds5","ds6","inT","inRH","outT","outRH"};
 const int i=item.id;
 String path="/segments-"+dayKey(x.start)+".csv";
 char row[128],raw[16]={},adjusted[16]={};
 if(x.count){snprintf(raw,sizeof raw,"%.7g",x.raw/x.count);snprintf(adjusted,sizeof adjusted,"%.7g",x.adjusted/x.count);}
 int n=snprintf(row,sizeof row,"%lu;%lu;%s;%08lx;%lu;%s;%.7g;%s;%s;%s\n",(unsigned long)x.start,(unsigned long)x.end,channels[i],(unsigned long)x.source,(unsigned long)x.count,raw,x.offset,(i==2||i==10||i==12)?"pp":"K",adjusted,item.cause);
 if(n<0||n>112){++lost;logLine("Teilintervall zu lang");}
 else{
  Lock lock(sdMu);
  if(!getState().sd)return;
  if(!calibration::append(storageFS(),path.c_str(),row,"from_utc;to_utc;channel;source;valid;raw;offset;offset_unit;corrected;end_reason\n")){
   storage.fail("Teilintervalle nicht schreibbar");return;
  }
 }
 head=(head+1)%52;--used;
}
}
