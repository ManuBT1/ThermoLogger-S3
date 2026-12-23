const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict'),path=require('node:path');
module.exports=async function(){
 const html=fs.readFileSync(path.join(__dirname,'../include/web_ui.h'),'utf8'),script=html.match(/<script>([\s\S]*?)<\/script>/)[1];new vm.Script(script);
 const ids=[...html.matchAll(/\bid="([^"]+)"/g)].map(x=>x[1]);assert.equal(new Set(ids).size,ids.length,'duplicate static IDs');const elements=new Map();
 class Element {
  constructor(tag='div'){this.tag=tag;this.children=[];this.dataset={};this.hidden=false;this.value='';this.checked=false;this.disabled=false;this.classList={toggle(){}};this.style={};this.clientWidth=600;this.width=600;this.height=280;this.textContent='';}
  set id(v){this._id=v;elements.set(v,this)}get id(){return this._id}
  append(...x){this.children.push(...x)}replaceChildren(...x){this.children=[...x]}
  setAttribute(k,v){this[k]=v}click(){if(this.onclick)return this.onclick({target:this})}
  insertRow(){const r=new Element('tr');r.insertCell=()=>{let c=new Element('td');r.append(c);return c};this.append(r);return r}
  querySelectorAll(){return this.id==='nav'?nav:[]}getBoundingClientRect(){return {width:600,height:280}}
  getContext(){return new Proxy({},{get:(_,key)=>key==='measureText'?()=>({width:20}):()=>{}})}
 }
 for(const id of ids){let e=new Element();e.id=id}
 const sections=['dash','analysis','reports','files','sensors','settings','system'].map(x=>elements.get(x));for(const e of sections)e.hidden=e.id!=='dash';
 const nav=sections.map(x=>{let b=new Element('button');b.dataset.tab=x.id;return b});
 const document={getElementById:id=>elements.get(id),createElement:tag=>new Element(tag),createTextNode:t=>({textContent:t}),querySelectorAll:q=>q==='main section'?sections:[]};
 const text=e=>(e.textContent||'')+e.children.map(x=>typeof x==='string'?x:text(x)).join(' ');
 function rom(serial){let a=[0x28,1,2,3,4,5,serial],crc=0;for(let n of a){for(let i=0;i<8;i++){let mix=(crc^n)&1;crc>>=1;if(mix)crc^=0x8c;n>>=1}}return [...a,crc].map(x=>x.toString(16).padStart(2,'0')).join('').toUpperCase()}
 const rw=rom(1),ra=rom(2),r3=rom(3),r4=rom(4);
 const found=[{bus:0,rom:rw,value:12.3},{bus:1,rom:ra,value:5.1},{bus:0,rom:r3,value:18.4}];
 const config={interval:10,sdMode:'auto',sdProfile:'auto',sdMHz:10,rgbPin:33,rgbType:'SK6812_RGB',rgbOrder:'GRB',rgbBrightness:32,waterName:'Wasser',airName:'Außenluft',waterEnabled:true,airEnabled:true,waterRom:'',airRom:'',offW:0,offA:0,extraSensors:Array.from({length:6},()=>({enabled:false,bus:0,name:'',rom:'',offset:0}))};
 const hardware={mode:'sdmmc',profile:'esps3_re10',ready:true,readWriteOK:true,clk:42,cmdMosi:39,d0Miso:41,cs:-1,mhz:10,card:'SDHC',cardBytes:8000000000,totalBytes:7900000000,usedBytes:1024,attempts:1,failures:0,tests:1,sdJobId:0,sdBusy:false,sdResult:'OK',error:'',lastError:'',trace:'<img src=x onerror=bad()>',rgbPin:33,rgbType:'SK6812_RGB',rgbOrder:'GRB',rgbBrightness:32,ledBusy:false,ledJobId:0,ledResult:'Noch kein Test'};
 const rtc={good:true,present:true,readable:true,valid:true,osf:false,eosc:false,ticking:1,pending:false,epoch:1796817600,deltaSeconds:0,sda:6,scl:7,address:'0x68',message:'RTC erreichbar, Zeit gültig und Uhr läuft',battery:'Batteriespannung nicht messbar'};
 function status(){return {...config,version:'1.0.3',name:'Test Logger',sd:true,epoch:0,day:'',source:'Browser',pending:0,lost:0,boots:1,uptime:10,heap:150000,flash:8388608,psram:0,apIP:'192.168.4.1',staIP:'0.0.0.0',alarms:[],water:config.waterEnabled?12.3:null,air:config.airEnabled?5.1:null,difference:7.2,humidityEnabled:false}}
 function sensors(){let extra=config.extraSensors.map((x,index)=>{let f=found.find(f=>f.bus===x.bus&&f.rom===x.rom);return {...x,index,value:x.enabled&&f?f.value+x.offset:null,error:f?'':'Nicht erreichbar'}});return {busy:false,result:found.length+' DS18B20 erkannt',waterRom:rw,airRom:ra,found:[...found],extra,channels:[{key:'water',bus:0,rom:config.waterRom||rw,name:config.waterName,enabled:config.waterEnabled},{key:'air',bus:1,rom:config.airRom||ra,name:config.airName,enabled:config.airEnabled},...extra.map(x=>({...x,key:'extra'+x.index}))]}}
 const requests=[];let rejectLED=false;
 const fetch=async(url,options={})=>{let body=options.body?JSON.parse(options.body):undefined;requests.push({url,body,method:options.method||'GET'});if(url==='/api/led/test'&&rejectLED)return {ok:false,status:409,text:async()=> 'LED-Test läuft bereits'};
  if(url==='/api/config'&&body)Object.assign(config,body);
  if(url==='/api/sd/test'||url==='/api/sd/reinit')hardware.sdBusy=true;if(url==='/api/rtc/test')rtc.pending=true;
  let data=url==='/api/status'?status():url==='/api/hardware'?hardware:url==='/api/sensors'?sensors():url==='/api/rtc'?rtc:url==='/api/config'&&!body?config:{queued:true,jobId:7,restart:false};return {ok:true,status:body?202:200,json:async()=>data,text:async()=>JSON.stringify(data)};
 };
 const context=vm.createContext({document,fetch,Node:Element,Intl,Date,Number,Math,JSON,Array,Object,String,Error,URL:{createObjectURL:()=> 'blob:test',revokeObjectURL(){}},Blob,confirm:()=>true,setTimeout:()=>0,setInterval:()=>0,window:{devicePixelRatio:1,addEventListener(){}}});
 vm.runInContext(script,context);await vm.runInContext('refresh()',context);assert(elements.get('connection').textContent.startsWith('SD bereit'));assert.equal(elements.get('extraTiles').children.length,0);
 await vm.runInContext('loadSensorManager()',context);assert(elements.has('sensor_extra0_name'),'third sensor not offered');assert(elements.get('sensor_extra0_status').textContent.includes('IO4'));assert.equal(elements.get('sensor_extra0_enabled').checked,false);
 elements.get('sensor_extra0_name').value='Technikraum';elements.get('sensor_extra0_enabled').checked=true;await elements.get('sensorForm').onsubmit({preventDefault(){}});
 let post=requests.findLast(r=>r.url==='/api/config'&&r.method==='POST');assert.equal(post.body.extraSensors[0].rom,r3);assert.equal(post.body.extraSensors[0].bus,0);assert.equal(post.body.extraSensors[0].enabled,true);assert.equal(elements.get('extraTiles').children.length,1);assert(text(elements.get('extraTiles')).includes('Technikraum'));
 await vm.runInContext('refreshSensors()',context);assert.equal(elements.get('extraTiles').children.length,1);
 elements.get('sensor_water_name').value='Pool';elements.get('sensor_air_name').value='Terrasse';elements.get('sensor_air_enabled').checked=false;await elements.get('sensorForm').onsubmit({preventDefault(){}});assert(text(elements.get('tiles')).includes('Pool'));assert(!text(elements.get('tiles')).includes('Terrasse'));
 const input=elements.get('sensor_extra0_name');input.value='Ungespeicherter Name';input.oninput();found.push({bus:1,rom:r4,value:7.2});await vm.runInContext('refreshSensors()',context);assert.strictEqual(elements.get('sensor_extra0_name'),input);assert.equal(input.value,'Ungespeicherter Name');await elements.get('reloadSensors').onclick();assert.equal(elements.get('sensor_extra0_name').value,'Technikraum');assert(elements.has('sensor_extra1_name'));
 const romInput=elements.get('sensor_extra0_rom');romInput.value=rw;romInput.onchange();assert.throws(()=>vm.runInContext('sensorPayload()',context),/mehreren aktiven/);await elements.get('reloadSensors').onclick();
 rtc.good=false;rtc.osf=true;rtc.message='OSF gesetzt: Zeit prüfen';await vm.runInContext('refreshRTC()',context);assert(elements.get('rtcState').textContent.includes('OSF'));assert.notEqual(elements.get('rtcBadge').textContent,'RTC: OK');await elements.get('rtcTest').onclick();assert(requests.some(r=>r.url==='/api/rtc/test'&&r.method==='POST'));
 await vm.runInContext('refreshHardware()',context);assert.equal(elements.get('sdTrace').textContent,hardware.trace);await elements.get('sdTest').onclick();assert.equal(elements.get('sdReinit').disabled,true);hardware.sdBusy=false;await elements.get('sdReinit').onclick();assert(requests.some(r=>r.url==='/api/sd/reinit'&&r.method==='POST'));
 rejectLED=true;await elements.get('ledTest').onclick();assert.equal(elements.get('message').className,'bad');
 await vm.runInContext('loadSettings()',context);await elements.get('configForm').onsubmit({preventDefault(){}});post=requests.findLast(r=>r.url==='/api/config'&&r.method==='POST');assert.equal(typeof post.body.sdMHz,'number');assert(!Object.hasOwn(post.body,'extraSensors'),'general settings overwrite sensor config');await elements.get('scanSensors').onclick();assert(requests.some(r=>r.url==='/api/sensors/scan'&&r.method==='POST'));
 assert.equal(post.body.displayOrder,'ABCDEFGHIJKLMNOPQRSTUVWXY');
 assert.equal(post.body.dashboard,33554431);
 vm.runInContext('layout[0].dash=false;layout[1].stats=false',context);
 assert.equal(vm.runInContext('layoutBody().dashboard',context),33554430);
 assert.equal(vm.runInContext('layoutBody().statistics',context),262141);
 vm.runInContext('state.dashboard=1024;state.dhtIn=true;state.inside="Innen";state.channels=[0,0,0,0,0,0,22];displayTiles()',context);
 assert.equal(elements.get('tiles').children.length,1);
 assert.equal(elements.get('tiles').children[0].children[0].textContent,'Innen · Temperatur');
 elements.get('reportStart').value='08:15';elements.get('reportStop').value='11:45';
 await vm.runInContext('getReport()',context);
 assert(requests.some(r=>r.url.includes('fromTime=08%3A15&toTime=11%3A45')));
 return 'web_ui_test: OK (third sensor IO4 adoption/name/enable/dashboard, primary names/off, dirty edits preserved, duplicate guard, RTC warning/test, SD/LED regression, general settings isolation)';
};
if(require.main===module)module.exports().then(console.log).catch(e=>{console.error(e);process.exitCode=1});
