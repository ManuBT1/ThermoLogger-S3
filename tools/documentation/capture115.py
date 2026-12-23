from playwright.sync_api import sync_playwright
from pathlib import Path
src=Path('include/web_ui.h').read_text()
html=src[src.index('<!doctype'):src.rindex('</html>')+7]
mock=Path('docs/screenshot-demo.html').read_text().split('<script>')[1].split('const demoEpoch')[0]
mock+="""
const t=Date.parse('2026-12-23T17:00:00Z')/1000;
rtc.epoch=t;hardware.usedBytes=250000000;
Object.assign(config,{offW:0.25,waterRom:rw,airRom:ra,mode:'both',dashboard:262163,statistics:3,dhtIn:true,inside:'Keller',outside:'Garten',webOta:true});
const old=status,orig=window.fetch,sen=sensors;
sensors=()=>{let s=sen();s.channels.forEach(x=>x.online=x.enabled);return s};
status=()=>({...old(),version:'1.1.5',water:12.55,air:5.1,difference:7.45,name:'ThermoLogger-S3',epoch:t,day:'2026-12-23',lastSaved:t,heatCapacity:1.163,trend6:-0.08,trend24:-0.06,volume:1,critical:2,target:6,cop:3,k:0.009,modelN:20,mae:0.16,uptime:720000,rtc:true,source:'RTC',fresh:true,wifiConnected:true,wifiChannel:6,wifiRssi:-58,sdFreeBytes:7650000000,sdTotalBytes:7900000000,staIP:'192.168.40.50',probes:['Technikraum','','','','',''],channels:[18.4,null,null,null,null,null,16.2,58,7.9,8,null,null,null,null]});
window.fetch=async(url,o)=>{
let d;
if(url.startsWith('/api/history')){let start=t-64800;d={from:start,to:t,step:600,points:Array.from({length:109},(_,i)=>[start+i*600,13.94-1.39*i/108+0.07*Math.sin(i*Math.PI/18),5.1+2.6*Math.sin((i-60)*Math.PI/48)+0.13*Math.sin(i*Math.PI/6),null])}}
else if(url==='/api/curves')d={selected:[0,1],hidden:[]};
else if(url==='/api/files')d=['2026-12-20','2026-12-21','2026-12-22','2026-12-23'];
else if(url.startsWith('/api/day'))d={day:'2026-12-22',rows:144,hours:24,coverageW:100,coverageA:100,water:14.6,air:4.7,wmin:13.9,wmax:15.3,amin:1.4,amax:8.2,frostHours:0,frostDegree:0,delta:-1.35,energy:-1.57,power:-0.066,volume:1,energySpanHours:23.83,complete:true};
else if(url.includes('readiness'))d={safeWebOtaReady:true,knownLoader:true,firmware:'1.1.5'};
else return orig(url,o);
return new Response(JSON.stringify(d),{headers:{'Content-Type':'application/json'}});
};
"""
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path='/usr/bin/google-chrome',args=['--no-sandbox'])
 p=b.new_page(viewport={'width':1100,'height':1800},locale='de-DE',timezone_id='Europe/Berlin')
 p.on('pageerror',lambda e: print('ERROR',e))
 p.route('**/*',lambda route:route.fulfill(content_type='text/html',body=html))
 p.add_init_script('(()=>{'+mock+'})();')
 p.goto('http://localhost/');p.wait_for_timeout(500)
 def shot(n,y=0,h=690):
  p.screenshot(path='shots/'+n+'.jpg',type='jpeg',quality=92,clip=dict(x=0,y=y,width=1100,height=h))
 def tab(n):
  p.click('[data-tab='+n+']');p.wait_for_timeout(220);p.evaluate('scrollTo(0,0)')
  print(n,p.locator('body').inner_text()[:170],p.locator('#message').inner_text())
 def frame(num,sel):
  p.evaluate("scrollTo(0,0)")
  r=p.locator(sel).first.bounding_box()
  shot(num,0,int(r['y']+r['height']+6))
 tab('dash');frame('01','#dash article:last-child')
 p.locator('#moreCharts').click(timeout=2000);p.wait_for_timeout(250);p.locator('#dash article:last-child').first.screenshot(type='jpeg',path='shots/02.jpg',quality=92)
 for i,n in enumerate(['sensors','reports','analysis','files','system','settings'],3):
  tab(n)
  if i==6: p.click('#refreshFiles');p.wait_for_timeout(200)
  if i==4:
   p.fill('#reportDate','2026-12-22');p.click('#loadReport');p.wait_for_timeout(200)
  frame('0'+str(i),'.sensor-card >> nth=2' if i==3 else '#'+n+' article')
  if i==7:
   print(p.locator('#system h2').all_inner_texts())
   p.locator('#sdHardware').locator('xpath=ancestor::article').first.screenshot(type='jpeg',path='shots/09.jpg',quality=92)
   p.locator("#rtcDetails").locator("xpath=ancestor::article").first.screenshot(type='jpeg',path="shots/10.jpg",quality=92)
  Path("shots/"+n+".txt").write_text(p.locator("body").inner_text())
 b.close()
