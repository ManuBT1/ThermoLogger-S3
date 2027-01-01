#pragma once
#include <lwip/dns.h>
#include <lwip/tcpip.h>
#include <ping/ping_sock.h>
#include <esp_wifi.h>
// Manually started, never changes or stores credentials. One controlled scan
// when not associated; external probes run in a separate finite worker.
// ICMP failure is only a warning (many routers filter echo requests).
namespace network184 {
enum Status { Pending, Running, OK, Warning, Error, Unknown };
struct Step {Status status;const char* result;const char* help;int code;};
static const char* const labels[]={
 "WLAN-Schnittstelle betriebsbereit","Gewähltes Netzwerk gefunden","Signalstärke ausreichend",
 "Verschlüsselung kompatibel","Authentifizierung erfolgreich","Verbindung zum Access Point hergestellt",
 "IP-Adresse bezogen","Subnetz und IP-Konfiguration plausibel","Gateway erreichbar",
 "DNS-Auflösung erfolgreich","Internetverbindung verfügbar","Wetterdatenquelle erreichbar","Gewässerdatenquelle erreichbar"};
static const char* statusName(Status s){
 switch(s){case Pending:return "pending";case Running:return "running";case OK:return "ok";case Warning:return "warn";case Error:return "error";default:return "unknown";}
}
static Step steps[13]={};
static uint32_t started=0,finished=0,linkAt=0,linkIP=0,scanAt=0;
static long stamp=0;
static int dnsCodes[2]={},httpCodes[2]={},transportCodes[2]={};
static unsigned serial=0;
static bool scanning=false;
static String targetSSID;
static void set(unsigned n,Status status,const char* result,const char* help="",int code=0){
 Lock lock(stateMu);steps[n]={status,result,help,code};
}
static void finish(){
 {Lock lock(stateMu);
  for(auto& step:steps)if(step.status==Pending||step.status==Running)step={Unknown,"Nicht beurteilbar","Vorherige Prüfschritte kontrollieren.",0};
  finished=millis();time_t t=time(nullptr);stamp=validTime(t)?long(t):0;
 }
 targetSSID="";releaseWorker();diagnosticBusy.store(false);
}
static void signal(int rssi){
 set(2,rssi>=-75?OK:Warning,network184_policy::quality(rssi),rssi>=-75?"":"Abstand zum Router verringern; Störquellen und Kanal prüfen.",rssi);
}
static void encryption(int sec){
 // Personal WPA/WPA2/WPA3 are supported by SDK/firmware. Exact WPA3
 // negotiation remains driver-dependent. Enterprise needs other credentials.
 if(sec==5)set(3,Error,"Enterprise-Anmeldung wird nicht unterstützt","Router mit WPA2-Personal oder WPA2/WPA3-Personal nutzen.",sec);
 else if(sec==0||sec==2||sec==3||sec==4||sec==6||sec==7)set(3,sec==0||sec==2?Warning:OK,net183::security(sec),sec==0||sec==2?"WPA2-Personal als Mindestschutz bevorzugen.":"",sec);
 else set(3,Warning,"Kompatibilität nicht bestätigt","Router-Verschlüsselung und WLAN-Treiber prüfen.",sec);
}
static void readAssociation(){
 if(wifiTrial::linked()&&WiFi.SSID()==targetSSID){
  set(1,OK,"Konfiguriertes WLAN verbunden");
  signal(WiFi.RSSI());wifi_ap_record_t ap={};
  if(esp_wifi_sta_get_ap_info(&ap)==ESP_OK)encryption(ap.authmode);
  set(4,OK,"WLAN-Authentifizierung abgeschlossen");
  set(5,OK,"Station verbunden");set(6,OK,"IPv4-Adresse vorhanden");
  bool overlap=wifiTrial::subnetOverlap();
  bool valid=network184_policy::maskValid(wifiTrial::displayIP(WiFi.subnetMask()))&&network184_policy::host(wifiTrial::displayIP(WiFi.localIP()),wifiTrial::displayIP(WiFi.subnetMask()));
  set(7,overlap||!valid?Error:OK,overlap?"Subnetz überlappt den Geräte-AP":valid?"Adressbereich plausibel; kein aktiver Konflikt erkennbar":"IP-Konfiguration unplausibel",overlap?"Hausnetz außerhalb 192.168.4.0/24 konfigurieren.":valid?"Eine doppelte IP-Adresse kann damit nicht ausgeschlossen werden.":"DHCP bzw. statische Netzwerkeinstellungen prüfen.");
 }else{
  unsigned code=wifiTrial::lastReason;
  if(code==202||code==15||code==204)
   set(4,Error,wifiTrial::reasonText(code),"WLAN-Passwort, Signal und Router-Sicherheit prüfen; Ursache nicht eindeutig.",code);
  else if(wifiTrial::association)set(4,OK,"Treiber meldet Assoziation");
  else set(4,Unknown,"Authentifizierung nicht bestätigt","Routerprotokoll und WLAN-Einstellungen prüfen.",code);
  bool associated=wifiTrial::association;
  set(5,associated?OK:Error,associated?"Treiber meldet Assoziation":"Keine aktive STA-Verbindung","SSID, Reichweite und Router kontrollieren.",code);
  set(6,associated?Error:Unknown,"Keine nutzbare STA-IP-Adresse","DHCP-Server und IP-Einstellungen prüfen.");
  if(wifiTrial::conflict)set(7,Error,"Letzte STA-IP überlappt den Geräte-AP","Hausnetz außerhalb 192.168.4.0/24 konfigurieren.");
 }
}
// Asynchronous DNS on lwIP's own TCP/IP thread. Static slots avoid late
// callback use-after-free. A timed-out job remains quarantined until the
// resolver completes; a subsequent diagnostic never starts a duplicate.
struct DNS {const char* name;std::atomic<int> status;DNS(const char* n):name(n),status(0){}};
static DNS weatherDNS("api.open-meteo.com"),gaugeDNS("www.gkd.bayern.de");
static void dnsDone(const char*,const ip_addr_t* address,void* arg){static_cast<DNS*>(arg)->status.store(address?1:-1);}
static void dnsStart(void* arg){
 DNS& d=*static_cast<DNS*>(arg);ip_addr_t answer;
 err_t e=dns_gethostbyname(d.name,&answer,dnsDone,&d);
 if(e==ERR_OK)d.status.store(1);
 else if(e!=ERR_INPROGRESS)d.status.store(-1);
}
static int resolve(DNS& d){
 if(d.status.load()==2)return -2;
 d.status.store(2);
 if(tcpip_callback(dnsStart,&d)!=ERR_OK){d.status.store(-1);return -3;}
 uint32_t now=millis();
 while(d.status.load()==2&&millis()-now<6000)delay(20);
 int result=d.status.load();
 return result==2?-2:result;
}
static std::atomic<bool> pingOK{false},pingEnded{false};
static void pingReply(esp_ping_handle_t,void*){pingOK.store(true);}
static void pingEnd(esp_ping_handle_t,void*){pingEnded.store(true);}
static void checkGateway(){
 set(8,Running,"Prüft Gateway");
 IPAddress gateway=WiFi.gatewayIP();ip_addr_t target;
 if(!uint32_t(gateway)||!ipaddr_aton(gateway.toString().c_str(),&target)){
  set(8,Error,"Kein gültiges Gateway","DHCP oder statisches Gateway prüfen.");return;
 }
 esp_ping_config_t cfg=ESP_PING_DEFAULT_CONFIG();cfg.target_addr=target;cfg.count=1;cfg.timeout_ms=1000;cfg.interval_ms=1000;
 esp_ping_callbacks_t callbacks={};callbacks.on_ping_success=pingReply;callbacks.on_ping_end=pingEnd;
 esp_ping_handle_t ping=nullptr;pingOK=false;pingEnded=false;
 if(esp_ping_new_session(&cfg,&callbacks,&ping)!=ESP_OK){set(8,Unknown,"Gateway-Test nicht gestartet","Speicherreserve prüfen.");return;}
 if(esp_ping_start(ping)==ESP_OK){
  uint32_t now=millis();while(!pingEnded.load()&&millis()-now<2500)delay(20);
 }else pingEnded=true;
 esp_ping_stop(ping);esp_ping_delete_session(ping);
 set(8,pingOK.load()?OK:Warning,pingOK.load()?"Gateway antwortet auf ICMP":"Keine ICMP-Antwort; Gateway kann ICMP blockieren","Router und Gateway-Einstellungen prüfen.");
}
struct Check {uint32_t at;};
static esp_err_t probeEvent(esp_http_client_event_t* ev){
 Check& c=*static_cast<Check*>(ev->user_data);
 return !wifiTrial::linked()||networkPaused()||millis()-c.at>12000?ESP_FAIL:ESP_OK;
}
static void checkHTTP(int i,const String& url){
 set(11+i,Running,"TLS-gesicherte HTTP-Prüfung");
 if(!validTime(time(nullptr))){set(11+i,Unknown,"Gerätezeit nicht gültig","RTC, Zeitquelle und TLS-Zertifikat prüfen.");return;}
 if(!wifiTrial::linked()||networkPaused()){set(11+i,Unknown,"WLAN während Prüfung unterbrochen");return;}
 Check check={millis()};esp_http_client_config_t cfg={};
 cfg.url=url.c_str();cfg.timeout_ms=4000;cfg.cert_pem=feedRoots;cfg.method=HTTP_METHOD_HEAD;
 cfg.disable_auto_redirect=true;cfg.event_handler=probeEvent;cfg.user_data=&check;
 auto client=esp_http_client_init(&cfg);
 if(!client){set(11+i,Unknown,"HTTP-Prüfung nicht gestartet","Speicherreserve prüfen.");return;}
 esp_err_t err=esp_http_client_perform(client);
 int code=esp_http_client_get_status_code(client);
 esp_http_client_cleanup(client);
 {Lock lock(stateMu);httpCodes[i]=code;transportCodes[i]=int(err);}
 if(err!=ESP_OK||code<=0)set(11+i,Warning,"Kein erfolgreicher TLS/HTTP-Transfer","Internet, DNS, Server, Gerätezeit und TLS-Zertifikat prüfen.",int(err));
 else if(code>=200&&code<300)set(11+i,OK,"Quelle antwortet auf HTTPS-HEAD; Dateninhalt nicht geprüft","",code);
 else set(11+i,Warning,"HTTPS-Server antwortet; HTTP-Status prüfen","Datenquelle vorübergehend nicht verfügbar oder HEAD nicht unterstützt.",code);
}
static void worker(void*){
 checkGateway();
 set(9,Running,"Löst Quell-DNS-Namen auf");
 int dns0=resolve(weatherDNS),dns1=resolve(gaugeDNS);
 {Lock lock(stateMu);dnsCodes[0]=dns0;dnsCodes[1]=dns1;}
 set(9,dns0==1&&dns1==1?OK:dns0==1||dns1==1?Warning:Error,dns0==1&&dns1==1?"Beide Quellnamen aufgelöst":dns0==1||dns1==1?"Nur eine Quelle aufgelöst":"Keine Quelle aufgelöst","DNS-Server, Router und Internetverbindung prüfen.");
 set(10,Running,"Prüft tatsächliche HTTPS-Erreichbarkeit");
 feeds::Options o;{Lock lock(stateMu);o=feeds::options;}
 if(dns0==1)checkHTTP(0,"https://api.open-meteo.com/v1/forecast?latitude="+String(o.lat,5)+"&longitude="+String(o.lon,5)+"&current=temperature_2m");
 else set(11,Unknown,"DNS für Quelle nicht aufgelöst","DNS prüfen.");
 if(dns1==1)checkHTTP(1,"https://www.gkd.bayern.de/de/fluesse/wassertemperatur/regnitz/"+String(feeds::stations[o.station])+"/messwerte/tabelle");
 else set(12,Unknown,"DNS für Quelle nicht aufgelöst","DNS prüfen.");
 bool reachable=false;{Lock lock(stateMu);for(int i=0;i<2;i++)if(transportCodes[i]==ESP_OK&&httpCodes[i]>0)reachable=true;}
 if(!wifiTrial::linked()||!validTime(time(nullptr)))set(10,Unknown,"Internetstatus nicht sicher beurteilbar","WLAN und RTC prüfen.");
 else set(10,reachable?OK:Warning,reachable?"Mindestens ein externer HTTPS-Server erreichbar":"Über die geprüften Quellen kein Internetzugang nachgewiesen","Ein Ausfall beider Quellen ist ebenfalls möglich; Router und Internet prüfen.");
 finish();vTaskDelete(nullptr);
}
static void runExternal(){
 if(!wifiTrial::linked()||wifiTrial::subnetOverlap()){finish();return;}
 // Reserve enough contiguous heap for TLS; never cause a reset just to diagnose.
 if(ESP.getFreeHeap()<95000||ESP.getMaxAllocHeap()<30000){set(8,Unknown,"Zu wenig Heap für externe Prüfungen","Später erneut prüfen.");finish();return;}
 if(xTaskCreate(worker,"netdiag",8192,nullptr,1,nullptr)!=pdPASS){set(8,Unknown,"Diagnose-Task nicht startbar","Speicherreserve prüfen.");finish();}
}
static void post(){
 if(!auth())return;
 wifiTrial::drainEvents();
 if(networkPaused()||net183::scanning||wifiTrial::connecting()||busy()||update.active||restartRequested){error(409,"Andere WLAN-Prüfung oder Update läuft. Danach erneut versuchen.");return;}
 if(!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 if(!claimWorker()){error(409,"Online-Abfrage läuft; bitte erneut versuchen.");return;}
 diagnosticBusy=true;
 Config c=getCfg();targetSSID=c.ssid;
 {Lock lock(stateMu);
  ++serial;started=millis();finished=0;stamp=0;linkAt=wifiTrial::lastLinkMs;linkIP=wifiTrial::displayIP(WiFi.localIP());
  for(auto& s:steps)s={Pending,"Ausstehend","",0};
  for(int i=0;i<2;i++){dnsCodes[i]=0;httpCodes[i]=0;transportCodes[i]=0;}
 }
 web.send(202,"application/json","{\"state\":\"running\"}");
 if(c.mode=="ap"||!c.ssid.length()){
  set(0,Warning,"Station deaktiviert oder SSID fehlt","Haus-WLAN in den Einstellungen konfigurieren; AP bleibt aktiv.");finish();return;
 }
 set(0,WiFi.getMode()==WIFI_AP_STA||WiFi.getMode()==WIFI_STA?OK:Error,"STA-Schnittstelle geprüft");
 if(wifiTrial::linked()){
  readAssociation();runExternal();return;
 }
 readAssociation();set(1,Running,"Einmalige WLAN-Suche");
 scanAt=millis();
 scanning=WiFi.scanNetworks(true,true,false,350)!=WIFI_SCAN_FAILED;
 if(!scanning){set(1,Unknown,"WLAN-Suche nicht gestartet","Später erneut versuchen.");finish();}
}
static void service(){
 wifiTrial::drainEvents();
 if(!scanning)return;
 int n=WiFi.scanComplete();
 if(n==WIFI_SCAN_RUNNING&&millis()-scanAt<10000)return;
 if(n==WIFI_SCAN_RUNNING)esp_wifi_scan_stop();
 scanning=false;
 bool found=false;int best=-127,authmode=0;
 for(int i=0;i<n;i++)if(WiFi.SSID(i)==targetSSID&&WiFi.RSSI(i)>best){found=true;best=WiFi.RSSI(i);authmode=WiFi.encryptionType(i);}
 WiFi.scanDelete();
 if(found){set(1,OK,"SSID im 2,4-GHz-Scan sichtbar");signal(best);encryption(authmode);}
 else set(1,n>=0?Warning:Unknown,n>=0?"SSID im Scan nicht gefunden":"Scan abgelaufen oder fehlgeschlagen","2,4 GHz, Reichweite und versteckte SSID prüfen.");
 readAssociation();runExternal();
}
static const char* internetStatus(){
 if(!wifiTrial::linked())return "unavailable";
 Lock lock(stateMu);
 uint32_t now=millis();
 // Fresh verified HTTPS from a feed proves external reachability. An older
 // success, a mere WiFi link or DNS answer does not prove current Internet.
 for(int i=0;i<2;i++){
  const auto& h=feeds::stats[i];
  if(h.httpStatus>0&&h.errorCode==ESP_OK&&uint32_t(now-h.lastAttemptMs)<900000&&int32_t(h.lastAttemptMs-wifiTrial::lastLinkMs)>=0)return "available";
 }
 if(finished&&uint32_t(now-finished)<900000&&linkIP==wifiTrial::displayIP(WiFi.localIP())&&linkAt==wifiTrial::lastLinkMs){
  if(steps[10].status==OK)return "available";
  if(steps[10].status==Warning)return "unknown"; // neither source proves a wider Internet outage
 }
 return "unknown";
}
static void append(JsonObject d,bool extended){
 (void)extended;d["internetStatus"]=internetStatus();
 Lock lock(stateMu);
 d["state"]=busy()?"running":serial?"complete":"idle";d["id"]=serial;
 d["time"]=stamp;d["durationMs"]=serial?(busy()?millis():finished)-started:0;
 JsonArray a=d.createNestedArray("steps");
 for(unsigned i=0;i<13;i++){
  auto x=a.createNestedObject();x["id"]=i+1;x["label"]=labels[i];x["status"]=statusName(steps[i].status);
  x["result"]=steps[i].result?steps[i].result:"Ausstehend";x["help"]=steps[i].help?steps[i].help:"";x["code"]=steps[i].code;
 }
 JsonArray h=d.createNestedArray("httpStatus"),t=d.createNestedArray("transportCodes"),dns=d.createNestedArray("dnsCodes");
 for(int i=0;i<2;i++){h.add(httpCodes[i]);t.add(transportCodes[i]);dns.add(dnsCodes[i]);}
}
static void get(){
 if(!auth())return;
 DynamicJsonDocument d(5000);append(d.to<JsonObject>(),false);jsonResponse(d);
}
static void routes(){web.on("/api/wifi/diagnose",HTTP_POST,post);web.on("/api/wifi/diagnose",HTTP_GET,get);}
}
