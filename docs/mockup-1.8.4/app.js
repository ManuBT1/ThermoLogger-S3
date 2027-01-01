'use strict';
const S=window.S={scenario:'normal',tab:'network'};
const modules={};
function register(key,fn){modules[key]=fn}
function esc(s){return String(s??'').replace(/[&<>"']/g,x=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[x]))}
const scenarios={
 normal:['Normalbetrieb','Haus-WLAN und Internet verfügbar. Beide Online-Quellen erreichbar.'],
 offline:['WLAN ohne Internet','Lokales Netzwerk verfügbar. Der ThermoLogger misst weiter, Online-Werte sind veraltet.'],
 nowifi:['Haus-WLAN ausgefallen','Der lokale Access Point ist erreichbar. Verbindungsversuche erfolgen im Hintergrund mit Backoff.'],
 badpass:['Falsches WLAN-Passwort','Die neue WLAN-Anmeldung scheitert. Die zuvor bestätigte Konfiguration bleibt erhalten.'],
 dhcp:['DHCP-Fehler','WLAN-Anmeldung gelungen, aber keine gültige IP-Adresse erhalten.'],
 conflict:['IP-Adresskonflikt','Haus-WLAN und lokaler Access Point nutzen überschneidende Adressbereiche.'],
 dns:['DNS-Ausfall','IP-Adresse vorhanden, Namensauflösung fehlgeschlagen.'],
 source:['Online-Quelle nicht erreichbar','Internet verfügbar. Gewässerquelle meldet einen HTTP-Fehler.'],
 apota:['Update über Access Point','Verwaltungssitzung über 192.168.4.1. Haus-WLAN kann für das Update pausieren.'],
 lanota:['Update über Haus-WLAN','Verwaltungssitzung über die Client-IP. Eigener AP bleibt bei weiteren Clients verfügbar.'],
 abort:['Upload-Abbruch','Ein geplanter Übertragungsfehler wird im Update-Modus simuliert.'],
 recovery:['Erfolgreiche Wiederherstellung','Vorherige funktionsfähige Firmware mitsamt passender Konfiguration wiederhergestellt.']
};
const labels={network:'WLAN & Netzwerk',ota:'Firmware & Updates',diagnostics:'System & Diagnose'};
const el=id=>document.getElementById(id);
let openState={},lastTab='',toastTimer;
function notify(msg){el('toast').textContent=msg;clearTimeout(toastTimer);toastTimer=setTimeout(()=>el('toast').textContent='',4000)}
function toggleTheme(){let dark=document.body.classList.toggle('dark');localStorage.setItem('tl184-theme',dark?'dark':'light');el('theme').textContent=dark?'◐ Hell':'◐ Dunkel'}
function overview(){
 const sc=S.scenario,ota=window.otaDemo?.status()||{},connected=!ota.staPaused&&!['nowifi','badpass','dhcp','conflict'].includes(sc),internet=connected&&!ota.active&&!['offline','dns'].includes(sc);
 el('overview').innerHTML=[
 ['Eigener Access Point',ota.apPaused?'⏸ Pausiert':'✓ 192.168.4.1',ota.apPaused?'warn':'good'],
 ['Haus-WLAN',ota.staPaused?'⏸ Pausiert':connected?'✓ Verbunden':sc==='dhcp'?'! IP fehlt':'! Nicht bereit',connected?'good':'warn'],
 ['Online-Daten',internet&&sc!=='source'?'✓ Verfügbar':ota.active?'⏸ Pausiert':sc==='source'?'! Quelle gestört':'! Nicht verfügbar',internet&&sc!=='source'?'good':'warn']
 ].map(([label,value,c])=>'<div><small>'+label+'</small><b class="'+c+'">'+value+'</b></div>').join('');
}
function selectScenario(s){
 if(!scenarios[s])return;
 S.scenario=s;el('scenario').value=s;el('scenarioInfo').textContent=scenarios[s][1];
 if(['apota','lanota','abort','recovery'].includes(s))S.tab='ota';else S.tab='network';
 document.dispatchEvent(new CustomEvent('scenariochange',{detail:s}));render();
}
function navigate(key){if(!modules[key])return;S.tab=key;render()}
function goBack(){window.scrollTo({top:0,behavior:'smooth'});S.tab='network';render()}
function savePreview(){notify('Beispielansicht übernommen. Am Gerät wurde nichts geändert.')}
function render(){
 const view=el('view');if(!view)return;const focused=document.activeElement,field=focused&&view.contains(focused)&&focused.id&&['INPUT','TEXTAREA'].includes(focused.tagName)?{id:focused.id,a:focused.selectionStart,b:focused.selectionEnd}:null;
 if(lastTab)Array.from(view.querySelectorAll('details')).forEach((d,i)=>{openState[lastTab+':'+(d.id||i)]=d.open});
 const fn=modules[S.tab];el('tabs').innerHTML=Object.entries(labels).map(([k,v])=>'<button class="'+(k===S.tab?'active':'')+'" aria-pressed="'+(k===S.tab)+'" onclick="navigate(\''+k+'\')">'+v+'</button>').join('');
 overview();
 if(fn){view.innerHTML=fn();Array.from(view.querySelectorAll('details')).forEach((d,i)=>{let key=S.tab+':'+(d.id||i);if(Object.hasOwn(openState,key))d.open=openState[key]});}else view.innerHTML='<div class="card">Bereich wird vorbereitet.</div>';
 lastTab=S.tab;if(field){const next=el(field.id);if(next&&!next.disabled){next.focus({preventScroll:true});if(field.a!==null)try{next.setSelectionRange(field.a,field.b)}catch{}}}
}
function start(){
 let dark=localStorage.getItem('tl184-theme')==='dark';document.body.classList.toggle('dark',dark);el('theme').textContent=dark?'◐ Hell':'◐ Dunkel';
 el('scenario').innerHTML=Object.entries(scenarios).map(([k,v])=>'<option value="'+k+'">'+esc(v[0])+'</option>').join('');
 el('scenarioInfo').textContent=scenarios.normal[1];el('notesBody').innerHTML='<ul><li>192.168.4.1 bleibt Zugangspunkt für die lokale Verwaltung. DHCP als Standard für das Haus-WLAN.</li><li>Diagnose prüft WLAN, IP, DNS, Internet und Datenquellen getrennt. Ungeklärte Ursachen werden als solche angezeigt.</li><li>Bei OTA bleibt die tatsächlich benutzte Schnittstelle aktiv. Bei unklarer Zuordnung beide.</li><li>Vollständige Konfiguration versionsbezogen sichern. Das erstmalige Update aus 1.8.3 hat Einschränkungen.</li><li>Berichte standardmäßig anonymisieren. Keine Zugangsdaten exportieren.</li></ul><p><a href="https://github.com/ManuBT1/ThermoLogger-S3/blob/feature/1.8.4-stability/docs/PRUEFLISTE-1.8.4.csv" target="_blank" rel="noopener">Prüfliste 1.8.4</a> · <a href="https://github.com/ManuBT1/ThermoLogger-S3/blob/feature/1.8.4-stability/docs/ENTWICKLUNGSSTAND-1.8.4.md" target="_blank" rel="noopener">Entwicklungsstand</a></p>';render();
}
