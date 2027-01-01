#pragma once
#include <stdint.h>
#include <time.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
namespace feeds {
struct Point{uint32_t t;float value;};
inline bool accept(Point p,uint32_t now){
 return p.t<=now&&now-p.t<=604800&&p.t%900==0&&isfinite(p.value)&&p.value>=-90&&p.value<=70;
}
// Without an explicit UTC offset the repeated autumn hour is ambiguous.
// Never turn either a nonexistent or an ambiguous local timestamp into a sample.
inline uint32_t berlin(int y,int m,int d,int h,int minute){
 if(y<2024||y>2037||m<1||m>12||d<1||d>31||h<0||h>23||minute<0||minute>59)return 0;
 uint32_t found=0;
 for(int dst=0;dst<2;dst++){
  tm cal={};cal.tm_year=y-1900;cal.tm_mon=m-1;cal.tm_mday=d;cal.tm_hour=h;cal.tm_min=minute;cal.tm_isdst=dst;
  time_t t=mktime(&cal);tm check={};localtime_r(&t,&check);
  if(check.tm_year==y-1900&&check.tm_mon==m-1&&check.tm_mday==d&&check.tm_hour==h&&check.tm_min==minute){
   if(found&&found!=uint32_t(t))return 0;
   found=t;
  }
 }
 return found;
}
inline Point parseGauge(char* line){
 int y,m,d,h,minute,pos=0;
 if(sscanf(line," %2d.%2d.%4d %2d:%2d %n",&d,&m,&y,&h,&minute,&pos)!=5||!pos)return {};
 char* s=line+pos;
 if(!strncmp(s,"Uhr",3))s+=3;
 while(*s==' '||*s=='|')++s;
 if(char* comma=strchr(s,','))*comma='.';
 char* end=nullptr;float value=strtof(s,&end);
 if(end==s||!isfinite(value)||value< -5||value>50||(*end&&*end!=' '))return {};
 return {berlin(y,m,d,h,minute),value};
}
struct HistoryClock {
 uint32_t completed=0;
 bool due(uint32_t now) const {return !completed||now-completed>=21600;}
 void finish(uint32_t now,bool requested,int status,bool stored){
  if(status!=200||!stored)completed=0;
  else if(requested)completed=now;
 }
};
inline uint32_t backoff(unsigned failures){return failures?30000u<<(failures>5?5:failures-1):900000u;}
}
