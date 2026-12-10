#include "config.h"
#include <cassert>
#include <cstdio>
int main(){
 Config c;c.apPass="abcdefgh";c.adminPass="abcdefghijk";
 DynamicJsonDocument old(8192);configJson(old.to<JsonObject>(),c,true);
 for(const char* k:{"extraSensors","waterRom","airRom","sdMode","sdProfile","sdMHz","spiClk","spiMiso","spiMosi","spiCs","rgbPin","rgbType","rgbOrder","rgbBrightness"})old.remove(k);
 old["name"]="Bestehender Logger";old["volume"]=32.0;old["mqtt"]=true;old["offW"]=.3;
 Config migrated;assert(updateConfig(old.as<JsonObjectConst>(),migrated));assert(migrated.name=="Bestehender Logger"&&migrated.mqtt&&migrated.volume==32&&migrated.offW==.3f&&migrated.apPass=="abcdefgh");assert(migrated.rgbPin==33&&migrated.sdMode=="auto");
 for(const char* raw:{"{\"sdMode\":\"invalid\"}","{\"sdProfile\":\"random\"}","{\"sdMHz\":40}","{\"spiClk\":4}","{\"spiMiso\":12}","{\"rgbPin\":35}","{\"rgbOrder\":\"RGBW\"}","{\"rgbBrightness\":0}","{\"sdMode\":\"spi\",\"sdProfile\":\"legacy\"}","{\"sdMHz\":\"10\"}"}){DynamicJsonDocument j(512);assert(!deserializeJson(j,raw));Config candidate=migrated;assert(!updateConfig(j.as<JsonObjectConst>(),candidate));}
 DynamicJsonDocument j(512);deserializeJson(j,"{\"sdMode\":\"spi\",\"sdProfile\":\"esps3_re10\",\"rgbPin\":33,\"adminPass\":\"\"}");Config spi=migrated;assert(updateConfig(j.as<JsonObjectConst>(),spi)&&spi.adminPass==migrated.adminPass);
 DynamicJsonDocument publicData(8192);configJson(publicData.to<JsonObject>(),spi,false);assert(!publicData.containsKey("apPass")&&!publicData.containsKey("adminPass")&&!publicData.containsKey("wifiPass")&&!publicData.containsKey("mqttPass"));
 puts("config_test: OK (V1.0.1 migration, hardware validation, password retention/redaction)");
}
