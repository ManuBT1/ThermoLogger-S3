#ifdef TL_RESCUE
#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>
#include <Preferences.h>
#include <esp_ota_ops.h>
#include <algorithm>
WebServer web(80);
bool restartRequested=false;
uint32_t restartAt=0;
struct RescueConfig {String adminPass;} rescueCfg;
const RescueConfig& getCfg(){return rescueCfg;}
bool adminCredentials(){return web.authenticate("admin",rescueCfg.adminPass.c_str());}
bool auth(){
 if(web.authenticate("admin",rescueCfg.adminPass.c_str()))return true;
 web.requestAuthentication(BASIC_AUTH,"ThermoLogger Rescue");return false;
}
void event(const String& s){Serial.println(s);}
void error(int n,const String& s){web.send(n,"text/plain",s);}
bool canUpdate();
#include "ota_runtime.h"
bool canUpdate(){
 auto p=esp_ota_get_running_partition();
 auto n=esp_ota_get_next_update_partition(nullptr);
 return knownLoader&&!restartRequested&&p&&p->subtype==ESP_PARTITION_SUBTYPE_APP_FACTORY&&p->address==0x670000&&n&&n->address==0x10000&&n->size==0x330000;
}
void setup(){
 Serial.begin(115200);
 knownLoader=checkLoader();
 WiFi.persistent(false);WiFi.mode(WIFI_AP);
 Preferences pref;
 if(!pref.begin("tlrescue",false))return;
 String key=pref.getString("key","");
 if(key.length()!=24){
  char buf[25];snprintf(buf,sizeof buf,"%08x%08x%08x",unsigned(esp_random()),unsigned(esp_random()),unsigned(esp_random()));
  key=buf;if(!pref.putString("key",key))return;
 }
 pref.end();
 rescueCfg.adminPass=key;
 if(!WiFi.softAP("ThermoLogger-Rescue",key.c_str()))return;
 Serial.println("Local USB: send KEY to read recovery password");
 const char* headers[]={"X-Thermo","X-SHA256","Content-Type"};web.collectHeaders(headers,3);
 web.on("/",HTTP_GET,[]{
  if(!auth())return;
  if(!canUpdate()){error(409,"Loader oder Partition unbekannt. USB verwenden.");return;}
  web.send(200,"text/html; charset=utf-8",R"R(<!doctype html><meta name="viewport" content="width=device-width, initial-scale=1"><h1>ThermoLogger Rettung</h1><p>SD bleibt unberührt. Die App in OTA 0 wird ersetzt. OTA 1 bleibt erhalten.</p><input type=file id=f><input id=h placeholder="SHA-256"><button id=b>OTA 0 schreiben</button><pre id=msg></pre><script>
document.querySelector('#b').onclick=async()=>{
 const file=document.querySelector('#f').files[0],hash=document.querySelector('#h').value.trim();
 if(!file||!/^[a-f0-9]{64}$/i.test(hash))return alert('BIN und SHA-256 erforderlich');
 const form=new FormData();form.append('firmware',file);
 try{const r=await fetch('/api/ota/upload',{method:'POST',headers:{'X-SHA256':hash,'X-Thermo':String(file.size)},body:form});document.querySelector('#msg').textContent=await r.text()}catch{alert('Verbindung prüfen')}
};</script>)R");
 });
 web.on("/api/ota/upload",HTTP_POST,otaWebUploadResult,otaWebUpload);
 web.begin();apStarted=true;
}
void loop(){
 if(apStarted){
  if(Serial.available()&&Serial.readStringUntil('\n').startsWith("KEY"))Serial.println(rescueCfg.adminPass);
  handleWeb();
  if(restartRequested&&int32_t(millis()-restartAt)>=0)ESP.restart();
 }
 delay(5);
}
#endif
