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
const fn=js.slice(js.indexOf('function derived('),js.indexOf('async function additional('));
const derived=vm.runInNewContext(fn+';derived');
const windowRows=[];
for(let n=0;n<5;n++){
 const row=[3600*n,10,20+n,8,0,0,0,0,50,0,120,120,120,120,2];
 assert.equal(derived(18,row,[]),12+n);
 assert.equal(derived(19,row,[]),2.326);
 const slope=derived(20,row,windowRows);
 if(n>=3)assert.equal(slope,1);
 else assert(Number.isNaN(slope));
 assert(derived(22,row,[])>4);
 assert(derived(24,row,[])>0);
}
const scope={state:{},selectedCurves:new Set([0,5]),hiddenCurves:new Set([5]),ordered:()=>[0,1,5],metricsFor:()=>Array(25).fill(['','','',true]),visible:()=>true,solo:null,soloHidden:false};
vm.runInNewContext(['curveIds','isHidden'].map(name=>js.match(new RegExp('function '+name+'\\([^)]*\\)\\{[^}]*\\}'))[0]).join('\n'),scope);
for(let id=0;id<25;id++){
 scope.solo=id;
 assert.deepEqual([...scope.curveIds()],[id]);
 assert(!scope.isHidden(id));
}
scope.solo=null;assert.deepEqual([...scope.curveIds()],[0,5]);assert(scope.isHidden(5));
console.log('25 individual curves, derived values and saved selection OK');
const axes=vm.runInNewContext(js.slice(js.indexOf('function curveAxes('),js.indexOf('function redrawCurves('))+';curveAxes');
const mixed=axes(['g/m³','%','°C','%','hPa'].map(unit=>({unit})),[[1,8,35,-6,77,1020],[2,9,null,1,80,1030]]);
assert.equal(mixed.map(x=>x.unit).join(','),'°C,%,g/m³,hPa');
assert.equal(mixed[1].lo,0);assert.equal(mixed[1].hi,100);assert.equal(mixed[1].count,2);
assert(mixed[0].lo< -6&&mixed[0].hi<3&&mixed[2].hi<10&&mixed[3].lo>1000);
console.log('Independent scales and shared relative humidity axis OK');
