const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict');
const page=fs.readFileSync('include/public_dashboard.h','utf8');
const routes=fs.readFileSync('include/portal.h','utf8');
const main=fs.readFileSync('src/main.cpp','utf8');
for(const path of ['/generate_204','/gen_204','/hotspot-detect.html','/connecttest.txt','/ncsi.txt'])assert(routes.includes('"'+path+'"'));
assert(routes.includes('web.on("/",HTTP_GET,publicDashboard)'));
assert(main.includes('web.on("/admin",HTTP_GET,[]{if(!portalRedirect()&&auth())'));
assert(!/Pass|ssid|auth\(/.test(page.split('void publicValues()')[1]));
const js=page.match(/<script>([\s\S]*?)<\/script>/)[1],dom={},calls=[];
const env={AbortController,document:{getElementById:id=>dom[id]??={}},setTimeout(){},clearTimeout(){},
 fetch:async url=>{calls.push(url);return {ok:true,json:async()=>({air:0,water:10.4,age:123})}}};
(async()=>{await vm.runInNewContext(js,env);
assert.deepEqual(calls,['/api/public']);assert.equal(dom.air.textContent,'0,0 °C');
assert.equal(dom.rh.textContent,'–');assert.match(dom.info.textContent,/veraltet/);
env.fetch=async()=>{throw Error()};await env.refresh();assert.match(dom.info.textContent,/unterbrochen/);
console.log('Public dashboard simulation OK')})();
