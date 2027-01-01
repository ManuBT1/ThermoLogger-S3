#pragma once
namespace journal {
bool busy(){return pressure(ESP.getFreeHeap(),ESP.getMaxAllocHeap());}
void statusGet(){
 if(!auth())return;
 DynamicJsonDocument d(3072);
 d["slots"]=capacity;d["buffer"]=buffered.load();d["overflow"]=overflow.load();d["last"]=lastWrite.load();
 d["scan"]=scanYear.load();d["bad"]=scanBad.load();d["gaps"]=scanGaps.load();d["dup"]=scanDup.load();d["torn"]=scanTorn.load();d["probe"]=probeUs.load();
 auto diag=sdDiagnostic();d["ready"]=diag.ready;d["total"]=diag.totalBytes;d["used"]=diag.usedBytes;
 JsonArray files=d.createNestedArray("years");
 if(diag.ready){
  Lock guard(sdMu);d["action"]=action183;
  for(int y=2037;y>=2024;y--){
   String path=annualPath(y);if(!storageFS().exists(path))continue;
   File f=storageFS().open(path,FILE_READ);if(!headerOK(f,y))continue;
   JsonObject file=files.createNestedObject();file["year"]=y;file["size"]=f.size();
  }
 }
 d["lost"]=lost.load();d["errors"]=errors.load();d["usedPct"]=usedPct.load();
 d["paused"]=paused.load();d["cleanup"]=cleanup.load();
 d["freeHeap"]=ESP.getFreeHeap();d["largest"]=ESP.getMaxAllocHeap();jsonResponse(d);
}
void setCleanup(){
 if(!auth())return;
 String h=web.header("X-Thermo");
 if(h!="enable"&&h!="disable"){error(400,"Bestätigung fehlt");return;}
 if(!prefs.putBool("annualClean",h=="enable")){error(503,"Speichern fehlgeschlagen");return;}
 cleanup=h=="enable";web.send(200,"application/json","{}");
}
const char* const names[]={"water","air","rh","dew","ds1","ds2","ds3","ds4","ds5","ds6","in_c","in_rh","in_dew","in_abs","out_c","out_rh","out_dew","out_abs"};
struct Stream {
 WiFiClient client=web.client();String buf;
 uint32_t generation=0;
 Stream(){reading=true;client.setTimeout(2);Lock g(sdMu);generation=storage.generation();}
 ~Stream(){reading=false;}
 bool send(bool force=false){
  if(!client.connected()||busy())return false;
  if(buf.length()&&(force||buf.length()>2048)){web.sendContent(buf);buf="";}
  return client.connected();
 }
 bool summary(const Block& b){
  if(!b.count)return true;
  buf+=String(b.t);
  for(auto& x:b.stats){
   buf+=";";if(x.good)buf+=num(x.sum/x.good);
   buf+=";";if(x.good)buf+=num(x.low);
   buf+=";";if(x.good)buf+=num(x.high);
   buf+=";";buf+=x.good;buf+=";";buf+=x.bad;buf+=";";
   if(x.good+x.bad)buf+=num(100.0*x.good/(x.good+x.bad),2);
  }
  buf+="\n";return send();
 }
 bool sample(const Sample& s){
  buf+=String(s.t);buf+=";";buf+=s.step;buf+=";";buf+=s.enabled;
  for(float v:s.value){buf+=";";buf+=num(v,6);}
  for(int i=0;i<13;i++){buf+=";";buf+=num(s.original[i],6);buf+=";";buf+=num(s.offset[i],6);}
  buf+="\n";return send();
 }
 template<class T,class F> bool visit(const String& p,F emit){
  T rows[8];size_t pos=0,total=0;
  do{
   size_t n;
   {
    Lock g(sdMu);
    if(generation!=storage.generation()||!getState().sd)return false;
    if(!pos&&!storageFS().exists(p))return true;
    File f=storageFS().open(p,FILE_READ);
    if(!f||!f.seek(pos))return false;
    if(!pos)total=f.size();
    n=std::min(sizeof rows,total-pos);
    if(n%sizeof(T)||f.read((uint8_t*)rows,n)!=n)return false;
   }
   for(size_t i=0;i<n/sizeof(T);i++)if(!valid(rows[i])||!emit(rows[i]))return false;
   pos+=n;if(pos%32768<sizeof rows)delay(1);
  }while(pos<total);
  return true;
 }
};
void downloadCSV(){
 if(!auth())return;
 if(networkPaused()){error(503,"Update aktiv");return;}
 String level=web.arg("level"),year=web.arg("year");int y=year.toInt();
 bool raw=level=="raw",ten=level=="ten";
 if(y<2024||y>2036||y%2||year!=String(y)||(!raw&&!ten&&level!="day"&&level!="month"&&level!="year")){
  error(400,"Ungültiger Archivblock");return;
 }
 if(!getState().sd||busy()){error(503,"Archiv derzeit nicht verfügbar");return;}
 Stream out;if(!out.buf.reserve(4096)){error(503,"Zu wenig RAM");return;}
 web.sendHeader("Content-Disposition","attachment; filename=ThermoLogger-"+year+"-"+String(y+1)+"-"+level+".csv");
 web.setContentLength(CONTENT_LENGTH_UNKNOWN);web.send(200,"text/csv; charset=utf-8","");
 out.buf="epoch_utc";
 if(raw)out.buf+=";step_s;enabled_mask";
 for(auto name:names){
  if(raw){out.buf+=";";out.buf+=name;}
  else for(auto suffix:{"_mean","_min","_max","_valid","_invalid","_valid_pct"}){out.buf+=";";out.buf+=name;out.buf+=suffix;}
 }
 if(raw)for(int i:{0,1,2,4,5,6,7,8,9,10,11,14,15}){
  out.buf+=";";out.buf+=names[i];out.buf+="_raw;";out.buf+=names[i];out.buf+="_offset";
 }
 out.buf+="\n";Block group={};String key;
 for(time_t t=y==2024?VALID_EPOCH:dayStart(year+"-01-01");t&&validTime(t);){
  String d=dayKey(t);if(d.substring(0,4).toInt()>y+1||d>dayKey(time(nullptr)))break;
  bool ok;
  if(raw)ok=out.visit<Sample>(path(d,'r'),[&](const Sample& s){return out.sample(s);});
  else ok=out.visit<Block>(path(d,ten?'t':'d'),[&](const Block& b){
   if(ten||level=="day")return out.summary(b);
   String k=d.substring(0,level=="year"?4:7);
   if(k!=key){if(!out.summary(group))return false;key=k;group={};group.t=0;}
   group.merge(b);group.t=dayStart(k+(level=="year"?"-01-01":"-01"));return true;
  });
  if(!ok||!out.send()){out.client.stop();return;}
  delay(1);time_t next=nextDay(t);if(next<=t)break;t=next;
 }
 if(!out.summary(group)||!out.send(true)){out.client.stop();return;}
 web.sendContent("");
}
void beginScan(){
 if(!auth())return;
 if(networkPaused()||!getState().sd||scanYear.load()){error(409,"Karte nicht bereit oder Prüfung läuft");return;}
 scanBad=scanGaps=scanDup=scanTorn=0;scanYear=1;
 web.send(202,"application/json","{}");
}
void annualCSV(){
 if(!auth())return;
 if(networkPaused()||!getState().sd||busy()){error(503,"Speicher derzeit nicht verfügbar");return;}
 String from=web.arg("from"),to=web.arg("to");
 time_t a=from=="2024-01-01"?VALID_EPOCH:dayStart(from),b=dayStart(to);
 if(!a||!b||b<a||dateNum(to)>=dateNum(from)+20000){
  error(400,"Zeitraum prüfen, höchstens zwei Jahre");return;
 }
 b=nextDay(b);
 Stream out;
 if(!out.buf.reserve(4096)){error(503,"RAM fehlt");return;}
 web.sendHeader("Content-Disposition","attachment; filename=ThermoLogger-"+from+"-"+to+".csv");
 web.setContentLength(CONTENT_LENGTH_UNKNOWN);web.send(200,"text/csv; charset=utf-8","");
 out.buf="epoch_utc;local_time";
 for(int i=0;i<Slots;i++){
  String key=i<N?names[i]:i==N?"online_air":"online_water";
  for(auto suffix:{"_min","_mean","_max","_valid"})out.buf+=";"+key+suffix;
 }
 out.buf+="\n";
 for(int y=from.substring(0,4).toInt();y<=to.substring(0,4).toInt();y++){
  String path=annualPath(y);size_t pos=sizeof(Header),end=0;
  do{
   Annual rows[8];size_t n;
   {
    Lock guard(sdMu);
    if(out.generation!=storage.generation()||!getState().sd){out.client.stop();return;}
    if(!end&&!storageFS().exists(path))break;
    File f=storageFS().open(path,FILE_READ);
    if(!headerOK(f,y)){out.client.stop();return;}
    if(!end)end=f.size();
    n=std::min(size_t(8),(end-pos)/sizeof(Annual));
    if(!n)break;
    if(!f.seek(pos)||f.read((uint8_t*)rows,n*sizeof(Annual))!=n*sizeof(Annual)){out.client.stop();return;}
   }
   for(size_t j=0;j<n;j++){
    Annual& r=rows[j];
    if(!valid(r)){out.client.stop();return;}
    if(r.t<a||r.t>=b)continue;
    time_t ts=r.t;struct tm tmv;localtime_r(&ts,&tmv);char stamp[40];strftime(stamp,sizeof stamp,"%FT%T%z",&tmv);
    out.buf+=String(r.t)+";"+stamp;
    float air=NAN,water=NAN;joinOnline(r.t,air,water);
    for(int i=0;i<Slots;i++){
     Field& v=r.fields[i];float online=i==N?air:i==N+1?water:NAN;
     if(!v.count&&isfinite(online)){String x=num(online);out.buf+=";"+x+";"+x+";"+x+";1";}
     else if(v.count)out.buf+=";"+num(v.low*.001)+";"+num(v.mean*.001)+";"+num(v.high*.001)+";"+String(v.count);
     else out.buf+=";;;;0";
    }
    out.buf+="\n";
    if(!out.send()){out.client.stop();return;}
   }
   pos+=n*sizeof(Annual);delay(1);
  }while(pos<end);
 }
 if(out.send(true))web.sendContent("");else out.client.stop();
}
void routes(){
 web.on("/api/annual",HTTP_GET,annualCSV);
 web.on("/api/annual/check",HTTP_POST,beginScan);
 web.on("/api/archive",HTTP_GET,downloadCSV);
 web.on("/api/archive/status",HTTP_GET,statusGet);
 web.on("/api/archive/cleanup",HTTP_POST,setCleanup);
}
}
