#pragma once
#include <mbedtls/sha256.h>
#include <esp_flash.h>
#include <esp_timer.h>
#include "ota184_policy.h"
#if !CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE
#error "Rollback-enabled ESP32-S3 SDK required"
#endif

// The Arduino core otherwise confirms new images before setup().
extern "C" bool verifyRollbackLater(){return true;}
// A format identifier prevents accidental installation of unrelated ESP32-S3 apps.
// It is not a digital signature. Trust the distributor of the checksum.
const char family[]="ThermoLogger-S3/rollback-v1/8MB";
bool trial=false,knownLoader=false,apStarted=false;
#ifndef TL_RESCUE
#include "probation.h"
Probation probation;
bool checking=false;
volatile uint32_t lastWebOK=0;
#include "net183.h"
void monitorHTTP(void*){
 unsigned failures=0;
 Preferences count;
 bool saved=count.begin("tlwatch",false);
 uint8_t attempts=saved?count.getUChar("attempts",0):0;
 uint32_t recovered=millis();
 for(;;){
  delay(20000);
  if(networkPaused()){failures=0;continue;}
  WiFiClient probe;
  bool ok=false;
  if(probe.connect(WiFi.softAPIP(),80,3000)){
   probe.print("GET /healthz HTTP/1.0\r\nHost: localhost\r\nConnection: close\r\n\r\n");
   const uint32_t start=millis();
   while(!probe.available()&&millis()-start<8000)delay(50);
   if(probe.available()){
    probe.setTimeout(2);
    String line=probe.readStringUntil('\n');
    ok=line.startsWith("HTTP/1.1 200 ")||line.startsWith("HTTP/1.0 200 ");
   }
  }
  probe.stop();
  if(networkPaused()){failures=0;continue;}
  if(ok){
   lastWebOK=millis();failures=0;
   if(attempts&&millis()-recovered>=300000&&saved&&count.putUChar("attempts",0))attempts=0;
  }else{
   recovered=millis();
   if(++failures<3)continue;
   if(saved)count.putUChar("attempts",attempts<3?attempts+1:3);
   auto rescue=esp_partition_find_first(ESP_PARTITION_TYPE_APP,ESP_PARTITION_SUBTYPE_APP_FACTORY,"tlrescue");
   if(attempts>=2 && rescue && rescue->address==0x670000 && rescue->size==0x180000){
    if(esp_ota_set_boot_partition(rescue)==ESP_OK&&saved)count.putUChar("attempts",0);
   }
   esp_restart();
  }
 }
}
esp_timer_handle_t deadline;
#endif
String hexDigest(const uint8_t* bytes){
 char hex[65];
 for(int i=0;i<32;++i)snprintf(hex+2*i,3,"%02x",bytes[i]);
 return String(hex);
}
bool checkLoader(){
 // Only allow updates with the exact bootloader shipped in the USB kit.
 uint8_t buf[512],hash[32];
 mbedtls_sha256_context ctx;
 mbedtls_sha256_init(&ctx);
 bool ok=mbedtls_sha256_starts_ret(&ctx,0)==0;
 for(unsigned offset=0;ok&&offset<15104;offset+=sizeof buf){
  unsigned n=std::min<unsigned>(sizeof buf,15104-offset);
  ok=esp_flash_read(esp_flash_default_chip,buf,offset,n)==ESP_OK&&!mbedtls_sha256_update_ret(&ctx,buf,n);
 }
 ok=ok&&!mbedtls_sha256_finish_ret(&ctx,hash);
 mbedtls_sha256_free(&ctx);
 return ok&&hexDigest(hash)=="1776e4dd896a69d0a5c2e79957b0e2a88aa4129b1381d6478683515a1f6af343";
}
#ifndef TL_RESCUE
void startTrial(){
 esp_ota_img_states_t state;
 trial=esp_ota_get_state_partition(esp_ota_get_running_partition(),&state)==ESP_OK&&state==ESP_OTA_IMG_PENDING_VERIFY;
 checking=trial;
 if(trial){
  esp_timer_create_args_t args={};
  args.callback=[](void*){esp_restart();};
  args.name="trial";
  if(esp_timer_create(&args,&deadline)!=ESP_OK||esp_timer_start_once(deadline,90000000000ULL)!=ESP_OK)esp_restart();
 }
 knownLoader=checkLoader();
}
bool healthy(){
 State s=getState();
 bool reachable=(apStarted&&uint32_t(WiFi.softAPIP())!=0)||
    (net183::paused&&net183::path==net183::ViaLAN&&WiFi.status()==WL_CONNECTED);
 return net183::coreHealthy(knownLoader,reachable,configOK&&net183::internalOK,s.lastSample,millis());
}
// Device-side confirmation: do not depend on the browser retaining the tab,
// Wi-Fi reconnection or the user staying logged in after an OTA reboot.
// Never confirm a failed self-test: the bootloader must still be able to roll back.
void serviceTrial(){
 if(!checking)return;
 uint32_t now=millis(),webOK=lastWebOK;
 bool ok=healthy()&&webOK&&now-webOK<45000;
 static uint32_t lastGood=0;
 if(ok)lastGood=now;
 if(!ok&&now-lastGood>=120000){net183::record("Selbsttest fehlgeschlagen");esp_restart();}
 if(ok)trial=false;
 if(probation.sample(now,ok)&&esp_ota_mark_app_valid_cancel_rollback()==ESP_OK){
  esp_timer_stop(deadline);checking=false;
  // Every persistent setting was frozen for the entire pending phase; the
  // fallback image has been able to read its own unchanged NVS at all times.
  net183::record("Bestätigt");
  event(String("OTA nach 24 Stunden bestätigt: ")+VERSION);
 }
}
void confirmTrial(){
 if(!auth())return;
 StaticJsonDocument<256> d;
 d["pending"]=checking;d["slot"]=esp_ota_get_running_partition()->label;
 d["firmware"]=VERSION;d["boot"]=getState().restarts;
 jsonResponse(d);
}
bool canUpdate(){
 auto next=esp_ota_get_next_update_partition(nullptr);
 auto here=esp_ota_get_running_partition();
 auto data=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_OTA,nullptr);
 // Retain the proven 8MB layout. Larger physical flash is allowed, but
 // neither arbitrary app addresses nor an unverified OTA-data region are.
 bool layout=here&&next&&here->type==ESP_PARTITION_TYPE_APP&&next->type==ESP_PARTITION_TYPE_APP&&
   here->size==0x330000&&next->size==0x330000&&data&&data->address==0xe000&&data->size==0x2000&&
   ((here->address==0x10000&&here->subtype==ESP_PARTITION_SUBTYPE_APP_OTA_0&&
     next->address==0x340000&&next->subtype==ESP_PARTITION_SUBTYPE_APP_OTA_1)||
    (here->address==0x340000&&here->subtype==ESP_PARTITION_SUBTYPE_APP_OTA_1&&
     next->address==0x10000&&next->subtype==ESP_PARTITION_SUBTYPE_APP_OTA_0))&&ESP.getFlashChipSize()>=0x800000;
 return layout&&!net183::scanning&&!wifiTrial::pending()&&!network184::busy()&&
        getCfg().webOta&&!checking&&!restartRequested&&healthy();
}
void otaUploadInfo(JsonObject);
void otaReadinessGet(){
 if(!auth())return;
 DynamicJsonDocument d(2304);
 d["paused"]=networkPaused();d["remaining"]=120-std::min<unsigned>(120,(millis()-net183::started)/1000);
 d["via"]=net183::path==net183::ViaLAN?"Haus-WLAN":net183::path==net183::ViaAP?"Access Point":"beide Wege aktiv";
 net183::snapshotInfo(d.as<JsonObject>());otaUploadInfo(d.as<JsonObject>());
 auto rows=d.createNestedArray("history");
 unsigned count=prefs.getUInt("otaN",0);
 for(unsigned i=0;i<4&&i<count;i++)rows.add(prefs.getString(net183::historyKey(count-1-i).c_str(),""));
 d["secondsLeft"]=checking?probation.remaining(millis()):0;
 d["fallback"]=esp_ota_check_rollback_is_possible();
 d["lan"]=WiFi.status()==WL_CONNECTED?WiFi.localIP().toString():String("");
 d["webOK"]=lastWebOK&&millis()-lastWebOK<45000;
 d["firmware"]=VERSION;d["safeWebOtaReady"]=canUpdate();
 d["target"]=family;d["knownLoader"]=knownLoader;d["pending"]=checking;
 d["slot"]=esp_ota_get_running_partition()->label;d["boot"]=getState().restarts;
 jsonResponse(d);
}
#endif
struct Upload {
 uint32_t progressAt=0,first=0;
 bool seen=false,active=false,complete=false;
 esp_ota_handle_t handle=0;
 const esp_partition_t* dest=nullptr;
 size_t size=0,count=0,matched=0;
 bool compatible=false;
 String sha,id;
 mbedtls_sha256_context hash={};
 // The bounded web path and the factory rescue share the same flash,
 // streaming hash, family-marker and final image-verification code.
 bool append(uint8_t* bytes,size_t n){
  if(!active||!n||n>size-count||mbedtls_sha256_update_ret(&hash,bytes,n)||
     esp_ota_write(handle,bytes,n)!=ESP_OK)return false;
  for(size_t i=0;!compatible&&i<n;i++){
   char ch=bytes[i];matched=ch==family[matched]?matched+1:(ch==family[0]?1:0);
   compatible=matched==sizeof(family)-1;
  }
  count+=n;progressAt=millis();return true;
 }
 bool verified(){
  uint8_t digest[32];
  return active&&compatible&&count==size&&!mbedtls_sha256_finish_ret(&hash,digest)&&hexDigest(digest)==sha;
 }
 bool finalize(){
  active=false;complete=esp_ota_end(handle)==ESP_OK;return complete;
 }
 void stop(){
  if(active)esp_ota_abort(handle);
  active=complete=false;
  mbedtls_sha256_free(&hash);
 }
} update;
#ifndef TL_RESCUE
bool otaTransferring(){return update.active;}
void otaCancel(){update.stop();update=Upload();}
bool otaServiceExpired(){return ota184::expired(millis(),update.first,update.progressAt);}
void otaUploadInfo(JsonObject j){
 j["uploading"]=update.active;j["received"]=update.count;j["total"]=update.size;
 j["percent"]=update.size?100UL*update.count/update.size:0;
 if(update.active||restartRequested)j["remaining"]=0;
}
static void otaProgress(){
 StaticJsonDocument<256> d;
 d["id"]=update.id;d["received"]=update.count;d["total"]=update.size;
 d["chunkSize"]=ota184::ChunkSize;
 jsonResponse(d);
}
static bool otaRequest(JsonDocument& d,size_t bodyLimit){
 if(!auth())return false;
 if(!web.header("Content-Type").startsWith("application/json")||
    web.arg("plain").length()>bodyLimit||deserializeJson(d,web.arg("plain"))){
  error(400,"Ungültige Upload-Anfrage");return false;
 }
 return true;
}
static void otaFail(int code,const char* why){
 net183::record("OTA fehlgeschlagen");
 otaCancel();net183::resume();
 error(code,why);
}
void otaBegin(){
 StaticJsonDocument<256> d;
 if(!otaRequest(d,256))return;
 if(update.active||restartRequested||!networkPaused()||
    net183::expired(millis(),net183::started,false)||!canUpdate()){
  error(409,"Erst Update-Modus aktivieren");return;
 }
 auto p=esp_ota_get_next_update_partition(nullptr);
 if(!p||!d["size"].is<size_t>()||!d["sha256"].is<String>()){
  otaFail(400,"Größe und SHA-256 erforderlich");return;
 }
 size_t size=d["size"].as<size_t>();String hash=d["sha256"].as<String>();hash.toLowerCase();
 if(!ota184::validSize(size,p->size)||!ota184::hex(hash.c_str(),hash.length())){
  otaFail(400,"Firmware-Größe oder SHA-256 ungültig");return;
 }
 if(ESP.getFreeHeap()<40000||ESP.getMaxAllocHeap()<16000){
  otaFail(503,"Zu wenig freier Speicher");return;
 }
 if(!net183::backup()){
  otaFail(507,"Konfiguration kann nicht vollständig gesichert werden");return;
 }
 auto& f=update;f.dest=p;f.size=size;f.sha=hash;
 char id[33];snprintf(id,sizeof id,"%08lx%08lx%08lx%08lx",(unsigned long)esp_random(),
  (unsigned long)esp_random(),(unsigned long)esp_random(),(unsigned long)esp_random());
 f.id=id;f.first=f.progressAt=millis();
 mbedtls_sha256_init(&f.hash);
 // Newer SDKs erase flash progressively with sequential writes; keep the
 // known-size erase on older SDKs rather than guessing an unsupported flag.
 size_t eraseSize=f.size;
#ifdef OTA_WITH_SEQUENTIAL_WRITES
 eraseSize=OTA_WITH_SEQUENTIAL_WRITES;
#endif
 f.active=!mbedtls_sha256_starts_ret(&f.hash,0)&&esp_ota_begin(f.dest,eraseSize,&f.handle)==ESP_OK;
 if(!f.active){otaFail(500,"OTA-Partition konnte nicht vorbereitet werden");return;}
 f.progressAt=millis();
 otaProgress();
}
static bool otaOwner(JsonDocument& d){
 if(!update.active||!d["id"].is<String>()||d["id"].as<String>()!=update.id){
  error(409,"Kein passender Upload");return false;
 }
 if(otaServiceExpired()){
  otaFail(408,"Übertragung zu lange unterbrochen");return false;
 }
 return true;
}
void otaChunk(){
 // WebServer is synchronous, but each normal request carries at most 4 KiB
 // firmware; the web loop can serve status, cancellation and portal between
 // chunks. A stalled request still has the Arduino core's HTTP read timeout.
 DynamicJsonDocument d(5800);
 if(!otaRequest(d,5650)||!otaOwner(d))return;
 if(!d["offset"].is<size_t>()||!d["data"].is<const char*>()){
  otaFail(400,"Ungültiger Upload-Block");return;
 }
 auto& f=update;const char* encoded=d["data"];size_t n=0;
 uint8_t bytes[ota184::ChunkSize];
 if(mbedtls_base64_decode(bytes,sizeof bytes,&n,(const unsigned char*)encoded,strlen(encoded))||
    !ota184::validChunk(d["offset"].as<size_t>(),f.count,f.size,n)){
  otaFail(409,"Ungültige Blockgröße oder Blockreihenfolge");return;
 }
 if(!f.append(bytes,n)){
  otaFail(500,"Schreiben der Firmware fehlgeschlagen");return;
 }
 otaProgress();
}
void otaFinish(){
 StaticJsonDocument<256> d;
 if(!otaRequest(d,256)||!otaOwner(d))return;
 auto& f=update;
 if(!f.verified()){
  otaFail(400,"Firmware unvollständig, inkompatibel oder SHA-256 falsch");return;
 }
 if(!f.finalize()||!canUpdate()||esp_ota_set_boot_partition(f.dest)!=ESP_OK){
  otaFail(500,"Firmware konnte nicht validiert oder zum Start ausgewählt werden");return;
 }
 net183::record("Übertragen. Neustart");
 event(String("OTA Update angenommen; Zielslot=")+f.dest->label);
 restartRequested=true;restartAt=millis()+1500;
 f.stop();web.send(200,"application/json",String("{\"slot\":\"")+f.dest->label+"\"}");
}
// Reject the old monolithic multipart application upload. The independent
// factory rescue application retains its legacy transfer interface below.
void otaWebUpload(){}
void otaWebUploadResult(){if(auth())error(409,"Firmware bitte im neuen Update-Modus übertragen");}
#else
void otaWebUpload(){
 auto& f=update;
 auto& part=web.upload();
 if(part.status==UPLOAD_FILE_START){
  if(f.seen){f.stop();return;}
  f.seen=true;
  if(!adminCredentials()||!canUpdate()||part.name!="firmware")return;
  f.sha=web.header("X-SHA256");f.sha.toLowerCase();
  String bytes=web.header("X-Thermo");
  f.size=bytes.toInt();f.dest=esp_ota_get_next_update_partition(nullptr);
  if(!f.dest||f.sha.length()!=64||String(f.size)!=bytes||f.size<65536||f.size>f.dest->size)return;
#ifndef TL_RESCUE
  if(!networkPaused()||net183::expired(millis(),net183::started,false)||!net183::backup())return;
#endif
  f.progressAt=millis();
  mbedtls_sha256_init(&f.hash);
  f.active=!mbedtls_sha256_starts_ret(&f.hash,0)&&esp_ota_begin(f.dest,f.size,&f.handle)==ESP_OK;
 }else if(part.status==UPLOAD_FILE_ABORTED)f.stop();
 else if(f.active&&part.status==UPLOAD_FILE_WRITE){
  if(millis()-f.progressAt>=15000){f.stop();return;}
  f.progressAt=millis();
  if(!f.append(part.buf,part.currentSize)){f.stop();return;}
 }else if(f.active&&part.status==UPLOAD_FILE_END){
  if(millis()-f.progressAt>=15000||!f.verified()){f.stop();return;}
  f.finalize();
 }
}
void otaWebUploadResult(){
 if(!auth())return;
 if(!update.complete||!canUpdate()||esp_ota_set_boot_partition(update.dest)!=ESP_OK){
#ifndef TL_RESCUE
  if(networkPaused())net183::record("Update abgelehnt");
#endif
  event("OTA Update abgelehnt");
  error(400,"Update abgelehnt. Modus, Sicherung, Bootloader, BIN und SHA-256 prüfen.");return;
 }
#ifndef TL_RESCUE
 net183::record("Übertragen. Neustart");
#endif
 event(String("OTA Update angenommen; Zielslot=")+update.dest->label);
 restartRequested=true;restartAt=millis()+1500;
 web.send(200,"application/json",String("{\"slot\":\"")+update.dest->label+"\"}");
}
#endif
void handleWeb(){
 web.handleClient();
 // WebServer parses the entire multipart request synchronously.
 #ifdef TL_RESCUE
 if(update.seen){
#ifndef TL_RESCUE
  if(!restartRequested)net183::resume();
#endif
  update.stop();update=Upload();
 }
 #endif
}
