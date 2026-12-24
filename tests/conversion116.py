"""Run the real request and read gate with a simulated clock and two buses."""
from pathlib import Path
import subprocess
import tempfile

source = Path('src/main.cpp').read_text()
start = source.index('if(!converting&&ms-lastRequest')
gate = source[start:source.index('float w=c.waterEnabled?', start)]
program = """
#include <stdint.h>
#include <cassert>
uint32_t t, delayMs;
uint32_t millis(){return t;}
struct Bus {void requestTemperatures(){t+=delayMs;}} dsW, dsA;
struct Config {int measure=1;} c;
uint32_t lastRequest, conversion;
bool converting;
bool tick(uint32_t ms){
""" + gate + """
 return true;}
 return false;
}
int main(){
 for(unsigned d=0;d<=10;++d)for(unsigned i=0;i<2000;++i){
  t=UINT32_MAX-1000+i;
  delayMs=d;
  lastRequest=t-1000;
  converting=false;
  assert(!tick(t));
  assert(converting && conversion==t);
  t+=799;
  assert(!tick(t));
  ++t;
  assert(tick(t));
  assert(!converting && !tick(t));
 }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = str(Path(tmp) / 'timing')
    subprocess.run(['g++','-std=c++11','-Wall','-Werror','-x','c++','-','-o',exe],
                   input=program, text=True, check=True)
    subprocess.run([exe], check=True)
print('22000 conversion timing cases passed')
