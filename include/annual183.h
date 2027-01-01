#pragma once
#include "archive_core.h"
namespace journal {
// Little-endian, Europe/Berlin year boundaries. Timestamps are UTC seconds.
constexpr int Slots=N+2;
struct Field {int32_t low,mean,high;uint32_t count;};
struct Annual {uint32_t t,enabled;Field fields[Slots];uint32_t crc;};
struct Header {uint32_t t,magic,version,bytes,slots,scale,interval,ownerLow,ownerHigh,crc;};
static_assert(sizeof(Annual)==332&&sizeof(Header)==40,"archive ABI");
inline Header header(unsigned year){
 Header h={year,0x33474c54,1,sizeof(Annual),Slots,1000,300,0,0,0};
#ifdef ARDUINO
 uint64_t id=ESP.getEfuseMac();h.ownerLow=uint32_t(id);h.ownerHigh=uint32_t(id>>32);
#endif
 h.crc=checksum(h);return h;
}
struct Bucket {
 uint32_t t,enabled;
 Stat stats[Slots];
 void add(const Sample& s){
  t=s.t-s.t%300;enabled|=s.enabled;
  for(int i=0;i<N;i++)if(s.enabled&(1u<<i))stats[i].add(s.value[i]);
 }
 Annual finish()const{
  Annual a={};a.t=t;a.enabled=enabled;
  for(int i=0;i<Slots;i++){
   const Stat& s=stats[i];
   if(s.good&&s.low>=-2000000&&s.high<=2000000)
    a.fields[i]={int32_t(lround(s.low*1000.)),int32_t(lround(s.sum*1000./s.good)),int32_t(lround(s.high*1000.)),s.good};
  }
  a.crc=checksum(a);return a;
 }
};
inline unsigned capacity183(size_t available,size_t reserve){
 if(available<=reserve)return 0;
 size_t n=(available-reserve)/sizeof(Annual);
 return n>=288?288:unsigned(n);
}
// A preview only. This function never modifies a file.
inline bool candidate183(unsigned year,unsigned current,uint64_t used,uint64_t total,bool verified){
 return verified&&total&&used<=total&&used>=total-total/10&&year>=2024&&year<current;
}
struct AnnualScan {
 uint32_t last,bad,gaps,duplicates,incomplete;
 void inspect(const Annual& a){
  if(!valid(a)||a.t%300){++bad;return;}
  if(last&&a.t<=last){if(a.t==last)++duplicates;else ++bad;return;}
  if(last&&a.t-last>300)gaps+=(a.t-last)/300-1;
  last=a.t;
 }
};
}
