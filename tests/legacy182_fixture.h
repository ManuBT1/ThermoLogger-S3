// Every committed record is checked after close. A torn tail is overwritten in place.
template<class T> bool put(const String& p,size_t index,T& r){
 r.crc=checksum(r);
 auto& fs=storageFS();
 File f=fs.open(p,fs.exists(p)?"r+":"w+");
 size_t pos=index*sizeof(T);
 if(!f||f.size()<pos||f.size()>pos+sizeof(T)||!f.seek(pos))return false;
 if(f.write((uint8_t*)&r,sizeof r)!=sizeof r)return false;
 f.close();f=fs.open(p,FILE_READ);T v;
 return f&&f.seek(pos)&&f.read((uint8_t*)&v,sizeof v)==sizeof v&&!memcmp(&r,&v,sizeof r);
}
template<class T> bool get(File& f,T& r){
 return f.read((uint8_t*)&r,sizeof r)==sizeof r&&valid(r);
}
struct Writer {
 String day;size_t rows=0;uint32_t last=0;
 bool append(Sample& s){return appendBatch(&s,1);}
 // Replay a verified prefix after a short write. Never replace an unrelated row.
 bool appendBatch(Sample* batch,size_t count){
  if(!count)return true;
  Sample& s=batch[0];
  String d=dayKey(s.t),p=path(d,'r');
  if(day!=d){
   if(storageFS().exists(path(d,'d')))return false;
   File f=storageFS().open(p,FILE_READ);rows=f?f.size()/sizeof s:0;last=0;
   if(rows){Sample prev;if(!f.seek((rows-1)*sizeof s)||!get(f,prev))return false;last=prev.t;}
   day=d;
  }
  size_t skip=0;
  for(size_t i=0;i<count;i++){
   if(dayKey(batch[i].t)!=d||(i&&batch[i].t<=batch[i-1].t))return false;
   batch[i].crc=checksum(batch[i]);
   if(batch[i].t<=last)++skip;
  }
  if(skip>rows)return false;
  auto& fs=storageFS();
  File f=fs.open(p,fs.exists(p)?"r+":"w+");
  if(!f||f.size()<rows*sizeof s||f.size()>=(rows+1)*sizeof s)return false;
  if(skip){
   if(!f.seek((rows-skip)*sizeof s))return false;
   for(size_t i=0;i<skip;i++){
    Sample v;if(!get(f,v)||memcmp(&v,batch+i,sizeof v))return false;
   }
  }
  if(skip==count)return true;
  size_t bytes=(count-skip)*sizeof s;
  if(!f.seek(rows*sizeof s))return false;
  day="";
  if(f.write(reinterpret_cast<uint8_t*>(batch+skip),bytes)!=bytes)return false;
  f.close();f=fs.open(p,FILE_READ);
  if(!f||!f.seek(rows*sizeof s))return false;
  for(size_t i=skip;i<count;i++){
   Sample v;if(!get(f,v)||memcmp(&v,batch+i,sizeof v))return false;
  }
  day=d;rows+=count-skip;last=batch[count-1].t;return true;
 }
};
// Incremental replay. A ten-minute record commits its raw cursor and rolling checksum.
struct Fold {
 String day;Block bucket={},daily={};uint32_t pos=0,chain=0,blocks=0,tenHash=0,last=0;
 bool commit(){
  if(!bucket.count)return true;
  bucket.source=pos;bucket.chain=chain;
  if(!put(path(day,'t'),blocks,bucket))return false;
  tenHash=hash(&bucket,sizeof bucket,tenHash);daily.merge(bucket);++blocks;bucket={};return true;
 }
 bool openDay(const String& d){
  *this=Fold();day=d;
  File f=storageFS().open(path(d,'t'),FILE_READ);
  while(f&&f.available()>=int(sizeof(Block))){
   Block b;if(!get(f,b)||b.source!=pos+b.count||dayKey(b.t)!=d||b.t<=last)return false;
   pos=b.source;chain=b.chain;last=b.t+599;daily.merge(b);++blocks;tenHash=hash(&b,sizeof b,tenHash);
  }
  return true;
 }
 bool run(time_t now){
  File f=storageFS().open(path(day,'r'),FILE_READ);
  if(!f||pos*sizeof(Sample)>f.size()||!f.seek(pos*sizeof(Sample)))return false;
  for(int i=0;i<32&&f.available()>=int(sizeof(Sample));i++){
   Sample s;if(!get(f,s)||s.t<=last||dayKey(s.t)!=day)return false;
   if(bucket.count&&s.t>=bucket.t+600&&!commit())return false;
   bucket.add(s);chain=hash(&s,sizeof s,chain);++pos;last=s.t;
  }
  if(f.available()>=int(sizeof(Sample)))return true;
  if(day<dayKey(now)){
   if(f.available()||!commit()||!daily.count)return false;
   daily.t=dayStart(day);daily.source=blocks;daily.chain=tenHash;
   if(!put(path(day,'d'),0,daily))return false;
   day="";
  }
  return true;
 }
};
// Verify the complete source in bounded chunks before expiring either tier.
struct Verify {
 String day;uint32_t pos=0,chain=0;bool raw=false;
 bool run(int today){
  auto& fs=storageFS();String p=path(day,raw?'r':'t');
  File f=fs.open(p,FILE_READ);size_t size=raw?sizeof(Sample):sizeof(Block);
  if(!f||!f.size()||f.size()%size||!f.seek(pos*size))return false;
  for(int i=0;i<32&&f.available();i++){
   if(raw){Sample s;if(!get(f,s))return false;chain=hash(&s,sizeof s,chain);}
   else{Block b;if(!get(f,b))return false;chain=hash(&b,sizeof b,chain);}
   ++pos;
  }
  if(f.available())return true;
  f.close();
  File summary=fs.open(path(day,'d'),FILE_READ);Block d;
  if(!summary||!get(summary,d)||summary.available()||dayKey(d.t)!=day)return false;
  if(raw){
   File ten=fs.open(path(day,'t'),FILE_READ);Block b={};uint32_t h=0,n=0;
   if(!ten)return false;
   while(ten.available()){if(!get(ten,b)||++n>150)return false;h=hash(&b,sizeof b,h);}
   if(n!=d.source||h!=d.chain||pos!=b.source||chain!=b.chain||pos!=d.count)return false;
  }else if(pos!=d.source||chain!=d.chain||fs.exists(path(day,'r')))return false;
  if(cleanup&&!reading&&expired(dateNum(day),today,raw?2:10)&&!fs.remove(p))return false;
  day="";return true;
 }
};
