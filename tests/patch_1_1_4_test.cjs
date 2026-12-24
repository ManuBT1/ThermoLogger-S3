'use strict';
const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict');
const main=fs.readFileSync('src/main.cpp','utf8');
const ota=fs.readFileSync('include/ota_runtime.h','utf8');
const curves=fs.readFileSync('include/curve_web.h','utf8');
const html=fs.readFileSync('include/web_ui.h','utf8');
const script=html.match(/<script>([\s\S]*?)<\/script>/)?.[1];
assert(script,'Embedded browser script missing');
new vm.Script(script,{filename:'thermologger-1.1.4.js'});
assert(main.includes('VERSION[]="1.1.7"'));
for(const path of [
  'web.on("/api/curves",HTTP_GET,curvesGet)',
  'web.on("/api/curves",HTTP_POST,curvesPost)',
  'handleWeb();', 'serviceTrial();'
])assert(main.includes(path),`Missing firmware integration: ${path}`);
assert.match(main, /void loop\(\)\{[^}]*handleWeb\(\);.*?serviceTrial\(\);/s);
assert(main.includes('prefs.getString("config","")!=out'),'NVS config must be read back');
assert(ota.includes('if(!healthy()){trialHealthySince=0;return;}'),'Unhealthy firmware must never be confirmed');
assert(ota.includes('uint32_t(now-trialHealthySince)<5000'),'Health must persist before confirmation');
assert(ota.includes('esp_ota_mark_app_valid_cancel_rollback()'),'Explicit OTA validation required');
assert(ota.includes('if(deadline)esp_timer_stop(deadline)'),'Cancel rollback timer only after approval');
assert(ota.includes('trial=false'),'Clear trial only after confirmation');
assert(curves.includes('prefs.putString("curves",payload)'),'Persistent device setting required');
assert(curves.includes('prefs.getString("curves","")!=payload'),'NVS readback check required');
assert(curves.includes('if((hidden&~selected)!=0)'),'Hidden series must be selected');
assert(script.includes("await api('/api/config');for(const key of ['offW','offA'])"),'Sensor correction readback required');

const initializer=script.match(/let selectedCurves=null,[\s\S]*?(?=\nfunction curveIds\()/)?.[0];
assert(initializer,'Persistent graph init/loader missing');
const stored={selected:[0,1,4],hidden:[4]},messages={curveNote:{textContent:''}};
const localStorage={getItem:()=>null,setItem(){}};
let writes=0;
const api=async(url,data)=>{
  assert.equal(url,'/api/curves');
  if(data){writes++;stored.selected=data.selected;stored.hidden=data.hidden;return data;}
  return {selected:stored.selected,hidden:stored.hidden};
};
const context=vm.createContext({localStorage,JSON,Array,Number,Set,api,$:id=>messages[id]});
vm.runInContext(initializer,context);
(async()=>{
  await vm.runInContext('loadSavedCurves()',context);
  assert.deepEqual(Array.from(vm.runInContext('selectedCurves',context)),[0,1,4]);
  assert.deepEqual(Array.from(vm.runInContext('hiddenCurves',context)),[4]);
  vm.runInContext('selectedCurves=new Set([0,1,5]);hiddenCurves=new Set([5]);persistCurves()',context);
  await vm.runInContext('curveSaveQueue',context);
  assert.equal(writes,1);
  assert.deepEqual(JSON.parse(JSON.stringify(stored)),{selected:[0,1,5],hidden:[5]});
  vm.runInContext('selectedCurves=null;hiddenCurves.clear()',context);
  await vm.runInContext('loadSavedCurves()',context);
  assert.deepEqual(Array.from(vm.runInContext('selectedCurves',context)),[0,1,5]);
  assert.deepEqual(Array.from(vm.runInContext('hiddenCurves',context)),[5]);
  console.log('1.1.4 regression tests PASS: version, health-gated rollback, NVS storage and browser reload');
})().catch(e=>{console.error(e);process.exitCode=1});
