#pragma once
#include <SD_MMC.h>
#include <SD.h>
#include <SPI.h>
#include <esp_task_wdt.h>
#include "storage_policy.h"

struct StorageDiag {
 bool ready=false,mounted=false,readWriteOK=false;
 String mode="sdmmc",profile="",error="Noch nicht initialisiert",lastError,trace,card="unbekannt";
 int clk=-1,cmd=-1,d0=-1,cs=-1,mhz=0;
 uint64_t cardBytes=0,totalBytes=0,usedBytes=0;
 uint32_t attempts=0,failures=0,tests=0,lastCheckMs=0,lastOKMs=0,generation=0;
};
struct StorageSettings {String mode,profile;int maxMHz,clk,miso,mosi,cs;};

// Caller holds sdMu for every method and every access through fs(). Only logger
// changes the backend. No File handle may survive release of sdMu.
class StorageManager {
 fs::FS* active=&SD_MMC;
 SPIClass spi{FSPI};
 StorageDiag d;
 void (*notify)(const StorageDiag&)=nullptr;
 void publish(){if(notify)notify(d);}
 void trace(const String& line){Serial.println("SD: "+line);if(d.trace.length()>3000)d.trace=d.trace.substring(d.trace.length()-2000);d.trace+=line+"\n";publish();}
 bool directory(const char* p){if(!active->exists(p)&&!active->mkdir(p))return false;File f=active->open(p);bool ok=f&&f.isDirectory();f.close();return ok;}
 void stop(){SD_MMC.end();SD.end();spi.end();if(d.mode!="sdmmc"&&d.cs>=0)digitalWrite(d.cs,HIGH);d.ready=d.mounted=d.readWriteOK=false;d.generation++;}
public:
 void onChange(void(*cb)(const StorageDiag&)){notify=cb;}
 fs::FS& fs(){return *active;}
 uint32_t generation()const{return d.generation;}
 void fail(const String& reason){d.failures++;d.error=d.lastError=reason;stop();trace(reason);}
 bool test(){
  if(!d.mounted){d.error="Keine gemountete Karte";publish();return false;}
  char path[64];bool free=false;
  for(int n=0;n<16;n++){snprintf(path,sizeof path,"/.thermologger-test-%08lx.tmp",(unsigned long)esp_random());if(!active->exists(path)){free=true;break;}}
  const char* err=free?storage_policy::probe(*active,path,esp_random()):"Kein freier Testdateiname";
  d.tests++;d.lastCheckMs=millis();d.readWriteOK=err==nullptr;
  if(err){d.error=d.lastError=err;publish();return false;}
  d.error="";d.lastOKMs=d.lastCheckMs;
  if(d.mode!="sdmmc"){d.cardBytes=SD.cardSize();d.totalBytes=SD.totalBytes();d.usedBytes=SD.usedBytes();}
  else{d.cardBytes=SD_MMC.cardSize();d.totalBytes=SD_MMC.totalBytes();d.usedBytes=SD_MMC.usedBytes();}
  publish();return true;
 }
 bool begin(const StorageSettings& c){
  stop();d.trace="";d.error="Initialisierung läuft";d.profile="";d.mode=c.mode;d.card="unbekannt";d.cardBytes=d.totalBytes=d.usedBytes=0;publish();
  storage_policy::Attempt plan[8];int count=storage_policy::makePlan(c.mode.c_str(),c.profile.c_str(),c.maxMHz,c.clk,c.miso,c.mosi,c.cs,plan);
  for(int i=0;i<count;i++){
    auto p=plan[i];bool isSPI=std::strcmp(p.mode,"sdmmc")!=0;int mhz=p.mhz;
    stop();esp_task_wdt_reset();d.attempts++;d.mhz=mhz;d.cs=p.cs;d.mode=p.mode;
    d.profile=p.profile;d.clk=p.clk;d.cmd=p.cmd;d.d0=p.d0;
    trace(d.profile+" CLK="+d.clk+" CMD/MOSI="+d.cmd+" D0/MISO="+d.d0+" CS="+d.cs+" @"+mhz+"MHz");
    bool ok;
    if(isSPI){active=&SD;pinMode(p.cs,OUTPUT);digitalWrite(p.cs,HIGH);spi.begin(p.clk,p.d0,p.cmd,p.cs);ok=SD.begin(p.cs,spi,uint32_t(mhz)*1000000,"/sdcard",8,false);}
    else{active=&SD_MMC;ok=SD_MMC.setPins(p.clk,p.cmd,p.d0)&&SD_MMC.begin("/sdcard",true,false,mhz*1000,8);}
    if(!ok){d.error=d.lastError="Mount fehlgeschlagen: Karte, FAT32, Kontakt, Versorgung oder Profil prüfen";trace(d.error);vTaskDelay(pdMS_TO_TICKS(50));continue;}
    sdcard_type_t type=isSPI?SD.cardType():SD_MMC.cardType();
    if(type==CARD_NONE||type==CARD_UNKNOWN){d.error=d.lastError="Kein gültiger Kartentyp";trace(d.error);continue;}
    d.card=type==CARD_SDHC?"SDHC/SDXC":type==CARD_SD?"SDSC":"MMC";d.mounted=true;publish();
    if(!directory("/data")||!directory("/reports")){d.error=d.lastError="/data oder /reports fehlt, ist kein Verzeichnis oder nicht anlegbar";trace(d.error);continue;}
    if(!test()){trace(d.error);continue;}
    d.ready=true;d.error="";trace("Bereit; 512 Byte geschrieben, neu geöffnet, verglichen und gelöscht");return true;
  }
  String reason=d.lastError;fail(reason.length()?reason:"Keine Karte gefunden");return false;
 }
};
