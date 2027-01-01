const assert=require('node:assert/strict'),vm=require('node:vm');
const js=require('fs').readFileSync('include/web_ui.h','utf8').split('<script>')[1].split('</script>')[0];
new vm.Script(js);
const code=js.slice(js.indexOf('async function exportRaw()'),js.indexOf('const groups=',js.indexOf('async function exportRaw()')));
let result;
const ctx={$:id=>({value:id==='exportFrom'?'a':'z'}),files:async()=>['old','partial','current'],range(){},msg(s,e){if(e)throw Error(s)},dt:{format:()=>''},save:(n,x)=>result=x,
fetch:async url=>{
 let n=url.includes('old')?0:url.includes('partial')?24:30;
 if(url.includes('calibration'))return {ok:n>0,status:n?200:404,text:async()=>'header\n1798000000'+';2.5;0.25;2.75'.repeat(n/3)+'\n'};
 return {ok:true,text:async()=>'time'+';x'.repeat(14)+'\n1798000000'+';2.75'.repeat(14)+'\n'};
}};
vm.runInNewContext(code+';exportRaw()',ctx).then(()=>{
 let lines=result.split('\n').map(l=>l.split(';'));
 assert.equal(lines.length,4);
 for(const l of lines)assert.equal(l.length,47);
 assert.equal(lines[0][46],'out_corrected_c');
 assert.equal(lines[1][3],'2,75');
 assert(lines[1].slice(17).every(x=>x===''));
 assert(lines[2].slice(41).every(x=>x===''));
 assert.deepEqual(lines[3].slice(-3),['2,5','0,25','2,75']);
 console.log('Legacy, 8-channel and 10-channel export passed');
}).catch(e=>{console.error(e);process.exitCode=1});
