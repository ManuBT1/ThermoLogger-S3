#pragma once
void rtcGet(){
 if(!auth())return;RTCStatus s;{Lock g(stateMu);s=rtcStatus;}DynamicJsonDocument d(3072);JsonObject j=d.to<JsonObject>();
 bool fresh=uint32_t(millis()-s.checkedMs)<45000;
 j["present"]=s.present;j["readable"]=s.readable;j["valid"]=s.valid;j["osf"]=s.readable?s.osf:false;j["eosc"]=s.readable?s.eosc:false;j["ticking"]=s.ticking;j["good"]=s.good&&fresh;j["fresh"]=fresh;j["pending"]=s.pending;j["jobId"]=s.jobId;
 j["epoch"]=s.valid?(long)s.epoch:0;j["checkedMs"]=s.checkedMs;j["message"]=fresh?s.message:"RTC-Prüfung derzeit nicht aktuell";j["sda"]=PIN_SDA;j["scl"]=PIN_SCL;j["address"]="0x68";if(s.deltaValid)j["deltaSeconds"]=s.delta;else j["deltaSeconds"]=nullptr;
 j["battery"]="Keine Spannungsmessung verfügbar; Batteriepuffer durch stromlosen Neustart prüfen";jsonResponse(d);
}
void rtcTestPost(){
 if(!auth())return;bool busy;unsigned id;{Lock g(stateMu);busy=rtcStatus.pending;if(!busy){rtcStatus.pending=true;rtcStatus.jobId++;}id=rtcStatus.jobId;}
 if(busy){error(409,"RTC-Prüfung wurde bereits angefordert");return;}
 web.send(202,"application/json",String("{\"queued\":true,\"jobId\":")+id+"}");
}
