#pragma once
#include "net183_policy.h"
#include <esp_wifi.h>
#include "snapshot184.h"
void startAP(const Config&);
bool canUpdate();
bool feedBusy();
bool mqttWorking();
bool otaTransferring();
void otaCancel();
bool otaServiceExpired();
namespace wifiTrial { static bool connecting(); static void resume(const Config&); }
namespace network184 { static bool busy(); }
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
 DynamicJsonDocument d(8192);Config c;
 return raw.length()&&raw.length()<=3999&&!deserializeJson(d,raw)&&d["apPass"].is<String>()&&
  d["adminPass"].is<String>()&&updateConfig(d.as<JsonObjectConst>(),c);
}
// A complete typed configuration, bound to the exact firmware image. Runtime
// counters and the irreversible retention latch are deliberately not restored.
bool backup(){
 snapshot184::Data snap;
 auto p=esp_ota_get_running_partition();
 return validConfig(prefs.getString("config",""))&&snap.capture(p,VERSION)&&snap.write(snapshot184::Key);
}
// Called before parsing the live config. A power cut during manual restore
// must leave either the old target fully restored or the current slot able to
// restore its prior configuration. No old image is booted before read-back.
constexpr const char* RestoreMarker="ota184txn";
constexpr uint32_t RestoreActive=0x18407A;
bool clearRestore(){
 if(prefs.isKey(RestoreMarker)&&!prefs.remove(RestoreMarker))return false;
 // Marker absent means no partial writes require recovery. An unneeded blob
 // can be discarded on the next boot without risking the live configuration.
 if(prefs.isKey(snapshot184::Undo))prefs.remove(snapshot184::Undo);
 return true;
}
bool recoverSnapshot(){
 if(prefs.getUInt(RestoreMarker,0)!=RestoreActive)return clearRestore();
 snapshot184::Data undo;
 if(!undo.read(snapshot184::Undo))return false;
 if(checking || !undo.match(esp_ota_get_running_partition())){
  // New pending image / another exact image: the old transaction completed.
  return clearRestore();
 }
 if(!undo.apply())return false;
 return clearRestore();
}
String legacyTarget(){
 auto n=esp_ota_get_next_update_partition(nullptr);
 if(!n||n->address!=prefs.getUInt("otaAddr",0))return "";
 return prefs.getString("otaVer","");
}
void captureLegacy(){
 // Upgrade from 1.8.3: old firmware saved only its primary config. On the
 // first pending boot, before web routes or automatic config writes start,
 // reconstruct the complete snapshot from the still untouched legacy keys.
 if(!checking||prefs.isKey(snapshot184::Key))return;
 String prev=legacyTarget(),raw=prefs.getString("config","");
 if(!prev.length()||!validConfig(raw)||prefs.getString("otaCfg","")!=raw)return;
 snapshot184::Data snap;
 if(snap.capture(esp_ota_get_next_update_partition(nullptr),prev.c_str())&&snap.write(snapshot184::Key))
  record("Vollständige Altsicherung verifiziert");
}
void resume(){
 if(!paused)return;
 if(otaTransferring())otaCancel();
 Path before=path;paused=false;path=Unknown;
 if(before==ViaLAN){
  WiFi.mode(WIFI_AP_STA);startAP(getCfg());
 }else if(before==ViaAP){
  Config c=getCfg();
  if(c.mode!="ap"&&c.ssid.length())wifiTrial::resume(c);
 }
}
void modePost(){
 if(!auth())return;
 if(!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 StaticJsonDocument<128> d;
 if(deserializeJson(d,web.arg("plain"))||!d["enable"].is<bool>()){error(400,"Modus fehlt");return;}
 if(!d["enable"].as<bool>()){
  if(restartRequested){error(409,"Installation begonnen");return;}
  resume();web.send(200,"application/json","{}");return;
 }
 if(scanning||paused||wifiTrial::pending()||network184::busy()||!canUpdate()){error(409,"Zuerst Web-OTA aktivieren und Bereitschaft prüfen.");return;}
 path=access(uint32_t(web.client().localIP()),uint32_t(WiFi.softAPIP()),WiFi.status()==WL_CONNECTED?uint32_t(WiFi.localIP()):0);
 // Never evict another AP client or cut the station when the management path is uncertain.
 if(path==ViaLAN&&WiFi.softAPgetStationNum())path=Unknown;
 paused=true;
 bool hardwareBusy;{Lock g(stateMu);hardwareBusy=jobs.sdBusy||jobs.sdPending||jobs.ledBusy;}
 if(feedBusy()||mqttWorking()||hardwareBusy){paused=false;path=Unknown;error(409,"Hintergrundaufgabe läuft. Bitte gleich erneut versuchen.");return;}
 started=millis();
 // Acknowledge the mode before changing an interface; the request's own
 // route is always kept. Unknown routing never triggers a disconnect.
 web.send(200,"application/json","{}");
 if(path==ViaLAN){
  if(WiFi.mode(WIFI_STA))apStarted=false;else path=Unknown;
 }else if(path==ViaAP&&getCfg().mode!="ap")WiFi.disconnect(false,false);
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
 if(paused&&!restartRequested&&((otaTransferring()?otaServiceExpired():expired(millis(),started,false))||
   (path==ViaLAN&&WiFi.status()!=WL_CONNECTED))){
  record(otaTransferring()?"Upload unterbrochen":"Update-Modus beendet");
  resume();
 }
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
 if(paused||scanning||wifiTrial::pending()||wifiTrial::connecting()||network184::busy()||restartRequested){error(409,"Vorgang läuft");return;}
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
bool loadTarget(snapshot184::Data& snap){
 auto n=esp_ota_get_next_update_partition(nullptr);
 esp_ota_img_states_t state;
 return n&&esp_ota_get_state_partition(n,&state)==ESP_OK&&
  (state==ESP_OTA_IMG_VALID||state==ESP_OTA_IMG_UNDEFINED)&&
  snap.read(snapshot184::Key)&&snap.match(n);
}
String target(){
 snapshot184::Data snap;return loadTarget(snap)?String(snap.header().version):String("");
}
void snapshotInfo(JsonObject j){
 snapshot184::Data snap;bool ok=loadTarget(snap);
 j["snapshotComplete"]=ok;j["snapshotTime"]=ok?snap.header().created:0;
 j["rollbackVersion"]=ok?String(snap.header().version):String("");
}
void rollback(){
 if(!auth())return;
 static uint32_t previous=0;
 if(previous&&millis()-previous<5000){error(429,"Bitte warten");return;}
 previous=millis();
 StaticJsonDocument<384> d;
 if(!web.header("Content-Type").startsWith("application/json")||deserializeJson(d,web.arg("plain"))||
   !d["password"].is<String>()||d["password"].as<String>()!=getCfg().adminPass){error(403,"Bestätigung fehlgeschlagen");return;}
 snapshot184::Data snap;
 if(paused||scanning||!canUpdate()||!loadTarget(snap)||d["version"].as<String>()!=String(snap.header().version)){
  error(409,"Rückfall nicht verfügbar");return;
 }
 String saved=snap.config(),old=prefs.getString("config","");
 DynamicJsonDocument before(8192),after(8192);
 // Calibration entries are historical references. Preserve the current
 // monotonically increasing sequence and pending queue; never replay old rows.
 if(!validConfig(saved)||deserializeJson(before,old)||deserializeJson(after,saved)){
  error(409,"Konfiguration nicht kompatibel");return;
 }
 after["calSeq"]=before["calSeq"]|0UL;
 after["calPending"]=before["calPending"];
 String restored;serializeJson(after,restored);
 if(after.overflowed()||restored.length()!=measureJson(after)||!validConfig(restored)){
  error(409,"Kalibrierungsprotokoll nicht sicher übertragbar");return;
 }
 snapshot184::Data undo;
 if(!clearRestore()||!undo.capture(esp_ota_get_running_partition(),VERSION)||!undo.write(snapshot184::Undo)||
    !prefs.putUInt(RestoreMarker,RestoreActive)||prefs.getUInt(RestoreMarker,0)!=RestoreActive){
  error(507,"Zu wenig sicherer NVS-Speicher für Wiederherstellung");return;
 }
 if(!snap.apply(&restored)||esp_ota_set_boot_partition(esp_ota_get_next_update_partition(nullptr))!=ESP_OK){
  if(undo.apply())clearRestore();
  else{restartRequested=true;restartAt=millis()+1500;}
  error(500,"Rückfall fehlgeschlagen; bisherige Konfiguration wird wiederhergestellt");return;
 }
 clearRestore();
 record("Rückfall angefordert auf "+String(snap.header().version));
 restartRequested=true;restartAt=millis()+1500;
 web.send(200,"application/json","{}");
}
void routes(){
 web.on("/api/wifi/scan",HTTP_POST,scanPost);web.on("/api/wifi/scan",HTTP_GET,scanGet);
 web.on("/api/ota/mode",HTTP_POST,modePost);web.on("/api/ota/rollback",HTTP_POST,rollback);
 if(configOK){
  captureLegacy();
  internalOK=validConfig(prefs.getString("config",""))&&prefs.putUInt("otaProbe",getState().restarts)&&prefs.getUInt("otaProbe",0)==getState().restarts;
  String last=prefs.getString("lastFw","");
  if(last!=VERSION){record(checking?"Bewährung gestartet":"Aktiv");prefs.putString("lastFw",VERSION);}
 }
}
}
bool networkPaused(){return net183::paused;}
