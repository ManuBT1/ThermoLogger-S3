#include "../include/network184_policy.h"
#include <cassert>
#include <cstring>
#include <initializer_list>
int main(){
 using namespace network184_policy;
 uint32_t ip;
 assert(parse("192.168.4.1",ip)&&ip==0xc0a80401u);
 for(const char* bad:{"1.2.3","1.2.3.4.5","256.1.1.1","1.2.3.4 ",".1.2.3","1.2.3.4x","01-2.3.4","1.2.300.4","1.2.3.",""})assert(!parse(bad,ip));
 assert(maskValid(0xffff0000u)&&maskValid(0xfffffffcu)&&!maskValid(0xff00ff00u)&&!maskValid(0xffffffffu));
 assert(apOverlap(0xc0a8042au,0xffffff00u));
 assert(apOverlap(0xc0a8002au,0xffff0000u)); // /16 overlaps AP /24
 assert(apOverlap(0xc0a80482u,0xffffff80u)); // AP /24 overlaps STA /25
 assert(!apOverlap(0xc0a80501u,0xffffff00u));
 assert(staticValid("192.168.1.12","192.168.1.1","255.255.255.0","1.1.1.1",""));
 assert(!staticValid("192.168.1.0","192.168.1.1","255.255.255.0","1.1.1.1",""));
 assert(!staticValid("192.168.1.255","192.168.1.1","255.255.255.0","1.1.1.1",""));
 assert(!staticValid("192.168.1.1","192.168.1.1","255.255.255.0","1.1.1.1",""));
 assert(!staticValid("192.168.1.12","192.168.2.1","255.255.255.0","1.1.1.1",""));
 assert(!staticValid("192.168.5.12","192.168.2.1","255.255.0.0","1.1.1.1","")); // overlap
 assert(!staticValid("192.168.1.12","192.168.1.1","255.0.255.0","1.1.1.1",""));
 assert(!staticValid("192.168.1.12","192.168.1.1","255.255.255.0","224.1.2.3",""));
 assert(!staticValid("192.168.1.12","192.168.1.1","255.255.255.0","1.1.1.1","0.0.0.0"));
 uint32_t backoff=15000;
 for(int i=0;i<8;i++)backoff=nextBackoff(backoff);
 assert(backoff==300000);
 assert(!due(5,0xfffffff0u,22));assert(due(6,0xfffffff0u,22));
 assert(bars(-45)==4&&bars(-60)==3&&bars(-72)==2&&bars(-85)==1);
 assert(!strcmp(quality(-55),"Sehr gut"));
}
