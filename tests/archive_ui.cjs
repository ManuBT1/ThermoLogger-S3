const assert=require('node:assert/strict'),fs=require('node:fs'),vm=require('node:vm');
const html=fs.readFileSync('include/web_ui.h','utf8');
assert.match(html,/<form action="\/api\/archive" method="get"[^>]*>[\s\S]*?name="year"[\s\S]*?name="level"/);
for(const level of ['ten','raw','day','month','year'])assert.ok(html.includes('value="'+level+'"'));
const el={archiveYear:{options:[],add(o){this.options.push(o)}},archiveRefresh:{},archiveCleanup:{dataset:{}},archiveStatus:{},archiveMemory:{}};
let cleanup=false,confirm=false,requests=[],fail=false;
const context={$:id=>el[id],Date:class{getFullYear(){return 2027}},Option:function(text,value){this.value=value},confirm:()=>confirm,
 api:async url=>{assert.equal(url,'/api/archive/status');if(fail)throw Error('offline');return {cleanup,usedPct:95,paused:true,freeHeap:85000,largest:51000,lost:3,errors:4}},
 fetch:async(url,params)=>{assert.equal(url,'/api/archive/cleanup');assert.equal(params.method,'POST');const action=params.headers['X-Thermo'];requests.push(action);cleanup=action==='enable';return {ok:true}}};
vm.runInNewContext(html.slice(html.indexOf('async function archiveStatus('),html.indexOf('function showTab(tab)')),context);
(async()=>{
 await context.openArchive();await context.openArchive();
 assert.deepEqual(el.archiveYear.options.map(o=>o.value),['2026','2024','2022','2020']);
 assert.match(el.archiveStatus.textContent,/pausiert.*95 %/);
 assert.match(el.archiveMemory.textContent,/Verlorene Messungen 3/);
 await el.archiveCleanup.onclick();assert.equal(requests.length,0);
 confirm=true;await el.archiveCleanup.onclick();assert.match(el.archiveStatus.textContent,/aktiv/);
 await el.archiveCleanup.onclick();assert.deepEqual(requests,['enable','disable']);
 fail=true;await el.archiveRefresh.onclick();assert.equal(el.archiveCleanup.disabled,true);
 assert.match(el.archiveStatus.textContent,/offline/);
 console.log('Archive UI passed');
})().catch(e=>{console.error(e);process.exitCode=1});
