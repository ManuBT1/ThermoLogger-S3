// g++ -std=c++11 -I.pio/libdeps/s3_cam/ArduinoJson/src tests/wifi182.cpp -o /tmp/wifi && /tmp/wifi
#include <ArduinoJson.h>
#include <cassert>
#include <ctime>
#include <cstring>
#include <string>
using String=std::string;
struct Config{String mode="both",ssid="old",wifiPass="abcdefgh";bool ntp=false;} saved;
Config getCfg(){return saved;}
bool authenticated=true,restartRequested=false,apStarted=true,failNvs=false;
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
constexpr int WIFI_AP=1,WIFI_AP_STA=2,WL_CONNECTED=3;
struct Station{
 int attempts=0,net=0;uint32_t ip=0;
 String ssid,key;
 int status(){return ip?WL_CONNECTED:0;}
 uint32_t localIP(){return ip;}
 String SSID(){return ssid;}
 void mode(int m){net=m;}
 void disconnect(bool,bool){ip=0;}
 void begin(String s,String p){++attempts;ssid=s;key=p;}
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
int main(){
 using namespace wifiTrial;
 WiFi.ip=1;WiFi.ssid=saved.ssid;
 web.body=R"({"ssid":"old","wifiPass":"********","mode":"both"})";
 post();assert(response==400&&!pending()&&!writes);
 web.body=R"({"ssid":"old","wifiPass":"  new pass  ","mode":"both"})";
 authenticated=false;post();assert(!pending());authenticated=true;
 post();assert(response==202&&pending());post();assert(response==409);
 tick(1100);assert(WiFi.ip);tick(100);assert(!WiFi.ip);
 tick(400);assert(WiFi.key=="  new pass  "&&writes==0);
 tick(25000);assert(phase==Failed&&writes==0&&WiFi.key=="abcdefgh");
 post();tick(1200);tick(400);WiFi.ip=1;tick(1);assert(writes==1&&saved.wifiPass=="  new pass  ");
 get();assert(json.find("new pass")==String::npos&&json.find("\"verified\":true")!=String::npos);
 web.body=R"({"ssid":"old","wifiPass":"","mode":"both"})";
 post();tick(1200);tick(400);assert(WiFi.key==saved.wifiPass);
 WiFi.ip=1;tick(1);assert(phase==Verified&&writes==2);
 web.body=R"({"ssid":"new","wifiPass":"12345678","mode":"both"})";
 failNvs=true;post();tick(1200);tick(400);WiFi.ip=1;tick(1);assert(phase==Failed&&saved.ssid=="old");
 int tries=WiFi.attempts;tick(29999);assert(WiFi.attempts==tries);tick(1);assert(WiFi.attempts==tries+1);
 tick(59999);assert(WiFi.attempts==tries+1);tick(1);assert(WiFi.attempts==tries+2);
 saved.mode="ap";disable();tick(1200);assert(WiFi.net==WIFI_AP);
}
