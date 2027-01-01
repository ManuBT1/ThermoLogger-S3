/* ThermoLogger 1.8.4 – interactive WLAN design, no real radio or credential handling. */
(() => {
  const base = {ssid:'Haus-WLAN', passwordSet:true, verified:true, verifiedAt:'01.01.2027, 07:25', mode:'dhcp', ip:'192.168.40.85', mask:'255.255.255.0', gateway:'192.168.40.1', dns:'192.168.40.1'};
  const nets = [
    {ssid:'Haus-WLAN', db:-58, enc:'WPA2/WPA3', ch:6},
    {ssid:'OnePlus Hotspot', db:-65, enc:'WPA2', ch:11},
    {ssid:'Gast-WLAN', db:-77, enc:'WPA2', ch:1},
    {ssid:'', db:-84, enc:'WPA2', ch:6}
  ];
  const labels = ['WLAN-Schnittstelle','Gewähltes Netzwerk','Signalstärke','Verschlüsselung','Authentifizierung','Verbindung zum Router','IP-Adresse erhalten','Subnetz und IP-Konfiguration','Gateway erreichbar','DNS-Auflösung','Internetverbindung','Wetterdatenquelle','Gewässerdatenquelle'];
  let scanTimer,diagTimer,connectionTimer;
  const n = S.network = S.network || {draft:{...base, password:'',show:false}, saved:{...base}, scan:'idle', remaining:0, steps:0, diag:'idle', test:'idle', result:'', scenario:S.scenario};
  const has = (i) => ['nowifi','badpass','dhcp','conflict'].includes(i);
  function sync(){if(n.scenario!==S.scenario){clearInterval(scanTimer);clearInterval(diagTimer);clearTimeout(connectionTimer);n.scenario=S.scenario;n.scan='idle';n.diag='idle';n.steps=0;n.test='idle';n.result='';n.draft.password='';n.draft.show=false;}}
  const sc = () => n.scenario || 'normal';
  const paused = () => !!window.otaDemo?.status().staPaused;
  const busy = () => !!window.otaDemo?.status().active;
  const selected = () => n.draft.ssid;
  const status = (kind,msg) => `<span class="status ${kind}">${({good:'✓',warn:'!',bad:'✕',neutral:'○',run:'◌'})[kind]||'○'} ${esc(msg)}</span>`;
  function quality(db){return db>=-60?'Sehr gut':db>=-67?'Gut':db>=-75?'Befriedigend':db>=-82?'Schwach':'Sehr schwach';}
  function bars(db){let count=db>=-60?4:db>=-67?3:db>=-75?2:1;return `<span style="display:inline-flex;align-items:end;gap:3px;height:20px;flex-shrink:0" role="img" aria-label="${count} von 4 Empfangsbalken">${[6,11,15,20].map((h,i)=>`<span style="height:${h}px;width:5px;border-radius:1px;background:currentColor;opacity:${i<count?1:.2}"></span>`).join('')}</span>`;}
  function queueRows(){const scenario=sc();return scenario==='nowifi'?nets.slice(1):nets;}
  function linked(){return !has(sc()) && !paused();}
  function address(){if(sc()==='conflict')return '192.168.4.85';return n.saved.ip;}
  function rows(){
    const scenario=sc(), offline=has(scenario)||paused();
    let rows = [
      ['good','AP + WLAN-Client verfügbar','Gemeinsame Funkhardware, Kanal kann sich beim Beitritt ändern.'],
      ['good','SSID gefunden','2,4 GHz verfügbar.'],
      ['good','−58 dBm · sehr gut','Signalstärke allein garantiert keine Anmeldung.'],
      ['good','WPA2/WPA3 · vereinbar','Sicherheit des Routers bleibt unverändert.'],
      ['good','Authentifizierung erfolgreich',''],
      ['good','WLAN verbunden',''],
      ['good',scenario==='conflict'?'192.168.4.85':n.saved.ip,''],
      ['good','Keine Subnetzüberlappung','AP: 192.168.4.1/24.'],
      ['good','Gateway antwortet','192.168.40.1 (Beispiel).'],
      ['good','Name erfolgreich aufgelöst',''],
      ['good','Internet erreichbar','Begrenzte HTTPS-Prüfung.'],
      ['good','HTTP 200',''],
      ['good','HTTP 200','']
    ];
    function failAt(i,kind,msg,help){rows[i]=[kind,msg,help];for(let j=i+1;j<rows.length;j++)rows[j]=['neutral','Nicht geprüft','Voraussetzung noch nicht erfüllt.'];}
    if(scenario==='nowifi')failAt(1,'bad','SSID nicht gefunden','SSID, Reichweite und 2,4-GHz-Funk am Router prüfen.');
    if(scenario==='badpass')failAt(4,'bad','Anmeldung fehlgeschlagen','Beispiel WLAN-Ereignis: AUTH_FAIL (202). Passwort und Router-Sicherheit prüfen. Das Kennwort ist eine mögliche Ursache.');
    if(scenario==='dhcp')failAt(6,'bad','Keine IP-Adresse erhalten','Beitritt erfolgreich; DHCP-Server, Adresspool und Router-Protokoll prüfen.');
    if(scenario==='conflict')failAt(7,'bad','Subnetze überlappen','192.168.4.0/24 in beiden Schnittstellen. Router-Netz ändern; AP-Zugang lokal erhalten.');
    if(scenario==='dns')failAt(9,'bad','Namensauflösung fehlgeschlagen','DNS-Server im Router prüfen; Internetstatus ist dabei nicht sicher ermittelbar.');
    if(scenario==='offline')failAt(10,'bad','Internetprüfung fehlgeschlagen','Router hat eventuell keinen Zugang ins Internet; lokale Messung bleibt aktiv.');
    if(scenario==='source'){rows[11]=['good','HTTP 200','Wetterquelle verfügbar.'];rows[12]=['bad','HTTP 503 (Beispiel)','Gewässerdienst vorübergehend nicht erreichbar. Erneuter Abruf mit Warteintervall.'];}
    if(paused())failAt(1,'neutral','WLAN-Client pausiert','Update-Modus über den ThermoLogger-AP. Diagnose nach Update erneut starten.');
    if(scenario==='recovery')rows[5]=['good','Wieder verbunden','Verbindung wiederhergestellt; Online-Abrufe werden automatisch fortgesetzt.'];
    return rows;
  }
  function ipv4(s){if(!/^(\d{1,3}\.){3}\d{1,3}$/.test(s))return null;const p=s.split('.').map(Number);if(p.some(x=>x>255))return null;return p.reduce((x,y)=>(x*256+y)>>>0,0);}
  function validation(){const d=n.draft;if(!selected().trim()||new TextEncoder().encode(selected()).length>32)return 'SSID eingeben (1–32 Bytes).';if(d.password==='********')return 'Die Sternchen sind nur ein Platzhalter.';if(d.password&&(new TextEncoder().encode(d.password).length<8||new TextEncoder().encode(d.password).length>63))return 'WLAN-Passwort: 8–63 Bytes für WPA/WPA2.';if(d.mode==='dhcp')return '';
    const [ip,mask,gw,dns]=['ip','mask','gateway','dns'].map(k=>ipv4(d[k]));
    if([ip,mask,gw,dns].some(x=>x===null||x===0||x===0xffffffff))return 'Gültige IPv4-Adressen und Subnetzmaske eingeben.';
    const inverse=(~mask)>>>0;if((inverse&(inverse+1))!==0||inverse<3)return 'Für dieses Heimnetz eine zusammenhängende Maske bis /30 verwenden.';
    const network=(ip&mask)>>>0, end=(network|inverse)>>>0;if(ip===network||ip===end||gw===network||gw===end||gw===ip||(gw&mask)>>>0!==network)return 'Adresse und Gateway müssen unterschiedliche gültige Hostadressen desselben Subnetzes sein.';
    if(network<=0xc0a804ff&&end>=0xc0a80400)return 'Subnetz überschneidet sich mit dem Geräte-AP 192.168.4.0/24.';return '';
  }
  window.N184={
    report:()=>({status:n.diag,steps:labels.slice(0,n.steps).map((label,i)=>({label,status:rows()[i][0],result:rows()[i][1]}))}),
    set:(key,value)=>{n.draft[key]=value;n.test='idle';n.result='';},
    field:(key,value)=>{n.draft[key]=value;n.test='idle';n.result='';render();},
    toggle:()=>{n.draft.show=!n.draft.show;render();},
    scan:()=>{sync();if(busy()||n.scan==='running')return;n.scan='running';n.remaining=10;render();const start=Date.now();scanTimer=setInterval(()=>{let elapsed=Date.now()-start;n.remaining=Math.max(0,10-Math.floor(elapsed/1000));if(elapsed>=(sc()==='nowifi'?10000:7000)){clearInterval(scanTimer);n.scan='done';n.remaining=0;}if(S.tab==='network')render();},1000);},
    stopScan:()=>{clearInterval(scanTimer);n.scan='idle';n.remaining=0;render();},
    pick:(i)=>{const entry=queueRows()[i];if(!entry||!entry.ssid)return;let old=n.draft.ssid;n.draft.ssid=entry.ssid;if(old!==entry.ssid)n.draft.password='';n.test='idle';n.result='';render();},
    reset:()=>{n.draft={...n.saved,password:'',show:false};n.test='idle';n.result='Bisherige Einstellungen beibehalten.';render();},
    test:()=>{sync();if(busy()||n.test==='running')return;let invalid=validation();if(invalid){n.test='error';n.result=invalid;render();return;}n.test='running';n.result='Anfrage angenommen. Test der Verbindung startet; vorige Konfiguration bleibt gesichert.';render();connectionTimer=setTimeout(()=>{if(has(sc())||paused()){const row=rows().find(x=>x[0]==='bad')||['bad','WLAN pausiert',''];n.test='error';n.result=row[1]+' · '+row[2]+' Bisherige Zugangsdaten bleiben gespeichert.';}else{n.saved={...n.draft,passwordSet:!!n.draft.password||(n.draft.ssid===n.saved.ssid&&n.saved.passwordSet),verified:true,verifiedAt:'Gerade geprüft'};delete n.saved.password;delete n.saved.show;n.draft.password='';n.draft.show=false;n.test='done';n.result='WLAN und IP-Bezug geprüft. Einstellungen gespeichert.'+(sc()==='offline'||sc()==='dns'||sc()==='source'?' Internet- oder Quellenfehler ändern daran nichts.':'');}render();},1800);},
    diagnose:()=>{sync();if(busy()||n.diag==='running')return;n.steps=0;n.diag='running';render();diagTimer=setInterval(()=>{n.steps++;if(n.steps>=labels.length){clearInterval(diagTimer);n.diag='done';}if(S.tab==='network')render();},320);},
    stopDiag:()=>{clearInterval(diagTimer);n.diag='idle';n.steps=0;render();}
  };
  const input=(key,title,placeholder='')=>`<label class="field" style="min-width:0;display:grid;gap:6px;margin-block:8px">${title}<input id="network184_${key}" autocomplete="off" type="text" inputmode="${key==='ssid'?'text':'decimal'}" value="${esc(n.draft[key])}" placeholder="${esc(placeholder)}" oninput="N184.set('${key}',this.value)"></label>`;
  function network(){sync();const scenario=sc(), d=n.draft, ssidSame=d.ssid===n.saved.ssid, good=linked(), current=n.saved.verified?status('good','Zugangsdaten zuletzt geprüft'):'Noch nicht bestätigt';return `
    <details class="card" id="network-settings" open>
      <summary>WLAN und Netzwerk ${good?status('good','Verbunden'):status(paused()?'neutral':'warn',paused()?'Client pausiert':'Haus-WLAN gestört')}</summary>
      <div class="grid" style="grid-template-columns:repeat(auto-fit,minmax(min(210px,100%),1fr));gap:10px">
        <div class="card" style="padding:14px"><b>Geräte-Access-Point</b><p style="margin-bottom:4px">${window.otaDemo?.status().apPaused?status('warn','Pausiert'):status('good','Lokal erreichbar')}</p><strong style="font-size:1.2em">192.168.4.1</strong><div class="muted">HTTP · eigener DHCP-Server · Kanal 6</div></div>
        <div class="card" style="padding:14px"><b>WLAN-Client</b><p style="margin-bottom:4px">${good?status('good','IP bezogen'):status('neutral','Keine bestätigte Verbindung')}</p><strong style="font-size:1.2em">${good||scenario==='conflict'?esc(address()):'–'}</strong><div class="muted">${good?' '+esc(n.saved.ssid)+' · −58 dBm':scenario==='conflict'?'Subnetzkonflikt':'Access Point bleibt verfügbar'}</div></div>
      </div>
      ${busy()?'<p class="notice">Update-Modus aktiv. Netzwerkänderungen, Scan und Diagnose sind pausiert.</p>':''}<p class="muted" style="margin-top:12px">Der ThermoLogger unterstützt ausschließlich 2,4-GHz-WLAN. Ohne kompatibles WLAN mit Internetzugang sind keine Online-Daten verfügbar. Die lokale Messwerterfassung läuft weiter.</p>
      <p class="muted">AP und WLAN-Client nutzen dieselbe Funkhardware. Ein neuer Router-Kanal kann auch die direkte Geräteverbindung kurz unterbrechen.</p>
      <div class="row" style="align-items:center;flex-wrap:wrap"><button class="button primary" onclick="N184.scan()" ${busy()||n.scan==='running'?'disabled':''}>WLAN suchen</button>${n.scan==='running'?`<span role="status">Suche läuft · ${n.remaining} s verbleibend</span><button onclick="N184.stopScan()">Abbrechen</button>`:n.scan==='done'?`<span class="muted">Suche beendet · ${queueRows().length} Einträge</span>`:''}</div>
      ${n.scan==='running'?`<progress value="${10-n.remaining}" max="10" aria-label="WLAN-Suchfortschritt" style="width:100%;margin-block:10px"></progress>`:''}
      ${n.scan==='done'?`<div style="display:grid;gap:8px;margin-block:12px">${queueRows().map((entry,i)=>`<button style="text-align:left;padding:12px;width:100%;color:inherit" ${entry.ssid?'':'disabled'} onclick="N184.pick(${i})"><span class="row" style="justify-content:space-between;align-items:center;flex-wrap:wrap"><strong>${esc(entry.ssid||'Verstecktes Netzwerk')}</strong>${bars(entry.db)}</span><span class="row" style="flex-wrap:wrap;gap:8px"><span>${entry.db} dBm · ${quality(entry.db)}</span><small>${entry.enc} · Kanal ${entry.ch} · 2,4 GHz</small></span>${entry.ssid===n.saved.ssid&&good?status('good','Verbunden'):entry.ssid===d.ssid?status('neutral','Ausgewählt'):''}</button>`).join('')}</div>`:''}
      ${input('ssid','SSID / Netzwerkname','Auch versteckte SSID manuell eingeben')}
      <label for="wifiPassword">WLAN-Passwort</label>
      <div class="row" style="align-items:center;gap:6px"><input id="wifiPassword" style="flex:1;min-width:0" type="${d.show?'text':'password'}" autocomplete="new-password" autocorrect="off" autocapitalize="none" spellcheck="false" placeholder="${ssidSame&&n.saved.passwordSet?'********':'Neues Passwort'}" value="${esc(d.password)}" oninput="N184.set('password',this.value)"><button aria-label="Neu eingegebenes Passwort ${d.show?'verbergen':'anzeigen'}" onclick="N184.toggle()">${d.show?'Verbergen':'Anzeigen'}</button></div>
      <small class="muted">Nur die Neueingabe ist sichtbar. Gespeicherte Zugangsdaten werden nie an den Browser übertragen. Demo: Keine echten Zugangsdaten eingeben.</small>
      <div style="margin-block:10px">${current} <small class="muted">${esc(n.saved.verifiedAt||'Zeit unbekannt')} · Profil ${esc(n.saved.ssid)}</small></div>
      <h3>IP-Konfiguration des WLAN-Clients</h3>
      <label class="row" style="align-items:center;gap:8px;margin-block:8px"><input type="radio" name="ipmode184" ${d.mode==='dhcp'?'checked':''} onchange="N184.field('mode','dhcp')"> Automatisch (DHCP · empfohlen)</label>
      <label class="row" style="align-items:center;gap:8px;margin-block:8px"><input type="radio" name="ipmode184" ${d.mode==='static'?'checked':''} onchange="N184.field('mode','static')"> Statische IP (optional)</label>
      ${d.mode==='static'?`<div class="grid" style="grid-template-columns:repeat(auto-fit,minmax(min(190px,100%),1fr));gap:8px">${input('ip','IPv4-Adresse')}${input('mask','Subnetzmaske')}${input('gateway','Gateway')}${input('dns','DNS-Server')}</div><small class="muted">Adressen im AP-Netz 192.168.4.0/24 werden für das Haus-WLAN abgelehnt.</small>`:`<div class="muted">${good?'Gateway '+esc(n.saved.gateway)+' · Maske '+esc(n.saved.mask)+' · DNS '+esc(n.saved.dns):'Keine aktuelle DHCP-Konfiguration verfügbar.'}</div>`}
      <div class="row" style="flex-wrap:wrap;margin-top:12px"><button class="button primary" onclick="N184.test()" ${busy()||n.test==='running'?'disabled':''}>${n.test==='running'?'Verbindung wird geprüft …':'Verbindung prüfen & speichern'}</button><button onclick="N184.reset()" ${busy()||n.test==='running'?'disabled':''}>Änderungen verwerfen</button></div>
      ${n.result?`<p role="status">${status(n.test==='error'?'bad':n.test==='done'?'good':'neutral',n.result)}</p>`:''}
    </details>
    <details class="card" id="network-diagnostic" open><summary>Verbindungsassistent ${n.diag==='done'?status(rows().some(r=>r[0]==='bad')?'warn':'good',rows().some(r=>r[0]==='bad')?'Prüfung mit Fehlern':'Prüfung abgeschlossen'):n.diag==='running'?status('neutral','Prüfung läuft'):status('neutral','Bereit')}</summary>
      <p class="muted">13 Prüfschritte · keine Änderung gespeicherter Einstellungen · lokale Messung läuft weiter.</p>
      <div class="row" style="flex-wrap:wrap"><button class="button primary" onclick="N184.diagnose()" ${busy()||n.diag==='running'?'disabled':''}>Verbindung diagnostizieren</button>${n.diag==='running'?`<button onclick="N184.stopDiag()">Abbrechen</button>`:''}</div>
      ${n.diag!=='idle'?`<progress aria-label="Diagnosefortschritt" value="${n.steps}" max="13" style="width:100%;margin-top:10px"></progress><small>${n.steps}/13 Schritte</small>`:''}
      <div style="display:grid;margin-top:12px">${rows().map((r,i)=>`<div style="display:grid;grid-template-columns:minmax(0,1fr) auto;gap:8px;padding:12px 0;border-bottom:1px solid currentColor;border-color:color-mix(in srgb,currentColor 15%,transparent)"><div><b style="font-weight:600">${i+1}. ${labels[i]}</b>${i<n.steps?`<div>${esc(r[1])}</div>${r[2]?`<small class="muted">${esc(r[2])}</small>`:''}`:'<small class="muted" style="display:block">Ausstehend</small>'}</div><div style="align-self:start">${i<n.steps?status(r[0],({good:'OK',bad:'Fehler',warn:'Hinweis',neutral:'Offen'})[r[0]]):status('neutral',n.diag==='running'&&i===n.steps?'Läuft':'Wartet')}</div></div>`).join('')}</div>
      <p class="muted">Alle Werte und Fehlerursachen sind Beispieldaten. Der reale Assistent muss WLAN-Ereignisse und begrenzte Netzwerkprüfungen auswerten. Ein nicht antwortendes Gateway beweist keinen Routerdefekt.</p>
    </details>`;}
  document.addEventListener('scenariochange',sync);
  register('network',network);
})();
