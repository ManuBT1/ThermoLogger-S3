"""Compile the actual replacement handler with a simulated logger and web request."""
from pathlib import Path
import tempfile, subprocess
source = Path('include/sensor_web.h').read_text().split('// Channel numbers')[1]
handler = source[source.index('void replaceSensor()'):]
pre = r'''
#include <cassert>
#include <cmath>
#include <string>
#include "sensor_policy.h"
using String=std::string;
using std::isfinite;
struct Config{
 String waterRom,airRom;
 int measure=5;
 float offW=3,offA=4;
 struct Extra{String rom;int bus=0;float offset=2;}extra[6];
}cfg;
String boundRom(const Config& c,int i){return i==0?c.waterRom:i==1?c.airRom:c.extra[i-2].rom;}
Config getCfg(){return cfg;}
bool auth(){return true;}
int code,selected;
bool discover,fail;
String before,after;
struct Web{
 struct Header{bool startsWith(const char*){return true;}};
 Header header(const char*){return {};}
 String arg(const char*){return "{}";}
 void send(int n,const char*,const char*){code=n;}
}web;
void error(int n,const char*){code=n;}
struct DynamicJsonDocument{
 DynamicJsonDocument(int){}
 struct Field{
  String key;
  int operator|(int){return selected;}
  String operator|(const char*){return key=="from"?before:after;}
 };
 Field operator[](const char* name){return Field{name};}
};
bool deserializeJson(DynamicJsonDocument&,String){return false;}
struct Lock{Lock(int){}};
int stateMu;
uint32_t millis(){return 50000;}
struct Sensors{
 bool busy=false,pending=false;
 int count=1;
 struct Probe{String rom;uint32_t readMs=49999;float value=0;int bus=1;}found[1];
} sensors;
struct State{float w,a,channels[14];}st;
bool saveConfig(const Config& c,int number,String from,String to){
 assert(number==selected&&from==before&&to==after);
 if(fail)return false;
 cfg=c;return true;
}
String rom(int serial){
 uint8_t bytes[]={40,1,2,3,4,5,uint8_t(serial),0};
 bytes[7]=sensor_policy::crc8(bytes,7);
 char text[17];
 for(int i=0;i<8;i++)snprintf(text+i*2,3,"%02X",bytes[i]);
 return text;
}
'''
post = r'''
int main(){
 for(selected=1;selected<=8;selected++){
  cfg=Config();
  cfg.waterRom=rom(1);cfg.airRom=rom(2);
  for(int j=0;j<6;j++)cfg.extra[j].rom=rom(j+3);
  before=rom(selected);after=rom(9);
  auto& probe=sensors.found[0];probe.rom=after;
  fail=true;replaceSensor();assert(code==500&&boundRom(cfg,selected-1)==before);
  fail=false;probe.readMs=1;replaceSensor();assert(code==409);
  probe.readMs=49999;probe.value=NAN;replaceSensor();assert(code==409);
  probe.value=0;after=rom(selected==1?2:1);probe.rom=after;replaceSensor();assert(code==409);
  after=rom(9);probe.rom=after;replaceSensor();assert(code==200);
  for(int j=0;j<8;j++)assert(boundRom(cfg,j)==(j+1==selected?after:rom(j+1)));
  assert(cfg.offW==(selected==1?0:3)&&cfg.offA==(selected==2?0:4));
  for(int j=0;j<6;j++)assert(cfg.extra[j].offset==(selected==j+3?0:2));
  replaceSensor();assert(code==409);
 }
}
'''
with tempfile.TemporaryDirectory() as d:
    cpp = Path(d)/'replacement.cpp'
    cpp.write_text(pre + handler.replace('to.toUpperCase();from.toUpperCase();','') + post)
    subprocess.run(['g++','-std=c++11','-Iinclude',str(cpp),'-o',d+'/check'],check=True)
    subprocess.run([d+'/check'],check=True)
print('All eight replacements, duplicate/stale ROM, stale/invalid values and failed storage passed')
