#include "../include/portal_dns.h"
#include "../include/probation.h"
#include <cassert>
int main(){
 uint8_t ip[]={192,168,4,1};
 uint8_t b[528]={1,2,1,0,0,1,0,0,0,0,0,0,1,'a',0,0,1,0,1};
 for(int i=0;i<19;i++)assert(!portalAnswer(b,i,ip));
 assert(portalAnswer(b,19,ip)==35&&b[7]==1&&!memcmp(b+31,ip,4));
 b[2]=1;b[3]=0;b[16]=28;assert(portalAnswer(b,19,ip)==19&&!b[7]);
 b[2]=1;b[3]=0;b[12]=192;assert(!portalAnswer(b,19,ip));
 Probation p;
 for(uint32_t t=0;t<86400000;t+=1000)assert(!p.sample(t,true));
 assert(p.sample(86400000,true));
 assert(!p.sample(86400001,false));assert(p.remaining(86400001)==86400);
 assert(!p.sample(1,true));assert(!p.sample(100000,true));assert(p.remaining(100000)==86400);
}