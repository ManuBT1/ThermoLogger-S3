#pragma once
#include "snapshot184_policy.h"
#include <memory>
#include <algorithm>
#include <nvs.h>
#include <esp_app_format.h>
namespace snapshot184 {
constexpr const char* Key="ota184snap";
constexpr const char* Undo="ota184undo";
struct Data {
 std::unique_ptr<uint8_t[]> ptr;
 size_t size=0;
 bool alloc(){ptr.reset(new(std::nothrow) uint8_t[MaxBytes]);size=0;return bool(ptr);}
 uint8_t* bytes(){return ptr.get();}
 Header header() const{Header h={};if(size>=sizeof h)memcpy(&h,ptr.get(),sizeof h);return h;}
 // Hash the full snapshot, excluding only the digest field itself.
 bool digest(uint8_t* out){
  if(size<sizeof(Header))return false;
  uint8_t previous[32];size_t offset=offsetof(Header,digest);
  memcpy(previous,bytes()+offset,sizeof previous);memset(bytes()+offset,0,sizeof previous);
  int rc=mbedtls_sha256_ret(bytes(),size,out,0);
  memcpy(bytes()+offset,previous,sizeof previous);
  return rc==0;
 }
 bool verify(){
  uint8_t hash[32];
  return ptr&&structure(bytes(),size)&&digest(hash)&&!memcmp(hash,header().digest,32);
 }
 bool seal(){
  auto h=header();h.bytes=size;memcpy(bytes(),&h,sizeof h);
  uint8_t hash[32];if(!structure(bytes(),size)||!digest(hash))return false;
  memcpy(bytes()+offsetof(Header,digest),hash,sizeof hash);return verify();
 }
 bool match(const esp_partition_t* part){
  esp_app_desc_t desc;
  return verify()&&part&&header().address==part->address&&
    esp_ota_get_partition_description(part,&desc)==ESP_OK&&
    !memcmp(header().image,desc.app_elf_sha256,32);
 }
 bool read(const char* key){
  size_t len=prefs.getBytesLength(key);
  if(!len||len>MaxBytes||!alloc())return false;
  size=prefs.getBytes(key,bytes(),len);
  return size==len&&verify();
 }
 bool write(const char* key){
  if(!verify())return false;
  // Never delete the last snapshot just to make room for a new one.
  nvs_stats_t stats={};
  if(nvs_get_stats(nullptr,&stats)!=ESP_OK||stats.free_entries<(size+31)/32+4)return false;
  if(prefs.putBytes(key,bytes(),size)!=size)return false;
  Data verify;return verify.read(key)&&verify.size==size&&!memcmp(bytes(),verify.bytes(),size);
 }
 bool capture(const esp_partition_t* part,const char* version){
  esp_app_desc_t desc;
  if(!part||!version||strlen(version)>=sizeof(Header::version)||
     esp_ota_get_partition_description(part,&desc)!=ESP_OK||!alloc())return false;
  Header h={};h.magic=Magic;h.schema=Schema;h.address=part->address;
  h.created=validTime(time(nullptr))?(uint32_t)time(nullptr):0;
  strcpy(h.version,version);memcpy(h.image,desc.app_elf_sha256,32);
  memcpy(bytes(),&h,sizeof h);size=sizeof h;
  for(size_t i=0;i<FieldCount;++i){
   const auto& f=fields[i];Entry e={};e.kind=f.kind;e.present=prefs.isKey(f.name);
   if(size+sizeof e>MaxBytes)return false;
   size_t start=size+sizeof e;
   if(e.present){
    if(f.kind==Text){
     if(prefs.getType(f.name)!=PT_STR)return false;
     size_t cap=std::min<size_t>(f.limit+1,MaxBytes-start);
     size_t len=prefs.getString(f.name,reinterpret_cast<char*>(bytes()+start),cap);
     if(!len||len>cap||bytes()[start+len-1]!=0)return false;
     e.size=len-1;
    }else if(f.kind==Blob){
     size_t len=prefs.getBytesLength(f.name);
     if(!len||len>f.limit||start+len>MaxBytes||prefs.getBytes(f.name,bytes()+start,len)!=len)return false;
     e.size=len;
    }else{
     if(prefs.getType(f.name)!=PT_U8||start>=MaxBytes)return false;
     e.size=1;bytes()[start]=prefs.getUChar(f.name,2);if(bytes()[start]>1)return false;
    }
   }
   memcpy(bytes()+size,&e,sizeof e);size=start+e.size;
  }
  return seal();
 }
 // Applying the first field with a monotonic history cursor is done by the caller.
 bool apply(const String* replacement=nullptr){
  if(!verify())return false;
  size_t pos=sizeof(Header);
  for(size_t i=0;i<FieldCount;++i){
   const auto& f=fields[i];Entry e;memcpy(&e,bytes()+pos,sizeof e);pos+=sizeof e;
   if(i==0&&replacement){
    if(prefs.putString(f.name,*replacement)!=replacement->length()||
       prefs.getString(f.name,"")!=*replacement)return false;
   }else if(!e.present){
    if(prefs.isKey(f.name)&&!prefs.remove(f.name))return false;
   }else if(e.kind==Text){
    String v;if(!v.reserve(e.size+1)||!v.concat(reinterpret_cast<const char*>(bytes()+pos),e.size))return false;
    if(prefs.getType(f.name)!=PT_STR||prefs.getString(f.name,"")!=v){
     size_t n=prefs.putString(f.name,v);
     if(n!=v.length()||prefs.getType(f.name)!=PT_STR||prefs.getString(f.name,"")!=v)return false;
    }
   }else if(e.kind==Blob){
    std::unique_ptr<uint8_t[]> old(new(std::nothrow) uint8_t[e.size]);
    if(!old)return false;
    if(prefs.getBytesLength(f.name)!=e.size||prefs.getBytes(f.name,old.get(),e.size)!=e.size||
       memcmp(old.get(),bytes()+pos,e.size)){
     if(prefs.putBytes(f.name,bytes()+pos,e.size)!=e.size||prefs.getBytes(f.name,old.get(),e.size)!=e.size||
        memcmp(old.get(),bytes()+pos,e.size))return false;
    }
   }else if(prefs.getType(f.name)!=PT_U8||prefs.getUChar(f.name,2)!=bytes()[pos]){
    if(!prefs.putBool(f.name,bytes()[pos]==1)||prefs.getUChar(f.name,2)!=bytes()[pos])return false;
   }
   pos+=e.size;
  }
  return true;
 }
 String config(){
  if(!verify())return "";
  Entry e;memcpy(&e,bytes()+sizeof(Header),sizeof e);
  String v;if(!v.reserve(e.size+1)||!v.concat(reinterpret_cast<const char*>(bytes()+sizeof(Header)+sizeof e),e.size))return "";
  return v;
 }
};
}
