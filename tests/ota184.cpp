#include "ota184_policy.h"
#include "snapshot184_policy.h"
#include "probation.h"
#include <cassert>
#include <cstdio>
#include <vector>
int main(){
 using namespace ota184;
 assert(!validSize(65535,0x330000)&&validSize(65536,0x330000));
 assert(!validSize(0x330001,0x330000)&&validSize(0x330000,0x330000));
 assert(validChunk(0,0,65536,4096)&&validChunk(65535,65535,65536,1));
 assert(!validChunk(0,0,65536,4097)&&!validChunk(1,0,65536,1));
 assert(!validChunk(0,16,65536,16)&&!validChunk(65536,65536,65536,1));
 assert(!validChunk(0,0,65536,0)&&!validChunk(65535,65535,65536,2));
 uint32_t first=0xfffff000u;
 assert(!expired(first+14999,first,first));
 assert(expired(first+15000,first,first));
 assert(expired(first+TotalMs,first,first+TotalMs-1));
 assert(hex("0123456789abcdef0123456789abcdef0123456789ABCDEF0123456789abcdef",64));
 assert(!hex("x123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef",64));
 assert(!hex("12",2));
 Probation p;assert(!p.sample(first,true));
 for(uint32_t t=5000;t<Probation::day;t+=5000)assert(!p.sample(first+t,true));
 assert(p.sample(first+Probation::day,true));
 assert(!p.sample(first+Probation::day+1,false));
 assert(p.remaining(first+Probation::day+1)==86400);
 using namespace snapshot184;
 std::vector<uint8_t> v(sizeof(Header),0);
 for(size_t i=0;i<FieldCount;i++){
  Entry e={0,(uint8_t)fields[i].kind,0};
  if(i==0){e.size=2;e.present=1;}
  auto begin=reinterpret_cast<const uint8_t*>(&e);
  v.insert(v.end(),begin,begin+sizeof e);
  if(i==0){v.push_back('{');v.push_back('}');}
 }
 Header h={};h.magic=Magic;h.schema=Schema;h.address=0x10000;h.bytes=v.size();strcpy(h.version,"1.8.4");
 memcpy(v.data(),&h,sizeof h);
 assert(structure(v.data(),v.size()));
 assert(!structure(v.data(),v.size()-1));
 v[sizeof h+offsetof(Entry,present)]=0;assert(!structure(v.data(),v.size()));
 v[sizeof h+offsetof(Entry,present)]=1;assert(structure(v.data(),v.size()));
 v[sizeof h+offsetof(Entry,kind)]=Blob;assert(!structure(v.data(),v.size()));
 v[sizeof h+offsetof(Entry,kind)]=Text;
 v[sizeof h+sizeof(Entry)]=0;assert(!structure(v.data(),v.size()));
 puts("OTA 1.8.4 chunk bounds, expiry, SHA syntax, snapshot schema and 24h probation policies passed.");
}
