#pragma once
// Owned by loop() and its synchronous HTTP handlers. Never persist trial
// credentials in the SDK. The AP stays enabled even in legacy "sta" mode.
namespace wifiTrial {
enum Phase { Idle, Disable, Ack, Disconnect, Joining, Verified, Failed };
static Phase phase=Idle;
static String ssid,pass,mode;
static const char* message="";
static uint32_t started=0,lastRetry=0,retryMs=30000,lastAP=0,lastProof=0;
static long proof=-1; // 0 = association succeeded without a valid clock
static const char* joinHint(int status){
 switch(status){
 case WL_NO_SSID_AVAIL:return "WLAN nicht gefunden. SSID, 2,4 GHz und Reichweite prüfen.";
 case WL_CONNECT_FAILED:return "Verbindungsaufbau fehlgeschlagen. Passwort und Router-Sicherheit prüfen.";
 case WL_CONNECTED:return "Verbindung unvollständig. IP-Adresse, DHCP und Zielnetz prüfen.";
 case WL_CONNECTION_LOST:return "Verbindung verloren. Signal und Router prüfen.";
 default:return "Zeitüberschreitung. Routerprotokoll, Empfang und DHCP prüfen.";
 }
}
static bool overlapsAP(uint32_t sta,uint32_t ap,uint32_t mask){
 return sta && ap && mask && ((sta & mask)==(ap & mask));
}
static bool pending(){return phase==Disable||phase==Ack||phase==Disconnect||phase==Joining;}
static void disable(){phase=Disable;started=millis();message="";}
static bool linked(){return WiFi.status()==WL_CONNECTED && uint32_t(WiFi.localIP())!=0;}
static void get(){
 if(!auth())return;
 Config c=getCfg();
 DynamicJsonDocument d(768);
 d["state"]=pending()?"pending":phase==Failed?"failed":phase==Verified?"ok":"idle";
 d["error"]=message;
 d["subnetOverlap"]=linked() && overlapsAP(uint32_t(WiFi.localIP()),uint32_t(WiFi.softAPIP()),uint32_t(WiFi.subnetMask()));d["verified"]=proof>=0;d["verifiedAt"]=proof>0?proof:0;
 d["passwordSet"]=c.wifiPass.length()>0;d["connected"]=linked();
 d["ssid"]=c.ssid;d["mode"]=c.mode;
 jsonResponse(d);
}
static void post(){
 if(!auth())return;
 if(networkPaused()||net183::scanning||pending()||update.active||restartRequested){error(409,"Vorgang läuft");return;}
 if(!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 DynamicJsonDocument d(768);
 if(web.arg("plain").length()>512||deserializeJson(d,web.arg("plain"))||
    !d["ssid"].is<String>()||!d["wifiPass"].is<String>()||!d["mode"].is<String>()){
  error(400,"WLAN-Eingaben prüfen");return;
 }
 Config c=getCfg();
 String s=d["ssid"].as<String>(),p=d["wifiPass"].as<String>(),m=d["mode"].as<String>();
 if(p=="********"){error(400,"Platzhalter ist kein Passwort");return;}
 if(!p.length()&&s==c.ssid)p=c.wifiPass;
 if(!s.length()||s.length()>32||strlen(s.c_str())!=s.length()||strlen(p.c_str())!=p.length()||
    p.length()>63||(p.length()&&p.length()<8)||(m!="both"&&m!="sta")){
  error(400,"SSID oder Passwortlänge ungültig");return;
 }
 ssid=s;pass=p;mode=m;message="";phase=Ack;
 web.send(202,"application/json","{\"state\":\"pending\"}");
 started=millis();
}
static void restore(const Config& c){
 WiFi.disconnect(false,false);
 if(c.mode!="ap"&&c.ssid.length())WiFi.begin(c.ssid.c_str(),c.wifiPass.c_str());
 else WiFi.mode(WIFI_AP);
 lastRetry=millis();retryMs=30000;
}
static void fail(const Config& c,const char* why){
 message=why;phase=Failed;pass="";restore(c);
}
static void service(const Config& c){
 if(update.active||restartRequested)return;
 const uint32_t now=millis(),elapsed=now-started;
 if(!apStarted&&now-lastAP>=10000){lastAP=now;startAP(c);}
 if(phase==Disable){if(elapsed>=1200){restore(c);phase=Idle;}return;}
 if(phase==Ack){
  if(elapsed<1200)return;
  WiFi.mode(WIFI_AP_STA);WiFi.disconnect(false,false);
  phase=Disconnect;started=now;return;
 }
 if(phase==Disconnect){
  // Never count the old station connection as verification of a new key.
  if(elapsed<400)return;
  if(WiFi.status()==WL_CONNECTED){
   if(elapsed>=3000)fail(c,"Bisherige WLAN-Verbindung konnte nicht getrennt werden");
   return;
  }
  WiFi.begin(ssid.c_str(),pass.c_str());phase=Joining;started=now;return;
 }
 if(phase==Joining){
  if(linked()&&WiFi.SSID()==ssid){
   Config next=c;next.ssid=ssid;next.wifiPass=pass;next.mode=mode;
   time_t t=time(nullptr);long stamp=validTime(t)?long(t):0;
   if(!saveConfig(next,0,"","",stamp)){fail(c,"Speichern fehlgeschlagen");return;}
   proof=stamp;pass="";phase=Verified;retryMs=30000;
   if(c.ntp&&c.mode=="ap"){sntp_set_time_sync_notification_cb(ntpCB);configTzTime(TZ,"pool.ntp.org","time.cloudflare.com");}
  }else if(elapsed>=25000)fail(c,joinHint(WiFi.status()));
  return;
 }
 if(c.mode=="ap"||!c.ssid.length())return;
 if(linked()){
  lastRetry=now;retryMs=15000;
  // Adopt previously working 1.8.1 settings once. Avoid NVS writes on every reconnect.
  time_t t=time(nullptr);
  if((proof<0||(proof==0&&validTime(t)))&&(!lastProof||now-lastProof>=60000)&&WiFi.SSID()==c.ssid){
   lastProof=now;long stamp=validTime(t)?long(t):0;
   if(saveConfig(c,0,"","",stamp))proof=stamp;
  }
 }else if(now-lastRetry>=retryMs){
  lastRetry=now;retryMs=retryMs>=150000?300000:retryMs*2;
  WiFi.begin(c.ssid.c_str(),c.wifiPass.c_str());
 }
}
}
