#pragma once
void sensorsGet(){
 if(!auth())return;SensorSnapshot s;{Lock g(stateMu);s=sensors;}Config c=getCfg();DynamicJsonDocument d(8192);JsonObject j=d.to<JsonObject>();
 j["maxTotal"]=8;j["extraRecorded"]=false;j["busy"]=s.busy||s.pending;j["jobId"]=s.jobId;j["result"]=s.result;j["truncated"]=s.truncated;j["waterRom"]=s.primary[0];j["airRom"]=s.primary[1];
 JsonArray found=j.createNestedArray("found");for(int i=0;i<s.count;i++){auto x=found.createNestedObject();x["bus"]=s.found[i].bus;x["rom"]=s.found[i].rom;}
 bool fresh=s.lastReadMs&&uint32_t(millis()-s.lastReadMs)<uint32_t(c.measure+15)*1000;
 JsonArray extra=j.createNestedArray("extra");for(int i=0;i<sensor_policy::EXTRA_COUNT;i++){auto x=extra.createNestedObject();const auto& cfg=c.extra[i];bool matches=cfg.bus==s.extra[i].bus&&cfg.offset==s.extra[i].offset&&sensor_policy::same(cfg.rom.c_str(),s.extra[i].rom.c_str());x["index"]=i;x["enabled"]=cfg.enabled;x["name"]=cfg.name;x["bus"]=cfg.bus;x["rom"]=cfg.rom;jnum(x,"value",fresh&&matches&&cfg.enabled?s.extra[i].value:NAN);x["error"]=cfg.enabled?(fresh&&matches?s.extra[i].error:"Noch kein frischer Messwert"):"deaktiviert";}
 jsonResponse(d);
}
void sensorsScanPost(){
 if(!auth())return;bool busy;unsigned id;
 {Lock g(stateMu);busy=sensors.busy||sensors.pending;if(!busy){sensors.pending=true;sensors.result="Suche angefordert";sensors.jobId++;}id=sensors.jobId;}
 if(busy){error(409,"Sensorsuche läuft bereits");return;}
 web.send(202,"application/json",String("{\"queued\":true,\"jobId\":")+id+"}");
}
