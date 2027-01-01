#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include "board_pins.h"
#include "storage_policy.h"
#include "sensor_policy.h"
#include "network184_policy.h"
struct ExtraSensorConfig {bool enabled;int bus;String rom,name;float offset;ExtraSensorConfig(bool en=false,int b=0,String r="",String n="",float off=0):enabled(en),bus(b),rom(r),name(n),offset(off){}};
struct Config {
 // RGB per logical DS18B20 slot. -1 follows the current browser theme.
 int probeColors[8]={-1,-1,-1,-1,-1,-1,-1,-1};
 String waterName="Fühler 1",airName="Fühler 2";
 bool waterEnabled=true,airEnabled=true;
 String waterRom,airRom;
 ExtraSensorConfig extra[sensor_policy::EXTRA_COUNT];
 String sdMode="auto",sdProfile=DEFAULT_SD_PROFILE,rgbType="SK6812_RGB",rgbOrder="GRB";
 int sdMHz=10,spiClk=12,spiMiso=13,spiMosi=11,spiCs=10,rgbPin=DEFAULT_RGB_PIN,rgbBrightness=32;
 int measure=5, interval=10, alarmDelay=5;
 float offW=0,offA=0,offH=0,volume=0,target=6,cop=3,airWarn=2,airFrost=0,waterWarn=4,waterCritical=2,waterFrost=.5,waterHyst=.5,airHyst=1;
 bool humidity=false,rgb=true,ntp=true,ota=false,mqtt=false,predAlarm=true;
 String name="ThermoLogger-S3",apPass,adminPass,mode="ap",ssid,wifiPass,broker,mqttUser,mqttPass,topic="thermologger";
 String ipMode="dhcp",ip,gateway,mask,dns1,dns2;
 bool dhtIn=false,dhtOut=false,webOta=false,haControl=false;
 float offInT=0,offInH=0,offOutT=0,offOutH=0;
 int dhtGenIn=0,dhtGenOut=0;
 String inside="Innen",outside="Außen",displayOrder="ABCDEFGHIJKLMNOPQRSTUVWXY";
 int dashboard=33554431,statistics=262143;
 int port=1883;
};
inline void colorJson(JsonObject j,const Config& c){
 JsonArray colors=j.createNestedArray("probeColors");
 for(int color:c.probeColors)colors.add(color);
}
inline void configJson(JsonObject j,const Config& c,bool secrets){
 colorJson(j,c);
 j["waterName"]=c.waterName;j["airName"]=c.airName;j["waterEnabled"]=c.waterEnabled;j["airEnabled"]=c.airEnabled;
 j["waterRom"]=c.waterRom;j["airRom"]=c.airRom;
 JsonArray extra=j.createNestedArray("extraSensors");for(const auto& s:c.extra){JsonObject x=extra.createNestedObject();x["enabled"]=s.enabled;x["bus"]=s.bus;x["rom"]=s.rom;x["name"]=s.name;x["offset"]=s.offset;}
#define PUT(x) j[#x]=c.x
 PUT(sdMode);PUT(sdProfile);PUT(sdMHz);PUT(spiClk);PUT(spiMiso);PUT(spiMosi);PUT(spiCs);PUT(rgbPin);PUT(rgbType);PUT(rgbOrder);PUT(rgbBrightness);
 PUT(measure);PUT(interval);PUT(alarmDelay);PUT(offW);PUT(offA);PUT(offH);PUT(volume);PUT(target);PUT(cop);PUT(airWarn);PUT(airFrost);PUT(waterWarn);PUT(waterCritical);PUT(waterFrost);PUT(waterHyst);PUT(airHyst);PUT(humidity);PUT(rgb);PUT(ntp);PUT(ota);PUT(mqtt);PUT(predAlarm);PUT(name);PUT(mode);PUT(ssid);PUT(ipMode);PUT(ip);PUT(gateway);PUT(mask);PUT(dns1);PUT(dns2);PUT(broker);PUT(mqttUser);PUT(topic);PUT(port);PUT(dhtIn);PUT(dhtOut);PUT(offInT);PUT(offInH);PUT(offOutT);PUT(offOutH);PUT(dhtGenIn);PUT(dhtGenOut);PUT(webOta);PUT(haControl);PUT(inside);PUT(outside);PUT(displayOrder);PUT(dashboard);PUT(statistics);
 if(secrets){PUT(apPass);PUT(adminPass);PUT(wifiPass);PUT(mqttPass);}
#undef PUT
}
inline bool updateConfig(JsonObjectConst j,Config& c){
 if(j.containsKey("probeColors")){
  JsonArrayConst colors=j["probeColors"].as<JsonArrayConst>();
  if(colors.size()!=8)return false;
  for(int i=0;i<8;i++){
   if(!colors[i].is<int>())return false;
   int color=colors[i].as<int>();
   if(color< -1||color>0xffffff)return false;
   c.probeColors[i]=color;
  }
 }
 if(j.containsKey("extraSensors")){
  if(!j["extraSensors"].is<JsonArrayConst>())return false;JsonArrayConst a=j["extraSensors"].as<JsonArrayConst>();if(a.size()!=sensor_policy::EXTRA_COUNT)return false;
  for(int i=0;i<sensor_policy::EXTRA_COUNT;i++){if(!a[i].is<JsonObjectConst>())return false;auto x=a[i].as<JsonObjectConst>();if(!x["enabled"].is<bool>()||!x["bus"].is<int>()||!x["rom"].is<String>()||!x["name"].is<String>()||!x["offset"].is<float>())return false;c.extra[i]={x["enabled"].as<bool>(),x["bus"].as<int>(),x["rom"].as<String>(),x["name"].as<String>(),x["offset"].as<float>()};}
 }
#define GET(x) if(j.containsKey(#x)){if(!j[#x].is<decltype(c.x)>())return false;c.x=j[#x].as<decltype(c.x)>();}
 GET(waterName);GET(airName);GET(waterEnabled);GET(airEnabled);
 GET(waterRom);GET(airRom);
 GET(sdMode);GET(sdProfile);GET(sdMHz);GET(spiClk);GET(spiMiso);GET(spiMosi);GET(spiCs);GET(rgbPin);GET(rgbType);GET(rgbOrder);GET(rgbBrightness);
 GET(measure);GET(interval);GET(alarmDelay);GET(offW);GET(offA);GET(offH);GET(volume);GET(target);GET(cop);GET(airWarn);GET(airFrost);GET(waterWarn);GET(waterCritical);GET(waterFrost);GET(waterHyst);GET(airHyst);GET(humidity);GET(rgb);GET(ntp);GET(ota);GET(mqtt);GET(predAlarm);GET(name);GET(mode);GET(ssid);GET(ipMode);GET(ip);GET(gateway);GET(mask);GET(dns1);GET(dns2);GET(broker);GET(mqttUser);GET(topic);GET(port);GET(dhtIn);GET(dhtOut);GET(offInT);GET(offInH);GET(offOutT);GET(offOutH);GET(dhtGenIn);GET(dhtGenOut);GET(webOta);GET(haControl);GET(inside);GET(outside);GET(displayOrder);GET(dashboard);GET(statistics);
#undef GET
#define SECRET(x) if(j.containsKey(#x)){if(!j[#x].is<String>())return false;String s=j[#x].as<String>();if(s.length())c.x=s;}
 SECRET(apPass);SECRET(adminPass);SECRET(wifiPass);SECRET(mqttPass);
#undef SECRET
 if(c.ipMode!="dhcp"&&c.ipMode!="static")return false;
 if(c.ip.length()>15||c.gateway.length()>15||c.mask.length()>15||c.dns1.length()>15||c.dns2.length()>15)return false;
 if(c.ipMode=="static"&&!network184_policy::staticValid(c.ip.c_str(),c.gateway.c_str(),c.mask.c_str(),c.dns1.c_str(),c.dns2.c_str()))return false;
 if(c.displayOrder.length()!=25||c.dashboard<0||c.dashboard>33554431||c.statistics<0||c.statistics>262143)return false;
 unsigned used=0;
 for(int i=0;i<25;i++){
  int n=c.displayOrder[i]-'A';
  if(n<0||n>=25||(used&(1u<<n)))return false;
  used|=1u<<n;
 }
 for(float x:{c.offInT,c.offInH,c.offOutT,c.offOutH})if(!std::isfinite(x)||abs(x)>15)return false;
 if(c.dhtGenIn<0||c.dhtGenOut<0||c.dhtGenIn>1000000||c.dhtGenOut>1000000)return false;
 if(!c.inside.length()||!c.outside.length()||c.inside.length()>32||c.outside.length()>32)return false;
 if(c.sdMode=="external_spi")for(int pin:{c.spiClk,c.spiMiso,c.spiMosi,c.spiCs})
  if((c.dhtIn&&pin==15)||(c.dhtOut&&pin==16))return false;
 for(unsigned i=0;i<c.topic.length();i++)if(c.topic[i]=='+'||c.topic[i]=='#'||c.topic[i]<32)return false;
 bool iv=c.interval==1||c.interval==5||c.interval==10||c.interval==15||c.interval==30||c.interval==60;
 if(!c.waterName.length()||c.waterName.length()>32||!c.airName.length()||c.airName.length()>32)return false;
 if((c.waterRom.length()&&!sensor_policy::valid(c.waterRom.c_str()))||(c.airRom.length()&&!sensor_policy::valid(c.airRom.c_str()))||sensor_policy::same(c.waterRom.c_str(),c.airRom.c_str()))return false;
 for(int i=0;i<sensor_policy::EXTRA_COUNT;i++){const auto& x=c.extra[i];if(x.bus<0||x.bus>1||x.name.length()>32||!std::isfinite(x.offset)||abs(x.offset)>15||(x.rom.length()&&!sensor_policy::valid(x.rom.c_str())))return false;if(!x.enabled)continue;if(!x.name.length()||!sensor_policy::valid(x.rom.c_str())||sensor_policy::same(x.rom.c_str(),c.waterRom.c_str())||sensor_policy::same(x.rom.c_str(),c.airRom.c_str()))return false;for(int k=0;k<i;k++)if(c.extra[k].enabled&&sensor_policy::same(c.extra[k].rom.c_str(),x.rom.c_str()))return false;}
 if((c.sdMode!="auto"&&c.sdMode!="sdmmc"&&c.sdMode!="spi"&&c.sdMode!="external_spi")||!storage_policy::validProfile(c.sdProfile.c_str())||(c.sdMode=="spi"&&c.sdProfile!="auto"&&c.sdProfile!="esps3_re10")||(c.sdMHz!=1&&c.sdMHz!=4&&c.sdMHz!=10)||!storage_policy::validSpi(c.spiClk,c.spiMiso,c.spiMosi,c.spiCs,c.rgbPin)||(c.rgbPin!=33&&c.rgbPin!=48)||(c.rgbType!="SK6812_RGB"&&c.rgbType!="WS2812_RGB")||(c.rgbOrder!="GRB"&&c.rgbOrder!="RGB")||c.rgbBrightness<1||c.rgbBrightness>128)return false;
 return iv&&c.measure>=2&&c.measure<=30&&c.alarmDelay>=0&&c.alarmDelay<=60&&abs(c.offW)<=15&&abs(c.offA)<=15&&abs(c.offH)<=15&&c.volume>=0&&c.volume<=100000&&c.target>=0&&c.target<=50&&c.cop>=1&&c.cop<=10&&c.airWarn>=c.airFrost&&c.waterWarn>=c.waterCritical&&c.waterCritical>=c.waterFrost&&c.waterFrost>=0&&c.waterWarn<=50&&c.airFrost>=-30&&c.airWarn<=30&&c.airHyst>=.1&&c.airHyst<=10&&c.waterHyst>=.1&&c.waterHyst<=10&&c.name.length()>0&&c.name.length()<=32&&c.apPass.length()>=8&&c.apPass.length()<=63&&c.adminPass.length()>=10&&c.adminPass.length()<=64&&(c.mode=="ap"||c.mode=="sta"||c.mode=="both")&&c.ssid.length()<=32&&c.wifiPass.length()<=63&&c.port>0&&c.port<=65535&&c.broker.length()<=128&&c.topic.length()>0&&c.topic.length()<=128&&c.mqttUser.length()<=128&&c.mqttPass.length()<=128;
}
