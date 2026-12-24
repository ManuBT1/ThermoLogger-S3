const assert=require('node:assert/strict'),vm=require('node:vm');
const js=require('node:fs').readFileSync('include/web_ui.h','utf8');
const env={fmt:x=>x.toFixed(2).replace('.',',')};
for(const name of ['legendLabel','sensorRows','replacementOptions','loadReplacements']){
 const start=js.indexOf('function '+name+'(');
 vm.runInNewContext((name==='loadReplacements'?'async ':'')+js.slice(start,js.indexOf('\n}',start)+2),env);
}
assert.equal(env.legendLabel(['Vorlauf','°C',0]),'Vorlauf · 0,00 °C');
assert.equal(env.legendLabel(['Rücklauf','°C',null]),'Rücklauf · —');
const cfg={waterName:'Vorlauf',extraSensors:[{rom:'CC',bus:0,name:'Keller',enabled:true}]};
const found=[{rom:'DD',bus:1},{rom:'AA',bus:1},{rom:'CC',bus:1}];
for(const scan of [found,found.slice().reverse()]){
 const rows=env.sensorRows(cfg,{waterRom:'AA',airRom:'BB',found:scan});
 assert.equal(rows[0].number,1);assert.equal(rows[0].bus,1);
 assert.equal(rows[1].bound,'BB');assert.equal(rows[1].number,2);
 assert.equal(rows[2].name,'Keller');assert.equal(rows[2].number,3);
 assert.deepEqual(env.replacementOptions(rows,scan),[found[0]]);
}
env.fetch=async()=>({ok:true,text:async()=>'header\n123;3;8;2800000000000000;2800000000000001\n124;4;1;AA;B'});
const data={from:120,to:150};
env.loadReplacements(data).then(()=>{assert.equal(data.swaps.length,1);assert.equal(data.swaps[0].number,8);console.log('Legend, bus changes, offline slot, spare probe, CSV OK')});
