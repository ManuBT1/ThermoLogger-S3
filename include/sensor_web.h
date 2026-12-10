#pragma once
void sensorsGet(){
 if(!auth())return;SensorSnapshot s;State state;{Lock g(stateMu);s=sensors;state=st;}Config c=getCfg();DynamicJsonDocument d(16384);JsonObject j=d.to<JsonObject>();
 j["maxTotal"]=8;j["extraRecorded"]=false;j["busy"]=s.busy||s.pending;j["jobId"]=s.jobId;j["result"]=s.result;j["truncated"]=s.truncated;j["waterRom"]=s.primary[0];j["airRom"]=s.primary[1];j["scannedMs"]=s.scannedMs;
 bool fresh=s.lastReadMs&&uint32_t(millis()-s.lastReadMs)<uint32_t(c.measure+15)*1000;
 JsonArray found=j.createNestedArray("found");for(int i=0;i<s.count;i++){auto x=found.createNestedObject();const auto& f=s.found[i];bool live=f.readMs&&uint32_t(millis()-f.readMs)<uint32_t(c.measure+15)*1000;x["bus"]=f.bus;x["pin"]=f.bus?PIN_AIR:PIN_WATER;x["rom"]=f.rom;x["readMs"]=f.readMs;jnum(x,"value",live?f.value:NAN);x["online"]=live&&isfinite(f.value);}
 JsonArray extra=j.createNestedArray("extra");JsonArray channels=j.createNestedArray("channels");
 auto add=[&](const String& key,const String& name,bool enabled,int bus,const String& rom,float value,const String& error,bool recorded){
  auto x=channels.createNestedObject();bool detected=false;for(int i=0;i<s.count;i++)if(s.found[i].bus==bus&&sensor_policy::same(s.found[i].rom.c_str(),rom.c_str()))detected=true;
  x["key"]=key;x["name"]=name;x["enabled"]=enabled;x["bus"]=bus;x["pin"]=bus?PIN_AIR:PIN_WATER;x["rom"]=rom;x["detected"]=detected;x["online"]=enabled&&isfinite(value);x["recorded"]=recorded;jnum(x,"value",enabled?value:NAN);x["error"]=enabled?error:"deaktiviert";
 };
 bool mainFresh=state.lastSample&&uint32_t(millis()-state.lastSample)<uint32_t(c.measure+15)*1000;
 String rw=c.waterRom.length()?c.waterRom:s.primary[0],ra=c.airRom.length()?c.airRom:s.primary[1];
 float w=mainFresh&&sensor_policy::same(rw.c_str(),s.primary[0].c_str())?state.w:NAN,a=mainFresh&&sensor_policy::same(ra.c_str(),s.primary[1].c_str())?state.a:NAN;
 add("water",c.waterName,c.waterEnabled,0,rw,w,isfinite(w)?"":"Noch kein frischer Messwert / Fühler nicht erreichbar",true);
 add("air",c.airName,c.airEnabled,1,ra,a,isfinite(a)?"":"Noch kein frischer Messwert / Fühler nicht erreichbar",true);
 for(int i=0;i<sensor_policy::EXTRA_COUNT;i++){
  const auto& cfg=c.extra[i];bool matches=cfg.bus==s.extra[i].bus&&cfg.offset==s.extra[i].offset&&sensor_policy::same(cfg.rom.c_str(),s.extra[i].rom.c_str());float v=fresh&&matches?s.extra[i].value:NAN;String error=fresh&&matches?s.extra[i].error:"Noch kein frischer Messwert";
  auto x=extra.createNestedObject();x["index"]=i;x["enabled"]=cfg.enabled;x["name"]=cfg.name;x["bus"]=cfg.bus;x["rom"]=cfg.rom;jnum(x,"value",cfg.enabled?v:NAN);x["error"]=cfg.enabled?error:"deaktiviert";
  add("extra"+String(i),cfg.name,cfg.enabled,cfg.bus,cfg.rom,v,error,false);
 }
 jsonResponse(d);
}
void sensorsScanPost(){
 if(!auth())return;bool busy;unsigned id;
 {Lock g(stateMu);busy=sensors.busy||sensors.pending;if(!busy){sensors.pending=true;sensors.result="Suche angefordert";sensors.jobId++;}id=sensors.jobId;}
 if(busy){error(409,"Sensorsuche läuft bereits");return;}
 web.send(202,"application/json",String("{\"queued\":true,\"jobId\":")+id+"}");
}
