#include "rtc_policy.h"
#include <cassert>
#include <cstdio>
int main(){using namespace rtc_policy;Parts p;uint8_t raw[7]={0x59,0x58,0x23,3,0x09,0x12,0x26};assert(decode(raw,p)&&p.year==2026&&p.month==12&&p.day==9&&p.hour==23&&p.minute==58&&p.second==59);
 raw[2]=0x52;assert(decode(raw,p)&&p.hour==0);raw[2]=0x72;assert(decode(raw,p)&&p.hour==12);raw[2]=0x61;assert(decode(raw,p)&&p.hour==13);raw[2]=0x40;assert(!decode(raw,p));
 raw[2]=0x12;raw[4]=0x29;raw[5]=0x02;raw[6]=0x24;assert(decode(raw,p));raw[6]=0x25;assert(!decode(raw,p));raw[4]=0x31;raw[5]=0x04;assert(!decode(raw,p));raw[4]=0x01;raw[0]=0x6a;assert(!decode(raw,p));raw[0]=0;raw[3]=0;assert(!decode(raw,p));raw[3]=1;raw[5]=0x81;raw[6]=0;assert(decode(raw,p)&&p.year==2100);
 Tick t;assert(t.observe(1000,100)==-1);assert(t.observe(1002,2100)==1);assert(t.observe(1002,6100)==0);assert(t.observe(1006,6100)==1);assert(t.observe(900,8100)==2);assert(t.observe(902,10100)==1);t.reset();assert(t.observe(500,100)==-1);assert(t.observe(500,2000)==-1);assert(t.observe(500,3100)==0);
 t.reset();assert(t.observe(1000,UINT32_MAX-1000)==-1);assert(t.observe(1002,1000)==1);
 puts("rtc_test: OK (BCD/calendar, 12/24h, malformed data, tick/stall/jump/reset/wraparound)");
}
