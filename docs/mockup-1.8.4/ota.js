/* ThermoLogger 1.8.4 design prototype, simulated values and actions only. */
(() => {
  const size=1494992, limit=0x330000;
  let timer=0, state;
  function reset(){
    clearInterval(timer); timer=0;
    const sc=S.scenario;
    const recovery=sc==='recovery';
    state={sc,phase:'idle',via:sc==='lanota'?'lan':sc==='apota'||sc==='nowifi'||sc==='badpass'||sc==='dhcp'||sc==='conflict'||sc==='offline'?'ap':'ap',remaining:120,bytes:0,failure:'ok',file:'',fileSize:size,sha:'',notice:recovery?'Automatischer Rückfall erfolgreich. Firmware und geprüfter Konfigurationsstand wiederhergestellt. Neue Messdaten bleiben erhalten.':'',version:recovery?'1.8.3 RC 2':'1.8.3 RC 2',lastGood:'1.8.3 RC 2',backup:recovery?'Wiederhergestellt':'Ausstehend',confirmed:recovery,unknown:false,otherClients:false,webEnabled:true,manual:false,trialHrs:24,log:recovery?['03:08 · Kritischer Selbsttestfehler','03:08 · Vorherigen Startslot gewählt','03:09 · Konfiguration wiederhergestellt']:[]};
  }
  function ensure(){if(!state||state.sc!==S.scenario)reset();}
  function current(){return document.getElementById('otaDemoRoot');}
  function updateView(){if(current())render();else if(typeof overview==='function')overview();}
  function stop(){clearInterval(timer);timer=0;}
  function active(){return ['ready','upload','stalled','verify'].includes(state.phase)}
  function remember(msg){state.log.unshift('Demo · '+msg);state.log=state.log.slice(0,6);}
  function finish(msg){stop();state.phase='idle';state.notice=msg;remember(msg);updateView();}
  function activate(){
    ensure(); if(active()||state.phase==='trial')return;
    if(!state.webEnabled){state.notice='Web-OTA ist deaktiviert.';updateView();return;}
    state.phase='ready';state.remaining=120;state.bytes=0;state.notice='Update-Modus aktiv. Messwerterfassung bleibt aktiv.';state.backup='Ausstehend';
    let deadline=performance.now()+120000; remember('Update-Modus aktiviert');
    stop();timer=setInterval(()=>{
      if(state.phase!=='ready'){stop();return;}
      state.remaining=Math.max(0,Math.ceil((deadline-performance.now())/1000));
      let el=document.getElementById('otaCountdown'); if(el)el.textContent=state.remaining+' s';
      if(!state.remaining)finish('Wartezeit abgelaufen. Normalbetrieb wiederhergestellt.');
    },250);updateView();
  }
  function doSample(){
    state.file='ThermoLogger-S3-1.8.4.bin (Beispiel)';
    state.fileSize=1496000;state.sha='a'.repeat(64);state.failure=S.scenario==='abort'?'stall':'ok';
    updateView();
  }
  function upload(){
    if(state.phase!=='ready')return;
    if(!state.file||!/^.+\.bin(?: \(Beispiel\))?$/i.test(state.file)){state.notice='Bitte eine App-BIN auswählen.';updateView();return;}
    if(!/^[a-f0-9]{64}$/i.test(state.sha.trim())){state.notice='SHA-256 muss aus genau 64 hexadezimalen Zeichen bestehen.';updateView();return;}
    if(state.fileSize>limit||state.failure==='space'){finish('Zu wenig OTA-Speicher. Keine Installation; Normalbetrieb wiederhergestellt.');return;}
    if(state.failure==='backup'){finish('Konfigurationssicherung konnte nicht verifiziert werden. Keine Installation.');return;}
    state.backup='Verifiziert (Simulation)';state.phase='upload';state.bytes=0;state.notice='Sicherung geprüft. Übertragung gestartet; Countdown pausiert.';remember('Vollständige Konfiguration gesichert');
    stop();let stallAt=0,verifyAt=0;
    timer=setInterval(()=>{
      if(state.phase==='upload'){
        state.bytes=Math.min(state.fileSize,state.bytes+Math.ceil(state.fileSize/30));
        if(state.failure==='stall'&&state.bytes>state.fileSize*0.4){state.phase='stalled';stallAt=performance.now();state.notice='Übertragung steht. Abbruch nach 15 s ohne Fortschritt.';updateView();}
        else if(state.bytes>=state.fileSize){state.phase='verify';verifyAt=performance.now();state.notice='Dateilänge, Integrität und Zielhardware werden geprüft.';updateView();}
      } else if(state.phase==='stalled'&&performance.now()-stallAt>=15000){finish('Übertragungsstillstand. Inaktiver Slot verworfen; Netzwerkschnittstellen wiederhergestellt.');}
      else if(state.phase==='verify'&&performance.now()-verifyAt>=1000){
        if(state.failure==='checksum'||state.failure==='image'){finish(state.failure==='checksum'?'SHA-256 stimmt nicht überein. Vorherige Firmware bleibt aktiv.':'Inkompatibles oder beschädigtes Image. Vorherige Firmware bleibt aktiv.');return;}
        stop();state.phase='trial';state.version='1.8.4 RC 1 (Demo)';state.trialHrs=24;state.notice='Neustart und Selbsttest erfolgreich simuliert. Rückfallversion ist bis zur Bewährungsbestätigung geschützt.';remember('Selbsttest bestanden; 24 h Bewährung gestartet');updateView();return;
      }
      const pct=Math.floor(100*state.bytes/(state.fileSize||1)), progress=document.getElementById('otaProgress'),label=document.getElementById('otaBytes');
      if(progress)progress.value=pct;
      if(label)label.textContent=pct+' % · '+state.bytes.toLocaleString('de-DE')+' / '+state.fileSize.toLocaleString('de-DE')+' Bytes';
    },200);
    updateView();
  }
  function simulateTrial(success){
    if(state.phase!=='trial')return;
    state.phase='idle';state.trialHrs=0;
    if(success){state.lastGood=state.version;state.confirmed=true;state.notice='24 Stunden stabiler Betrieb in der Vorschau simuliert. Firmware bestätigt.';remember('Bewährung abgeschlossen');}
    else{state.version='1.8.3 RC 2';state.lastGood=state.version;state.backup='Wiederhergestellt';state.confirmed=true;state.notice='Kritischer lokaler Selbsttestfehler simuliert. Automatischer Rückfall mit Konfiguration abgeschlossen.';remember('Automatischer Rückfall ausgeführt');}
    updateView();
  }
  window.otaDemo={
    activate,upload,doSample,
    status(){ensure();const a=active(), uncertain=state.via==='unknown'||state.via==='lan'&&state.otherClients;return {phase:state.phase,active:a,apPaused:a&&!uncertain&&state.via==='lan',staPaused:a&&!uncertain&&state.via==='ap',version:state.version,notice:state.notice,backup:state.backup};},
    cancel(){if(active())finish('Abgebrochen. Normalbetrieb wiederhergestellt. Aktive Firmware und Messhistorie bleiben erhalten.');},
    timeout(){if(state.phase==='ready')finish('120 Sekunden ohne Upload simuliert. Normalbetrieb wiederhergestellt.');},
    via(v){state.via=v;updateView();},
    other(v){state.otherClients=v;updateView();},
    enabled(v){state.webEnabled=v;updateView();},
    failure(v){state.failure=v;},
    file(f){if(f){state.file=f.name;state.fileSize=f.size;updateView();}},
    sha(v){state.sha=v;},
    trial:simulateTrial,
    manual(v){state.manual=v;updateView();},
    rollback(){
      const el=document.getElementById('otaDemoPass');const pass=el?el.value:'';
      if(el)el.value='';
      if(pass!=='DEMO-184'||!document.getElementById('otaConfirmRollback')?.checked){state.notice='Bestätigung fehlgeschlagen. In der Vorschau Demo-Passwort und Sicherheitsabfrage verwenden.';updateView();return;}
      state.phase='idle';state.manual=false;state.version='1.8.3 RC 2';state.lastGood=state.version;state.backup='Wiederhergestellt';state.notice='Manueller Rückfall simuliert. Konfiguration wiederhergestellt; Messhistorie erhalten.';remember('Manueller Rückfall bestätigt');updateView();
    }
  };
  const yes=(flag)=>flag?' checked':'', sel=(act,val)=>act===val?' selected':'', dis=(flag)=>flag?' disabled':'';
  const status=(cls,t)=>'<span class="status '+cls+'">'+t+'</span>';
  function page(){
    ensure();const s=state,a=active(),t=s.phase==='trial',ambiguous=s.via==='unknown'||s.via==='lan'&&s.otherClients;
    const apActive=!a||ambiguous||s.via==='ap', lanActive=!a||ambiguous||s.via==='lan';
    const lanConnected=!['nowifi','badpass','dhcp','conflict'].includes(S.scenario);
    const isBusy=['upload','stalled','verify'].includes(s.phase);
    const pct=Math.floor(100*s.bytes/(s.fileSize||1));
    return '<div id="otaDemoRoot">'+
      '<article class="card"><div class="row"><h2>Firmware und Updates</h2>'+status('neutral','Simulation')+'</div><div class="grid">'+
      '<div><span class="muted">Laufende Firmware</span><p><strong>'+esc(s.version)+'</strong></p></div><div><span class="muted">Letzte bestätigte Version</span><p><strong>'+esc(s.lastGood)+'</strong></p></div>'+
      '<div><span class="muted">Bootloader / Layout</span><p>'+status('good','✓ kompatibel (Beispiel)')+'</p></div><div><span class="muted">Inaktiver OTA-Slot</span><p><strong>3.342.336 Byte</strong></p></div>'+
      '</div><label><input type="checkbox" onchange="otaDemo.enabled(this.checked)"'+yes(s.webEnabled)+dis(a||t)+'> Lokale Web-Updates zulassen</label>'+
      '<p class="muted">8-MB-Layout mit zwei App-Slots. Bootloader und Layout werden am Gerät geprüft. Bei Abweichung wird das Update abgelehnt.</p></article>'+
      '<details class="card" id="ota-mode" open><summary>Update-Modus</summary><p>Für eine zuverlässige Firmware-Übertragung pausiert der ThermoLogger vorübergehend ungenutzte Netzwerkverbindungen und Hintergrunddienste. Dadurch stehen mehr Ressourcen zur Verfügung und das Risiko eines Übertragungsabbruchs sinkt. Anschließend wird der vorherige Betriebszustand wiederhergestellt.</p>'+
      '<label>Verwaltungszugang (Simulation)<select onchange="otaDemo.via(this.value)"'+dis(a||t)+'><option value="ap"'+sel(s.via,'ap')+'>Eigener Access Point</option><option value="lan"'+sel(s.via,'lan')+'>Haus-WLAN</option><option value="unknown"'+sel(s.via,'unknown')+'>Nicht eindeutig</option></select></label>'+
      '<label><input type="checkbox" onchange="otaDemo.other(this.checked)"'+yes(s.otherClients)+dis(a||t)+'> Weiterer Access-Point-Client verbunden (Demo)</label>'+
      '<div class="grid"><div><strong>Geräte-AP</strong><p>'+status(apActive?'good':'warn',apActive?'✓ Aktiv · 192.168.4.1':'⏸ Pausiert')+'</p></div><div><strong>Haus-WLAN</strong><p>'+status(lanActive?(lanConnected?'good':'neutral'):'warn',lanActive?(lanConnected?'✓ Aktiv · 192.168.40.85':'○ Nicht verbunden'):'⏸ Pausiert')+'</p></div></div>'+
      (ambiguous?'<p class="muted">Beide Schnittstellen bleiben verfügbar. Verwaltungsweg oder weitere Clients erlauben keine sichere Abschaltung.</p>':'')+
      '<div class="grid">'+[['Lokale Messung',true],['Wetter / Gewässer',!a],['CSV / Speicherprüfung',!a],['MQTT / Hintergrunddienste',!a],['Diagrammaktualisierung',!a]].map(([label,enabled])=>'<p>'+label+' · '+status(enabled?'good':'warn',enabled?'Aktiv':'Pausiert')+'</p>').join('')+'</div>'+
      (s.phase==='ready'?'<div class="row"><strong><span id="otaCountdown">'+s.remaining+' s</span> bis zum automatischen Ende</strong><button type="button" class="button" onclick="otaDemo.timeout()">Ablauf simulieren</button></div>':isBusy?'<p>'+status('warn','Countdown angehalten · Upload aktiv')+'</p>':'')+
      (!a?'<button type="button" onclick="otaDemo.activate()"'+dis(t||!s.webEnabled)+'>Update-Modus aktivieren</button>':'<button type="button" class="button" onclick="otaDemo.cancel()">'+(isBusy?'Übertragung abbrechen':'Update-Modus beenden')+'</button>')+'</details>'+
      '<details class="card" id="ota-install" open><summary>Firmware installieren</summary><p class="muted">Die Vorschau überträgt keine Datei. Es werden ausschließlich Beispielabläufe gezeigt.</p>'+
      '<div class="row"><button type="button" class="button" onclick="otaDemo.doSample()"'+dis(isBusy||t)+'>Beispiel-BIN auswählen</button></div>'+
      '<label>Eigene BIN (nur lokale Dateiangaben)<input type="file" accept=".bin" onchange="otaDemo.file(this.files[0])"'+dis(isBusy||t)+'></label>'+
      '<p>'+esc(s.file||'Keine Datei ausgewählt')+(s.file?' · '+s.fileSize.toLocaleString('de-DE')+' Byte':'')+'</p>'+
      '<label>SHA-256 (Beispielwert, keine gültige Firmware-Prüfsumme)<input type="text" spellcheck="false" maxlength="64" oninput="otaDemo.sha(this.value)" value="'+esc(s.sha)+'"'+dis(isBusy||t)+'></label>'+
      '<label>Testfall<select onchange="otaDemo.failure(this.value)"'+dis(isBusy||t)+'>'+[['ok','Übertragung erfolgreich'],['stall','Übertragungsstillstand'],['checksum','Falscher SHA-256'],['image','Beschädigtes / inkompatibles Image'],['space','Zu wenig OTA-Speicher'],['backup','Sicherung nicht verifizierbar']].map(([v,l])=>'<option value="'+v+'"'+sel(s.failure,v)+'>'+l+'</option>').join('')+'</select></label>'+
      (isBusy?'<label>Übertragungsfortschritt <progress style="width:100%" id="otaProgress" max="100" value="'+pct+'"></progress></label><p id="otaBytes">'+pct+' % · '+s.bytes.toLocaleString('de-DE')+' / '+s.fileSize.toLocaleString('de-DE')+' Bytes</p>':'')+
      '<button type="button" onclick="otaDemo.upload()"'+dis(s.phase!=='ready')+'>Firmware-Übertragung simulieren</button>'+
      '<p role="status" aria-live="polite">'+esc(s.notice||'Aktiviere zunächst den Update-Modus.')+'</p></details>'+
      '<details class="card" id="ota-rollback" open><summary>Konfigurationssicherung und Rückfall</summary><p>'+status(s.backup==='Ausstehend'?'neutral':'good',esc(s.backup))+'</p>'+
      '<ul><li>Netzwerk, Benutzer und Zugangsdaten (intern, keine Ausgabe)</li><li>Sensorzuordnung, Kalibrierung, Farben, Kiosk und Kurven</li><li>Online-Quellen, Standort, SD- und Speichereinstellungen</li></ul>'+
      '<div class="grid"><div><span class="muted">Rückfallziel (Beispiel)</span><p>1.8.3 RC 2 · app0</p></div><div><span class="muted">Sicherungszeitpunkt</span><p>'+(s.backup==='Ausstehend'?'Vor dem nächsten Upload': '01.01.2027, 03:00 (Demo)')+'</p></div></div>'+
      (t?'<p>'+status('warn','Bewährungsphase · 24 h')+'</p><p>Webserver ✓ · Messzyklus ✓ · Konfiguration ✓. Kein neuer Upload während der Bewährung. Fehlendes Internet, Haus-WLAN, einzelne Sensoren oder SD-Karte lösen allein keinen Rückfall aus.</p><div class="row"><button type="button" onclick="otaDemo.trial(true)">24 h stabil simulieren</button><button type="button" class="button" onclick="otaDemo.trial(false)">Kritischen Fehler simulieren</button></div>':'<p>'+status(s.confirmed?'good':'neutral',s.confirmed?'✓ Rückfall-/Bewährungsprüfung simuliert':'○ Keine Bewährung aktiv')+'</p>')+
      (!s.manual?'<button type="button" class="button" onclick="otaDemo.manual(true)"'+dis(a||t)+'>Letzte funktionierende Version wiederherstellen</button>':'<p>Demo-Passwort: <strong>DEMO-184</strong>. Bitte keine realen Zugangsdaten eingeben.</p><label>Admin-Passwort<input type="password" id="otaDemoPass" autocomplete="off"></label><label><input type="checkbox" id="otaConfirmRollback"> Ich bestätige die Wiederherstellung von 1.8.3 RC 2 und der passenden Konfiguration.</label><div class="row"><button type="button" onclick="otaDemo.rollback()">Rückfall simulieren</button><button type="button" class="button" onclick="otaDemo.manual(false)">Abbrechen</button></div>')+
      '<p class="muted">Neue Messhistorie bleibt erhalten. Bei der Erstmigration muss der sichere Rückfall auf die ältere Software gesondert geprüft werden.</p>'+
      '<h4>Ereignisse</h4>'+(s.log.length?s.log.map(l=>'<p>'+esc(l)+'</p>').join(''):'<p class="muted">Noch keine simulierten Ereignisse.</p>')+'</details></div>';
  }
  document.addEventListener?.('scenariochange',reset);
  register('ota',page);
})();
