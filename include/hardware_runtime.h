#pragma once
#include "led_policy.h"
// Included after main globals and mountSD(). All hardware work stays in logger.
void serviceLED(const Config& c,uint32_t ms,time_t now){
 static int pin=-1;static String order;static bool testing=false;
 static uint32_t started=0,lastDraw=0;
 if(pin!=c.rgbPin||order!=c.rgbOrder){
  if(pin>=0){rgb.clear();rgb.show();}
  rgb.setPin(c.rgbPin);rgb.updateType((c.rgbOrder=="RGB"?NEO_RGB:NEO_GRB)+NEO_KHZ800);
  rgb.begin();rgb.clear();rgb.show();pin=c.rgbPin;order=c.rgbOrder;
 }
 rgb.setBrightness(c.rgbBrightness);
 bool requested=false;{Lock g(stateMu);requested=jobs.ledPending;jobs.ledPending=false;}
 if(requested){testing=true;started=ms;Lock g(stateMu);jobs.ledState="läuft: Rot → Grün → Blau → Weiß → Aus";}
 if(!requested&&uint32_t(ms-lastDraw)<100)return;
 lastDraw=ms;uint32_t color=0;
 if(testing&&uint32_t(ms-started)>=led_policy::TEST_MS){testing=false;Lock g(stateMu);jobs.ledState="Signal gesendet; sichtbare Farben manuell prüfen (kein Rückkanal)";jobs.ledBusy=false;}
 if(testing){
  color=led_policy::testColor(uint32_t(ms-started));
 }else if(c.rgb){
  State s=getState();
  if(!s.sd||(c.waterEnabled&&!isfinite(s.w))||(c.airEnabled&&!isfinite(s.a))||(c.humidity&&!s.sht))color=(ms/500%2)?rgb.Color(255,0,0):0;
  else if(!validTime(now))color=(ms/500%2)?rgb.Color(255,150,0):0;
  else if(s.alarms[1]||s.alarms[3]||s.alarms[4])color=rgb.Color(255,0,0);
  else if(s.alarms[0]||s.alarms[2]||s.forecastAlarm)color=rgb.Color(255,150,0);
  else color=rgb.Color(0,160,0);
 }
 rgb.setPixelColor(0,color);rgb.show();
}
// Boot, failure, periodic check and browser commands share this retry state.
storage_policy::Retry sdRetry;
uint32_t lastSDCheck=0;
void serviceStorage(uint32_t ms){
 int command=0;
 {
  Lock g(stateMu);
  // Mark the job before releasing the state lock that the OTA gate also
  // checks. If OTA enters first, no new SD diagnostic can start.
  if(networkPaused())return;
  command=jobs.sdPending;
  if(!command){
   if(!st.sd&&sdRetry.due(ms))command=1;
   else if(st.sd&&uint32_t(ms-lastSDCheck)>=60000)command=2;
  }
  if(!command)return;
  jobs.sdPending=0;jobs.sdBusy=true;
  jobs.sdState=command==1?"Initialisierung läuft":"Schreib-/Lesetest läuft";
 }
 if(command==1){
  bool ok=mountSD();uint32_t done=millis();lastSDCheck=done;
  if(ok){sdRetry.recovered(done);logLine("SD wieder verfügbar");}else sdRetry.failed(done);
  {Lock g(stateMu);jobs.sdBusy=false;jobs.sdState=ok?"OK: neu initialisiert und Schreib-/Lesetest bestanden":"Fehler: Diagnose und Versuchsprotokoll prüfen";}
 }else{
  bool ok=false;{Lock g(sdMu);ok=storage.test();if(!ok)storage.fail("Schreib-/Lesetest fehlgeschlagen: "+sdDiagnostic().error);}
  lastSDCheck=millis();if(!ok)sdRetry.failed(lastSDCheck);
  {Lock g(stateMu);jobs.sdBusy=false;jobs.sdState=ok?"OK: 512 Byte geschrieben, neu geöffnet, verglichen, gelöscht":"Fehler: SD nicht bereit; automatische Wiederinitialisierung aktiv";}
 }
}
