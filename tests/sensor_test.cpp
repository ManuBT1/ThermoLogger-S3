#include "config.h"
#include <cassert>
#include <cstdio>
String rom(int serial){uint8_t a[8]={0x28,1,2,3,4,5,uint8_t(serial),0};a[7]=sensor_policy::crc8(a,7);char s[17];for(int i=0;i<8;i++)snprintf(s+2*i,3,"%02X",a[i]);return s;}
int main(){
 String first=rom(6);assert(sensor_policy::valid(first.c_str()));uint8_t out[8];assert(sensor_policy::parse(first.c_str(),out)&&out[6]==6);String lower=first;for(char& x:lower)if(x>='A'&&x<='F')x+=32;assert(sensor_policy::same(lower.c_str(),first.c_str()));assert(!sensor_policy::valid("2800000000000000")&&!sensor_policy::valid("not-a-rom"));
 Config c;c.apPass="abcdefgh";c.adminPass="abcdefghijk";
 for(int i=0;i<6;i++)c.extra[i]=ExtraSensorConfig(true,i%2,rom(i+20),String(32,'x'),.25f);
 c.probeColors[0]=0;c.probeColors[3]=0x123456;c.probeColors[7]=0xffffff;
 DynamicJsonDocument j(8192);configJson(j.to<JsonObject>(),c,true);assert(!j.overflowed());Config result;assert(updateConfig(j.as<JsonObjectConst>(),result));assert(result.extra[5].rom==rom(25)&&result.extra[5].offset==.25f);
 assert(result.probeColors[0]==0&&result.probeColors[1]==-1&&result.probeColors[3]==0x123456&&result.probeColors[7]==0xffffff);
 j["probeColors"][2]=16777216;Config invalid=result;assert(!updateConfig(j.as<JsonObjectConst>(),invalid));
 j.remove("probeColors");Config legacy;assert(updateConfig(j.as<JsonObjectConst>(),legacy)&&legacy.probeColors[3]==-1);
 j["extraSensors"][1]["rom"]=rom(20);Config bad=result;assert(!updateConfig(j.as<JsonObjectConst>(),bad));
 configJson(j.to<JsonObject>(),c,true);j["waterRom"]=rom(20);bad=result;assert(!updateConfig(j.as<JsonObjectConst>(),bad));
 configJson(j.to<JsonObject>(),c,true);j["extraSensors"][0]["name"]="";bad=result;assert(!updateConfig(j.as<JsonObjectConst>(),bad));
 configJson(j.to<JsonObject>(),c,true);j["extraSensors"][0]["rom"]="2800000000000000";bad=result;assert(!updateConfig(j.as<JsonObjectConst>(),bad));
 configJson(j.to<JsonObject>(),c,true);j["extraSensors"].as<JsonArray>().remove(5);bad=result;assert(!updateConfig(j.as<JsonObjectConst>(),bad));
 puts("sensor_test: OK (ROM family/CRC/case, six named channels, duplicate/primary conflict, malformed settings)");
}
