#pragma once
#include <cmath>
#include <cstdint>
namespace therm {
inline double capacity(double m3){return 1.163*m3;}
inline double deltaEnergy(double m3,double first,double last){return capacity(m3)*(last-first);}
inline double forecast(double water,double air,double k,double hours){return air+(water-air)*std::exp(-k*hours);}
inline double crossing(double water,double air,double k,double limit){if(!std::isfinite(water)||!std::isfinite(air)||!std::isfinite(k)||!std::isfinite(limit))return NAN;if(water<=limit)return 0; if(air>=limit||k<=0)return NAN; return std::log((water-air)/(limit-air))/k;}
inline double vapor(double t){return 6.112*std::exp(17.62*t/(243.12+t));}
inline double dew(double t,double rh){if(!std::isfinite(t)||!std::isfinite(rh)||rh<=0||rh>100)return NAN;double g=std::log(rh/100)+17.62*t/(243.12+t);return 243.12*g/(17.62-g);}
inline double absoluteHumidity(double t,double rh){return rh>0&&rh<=100?216.7*vapor(t)*rh/100/(273.15+t):NAN;}
inline double frostPoint(double t,double rh){if(rh<=0||rh>100)return NAN;double g=std::log(vapor(t)*rh/100/6.112);double f=272.62*g/(22.46-g);return f<=0?f:NAN;}
struct Fit {double xx=0,xy=0;unsigned n=0;void add(double integral,double change){if(std::isfinite(integral)&&std::isfinite(change)&&std::abs(integral)>=3){xx+=integral*integral;xy+=integral*change;n++;}} double k()const{double v=xx>0?-xy/xx:NAN;return n>=6&&v>0&&v<0.2?v:NAN;}};
struct Alarm {bool active=false; uint32_t since=0; bool pending=false; bool update(float value,float threshold,float hyst,uint32_t now,uint32_t delayMs){if(!std::isfinite(value)){pending=false;return false;}if(active){if(value>=threshold+hyst){active=false;pending=false;return true;}return false;}if(value<=threshold){if(!pending){since=now;pending=true;}if(uint32_t(now-since)>=delayMs){active=true;pending=false;return true;}}else pending=false;return false;}};
}
