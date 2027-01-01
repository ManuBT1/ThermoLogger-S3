#pragma once
#include "net183_policy.h"
#include <esp_wifi.h>
void startAP(const Config&);
bool canUpdate();
bool feedBusy();
namespace net183 {
volatile bool paused=false;
bool scanning=false,apOnly=false;
Path path=Unknown;
uint32_t started=0,scanAt=0;
String scanned;
bool internalOK=true;
String historyKey(unsigned i){return String("otaH")+String(i%4);}
void record(const String& result){
 unsigned n=prefs.getUInt("otaN",0);
 String v=String(VERSION)+" · "+(validTime(time(nullptr))?String((long)time(nullptr)):String("?"))+" · "+result;
 if(prefs.putString(historyKey(n).c_str(),v))prefs.putUInt("otaN",n+1);
}
bool validConfig(const String& raw){
 DynamicJsonDocument d(8192);Config c=getCfg();
 return raw.length()&&raw.length()<=3999&&!deserializeJson(d,raw)&&d["apPass"].is<String>()&&
  d["adminPass"].is<String>()&&updateConfig(d.as<JsonObjectConst>(),c);
}
// One snapshot for the running slot, with a marker written last. No writes
// to the SD history or to the live configuration during image transfer.
bool backup(){
 String raw=prefs.getString("config","");
 auto p=esp_ota_get_running_partition();
 if(!p||!validConfig(raw))return false;
 if(!prefs.putUInt("otaAddr",0)||!prefs.putString("otaCfg",raw)||prefs.getString("otaCfg","")!=raw||
    !prefs.putString("otaVer",VERSION)||!prefs.putUInt("otaAddr",p->address))return false;
 return true;
}
void resume(){
 if(!paused)return;
 if(path==ViaLAN){
  WiFi.mode(WIFI_AP_STA);startAP(getCfg());
 }else if(path==ViaAP){
  Config c=getCfg();
  if(c.mode!="ap"&&c.ssid.length())WiFi.begin(c.ssid.c_str(),c.wifiPass.c_str());
 }
 paused=false;path=Unknown;
}
void modePost(){
 if(!auth())return;
 if(!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 StaticJsonDocument<128> d;
 if(deserializeJson(d,web.arg("plain"))||!d["enable"].is<bool>()){error(400,"Modus fehlt");return;}
 if(!d["enable"].as<bool>()){resume();web.send(200,"application/json","{}");return;}
 if(scanning||paused||!canUpdate()){error(409,"Zuerst Web-OTA aktivieren und Bereitschaft prüfen.");return;}
 path=access(uint32_t(web.client().localIP()),uint32_t(WiFi.softAPIP()),WiFi.status()==WL_CONNECTED?uint32_t(WiFi.localIP()):0);
 // Never evict another AP client or cut the station when the management path is uncertain.
 if(path==ViaLAN&&WiFi.softAPgetStationNum())path=Unknown;
 paused=true;
 if(feedBusy()){paused=false;error(409,"Online-Abruf läuft. Bitte gleich erneut versuchen.");return;}
 started=millis();
 if(mqtt.connected())mqtt.disconnect();
 if(path==ViaLAN){
  if(WiFi.mode(WIFI_STA))apStarted=false;else path=Unknown;
 }else if(path==ViaAP&&getCfg().mode!="ap")WiFi.disconnect(false,false);
 web.send(200,"application/json","{}");
}
void scanDone(){
 WiFi.scanDelete();
 if(apOnly)WiFi.mode(WIFI_AP);
 scanning=false;
}
const char* security(int enc){
 switch(enc){case 0:return "Offen";case 1:return "WEP";case 2:return "WPA";case 3:return "WPA2";case 4:return "WPA/WPA2";case 5:return "Enterprise";case 6:return "WPA3";case 7:return "WPA2/WPA3";default:return "Sonstige";}
}
void service(){
 if(paused&&(expired(millis(),started,false)||(path==ViaLAN&&WiFi.status()!=WL_CONNECTED)))resume();
 if(!scanning)return;
 int n=WiFi.scanComplete();
 if(n==WIFI_SCAN_RUNNING&&millis()-scanAt<10000)return;
 if(n==WIFI_SCAN_RUNNING)esp_wifi_scan_stop();
 DynamicJsonDocument d(6144);
 d["failed"]=n<0;
 auto list=d.createNestedArray("nets");
 for(int i=0;i<n&&i<20;i++){
  auto j=list.createNestedObject();
  j["ssid"]=WiFi.SSID(i);j["db"]=WiFi.RSSI(i);j["ch"]=WiFi.channel(i);
  j["security"]=security(WiFi.encryptionType(i));
  j["linked"]=WiFi.status()==WL_CONNECTED&&WiFi.BSSIDstr()==WiFi.BSSIDstr(i);
 }
 scanned="";serializeJson(d,scanned);scanDone();
}
void scanPost(){
 if(!auth())return;
 if(!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 if(paused||scanning||wifiTrial::pending()||restartRequested){error(409,"Vorgang läuft");return;}
 apOnly=WiFi.getMode()==WIFI_AP;
 scanAt=millis();scanning=true;
 if(WiFi.scanNetworks(true,true,false,400)==WIFI_SCAN_FAILED){scanDone();error(503,"Suche fehlgeschlagen");return;}
 web.send(202,"application/json","{}");
}
void scanGet(){
 if(!auth())return;
 web.sendHeader("Cache-Control","no-store");
 web.send(200,"application/json",scanning?String("{\"busy\":true}"):scanned.length()?scanned:String("{}"));
}
String target(){
 auto n=esp_ota_get_next_update_partition(nullptr);
 esp_ota_img_states_t state;
 if(!n||n->address!=prefs.getUInt("otaAddr",0)||esp_ota_get_state_partition(n,&state)!=ESP_OK||
   (state!=ESP_OTA_IMG_VALID&&state!=ESP_OTA_IMG_UNDEFINED))return "";
 return prefs.getString("otaVer","");
}
void rollback(){
 if(!auth())return;
 static uint32_t previous=0;
 if(previous&&millis()-previous<5000){error(429,"Bitte warten");return;}
 previous=millis();
 StaticJsonDocument<384> d;
 if(!web.header("Content-Type").startsWith("application/json")||deserializeJson(d,web.arg("plain"))||
   !d["password"].is<String>()||d["password"].as<String>()!=getCfg().adminPass){error(403,"Bestätigung fehlgeschlagen");return;}
 String t=target();
 if(paused||scanning||!canUpdate()||!t.length()||d["version"].as<String>()!=t){error(409,"Rückfall nicht verfügbar");return;}
 String saved=prefs.getString("otaCfg",""),old=prefs.getString("config","");
 // Do not discard pending calibration history, or silently revert credentials.
 DynamicJsonDocument before(8192),after(8192);
 if(!validConfig(saved)||deserializeJson(before,old)||deserializeJson(after,saved)||
    (before["calSeq"]|0UL)!=(after["calSeq"]|0UL)||before["calPending"].size()||after["calPending"].size()){
   error(409,"Konfiguration oder Kalibrierungshistorie nicht kompatibel");return;
 }
 for(auto key:{"adminPass","apPass","wifiPass","ssid","mqttPass"}){
  if(before[key].as<String>()!=after[key].as<String>()){error(409,"Geänderte Zugangsdaten verhindern sicheren Rückfall");return;}
 }
 if(!prefs.putString("config",saved)||prefs.getString("config","")!=saved||
    esp_ota_set_boot_partition(esp_ota_get_next_update_partition(nullptr))!=ESP_OK){
  prefs.putString("config",old);error(500,"Rückfall fehlgeschlagen");return;
 }
 record("Rückfall angefordert auf "+t);restartRequested=true;restartAt=millis()+1500;
 web.send(200,"application/json","{}");
}
void routes(){
 web.on("/api/wifi/scan",HTTP_POST,scanPost);web.on("/api/wifi/scan",HTTP_GET,scanGet);
 web.on("/api/ota/mode",HTTP_POST,modePost);web.on("/api/ota/rollback",HTTP_POST,rollback);
 if(configOK){
  internalOK=validConfig(prefs.getString("config",""))&&prefs.putUInt("otaProbe",getState().restarts)&&prefs.getUInt("otaProbe",0)==getState().restarts;
  String last=prefs.getString("lastFw","");
  if(last!=VERSION){record(checking?"Bewährung gestartet":"Aktiv");prefs.putString("lastFw",VERSION);}
 }
}
}
bool networkPaused(){return net183::paused;}
