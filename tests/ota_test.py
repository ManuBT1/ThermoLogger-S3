"""Exercise rescue multipart callbacks on a host with simulated flash, plus the 1.8.4 transfer policies."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
src=(Path(__file__).resolve().parents[1]/'include/ota_runtime.h').read_text()
sim=r'''
#include <cassert>
bool networkPaused(){return true;}
namespace net183 {int started=0;bool expired(int,int,bool){return false;}bool backup(){return true;}void record(const char*){}}
#include <cstdio>
#include <string>
#include <cstring>
#include <openssl/sha.h>
struct String:std::string{
 using std::string::string;
 String():std::string(){}
 String(size_t n):std::string(std::to_string(n)){}
 void toLowerCase(){}
 long toInt(){return atol(c_str());}
};
void event(const std::string&){}
enum {UPLOAD_FILE_START,UPLOAD_FILE_WRITE,UPLOAD_FILE_END,UPLOAD_FILE_ABORTED};
using esp_ota_handle_t=int;
struct esp_partition_t{size_t size=0x330000;const char* label="ota_1";} dest;
int commits=0,begins=0,aborts=0,fail=0;
bool authorized=true,ready=true,restartRequested=false;
unsigned restartAt;unsigned millis(){return 0;}
struct Part{int status;String name="firmware";uint8_t *buf;size_t currentSize;} part;
struct Web{
 String sum,bytes="65536";
 Part& upload(){return part;}
 bool authenticate(const char*,const char*){return authorized;}
 String header(std::string k){return k=="X-SHA256"?sum:bytes;}
 void send(int,const char*,std::string){}
} web;
struct Config{String adminPass="pw";};
Config getCfg(){return {};}
bool adminCredentials(){return authorized;}
bool auth(){return authorized;}
bool canUpdate(){return ready;}
void error(int,const char*){}
const int ESP_OK=0;
esp_partition_t* esp_ota_get_next_update_partition(void*){return &dest;}
void esp_ota_abort(int){aborts++;}
int esp_ota_begin(const esp_partition_t*,size_t,int*){begins++;return fail==1;}
int esp_ota_write(int,uint8_t*,size_t){return fail==2;}
int esp_ota_end(int){return fail==3;}
int esp_ota_set_boot_partition(const esp_partition_t*){commits++;return 0;}
using mbedtls_sha256_context=SHA256_CTX;
void mbedtls_sha256_init(SHA256_CTX*){}
void mbedtls_sha256_free(SHA256_CTX*){}
int mbedtls_sha256_starts_ret(SHA256_CTX*c,int){return !SHA256_Init(c);}
int mbedtls_sha256_update_ret(SHA256_CTX*c,uint8_t*d,size_t n){return !SHA256_Update(c,d,n);}
int mbedtls_sha256_finish_ret(SHA256_CTX*c,uint8_t*d){return !SHA256_Final(d,c);}
'''
sim+=src[src.index('const char family'):src.index('bool trial=')]
sim+=src[src.index('String hexDigest'):src.index('bool checkLoader')]
sim+='#define TL_RESCUE\n'
sim+=src[src.index('struct Upload'):src.index('#ifndef TL_RESCUE\nbool otaTransferring')]
sim+=src[src.index('#else\nvoid otaWebUpload(){')+len('#else\n'):src.index('#endif\nvoid handleWeb')]
sim+=r'''
void emit(int status){part.status=status;otaWebUpload();}
int main(){
 uint8_t bytes[65536]={},sha[32];
 for(int i=0;i<13;i++){
  update.stop();update=Upload();commits=begins=aborts=0;
  authorized=i!=0;ready=i!=1;fail=i>=2&&i<=4?i-1:0;
  memcpy(bytes+1020,family,sizeof family);
  if(i==5)bytes[1020]='?';
  SHA256(bytes,sizeof bytes,sha);web.sum=hexDigest(sha);
  if(i==6)web.sum[0]='z';
  web.bytes=i==7?"9999999":"65536";
  emit(UPLOAD_FILE_START);
  if(i<2||i==7)assert(begins==0);
  for(unsigned n=0;n<(i==8?63:64);n++){
   part.buf=bytes+n*1024;part.currentSize=1024;emit(UPLOAD_FILE_WRITE);
  }
  if(i==9)emit(UPLOAD_FILE_WRITE);
  emit(i==10?UPLOAD_FILE_ABORTED:UPLOAD_FILE_END);
  if(i==11)emit(UPLOAD_FILE_START);
  assert(!commits);otaWebUploadResult();assert(commits==(i==12));
 }
 puts("OTA OK: 12 negative cases and valid image with split marker");
}
'''
with TemporaryDirectory() as tmp:
    path=Path(tmp)/'test.cpp'
    path.write_text(sim)
    subprocess.run(['g++','-std=c++11','-Wno-deprecated-declarations',str(path),'-lcrypto','-o',tmp+'/test'],check=True)
    subprocess.run([tmp+'/test'],check=True)

root=Path(__file__).resolve().parents[1]
with TemporaryDirectory() as tmp:
    exe=Path(tmp)/'test'
    subprocess.run(['g++','-std=c++11','-Wall','-Werror','-I'+str(root/'include'),
                    str(root/'tests'/'ota184.cpp'),'-o',str(exe)],check=True)
    subprocess.run([exe],check=True)
