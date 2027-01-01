#pragma once
#include <stdint.h>
#include <cmath>
namespace segment183 {
// One accumulator per physical measurement, not per derived quantity.
// Close the previous half-open interval before adding a sample with new metadata.
struct Segment {
 uint32_t start=0,end=0,source=0,count=0;
 double raw=0,adjusted=0;
 float offset=0;
 bool split(uint32_t t,uint32_t hardware,float correction)const{
  return start&&(t>=end||source!=hardware||correction!=offset);
 }
 void sample(uint32_t t,uint32_t seconds,uint32_t hardware,float correction,float x,float y){
  if(!start){start=t;end=t-t%seconds+seconds;source=hardware;offset=correction;}
  if(std::isfinite(x)&&std::isfinite(y)){++count;raw+=x;adjusted+=y;}
 }
};
}
