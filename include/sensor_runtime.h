#pragma once
struct FoundSensor {String rom;int bus;FoundSensor(String r="",int b=0):rom(r),bus(b){}};
struct ExtraReading {float value=NAN,offset=0;int bus=0;String rom,error="deaktiviert";};
struct SensorSnapshot {
 FoundSensor found[sensor_policy::MAX_DISCOVERED];int count=0;
 ExtraReading extra[sensor_policy::EXTRA_COUNT];String primary[2],result="Noch nicht gesucht";
 bool pending=false,busy=false,truncated=false;unsigned jobId=0;uint32_t lastReadMs=0;
} sensors;
String automaticRom[2]; // Persistent auto-binding is separate from config JSON.
String addressText(const uint8_t* a){char b[17];for(int i=0;i<8;i++)snprintf(b+2*i,3,"%02X",a[i]);return b;}
String effectiveRom(const Config& c,int bus){return bus?(c.airRom.length()?c.airRom:automaticRom[1]):(c.waterRom.length()?c.waterRom:automaticRom[0]);}
void scanTemperatureSensors(){
 {Lock g(stateMu);sensors.busy=true;sensors.pending=false;}
 Config c=getCfg();FoundSensor found[sensor_policy::MAX_DISCOVERED];int count=0;bool truncated=false;
 DallasTemperature* buses[]={&dsW,&dsA};
 for(int bus=0;bus<2;bus++){
  auto& ds=*buses[bus];ds.begin();ds.setResolution(12);ds.setWaitForConversion(false);
  for(int i=0;i<ds.getDeviceCount();i++){DeviceAddress a;if(!ds.getAddress(a,i)||a[0]!=0x28||OneWire::crc8(a,7)!=a[7])continue;if(count<sensor_policy::MAX_DISCOVERED)found[count++]={addressText(a),bus};else truncated=true;}
  const char* key=bus?"primaryA":"primaryW";
  if(!automaticRom[bus].length())automaticRom[bus]=prefs.getString(key,"");
  if(!automaticRom[bus].length())for(int i=0;i<count;i++)if(found[i].bus==bus){bool extra=false;for(const auto& x:c.extra)if(x.enabled&&sensor_policy::same(x.rom.c_str(),found[i].rom.c_str()))extra=true;if(!extra){automaticRom[bus]=found[i].rom;prefs.putString(key,automaticRom[bus]);break;}}
 }
 {Lock g(stateMu);sensors.count=count;sensors.truncated=truncated;for(int i=0;i<count;i++)sensors.found[i]=found[i];for(int b=0;b<2;b++)sensors.primary[b]=effectiveRom(c,b);sensors.busy=false;sensors.result=String(count)+" DS18B20 erkannt"+(truncated?"; Liste auf 16 begrenzt":"");}
}
void serviceSensorScan(bool converting){
 if(converting)return;bool pending;{Lock g(stateMu);pending=sensors.pending;}
 if(pending)scanTemperatureSensors();
}
float readRom(DallasTemperature& ds,const String& rom){
 uint8_t a[8];if(!sensor_policy::parse(rom.c_str(),a))return NAN;
 float x=ds.getTempC(a);return x>=-55&&x<=125&&x!=85&&isfinite(x)?x:NAN;
}
void readExtraSensors(const Config& c){
 ExtraReading values[sensor_policy::EXTRA_COUNT];String primary[]={effectiveRom(c,0),effectiveRom(c,1)};
 for(int i=0;i<sensor_policy::EXTRA_COUNT;i++){
  const auto& x=c.extra[i];if(!x.enabled)continue;values[i].rom=x.rom;values[i].bus=x.bus;values[i].offset=x.offset;
  if(sensor_policy::same(x.rom.c_str(),primary[0].c_str())||sensor_policy::same(x.rom.c_str(),primary[1].c_str())){values[i].error="Adresse gehört bereits zu Wasser/Luft";continue;}
  float v=readRom(x.bus?dsA:dsW,x.rom);values[i].value=isfinite(v)?v+x.offset:NAN;values[i].error=isfinite(v)?"":"Nicht erreichbar / ungültiger Messwert";
 }
 {Lock g(stateMu);for(int i=0;i<sensor_policy::EXTRA_COUNT;i++)sensors.extra[i]=values[i];for(int b=0;b<2;b++)sensors.primary[b]=primary[b];sensors.lastReadMs=millis();}
}
