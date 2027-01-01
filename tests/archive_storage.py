"""Regression of the legacy 1.8.2 journal against a fault-injectable memory filesystem."""
from pathlib import Path
import subprocess,tempfile
src=Path('tests/legacy182_fixture.h').read_text()+'void worker('
body=src[src.index('// Every committed'):src.index('void worker(')]
stub=r'''
#include "archive_core.h"
#include <string>
#include <map>
#include <cassert>
#include <vector>
#include <ctime>
using String=std::string;
const char* FILE_READ="r";
struct File{
 std::vector<uint8_t>* data;size_t p=0;
 File(std::vector<uint8_t>* d=nullptr):data(d){}
 operator bool()const{return data!=nullptr;}
 size_t size(){return data->size();}
 bool seek(size_t at){p=at;return p<=size();}
 int available(){return size()-p;}
 void close(){data=nullptr;}
 size_t write(uint8_t* v,size_t n){data->resize(p+n);memcpy(data->data()+p,v,n);p+=n;return n;}
 size_t read(uint8_t* v,size_t n){n=std::min(n,size()-p);memcpy(v,data->data()+p,n);p+=n;return n;}
};
struct FS{
 std::map<String,std::vector<uint8_t>> files;
 bool exists(String p){return files.count(p);}
 bool remove(String p){return files.erase(p);}
 File open(String p,String mode){if(!exists(p)&&mode!="w+")return File();return File(&files[p]);}
} fs;
FS& storageFS(){return fs;}
String dayKey(time_t t){char s[20];strftime(s,sizeof s,"%Y%m%d",gmtime(&t));return s;}
time_t dayStart(String d){struct tm t={};strptime(d.c_str(),"%Y%m%d",&t);return timegm(&t);}
String path(String d,char k){return d+k;}
int dateNum(String d){return stoi(d);}
namespace journal {
bool reading=false,cleanup=true;
'''
test=r'''
}
using namespace journal;
int main(){
 Writer writer;String d="20261231";time_t t=dayStart(d);
 Sample group[8]={};
 for(int i=0;i<8;i++){group[i].t=t-100+i;group[i].step=5;}
 assert(writer.appendBatch(group,8));
 auto& bytes=fs.files[dayKey(t-100)+"r"];
 bytes.resize(3*sizeof(Sample)+7);writer=Writer();
 assert(writer.appendBatch(group,8)&&bytes.size()==8*sizeof(Sample));
 assert(writer.appendBatch(group,8)&&bytes.size()==8*sizeof(Sample));
 group[0].step=10;assert(!writer.appendBatch(group,8));
 for(int i=0;i<120;i++){
  Sample s={};s.t=t+i*10;s.value[0]=i;s.enabled=1;s.step=10;
  assert(writer.append(s));
  if(i==29){fs.files[d+"r"].resize(30*sizeof(Sample)+27);writer=Writer();}
 }
 Fold a;assert(a.openDay(d));for(int i=0;i<4;i++)assert(a.run(t+1800));
 assert(a.blocks==1);
 fs.files[d+"t"].resize(sizeof(Block)+3);
 Fold b;assert(b.openDay(d));assert(b.pos==60);
 while(!b.day.empty())assert(b.run(t+86400));
 Block day;auto f=fs.open(d+"d","r");assert(get(f,day));
 assert(day.count==120&&day.stats[0].sum==7140&&day.stats[0].high==119);
 auto verify=[&](int today,bool raw){
  Verify v;v.day=d;v.raw=raw;
  while(!v.day.empty())if(!v.run(today))return false;
  return true;
 };
 assert(verify(20281231,true)&&fs.exists(d+"r"));
 fs.files[d+"t"][10]^=1;assert(!verify(20290101,true)&&fs.exists(d+"r"));fs.files[d+"t"][10]^=1;
 reading=true;assert(verify(20290101,true)&&fs.exists(d+"r"));reading=false;
 assert(verify(20290101,true)&&!fs.exists(d+"r"));
 assert(verify(20370101,false)&&!fs.exists(d+"t")&&fs.exists(d+"d"));
}
'''
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)/'test.cpp'
    path.write_text(stub+body+test)
    subprocess.run(['g++','-std=c++11','-Wall','-Werror','-Iinclude',str(path),'-o',tmp+'/test'],check=True)
    subprocess.run([tmp+'/test'],check=True)

# Exercise the active annual writer with exactly the same memory-only filesystem.
runtime=Path('include/archive_runtime.h').read_text()
writer=runtime[runtime.index('template<class T> bool get'):runtime.index('void worker(void*);')]
writer+=runtime[runtime.index('bool headerOK('):runtime.index('void scanStep(')]
stubs=stub.replace('"archive_core.h"','"annual183.h"').replace(' bool exists(', ' bool mkdir(String){return true;}\n bool exists(')
stubs+='String annualPath(int year){return std::to_string(year);}\n'
test183=r'''
}
using namespace journal;
int main(){
 Annual rows[2]={};
 for(int i=0;i<2;i++){
  rows[i].t=1800000000+300*i;rows[i].crc=checksum(rows[i]);
 }
 assert(appendAnnual(rows,2,2027));
 auto& b=fs.files["2027"];
 assert(b.size()==sizeof(Header)+2*sizeof(Annual));
 assert(appendAnnual(rows,2,2027)); // retry a verified write
 b.resize(sizeof(Header)+sizeof(Annual)+19);
 assert(appendAnnual(rows,2,2027)); // recover torn tail
 assert(b.size()==sizeof(Header)+2*sizeof(Annual));
 b[2]^=1;auto saved=b;
 assert(!appendAnnual(rows,2,2027)&&saved==b);
 b[2]^=1;b.back()^=1;saved=b;
 assert(!appendAnnual(rows,2,2027)&&saved==b);
}
'''
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)/'test.cpp'
    path.write_text(stubs+writer+test183)
    subprocess.run(['g++','-std=c++11','-Wall','-Werror','-Iinclude',str(path),'-o',tmp+'/test'],check=True)
    subprocess.run([tmp+'/test'],check=True)
