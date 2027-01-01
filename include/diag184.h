#pragma once
#include "diag184_policy.h"
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <esp_partition.h>

namespace diag184 {
using namespace diag184_policy;
constexpr unsigned HEAP_HISTORY=12;
struct HeapSample { uint32_t seconds,free,largest; };
static HeapSample heapHistory[HEAP_HISTORY];
static unsigned heapCount=0,heapHead=0;
static uint32_t lastSampleMs=0;
static uint32_t uptimeSeconds(){return uint32_t(esp_timer_get_time()/1000000ULL);}
static void service(){
 const uint32_t now=millis();
 if(heapCount&&uint32_t(now-lastSampleMs)<10000)return;
 lastSampleMs=now;
 heapHistory[heapHead]={uptimeSeconds(),ESP.getFreeHeap(),ESP.getMaxAllocHeap()};
 heapHead=(heapHead+1)%HEAP_HISTORY;
 if(heapCount<HEAP_HISTORY)++heapCount;
}
static const char* resetText(esp_reset_reason_t reason){
 switch(reason){
  case ESP_RST_POWERON:return "Einschalten";
  case ESP_RST_EXT:return "Externer Reset";
  case ESP_RST_SW:return "Software-Neustart";
  case ESP_RST_PANIC:return "Panic";
  case ESP_RST_INT_WDT:return "Interrupt-Watchdog";
  case ESP_RST_TASK_WDT:return "Task-Watchdog";
  case ESP_RST_WDT:return "Anderer Watchdog";
  case ESP_RST_DEEPSLEEP:return "Deep Sleep";
  case ESP_RST_BROWNOUT:return "Unterspannung";
  case ESP_RST_SDIO:return "SDIO";
  default:return "Nicht verfügbar";
 }
}
static void system(JsonObject j){
 State s=getState();
 j["uptimeSeconds"]=uptimeSeconds();
 auto reset=esp_reset_reason();
 j["resetCode"]=int(reset);j["resetReason"]=resetText(reset);j["boots"]=s.restarts;
 const time_t now=time(nullptr);
 if(validTime(now))j["clockEpoch"]=(uint32_t)now;else j["clockEpoch"]=nullptr;
 j["clockSource"]=s.source;
 JsonObject wd=j.createNestedObject("watchdog");
 bool watched=false;
 if(logMutex){Lock lock(logMutex);watched=logWatched;}
 wd["loggerSubscribed"]=watched;
 esp_err_t w=esp_task_wdt_status(nullptr);
 wd["loopSubscribed"]=w==ESP_OK;wd["statusCode"]=int(w);
 wd["initialized"]=w!=ESP_ERR_INVALID_STATE;
}
static void hardware(JsonObject j){
 j["model"]=ESP.getChipModel();j["revision"]=ESP.getChipRevision();
 j["cores"]=ESP.getChipCores();j["cpuMHz"]=ESP.getCpuFreqMHz();
 j["flashBytes"]=ESP.getFlashChipSize();
 static const uint32_t imageBytes=ESP.getSketchSize();
 if(imageBytes)j["firmwareBytes"]=imageBytes;else j["firmwareBytes"]=nullptr;
 auto here=esp_ota_get_running_partition();auto next=esp_ota_get_next_update_partition(nullptr);
 if(here){j["flashAppPartitionBytes"]=here->size;j["activePartition"]=here->label;}
 else{j["flashAppPartitionBytes"]=nullptr;j["activePartition"]=nullptr;}
 // OTA capacity refers to the target slot available for overwrite, not erased bytes.
 if(next&&(!here||next->address!=here->address))j["otaFreeBytes"]=next->size;
 else j["otaFreeBytes"]=nullptr;
 esp_ota_img_states_t state;
 if(next&&esp_ota_check_rollback_is_possible()&&esp_ota_get_state_partition(next,&state)==ESP_OK&&state==ESP_OTA_IMG_VALID)j["fallbackPartition"]=next->label;
 else j["fallbackPartition"]=nullptr;
 j["psramPresent"]=psramFound();
 j["rtcAvailable"]=getState().rtc;
 auto a=j.createNestedArray("partitions");
 esp_partition_iterator_t it=esp_partition_find(ESP_PARTITION_TYPE_ANY,ESP_PARTITION_SUBTYPE_ANY,nullptr);
 unsigned count=0;uint64_t allocated=0;
 while(it){
  const esp_partition_t* p=esp_partition_get(it);
  if(p){
   allocated+=p->size;
   if(count<32){auto row=a.createNestedObject();row["label"]=p->label;row["type"]=int(p->type);row["subtype"]=int(p->subtype);row["address"]=p->address;row["size"]=p->size;}
   ++count;
  }
  it=esp_partition_next(it);
 }
 esp_partition_iterator_release(it);
 j["flashPartitionedBytes"]=allocated;
 j["partitionCount"]=count;
}
static void stackRow(JsonArray a,const char* name,TaskHandle_t task){
 auto row=a.createNestedObject();row["task"]=name;
 // ESP-IDF FreeRTOS reports this high-water mark in BYTES.
 if(task)row["freeBytes"]=uint32_t(uxTaskGetStackHighWaterMark(task));
 else row["freeBytes"]=nullptr;
}
static void memory(JsonObject j){
 const uint32_t caps=MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT;
 j["internalBytes"]=heap_caps_get_total_size(caps);
 j["internalFreeBytes"]=heap_caps_get_free_size(caps);
 j["heapFreeBytes"]=ESP.getFreeHeap();j["heapMinBytes"]=ESP.getMinFreeHeap();
 j["largestBlockBytes"]=ESP.getMaxAllocHeap();
 j["psramBytes"]=ESP.getPsramSize();j["psramFreeBytes"]=ESP.getFreePsram();
 auto samples=j.createNestedArray("history");
 for(unsigned n=0;n<heapCount;n++){
  const auto& s=heapHistory[(heapHead+HEAP_HISTORY-heapCount+n)%HEAP_HISTORY];
  auto row=samples.createNestedObject();row["uptimeSeconds"]=s.seconds;row["heapFreeBytes"]=s.free;row["largestBlockBytes"]=s.largest;
 }
 auto stacks=j.createNestedArray("taskStacks");
 stackRow(stacks,"Web/Loop",xTaskGetCurrentTaskHandle());
 const char* names[]={"logger","archive","model","source","httpcheck","mqtt"};
 for(const auto name:names){
#if defined(INCLUDE_xTaskGetHandle) && INCLUDE_xTaskGetHandle
  stackRow(stacks,name,xTaskGetHandle(name));
#else
  stackRow(stacks,name,nullptr);
#endif
 }
}
static void online(JsonObject j){
 j["internetStatus"]=network184::internetStatus();j["busy"]=feeds::fetching.load();
 feeds::Options o;feeds::Health h[2];
 {Lock lock(stateMu);o=feeds::options;memcpy(h,feeds::stats,sizeof h);}
 auto a=j.createNestedArray("feeds");
 for(unsigned i=0;i<2;++i){
  auto row=a.createNestedObject();row["kind"]=i?"river":"weather";row["enabled"]=o.active[i];
  row["code"]=h[i].code;row["failures"]=h[i].failures;
  if(h[i].success)row["success"]=h[i].success;else row["success"]=nullptr;
  if(h[i].last.t){row["time"]=h[i].last.t;row["value"]=h[i].last.value;}
  else{row["time"]=nullptr;row["value"]=nullptr;}
  if(h[i].attempted){
   row["durationMs"]=h[i].durationMs;row["httpStatus"]=h[i].httpStatus;
   row["errorCode"]=h[i].errorCode;row["transportErrno"]=h[i].transportErrno;
   if(h[i].tlsDetails){row["tlsError"]=h[i].tlsError;row["tlsFlags"]=h[i].tlsFlags;row["tlsTransportCode"]=h[i].tlsTransportCode;}
   else{row["tlsError"]=nullptr;row["tlsFlags"]=nullptr;row["tlsTransportCode"]=nullptr;}
   row["nextRetrySeconds"]=dueSeconds(millis(),h[i].due);
  }else{
   row["durationMs"]=nullptr;row["httpStatus"]=nullptr;row["errorCode"]=nullptr;row["transportErrno"]=nullptr;
   row["tlsError"]=nullptr;row["tlsFlags"]=nullptr;row["tlsTransportCode"]=nullptr;row["nextRetrySeconds"]=nullptr;
  }
 }
}
static void sensorInfo(JsonObject j){
 Config c=getCfg();State s=getState();unsigned total=0,buses[2]={},enabled=0,valid=0;bool rtcPresent,rtcValid,rtcReadable;
 {Lock lock(stateMu);
  total=sensors.count;
  for(unsigned i=0;i<total;i++)if(sensors.found[i].bus>=0&&sensors.found[i].bus<2)++buses[sensors.found[i].bus];
  for(int i=0;i<sensor_policy::EXTRA_COUNT;i++)if(c.extra[i].enabled){++enabled;if(isfinite(sensors.extra[i].value))++valid;}
  rtcPresent=rtcStatus.present;rtcReadable=rtcStatus.readable;rtcValid=rtcStatus.valid;
 }
 j["oneWireCount"]=total;j["oneWireBusWaterCount"]=buses[0];j["oneWireBusAirCount"]=buses[1];
 j["waterEnabled"]=c.waterEnabled;j["waterValid"]=isfinite(s.w);j["airEnabled"]=c.airEnabled;j["airValid"]=isfinite(s.a);
 j["extraEnabled"]=enabled;j["extraValid"]=valid;
 j["shtEnabled"]=c.humidity;j["shtPresent"]=s.sht;
 j["dhtInsideEnabled"]=c.dhtIn;j["dhtOutsideEnabled"]=c.dhtOut;
 j["dhtInsideValid"]=isfinite(s.dhtRaw[0])&&isfinite(s.dhtRaw[1]);
 j["dhtOutsideValid"]=isfinite(s.dhtRaw[2])&&isfinite(s.dhtRaw[3]);
 j["rtcPresent"]=rtcPresent;j["rtcReadable"]=rtcReadable;j["rtcValid"]=rtcValid;j["rtcBus"]="I2C";j["temperatureBus"]="1-Wire";j["dhtBus"]="DHT22";
 if(s.lastSample)j["lastSampleAgeMs"]=uint32_t(millis()-s.lastSample);else j["lastSampleAgeMs"]=nullptr;
}
static void storageInfo(JsonObject j){
 StorageDiag d=sdDiagnostic();State s=getState();Config c=getCfg();
 j["ready"]=d.ready;j["mounted"]=d.mounted;j["readWriteOK"]=d.readWriteOK;
 j["cardType"]=d.card;j["cardBytes"]=d.cardBytes;j["totalBytes"]=d.totalBytes;j["usedBytes"]=d.usedBytes;
 j["sdErrors"]=d.failures;j["sdAttempts"]=d.attempts;j["sdTests"]=d.tests;
 if(validTime(s.lastWrite))j["lastWriteEpoch"]=(uint32_t)s.lastWrite;else j["lastWriteEpoch"]=nullptr;
 uint32_t t=journal::lastWrite.load();if(validTime(t))j["archiveLastWriteEpoch"]=t;else j["archiveLastWriteEpoch"]=nullptr;
 j["pending"]=s.pending;j["lost"]=s.lost;j["archivePending"]=journal::queued();
 j["archiveLost"]=journal::lost.load();j["archiveErrors"]=journal::errors.load();
 j["archiveBufferedIntervals"]=journal::buffered.load();
 j["archiveQueueSamples"]=journal::inbox?uxQueueMessagesWaiting(journal::inbox):0;
 const unsigned a=journal::capacity,b=journal::buffered.load();
 j["bufferCapacityMinutes"]=a*5;
 j["bufferAvailableMinutes"]=minutesRemaining(a,b,5);
 j["legacyBufferCapacityMinutes"]=QUEUE_LIMIT*c.interval;
 j["legacyBufferAvailableMinutes"]=minutesRemaining(QUEUE_LIMIT,s.pending,c.interval);
 // SD diagnostic trace/error strings may include implementation paths. Use
 // status and counter fields only in the export; full detail remains on-device.
}
static void ota(JsonObject j){
 j["checking"]=checking;j["active"]=update.active;j["paused"]=networkPaused();
 j["secondsLeft"]=checking?probation.remaining(millis()):0;j["bootloaderKnown"]=knownLoader;
 j["webSelftestOk"]=lastWebOK&&uint32_t(millis()-lastWebOK)<45000;
 j["rollbackAvailable"]=esp_ota_check_rollback_is_possible();
 j["uploadedBytes"]=update.count;j["totalBytes"]=update.size;
 // Snapshot information validates its persisted metadata and payload.
 net183::snapshotInfo(j);
}
static bool sendDoc(JsonDocument& d){
 if(d.overflowed()){web.sendContent("null");return false;}
 String s;
 const size_t n=measureJson(d);
 if(!s.reserve(n+1)||serializeJson(d,s)!=n){web.sendContent("null");return false;}
 web.sendContent(s);return true;
}
template <class F> static void section(const char* name,size_t bytes,F fill){
 if(!web.client().connected())return;
 web.sendContent(",\"");web.sendContent(name);web.sendContent("\":");
 DynamicJsonDocument d(bytes);
 fill(d.to<JsonObject>());sendDoc(d);
}
static void events(const char* selected){
 web.sendContent(",\"events\":[");
 // Copy each ring entry under the existing mutex, then release before sending
 // anything over the network. Detect overwrite between the cursor and read.
 uint32_t end=0;
 if(logMutex){Lock lock(logMutex);end=logSeq;}
 uint32_t count=std::min<uint32_t>(64,end);bool first=true;
 for(uint32_t i=0;i<count;i++){
  const uint32_t seq=end-count+i+1;
  LogEntry e={};{Lock lock(logMutex);e=liveLog[(seq-1)%64];}
  if(e.seq!=seq)continue;
  Summary s=summarize(e.msg);
  if(!filter(s.level,selected))continue;
  StaticJsonDocument<384> row;
  row["sequence"]=e.seq;row["uptimeSeconds"]=e.seconds;
  row["level"]=levelName(s.level);row["message"]=s.text;
  if(!first)web.sendContent(",");first=false;
  sendDoc(row);
  if(!web.client().connected())break;
 }
 web.sendContent("]");
}
static void serve(bool report){
 if(!auth())return;
 // No lengthy diagnostics or extra memory pressure during an update.
 if(networkPaused()||update.active||restartRequested){error(409,"Firmwareübertragung oder Neustart läuft");return;}
 if(ESP.getFreeHeap()<40000||ESP.getMaxAllocHeap()<10000){error(503,"Für Systembericht zu wenig freier Speicher");return;}
 const bool extended=report?web.arg("extended")=="1":true;
 const String selected=web.arg("level");
 if(selected.length()&&selected!="all"&&selected!="info"&&selected!="warn"&&selected!="error"&&selected!="critical"){error(400,"Unbekannter Diagnosefilter");return;}
 web.sendHeader("Cache-Control","no-store, max-age=0");
 web.sendHeader("X-Content-Type-Options","nosniff");
 if(report){
  char date[32]="Zeit_unbekannt";
  time_t now=time(nullptr);if(validTime(now)){tm local={};localtime_r(&now,&local);strftime(date,sizeof date,"%Y-%m-%d_%H%M%S",&local);}
  web.sendHeader("Content-Disposition","attachment; filename=\"ThermoLogger_Diagnose_"+String(VERSION)+"_"+date+".json\"");
 }
 web.setContentLength(CONTENT_LENGTH_UNKNOWN);
 web.send(200,"application/json; charset=utf-8","");
 StaticJsonDocument<512> head;
 head["schemaVersion"]=1;head["firmware"]=VERSION;
 head["buildId"]=__DATE__ " " __TIME__;
 const time_t now=time(nullptr);
 if(validTime(now))head["createdEpoch"]=uint32_t(now);else head["createdEpoch"]=nullptr;
 head["extendedNetworkDetails"]=extended;
 String first;
 if(serializeJson(head,first)&&first.endsWith("}"))first.remove(first.length()-1);
 else first="{\"schemaVersion\":1";
 web.sendContent(first);
 section("system",768,system);
 section("hardware",4096,hardware);
 section("memory",4096,memory);
 section("network",4096,[&](JsonObject j){wifiTrial::append(j,extended);});
 section("connectionAssistant",6144,[&](JsonObject j){network184::append(j,extended);});
 section("online",2048,online);
 section("sensors",1024,sensorInfo);
 section("storage",1536,storageInfo);
 section("ota",1536,ota);
 events(selected.c_str());
 web.sendContent("}");
 web.sendContent("");
}
static void routes(){
 web.on("/api/system",HTTP_GET,[]{serve(false);});
 web.on("/api/system/report",HTTP_GET,[]{serve(true);});
}
}
