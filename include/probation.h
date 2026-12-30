#pragma once
#include <stdint.h>
struct Probation {
 static constexpr uint32_t day=86400000UL;
 uint32_t since=0,last=0;
 bool good=false;
 bool sample(uint32_t now,bool ok){
  if(!ok){good=false;return false;}
  if(!good || now-last>90000UL)since=now;
  last=now;good=true;
  return now-since>=day;
 }
 uint32_t remaining(uint32_t now) const{
  return good && now-since<day ? (day-(now-since)+999)/1000 : (good?0:86400);
 }
};
