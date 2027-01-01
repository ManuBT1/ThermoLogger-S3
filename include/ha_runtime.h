#pragma once
String deviceID(){
 char id[24];
 snprintf(id,sizeof id,"tl_%012llx",(unsigned long long)ESP.getEfuseMac());
 return String(id);
}
String haRoot(const Config& c){return c.topic+"/"+deviceID();}
const char* metrics[]={"water","air","rh","dew","ds1","ds2","ds3","ds4","ds5","ds6","inT","inRH","inDew","inAbs","outT","outRH","outDew","outAbs","measure","target","interval"};
std::atomic<bool> discover{true};
static std::atomic<bool> mqttBusy{false};
bool mqttWorking(){return mqttBusy.load();}
struct MqttCommand {int index;char value[7];};
static QueueHandle_t mqttCommands=nullptr;
void haCommand(char* topic,byte* payload,unsigned length){
 Config c=getCfg();
 if(!c.haControl||length==0||length>6)return;
 String base=haRoot(c)+"/set/";
 int index=18;
 while(index<21&&base+metrics[index]!=topic)index++;
 if(index==21)return;
 String value;
 for(unsigned i=0;i<length;i++){
  if(!isDigit(payload[i])&&!(i&&index==19&&payload[i]=='.'))return;
  value+=char(payload[i]);
 }
 MqttCommand command{};command.index=index;
 memcpy(command.value,value.c_str(),value.length());
 if(mqttCommands)xQueueSend(mqttCommands,&command,0);
}
void serviceMqttCommand(){
 if(!mqttCommands)return;
 MqttCommand command;
 if(xQueueReceive(mqttCommands,&command,0)!=pdTRUE)return;
 if(checking||networkPaused()||restartRequested||wifiTrial::pending())return;
 Config c=getCfg();if(!c.haControl)return;
 StaticJsonDocument<128> doc;
 if(deserializeJson(doc,String("{\"")+metrics[command.index]+"\":"+command.value+"}"))return;
 Config next=c;
 if(updateConfig(doc.as<JsonObjectConst>(),next)&&(next.measure!=c.measure||next.target!=c.target||next.interval!=c.interval)&&saveConfig(next))discover=true;
}
void discovery(const Config& c){
 String root=haRoot(c);
 for(int i=0;i<21;i++){
  String key=metrics[i],uid=deviceID()+"_"+key;
  String topic=String("homeassistant/")+(i==20?"select":i>=18?"number":"sensor")+"/"+uid+"/config";
  bool on=i==0?c.waterEnabled:i==1?c.airEnabled:i<4?c.humidity:i<10?c.extra[i-4].enabled:i<14?c.dhtIn:i<18?c.dhtOut:c.haControl;
  if(!on){mqtt.publish(topic.c_str(),"",true);continue;}
  DynamicJsonDocument d(1536);
  d["unique_id"]=uid;d["availability_topic"]=root+"/availability";
  d["state_topic"]=root+"/state";d["value_template"]="{{ value_json."+key+" }}";
  JsonObject dev=d.createNestedObject("device");
  dev.createNestedArray("identifiers").add(deviceID());
  dev["name"]=c.name;dev["sw_version"]=VERSION;
  if(i<18){
   const char* labels[]={"Temperatur","Luftfeuchte","Taupunkt","Absolute Feuchte"};
   int k=i>=10?(i-10)%4:i==2?1:i==3?2:0;
   d["name"]=i==0?c.waterName:i==1?c.airName:i<4?String(labels[k]):i<10?c.extra[i-4].name:(i<14?c.inside:c.outside)+" "+labels[k];
   d["unit_of_measurement"]=k==1?"%":k==3?"g/m³":"°C";
   if(k!=3)d["device_class"]=k==1?"humidity":"temperature";
   d["state_class"]="measurement";d["expire_after"]=60;
  }else{
   d["command_topic"]=root+"/set/"+key;
   d["name"]=i==18?"Messintervall (s)":i==19?"Zieltemperatur (°C)":"Speicherintervall (min)";
   if(i==20){
    auto options=d.createNestedArray("options");
    for(int v:{1,5,10,15,30,60})options.add(String(v));
   }else{d["min"]=i==18?2:0;d["max"]=i==18?30:50;d["step"]=i==18?1:.1;}
  }
  String out;serializeJson(d,out);
  if(d.overflowed()||!mqtt.publish(topic.c_str(),out.c_str(),true))discover=true;
 }
 const char* keys[]={"wifiRssi","wifiChannel","uptime","sdFreeBytes","sd","fresh","airAlarm","waterAlarm","forecastAlarm"};
 const char* names[]={"WLAN Signal","WLAN Kanal","Betriebszeit","SD frei","SD verfügbar","Messwerte aktuell","Luft Frostwarnung","Wasser Alarm","Prognosewarnung"};
 for(int i=0;i<9;i++){
  String key=keys[i],uid=deviceID()+"_"+key;
  String topic=String("homeassistant/")+(i>=4?"binary_sensor":"sensor")+"/"+uid+"/config";
  DynamicJsonDocument d(1536);
  d["unique_id"]=uid;d["name"]=names[i];d["availability_topic"]=root+"/availability";
  d["state_topic"]=root+"/state";
  d["value_template"]=i>=4?"{{ 'ON' if value_json."+key+" else 'OFF' }}":"{{ value_json."+key+" }}";
  JsonObject dev=d.createNestedObject("device");dev.createNestedArray("identifiers").add(deviceID());dev["name"]=c.name;dev["sw_version"]=VERSION;
  if(i<6)d["entity_category"]="diagnostic";
  if(i==0){d["device_class"]="signal_strength";d["unit_of_measurement"]="dBm";d["state_class"]="measurement";}
  if(i==2){d["device_class"]="duration";d["unit_of_measurement"]="s";}
  if(i==3){d["device_class"]="data_size";d["unit_of_measurement"]="B";}
  if(i>=4){d["payload_on"]="ON";d["payload_off"]="OFF";}
  if(i>=6)d["device_class"]="problem";
  String out;serializeJson(d,out);if(d.overflowed()||!mqtt.publish(topic.c_str(),out.c_str(),true))discover=true;
 }

}
void serviceMqtt(const Config& c){
 static unsigned long lastTry=0,lastSend=0;
 if(!c.mqtt||!c.broker.length()||WiFi.status()!=WL_CONNECTED)return;
 String root=haRoot(c),availability=root+"/availability";
 if(!mqtt.connected()&&millis()-lastTry>=30000){
  lastTry=millis();brokerHost=c.broker;mqtt.setServer(brokerHost.c_str(),c.port);
  if(mqtt.connect(deviceID().c_str(),c.mqttUser.length()?c.mqttUser.c_str():nullptr,c.mqttPass.c_str(),availability.c_str(),1,true,"offline")){
   mqtt.publish(availability.c_str(),"online",true);
   if(c.haControl)mqtt.subscribe((root+"/set/+").c_str());
   discover=true;
  }
 }
 if(!mqtt.connected()||!mqtt.loop()||millis()-lastSend<10000)return;
 lastSend=millis();
 if(discover.exchange(false))discovery(c);
 State s=getState();
 bool fresh=s.lastSample&&millis()-s.lastSample<uint32_t(c.measure+15)*1000;
 DynamicJsonDocument d(1536);auto j=d.to<JsonObject>();
 jnum(j,"water",fresh&&c.waterEnabled?s.w:NAN);jnum(j,"air",fresh&&c.airEnabled?s.a:NAN);
 jnum(j,"rh",fresh?s.rh:NAN);jnum(j,"dew",fresh&&c.airEnabled?therm::dew(s.a,s.rh):NAN);
 j["sd"]=s.sd;j["fresh"]=fresh;j["wifiRssi"]=WiFi.RSSI();j["wifiChannel"]=WiFi.channel();j["uptime"]=millis()/1000;
 StorageDiag sd=sdDiagnostic();if(sd.ready&&sd.totalBytes>0&&sd.usedBytes<=sd.totalBytes)j["sdFreeBytes"]=sd.totalBytes-sd.usedBytes;else j["sdFreeBytes"]=nullptr;
 j["airAlarm"]=c.airEnabled&&(s.alarms[0]||s.alarms[1]);j["forecastAlarm"]=c.waterEnabled&&c.airEnabled&&s.forecastAlarm;
 j["waterAlarm"]=c.waterEnabled&&(s.alarms[2]||s.alarms[3]||s.alarms[4]);j["epoch"]=validTime(time(nullptr))?(long)time(nullptr):0;
 for(int i=0;i<14;i++)jnum(j,metrics[i+4],fresh?s.channels[i]:NAN);
 j["measure"]=c.measure;j["interval"]=String(c.interval);j["target"]=c.target;
 String out;serializeJson(j,out);
 mqtt.publish((root+"/state").c_str(),out.c_str());
 mqtt.publish((c.topic+"/status").c_str(),out.c_str());
}

// All potentially blocking broker DNS, TCP and MQTT operations belong to the
// worker. Only fixed-size parsed command messages reach the web/config task.
void mqttWorker(void*){
 for(;;){
  mqttBusy=true;
  if(networkPaused()||checking||WiFi.status()!=WL_CONNECTED){
   if(mqtt.connected())mqtt.disconnect();
   mqttOnline=false;
  }else if(ESP.getFreeHeap()>=75000){
   Config c=getCfg();
   if(c.mqtt)serviceMqtt(c);else if(mqtt.connected())mqtt.disconnect();
   mqttOnline=mqtt.connected();
  }
  mqttBusy=false;
  vTaskDelay(pdMS_TO_TICKS(250));
 }
}
void mqttInit(){
 mqtt.setCallback(haCommand);mqtt.setSocketTimeout(2);mqtt.setBufferSize(2048);
 mqttCommands=xQueueCreate(4,sizeof(MqttCommand));
 if(!mqttCommands||xTaskCreatePinnedToCore(mqttWorker,"mqtt",8192,nullptr,1,nullptr,0)!=pdPASS)logLine("MQTT Hintergrunddienst nicht verfügbar");
}
