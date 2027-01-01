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
 HistoryClock h;uint32_t t=second.t;
 assert(h.due(t));h.finish(t,true,200,true);
 for(unsigned i=1;i<24;i++){
  assert(!h.due(t+900*i));h.finish(t+900*i,false,200,true);
 }
 assert(h.due(t+21600));h.finish(t+21600,true,200,true);
 h.finish(t+22500,false,503,false);assert(h.due(t+22530));
 h.finish(t+22530,true,200,false);assert(h.due(t+23430));
 h.finish(t+23430,true,200,true);assert(!h.due(t+24330));
 assert(backoff(0)==900000&&backoff(1)==30000&&backoff(100)==960000);
}
