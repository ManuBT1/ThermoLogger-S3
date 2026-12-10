#pragma once
#include <cstdint>
namespace rtc_policy {
struct Parts {int year=0,month=0,day=0,hour=0,minute=0,second=0;};
inline int bcd(uint8_t v){return (v&15)<=9&&(v>>4)<=9?(v>>4)*10+(v&15):-1;}
inline bool decode(const uint8_t (&r)[7],Parts& p){
 if((r[0]&0x80)||(r[1]&0x80)||(r[2]&0x80)||(r[3]&0xf8)||(r[4]&0xc0)||(r[5]&0x60))return false;
 p.second=bcd(r[0]);p.minute=bcd(r[1]);
 if(r[2]&0x40){int h=bcd(r[2]&0x1f);if(h<1||h>12)return false;p.hour=(h%12)+((r[2]&0x20)?12:0);}else p.hour=bcd(r[2]&0x3f);
 p.day=bcd(r[4]);p.month=bcd(r[5]&0x1f);int year=bcd(r[6]);if(year<0)return false;p.year=2000+year+((r[5]&0x80)?100:0);
 if(r[3]<1||r[3]>7||p.second<0||p.second>59||p.minute<0||p.minute>59||p.hour<0||p.hour>23||p.month<1||p.month>12||p.day<1)return false;
 const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};int max=days[p.month-1];if(p.month==2&&p.year%4==0&&(p.year%100!=0||p.year%400==0))max++;
 return p.day<=max;
}
// -1: waiting, 0: stopped, 1: ticking, 2: unexpected jump. No battery claim.
struct Tick {
 bool known=false;uint32_t epoch=0,ms=0;int result=-1;
 void reset(){known=false;result=-1;}
 int observe(uint32_t t,uint32_t now){
  if(!known){known=true;epoch=t;ms=now;return result=-1;}
  uint32_t elapsed=uint32_t(now-ms);if(t==epoch){if(elapsed>=3000)result=0;return result;}
  int64_t delta=int64_t(t)-epoch;int64_t expected=elapsed/1000;
  result=delta>0&&delta>=expected-3&&delta<=expected+3?1:2;epoch=t;ms=now;return result;
 }
};
}
