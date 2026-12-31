#pragma once
#include <mbedtls/base64.h>

// Basic authentication is requested only for the admin application and private APIs.
bool adminCredentials(){
 const Config c=getCfg();
 String header=web.header("Authorization");
 if(!header.startsWith("Basic ")||header.length()>350)return false;
 unsigned char decoded[260]={};
 size_t n=0;
 if(mbedtls_base64_decode(decoded,sizeof(decoded)-1,&n,
     reinterpret_cast<const unsigned char*>(header.c_str()+6),header.length()-6)!=0)return false;
 if(memchr(decoded,0,n))return false;
 char* colon=strchr(reinterpret_cast<char*>(decoded),':');
 if(!colon)return false;
 *colon=0;
 String user(reinterpret_cast<char*>(decoded));user.trim();
 bool ok=user=="admin" && c.adminPass.length() && c.adminPass==colon+1;
 memset(decoded,0,sizeof decoded);
 return ok;
}
void publicValues(){
 const State s=getState();
 const Config c=getCfg();
 StaticJsonDocument<256> d;
 if(c.airEnabled&&isfinite(s.a))d["air"]=s.a;
 if(c.waterEnabled&&isfinite(s.w))d["water"]=s.w;
 if(c.humidity&&isfinite(s.rh))d["rh"]=s.rh;
 d["age"]=s.lastSample?uint32_t(millis()-s.lastSample)/1000:0;
 String out;serializeJson(d,out);
 web.sendHeader("Cache-Control","no-store");
 web.send(200,"application/json",out);
}
const char PUBLIC_UI[] PROGMEM=R"PAGE(<!doctype html><html lang="de"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ThermoLogger · Aktuelle Werte</title>
<style>body{background:#102838;color:#fff;font:16px/1.5 system-ui;margin:6vh auto;padding:16px;max-width:620px}
header,article{display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap}
article{background:#193b4a;padding:20px;margin:12px 0;border-radius:16px}strong{font-size:1.55rem}
a{display:inline-block;background:#82ead2;color:#123;padding:10px 16px;border-radius:12px;text-decoration:none}
small,p{color:#c6dbe2}</style><header><b>ThermoLogger S3</b><a href="/admin">Anmelden</a></header>
<h1>Aktuelle Werte</h1><article>Außenluft<strong id="air">–</strong></article>
<article>Wasser<strong id="water">–</strong></article><article>Luftfeuchte<strong id="rh">–</strong></article>
<p id="info" role="status">Messwerte werden geladen …</p><hr>
<h2>Verwaltung</h2><p>Für Verlauf, Einstellungen und Updates mit dem Gerätekonto anmelden.</p>
<a href="/admin">Zur Anmeldung</a><p>Direkt im Geräte-WLAN erreichbar unter http://192.168.4.1/</p>
<script>
async function refresh(){
 const ac=new AbortController(),timer=setTimeout(()=>ac.abort(),4500);
 try{
  const res=await fetch('/api/public',{cache:'no-store',signal:ac.signal});
  if(!res.ok)throw Error();
  const data=await res.json();
  for(const key of ['air','water','rh'])document.getElementById(key).textContent=
   Number.isFinite(data[key])?data[key].toFixed(1).replace('.',',')+(key==='rh'?' %':' °C'):'–';
  document.getElementById('info').textContent='Lokale Messung · '+(data.age>90?'veraltet · ':'')+'vor '+data.age+' s';
 }catch(e){document.getElementById('info').textContent='Verbindung unterbrochen · Werte eventuell veraltet';}
 finally{clearTimeout(timer);setTimeout(refresh,10000)}
}
refresh()
</script></html>)PAGE";
void publicDashboard(){
 if(portalRedirect())return;
 web.sendHeader("Cache-Control","no-store");
 web.send_P(200,"text/html; charset=utf-8",PUBLIC_UI);
}
