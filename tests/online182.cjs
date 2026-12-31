const assert=require('node:assert/strict'),fs=require('node:fs'),vm=require('node:vm');
const ui=fs.readFileSync('include/web_ui.h','utf8');
const code=ui.slice(ui.indexOf('const onlineSources='),ui.indexOf('(()=>{\nconst stations='));
assert.ok(code.length>1000);
const listeners={}, cache=new Map(), elements={}, timers=new Map();
let now=1800000000000,id=0,calls=0,mode='ok',active=0,peak=0;
const ctx={
 Date:{now:()=>now},dateText:t=>String(t),fmt:String,
 state:{wifiConnected:false},navigator:{onLine:false},$:k=>elements[k]??={},
 localStorage:{getItem:k=>cache.get(k),setItem:(k,v)=>cache.set(k,v)},
 document:{addEventListener:(k,fn)=>listeners[k]=fn},
 window:{addEventListener:(k,fn)=>listeners[k]=fn},
 setTimeout:(fn,delay)=>{timers.set(++id,{fn,delay});return id},clearTimeout:k=>timers.delete(k),
 AbortController,
 fetch:async(url,{signal})=>{
  calls++;peak=Math.max(peak,++active);
  try{
   if(mode==='blocked')throw TypeError('secret URL should never be logged');
   if(mode==='timeout')await new Promise((_,no)=>signal.addEventListener('abort',()=>no(Error('aborted'))));
   return {ok:mode!=='http',status:503,json:async()=>[{value:0,time:now/1000}]};
  }finally{active--}
 }
};
vm.runInNewContext(code+`
const reg=name=>onlineJob(name,name+'Status',[name],[1],1800000,5400,s=>onlineRequest('https://example.test',s));
this.jobs=onlineSources;this.a=reg('a');this.b=reg('b');this.run=runOnline;this.log=onlineEvents;`,ctx);
const flush=()=>new Promise(r=>setImmediate(r));
(async()=>{
 ctx.a('one');ctx.b('two');await flush();
 assert.equal(calls,0);assert.match(elements.onlineNetwork.textContent,/offline/);
 ctx.navigator.onLine=true;listeners.online();ctx.a('one');ctx.b('two');await flush();
 assert.equal(calls,2);assert.equal(peak,1);assert.equal(elements.a.textContent,'0');
 assert.match(elements.onlineNetwork.textContent,/getrennt.*erreichbar/);
 mode='blocked';
 for(let i=0;i<32;i++){
  ctx.a('one');await flush();
  assert.equal(ctx.jobs[0].due-now,Math.min(900000,30000*2**i));
  await ctx.run();assert.equal(calls,3+i);
 }
 assert.equal(ctx.log.length,24);assert.doesNotMatch(JSON.stringify(ctx.log),/secret/);
 assert.equal(elements.a.textContent,'0');assert.match(elements.aTime.textContent,/Veraltet/);
 mode='http';ctx.a('one');await flush();assert.match(elements.aStatus.textContent,/HTTP 503/);
 mode='timeout';ctx.a('one');await flush();
 [...timers.values()].find(x=>x.delay===5000).fn();await flush();
 assert.match(elements.aStatus.textContent,/Zeitüberschreitung/);
 ctx.navigator.onLine=false;listeners.offline();ctx.a('new');assert.equal(elements.a.textContent,'—');
 ctx.navigator.onLine=true;mode='ok';listeners.online();await flush();
 assert.equal(ctx.jobs[0].errors,0);assert.equal(elements.a.textContent,'0');
 assert.doesNotMatch(elements.aTime.textContent,/Veraltet/);
 console.log('Online 1.8.2: offline, serialized recovery, backoff cap, staleness, HTTP/DNS/timeout, log bounds OK');
})().catch(err=>{console.error(err);process.exitCode=1});
