#include "config.h"
#include <cassert>
#include <cstdio>
int main(){
 Config c;c.apPass="abcdefgh";c.adminPass="abcdefghijk";
 DynamicJsonDocument old(8192);configJson(old.to<JsonObject>(),c,true);
 for(const char* k:{"waterName","airName","waterEnabled","airEnabled","extraSensors","waterRom","airRom","sdMode","sdProfile","sdMHz","spiClk","spiMiso","spiMosi","spiCs","rgbPin","rgbType","rgbOrder","rgbBrightness"})old.remove(k);
 old["name"]="Bestehender Logger";old["volume"]=32.0;old["mqtt"]=true;old["offW"]=.3;
 Config migrated;assert(updateConfig(old.as<JsonObjectConst>(),migrated));assert(migrated.name=="Bestehender Logger"&&migrated.mqtt&&migrated.volume==32&&migrated.offW==.3f&&migrated.apPass=="abcdefgh");assert(migrated.rgbPin==33&&migrated.sdMode=="auto");
 for(const char* raw:{"{\"sdMode\":\"invalid\"}","{\"sdProfile\":\"random\"}","{\"sdMHz\":40}","{\"spiClk\":4}","{\"spiMiso\":12}","{\"rgbPin\":35}","{\"rgbOrder\":\"RGBW\"}","{\"rgbBrightness\":0}","{\"sdMode\":\"spi\",\"sdProfile\":\"legacy\"}","{\"sdMHz\":\"10\"}"}){DynamicJsonDocument j(512);assert(!deserializeJson(j,raw));Config candidate=migrated;assert(!updateConfig(j.as<JsonObjectConst>(),candidate));}
 DynamicJsonDocument j(512);deserializeJson(j,"{\"sdMode\":\"spi\",\"sdProfile\":\"esps3_re10\",\"rgbPin\":33,\"adminPass\":\"\"}");Config spi=migrated;assert(updateConfig(j.as<JsonObjectConst>(),spi)&&spi.adminPass==migrated.adminPass);
 DynamicJsonDocument publicData(8192);configJson(publicData.to<JsonObject>(),spi,false);assert(!publicData.containsKey("apPass")&&!publicData.containsKey("adminPass")&&!publicData.containsKey("wifiPass")&&!publicData.containsKey("mqttPass"));
 assert(migrated.waterEnabled&&migrated.airEnabled&&migrated.waterName=="Wasser"&&migrated.airName=="Außenluft");
 DynamicJsonDocument names(512);deserializeJson(names,"{\"waterEnabled\":false,\"waterName\":\"Becken\",\"airName\":\"Garten\"}");Config renamed=migrated;assert(updateConfig(names.as<JsonObjectConst>(),renamed)&&!renamed.waterEnabled&&renamed.waterName=="Becken"&&renamed.airName=="Garten");names["airName"]="";assert(!updateConfig(names.as<JsonObjectConst>(),renamed));
 puts("config_test: OK (old config migration, primary names/on-off, hardware validation, password retention/redaction)");
}
