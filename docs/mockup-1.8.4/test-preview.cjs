const fs=require('fs'),vm=require('vm'),assert=require('assert/strict'),path=require('path');
let time=0,id=0,callbacks={},events={},modules={},nexts={};
class Clock extends Date{static now(){return time}}
const ctx={S:{scenario:'normal',tab:'network'},window:{},Date:Clock,TextEncoder,performance:{now:()=>time},register:(n,fn)=>modules[n]=fn,render(){},esc:s=>String(s??'').replace(/[&<>"']/g,x=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[x])),document:{getElementById:()=>null,addEventListener:(n,f)=>(events[n]??=[]).push(f)},setInterval:(f)=>{callbacks[++id]=f;return id},clearInterval:i=>delete callbacks[i],setTimeout:(f,ms)=>{nexts[++id]={f,at:time+ms};return id},clearTimeout:i=>delete nexts[i]};
vm.createContext(ctx);
for(const n of ['network','ota','diagnostics'])vm.runInContext(fs.readFileSync(path.join(__dirname,n+'.js'),'utf8'),ctx);
function scenario(s){ctx.S.scenario=s;for(const f of events.scenariochange||[])f();}
function tick(ms,step=100){for(let i=0;i<ms;i+=step){time+=step;for(const f of Object.values(callbacks))f();for(const [i,t] of Object.entries(nexts))if(t.at<=time){delete nexts[i];t.f()}}}
const n=ctx.window.N184,o=ctx.window.otaDemo,d=ctx.window.Diag184;
for(const s of ['normal','offline','nowifi','badpass','dhcp','conflict','dns','source','apota','lanota','abort','recovery']){
 scenario(s);for(const [key,f] of Object.entries(modules)){const html=f();assert(html.length>1000,key+' '+s);}
 const r=d.getReport();assert.equal(r.simulation,true);assert.equal(r.diagnosis.length,13);assert(!('networkDetails' in r.wifi));assert(!JSON.stringify(r).includes('192.168.'));
}
scenario('dhcp');modules.network();n.diagnose();tick(1400);assert.equal(n.report().steps.length,13);assert(n.report().steps.some(x=>x.status==='bad'));assert.match(modules.network(),/DHCP/);
scenario('normal');modules.network();n.scan();tick(7500,1000);assert.match(modules.network(),/OnePlus Hotspot/);assert.match(modules.network(),/2,4 GHz/);
n.set('password','********');n.test();assert.match(modules.network(),/Sternchen/);n.set('password','DemoPass123');n.test();tick(2000);assert.match(modules.network(),/Einstellungen gespeichert/);assert(!modules.network().includes('DemoPass123'));
scenario('apota');assert(!o.status().staPaused);o.activate();assert(o.status().staPaused);assert.equal(d.getReport().wifi.staLinked,false);assert.equal(d.getReport().ota.mode,'Aktiv');o.cancel();assert.equal(d.getReport().wifi.staLinked,true);
scenario('lanota');o.activate();assert.equal(d.getReport().wifi.apEnabled,false);o.cancel();assert.equal(d.getReport().wifi.apEnabled,true);
scenario('normal');d.set('advanced',true);assert(d.getReport().wifi.networkDetails);d.set('advanced',false);assert(!d.getReport().wifi.networkDetails);d.set('psram',false);assert.equal(d.getReport().storage.bufferCapacitySeconds,48*300);d.set('sd','missing');assert.equal(d.getReport().storage.ready,false);
console.log('Preview: all 12 scenarios, diagnostics, password masking, scan, interface state and redacted report OK (simulation)');
