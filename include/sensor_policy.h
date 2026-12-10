#pragma once
#include <cstdint>
#include <cstring>
namespace sensor_policy {
constexpr int EXTRA_COUNT=6,MAX_DISCOVERED=16;
inline uint8_t crc8(const uint8_t* data,int n){uint8_t crc=0;for(int i=0;i<n;i++){uint8_t in=data[i];for(int bit=0;bit<8;bit++){uint8_t mix=(crc^in)&1;crc>>=1;if(mix)crc^=0x8c;in>>=1;}}return crc;}
inline int hex(char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:-1;}
inline bool parse(const char* rom,uint8_t (&out)[8]){if(std::strlen(rom)!=16)return false;for(int i=0;i<8;i++){int a=hex(rom[2*i]),b=hex(rom[2*i+1]);if(a<0||b<0)return false;out[i]=uint8_t(a*16+b);}return out[0]==0x28&&crc8(out,7)==out[7];}
inline bool valid(const char* rom){uint8_t out[8];return parse(rom,out);}
inline bool same(const char* a,const char* b){if(std::strlen(a)!=16||std::strlen(b)!=16)return false;for(int i=0;i<16;i++)if(hex(a[i])!=hex(b[i]))return false;return true;}
}
