"""Host exercise of the real NVS snapshot codec with simulated Preferences and partitions."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
root=Path(__file__).resolve().parents[1]
src=r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>
#include <string>
#include <vector>
#include <openssl/sha.h>
struct String:std::string{
 using std::string::string;
 String():std::string(){}
 bool reserve(size_t n){std::string::reserve(n);return true;}
 bool concat(const char*p,size_t n){append(p,n);return true;}
};
enum {PT_STR, PT_BLOB, PT_U8};
struct Item {int kind;std::vector<uint8_t> value;};
struct Preferences{
 std::map<std::string,Item> values;
 int failAfter=-1;
 bool fail(){if(failAfter==0)return true;if(failAfter>0)--failAfter;return false;}
 bool isKey(const char*k){return values.count(k);}
 int getType(const char*k){return values.count(k)?values[k].kind:-1;}
 size_t getBytesLength(const char*k){return getType(k)==PT_BLOB?values[k].value.size():0;}
 size_t getBytes(const char*k,void*p,size_t len){
  if(getBytesLength(k)!=len||!len)return 0;
  memcpy(p,values[k].value.data(),len);return len;
 }
 size_t putBytes(const char*k,const void*p,size_t n){
  if(fail())return 0;
  const uint8_t* v=(const uint8_t*)p;values[k]={PT_BLOB,{v,v+n}};return n;
 }
 String getString(const char*k,const char* def){
  if(getType(k)!=PT_STR)return def;
  auto& v=values[k].value;return String((const char*)v.data(),v.size());
 }
 size_t getString(const char*k,char* p,size_t cap){
  if(getType(k)!=PT_STR)return 0;
  auto& v=values[k].value;if(v.size()+1>cap)return 0;
  memcpy(p,v.data(),v.size());p[v.size()]=0;return v.size()+1;
 }
 size_t putString(const char*k,const String& v){
  if(fail())return 0;
  values[k]={PT_STR,{v.begin(),v.end()}};return v.size();
 }
 uint8_t getUChar(const char*k,uint8_t def){return getType(k)==PT_U8?values[k].value[0]:def;}
 bool getBool(const char*k,bool def){return getType(k)==PT_U8?values[k].value[0]==1:def;}
 size_t putBool(const char*k,bool v){if(fail())return 0;values[k]={PT_U8,{(uint8_t)v}};return 1;}
 bool remove(const char*k){if(fail())return false;return values.erase(k)>0;}
} prefs;
struct esp_partition_t{uint32_t address;uint8_t marker;};
struct esp_app_desc_t{uint8_t app_elf_sha256[32];};
constexpr int ESP_OK=0;
int esp_ota_get_partition_description(const esp_partition_t*p,esp_app_desc_t*d){
 memset(d->app_elf_sha256,p->marker,32);return 0;
}
int mbedtls_sha256_ret(const uint8_t*p,size_t n,uint8_t*d,int){return SHA256(p,n,d)?0:-1;}
bool validTime(time_t t){return t>0;}
static size_t available=1000;
struct nvs_stats_t{size_t free_entries;};
int nvs_get_stats(const char*,nvs_stats_t*s){s->free_entries=available;return 0;}
#include "snapshot184.h"
int main(){
 using namespace snapshot184;
 esp_partition_t current{0x10000,1}, next{0x340000,2};
 const char kiosk[]={1,2,3},feeds[]={4,5,6};
 prefs.putString("config","{adminPass:fake,calSeq:5}");
 prefs.putString("curves","curve");
 prefs.putString("primaryA","0123");
 prefs.putBytes("kiosk183",kiosk,sizeof kiosk);
 prefs.putBytes("feeds183",feeds,sizeof feeds);
 prefs.putBool("annualClean",true);
 prefs.putBool("annualLatch",true);
 Data snap;assert(snap.capture(&current,"1.8.4"));
 assert(snap.match(&current)&&!snap.match(&next));
 assert(snap.write(Key));
 Data loaded;assert(loaded.read(Key)&&loaded.match(&current));
 assert(loaded.config()=="{adminPass:fake,calSeq:5}");
 prefs.values[Key].value.back()^=1;
 assert(!loaded.read(Key));
 assert(snap.write(Key));
 // Capture newer config before manual restoration. Interrupt restoration
 // during each potential key mutation, then apply the undo snapshot.
 for(int i=0;i<8;i++){
  prefs.putString("config","{adminPass:new,calSeq:6}");
  prefs.putString("curves","new curve");
  prefs.putString("primaryA","new ROM A");
  prefs.putString("primaryW","new ROM W");
  prefs.putBytes("kiosk183",feeds,sizeof feeds);prefs.putBytes("feeds183",kiosk,sizeof kiosk);
  prefs.putBool("annualClean",false);
  Data undo;assert(undo.capture(&next,"1.8.5")&&undo.write(Undo));
  prefs.failAfter=i;
  String merged="{adminPass:fake,calSeq:6}";
  bool ok=snap.apply(&merged);
  prefs.failAfter=-1;
  if(ok){
   assert(prefs.getString("config","")==merged);
   assert(prefs.getString("curves","")=="curve");
   assert(!prefs.isKey("primaryW"));
   assert(prefs.getBool("annualClean",false));
  }
  Data persisted;assert(persisted.read(Undo)&&persisted.match(&next)&&persisted.apply());
  assert(prefs.getString("config","")=="{adminPass:new,calSeq:6}");
  assert(prefs.getString("primaryW","")=="new ROM W");
  assert(!prefs.getBool("annualClean",true)&&prefs.getBool("annualLatch",false));
  prefs.remove(Undo);
 }
 available=0;assert(!snap.write(Key));available=1000;
 assert(loaded.read(Key)&&loaded.match(&current)); // failed save preserved old snapshot
 printf("Actual snapshot codec: typed keys, image ID, SHA-256 corruption detection, capacity rejection, and interrupted restore simulation passed.\n");
}
'''
with TemporaryDirectory() as td:
    tmp=Path(td)
    (tmp/'nvs.h').write_text('')
    (tmp/'esp_app_format.h').write_text('')
    (tmp/'test.cpp').write_text(src)
    subprocess.run(['g++','-std=c++11','-Wall','-Werror','-I'+td,'-I'+str(root/'include'),str(tmp/'test.cpp'),'-lcrypto','-o',str(tmp/'test')],check=True)
    subprocess.run([str(tmp/'test')],check=True)
