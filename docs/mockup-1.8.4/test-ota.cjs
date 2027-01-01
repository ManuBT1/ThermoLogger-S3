/* Host-only test of the actual 1.8.4 OTA prototype and its simulated timer. */
const fs=require('fs'),vm=require('vm'),assert=require('assert'),path=require('path');
let page,clock=0, callbacks={},id=0;
const ctx={
 S:{scenario:'normal'},window:{},register:(n,fn)=>{assert.equal(n,'ota');page=fn},
 clearInterval:i=>delete callbacks[i],setInterval:f=>{callbacks[++id]=f;return id},
 performance:{now:()=>clock},render(){page()},esc:s=>String(s).replace(/[&<>"']/g,x=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[x])),
 document:{getElementById(id){return id==='otaDemoRoot'?{}:null;}}
};
vm.createContext(ctx);vm.runInContext(fs.readFileSync(path.join(__dirname,'ota.js'),'utf8'),ctx);
const d=ctx.window.otaDemo;
function tick(ms){for(let i=0;i<ms;i+=200){clock+=200;for(const f of Object.values(callbacks))f()}}
for (const sc of ['normal','offline','nowifi','badpass','dhcp','conflict','dns','source','apota','lanota','abort','recovery']) {
 ctx.S.scenario=sc;assert(page().includes('Firmware und Updates'));
}
ctx.S.scenario='normal';page();d.activate();assert(page().includes('120 s'));tick(120000);assert(page().includes('Wartezeit abgelaufen'));
d.activate();d.doSample();d.upload();tick(10000);assert(page().includes('24 h Bewährung'));d.trial(false);assert(page().includes('Automatischer Rückfall'));
d.activate();d.doSample();d.upload();tick(10000);d.trial(true);assert(page().includes('Firmware bestätigt'));
ctx.S.scenario='abort';page();d.activate();d.doSample();d.upload();tick(30000);assert(page().includes('Übertragungsstillstand'));
ctx.S.scenario='lanota';page();d.activate();assert(page().includes('⏸ Pausiert'));d.cancel();assert(page().includes('Normalbetrieb wiederhergestellt'));
for (const [mode,expected] of [['checksum','SHA-256 stimmt nicht'],['image','Inkompatibles'],['space','Zu wenig OTA'],['backup','Konfigurationssicherung konnte nicht']]){
 d.activate();d.doSample();d.failure(mode);d.upload();tick(10000);assert(page().includes(expected));
}
console.log('OTA prototype checks: scenarios, 120s expiry, validation errors, success, failure, 24h and stalled upload passed');
