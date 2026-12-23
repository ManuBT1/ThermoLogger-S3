#pragma once
// Chart selection is stored separately from the main settings so it survives
// reboot, browser-private mode, and a firmware rollback without a schema change.
void curvesGet(){
 if(!auth())return;
 String saved=prefs.getString("curves","");
 if(!saved.length())saved="{\"selected\":null,\"hidden\":[]}";
 web.sendHeader("Cache-Control","no-store");
 web.send(200,"application/json",saved);
}
bool validCurveArray(JsonVariantConst value,bool optional,uint32_t& mask){
 mask=0;
 if(value.isNull())return optional;
 if(!value.is<JsonArrayConst>())return false;
 JsonArrayConst values=value.as<JsonArrayConst>();
 if(values.size()>18)return false;
 for(JsonVariantConst v:values){
  if(!v.is<int>())return false;
  int i=v.as<int>();
  if(i<0||i>=18||(mask&(1UL<<i)))return false;
  mask|=1UL<<i;
 }
 return true;
}
void curvesPost(){
 if(!auth())return;
 if(!web.hasHeader("Content-Type")||!web.header("Content-Type").startsWith("application/json")){error(415,"JSON erforderlich");return;}
 String raw=web.arg("plain");
 if(!raw.length()||raw.length()>1024){error(400,"Ungültige Kurvenauswahl");return;}
 StaticJsonDocument<1024> d;
 if(deserializeJson(d,raw)||!d.is<JsonObject>()){error(400,"Ungültiges JSON");return;}
 JsonObjectConst j=d.as<JsonObjectConst>();
 if(!j.containsKey("selected")||!j.containsKey("hidden")){error(400,"Auswahl unvollständig");return;}
 uint32_t selected=0,hidden=0;
 if(!validCurveArray(j["selected"],true,selected)||!validCurveArray(j["hidden"],false,hidden)){error(400,"Ungültige Kurvennummer");return;}
 if(!j["selected"].isNull()&&!selected){error(400,"Mindestens eine Kurve wählen");return;}
 if(j["selected"].isNull())selected=3UL; // Default main sensors
 if((hidden&~selected)!=0){error(400,"Versteckte Kurve nicht ausgewählt");return;}
 // Preserve the validated selection, not arbitrary request data.
 StaticJsonDocument<1024> saved;
 if(j["selected"].isNull())saved["selected"]=nullptr;
 else{JsonArray a=saved.createNestedArray("selected");for(JsonVariantConst v:j["selected"].as<JsonArrayConst>())a.add(v.as<int>());}
 JsonArray h=saved.createNestedArray("hidden");for(JsonVariantConst v:j["hidden"].as<JsonArrayConst>())h.add(v.as<int>());
 String payload;serializeJson(saved,payload);
 if(!prefs.putString("curves",payload)||prefs.getString("curves","")!=payload){error(500,"Kurvenauswahl nicht dauerhaft gespeichert");return;}
 web.sendHeader("Cache-Control","no-store");
 web.send(200,"application/json",payload);
}
