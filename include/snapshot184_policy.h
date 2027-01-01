#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
// Version-specific internal journal. Raw secret material never leaves NVS.
namespace snapshot184 {
constexpr size_t MaxBytes=8192;
constexpr uint32_t Magic=0x34385354;
constexpr uint16_t Schema=1;
enum Kind:uint8_t {Text=1,Blob=2,Flag=3};
struct Field {const char* name;Kind kind;uint16_t limit;};
constexpr Field fields[]={
 {"config",Text,3999},{"curves",Text,1400},{"primaryA",Text,32},
 {"primaryW",Text,32},{"kiosk183",Blob,1400},{"feeds183",Blob,128},{"annualClean",Flag,1}
};
constexpr size_t FieldCount=sizeof(fields)/sizeof(fields[0]);
struct Header {
 uint32_t magic,address,created;
 uint16_t schema,bytes;
 uint8_t image[32],digest[32];
 char version[24];
};
struct Entry {uint16_t size;uint8_t kind,present;};
inline bool structure(const uint8_t* bytes,size_t size){
 if(size<sizeof(Header)+FieldCount*sizeof(Entry)||size>MaxBytes)return false;
 Header h;memcpy(&h,bytes,sizeof h);
 if(h.magic!=Magic||h.schema!=Schema||h.bytes!=size||!h.address||
    !h.version[0]||!memchr(h.version,0,sizeof h.version))return false;
 size_t pos=sizeof h;
 for(size_t i=0;i<FieldCount;++i){
  if(size-pos<sizeof(Entry))return false;
  Entry e;memcpy(&e,bytes+pos,sizeof e);pos+=sizeof e;
  if(e.kind!=fields[i].kind||e.present>1||(!e.present&&e.size)||
    (!i&&(!e.present||!e.size))||e.size>fields[i].limit||e.size>size-pos||
    (e.present&&e.kind==Flag&&(e.size!=1||bytes[pos]>1))||
    (e.present&&e.kind==Text&&memchr(bytes+pos,0,e.size))||
    (e.present&&e.kind==Blob&&!e.size))return false;
  pos+=e.size;
 }
 return pos==size;
}
}
