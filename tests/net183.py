"""Host tests for the actual interface and timing policy; no radio required."""
from pathlib import Path
import tempfile, subprocess
root=Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as td:
    exe=Path(td)/'net183'
    subprocess.run(['g++','-std=c++11','-Wall','-Werror','-I'+str(root/'include'),'-x','c++','-','-o',exe],check=True,text=True,input=r'''
#include "net183_policy.h"
#include <cassert>
using namespace net183;
int main(){
 assert(access(1,1,2)==ViaAP && access(2,1,2)==ViaLAN);
 assert(access(0,0,0)==Unknown && access(1,1,1)==Unknown && access(3,1,2)==Unknown);
 uint32_t start=0xffffff00u;
 assert(!expired(start+119999,start,false)&&expired(start+120000,start,false));
 assert(!expired(start+14999,start,true)&&expired(start+15000,start,true));
 assert(coreHealthy(true,true,true,start,start+20000));
 assert(!coreHealthy(true,true,true,start,start+45000));
 assert(!coreHealthy(true,false,true,start,start+10));
 assert(!coreHealthy(true,true,false,start,start+10));
 assert(!coreHealthy(false,true,true,start,start+10));
}''')
    subprocess.run([exe],check=True)
net=(root/'include/net183.h').read_text()
for endpoint in ['modePost','scanPost','scanGet','rollback']:
    assert 'if(!auth())return;' in net.split('void '+endpoint+'(){')[1][:40]
assert 'd["password"].as<String>()!=getCfg().adminPass' in net
assert 'WiFi.scanNetworks(true' in net
print('Network 1.8.3 host policy and endpoint guard checks passed.')
