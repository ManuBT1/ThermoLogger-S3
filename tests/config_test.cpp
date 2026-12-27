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
 assert(migrated.waterEnabled&&migrated.airEnabled&&migrated.waterName=="Fühler 1"&&migrated.airName=="Fühler 2");
 DynamicJsonDocument names(512);deserializeJson(names,"{\"waterEnabled\":false,\"waterName\":\"Becken\",\"airName\":\"Garten\"}");Config renamed=migrated;assert(updateConfig(names.as<JsonObjectConst>(),renamed)&&!renamed.waterEnabled&&renamed.waterName=="Becken"&&renamed.airName=="Garten");names["airName"]="";assert(!updateConfig(names.as<JsonObjectConst>(),renamed));
 assert(!c.dhtIn&&!c.dhtOut&&!c.webOta&&!c.haControl);
 for(const char* raw:{R"({"dashboard":-1})",R"({"statistics":262144})",R"({"displayOrder":"BBCDEFGHIJKLMNOPQRSTUVWXY"})",R"({"topic":"bad/#"})",R"({"dhtIn":true,"sdMode":"external_spi","spiClk":15})",R"({"dhtOut":true,"sdMode":"external_spi","spiMosi":16})"}){
  DynamicJsonDocument patch(512);assert(!deserializeJson(patch,raw));
  Config test=c;assert(!updateConfig(patch.as<JsonObjectConst>(),test));
 }
 c.dhtIn=true;c.offInT=0.25f;c.offInH=-3;c.dhtGenIn=2;c.webOta=true;c.dashboard=42;c.statistics=7;c.displayOrder="BACDEFGHIJKLMNOPQRSTUVWXY";
 DynamicJsonDocument persisted(8192);configJson(persisted.to<JsonObject>(),c,true);
 Config again;assert(updateConfig(persisted.as<JsonObjectConst>(),again));
 assert(again.offInT==0.25f&&again.offInH==-3&&again.dhtGenIn==2);
 DynamicJsonDocument badDht(512);deserializeJson(badDht,R"({"offInT":16})");Config check=c;assert(!updateConfig(badDht.as<JsonObjectConst>(),check));
 assert(again.dashboard==42&&again.statistics==7&&again.dhtIn&&again.webOta&&again.displayOrder==c.displayOrder);
 puts("config_test: OK (old config migration, primary names/on-off, hardware validation, password retention/redaction)");
}
