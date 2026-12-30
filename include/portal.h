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
void registerPortal(){
 web.on("/anmelden",HTTP_GET,[]{
  if(portalRedirect())return;
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"text/html; charset=utf-8",R"HTML(<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>ThermoLogger anmelden</title><style>body{background:#102838;color:#fff;font:18px/1.5 system-ui;margin:12vh auto;padding:24px;max-width:420px}a{display:block;text-align:center;padding:14px;background:#82ead2;color:#123;border-radius:14px;font-weight:bold;text-decoration:none}</style><small>THERMOLOGGER S3 · LOKALES WLAN</small><h1>Willkommen</h1><p>Mit <b>admin</b> und deinem Gerätepasswort anmelden. Für die Messwerte brauchst du kein Internet.</p><a href="/">Zur Anmeldung</a><p>Falls das Fenster schließt, öffne diese Adresse im Browser.</p><b id="ip"></b><script>document.getElementById('ip').textContent=location.origin</script><p>Im Haus-WLAN bei verbundenem Logger<br><strong>http://thermologger.local</strong><br>Mit eingerichtetem DNS auch <strong>http://thermo.logger</strong></p></html>)HTML");
 });
}
