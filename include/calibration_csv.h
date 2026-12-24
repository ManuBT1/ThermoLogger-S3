#pragma once
#include <cstdint>
#include <string>
#include <cmath>
#include <cstdio>
namespace calibration {
constexpr const char* header="epoch_utc;sequence;channel;old_offset;new_offset\n";
inline std::string change(long t,unsigned long seq,const char* channel,float before,float after){
 char buf[112];
 int n=snprintf(buf,sizeof buf,"%ld;%lu;%s;%.9g;%.9g\n",t,seq,channel,before,after);
 return n>0 && n<int(sizeof buf)?std::string(buf,n):std::string();
}
// The history has a single FIFO writer. A retry can only concern its tail.
// Complete torn writes by appending the missing bytes, including the newline.
template<class FS> bool append(FS& fs,const char* path,const std::string& line,const char* columns=header){
 if(line.empty()||line.back()!='\n'||line.size()>112)return false;
 std::string h=columns, suffix;
 auto f=fs.open(path,"a");
 if(!f)return false;
 size_t size=f.size();
 f.close();
 if(size){
  auto r=fs.open(path,"r");
  if(!r||r.size()!=size)return false;
  size_t len=size>224?224:size;
  char b[224];
  if(!r.seek(size-len)||r.read((uint8_t*)b,len)!=len)return false;
  r.close();
  std::string tail(b,len);
  if(size<h.size()){
   if(h.compare(0,size,tail))return false;
   suffix=h.substr(size)+line;
  }else if(tail.back()!='\n'){
   auto p=tail.rfind('\n');
   if(p==std::string::npos)return false;
   auto prefix=tail.substr(p+1);
   if(line.compare(0,prefix.size(),prefix))return false;
   suffix=line.substr(prefix.size());
  }else{
   if(len>line.size()&&tail[len-line.size()-1]=='\n'&&!tail.compare(len-line.size(),line.size(),line))return true;
   suffix=line;
  }
 }else suffix=h+line;
 auto w=fs.open(path,"a");
 if(!w||w.size()!=size||w.write((const uint8_t*)suffix.data(),suffix.size())!=suffix.size())return false;
 w.flush();w.close();
 auto v=fs.open(path,"r");
 char buf[224];
 return v&&v.size()==size+suffix.size()&&v.seek(size)&&v.read((uint8_t*)buf,suffix.size())==suffix.size()&&suffix==std::string(buf,suffix.size());
}
template<class R> std::string values(const R& row){
 char b[100];
 snprintf(b,sizeof b,"%ld",(long)row.t);
 std::string out=b;
 for(int i=0;i<10;i++){
  float corrected=i==0?row.w:i==1?row.a:i<8?row.channels[i-2]:row.channels[i==8?6:10];
  float off=i<8?row.offsets[i]:0;
  if(std::isfinite(corrected)&&std::isfinite(row.raw[i]))
   snprintf(b,sizeof b,";%.6f;%.9g;%.6f",row.raw[i],off,corrected);
  else snprintf(b,sizeof b,";;%.9g;",off);
  out+=b;
 }
 return out+"\n";
}
}
