import http from 'node:http';
const stations=['hollfeld-24240503','guentersthal-24222002','pettstadt-24208806'];
const metrics=['wassertemperatur','abfluss','wasserstand'];
const hourBerlin=new Intl.DateTimeFormat('en-GB',{timeZone:'Europe/Berlin',hour:'2-digit',hourCycle:'h23'});
function parseRow(html){
 const clean=html.replace(/<script\b[^>]*>[\s\S]*?<\/script>/gi,' ').replace(/<[^>]*>/g,' ').replace(/&nbsp;|&#160;|&#8239;/gi,' ').replace(/\s+/g,' ');
 const rows=clean.matchAll(/(\d{2})\.(\d{2})\.(\d{4}) (\d{1,2}):(\d{2})(?::\d\d)?(?: Uhr)?\s*\|?\s*(-?\d+(?:[,.]\d+)?)(?![\d.:])/g);
 let best=null;
 for(const [,d,m,y,h,min,v] of rows){
 const utc=Date.UTC(+y,m-1,+d,+h,+min);
 const time=[1,2].map(k=>utc-k*3600000).find(t=>+hourBerlin.format(t)===+h&&t<=Date.now()+600000)/1000;
 if(time>0&&(!best||time>best.time))best={time,value:Number(v.replace(',','.'))}
 }
 return best
}
const memo=new Map();
async function reading(id,metric){
 const url='https://www.gkd.bayern.de/de/fluesse/'+metric+'/regnitz/'+id+'/messwerte';
 const cached=memo.get(url);
 if(cached&&Date.now()-cached.at<300000)return cached.data;
 for(const suffix of ['','/tabelle']){
 try{
 const r=await fetch(url+suffix,{signal:AbortSignal.timeout(8000),headers:{Accept:'text/html'}});
 if(!r.ok)continue;
 const html=await r.text();
 if(!html.includes(id.split('-').at(-1))&&!html.toLowerCase().includes(id.split('-')[0]))continue;
 const data=parseRow(html);
 if(data){memo.set(url,{at:Date.now(),data});return data}
 }catch{}
 }
 return null
}

const allowed=new Set((process.env.ALLOWED_ORIGINS||'').split(',').map(s=>s.trim()).filter(Boolean));
if(!allowed.size)throw Error('ALLOWED_ORIGINS must contain the logger browser origin(s)');
const port=Number(process.env.PORT||8787);
http.createServer(async(req,res)=>{
 const origin=req.headers.origin;
 if(!allowed.has(origin)){res.writeHead(403);res.end('Origin not allowed');return}
 res.setHeader('Access-Control-Allow-Origin',origin);
 res.setHeader('Vary','Origin');
 const id=new URL(req.url,'http://localhost').pathname.split('/').pop();
 if(req.method!=='GET'||!req.url.startsWith('/river/')||!stations.includes(id)){res.writeHead(404);res.end();return}
 try{
  const result=await Promise.all(metrics.map(m=>reading(id,m)));
  res.writeHead(200,{'Content-Type':'application/json','Cache-Control':'private, max-age=60'});
  res.end(JSON.stringify(result))
 }catch{res.writeHead(502);res.end('Upstream unavailable')}
}).listen(port,'127.0.0.1');
