#pragma once
namespace journal {
bool busy(){return pressure(ESP.getFreeHeap(),ESP.getMaxAllocHeap());}
void statusGet(){
 if(!auth())return;
 StaticJsonDocument<512> d;
 d["lost"]=lost.load();d["errors"]=errors.load();d["usedPct"]=usedPct.load();
 d["paused"]=paused.load();d["cleanup"]=cleanup.load();
 d["freeHeap"]=ESP.getFreeHeap();d["largest"]=ESP.getMaxAllocHeap();jsonResponse(d);
}
void setCleanup(){
 if(!auth())return;
 String h=web.header("X-Thermo");
 if(h!="enable"&&h!="disable"){error(400,"Bestätigung fehlt");return;}
 if(!prefs.putBool("arcClean",h=="enable")){error(503,"Speichern fehlgeschlagen");return;}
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
void routes(){
 web.on("/api/archive",HTTP_GET,downloadCSV);
 web.on("/api/archive/status",HTTP_GET,statusGet);
 web.on("/api/archive/cleanup",HTTP_POST,setCleanup);
}
}
