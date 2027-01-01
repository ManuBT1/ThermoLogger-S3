#pragma once
#include <WiFiUdp.h>
#include <ESPmDNS.h>
void serviceLocalName(){
 static bool active=false;
 static uint32_t attempt=0;
 static IPAddress previous;
 IPAddress ip=WiFi.localIP();
 bool online=WiFi.status()==WL_CONNECTED && uint32_t(ip);
 if(active&&(!online||ip!=previous)){MDNS.end();active=false;}
 if(online&&!active&&(!attempt||millis()-attempt>=15000)){
  attempt=millis();
  if(MDNS.begin("thermologger")){
   MDNS.addService("http","tcp",80);
   previous=ip;active=true;
  }
 }
}
#include "portal_dns.h"
WiFiUDP portalDNS;
IPAddress portalIP;
bool portalBound=false;
void pollPortal(){
 static uint32_t retry=0;
 IPAddress ip=WiFi.softAPIP();
 if(!apStarted || !uint32_t(ip))return;
 if(!portalBound || ip!=portalIP){
  if(uint32_t(millis()-retry)<1000)return;
  retry=millis();portalDNS.stop();portalIP=ip;
  portalBound=portalDNS.begin(ip,53);
  if(!portalBound)return;
 }
 int n=portalDNS.parsePacket();
 if(n<=0)return;
 uint8_t buf[528],addr[]={ip[0],ip[1],ip[2],ip[3]};
 IPAddress peer=portalDNS.remoteIP();
 uint16_t port=portalDNS.remotePort();
 if(n>512||peer[0]!=ip[0]||peer[1]!=ip[1]||peer[2]!=ip[2]){portalDNS.flush();return;}
 if(portalDNS.read(buf,n)!=n)return;
 size_t count=portalAnswer(buf,n,addr);
 if(count && portalDNS.beginPacket(peer,port)){
  portalDNS.write(buf,count);portalDNS.endPacket();
 }
}
bool portalRedirect(){
 IPAddress ip=WiFi.softAPIP();
 if(!apStarted||web.client().localIP()!=ip||web.method()!=HTTP_GET)return false;
 String host=web.hostHeader();host.toLowerCase();
 if(host==ip.toString()||host==ip.toString()+":80"||host=="thermologger.local")return false;
 web.sendHeader("Cache-Control","no-store");
 web.sendHeader("Location",String("http://")+ip.toString()+"/anmelden");
 web.send(302,"text/plain","ThermoLogger");return true;
}
static void portalHead(){
 web.sendHeader("Cache-Control","no-store");
 web.send(200,"text/html; charset=utf-8","");
}
void registerPortal(){
 web.on("/",HTTP_HEAD,portalHead);
 web.on("/anmelden",HTTP_HEAD,portalHead);
 kiosk::init();
 web.on("/api/public/history",HTTP_GET,kiosk::history);
 web.on("/api/kiosk",HTTP_GET,kiosk::settings);
 web.on("/api/kiosk",HTTP_POST,kiosk::settings);
 web.on("/",HTTP_GET,publicDashboard);
 web.on("/anmelden",HTTP_GET,publicDashboard);
 web.on("/api/public",HTTP_GET,publicValues);
 const char* probes[]={"/generate_204","/gen_204","/hotspot-detect.html",
  "/library/test/success.html","/connecttest.txt","/ncsi.txt","/redirect",
  "/canonical.html","/success.txt","/check_network_status.txt"};
 for(auto path:probes){
  web.on(path,HTTP_GET,publicDashboard);
  web.on(path,HTTP_HEAD,portalHead);
 }
}
