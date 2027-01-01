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
#include "kiosk_policy.h"
bool auth();
void error(int,const char*);
void jsonResponse(JsonDocument&);
float onlineValue(int);
namespace kiosk {
Options cfg;
Hour* hours=nullptr;
void init(){
 if(prefs.getBytesLength("kiosk183")==sizeof(Options)){
  Options loaded;
  if(prefs.getBytes("kiosk183",&loaded,sizeof loaded)==sizeof loaded)cfg=loaded;
 }
 for(auto& n:cfg.names)n[48]=0;
 hours=static_cast<Hour*>(calloc(169,sizeof(Hour)));
}
String label(int i,const Config& c){
 if(cfg.names[i][0])return cfg.names[i];
 if(i==0)return c.waterName;
 if(i==1)return c.airName;
 if(i==2)return "Luftfeuchte";
 if(i==3)return "Taupunkt";
 if(i<10)return c.extra[i-4].name.length()?c.extra[i-4].name:"Fühler "+String(i-1);
 if(i>=18)return i==18?"Standortwetter":"Gewässer online";
 const char* labels[]={"Temperatur","Luftfeuchte","Taupunkt","Absolute Feuchte"};
 return (i<14?c.inside:c.outside)+" · "+labels[(i-10)%4];
}
const char* unit(int i){
 return i==2||i==11||i==15?"%":i==13||i==17?"g/m³":"°C";
}
float readChannel(int i,const Config& c,const State& s){
 if(i>=18)return onlineValue(i);
 if(!s.lastSample||uint32_t(millis()-s.lastSample)>uint32_t(c.measure+15)*1000)return NAN;
 if(i==0)return c.waterEnabled?s.w:NAN;
 if(i==1)return c.airEnabled?s.a:NAN;
 if(i==2)return c.humidity?s.rh:NAN;
 if(i==3)return c.humidity?therm::dew(s.a,s.rh):NAN;
 if(i<10?!c.extra[i-4].enabled:i<14?!c.dhtIn:!c.dhtOut)return NAN;
 return s.channels[i-4];
}
// One snapshot per hour, kept in RAM. Only public channels enter the ring.
void sample(){
 if(!hours)return;
 time_t now=time(nullptr);
 if(!validTime(now))return;
 if(journal::previewReady.load()){
  const auto& a=journal::previewRow;
  Hour& saved=hours[(a.t/3600)%169];
  if(recent(a.t,now)&&saved.t<a.t){
   saved.t=a.t;
   for(int i=0;i<N;i++){
    const auto& f=a.fields[i];
    saved.values[i]=permitted(cfg.mask,i)&&f.count&&f.mean>-327000&&f.mean<327000?int16_t(lroundf(f.mean/10.f)):INT16_MIN;
   }
  }
  journal::previewReady.store(false);
 }
 Hour& row=hours[(now/3600)%169];
 if(row.t&&row.t/3600==now/3600)return;
 auto c=getCfg();auto s=getState();
 if(!s.lastSample)return;
 row.t=now;
 for(int i=0;i<N;i++){
  float v=permitted(cfg.mask,i)&&(i<18||onlineEpoch(i)/3600==now/3600)?readChannel(i,c,s):NAN;
  row.values[i]=isfinite(v)&&fabs(v)<327?int16_t(lroundf(v*100)):INT16_MIN;
 }
}
void settings(){
 if(!auth())return;
 DynamicJsonDocument d(6144);
 if(web.method()==HTTP_POST){
  String json=web.arg("plain");
  if(!web.header("Content-Type").startsWith("application/json")||json.length()>4096||
     deserializeJson(d,json)||!d["combined"].is<bool>()||d["rows"].size()!=N){error(400,"Ungültige Kanalliste");return;}
  Options next;next.mask=0;next.combined=d["combined"].as<bool>();
  for(int i=0;i<N;i++){
   JsonVariant v=d["rows"][i];
   if(!v["name"].is<String>()||!v["color"].is<uint32_t>()||v["color"].as<uint32_t>()>0x1000000||!v["show"].is<bool>()){error(400,"Kanal prüfen");return;}
   String n=v["name"].as<String>();n.trim();
   if(n.length()>48){error(400,"Name länger als 48 Bytes");return;}
   n.toCharArray(next.names[i],49);
   next.colors[i]=v["color"].as<uint32_t>();
   if(v["show"].as<bool>())next.mask|=1u<<i;
  }
  if(prefs.putBytes("kiosk183",&next,sizeof next)!=sizeof next){error(500,"Speichern fehlgeschlagen");return;}
  if(hours)for(int i=0;i<N;i++)if((next.mask^cfg.mask)&(1u<<i))for(int j=0;j<169;j++)hours[j].values[i]=INT16_MIN;
  cfg=next;d.clear();
 }
 auto c=getCfg();
 d["combined"]=cfg.combined;
 auto rows=d.createNestedArray("rows");
 for(int i=0;i<N;i++){
  auto r=rows.createNestedObject();r["name"]=cfg.names[i];r["label"]=label(i,c);r["unit"]=unit(i);
  r["show"]=permitted(cfg.mask,i);r["color"]=cfg.colors[i];
 }
 if(d.overflowed()){error(503,"Speicher knapp");return;}
 jsonResponse(d);
}
void history(){
 if(networkPaused()){error(503,"Update aktiv");return;}
 String id=web.arg("id");
 int i=id.toInt();
 if(web.args()!=1||id!=String(i)||!permitted(cfg.mask,i)){error(404,"Nicht verfügbar");return;}
 time_t now=time(nullptr);
 DynamicJsonDocument d(9216);
 auto rows=d.createNestedArray("points");
 if(hours&&validTime(now))for(int j=168;j>=0;j--){
  auto& hour=hours[(now/3600-j)%169];
  if(!recent(hour.t,now)||hour.values[i]==INT16_MIN)continue;
  auto p=rows.createNestedArray();p.add(hour.t);p.add(hour.values[i]/100.f);
 }
 if(d.overflowed()){error(503,"Speicher knapp");return;}
 jsonResponse(d);
}
}
void publicValues(){
 const State s=getState();const Config c=getCfg();
 DynamicJsonDocument d(6144);time_t now=time(nullptr);
 d["epoch"]=validTime(now)?now:0;d["combined"]=kiosk::cfg.combined;
 auto rows=d.createNestedArray("rows");
 for(int i=0;i<kiosk::N;i++){
  if(!kiosk::permitted(kiosk::cfg.mask,i))continue;
  auto r=rows.createNestedObject();r["id"]=i;r["label"]=kiosk::label(i,c);r["unit"]=kiosk::unit(i);r["color"]=kiosk::cfg.colors[i];
  float v=kiosk::readChannel(i,c,s);
  if(isfinite(v)){
   r["value"]=v;
   if(i>=18)r["measured"]=onlineEpoch(i);
  }
 }
 if(d.overflowed()){error(503,"Speicher knapp");return;}
 jsonResponse(d);
}
const char PUBLIC_UI[] PROGMEM=R"PAGE(<!doctype html><html lang="de"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ThermoLogger · Aktuelle Werte</title>
<style>body{background:#102838;color:#fff;font:16px/1.5 system-ui;margin:6vh auto;padding:16px;max-width:620px}
header,article{display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap}
article{background:#193b4a;padding:20px;margin:12px 0;border-radius:16px}strong{font-size:1.55rem}
a{display:inline-block;background:#82ead2;color:#123;padding:10px 16px;border-radius:12px;text-decoration:none}
small,p{color:#c6dbe2}</style><header><b>ThermoLogger S3</b><a href="/admin">Anmelden</a></header>
<h1>Aktuelle Werte</h1><div id="values"></div><p id="info" role="status">Messwerte werden geladen …</p>
<article id="history" style="display:none"><b id="historyName"></b><canvas width="580" height="130" style="width:100%" id="graph"></canvas><small id="range"></small></article>
<p>Eine Kachel öffnet den Stundenverlauf der letzten sieben Tage seit dem letzten Start.</p><hr>
<h2>Verwaltung</h2><p>Für Einstellungen, Export und Updates mit dem Gerätekonto anmelden.</p>
<a href="/admin">Zur Anmeldung</a><p>Direkt im Geräte-WLAN erreichbar unter http://192.168.4.1/</p>
<script>
const el=id=>document.getElementById(id);
let selected=-1;
async function drawHistory(r){
 selected=r.id;
 const box=el('history'),ctx=el('graph').getContext('2d');
 box.style.display='flex';el('historyName').textContent=r.label+' · '+r.unit;
 ctx.clearRect(0,0,580,130);el('range').textContent='Lade Verlauf …';
 try{
  const reply=await fetch('/api/public/history?id='+r.id,{cache:'no-store'});
  if(!reply.ok)throw Error();
  const {points}=await reply.json();
  if(selected!==r.id)return;
  if(!points.length){el('range').textContent='Noch keine Messpunkte';return}
  const numbers=points.map(p=>p[1]),lo=Math.min(...numbers),hi=Math.max(...numbers);
  const a=points[0][0],b=points[points.length-1][0];
  ctx.fillStyle=ctx.strokeStyle='#82ead2';ctx.lineWidth=2;ctx.beginPath();
  points.forEach(([t,v],i)=>{
   const x=4+572*(t-a)/Math.max(1,b-a),y=125-120*(v-lo)/Math.max(.01,hi-lo);
   if(i&&t-points[i-1][0]<7200)ctx.lineTo(x,y);else ctx.moveTo(x,y);
   ctx.fillRect(x-2,y-2,4,4);
  });ctx.stroke();
  el('range').textContent=[a,b].map(t=>new Date(t*1000).toLocaleString('de-DE')).join(' – ')+' · Min '+lo+' · Max '+hi+' '+r.unit;
 }catch(e){if(selected===r.id)el('range').textContent='Verlauf nicht verfügbar'}
}
function paint(data){
 const rows=data.rows,root=el('values'),groups={};
 if(!rows.some(r=>r.id===selected)){selected=-1;el('history').style.display='none'}
 root.replaceChildren();
 for(const r of rows){
  const k=data.combined&&r.id>=10&&r.id<18?(r.id<14?'in':'out'):r.id;
  if(!groups[k]){groups[k]=document.createElement('article');root.append(groups[k])}
  const b=document.createElement('button'),v=document.createElement('strong');
  b.style.cssText='background:none;border:none;color:white;cursor:pointer;font:inherit;flex:1;overflow-wrap:anywhere;min-width:110px';
  b.textContent=r.label;v.style.display='block';
  if(r.color)v.style.color='#'+(r.color-1).toString(16).padStart(6,'0');
  v.textContent=Number.isFinite(r.value)?r.value.toFixed(1).replace('.',',')+' '+r.unit:'–';
  b.append(v);
  if(r.measured){const age=Math.max(0,Math.floor((data.epoch-r.measured)/60));b.append((age>90?'Veraltet · ':'')+'vor '+age+' min')}
  b.onclick=()=>drawHistory(r);groups[k].append(b);
 }
 el('info').textContent=rows.length?(data.epoch?new Date(data.epoch*1000).toLocaleString('de-DE'):'Gerätezeit fehlt'):'Keine Messwerte freigegeben';
}
async function refresh(){
 const ac=new AbortController(),timer=setTimeout(()=>ac.abort(),4500);
 try{
  const res=await fetch('/api/public',{cache:'no-store',signal:ac.signal});
  if(!res.ok)throw Error();
  const data=await res.json();
  if(data.rows){paint(data);return}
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
