// Host simulation of actual 1.8.4 WLAN trial/normal reconnect manager.
// g++ -std=c++11 -I.pio/libdeps/s3_cam/ArduinoJson/src tests/wifi182.cpp -o /tmp/wifi && /tmp/wifi
#include <ArduinoJson.h>
#include <cassert>
#include <ctime>
#include <cstring>
#include <string>
#include <algorithm>
#include <deque>
#include <vector>
using String=std::string;
struct Config{
 String mode="both",ssid="old",wifiPass="abcdefgh",ipMode="dhcp",ip,gateway,mask,dns1,dns2;bool ntp=false;
} saved;
Config getCfg(){return saved;}
bool authenticated=true,restartRequested=false,apStarted=true,failNvs=false,checking=false;
struct {bool active=false;} update;
bool networkPaused(){return false;}
namespace net183 {bool scanning=false;}
bool auth(){return authenticated;}
uint32_t ms=100;
uint32_t millis(){return ms;}
bool validTime(time_t t){return t>0;}
int writes=0;
bool saveConfig(const Config& next,int,String,String,long stamp){
 assert(stamp>0);if(failNvs)return false;
 saved=next;writes++;return true;
}
void startAP(const Config&){apStarted=true;}
constexpr int WIFI_AP=1,WIFI_AP_STA=2,WL_CONNECTED=3,WL_NO_SSID_AVAIL=1,WL_CONNECT_FAILED=4,WL_CONNECTION_LOST=5;
struct IPAddress {
 uint8_t bytes[4]={};
 IPAddress(){}
 IPAddress(uint8_t a,uint8_t b,uint8_t c,uint8_t d){bytes[0]=a;bytes[1]=b;bytes[2]=c;bytes[3]=d;}
 uint8_t operator[](int i)const{return bytes[i];}
 explicit operator uint32_t()const{return uint32_t(bytes[0])|uint32_t(bytes[1])<<8|uint32_t(bytes[2])<<16|uint32_t(bytes[3])<<24;}
 String toString()const{return std::to_string(bytes[0])+"."+std::to_string(bytes[1])+"."+std::to_string(bytes[2])+"."+std::to_string(bytes[3]);}
};
struct QueueStub{size_t size=0;std::deque<std::vector<unsigned char>> data;} eventQueue;
typedef QueueStub* QueueHandle_t;
constexpr int pdTRUE=1;
QueueHandle_t xQueueCreate(int,size_t size){eventQueue.size=size;eventQueue.data.clear();return &eventQueue;}
int xQueueSend(QueueHandle_t q,const void* ptr,int){
 if(q->data.size()>=24)return 0;
 auto p=static_cast<const unsigned char*>(ptr);q->data.emplace_back(p,p+q->size);return pdTRUE;
}
int xQueueReceive(QueueHandle_t q,void* ptr,int){
 if(q->data.empty())return 0;
 memcpy(ptr,q->data.front().data(),q->size);q->data.pop_front();return pdTRUE;
}
enum WiFiEvent_t{ARDUINO_EVENT_WIFI_STA_CONNECTED,ARDUINO_EVENT_WIFI_STA_DISCONNECTED,ARDUINO_EVENT_WIFI_STA_GOT_IP,ARDUINO_EVENT_WIFI_STA_LOST_IP};
struct WiFiEventInfo_t{struct{unsigned reason;}wifi_sta_disconnected;};
struct Station{
 int attempts=0,net=0,configs=0;IPAddress ip,desired;
 String ssid,key;
 int status(){return uint32_t(ip)?WL_CONNECTED:0;}
 IPAddress localIP(){return ip;}
 IPAddress softAPIP(){return IPAddress(192,168,4,1);}
 IPAddress subnetMask(){return IPAddress(255,255,255,0);}
 IPAddress dnsIP(int){return IPAddress(1,1,1,1);}
 IPAddress gatewayIP(){return IPAddress(192,168,1,1);}
 int channel(){return 1;}
 int RSSI(){return -60;}
 String SSID(){return ssid;}
 bool mode(int m){net=m;return true;}
 void disconnect(bool,bool){ip=IPAddress();}
 void begin(String s,String p){++attempts;ssid=s;key=p;}
 bool config(IPAddress a,IPAddress,IPAddress,IPAddress,IPAddress){++configs;desired=a;return true;}
 void (*handler)(WiFiEvent_t,WiFiEventInfo_t)=nullptr;
 void onEvent(void(*cb)(WiFiEvent_t,WiFiEventInfo_t)){handler=cb;}
 void emit(WiFiEvent_t e,unsigned reason=0){WiFiEventInfo_t info={{reason}};assert(handler);handler(e,info);}
} WiFi;
struct Mime {bool startsWith(const char*){return true;}};
int response=0;
struct {
 String body;
 Mime header(String){return {};}
 String arg(String){return body;}
 void send(int code,String,String){response=code;}
} web;
String json;
void jsonResponse(JsonDocument& d){json.clear();serializeJson(d,json);}
void error(int code,const char*){response=code;}
int ntpCB=0,TZ=0;
void sntp_set_time_sync_notification_cb(int){}
void configTzTime(int,String,String){}
#include "../include/wifi_trial.h"
void tick(unsigned step){ms+=step;wifiTrial::service(getCfg());}
void link(){WiFi.ip=IPAddress(192,168,1,12);}
int main(){
 using namespace wifiTrial;
 link();WiFi.ssid=saved.ssid;
 web.body=R"({"ssid":"old","wifiPass":"********","mode":"both"})";
 post();assert(response==400&&!pending()&&!writes);
 web.body=R"({"ssid":"old","wifiPass":"  new pass  ","mode":"both"})";
 authenticated=false;post();assert(!pending());authenticated=true;
 checking=true;post();assert(response==409&&!pending());checking=false;
 post();assert(response==202&&pending());post();assert(response==409);
 tick(1100);assert(uint32_t(WiFi.ip));tick(100);assert(!uint32_t(WiFi.ip));
 tick(400);assert(WiFi.key=="  new pass  "&&writes==0);
 tick(25000);assert(phase==Failed&&writes==0&&saved.wifiPass=="abcdefgh");
 tick(15000);assert(WiFi.key=="abcdefgh"&&connecting());
 post();tick(1200);tick(400);link();tick(1);assert(writes==1&&saved.wifiPass=="  new pass  ");
 get();assert(json.find("new pass")==String::npos&&json.find("\"verified\":true")!=String::npos);
 web.body=R"({"ssid":"old","wifiPass":"","mode":"both","ipMode":"static","ip":"192.168.1.12","mask":"255.255.255.0","gateway":"192.168.1.1","dns1":"1.1.1.1"})";
 post();tick(1200);tick(400);assert(WiFi.key==saved.wifiPass&&WiFi.desired.toString()=="192.168.1.12");
 link();tick(1);assert(phase==Verified&&writes==2&&saved.ipMode=="static");
 web.body=R"({"ssid":"old","wifiPass":"","mode":"both","ipMode":"dhcp"})";
 post();tick(1200);tick(400);assert(!uint32_t(WiFi.desired));link();tick(1);assert(saved.ipMode=="dhcp"&&writes==3);
 web.body=R"({"ssid":"new","wifiPass":"12345678","mode":"both","ipMode":"static","ip":"192.168.4.20","mask":"255.255.255.0","gateway":"192.168.4.1","dns1":"1.1.1.1"})";
 post();assert(response==400&&writes==3&&!pending());
 web.body=R"({"ssid":"new","wifiPass":"12345678","mode":"both"})";
 post();tick(1200);tick(400);WiFi.ip=IPAddress(192,168,4,20);tick(1);
 assert(phase==Failed&&conflict&&saved.ssid=="old");
 failNvs=true;post();tick(1200);tick(400);link();tick(1);assert(phase==Failed&&saved.ssid=="old");
 int tries=WiFi.attempts;tick(14999);assert(WiFi.attempts==tries);tick(1);assert(WiFi.attempts==tries+1);
 tick(24999);assert(WiFi.attempts==tries+1&&connecting());tick(1);assert(!connecting());
 tick(29999);assert(WiFi.attempts==tries+1);tick(1);assert(WiFi.attempts==tries+2);
 saved.mode="ap";disable();tick(1200);assert(WiFi.net==WIFI_AP);
 // Actual callback queue; wrong authentication terminates the current attempt
 // earlier than DHCP timeout, then a later reconnect can succeed.
 saved.mode="both";init(saved);assert(connecting());
 WiFi.emit(ARDUINO_EVENT_WIFI_STA_DISCONNECTED,202);tick(1000);
 assert(!connecting()&&lastReason==202&&failedCount>0);
 tick(30000);assert(connecting());link();WiFi.emit(ARDUINO_EVENT_WIFI_STA_CONNECTED);WiFi.emit(ARDUINO_EVENT_WIFI_STA_GOT_IP);tick(1);
 assert(linked()&&!connecting()&&connectedCount==1&&association);
 WiFi.disconnect(false,false);WiFi.emit(ARDUINO_EVENT_WIFI_STA_DISCONNECTED,200);tick(15000);
 assert(connecting()&&lastReason==200); // router-link loss, AP mode preserved
 // Feed/diagnosis arbitration takes exactly one owner.
 assert(network184::claimWorker());assert(!network184::claimWorker());network184::releaseWorker();assert(network184::claimWorker());network184::releaseWorker();
}
