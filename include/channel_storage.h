#pragma once
String extraPath(const String& day){return "/data/"+day+"-extra.csv";}
// Caller owns sdMu. Repeat writes after a failed verification are idempotent.
bool appendExtra(const String& day,const Row& row){
 if(!row.extras)return true;
 String path=extraPath(day);
 String line=String((long)row.t);
 for(float x:row.channels)line+=";"+num(x);
 line+="\n";
 auto matches=[&](){
  File f=storageFS().open(path,FILE_READ);
  return f&&f.size()>=line.length()&&f.seek(f.size()-line.length())&&f.readString()==line;
 };
 if(matches())return true;
 File f=storageFS().open(path,FILE_APPEND);
 if(!f)return false;
 if(!f.size()){
  String header="epoch_utc;ds1;ds2;ds3;ds4;ds5;ds6;in_c;in_rh;in_dew;in_abs;out_c;out_rh;out_dew;out_abs\n";
  if(f.print(header)!=header.length())return false;
 }else{
  File last=storageFS().open(path,FILE_READ);
  if(!last||!last.seek(last.size()-1))return false;
  if(last.read()!='\n'&&f.print('\n')!=1)return false;
 }
 bool ok=f.print(line)==line.length();
 f.flush();f.close();
 return ok&&matches();
}
