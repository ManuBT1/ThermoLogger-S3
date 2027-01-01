#pragma once
#include <stddef.h>
#include <stdint.h>
namespace ota184 {
constexpr size_t ChunkSize=4096;
constexpr uint32_t IdleMs=15000,TotalMs=900000;
inline bool validSize(size_t size,size_t capacity){return size>=65536&&size<=capacity;}
inline bool expired(uint32_t now,uint32_t first,uint32_t progress){
 return uint32_t(now-progress)>=IdleMs||uint32_t(now-first)>=TotalMs;
}
inline bool validChunk(size_t offset,size_t count,size_t size,size_t bytes){
 return offset==count&&count<size&&bytes>0&&bytes<=ChunkSize&&bytes<=size-count;
}
inline bool hex(const char* s,size_t n){
 if(n!=64)return false;
 for(size_t i=0;i<n;++i)if(!((s[i]>='0'&&s[i]<='9')||(s[i]>='a'&&s[i]<='f')||(s[i]>='A'&&s[i]<='F')))return false;
 return true;
}
}
