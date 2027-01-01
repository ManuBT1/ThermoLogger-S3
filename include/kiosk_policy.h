#pragma once
#include <stdint.h>
namespace kiosk {
constexpr int N=20;
constexpr unsigned limit=604800;
inline bool permitted(uint32_t mask,int index){return index>=0&&index<N&&(mask&(1u<<index));}
inline bool recent(uint32_t t,uint32_t now){return t&&t<=now&&now-t<=limit;}
struct Options {
 uint32_t mask=3;
 bool combined=true;
 char names[N][49]={};
 uint32_t colors[N]={};
};
struct Hour {uint32_t t;int16_t values[N];};
}
