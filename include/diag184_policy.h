#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// The report exports fixed messages selected from known event categories,
// never arbitrary text or interpolated identifiers from a local log.
namespace diag184_policy {
enum Level : uint8_t { Info, Warn, Error, Critical };
struct Summary { Level level; const char* text; };
inline bool begins(const char* msg,const char* prefix) { return strncmp(msg,prefix,strlen(prefix))==0; }
inline Summary summarize(const char* msg) {
 if(begins(msg,"Start Firmware"))return {Info,"Firmware gestartet"};
 if(begins(msg,"Uhr gestellt"))return {Info,"Systemuhr gestellt"};
 if(begins(msg,"RAM-Puffer voll"))return {Error,"RAM-Puffer voll: ältester Messwert verloren"};
 if(begins(msg,"Teilintervall-Puffer voll"))return {Error,"Teilintervall-Puffer voll"};
 if(begins(msg,"Teilintervall zu lang"))return {Warn,"Teilintervall zu lang"};
 if(begins(msg,"SD Schreibfehler"))return {Error,"SD-Schreibfehler; Messwert im Puffer"};
 if(begins(msg,"SD wieder verfügbar"))return {Info,"SD-Karte wieder verfügbar"};
 if(begins(msg,"OTA Update abgelehnt"))return {Error,"OTA-Update abgelehnt"};
 if(begins(msg,"OTA Update angenommen"))return {Info,"OTA-Update angenommen"};
 if(begins(msg,"OTA nach 24 Stunden"))return {Info,"OTA-Bewährung abgeschlossen"};
 if(begins(msg,"OTA"))return {Warn,"OTA-Ereignis"};
 if(begins(msg,"WLAN Trennung")||begins(msg,"WLAN getrennt"))return {Warn,"WLAN getrennt"};
 if(begins(msg,"WLAN")&&strstr(msg,"STA=0"))return {Warn,"WLAN-Verbindung nicht aktiv"};
 if(begins(msg,"WLAN"))return {Info,"WLAN-Ereignis"};
 if(begins(msg,"Sensor Wasser")||begins(msg,"Sensor Luft"))return {Info,"Status eines lokalen Sensors geändert"};
 if(begins(msg,"Wasser kritisch"))return {Critical,"Kritischer Wasseralarm: Zustandswechsel"};
 if(begins(msg,"Wasser ")||begins(msg,"Luft "))return {Warn,"Messwertalarm: Zustandswechsel"};
 if(begins(msg,"Jahresarchiv"))return {Info,"Jahresarchiv-Ereignis"};
 if(begins(msg,"Online-Abruf fehlgeschlagen"))return {Warn,"Online-Abruf fehlgeschlagen"};
 if(begins(msg,"Online-Abruf wieder"))return {Info,"Online-Abruf wieder erfolgreich"};
 if(begins(msg,"Watchdog"))return {Critical,"Watchdog-Ereignis"};
 return {Info,"Weitere lokale Meldung (Details nicht exportiert)"};
}
inline const char* levelName(Level level){
 switch(level){case Warn:return "warn";case Error:return "error";case Critical:return "critical";default:return "info";}
}
inline bool filter(Level level,const char* choice){return !choice||!*choice||!strcmp(choice,"all")||!strcmp(choice,levelName(level));}
inline unsigned minutesRemaining(unsigned capacity,unsigned used,unsigned interval) {
 return capacity>used?(capacity-used)*interval:0;
}
inline uint32_t dueSeconds(uint32_t now,uint32_t due) {
 const int32_t remaining=int32_t(due-now);
 return remaining>0?(uint32_t(remaining)+999)/1000:0;
}
}
