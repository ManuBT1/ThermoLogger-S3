#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
// One uncompressed IN question, 512 bytes plus 16 bytes answer space.
inline size_t portalAnswer(uint8_t* b,size_t n,const uint8_t* ip){
 if(n<17||n>512||(b[2]&0xfe)||b[3]&0x0f||b[4]||b[5]!=1)return 0;
 size_t p=12;
 while(p<n && b[p]){
  if(b[p]>63)return 0;
  p+=size_t(b[p])+1;
 }
 if(p>266||p+5>n||b[p+3]||b[p+4]!=1)return 0;
 bool a=!b[p+1]&&b[p+2]==1;
 b[2]=0x80|(b[2]&1);b[3]=0x80;
 memset(b+6,0,6);p+=5;
 if(!a)return p;
 b[7]=1;
 const uint8_t rr[]={192,12,0,1,0,1,0,0,0,0,0,4};
 memcpy(b+p,rr,12);memcpy(b+p+12,ip,4);
 return p+16;
}
