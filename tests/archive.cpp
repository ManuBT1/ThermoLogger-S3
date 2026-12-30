#include "../include/archive_core.h"
#include <cassert>
using namespace journal;
int main(){
 Sample a={};a.t=1798761599;a.enabled=3;a.step=5;a.value[0]=4;a.value[1]=NAN;
 a.crc=checksum(a);assert(valid(a));Block b={};b.add(a);
 assert(b.t==1798761000&&b.stats[1].bad==1&&!b.stats[2].bad);
 a.t++;assert(!valid(a));Block c={};a.value[0]=1;c.add(a);a.value[0]=10;c.add(a);
 assert(c.t==1798761600);b.merge(c);assert(b.stats[0].sum==15&&b.stats[0].good==3);
 assert(b.stats[0].low==1&&b.stats[0].high==10);
 assert(!expired(20240229,20260228,2)&&expired(20240229,20260301,2));
 assert(!expired(20261231,20361231,10)&&expired(20261231,20370101,10));
 assert(full(95,100)&&!full(94,100)&&full(0,0));
 assert(pressure(120000,4096)&&pressure(40000,30000)&&!pressure(64000,20000));
}
