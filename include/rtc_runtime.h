#pragma once
#include "rtc_policy.h"
struct RTCStatus {
 bool present=false,readable=false,valid=false,osf=false,eosc=false,good=false,pending=false;
 int ticking=-1;uint32_t checkedMs=0;time_t epoch=0;long delta=0;bool deltaValid=false;
 String message="Noch nicht geprüft";unsigned jobId=0;
} rtcStatus;
rtc_policy::Tick rtcTick;
bool rtcNeedsCheck=true;
void rtcClockAdjusted(){rtcTick.reset();rtcNeedsCheck=true;}
bool readRTCRegisters(uint8_t reg,uint8_t* out,uint8_t n){
 Wire.beginTransmission(0x68);Wire.write(reg);if(Wire.endTransmission(false)!=0)return false;
 size_t got=Wire.requestFrom(uint8_t(0x68),n,uint8_t(true));
 if(got!=n){while(Wire.available())Wire.read();return false;}
 for(int i=0;i<n;i++)out[i]=Wire.read();return true;
}
void checkRTC(bool& rtcOK){
 RTCStatus value;{Lock g(stateMu);value.jobId=rtcStatus.jobId;rtcStatus.pending=false;}
 value.checkedMs=millis();Wire.beginTransmission(0x68);value.present=Wire.endTransmission()==0;
 uint8_t raw[7]={},flags[2]={};
 value.readable=value.present&&readRTCRegisters(0,raw,7)&&readRTCRegisters(0x0e,flags,2);
 if(!value.present)value.message="RTC nicht erreichbar: SDA IO6, SCL IO7, 3V3 und GND prüfen";
 else if(!value.readable)value.message="I2C antwortet, RTC-Register sind nicht vollständig lesbar";
 else{
  if(!rtcOK)rtcOK=rtc.begin(&Wire);
  value.osf=flags[1]&0x80;value.eosc=flags[0]&0x80;rtc_policy::Parts p;
  if(rtc_policy::decode(raw,p)){DateTime dt(p.year,p.month,p.day,p.hour,p.minute,p.second);value.epoch=dt.unixtime();value.valid=validTime(value.epoch);}
  if(value.valid){value.ticking=rtcTick.observe(value.epoch,value.checkedMs);time_t sys=time(nullptr);value.deltaValid=validTime(sys);if(value.deltaValid)value.delta=long(value.epoch-sys);}
  else rtcTick.reset();
  if(!value.valid)value.message="RTC-Datum oder Uhrzeit ungültig (gültiger Bereich 2024-2037)";
  else if(value.osf)value.message="OSF gesetzt: Uhr war angehalten; Uhrzeit stellen und Batteriepuffer prüfen";
  else if(value.eosc)value.message="Oszillator im Batteriebetrieb deaktiviert (EOSC)";
  else if(value.ticking==0)value.message="RTC-Zeit läuft nicht weiter";
  else if(value.ticking==2)value.message="Unerwarteter Zeitsprung; erneute Laufprüfung folgt";
  else if(value.ticking<0)value.message="RTC lesbar; Laufprüfung folgt in wenigen Sekunden";
  else{value.good=true;value.message="RTC erreichbar, Zeit gültig und Uhr läuft";}
 }
 if(!value.readable){rtcOK=false;rtcTick.reset();}
 {Lock g(stateMu);value.pending=rtcStatus.pending;value.jobId=rtcStatus.jobId;rtcStatus=value;st.rtc=value.readable;}
}
void serviceRTC(bool& rtcOK,uint32_t ms){
 RTCStatus value;{Lock g(stateMu);value=rtcStatus;}
 uint32_t wait=value.ticking==1?10000:2000;
 if(rtcNeedsCheck||value.pending||uint32_t(ms-value.checkedMs)>=wait){rtcNeedsCheck=false;checkRTC(rtcOK);}
}
