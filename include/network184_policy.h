#pragma once
#include <stdint.h>
#include <stddef.h>
// IPv4 values in network DISPLAY order (a.b.c.d = 0xaabbccdd), independent of
// target endianness and Arduino IPAddress's native uint32_t representation.
namespace network184_policy {
inline bool parse(const char* s,uint32_t& out){
 if(!s||!*s)return false;
 out=0;
 for(unsigned i=0;i<4;i++){
  unsigned v=0,n=0;
  while(*s>='0'&&*s<='9'){if(++n>3)return false;v=v*10+unsigned(*s++-'0');}
  if(!n||v>255)return false;
  out=(out<<8)|v;
  if(i<3){if(*s++!='.')return false;}else if(*s)return false;
 }
 return true;
}
inline bool maskValid(uint32_t m){uint32_t h=~m;return m&&h>=3&&(h&(h+1))==0;}
inline bool unicast(uint32_t a){unsigned first=a>>24;return first>0&&first<224&&first!=127&&a!=0xffffffffu;}
inline bool host(uint32_t a,uint32_t m){return unicast(a)&&(a&~m)!=0&&(a&~m)!=~m;}
inline bool overlap(uint32_t a,uint32_t ma,uint32_t b,uint32_t mb){uint32_t common=ma&mb;return ma&&mb&&((a&common)==(b&common));}
inline bool apOverlap(uint32_t a,uint32_t m){return overlap(a,m,0xc0a80401u,0xffffff00u);}
inline bool staticValid(const char* ip,const char* gateway,const char* mask,const char* dns1,const char* dns2){
 uint32_t a,g,m,d,e;
 if(!parse(ip,a)||!parse(gateway,g)||!parse(mask,m)||!parse(dns1,d)||!maskValid(m)||!unicast(d)||
    !host(a,m)||!host(g,m)||a==g||((a&m)!=(g&m))||apOverlap(a,m))return false;
 // DNS may be on a different subnet; the configured gateway routes it.
 return !dns2||!*dns2||(parse(dns2,e)&&unicast(e));
}
inline uint32_t nextBackoff(uint32_t current){return current>=150000u?300000u:current*2u;}
inline bool due(uint32_t now,uint32_t since,uint32_t wait){return now-since>=wait;}
// RSSI is not proof of connectivity. It is an easily understood diagnostic hint.
inline const char* quality(int dbm){return dbm>=-55?"Sehr gut":dbm>=-67?"Gut":dbm>=-75?"Ausreichend":"Schwach";}
inline unsigned bars(int dbm){return dbm>=-55?4:dbm>=-67?3:dbm>=-75?2:1;}
}
