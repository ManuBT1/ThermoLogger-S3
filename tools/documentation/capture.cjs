const fs=require('fs');
const path=require('path');
const {pathToFileURL}=require('url');
const {chromium}=require('playwright');
const root=path.resolve(__dirname,'../..');
const docs=path.join(root,'docs');
const shots=path.join(docs,'screenshots');
const fixture=fs.readFileSync(path.join(root,'tests/browser_fixture.html'),'utf8');
const source=fs.readFileSync(path.join(root,'include/web_ui.h'),'utf8');
const html=source.slice(source.indexOf('<!doctype'),source.lastIndexOf('</html>')+7);
let mock=fixture.slice(fixture.indexOf('<script>')+8,fixture.indexOf('</script>'));
mock=mock.replace("trace:'<img src=x onerror=bad()>'","trace:'SDMMC ESPS3 RE:1.0: Mount OK; Schreib-/Lesetest OK'");
const enhancement=`
Object.assign(config,{measure:5,alarmDelay:5,volume:1,target:6,cop:3,airWarn:2,airFrost:0,waterWarn:4,waterCritical:2,waterFrost:0.5,waterHyst:0.5,airHyst:1,offH:0,humidity:false,rgb:true,ntp:true,ota:false,mqtt:false,predAlarm:true,name:'ThermoLogger-S3',mode:'ap',ssid:'',broker:'',mqttUser:'',topic:'thermologger',port:1883,spiClk:12,spiMiso:13,spiMosi:11,spiCs:10});
config.extraSensors[0]={enabled:true,bus:0,name:'Technikraum',rom:r3,offset:0};
const demoEpoch=Date.parse('2026-12-10T07:00:00Z')/1000;
rtc.epoch=demoEpoch;
const originalStatus=status;
status=()=>({...originalStatus(),name:'ThermoLogger-S3',epoch:demoEpoch,day:'2026-12-10',heatCapacity:1.163,trend6:-0.08,trend24:-0.06,volume:1,target:6,cop:3,k:null,uptime:86400});
const originalFetch=window.fetch;
window.fetch=async(url,options={})=>{
 if(url.startsWith('/api/history')){let start=demoEpoch-7*3600;let points=Array.from({length:43},(_,i)=>[start+i*600,12.86-i*0.56/42,4.2+0.9*i/42+0.3*Math.sin(i/6)]);let data={from:start,to:demoEpoch,step:600,points};return {ok:true,status:200,json:async()=>data};}
 if(url==='/api/files'){return {ok:true,status:200,json:async()=>['2026-12-08','2026-12-09','2026-12-10']};}
 return originalFetch(url,options);
};
`;
const demo=html.replace('<script>',`<script>${mock}\n${enhancement}</script><script>`);
fs.writeFileSync(path.join(docs,'screenshot-demo.html'),demo);
(async()=>{
 const browser=await chromium.launch({headless:true,...(process.env.THERMOLOGGER_BROWSER_CHANNEL?{channel:process.env.THERMOLOGGER_BROWSER_CHANNEL}:{})});
 const page=await browser.newPage({viewport:{width:900,height:1000},deviceScaleFactor:1.7});
 const errors=[];page.on('pageerror',e=>errors.push(String(e)));
 await page.goto(pathToFileURL(path.join(docs,'screenshot-demo.html')).href);
 await page.waitForFunction(()=>document.querySelector('#extraTiles').textContent.includes('Technikraum'));
 await page.evaluate(()=>chart());
 fs.mkdirSync(shots,{recursive:true});
 async function shot(name,locator){await locator.screenshot({path:path.join(shots,name+'.png')});}
 await shot('01-dashboard',page.locator('#dash'));
 await page.locator('[data-tab=sensors]').click();
 await page.waitForSelector('#sensor_extra0_name');
 await page.locator('#sensors details').evaluate(el=>el.open=true);
 await shot('02-sensors-found',page.locator('#sensors > article'));
 await shot('03-extra-sensor',page.locator('#sensorCards > article').filter({has:page.locator('#sensor_extra0_name')}));
 await page.locator('[data-tab=system]').click();
 await page.waitForFunction(()=>document.querySelector('#sdHardware').textContent.includes('Bereit'));
 await shot('04-sd',page.locator('#system > article').filter({has:page.locator('#sdHardware')}));
 await shot('05-led',page.locator('#system > article').filter({has:page.locator('#ledHardware')}));
 await shot('06-rtc',page.locator('#system > article').filter({has:page.locator('#rtcDetails')}));
 await page.locator('[data-tab=settings]').click();
 await page.waitForSelector('#cfg_sdMode');
 const a=await page.locator('#fields > h2').nth(0).boundingBox();
 const b=await page.locator('#fields > .formgrid').nth(1).boundingBox();
 await page.screenshot({path:path.join(shots,'07-settings.png'),clip:{x:16,y:a.y,width:868,height:b.y+b.height-a.y+18}});
 await page.locator('[data-tab=files]').click();await page.locator('#refreshFiles').click();
 await shot('08-files',page.locator('#files'));
 await page.locator('[data-tab=analysis]').click();
 await shot('09-analysis',page.locator('#analysis'));
 fs.writeFileSync(path.join(shots,'capture-result.json'),JSON.stringify({errors,screenshots:fs.readdirSync(shots).filter(n=>n.endsWith('.png')),sourceCommit:'d8439b5eb21d98beaec287c4e6f20816778de783',data:'Simulierte Beispieldaten; keine Geräteaufnahme'},null,2));
 await browser.close();console.log(JSON.stringify({errors,files:fs.readdirSync(shots).filter(n=>n.endsWith('.png'))}));
})().catch(e=>{console.error(e);process.exit(1)});
