#include "storage_policy.h"
#include "led_policy.h"
#include <cassert>
#include <cstdio>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

// Reopening the fake file has its own cursor. Faults exercise the same probe
// template used on the SD card, rather than a reimplementation of the algorithm.
struct FakeFS {
 std::map<std::string,std::vector<uint8_t>> files;
 bool writeOpenFail=false,readOpenFail=false,shortWrite=false,shortRead=false,corrupt=false,removeFail=false;
 int writes=0,reads=0,removes=0;
 struct File {
  FakeFS* fs;std::string path;bool valid;
  explicit operator bool()const{return valid;}
  size_t write(const uint8_t* b,size_t n){fs->writes++;if(fs->shortWrite)n--;fs->files[path].assign(b,b+n);return n;}
  size_t read(uint8_t* b,size_t n){fs->reads++;n=std::min(n,fs->files[path].size());if(fs->shortRead)n--;std::copy_n(fs->files[path].data(),n,b);if(fs->corrupt)b[11]^=0x40;return n;}
  size_t size()const{return fs->files[path].size();}
  void close(){}void flush(){}
 };
 bool exists(const char* p)const{return files.count(p);}
 File open(const char* p,const char* mode){bool w=*mode=='w';bool ok=w?!writeOpenFail:(!readOpenFail&&exists(p));if(ok&&w)files[p].clear();return {this,p,ok};}
 bool remove(const char* p){removes++;if(removeFail)return false;return files.erase(p)>0;}
};
int main(){using namespace storage_policy;
 Attempt a[8];int n=makePlan("auto","auto",10,12,13,11,10,a);assert(n==8);
 assert(a[0].clk==42&&a[0].cmd==39&&a[0].d0==41&&a[0].cs==-1&&a[0].mhz==10);
 assert(a[1].mhz==1);assert(a[2].clk==39&&a[2].cmd==38&&a[2].d0==40);
 assert(a[6].cs==38&&a[6].clk==42&&a[6].cmd==39&&a[6].d0==41&&a[6].mhz==4&&!std::strcmp(a[6].mode,"spi"));
 assert(a[7].mhz==1);assert(makePlan("auto","auto",1,12,13,11,10,a)==4);
 assert(makePlan("sdmmc","esps3_re10",10,12,13,11,10,a)==2);
 assert(makePlan("auto","legacy",10,12,13,11,10,a)==2);
 assert(makePlan("spi","esps3_re10",10,12,13,11,10,a)==2&&a[0].cs==38);
 assert(makePlan("external_spi","auto",10,12,13,11,10,a)==2&&a[0].cs==10&&a[0].clk==12&&a[0].d0==13&&a[0].cmd==11);
 assert(validSpi(12,13,11,10,33));assert(!validSpi(4,13,11,10,33));assert(!validSpi(12,12,11,10,33));assert(!validSpi(48,13,11,10,48));assert(!validSpi(35,13,11,10,33));
 Retry r;r.recovered(100);assert(!r.due(5099)&&r.due(5100));r.failed(6000);assert(r.wait==10000);r.failed(16000);assert(r.wait==20000);r.failed(36000);assert(r.wait==30000);r.failed(66000);assert(r.wait==30000);r.recovered(UINT32_MAX-2000);assert(r.due(3000));
 const char* path="/test.tmp";FakeFS good;good.files["/data/old.csv"]={1,2,3};assert(probe(good,path,123)==nullptr);assert(!good.exists(path)&&good.writes==1&&good.reads==1&&good.removes==1&&good.files["/data/old.csv"].size()==3);
 FakeFS exists;exists.files[path]={42};assert(probe(exists,path,1)!=nullptr);assert(exists.files[path][0]==42&&exists.writes==0&&exists.removes==0);
 for(int fault=0;fault<6;fault++){FakeFS f;switch(fault){case 0:f.writeOpenFail=true;break;case 1:f.shortWrite=true;break;case 2:f.readOpenFail=true;break;case 3:f.shortRead=true;break;case 4:f.corrupt=true;break;case 5:f.removeFail=true;break;}assert(probe(f,path,9)!=nullptr);assert(fault==5?f.exists(path):!f.exists(path));}
 assert(led_policy::testColor(0)==0xff0000&&led_policy::testColor(799)==0xff0000&&led_policy::testColor(800)==0x00ff00&&led_policy::testColor(1600)==0x0000ff&&led_policy::testColor(2400)==0xa0a0a0&&led_policy::testColor(3200)==0&&led_policy::TEST_MS==4000);
 puts("storage_test: OK (plan, retry/wraparound, 8 probe scenarios, LED timing)");
}
