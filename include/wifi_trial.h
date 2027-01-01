#pragma once
#include "network184_policy.h"
#include <atomic>
#ifdef ARDUINO_ARCH_ESP32
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#endif
// The feed and diagnostic workers share one ownership flag. No network
// requests or worker structs are accessed from asynchronous WiFi callbacks.
namespace network184 {
static std::atomic<bool> networkWorker{false}, diagnosticBusy{false};
static bool claimWorker(){bool expected=false;return networkWorker.compare_exchange_strong(expected,true);}
static void releaseWorker(){networkWorker.store(false);}
static bool busy(){return diagnosticBusy.load();}
}
namespace wifiTrial {
enum Phase { Idle, Disable, Ack, Disconnect, Joining, Verified, Failed };
static Phase phase=Idle;
static Config candidate;
static const char* message="";
static uint32_t started=0,lastRetry=0,retryMs=15000,lastAP=0,lastProof=0;
static uint32_t attemptAt=0,connectedCount=0,failedCount=0,lastLostMs=0,lastLinkMs=0;
static long proof=-1; // 0 = association succeeded without a valid clock
static long lastLostAt=0;
static bool attempting=false,conflict=false,association=false;
static unsigned lastReason=0,attemptReason=0;
struct Event {uint8_t kind;uint16_t reason;uint32_t ms;};
static QueueHandle_t events=nullptr;
static std::atomic<unsigned> droppedEvents{0};
static void onEvent(WiFiEvent_t event,WiFiEventInfo_t info){
 Event e={0,0,millis()};
 switch(event){
 case ARDUINO_EVENT_WIFI_STA_CONNECTED:e.kind=1;break;
 case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:e.kind=2;e.reason=info.wifi_sta_disconnected.reason;break;
 case ARDUINO_EVENT_WIFI_STA_GOT_IP:e.kind=3;break;
 case ARDUINO_EVENT_WIFI_STA_LOST_IP:e.kind=4;break;
 default:return;
 }
 if(events&&xQueueSend(events,&e,0)!=pdTRUE)++droppedEvents;
}
static void drainEvents(){
 if(!events)return;
 Event e;
 while(xQueueReceive(events,&e,0)==pdTRUE){
  if(e.kind==1)association=true;
  else if(e.kind==3){++connectedCount;lastLinkMs=e.ms;association=true;}
  else if(e.kind==2||e.kind==4){
   association=false;lastLostMs=e.ms;time_t t=time(nullptr);lastLostAt=validTime(t)?long(t):0;
   if(e.kind==2)lastReason=attemptReason=e.reason;
  }
 }
}
static const char* reasonText(unsigned reason){
 // Espressif wifi_err_reason_t. These are driver observations, not proof of
 // an incorrect password (e.g. a handshake timeout also has RF causes).
 switch(reason){
 case 0:return "Keine Treiberursache erfasst";
 case 2:case 202:return "Authentifizierung nicht erfolgreich";
 case 15:case 204:return "WPA-Handshake abgelaufen";
 case 201:return "Access Point nicht gefunden";
 case 200:return "Beacon-Zeitüberschreitung";
 case 203:return "Assoziation fehlgeschlagen";
 case 4:return "Assoziation wegen Inaktivität beendet";
 case 23:return "802.1X-Authentifizierung fehlgeschlagen";
 case 205:return "Verbindungsaufbau fehlgeschlagen";
 default:return "WLAN-Treiber meldet Trennung";
 }
}
static const char* joinHint(int status){
 if(attemptReason==201||status==WL_NO_SSID_AVAIL)return "WLAN nicht gefunden. SSID, 2,4 GHz und Reichweite prüfen.";
 if(attemptReason==202||attemptReason==15||attemptReason==204||status==WL_CONNECT_FAILED)
  return "Authentifizierung oder Handshake fehlgeschlagen. Passwort, Empfang und Router-Sicherheit prüfen.";
 if(association||status==WL_CONNECTED)return "Verbindung unvollständig. IP-Adresse, DHCP und Zielnetz prüfen.";
 if(status==WL_CONNECTION_LOST)return "Verbindung verloren. Signal und Router prüfen.";
 return "Zeitüberschreitung. Routerprotokoll, Empfang und DHCP prüfen.";
}
static uint32_t displayIP(const IPAddress& a){return (uint32_t(a[0])<<24)|(uint32_t(a[1])<<16)|(uint32_t(a[2])<<8)|a[3];}
static IPAddress address(const String& s){
 uint32_t a=0;network184_policy::parse(s.c_str(),a);
 return IPAddress(a>>24,a>>16,a>>8,a);
}
static bool subnetOverlap(){return network184_policy::apOverlap(displayIP(WiFi.localIP()),displayIP(WiFi.subnetMask()));}
static bool pending(){return phase==Disable||phase==Ack||phase==Disconnect||phase==Joining;}
static bool connecting(){return attempting||pending();}
static void disable(){phase=Disable;started=millis();message="";}
static bool linked(){return WiFi.status()==WL_CONNECTED && uint32_t(WiFi.localIP())!=0;}
static bool applyIP(const Config& c){
 if(c.ipMode=="static")
  return WiFi.config(address(c.ip),address(c.gateway),address(c.mask),address(c.dns1),address(c.dns2));
 // Arduino ESP32 WiFi.config with zero addresses starts the STA DHCP client.
 const IPAddress zero(0,0,0,0);
 return WiFi.config(zero,zero,zero,zero,zero);
}
static bool attemptRejected(uint32_t elapsed){
 return elapsed>=1000&&!association&&(attemptReason==201||attemptReason==202||attemptReason==15||attemptReason==204||attemptReason==205);
}
static void retryLater(uint32_t now){lastRetry=now;retryMs=network184_policy::nextBackoff(retryMs);attempting=false;}
static bool begin(const Config& c){
 if(!WiFi.mode(WIFI_AP_STA)||!applyIP(c))return false;
 WiFi.begin(c.ssid.c_str(),c.wifiPass.c_str()); // asynchronous; deadline in loop
 return true;
}
static void startAttempt(const Config& c){
 attemptAt=millis();attemptReason=0;association=false;
 attempting=begin(c);
 if(!attempting){++failedCount;retryLater(attemptAt);message="STA-IP-Konfiguration nicht anwendbar";}
}
static void resume(const Config& c){
 drainEvents();attempting=false;WiFi.disconnect(false,false);association=false;
 lastRetry=millis();retryMs=15000;
 if(c.mode!="ap"&&c.ssid.length())startAttempt(c);
 else WiFi.mode(WIFI_AP);
}
static void init(const Config& c){
 events=xQueueCreate(24,sizeof(Event));
 if(events)WiFi.onEvent(onEvent);
 lastRetry=millis();retryMs=15000;
 if(c.mode!="ap"&&c.ssid.length())startAttempt(c);
}
static void append(JsonObject d,bool extended){
 d["connected"]=linked();d["dhcp"]=getCfg().ipMode=="dhcp";d["association"]=association||linked();
 d["subnetOverlap"]=conflict||(linked()&&subnetOverlap());
 d["connecting"]=connecting();d["verified"]=proof>=0;d["verifiedAt"]=proof>0?proof:0;
 d["successfulConnections"]=connectedCount;d["failedAttempts"]=failedCount;
 d["lastDisconnectReason"]=lastReason;d["lastDisconnectText"]=reasonText(lastReason);
 d["lastDisconnectAt"]=lastLostAt;d["lastDisconnectUptimeMs"]=lastLostMs;d["lastLinkUptimeMs"]=lastLinkMs;
 d["droppedEvents"]=droppedEvents.load();d["channel"]=WiFi.channel();
 if(linked())d["rssi"]=WiFi.RSSI();
 if(getCfg().mode!="ap"&&!linked()&&!connecting())d["retryInMs"]=retryMs-std::min(retryMs,uint32_t(millis()-lastRetry));
 if(extended){d["apIP"]=WiFi.softAPIP().toString();d["staIP"]=WiFi.localIP().toString();d["staGateway"]=WiFi.gatewayIP().toString();d["staMask"]=WiFi.subnetMask().toString();d["staDns1"]=WiFi.dnsIP(0).toString();d["staDns2"]=WiFi.dnsIP(1).toString();}
}
static void get(){
 if(!auth())return;
 Config c=getCfg();DynamicJsonDocument d(2304);
 append(d.to<JsonObject>(),true);
 d["state"]=pending()?"pending":phase==Failed?"failed":phase==Verified?"ok":"idle";
 d["error"]=message;d["passwordSet"]=c.wifiPass.length()>0;d["ssid"]=c.ssid;d["mode"]=c.mode;
 d["ipMode"]=c.ipMode;d["ip"]=c.ip;d["gateway"]=c.gateway;d["mask"]=c.mask;d["dns1"]=c.dns1;d["dns2"]=c.dns2;
 jsonResponse(d);
}
static void post(){
 if(!auth())return;
 if(checking||networkPaused()||net183::scanning||network184::busy()||pending()||update.active||restartRequested){error(409,"Vorgang läuft oder Firmwareprüfung aktiv");return;}
 if(!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 DynamicJsonDocument d(1536);
 if(web.arg("plain").length()>1024||deserializeJson(d,web.arg("plain"))||
    !d["ssid"].is<String>()||!d["wifiPass"].is<String>()||!d["mode"].is<String>()){
  error(400,"WLAN-Eingaben prüfen");return;
 }
 Config c=getCfg();candidate=c;
 String s=d["ssid"].as<String>(),p=d["wifiPass"].as<String>(),m=d["mode"].as<String>();
 if(p=="********"){error(400,"Platzhalter ist kein Passwort");return;}
 if(!p.length()&&s==c.ssid)p=c.wifiPass;
 if(!s.length()||s.length()>32||strlen(s.c_str())!=s.length()||strlen(p.c_str())!=p.length()||
    p.length()>63||(p.length()&&p.length()<8)||(m!="both"&&m!="sta")){
  error(400,"SSID oder Passwortlänge ungültig");return;
 }
 candidate.ssid=s;candidate.wifiPass=p;candidate.mode=m;
 if(s!=c.ssid){candidate.ipMode="dhcp";candidate.ip=candidate.gateway=candidate.mask=candidate.dns1=candidate.dns2="";}
#define IPFIELD(f) if(d.containsKey(#f)){if(!d[#f].is<String>()){error(400,"IP-Eingaben prüfen");return;}candidate.f=d[#f].as<String>();if(strlen(candidate.f.c_str())!=candidate.f.length()||candidate.f.length()>15){error(400,"IP-Eingabe ungültig");return;}}
 IPFIELD(ipMode);IPFIELD(ip);IPFIELD(gateway);IPFIELD(mask);IPFIELD(dns1);IPFIELD(dns2);
#undef IPFIELD
 if(candidate.ipMode=="dhcp"){candidate.ip=candidate.gateway=candidate.mask=candidate.dns1=candidate.dns2="";}
 else if(candidate.ipMode!="static"||!network184_policy::staticValid(candidate.ip.c_str(),candidate.gateway.c_str(),candidate.mask.c_str(),candidate.dns1.c_str(),candidate.dns2.c_str())){
  error(400,"Statische IP, Gateway, Subnetz und DNS prüfen. 192.168.4.0/24 ist für den Geräte-AP reserviert.");return;
 }
 message="";phase=Ack;
 web.send(202,"application/json","{\"state\":\"pending\"}");
 started=millis();
}
static void fail(const Config& c,const char* why){
 message=why;phase=Failed;candidate=Config();++failedCount;
 // Old configuration has not been overwritten. Restore after a short
 // separation from the failed attempt; retain AP even when credentials fail.
 WiFi.disconnect(false,false);attempting=false;lastRetry=millis();retryMs=15000;
 if(c.mode=="ap")WiFi.mode(WIFI_AP);
}
static void service(const Config& c){
 drainEvents();
 if(update.active||restartRequested||network184::busy())return;
 const uint32_t now=millis(),elapsed=now-started;
 if(!apStarted&&now-lastAP>=10000){lastAP=now;startAP(c);}
 if(phase==Disable){if(elapsed>=1200){resume(c);phase=Idle;}return;}
 if(phase==Ack){
  if(elapsed<1200)return;
  WiFi.mode(WIFI_AP_STA);WiFi.disconnect(false,false);attempting=false;
  phase=Disconnect;started=now;return;
 }
 if(phase==Disconnect){
  if(elapsed<400)return;
  if(WiFi.status()==WL_CONNECTED){
   if(elapsed>=3000)fail(c,"Bisherige WLAN-Verbindung konnte nicht getrennt werden");
   return;
  }
  association=false;attemptReason=0;
  if(!begin(candidate)){fail(c,"STA-IP-Konfiguration nicht anwendbar");return;}
  phase=Joining;started=now;return;
 }
 if(phase==Joining){
  if(linked()&&WiFi.SSID()==candidate.ssid){
   if(subnetOverlap()){conflict=true;fail(c,"Hausnetz überlappt den Geräte-AP (192.168.4.0/24). Router-Subnetz ändern; Gerät bleibt per AP erreichbar.");return;}
   time_t t=time(nullptr);long stamp=validTime(t)?long(t):0;
   // One NVS JSON commits credentials, verified timestamp and optional IP
   // together. No offline/Internet check is required to validate WiFi.
   Config next=c;next.ssid=candidate.ssid;next.wifiPass=candidate.wifiPass;next.mode=candidate.mode;next.ipMode=candidate.ipMode;next.ip=candidate.ip;next.gateway=candidate.gateway;next.mask=candidate.mask;next.dns1=candidate.dns1;next.dns2=candidate.dns2;
   if(!saveConfig(next,0,"","",stamp)){fail(c,"Speichern fehlgeschlagen");return;}
   proof=stamp;candidate=Config();phase=Verified;retryMs=15000;conflict=false;
   if(c.ntp&&c.mode=="ap"){sntp_set_time_sync_notification_cb(ntpCB);configTzTime(TZ,"pool.ntp.org","time.cloudflare.com");}
  }else if(elapsed>=25000||attemptRejected(elapsed))fail(c,joinHint(WiFi.status()));
  return;
 }
 if(c.mode=="ap"||!c.ssid.length()){attempting=false;return;}
 if(linked()){
  if(subnetOverlap()){
   conflict=true;message="Hausnetz überlappt den Geräte-AP. Router-Netz ändern.";
   WiFi.disconnect(false,false);++failedCount;retryLater(now);return;
  }
  lastRetry=now;retryMs=15000;attempting=false;conflict=false;
  time_t t=time(nullptr);
  if(!checking&&(proof<0||(proof==0&&validTime(t)))&&(!lastProof||now-lastProof>=60000)&&WiFi.SSID()==c.ssid){
   lastProof=now;long stamp=validTime(t)?long(t):0;
   if(saveConfig(c,0,"","",stamp))proof=stamp;
  }
 }else if(attempting){
  if(now-attemptAt>=25000||attemptRejected(now-attemptAt)){message=joinHint(WiFi.status());WiFi.disconnect(false,false);++failedCount;retryLater(now);}
 }else if(now-lastRetry>=retryMs){startAttempt(c);}
}
}
