#pragma once
#include <stdint.h>
#include <stddef.h>
#include <cmath>
#include <cstring>
namespace journal {
constexpr int N=18;
struct Sample {
 uint32_t t,enabled,step;
 float value[N],offset[13],original[13];
 uint32_t crc;
};
struct Stat {
 double sum;
 float low,high;
 uint32_t good,bad;
 void add(float x){
  if(!std::isfinite(x)){++bad;return;}
  if(!good||x<low)low=x;
  if(!good||x>high)high=x;
  sum+=x;++good;
 }
 void merge(const Stat& x){
  if(x.good){
   if(!good||x.low<low)low=x.low;
   if(!good||x.high>high)high=x.high;
   sum+=x.sum;good+=x.good;
  }
  bad+=x.bad;
 }
};
struct Block {
 Stat stats[N];
 uint32_t t,count,source,chain,seconds,crc;
 void add(const Sample& s){
  if(!count)t=s.t-s.t%600;
  for(int i=0;i<N;i++)if(s.enabled&(1u<<i))stats[i].add(s.value[i]);
  ++count;seconds+=s.step;
 }
 void merge(const Block& b){
  if(!count)t=b.t;
  for(int i=0;i<N;i++)stats[i].merge(b.stats[i]);
  count+=b.count;seconds+=b.seconds;
 }
};
inline uint32_t hash(const void* ptr,size_t n,uint32_t h=2166136261u){
 auto p=static_cast<const uint8_t*>(ptr);
 while(n--)h=(h^*p++)*16777619u;
 return h;
}
template<class T> uint32_t checksum(const T& r){return hash(&r,offsetof(T,crc));}
template<class T> bool valid(const T& r){return r.t&&checksum(r)==r.crc;}
inline bool expired(int date,int today,int years){return date+years*10000<today;}
inline bool pressure(size_t freeBytes,size_t largest){return freeBytes<48000||largest<16384;}
inline bool full(uint64_t used,uint64_t total){return !total||used>=total-total/20;}
}
