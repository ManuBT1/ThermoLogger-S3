#include <algorithm>
#include <cassert>
#include <cstring>
#include <iostream>
#include "../include/calibration_csv.h"
using namespace calibration;
struct Disk {
 std::string bytes;
 bool ready=false,failVerify=false;
 size_t limit=9999,pos=0;
 struct File{
 Disk& d;
 operator bool(){return d.ready;}
 size_t size(){return d.bytes.size();}
 bool seek(size_t n){d.pos=n;return true;}
 size_t read(uint8_t* b,size_t n){return d.bytes.copy((char*)b,n,d.pos);}
 size_t write(const uint8_t* b,size_t n){n=std::min(n,d.limit);d.bytes.append((const char*)b,n);if(d.failVerify)d.ready=false;return n;}
 void close(){} void flush(){}
 };
 File open(const char*,const char*){return File{*this};}
};
int main(){
 auto a=change(1798000000,1,"water",0,-0.25),b=change(1798000000,2,"ds6",1,2);
 assert(a=="1798000000;1;water;0;-0.25\n"&&b=="1798000000;2;ds6;1;2\n");
 std::string first=header+a;
 for(size_t cut=0;cut<=first.size();cut++){
  Disk d;assert(!append(d,"x",a));d.ready=true;d.limit=cut;
  assert(append(d,"x",a)==(cut==first.size()));
  Disk reboot;reboot.ready=true;reboot.bytes=d.bytes;
  assert(append(reboot,"x",a)&&reboot.bytes==first);
  reboot.failVerify=true;assert(!append(reboot,"x",b));
  reboot.ready=true;assert(append(reboot,"x",b)&&reboot.bytes==first+b);
 }
 struct {long t=1798000000;float w=1.75,a=NAN,channels[14]={},offsets[10]={-0.25},raw[10]={2,NAN};} r;
 r.raw[8]=12;r.channels[6]=12.5;r.offsets[8]=.5;r.raw[9]=r.channels[10]=-5;
 auto s=values(r);
 assert(s.find("1798000000;2.000000;-0.25;1.750000;;0;")==0);
 assert(s.find(";12.000000;0.5;12.500000;-5.000000;0;-5.000000\n")!=std::string::npos);
 assert(std::count(s.begin(),s.end(),';')==30);
 std::cout<<first.size()+1<<" cut positions, SD offline, replay, verify failure, CSV passed\n";
 return 0;
}
