#include "feed_policy.h"
#include <cassert>
int main(){
 setenv("TZ","CET-1CEST,M3.5.0,M10.5.0/3",1);tzset();
 using namespace feeds;
 char a[]="31.12.2026 23:45 Uhr 0,0 ",b[]="01.01.2027 00:00 Uhr  7,2 ",c[]="01.01.2027 00:00 Uhr ---";
 auto first=parseGauge(a),second=parseGauge(b);
 assert(first.t+900==second.t&&first.value==0&&second.value>7);
 assert(!parseGauge(c).t&&!berlin(2026,10,25,2,30)&&!berlin(2026,3,29,2,30));
 assert(accept(first,first.t+604800)&&!accept(first,first.t+604801));
 assert(!accept({first.t,NAN},second.t)&&!accept(second,first.t));
 assert(backoff(0)==900000&&backoff(1)==30000&&backoff(100)==960000);
}
