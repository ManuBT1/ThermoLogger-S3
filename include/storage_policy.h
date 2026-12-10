#pragma once
#include <cstdint>
#include <cstring>
namespace storage_policy {
struct Pins {const char* name; int clk,cmd,d0;};
constexpr Pins PROFILES[]={{"esps3_re10",42,39,41},{"legacy",39,38,40},{"legacy_swapped",39,40,38}};
struct Attempt {const char* profile;const char* mode;int clk,cmd,d0,cs,mhz;};
inline int profileIndex(const char* name){for(int i=0;i<3;i++)if(!std::strcmp(name,PROFILES[i].name))return i;return -1;}
inline bool validProfile(const char* name){return !std::strcmp(name,"auto")||profileIndex(name)>=0;}
inline int makePlan(const char* mode,const char* profile,int mhz,int clk,int miso,int mosi,int cs,Attempt (&out)[8]){
 int n=0;
 auto add=[&](const char* name,const char* bus,int sck,int cmd,int d0,int select,int speed){out[n++]={name,bus,sck,cmd,d0,select,speed};if(speed!=1)out[n++]={name,bus,sck,cmd,d0,select,1};};
 if(!std::strcmp(mode,"auto")||!std::strcmp(mode,"sdmmc")){
  int index=profileIndex(profile);for(int i=0;i<(index<0?3:1);i++){auto p=PROFILES[index<0?i:index];add(p.name,"sdmmc",p.clk,p.cmd,p.d0,-1,mhz);}
 }
 // Schematic CARD601 pin 2 (DAT3/CS) = GPIO38. No guessed CS pins.
 if(!std::strcmp(mode,"spi")||(!std::strcmp(mode,"auto")&&(!std::strcmp(profile,"auto")||!std::strcmp(profile,"esps3_re10"))))add("esps3_re10","spi",42,39,41,38,mhz>4?4:mhz);
 if(!std::strcmp(mode,"external_spi"))add("external_spi","external_spi",clk,mosi,miso,cs,mhz>4?4:mhz);
 return n;
}
inline bool spiPin(int p){return (p>=8&&p<=18)||p==21||(p>=38&&p<=42)||p==47||p==48;}
inline bool validSpi(int clk,int miso,int mosi,int cs,int led){
 int pins[]={clk,miso,mosi,cs};
 for(int i=0;i<4;i++){if(!spiPin(pins[i])||pins[i]==led)return false;for(int j=0;j<i;j++)if(pins[i]==pins[j])return false;}
 return true;
}
struct Retry {
 uint32_t last=0,wait=5000;
 bool due(uint32_t now)const{return uint32_t(now-last)>=wait;}
 void failed(uint32_t now){last=now;wait=wait<15000?wait*2:30000;}
 void recovered(uint32_t now){last=now;wait=5000;}
};
// Actual production probe, also exercised with a fault-injecting host FS.
template<class FS> const char* probe(FS& fs,const char* path,uint32_t seed){
 if(fs.exists(path))return "Testname bereits vorhanden";
 uint8_t expected[512],actual[512];
 for(unsigned i=0;i<sizeof expected;i++){seed=seed*1664525u+1013904223u;expected[i]=uint8_t(seed>>24);}
 auto out=fs.open(path,"w");if(!out)return "Testdatei nicht schreibbar (voll/Dateisystem/Kontakt)";
 size_t written=out.write(expected,sizeof expected);out.flush();bool writeOK=written==sizeof expected&&out.size()==sizeof expected;out.close();
 const char* error=writeOK?nullptr:"Testdatei unvollständig geschrieben";
 if(!error){auto in=fs.open(path,"r");if(!in)error="Testdatei nicht lesbar";else{if(in.size()!=sizeof expected||in.read(actual,sizeof actual)!=sizeof actual||std::memcmp(expected,actual,sizeof actual))error="Lesedaten stimmen nicht mit Schreibdaten überein";in.close();}}
 bool removed=fs.remove(path);if(!removed&&!error)error="Testdatei nicht löschbar";
 return error;
}
}
