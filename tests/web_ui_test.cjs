const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict'),path=require('node:path');
module.exports=async function(){
 const html=fs.readFileSync(path.join(__dirname,'../include/web_ui.h'),'utf8');
 const script=html.match(/<script>([\s\S]*?)<\/script>/)[1];new vm.Script(script);
 const ids=[...html.matchAll(/\bid="([^"]+)"/g)].map(x=>x[1]);assert.equal(new Set(ids).size,ids.length,'duplicate static IDs');
 const elements=new Map();
 class Element {
  constructor(tag='div'){this.tag=tag;this.children=[];this.dataset={};this.hidden=false;this.value='';this.checked=false;this.disabled=false;this.classList={toggle(){}};this.style={};this.clientWidth=600;this.width=600;this.height=280;this.textContent='';}
  set id(v){this._id=v;elements.set(v,this)}get id(){return this._id}
  append(...x){this.children.push(...x)}replaceChildren(...x){this.children=[...x]}
  setAttribute(k,v){this[k]=v}click(){if(this.onclick)return this.onclick({target:this})}
  insertRow(){const r=new Element('tr');r.insertCell=()=>{let c=new Element('td');r.append(c);return c};this.append(r);return r}
  querySelectorAll(){return this.id==='nav'?nav:[]}
  getBoundingClientRect(){return {width:600,height:280}}
  getContext(){return new Proxy({},{get:(_,key)=>key==='measureText'?()=>({width:20}):()=>{}})}
 }
 for(const id of ids){const e=new Element();e.id=id}
 const sections=['dash','analysis','reports','files','settings','system'].map(x=>elements.get(x));for(const e of sections)e.hidden=e.id!=='dash';
 const nav=sections.map(x=>{let b=new Element('button');b.dataset.tab=x.id;return b});
 const document={getElementById:id=>elements.get(id),createElement:tag=>new Element(tag),createTextNode:t=>({textContent:t}),querySelectorAll:q=>q==='main section'?sections:[]};
 const status={version:'1.0.2',name:'Test Logger',sd:true,epoch:0,day:'',source:'Browser',pending:0,lost:0,boots:1,uptime:10,heap:150000,flash:8388608,psram:0,apIP:'192.168.4.1',staIP:'0.0.0.0',alarms:[],water:10,air:3,difference:7,humidityEnabled:false};
 const hardware={mode:'sdmmc',profile:'esps3_re10',ready:true,readWriteOK:true,clk:42,cmdMosi:39,d0Miso:41,cs:-1,mhz:10,card:'SDHC',cardBytes:8000000000,totalBytes:7900000000,usedBytes:1024,attempts:1,failures:0,tests:1,sdJobId:0,sdBusy:false,sdResult:'OK',error:'',lastError:'',trace:'<img src=x onerror=bad()>',rgbPin:33,rgbType:'SK6812_RGB',rgbOrder:'GRB',rgbBrightness:32,ledBusy:false,ledJobId:0,ledResult:'Noch kein Test'};
 const sensors={busy:false,jobId:0,result:'3 DS18B20 erkannt',waterRom:'280102030405069E',airRom:'2801020304050780',found:[{bus:0,rom:'280102030405069E'}],extra:[{index:0,enabled:true,name:'Beckenrand',bus:0,rom:'2801020304050780',value:8.5,error:''}]};
 const config={interval:10,sdMode:'auto',sdProfile:'auto',sdMHz:10,rgbPin:33,rgbType:'SK6812_RGB',rgbOrder:'GRB',rgbBrightness:32,waterRom:'',airRom:'',extraSensors:Array.from({length:6},()=>({enabled:false,bus:0,name:'',rom:'',offset:0}))};
 const requests=[];let rejectLED=false;
 const fetch=async(url,options={})=>{
  let body=options.body?JSON.parse(options.body):undefined;requests.push({url,body,method:options.method||'GET'});
  if(url==='/api/led/test'&&rejectLED)return {ok:false,status:409,text:async()=> 'LED-Test läuft bereits'};
  let data=url==='/api/status'?status:url==='/api/hardware'?hardware:url==='/api/sensors'?sensors:url==='/api/config'&&!body?config:{queued:true,jobId:7,restart:false};
  if(url==='/api/sd/test'||url==='/api/sd/reinit')hardware.sdBusy=true;
  return {ok:true,status:body?202:200,json:async()=>data,text:async()=>JSON.stringify(data)};
 };
 const context=vm.createContext({document,fetch,Intl,Date,Number,Math,JSON,Array,Object,String,Error,URL:{createObjectURL:()=> 'blob:test',revokeObjectURL(){}},Blob,confirm:()=>true,setTimeout:()=>0,setInterval:()=>0,window:{devicePixelRatio:1,addEventListener(){}}});
 vm.runInContext(script,context);await vm.runInContext('refresh()',context);
 assert(elements.get('connection').textContent.startsWith('SD bereit'));
 assert.equal(elements.get('extraTiles').children.length,1);
 await vm.runInContext('refreshSensors()',context);assert.equal(elements.get('extraTiles').children.length,1,'live tiles duplicated');
 await vm.runInContext('refreshHardware()',context);assert.equal(elements.get('sdTrace').textContent,hardware.trace);
 await elements.get('sdTest').onclick();assert(requests.some(r=>r.url==='/api/sd/test'&&r.method==='POST'));assert.equal(elements.get('sdReinit').disabled,true);
 hardware.sdBusy=false;await elements.get('sdReinit').onclick();assert(requests.some(r=>r.url==='/api/sd/reinit'&&r.method==='POST'));
 await elements.get('ledTest').onclick();assert(requests.some(r=>r.url==='/api/led/test'&&r.method==='POST'));
 rejectLED=true;await elements.get('ledTest').onclick();assert.equal(elements.get('message').className,'bad');assert.equal(elements.get('message').textContent,'LED-Test läuft bereits');
 await vm.runInContext('loadSettings()',context);assert.equal(elements.get('cfg_sdMode').value,'auto');assert.equal(elements.get('extra_5_offset').value,0);
 await elements.get('configForm').onsubmit({preventDefault(){}});let post=requests.findLast(r=>r.url==='/api/config'&&r.method==='POST');assert.equal(typeof post.body.sdMHz,'number');assert.equal(typeof post.body.rgbPin,'number');assert.equal(post.body.extraSensors.length,6);assert.equal(post.body.extraSensors[0].enabled,false);
 await elements.get('scanSensors').onclick();assert(requests.some(r=>r.url==='/api/sensors/scan'&&r.method==='POST'));
 return 'web_ui_test: OK (syntax, IDs, rendering with mocked DOM/API, SD/LED/scan POST, 409 error, config serialization, no duplicate live tiles)';
};
if(require.main===module)module.exports().then(console.log).catch(e=>{console.error(e);process.exitCode=1});
