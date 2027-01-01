#include "annual183.h"
#include <cassert>
using namespace journal;
int main(){
 Header h=header(2026);assert(valid(h)&&h.bytes==332);
 Bucket b={};Sample s={};s.t=602;s.enabled=3;s.value[1]=NAN;
 b.add(s);s.value[0]=-1.25f;b.add(s);
 Annual a=b.finish();assert(valid(a)&&a.t==600&&a.fields[0].mean==-625&&a.fields[0].high==0&&a.fields[0].count==2&&!a.fields[1].count);
 AnnualScan scan={};scan.inspect(a);scan.inspect(a);a.t=1200;scan.inspect(a);a.crc=checksum(a);scan.inspect(a);
 assert(scan.bad==1&&scan.duplicates==1&&scan.gaps==1);
 assert(capacity183(1000000,50000)==288&&!capacity183(100,101));
 assert(!candidate183(2025,2026,89,100,true)&&candidate183(2025,2026,90,100,true));
 assert(!candidate183(2026,2026,90,100,true)&&!candidate183(2025,2026,90,100,false)&&!candidate183(2025,2026,0,0,true));
}
