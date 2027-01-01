#include "../include/diag184_policy.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
using namespace diag184_policy;
int main(){
 const char* secret="Secret_184_password";
 // Every input, including a recognized category with an injected suffix,
 // is mapped to static output, never copied into the exported event.
 const char* log[]={
  "SSID=MyHouse password=Secret_184_password",
  "WLAN disconnected Secret_184_password",
  "WLAN STA=0 Secret_184_password",
  "OTA Update abgelehnt Secret_184_password",
  "Uhr gestellt: Secret_184_password",
  "Start Firmware Secret_184_password",
  "Wasser kritisch EIN Secret_184_password",
 };
 for(const auto msg:log){auto s=summarize(msg);assert(!strstr(s.text,secret));assert(!strstr(s.text,"MyHouse"));}
 assert(summarize(log[2]).level==Warn);
 assert(summarize(log[3]).level==Error);
 assert(summarize(log[6]).level==Critical);
 assert(summarize("Online-Abruf fehlgeschlagen").level==Warn);
 assert(summarize("RAM-Puffer voll").level==Error);
 assert(filter(Error,"all")&&filter(Error,"error")&&!filter(Info,"error"));
 assert(filter(Critical,"critical")&&!filter(Critical,"warn"));
 assert(minutesRemaining(288,0,5)==1440&&minutesRemaining(288,288,5)==0&&minutesRemaining(2,9,5)==0);
 assert(minutesRemaining(288,12,5)==1380);
 assert(dueSeconds(1000,2001)==2&&dueSeconds(1000,1000)==0&&dueSeconds(4000,3000)==0);
 assert(dueSeconds(UINT32_MAX-500,499)==1);
 assert(dueSeconds(499,UINT32_MAX-500)==0);
 puts("diag184: sanitization, levels, buffer and rollover checks passed (host simulation)");
}
