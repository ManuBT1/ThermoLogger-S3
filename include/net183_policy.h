#pragma once
#include <stdint.h>
namespace net183 {
enum Path {Unknown,ViaAP,ViaLAN};
inline Path access(uint32_t local,uint32_t ap,uint32_t lan){
 if(!local||ap==lan)return Unknown;
 return local==ap?ViaAP:local==lan?ViaLAN:Unknown;
}
inline bool expired(uint32_t now,uint32_t start,bool uploading){
 return uint32_t(now-start)>=(uploading?15000u:120000u);
}
inline bool coreHealthy(bool loader,bool management,bool config,uint32_t last,uint32_t now){
 // Fresh acquisition heartbeat, independent of SD media, Internet and individual probes.
 return loader&&management&&config&&last&&uint32_t(now-last)<45000;
}
}
