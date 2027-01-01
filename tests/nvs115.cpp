// Exercise the firmware functions with real ArduinoJson and simulated storage.
#include <ArduinoJson.h>
#include <climits>
#include <ctime>
#define main csvTests
#include "cal115.cpp"
#undef main
using String=std::string;
struct Config {
 float offW=0,offA=0,offH=0,offInT=0,offInH=0,offOutT=0,offOutH=0;
 struct Extra {float offset=0;} extra[6];
} cfg;
Config getCfg(){return cfg;}
void configJson(JsonObject j,const Config& c,bool){
 j["offInT"]=c.offInT;j["offInH"]=c.offInH;j["offOutT"]=c.offOutT;j["offOutH"]=c.offOutH;j["offW"]=c.offW;j["offA"]=c.offA;j["offH"]=c.offH;
 for(auto& x:c.extra)j["ds"+std::to_string(&x-c.extra)]=x.offset;
}
bool configOK=true,clockOK=true,checking=false,stagedConfig=false;
bool validTime(time_t){return clockOK;}
struct Pref {
 String value="{}";
 bool fail=false;
 String stage;
 String getString(const char* key,const char*){return String(key)=="otaStage"?stage:value;}
 size_t putString(const char* key,const String& v){if(fail)return 0;(String(key)=="otaStage"?stage:value)=v;return v.size();}
} prefs;
struct Lock{explicit Lock(int){}};
int stateMu,sdMu;
Disk disk;
Disk& storageFS(){return disk;}
struct State{bool sd;};
State getState(){return {disk.ready};}
#include "config_functions.inc"
int main(){
 Config c;
 checking=true;
 assert(!saveConfig(c)&&!stagedConfig&&prefs.value=="{}"&&prefs.stage.empty());
 String prior=prefs.stage;
 c.offA=1;assert(!saveConfig(c)&&prefs.stage==prior&&prefs.value=="{}");
 c.offA=0;checking=stagedConfig=false;
 clockOK=false;assert(!saveConfig(c,2,"old","new"));clockOK=true;
 prefs.fail=true;assert(!saveConfig(c,2,"old","new"));prefs.fail=false;
 assert(saveConfig(c,2,"old","new"));assert(saveConfig(c));
 flushCalibration();assert(disk.bytes.empty());
 disk.ready=true;prefs.fail=true;flushCalibration();auto swapped=disk.bytes;
 assert(swapped.find("epoch_utc;sequence;channel;old_rom;new_rom\n")==0);
 assert(swapped.find(";1;2;old;new\n")!=String::npos);
 prefs.fail=false;flushCalibration();assert(disk.bytes==swapped);
 disk.ready=false;disk.bytes.clear();prefs.value="{}";
 c.offW=-0.25;c.offA=1;c.extra[5].offset=2;
 clockOK=false;assert(!saveConfig(c)&&prefs.value=="{}");clockOK=true;
 prefs.fail=true;assert(!saveConfig(c)&&cfg.offW==0);prefs.fail=false;
 assert(saveConfig(c));String nv=prefs.value;
 flushCalibration();assert(prefs.value==nv&&disk.bytes.empty());
 cfg=Config();
 DynamicJsonDocument doc(8192);assert(!deserializeJson(doc,prefs.value));
 cfg.offW=doc["offW"];cfg.offA=doc["offA"];cfg.extra[5].offset=doc["ds5"];
 assert(cfg.offW==-0.25&&cfg.extra[5].offset==2);
 assert(saveConfig(cfg));
 disk.ready=true;prefs.fail=true;flushCalibration();auto first=disk.bytes;
 assert(first.find(";1;water;0;-0.25\n")!=String::npos);
 prefs.fail=false;flushCalibration();assert(disk.bytes==first);
 flushCalibration();flushCalibration();flushCalibration();
 assert(disk.bytes.find(";2;air;0;1\n")!=String::npos);
 assert(disk.bytes.find(";3;ds6;0;2\n")!=String::npos);
 assert(std::count(disk.bytes.begin(),disk.bytes.end(),'\n')==4);
 disk.bytes.clear();prefs.value="{}";cfg=Config();c=cfg;
 c.offInT=.5;c.offInH=-3;clockOK=false;assert(!saveConfig(c));clockOK=true;assert(saveConfig(c));
 flushCalibration();flushCalibration();
 assert(disk.bytes.find(";1;dht_in_c;0;0.5\n")!=String::npos);
 assert(disk.bytes.find(";2;dht_in_rh;0;-3\n")!=String::npos);
 disk.ready=false;
 for(int i=0;i<200;i++){
  nv=prefs.value;c.offW=i%2;
  if(!saveConfig(c)){
   assert(i>0&&prefs.value==nv&&cfg.offW!=c.offW);
   std::cout<<"NVS simulation passed: invalid clock, write failure, reboot, replay, unchanged offsets, full buffer\n";
   return 0;
  }
 }
 return 1;
}
