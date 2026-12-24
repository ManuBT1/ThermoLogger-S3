#pragma once
#include <Arduino.h>
static const char WEB_UI[] PROGMEM = R"TLHTML(<!doctype html><html lang="de"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>ThermoLogger S3</title><style>
:root{color-scheme:dark;--bg:#101820;--panel:#192530;--line:#354653;--text:#eaf1f5;--muted:#a9bcc8;--water:#64c5f6;--air:#ffb866;--accent:#a7d6a0}*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--text);font:15px system-ui,sans-serif}main,header{max-width:1100px;margin:auto;padding:16px}header{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap}h1{font-size:23px;margin:0}h2{font-size:17px;margin:0 0 14px}small,.muted{color:var(--muted)}nav{display:flex;flex-wrap:wrap;gap:7px;max-width:1100px;margin:auto;padding:0 16px}button,input,select{font:inherit;border:1px solid var(--line);border-radius:8px;background:#243440;color:var(--text);padding:9px 12px;min-width:0}button{cursor:pointer}button.active,button.primary{background:#335b51;border-color:#629781}button:disabled{opacity:.5}a{color:var(--water)}section[hidden]{display:none}article{background:var(--panel);border:1px solid var(--line);border-radius:12px;padding:17px;margin-bottom:12px}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:12px}.tile{background:var(--panel);border:1px solid var(--line);border-radius:12px;padding:16px}.value{font-size:30px;font-weight:650;font-variant-numeric:tabular-nums;margin:6px 0}.water{color:var(--water)}.air{color:var(--air)}.row{display:flex;gap:8px;align-items:center;flex-wrap:wrap}.notice{border-left:3px solid var(--air);padding:9px 12px;background:#392f25;border-radius:4px;margin:12px 0}.good{color:var(--accent)}.bad{color:#ffb2a7}canvas{width:100%;height:280px;display:block;touch-action:pan-y}label.field{display:flex;flex-direction:column;gap:5px;color:var(--muted)}label.check{display:flex;gap:8px;align-items:center;color:var(--text)}label.check input{width:18px;height:18px}.formgrid{display:grid;grid-template-columns:repeat(auto-fit,minmax(205px,1fr));gap:13px;margin:12px 0 20px}table{width:100%;table-layout:fixed;border-collapse:collapse;font-variant-numeric:tabular-nums}td,th{overflow-wrap:anywhere;vertical-align:top;text-align:left;padding:9px 6px;border-bottom:1px solid var(--line)}td:last-child{text-align:right}#tip{min-height:24px;color:var(--muted)}#message{min-height:22px;white-space:pre-wrap}pre{white-space:pre-wrap;overflow-wrap:anywhere}footer{max-width:1100px;margin:auto;padding:16px;color:var(--muted)}@media(max-width:480px){.grid{grid-template-columns:repeat(2,minmax(0,1fr))}.value{font-size:24px}main{padding:10px}article{padding:12px}}
[hidden]{display:none!important}#legend button{min-height:44px;overflow-wrap:anywhere;max-width:100%}#legend button[aria-pressed=false]{text-decoration:line-through;color:var(--muted);background:transparent}#moreCharts{display:inline-flex;align-items:center;min-height:44px;color:var(--water);text-underline-offset:4px}#curvePicker{border:1px solid var(--line);border-radius:12px;padding:12px;margin-bottom:12px}#curveOptions label{min-height:40px;overflow-wrap:anywhere}#curveOptions input{flex-shrink:0}summary{cursor:pointer;color:var(--muted);padding:10px 0}#curveNote{color:var(--air)}#legend{margin:8px 0}#curvePicker p{margin:6px 0}

:root[data-theme=light]{color-scheme:light;--bg:#eff4f7;--panel:#fff;--line:#c3d1db;--text:#142f40;--muted:#476174;--water:#03639a;--air:#994600;--accent:#176647}
[data-theme=light] :is(button:not(.tile),input,select){background:#f7fafc}
[data-theme=light] button:is(.active,.primary){background:#21644f;color:white}
[data-theme=light] .bad{color:#af2219}
[data-theme=light] .notice{background:#fff2df}
#themeSwitch{order:2;min-height:44px;margin-left:auto;display:inline-flex;align-items:center;gap:8px}
#themeSwitch::before{content:'☾';font-size:20px;line-height:1}
[data-theme=light] #themeSwitch::before{content:'☀'}
#connection{order:1;margin-left:auto}
@media(max-width:680px){#connection{order:3;flex-basis:100%}header{gap:8px}header h1{overflow-wrap:anywhere}header>div:first-child{flex:1;min-width:0}}
.tile{text-align:left;overflow-wrap:anywhere;position:relative}
.tile::after{content:'↘';position:absolute;top:6px;right:9px;color:var(--muted)}
.tile small{display:block;padding-right:10px}
.tile:is(:hover,:focus-visible){border-color:var(--water);outline:1px solid var(--water)}
#historyPanel{scroll-margin-top:10px}
#historyPanel h2{margin:0 auto 0 0}
input[type=color]{padding:3px;width:62px;height:42px;cursor:pointer}
.swatches{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-bottom:12px}
.swatches button[data-rgb]{width:34px;height:34px;border-radius:50%;border:1px solid var(--line);background:var(--rgb)}
.swatches button[aria-pressed=true]{outline:2px solid var(--text);outline-offset:2px}
.tile .value{display:block}
</style></head><body><header><div><h1 id="device">ThermoLogger S3</h1><small>Thermisches Monitoring · Offline</small></div><div id="connection" class="muted">Verbindung …</div><button id="themeSwitch" type="button" role="switch" aria-label="Dunkelmodus" aria-checked="true">Dunkel</button></header><nav id="nav"><button data-tab="dash" class="active">Übersicht</button><button data-tab="analysis">Analyse</button><button data-tab="reports">Tagesberichte</button><button data-tab="files">Messdaten</button><button data-tab="sensors">Sensoren</button><button data-tab="settings">Einstellungen</button><button data-tab="system">System</button></nav><main>
<div id="alarms" class="notice" hidden></div><div id="message" role="status"></div>
<section id="dash"><article><div class="row"><strong id="sensorOverview">Sensorstatus wird geladen …</strong><button id="dashSensors">Sensoren verwalten</button><span id="rtcBadge" class="muted">RTC wird geprüft …</span></div></article><h2>Aktuelle Werte</h2><div class="grid" id="tiles"></div><div class="grid" id="extraTiles" style="margin-top:12px"></div><article id="historyPanel" tabindex="-1" style="margin-top:12px"><div class="row" style="margin-bottom:14px"><h2>Messwertverlauf</h2><button id="restoreView" hidden>Zurück zur Auswahl</button></div><div class="row"><button data-period="1">Heute</button><button data-period="7">7 Tage</button><button data-period="30">30 Tage</button><button data-period="90">90 Tage</button></div><div class="row" style="margin:10px 0"><label>Von <input type="date" id="from"></label><label>Uhrzeit <select id="fromTime"><option value="00:00">00:00</option><option value="00:15">00:15</option><option value="00:30">00:30</option><option value="00:45">00:45</option><option value="01:00">01:00</option><option value="01:15">01:15</option><option value="01:30">01:30</option><option value="01:45">01:45</option><option value="02:00">02:00</option><option value="02:15">02:15</option><option value="02:30">02:30</option><option value="02:45">02:45</option><option value="03:00">03:00</option><option value="03:15">03:15</option><option value="03:30">03:30</option><option value="03:45">03:45</option><option value="04:00">04:00</option><option value="04:15">04:15</option><option value="04:30">04:30</option><option value="04:45">04:45</option><option value="05:00">05:00</option><option value="05:15">05:15</option><option value="05:30">05:30</option><option value="05:45">05:45</option><option value="06:00">06:00</option><option value="06:15">06:15</option><option value="06:30">06:30</option><option value="06:45">06:45</option><option value="07:00">07:00</option><option value="07:15">07:15</option><option value="07:30">07:30</option><option value="07:45">07:45</option><option value="08:00">08:00</option><option value="08:15">08:15</option><option value="08:30">08:30</option><option value="08:45">08:45</option><option value="09:00">09:00</option><option value="09:15">09:15</option><option value="09:30">09:30</option><option value="09:45">09:45</option><option value="10:00">10:00</option><option value="10:15">10:15</option><option value="10:30">10:30</option><option value="10:45">10:45</option><option value="11:00">11:00</option><option value="11:15">11:15</option><option value="11:30">11:30</option><option value="11:45">11:45</option><option value="12:00">12:00</option><option value="12:15">12:15</option><option value="12:30">12:30</option><option value="12:45">12:45</option><option value="13:00">13:00</option><option value="13:15">13:15</option><option value="13:30">13:30</option><option value="13:45">13:45</option><option value="14:00">14:00</option><option value="14:15">14:15</option><option value="14:30">14:30</option><option value="14:45">14:45</option><option value="15:00">15:00</option><option value="15:15">15:15</option><option value="15:30">15:30</option><option value="15:45">15:45</option><option value="16:00">16:00</option><option value="16:15">16:15</option><option value="16:30">16:30</option><option value="16:45">16:45</option><option value="17:00">17:00</option><option value="17:15">17:15</option><option value="17:30">17:30</option><option value="17:45">17:45</option><option value="18:00">18:00</option><option value="18:15">18:15</option><option value="18:30">18:30</option><option value="18:45">18:45</option><option value="19:00">19:00</option><option value="19:15">19:15</option><option value="19:30">19:30</option><option value="19:45">19:45</option><option value="20:00">20:00</option><option value="20:15">20:15</option><option value="20:30">20:30</option><option value="20:45">20:45</option><option value="21:00">21:00</option><option value="21:15">21:15</option><option value="21:30">21:30</option><option value="21:45">21:45</option><option value="22:00">22:00</option><option value="22:15">22:15</option><option value="22:30">22:30</option><option value="22:45">22:45</option><option value="23:00">23:00</option><option value="23:15">23:15</option><option value="23:30">23:30</option><option value="23:45">23:45</option></select></label><label>Bis <input type="date" id="to"></label><label>Uhrzeit <select id="toTime"><option value="">Tagesende (00:00 Folgetag)</option><option value="00:00">00:00</option><option value="00:15">00:15</option><option value="00:30">00:30</option><option value="00:45">00:45</option><option value="01:00">01:00</option><option value="01:15">01:15</option><option value="01:30">01:30</option><option value="01:45">01:45</option><option value="02:00">02:00</option><option value="02:15">02:15</option><option value="02:30">02:30</option><option value="02:45">02:45</option><option value="03:00">03:00</option><option value="03:15">03:15</option><option value="03:30">03:30</option><option value="03:45">03:45</option><option value="04:00">04:00</option><option value="04:15">04:15</option><option value="04:30">04:30</option><option value="04:45">04:45</option><option value="05:00">05:00</option><option value="05:15">05:15</option><option value="05:30">05:30</option><option value="05:45">05:45</option><option value="06:00">06:00</option><option value="06:15">06:15</option><option value="06:30">06:30</option><option value="06:45">06:45</option><option value="07:00">07:00</option><option value="07:15">07:15</option><option value="07:30">07:30</option><option value="07:45">07:45</option><option value="08:00">08:00</option><option value="08:15">08:15</option><option value="08:30">08:30</option><option value="08:45">08:45</option><option value="09:00">09:00</option><option value="09:15">09:15</option><option value="09:30">09:30</option><option value="09:45">09:45</option><option value="10:00">10:00</option><option value="10:15">10:15</option><option value="10:30">10:30</option><option value="10:45">10:45</option><option value="11:00">11:00</option><option value="11:15">11:15</option><option value="11:30">11:30</option><option value="11:45">11:45</option><option value="12:00">12:00</option><option value="12:15">12:15</option><option value="12:30">12:30</option><option value="12:45">12:45</option><option value="13:00">13:00</option><option value="13:15">13:15</option><option value="13:30">13:30</option><option value="13:45">13:45</option><option value="14:00">14:00</option><option value="14:15">14:15</option><option value="14:30">14:30</option><option value="14:45">14:45</option><option value="15:00">15:00</option><option value="15:15">15:15</option><option value="15:30">15:30</option><option value="15:45">15:45</option><option value="16:00">16:00</option><option value="16:15">16:15</option><option value="16:30">16:30</option><option value="16:45">16:45</option><option value="17:00">17:00</option><option value="17:15">17:15</option><option value="17:30">17:30</option><option value="17:45">17:45</option><option value="18:00">18:00</option><option value="18:15">18:15</option><option value="18:30">18:30</option><option value="18:45">18:45</option><option value="19:00">19:00</option><option value="19:15">19:15</option><option value="19:30">19:30</option><option value="19:45">19:45</option><option value="20:00">20:00</option><option value="20:15">20:15</option><option value="20:30">20:30</option><option value="20:45">20:45</option><option value="21:00">21:00</option><option value="21:15">21:15</option><option value="21:30">21:30</option><option value="21:45">21:45</option><option value="22:00">22:00</option><option value="22:15">22:15</option><option value="22:30">22:30</option><option value="22:45">22:45</option><option value="23:00">23:00</option><option value="23:15">23:15</option><option value="23:30">23:30</option><option value="23:45">23:45</option></select></label><button id="loadChart">Anzeigen</button></div><div class="row"><a href="#curvePicker" id="moreCharts" aria-controls="curvePicker" aria-expanded="false">Weitere Kurven anzeigen</a></div>
<div id="curvePicker" hidden>
<strong>Kurven auswählen</strong><p>Die Auswahl wird auf dem ThermoLogger gespeichert und auch im privaten Browser nach einem Neustart wiederhergestellt. Zusatzwerte werden von der SD-Karte gelesen.</p>
<div id="curveOptions" class="formgrid"></div>
<div class="row"><button id="applyCurves" class="primary">Auswahl übernehmen</button><button id="cancelCurves">Abbrechen</button><button id="curveSettings">Zu den Einstellungen</button></div></div>
<div role="status" id="curveNote"></div>
<div class="row" id="legend" role="group" aria-label="Zeitreihen ein- und ausblenden"></div>
<small>Zum Aus- oder Einblenden auf einen Namen tippen.</small>
<div id="axisInfo" class="muted"></div><div style="overflow-x:auto"><canvas style="touch-action:pan-x pan-y" id="chart" aria-label="Messwertverlauf"></canvas></div><div id="tip"></div><div id="additional"></div>
<details><summary>Hilfe zu den Kurven</summary><p>Wähle den Zeitraum und tippe auf „Anzeigen“. Über „Weitere Kurven anzeigen“ kannst du aktive Fühler und Messwerte ergänzen. Temperatur steht links, relative Luftfeuchte rechts auf einer Skala von 0 bis 100 %. Weitere Einheiten erhalten jeweils eine eigene Skala rechts. Kurven gleicher Einheit teilen sich eine Skala.</p><p>Durchgestrichene Namen sind ausgeblendet. Erneutes Tippen zeigt die Kurve wieder. Die Aufzeichnung läuft unverändert weiter.</p><p>Fehlt ein Fühler? Prüfe unter „Sensoren“ seine Zuordnung oder aktiviere unter „Einstellungen“ den passenden Feuchtesensor. Fehlende Messwerte bleiben als Lücken sichtbar.</p></details></article></section>
<section id="analysis" hidden><article><h2>Abkühlprognose</h2><p class="muted" id="modelInfo">Noch keine Modelldaten.</p><div class="row"><label>Angenommene Außenluft (°C) <input id="scenario" type="number" step="0.5" placeholder="Aktueller Wert"></label><button id="predict">Berechnen</button></div><canvas id="forecast"></canvas><div id="forecastResult"></div><p class="muted">Szenario bei konstanter Außenluft, ohne explizite Sonne, Wind, Wasserzuflüsse oder Eisbildung. Keine Wettervorhersage.</p></article><article><h2>Heizbedarfsabschätzung</h2><div id="heating"></div><small>Empirischer Wärmeverlustkoeffizient; kein Nachweis zur Heizungsdimensionierung.</small></article></section>
<section id="reports" hidden><article><h2>Statistischer Tagesbericht</h2><div class="row"><input type="date" id="reportDate"><label>Von <select id="reportStart"></select></label><label>Bis <select id="reportStop"></select></label><button id="loadReport">Anzeigen</button><button id="reportCsv">CSV exportieren</button></div><div id="reportBody"></div><div id="probeReport"></div></article><article><h2>Monats- und Jahresvergleich</h2><div class="row"><label>Von <input type="date" id="reportFrom"></label><label>Bis <input type="date" id="reportTo"></label><button id="compare">Vergleichen / CSV</button></div><div id="compareBody"></div><small>Es werden vorhandene Tagesberichte einzeln geladen. Maximal 366 Tage.</small></article></section>
<section id="files" hidden><article><h2>Rohdaten / CSV</h2><div class="row"><button id="refreshFiles">Dateiliste laden</button><a href="/api/download?date=events">Ereignisprotokoll</a><a href="/api/download?date=calibration-history">Offsetänderungen (CSV)</a><a href="/api/download?date=replacements">Fühlertausch (CSV)</a></div><div id="fileList"></div><hr><h2>Excel-Export</h2><div class="row"><label>Von <input id="exportFrom" type="date"></label><label>Bis <input id="exportTo" type="date"></label><button id="export">Zeitraum exportieren</button></div><p class="muted">Bis 93 Tage pro Export. Deutsche Dezimaltrennzeichen, UTC-ISO und Ortszeit mit Zeitzonenabkürzung. Rohdatei bleibt unverändert.</p></article></section>
<section id="settings" hidden><article><h2>Firmware aktualisieren</h2>
<p>Nur über ein vertrauenswürdiges Netz oder VPN. Web-Update unten aktivieren und speichern. Die SD-Karte und alle aktiven Hauptfühler müssen funktionieren. Nur die App-BIN verwenden. Den Tab nach dem Upload geöffnet lassen. Ohne Bestätigung nach dem Selbsttest startet nach zwei Minuten die vorherige Firmware.</p>
<div class="row"><input type="file" id="image" accept=".bin"><input id="checksum" placeholder="SHA-256 aus SHA256SUMS.txt" maxlength="64"><button id="install">Update installieren</button></div><p role="status" id="otaInfo"></p></article><article><h2>Sensoren und Anschlüsse</h2><p>Temperaturfühler ein-/ausschalten, Namen vergeben und ihre erkannten Anschlüsse prüfen.</p><button id="manageSensors">Sensorverwaltung öffnen</button></article><article><h2>Gerät neu starten</h2><p>Die Messung wird kurz unterbrochen. Gespeicherte Messdaten und Einstellungen werden nicht gelöscht.</p><button id="restartDevice" type="button">Gerät neu starten</button><p id="restartInfo" role="status"></p></article><article><h2>Konfigurationsbackup</h2><p>JSON-Sicherung ohne Passwörter. Beim Import bleiben bestehende Passwörter erhalten; Messdaten werden nicht verändert.</p><div class="row"><button id="backupConfig" type="button">Konfiguration herunterladen</button><input id="restoreConfigFile" type="file" accept=".json,application/json"><button id="restoreConfig" type="button">Konfiguration importieren</button></div><p id="backupInfo" role="status"></p></article><article><h2>Konfiguration</h2><p class="muted">Netzwerkänderungen lösen einen Neustart aus. Leere Passwortfelder behalten den bisherigen Wert.</p><form id="configForm"><div id="fields"></div><h2>Messwerte und Reihenfolge</h2><p>Die Auswahl ändert nur die Anzeige. Im Messwertverlauf lassen sich über „Weitere Kurven anzeigen“ zusätzliche Reihen auswählen.</p><div id="layout"></div><button class="primary" type="submit">Einstellungen speichern</button></form></article></section>
<section id="system" hidden><article><h2>Zeit und Diagnose</h2><div id="diagnostics"></div><button id="syncTime">Uhrzeit vom Smartphone übernehmen</button><p class="muted">Interne Zeit UTC; Anzeige Europe/Berlin. Bei ungültiger Uhrzeit wird nicht auf SD protokolliert. OTA und MQTT sind optionale lokale Dienste; kein Internetzugriff auf das Gerät freigeben.</p></article>
<article><h2>SD-Karte prüfen</h2><p>Automatisch: bekannte SDMMC-Profile mit reduziertem Takt, danach SPI für ESPS3 RE:1.0. Eine Karte gilt erst nach einem erfolgreichen Schreib-/Lesetest als bereit. Es wird niemals automatisch formatiert.</p><div class="row"><button id="sdTest">SD Schreib-/Lesetest</button><button id="sdReinit">SD neu initialisieren</button><button id="saveDiagnosis">Diagnose herunterladen</button></div><div id="sdHardware"></div><details><summary>Versuchsprotokoll</summary><pre id="sdTrace"></pre></details><p class="muted">SDHC/FAT32, stabile Versorgung und saubere Kontakte prüfen. Ein Softwaretest kann „keine Karte“, falsche Pins und Kontaktfehler beim fehlgeschlagenen Mount nicht sicher unterscheiden. Nach SPI-Betrieb kann zum Wechsel auf SDMMC ein vollständiges Aus- und Einschalten nötig sein.</p></article>
<article><h2>RGB-LED prüfen</h2><div id="ledHardware"></div><button id="ledTest">LED-Farbtest starten</button><p>Je 0,8 Sekunden: Rot → Grün → Blau → Weiß → Aus, anschließend wieder die Statusanzeige. Der Test funktioniert auch bei abgeschalteter Status-LED. Bitte die Farben am Gerät beobachten; die LED besitzt keinen Rückkanal.</p></article>
<article><h2>Sensoranschlüsse</h2><p>Die Sensorverwaltung zeigt jede erkannte ROM-Adresse mit IO4 oder IO5 und aktuellem Rohwert.</p><button id="systemSensors">Sensorverwaltung öffnen</button></article>
<article><h2>RTC DS3231 prüfen</h2><p id="rtcState">Noch nicht geprüft</p><div id="rtcDetails"></div><div class="row"><button id="rtcTest">RTC prüfen</button><button id="rtcSync">RTC auf Browserzeit stellen</button></div><p class="muted">SDA an IO6, SCL an IO7, Versorgung und Pull-ups nach 3V3. Ein gesetztes OSF zeigt eine frühere Taktunterbrechung; die Batteriespannung kann diese Hardware nicht messen.</p></article></section>
<section id="sensors" hidden><article><h2>Temperatursensoren</h2><p>Hier werden alle DS18B20 an IO4 und IO5 erkannt. Für eine neue Messreihe den vorgeschlagenen Fühler aktivieren, benennen und speichern. Für einen Austausch am bisherigen Kanal „Fühler ersetzen“ wählen.</p><div class="row"><button id="scanSensors">Fühler suchen</button><button id="reloadSensors">Einstellungen neu laden</button><strong id="sensorSummary"></strong></div><details><summary>Erkannte Fühler und Anschlüsse</summary><div id="sensorDiscovery"></div></details><p class="muted">Die Wärmeanalyse nutzt Fühler 1 und 2. Die Werte der Fühler 3 bis 8 stehen in der ergänzenden CSV-Datei.</p></article><form id="sensorForm"><div id="sensorCards"></div><article><button type="submit" class="primary">Sensoren speichern</button><p id="sensorSaveState" role="status"></p></article></form></section>
</main><footer>ThermoLogger S3 · Firmware <span id="footerVersion">–</span> · Lokaler Betrieb ohne Cloud</footer><script>
'use strict';document.getElementById('restartDevice').onclick=async()=>{if(!confirm('ThermoLogger jetzt neu starten?'))return;const b=document.getElementById('restartDevice'),p=document.getElementById('restartInfo');b.disabled=true;try{const r=await fetch('/api/restart',{method:'POST',headers:{'X-Thermo':'restart','Content-Type':'application/json'},body:'{}'});if(!r.ok)throw Error(await r.text());p.textContent='Neustart angefordert. Bitte nach kurzer Wartezeit neu verbinden.';setTimeout(()=>{b.disabled=false},15000)}catch(e){p.textContent='Neustart nicht bestätigt: '+e.message;b.disabled=false}}; const $=id=>document.getElementById(id);let sensorState={},state={},series=null,forecastSeries=null,reportData=null,settingsLoaded=false,chartBusy=false,lastDay='';const fmt=(x,n=2)=>Number.isFinite(x)?x.toLocaleString('de-DE',{minimumFractionDigits:n,maximumFractionDigits:n}):'—';const dateText=t=>t?new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',dateStyle:'short',timeStyle:'medium'}).format(new Date(t*1000)):'—';const dt=new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit',hour:'2-digit',minute:'2-digit',second:'2-digit',timeZoneName:'short'});const keyDate=d=>new Intl.DateTimeFormat('sv-SE',{timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit'}).format(d);function shift(d,n){let t=new Date(d+'T12:00:00Z');t.setUTCDate(t.getUTCDate()+n);return t.toISOString().slice(0,10)}function msg(t,bad=false){$('message').textContent=t;$('message').className=bad?'bad':'good'}async function api(url,body){let r=await fetch(url,body===undefined?{cache:'no-store'}:{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});if(!r.ok)throw Error(await r.text());return r.json()}function tile(label,v,unit,klass=''){let d=document.createElement('button');d.type='button';d.className='tile';let a=document.createElement('small');a.textContent=label;let b=document.createElement('span');b.className='value '+klass;b.textContent=fmt(v)+' '+unit;d.append(a,b);return d}function table(el,rows){el.replaceChildren();let t=document.createElement('table');for(let [k,v] of rows){let r=t.insertRow();r.insertCell().textContent=k;let cell=r.insertCell();if(v instanceof Node)cell.append(v);else cell.textContent=v}el.append(t)}function wifiIndicator(s){const connected=s.wifiConnected&&Number.isFinite(s.wifiRssi),v=s.wifiRssi;const level=connected?(v>=-55?4:v>=-67?3:v>=-75?2:1):0;const labels=['Nicht verbunden','Schwach','Mäßig','Gut','Sehr gut'];const wrap=document.createElement('span');wrap.style.cssText='display:inline-flex;align-items:center;gap:8px;flex-wrap:wrap';const bars=document.createElement('span');bars.setAttribute('aria-hidden','true');bars.style.cssText='display:inline-flex;align-items:flex-end;gap:3px;height:20px';for(let i=1;i<=4;i++){const b=document.createElement('span');b.style.cssText='display:inline-block;width:5px;border-radius:2px;height:'+ (4+i*4)+'px;background:currentColor;opacity:'+(i<=level?1:0.2);bars.append(b)}wrap.append(bars,document.createTextNode(labels[level]+(connected?' ('+v+' dBm)':'')));return wrap}function currentDay(){return state.day||keyDate(new Date())}function dates(d){for(let id of ['from','to','reportDate','reportFrom','reportTo','exportFrom','exportTo'])if(!$(id).value)$(id).value=d}const orderDefault='ABCDEFGHIJKLMNOPQRSTUVWXY';
function metricsFor(c){
 let rows=[[c.waterName||'Fühler 1','°C',c.water,c.waterEnabled!==false],[c.airName||'Fühler 2','°C',c.air,c.airEnabled!==false],['Luftfeuchte','%',c.rh,c.humidityEnabled],['Taupunkt','°C',c.dew,c.humidityEnabled]];
 for(let i=0;i<6;i++)rows.push([c.probes?.[i]||'Fühler '+(i+3),'°C',c.channels?.[i],!!c.probes?.[i]]);
 for(let b=0;b<2;b++)for(let k=0;k<4;k++)rows.push([(b?c.outside:c.inside)+' · '+['Temperatur','Luftfeuchte','Taupunkt','Absolute Feuchte'][k],['°C','%','°C','g/m³'][k],c.channels?.[6+4*b+k],b?c.dhtOut:c.dhtIn]);
 rows.push(['Differenz','K',c.difference,true],['Wärmekapazität','kWh/K',c.heatCapacity,true],['Trend Wasser 6 h','K/h',c.trend6,true],['Trend Wasser 24 h','K/h',c.trend24,true],['Absolute Feuchte','g/m³',c.absHumidity,c.humidityEnabled],['Reifpunkt','°C',c.frostPoint,c.humidityEnabled],['Dampfdruckdifferenz','hPa',c.vaporDeficit,c.humidityEnabled]);
 return rows;
}
function ordered(c){return [...(c.displayOrder||orderDefault)].map(x=>orderDefault.indexOf(x))}
function displayTiles(){
 let rows=metricsFor(state),root=$('tiles'),focused=document.activeElement?.dataset?.tile;
 root.replaceChildren();
 for(let i of ordered(state)){
  let [label,u,v,on]=rows[i];
  if(on&&((state.dashboard??33554431)&1<<i)){
   const card=tile(label,v,u,i===0?'water':i===1?'air':'');
   if(probeIndex(i)>=0)card.style.borderLeft='5px solid '+lineColor(i);
   card.dataset.tile=i;
   card.title=label+' im Messwertverlauf anzeigen';
   card.onclick=()=>showSingle(i);
   const alarms=state.alarms||[];
   const warnings=i===0?[[2,'Vorwarnung'],[3,'Kritischer Grenzwert'],[4,'Frostgefahr']]:i===1?[[0,'Vorwarnung'],[1,'Frost']]:[];
   const active=warnings.filter(([index])=>alarms[index]).map(([,name])=>name);
   if(active.length){
    const note=document.createElement('div');
    note.className='bad';note.style.marginTop='6px';
    note.textContent='⚠ '+active.join(' · ');
    card.append(note);
   }
   root.append(card);if(String(i)===focused)card.focus({preventScroll:true});
  }
 }
}
$('backupConfig').onclick=async()=>{try{const data=await api('/api/config');const url=URL.createObjectURL(new Blob([JSON.stringify(data,null,2)],{type:'application/json'}));const a=document.createElement('a');a.href=url;a.download='thermologger-config.json';a.click();setTimeout(()=>URL.revokeObjectURL(url),1000);$('backupInfo').textContent='Sicherung erstellt (ohne Passwörter).'}catch(e){$('backupInfo').textContent=e.message}};
$('restoreConfig').onclick=async()=>{const b=$('restoreConfig'),f=$('restoreConfigFile').files[0];if(!f||f.size>8192){$('backupInfo').textContent='Bitte eine JSON-Datei bis 8 KiB auswählen.';return}try{const data=JSON.parse(await f.text());if(!data||Array.isArray(data)||typeof data!=='object'||typeof data.name!=='string'||!Array.isArray(data.extraSensors))throw Error('Keine gültige ThermoLogger-Konfiguration');for(const key of ['apPass','adminPass','wifiPass','mqttPass'])delete data[key];if(!confirm('Gespeicherte Einstellungen überschreiben? Ein Neustart kann erforderlich sein.'))return;b.disabled=true;const result=await api('/api/config',data);$('backupInfo').textContent=result.restart?'Import gespeichert; Gerät startet neu.':'Import gespeichert.';settingsLoaded=false;if(!result.restart)await loadSettings()}catch(e){$('backupInfo').textContent='Import fehlgeschlagen: '+e.message}finally{b.disabled=false}};
let layout=[];
function editLayout(c){
 const rows=metricsFor({...c,probes:c.extraSensors.map(x=>x.name)});
 layout=ordered(c).map(i=>({i,name:rows[i][0],dash:!!((c.dashboard??33554431)&1<<i),stats:!!((c.statistics??262143)&1<<i)}));
 function render(){
  let root=$('layout');root.replaceChildren();
  layout.forEach((v,n)=>{
   let line=document.createElement('div');line.className='row';
   for(let delta of [-1,1]){
    let a=document.createElement('button');a.type='button';a.textContent=delta<0?'↑':'↓';a.disabled=!layout[n+delta];
    a.onclick=()=>{layout.splice(n,1);layout.splice(n+delta,0,v);render()};line.append(a);
   }
   for(let key of ['dash','stats']){
    let label=document.createElement('label'),x=document.createElement('input');x.type='checkbox';x.checked=v[key];x.onchange=()=>v[key]=x.checked;
    if(key==='stats'&&v.i>=18)continue;
    label.append(x,document.createTextNode(key==='dash'?'Übersicht':'Statistik'));line.append(label);
   }
   line.append(document.createTextNode(v.name));root.append(line);
  });
 }
 render();
}
function layoutBody(){
 let d={displayOrder:'',dashboard:0,statistics:0};
 for(let x of layout){d.displayOrder+=orderDefault[x.i];if(x.dash)d.dashboard|=1<<x.i;if(x.stats)d.statistics|=1<<x.i}
 return d;
}
function visible(i){return !!((state.statistics??262143)&1<<i)}
function reportVisible(k){
 let groups=[['water','coverageW','wmin','wmax','energy','power','delta'],['air','coverageA','amin','amax','frostHours','frostDegree'],['rh'],['dew']];
 let i=groups.findIndex(g=>g.includes(k));return i<0||visible(i);
}
async function extraRows(day){
 let r=await fetch('/api/download?extra=1&date='+day,{cache:'no-store'});
 if(r.status===404)return [];
 if(!r.ok)throw Error('Zusatzdaten konnten nicht geladen werden');
 return (await r.text()).split('\n').slice(1).map(l=>l.trim().split(';').map(v=>v===''?NaN:Number(v))).filter(r=>r.length===15&&Number.isFinite(r[0]));
}
const darkPalette=['#64c5f6','#ffb866','#72e9b5','#e6a3ff','#ff858c','#c3de64','#ef91bc','#4ee4df','#a5abff','#fac977','#75e29c','#8ab7ff','#f2dc59','#caacff','#ffa38c','#ffd36b','#77d1cf','#ffabb1','#ffd179','#d2a2eb','#9fb0ff','#79dad5','#ff8bd2','#c9adff','#ffada0'];
const lightPalette=['#03639a','#994600','#007752','#762cb0','#b52637','#5c7400','#a5256a','#006e70','#4245b1','#925200','#227741','#1c59a0','#866000','#65378f','#ae4521','#875900','#007479','#ad3464','#936100','#885089','#3546b6','#006369','#b51672','#6e50ae','#ad3337'];
let palette=darkPalette;
function probeIndex(i){return i<2?i:i>=4&&i<10?i-2:-1}
function rgbHex(n){return '#'+n.toString(16).padStart(6,'0')}
function lineColor(i){
 const n=state.probeColors?.[probeIndex(i)];
 return Number.isInteger(n)&&n>=0&&n<=0xffffff?rgbHex(n):palette[i];
}
function setTheme(light){
 document.documentElement.dataset.theme=light?'light':'dark';
 palette=light?lightPalette:darkPalette;
 $('themeSwitch').textContent=light?'Hell':'Dunkel';
 $('themeSwitch').setAttribute('aria-checked',String(!light));
}
try{setTheme(localStorage.getItem('thermologger.theme')==='light')}catch(e){setTheme(false)}
$('themeSwitch').onclick=()=>{
 setTheme(palette===darkPalette);
 try{localStorage.setItem('thermologger.theme',document.documentElement.dataset.theme)}catch(e){}
 displayTiles();renderLegend();redrawCurves();
 document.querySelectorAll('.swatches input[data-auto]').forEach(x=>x.value=palette[Number(x.dataset.auto)]);
 if(!$('analysis').hidden)predict();
};
function showSingle(id){
 solo=id;soloHidden=false;closePicker();
 $('restoreView').hidden=false;
 if(series)loadCurves();else{renderLegend();chart()}
 const panel=$('historyPanel');
 panel.focus({preventScroll:true});panel.scrollIntoView({block:'start'});
}
function exitSingle(){
 solo=null;soloHidden=false;$('restoreView').hidden=true;
}
$('restoreView').onclick=()=>{
 exitSingle();closePicker();
 if(series)loadCurves();else renderLegend();
};
function isHidden(i){return solo===null?hiddenCurves.has(i):soloHidden}

let selectedCurves=null,solo=null,soloHidden=false,hiddenCurves=new Set(),curveJob=0,lastChartSave=null,curvesLoaded=false,curveSaveQueue=Promise.resolve();const curveStoreKey='thermologger.curves.v1';try{const saved=JSON.parse(localStorage.getItem(curveStoreKey)||'null');if(Array.isArray(saved?.selected))selectedCurves=new Set(saved.selected.filter(i=>Number.isInteger(i)&&i>=0&&i<25));if(Array.isArray(saved?.hidden))hiddenCurves=new Set(saved.hidden.filter(i=>Number.isInteger(i)&&i>=0&&i<25));}catch(e){}
function persistCurves(){
 const data={selected:selectedCurves?[...selectedCurves]:null,hidden:[...hiddenCurves]};
 try{localStorage.setItem(curveStoreKey,JSON.stringify(data))}catch(e){}
 if(typeof api!=='function')return;
 curveSaveQueue=curveSaveQueue.catch(()=>{}).then(()=>api('/api/curves',data)).catch(e=>{$('curveNote').textContent='Kurvenauswahl konnte nicht im Gerät gespeichert werden: '+e.message;});
}
async function loadSavedCurves(){
 const saved=await api('/api/curves');
 selectedCurves=Array.isArray(saved.selected)?new Set(saved.selected.filter(i=>Number.isInteger(i)&&i>=0&&i<25)):null;
 hiddenCurves=new Set(Array.isArray(saved.hidden)?saved.hidden.filter(i=>Number.isInteger(i)&&i>=0&&i<25):[]);
 curvesLoaded=true;
}
function curveIds(){
 if(solo!==null)return [solo];
 const rows=metricsFor(state);
 return ordered(state).filter(i=>i<25&&(i<2||rows[i][3])&&(selectedCurves?selectedCurves.has(i):i<2&&visible(i)));
}
function openPicker(){
 const box=$('curveOptions'),rows=metricsFor(state),ids=curveIds();
 box.replaceChildren();
 for(const i of ordered(state)){
  if(i>=25||i>=2&&!rows[i][3])continue;
  const label=document.createElement('label'),check=document.createElement('input');
  label.className='check';check.type='checkbox';check.value=String(i);
  check.checked=ids.includes(i);
  label.append(check,document.createTextNode(rows[i][0]+' ('+rows[i][1]+')'));
  box.append(label);
 }
 $('curvePicker').hidden=false;
 $('moreCharts').setAttribute('aria-expanded','true');
}
function closePicker(){
 if($('curveNote').textContent==='Bitte mindestens eine Kurve auswählen.')$('curveNote').textContent='';
 $('curvePicker').hidden=true;
 $('moreCharts').setAttribute('aria-expanded','false');
}
$('moreCharts').onclick=e=>{
 e.preventDefault();
 if($('curvePicker').hidden)openPicker();else closePicker();
};
$('applyCurves').onclick=async()=>{
 const ids=Array.from($('curveOptions').querySelectorAll('input:checked'),x=>Number(x.value));
 if(!ids.length){$('curveNote').textContent='Bitte mindestens eine Kurve auswählen.';return}
 exitSingle();selectedCurves=new Set(ids);hiddenCurves.clear();persistCurves();closePicker();
 if(!series)return chart();
 await loadCurves();
};
$('cancelCurves').onclick=closePicker;
$('curveSettings').onclick=()=>showTab('settings');
function curveAxes(lines,points){
 const axes=new Map();
 lines.forEach(({unit,color},i)=>{
  if(!axes.has(unit))axes.set(unit,{unit,color,lo:Infinity,hi:-Infinity,count:0});
  const axis=axes.get(unit);
  axis.count++;
  for(const row of points){
   const v=row[i+1];
   if(Number.isFinite(v)){axis.lo=Math.min(axis.lo,v);axis.hi=Math.max(axis.hi,v)}
  }
 });
 for(const a of axes.values()){
  if(a.unit==='%'){a.lo=0;a.hi=100;a.precision=0;continue}
  if(!Number.isFinite(a.lo)){a.lo=0;a.hi=1}
  const padding=Math.max((a.hi-a.lo)*.06,a.lo===a.hi?1:.001);
  const step=Math.pow(10,Math.floor(Math.log10((a.hi-a.lo+2*padding)/5)));
  a.lo=Math.floor((a.lo-padding)/step)*step;
  a.hi=Math.ceil((a.hi+padding)/step)*step;
  a.precision=Math.max(1,Math.min(5,1-Math.floor(Math.log10((a.hi-a.lo)/5))));
 }
 return [...axes.values()].sort((a,b)=>{
  const rank=u=>u==='°C'?0:u==='%'?1:2;
  return rank(a.unit)-rank(b.unit);
 });
}
function redrawCurves(){
 if(!series)return;
 const rows=metricsFor(state),active=curveIds().filter(i=>!isHidden(i));
 const lines=active.map(i=>({label:rows[i][0],color:lineColor(i),unit:rows[i][1]}));
 const points=series.points.map((r,k)=>[r[0],...active.map(i=>i<2?r[i+1]:series.extra?.[i]?.[k])]);
 const tip=$('tip'),canvas=$('chart'),notes=$('additional');
 notes.replaceChildren();
 tip.textContent=series.swapError?'Tauschprotokoll nicht verfügbar.':'Diagramm berühren, um Messwerte abzulesen.';
 const swaps=(series.swaps||[]).filter(s=>active.includes(s.number<=2?s.number-1:s.number+1));
 for(const swap of swaps){
  const note=document.createElement('small');
  note.textContent=dateText(swap.time)+' · Fühler '+swap.number+' ersetzt · '+swap.from+' → '+swap.to;
  notes.append(note);
 }
 draw(canvas,{...series,points,lines,tip,swaps});
}
function legendLabel([name,unit,value]){
 return name+' · '+(Number.isFinite(value)?fmt(value)+' '+unit:'—');
}
function updateLegend(connected=true){
 const rows=metricsFor(state),buttons=[...$('legend').querySelectorAll('button[data-metric]')];
 if(connected&&buttons.map(b=>b.dataset.metric).join(',')!==curveIds().join(','))return renderLegend();
 for(const b of buttons)b.textContent=connected?legendLabel(rows[b.dataset.metric]):rows[b.dataset.metric][0]+' · —';
}
function renderLegend(){
 const root=$('legend'),rows=metricsFor(state);
 root.replaceChildren();
 for(const i of curveIds()){
  const b=document.createElement('button');
  b.type='button';b.dataset.metric=i;b.textContent=legendLabel(rows[i]);
  b.style.borderLeft='5px solid '+lineColor(i);
  const mark=()=>b.setAttribute('aria-pressed',String(!isHidden(i)));
  mark();
  b.onclick=()=>{
   if(solo!==null){soloHidden=!soloHidden;mark();redrawCurves();return}
   if(hiddenCurves.has(i))hiddenCurves.delete(i);else hiddenCurves.add(i);
   mark();persistCurves();redrawCurves();
  };
  root.append(b);
 }
}
async function loadCurves(){
 const job=++curveJob,s=series,ids=curveIds(),note=$('curveNote');
 renderLegend();
 note.textContent=ids.length?'':'Über „Weitere Kurven anzeigen“ Messwerte auswählen.';
 if(!s.extra)s.extra={};
 if(ids.includes(2)&&!s.extra[2])s.extra[2]=s.points.map(r=>r[3]);
 redrawCurves();
 const missing=ids.filter(i=>i>=2&&!s.extra?.[i]);
 if(!missing.length)return;
 note.textContent='Lade zusätzliche Messwerte …';
 try{
  await additional(s,missing,job);
  if(job===curveJob){note.textContent='';redrawCurves()}
 }catch(e){if(job===curveJob)note.textContent=e.message+' Auswahl erneut übernehmen.'}
}
// Calculate derived curves from recorded interval values, never from the current reading.
function derived(i,r,windowRows){
 const [t,,w,a,,,,,rh]=r;
 if(i===18)return w-a;
 if(i===19)return r[14]>0?1.163*r[14]:NaN;
 if(i===20||i===21){
  if(!Number.isFinite(w)||!Number.isFinite(a)||r[10]<.7*r[13]||r[11]<.7*r[13])return NaN;
  windowRows.push([t,w]);
  while(windowRows[0][0]<t-(i===20?6:24)*3600)windowRows.shift();
  let sx=0,sy=0,xx=0,xy=0,n=windowRows.length;
  for(const [stamp,y] of windowRows){let x=(stamp-t)/3600;sx+=x;sy+=y;xx+=x*x;xy+=x*y}
  const den=n*xx-sx*sx;
  return n>=4&&den>0?(n*xy-sx*sy)/den:NaN;
 }
 const vapor=x=>6.112*Math.exp(17.62*x/(243.12+x)),p=vapor(a)*rh/100;
 if(i===22)return rh>0?216.7*p/(273.15+a):NaN;
 if(i===23){const g=Math.log(p/6.112),fp=272.62*g/(22.46-g);return fp<=0?fp:NaN}
 return vapor(w)-p;
}
async function additional(s,ids,job){
 const windows=ids.map(()=>[]),trend=ids.some(i=>i===20||i===21);
 const first=keyDate(new Date(s.from*1000));
 let sums=ids.map(()=>s.points.map(()=>[0,0]));
 for(let day=trend?shift(first,-1):first;day<=keyDate(new Date((s.to-1)*1000));day=shift(day,1)){
  if(job!==curveJob||s!==series)return;
  for(let extra of [false,true]){
   if(job!==curveJob||s!==series)return;
   if(!ids.some(i=>(i>=4&&i<18)===extra))continue;
   let data;
   if(extra)data=await extraRows(day);
   else{
    let res=await fetch('/api/download?date='+day,{cache:'no-store'});
    if(res.status===404)continue;
    if(!res.ok)throw Error('Messdatei nicht verfügbar');
    data=(await res.text()).split('\n').slice(1).map(l=>l.trim().split(';').map(v=>v===''?NaN:Number(v)));
   }
   for(let r of data){
    if(!(r[0]<=s.to)||(!trend&&r[0]<=s.from))continue;
    let bin=Math.floor((r[0]-1-s.from)/s.step);
    ids.forEach((i,j)=>{
     if((i>=4&&i<18)!==extra)return;
     let v=i>=18?derived(i,r,windows[j]):r[extra?i-3:i+6];
     if(!sums[j][bin])return;
     if(Number.isFinite(v)){sums[j][bin][0]+=v;sums[j][bin][1]++}
    });
   }
  }
 }
 if(job!==curveJob||s!==series)return;
 ids.forEach((i,j)=>{s.extra[i]=sums[j].map(([sum,n])=>n?sum/n:null)});
}
$('reportStart').innerHTML=$('fromTime').innerHTML;
$('reportStop').innerHTML=$('toTime').innerHTML;
$('install').onclick=async()=>{
 const file=$('image').files[0],sha=$('checksum').value.trim(),out=$('otaInfo');
 if(!file||!file.name.endsWith('.bin')||!/^[a-f0-9]{64}$/i.test(sha)){out.textContent='App-BIN und 64-stelligen SHA-256-Wert angeben.';return}
 $('install').disabled=true;
 try{
  let before=await api('/api/ota/readiness');
  if(!before.safeWebOtaReady)throw Error(before.knownLoader?'Web-Update aktivieren, SD und Messbetrieb prüfen.':'USB-Installation mit passendem Bootloader erforderlich.');
  if(!confirm('Firmware installieren? Diesen Tab bis zur Bestätigung geöffnet lassen.'))return;
  let form=new FormData();form.append('firmware',file);
  out.textContent='Übertrage und prüfe Firmware …';
  let res=await fetch('/api/ota/upload',{method:'POST',headers:{'X-SHA256':sha,'X-Thermo':String(file.size)},body:form});
  if(!res.ok)throw Error(await res.text());
  let target=await res.json();
  out.textContent='Neustart und Selbsttest. Tab geöffnet lassen und ggf. WLAN neu verbinden.';
  let end=Date.now()+150000;
  while(Date.now()<end){
   await new Promise(resolve=>setTimeout(resolve,3000));
   let data;
   try{let r=await fetch('/api/ota/confirm',{method:'POST',headers:{'X-Thermo':'confirm'},body:'{}',signal:AbortSignal.timeout(4500)});if(!r.ok)continue;data=await r.json()}catch{continue}
   if(data.boot===before.boot||data.pending)continue;
   out.textContent=(data.slot===target.slot?'Update bestätigt. ':'Rückkehr zur vorherigen Version. ')+'Firmware '+data.firmware+' · Seite neu laden.';return;
  }
  throw Error('Keine Bestätigung erhalten. WLAN und aktive Version prüfen.');
 }catch(e){out.textContent=e.message}finally{$('install').disabled=false}
};

async function refresh(){try{const oldColors=state.probeColors;state=await api('/api/status');if(JSON.stringify(oldColors)!==JSON.stringify(state.probeColors)&&series){renderLegend();redrawCurves()}if(!curvesLoaded){try{await loadSavedCurves()}catch(e){$('curveNote').textContent='Kurvenauswahl vom Gerät nicht verfügbar: '+e.message}}$('footerVersion').textContent=state.version||'unbekannt';$('device').textContent=state.name;$('connection').textContent=(state.sd?'SD bereit':'SD gestört')+' · '+(state.epoch?dateText(state.epoch):'Uhr ungültig');$('connection').className=state.sd&&state.epoch?'good':'bad';dates(currentDay());displayTiles();updateLegend();try{await refreshSensors()}catch(e){sensorState={};$('sensorOverview').textContent='Sensorstatus nicht erreichbar'}try{await refreshRTC()}catch(e){$('rtcBadge').textContent='RTC-Status nicht erreichbar'}let notes=[];if(!state.sd)notes.push('SD nicht verfügbar; RAM-Puffer '+state.pending);if(!state.epoch)notes.push('Uhrzeit einstellen');if((state.waterEnabled!==false&&!Number.isFinite(state.water))||(state.airEnabled!==false&&!Number.isFinite(state.air)))notes.push('Aktivierten Temperatursensor prüfen');if(state.humidityEnabled&&!state.sht)notes.push('SHT31 nicht verfügbar');let names=['Luft Vorwarnung','Luft Frost','Wasser Vorwarnung','Wasser kritisch','Wasser Frostgefahr'];(state.alarms||[]).forEach((a,i)=>{if(a)notes.push(names[i])});if(state.forecastAlarm)notes.push('Prognose: kritischer Wassergrenzwert in ≤72 h');$('alarms').hidden=!notes.length;$('alarms').textContent=notes.join(' · ');table($('diagnostics'),[['Firmware',state.version],['Uhrzeit',dateText(state.epoch)],['Zeitquelle',state.source],['RTC erkannt',state.rtc?'Ja':'Nein'],['Letzte Speicherung',dateText(state.lastSaved)],['RAM-Puffer / verworfen seit Start',state.pending+' / '+state.lost],['Starts',state.boots],['Betriebszeit',fmt(state.uptime/3600,1)+' h'],['Freier Heap',state.heap+' Bytes'],['Flash / PSRAM',fmt(state.flash/1048576,0)+' / '+fmt(state.psram/1048576,0)+' MB'],['AP-IP',state.apIP],['WLAN-IP',state.staIP],['WLAN-Kanal (Funkmodul)',state.wifiChannel>0?state.wifiChannel:'Nicht verfügbar'],['WLAN-Signal',wifiIndicator(state)],['SD frei / gesamt',Number.isFinite(state.sdFreeBytes)&&Number.isFinite(state.sdTotalBytes)?fmt(state.sdFreeBytes/1073741824,2)+' / '+fmt(state.sdTotalBytes/1073741824,2)+' GiB':'Nicht verfügbar'],['Messwerte aktuell',state.fresh?'Ja':'Nein'],['Temperaturfühler',Array.isArray(sensorState.channels)?sensorState.channels.filter(x=>x.enabled).map(x=>x.name+': '+(x.online?'OK':(x.error||'Fehler'))).join(' · ')||'Keine aktiviert':'Nicht verfügbar'],['MQTT',state.mqtt?'Verbunden':'Nicht verbunden']]);if(!lastDay&&state.epoch&&state.sd){lastDay=state.day;setPeriod(1)}if(!$('analysis').hidden)predict()}catch(e){updateLegend(false);$('connection').textContent='Verbindung unterbrochen';$('connection').className='bad'}}
function draw(canvas,data,forecast=false){
 if(!data||canvas.parentElement.clientWidth<10)return;
 const p=data.points,lines=data.lines||[0,1].map(i=>({color:lineColor(i),unit:'°C'}));
 const axes=curveAxes(lines,p),right=axes.filter(a=>a.unit!=='°C');
 const ctx=canvas.getContext('2d'),css=getComputedStyle(document.documentElement);
 const muted=css.getPropertyValue('--muted'),grid=css.getPropertyValue('--line');
 ctx.font='12px system-ui';
 for(const a of axes){
  a.width=Math.ceil(Math.max(...[a.unit==='%'?'% r. F.':a.unit,fmt(a.lo,a.precision),fmt(a.hi,a.precision)].map(s=>ctx.measureText(s).width)))+15;
 }
 const x0=axes.find(a=>a.unit==='°C')?.width||10,margin=right.reduce((n,a)=>n+a.width,8);
 if(!forecast){
  canvas.style.minWidth=(x0+margin+165)+'px';
  const names=axes.map(a=>a.unit==='°C'?'Links: Temperatur (°C)':a.unit==='%'?'Rechts: relative Luftfeuchte (%)':'Rechts: '+a.unit);
  canvas.setAttribute('aria-label','Messwertverlauf. '+names.join('. '));
  $('axisInfo').textContent=names.join(' · ');
 }
 const w=canvas.clientWidth,h=canvas.clientHeight,ratio=devicePixelRatio||1;
 if(w<10)return;
 canvas.width=w*ratio;canvas.height=h*ratio;ctx.scale(ratio,ratio);
 canvas.onpointerdown=canvas.onpointermove=null;
 ctx.font='12px system-ui';ctx.fillStyle=muted;
 if(!lines.length){ctx.fillText('Alle Kurven ausgeblendet',12,25);return}
 const x1=w-margin,y0=30,y1=h-30;
 const xx=t=>x0+(t-data.from)/(data.to-data.from)*(x1-x0);
 ctx.strokeStyle=grid;
 for(let j=0;j<=5;j++){
  const y=y1-(y1-y0)*j/5;
  ctx.beginPath();ctx.moveTo(x0,y);ctx.lineTo(x1,y);ctx.stroke();
 }
 let edge=x1;
 for(const a of axes){
  const left=a.unit==='°C',x=left?x0:edge,label=x+(left?-6:6);
  if(!left)edge+=a.width;
  ctx.strokeStyle=grid;ctx.beginPath();ctx.moveTo(x,y0);ctx.lineTo(x,y1);ctx.stroke();
  ctx.textAlign=left?'right':'left';ctx.fillStyle=a.count===1?a.color:muted;
  ctx.font='bold 11px system-ui';ctx.fillText(a.unit==='%'?'% r. F.':a.unit,label,14);
  ctx.font='12px system-ui';ctx.fillStyle=muted;
  for(let j=0;j<=5;j++)ctx.fillText(fmt(a.lo+(a.hi-a.lo)*j/5,a.precision),label,y1-(y1-y0)*j/5+4);
 }
 const ticks=Math.max(1,Math.min(5,Math.floor((x1-x0)/115)));
 const dateFmt=new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',day:'2-digit',month:'2-digit',hour:'2-digit',minute:'2-digit'});
 ctx.font='11px system-ui';
 for(let i=0;i<=ticks;i++){
  const t=data.from+(data.to-data.from)*i/ticks;
  ctx.textAlign=i===0?'left':i===ticks?'right':'center';
  ctx.fillText(forecast?Math.round(t)+' h':dateFmt.format(new Date(t*1000)),xx(t),h-8);
 }
 ctx.textAlign='left';ctx.lineWidth=2;
 let hasData=false;
 lines.forEach((line,i)=>{
  const a=axes.find(axis=>axis.unit===line.unit);
  ctx.strokeStyle=ctx.fillStyle=line.color;ctx.beginPath();
  let open=false;
  for(let k=0;k<p.length;k++){
   const v=p[k][i+1];
   if(!Number.isFinite(v)){open=false;continue}
   const x=xx(p[k][0]),y=y1-(v-a.lo)/(a.hi-a.lo)*(y1-y0);
   if(open)ctx.lineTo(x,y);
   else{ctx.moveTo(x,y);if(!Number.isFinite(p[k+1]?.[i+1]))ctx.fillRect(x-2,y-2,4,4)}
   open=hasData=true;
  }
  ctx.stroke();
 });
 if(!hasData){ctx.fillStyle=muted;ctx.fillText('Keine Messdaten im Zeitraum',x0+5,y0+22);return}
 if(forecast)return;
 ctx.lineWidth=1;ctx.setLineDash([4,4]);
 for(const swap of data.swaps){
  const x=xx(swap.time);
  ctx.strokeStyle=ctx.fillStyle=lineColor(swap.number<=2?swap.number-1:swap.number+1);
  ctx.beginPath();ctx.moveTo(x,y0);ctx.lineTo(x,y1);ctx.stroke();
  ctx.fillText('↻ '+swap.number,Math.min(x,x1-22),14);
 }
 canvas.onpointerdown=canvas.onpointermove=e=>{
  if(e.offsetX<x0||e.offsetX>x1)return;
  const r=p[Math.min(p.length-1,Math.floor((e.offsetX-x0)/(x1-x0)*(data.to-data.from)/data.step))];
  if(r)data.tip.textContent=[dateText(r[0]),...lines.map((l,i)=>l.label+' '+fmt(r[i+1])+' '+l.unit)].join(' · ');
 };
}
async function loadReplacements(data){
 data.swaps=[];
 try{
  const res=await fetch('/api/download?date=replacements',{cache:'no-store'});
  if(res.status===404)return;
  if(!res.ok)throw Error();
  data.swaps=(await res.text()).split('\n').slice(1).map(line=>{
   const [time,,number,from,to]=line.trim().split(';');
   return {time:Number(time),number:Number(number),from,to};
  }).filter(x=>x.to?.length===16&&x.time>=data.from&&x.time<=data.to);
 }catch(e){data.swapError=true}
}
async function chart(){if(chartBusy)return;chartBusy=true;try{const saved=state.lastSaved;series=await api('/api/history?from='+$('from').value+'&to='+$('to').value+'&fromTime='+encodeURIComponent($('fromTime').value)+'&toTime='+encodeURIComponent($('toTime').value));await loadReplacements(series);lastChartSave=saved;await loadCurves();msg('')}catch(e){msg(e.message,true)}finally{chartBusy=false}}function setPeriod(n){$('fromTime').value='00:00';$('toTime').value='';$('to').value=currentDay();$('from').value=shift(currentDay(),1-n);chart()}
function predict(){let s=state,w=s.water,a=$('scenario').value===''?s.air:Number($('scenario').value),k=s.k;let box=$('forecastResult');if(!Number.isFinite(w)||!Number.isFinite(a)||!Number.isFinite(k)||k<=0){$('modelInfo').textContent='Lernphase: mindestens 48 Stunden geeignete Messwerte und positive Modellanpassung. Keine Prognose verfügbar.';box.textContent=Number.isFinite(s.trend6)?'Kurzfristiger linearer Trend: '+fmt(s.trend6,3)+' K/h; extrapoliert in 6 h: '+fmt(w+6*s.trend6)+' °C (keine Frostprognose).':'';$('heating').textContent='Noch kein belastbarer Modellkoeffizient.';let c=$('forecast');c.getContext('2d').clearRect(0,0,c.width,c.height);return}$('modelInfo').textContent='k = '+fmt(k,5)+' h⁻¹ · '+s.modelN+' Trainingsblöcke · Validierung MAE (6 h): '+fmt(s.mae)+' K';let f=h=>a+(w-a)*Math.exp(-k*h);forecastSeries={from:0,to:72,points:Array.from({length:73},(_,i)=>[i,f(i),a])};draw($('forecast'),forecastSeries,true);let critical=s.critical,cross=w<=critical?0:a<critical?Math.log((w-a)/(critical-a))/k:Infinity;table(box,[['In 12 Stunden',fmt(f(12))+' °C'],['In 24 Stunden',fmt(f(24))+' °C'],['In 48 Stunden',fmt(f(48))+' °C'],['In 72 Stunden',fmt(f(72))+' °C'],['Kritischer Grenzwert',fmt(critical)+' °C'],['Unterschreitung',cross===0?'Bereits erreicht':cross<=72?'In '+fmt(cross,1)+' h':'Nicht innerhalb 72 h']]);let H=1.163*s.volume*k,heat=H*Math.max(0,s.target-a);if(s.volume>0)table($('heating'),[['Wasservolumen',fmt(s.volume)+' m³'],['Effektiver Koeffizient',fmt(H*1000,1)+' W/K'],['Solltemperatur',fmt(s.target)+' °C'],['Thermische Leistung',fmt(heat)+' kW'],['Wärmebedarf / Tag',fmt(heat*24)+' kWh'],['Elektrische Leistung (COP '+fmt(s.cop,1)+')',fmt(heat/s.cop)+' kW'],['Strombedarf / Tag',fmt(heat*24/s.cop)+' kWh']]);else $('heating').textContent='Bitte Wasservolumen in den Einstellungen hinterlegen.'}
const reportLabels={day:'Datum',rows:'Datensätze',hours:'Tagesstunden',coverageW:'Vollständigkeit Wasser (%)',coverageA:'Vollständigkeit Luft (%)',water:'Ø Wasser (°C)',air:'Ø Luft (°C)',wmin:'Min Wasser (°C)',wmax:'Max Wasser (°C)',amin:'Min Luft (°C)',amax:'Max Luft (°C)',rh:'Ø Feuchte (%)',dew:'Ø Taupunkt (°C)',frostHours:'Froststunden (intervallbasiert)',frostDegree:'Frostgradstunden (Kh)',delta:'Änderung Wasser (K)',energy:'Nettoenergieänderung (kWh)',power:'Nettoleistung (kW)',volume:'Volumen (m³)',energySpanHours:'Energiebilanz Zeitraum (h)',complete:'Weitgehend vollständig'};function csvValue(v){return v===null||v===undefined?'':typeof v==='number'?String(v).replace('.',','):typeof v==='boolean'?(v?'Ja':'Nein'):String(v).replace(/[;\r\n]/g,' ')}function save(name,text){let u=URL.createObjectURL(new Blob(['\ufeff',text],{type:'text/csv;charset=utf-8'}));let a=document.createElement('a');a.href=u;a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(u),1000)}function reportsCsv(rows){
 let labels={...reportLabels};
 if(rows.length===1&&rows[0].from){
  labels.from='Start UTC (s)';labels.to='Ende UTC (s)';
  for(let i=4;i<18;i++)if(('probe'+i) in rows[0])labels['probe'+i]=i<10?'DS'+(i-3):['in_c','in_rh','in_dew','in_abs','out_c','out_rh','out_dew','out_abs'][i-10];
 }
 let keys=Object.keys(labels);return keys.map(k=>labels[k]).join(';')+'\n'+rows.map(r=>keys.map(k=>csvValue(r[k])).join(';')).join('\n')}
async function getReport(){try{
 $('probeReport').replaceChildren();reportData=null;
 let day=$('reportDate').value;
 let result=await api('/api/day?date='+$('reportDate').value+'&fromTime='+encodeURIComponent($('reportStart').value)+'&toTime='+encodeURIComponent($('reportStop').value));
 reportData=result;
 let rows=metricsFor(state),ids=ordered(state).filter(i=>i>=4&&i<18&&visible(i)&&rows[i][3]);
 if(ids.length){
  let raw=(await extraRows(day)).filter(r=>r[0]>result.from&&r[0]<=result.to);
  if(reportData!==result)return;
  table($('probeReport'),ids.map(i=>{
   let values=raw.map(r=>r[i-3]).filter(Number.isFinite);
   result['probe'+i]=values.length?values.reduce((a,b)=>a+b,0)/values.length:null;
   return ['Ø '+rows[i][0]+' ('+rows[i][1]+')',fmt(result['probe'+i])];
  }));
 }
 table($('reportBody'),Object.entries(reportLabels).filter(([k])=>reportVisible(k)).filter(([k])=>state.humidityEnabled||!['rh','dew'].includes(k)).map(([k,label])=>[label,typeof reportData[k]==='boolean'?(reportData[k]?'Ja':'Nein'):typeof reportData[k]==='number'?fmt(reportData[k]):reportData[k]??'—']));msg('')}catch(e){msg(e.message,true)}}async function files(){let list=await api('/api/files');return list.sort()}async function showFiles(){try{let l=await files(),e=$('fileList');e.replaceChildren();for(let d of l.reverse()){let p=document.createElement('p'),a=document.createElement('a');a.href='/api/download?date='+d;a.textContent=d+'.csv';let x=document.createElement('a');x.href=a.href+'&extra=1';x.textContent=' · Zusatzwerte (falls vorhanden)';let k=document.createElement('a');k.href=a.href+'&calibration=1';k.textContent=' · Kalibrierung (falls vorhanden)';p.append(a,x,k);e.append(p)}if(!l.length)e.textContent='Noch keine Messdateien.'}catch(e){msg(e.message,true)}}function range(a,b,max){if(!a||!b||a>b)throw Error('Ungültiger Zeitraum');let n=(Date.parse(b)-Date.parse(a))/86400000+1;if(n>max)throw Error('Maximal '+max+' Tage');return n}async function compare(){try{let a=$('reportFrom').value,b=$('reportTo').value;range(a,b,366);let l=(await files()).filter(x=>x>=a&&x<=b),r=[];for(let d of l){msg('Lade '+d);r.push(await api('/api/day?date='+d))}if(!r.length)throw Error('Keine Daten');let sum=k=>r.filter(x=>Number.isFinite(x[k])).reduce((a,x)=>a+x[k],0);let vals=r.filter(x=>Number.isFinite(x.water));table($('compareBody'),[['Tage mit Daten',r.length+' / '+range(a,b,366)],['Ø der Tagesmittel Wasser',fmt(vals.length?vals.reduce((s,x)=>s+x.water,0)/vals.length:NaN)+' °C'],['Froststunden (bekannte Daten)',fmt(sum('frostHours'))+' h'],['Summe verfügbarer Tages-Nettoenergien',fmt(r.some(x=>Number.isFinite(x.energy))?sum('energy'):NaN)+' kWh']]);save('Tagesberichte_'+a+'_'+b+'.csv',reportsCsv(r));msg('Vergleich exportiert. Tagesenergie-Summen enthalten keine Übergänge zwischen Tagesmessfenstern.')}catch(e){msg(e.message,true)}}async function exportRaw(){try{let a=$('exportFrom').value,b=$('exportTo').value;range(a,b,93);let l=(await files()).filter(x=>x>=a&&x<=b),out=[];if(!l.length)throw Error('Keine Daten');const labels=['water','air','ds1','ds2','ds3','ds4','ds5','ds6','in','out'].flatMap(n=>[n+'_raw_c',n+'_offset_k',n+'_corrected_c']);
for(let d of l){msg('Exportiere '+d);
let cal=await fetch('/api/download?date='+d+'&calibration=1'),rows=new Map();
if(cal.ok){
 for(let ln of (await cal.text()).split(/\r?\n/).slice(1)){
  let [t,...v]=ln.split(';');
  if(v.length===24||v.length===30)rows.set(t,v.concat(Array(30-v.length).fill('')));
 }
}else if(cal.status!==404)throw Error(await cal.text());let res=await fetch('/api/download?date='+d);if(!res.ok)throw Error(await res.text());let lines=(await res.text()).trim().split(/\r?\n/);if(!out.length)out.push('UTC_ISO;Ortszeit;'+lines[0]+';'+labels.join(';'));for(let ln of lines.slice(1)){let f=ln.split(';');if(f.length!==15||!f[14]||!Number(f[0]))continue;let t=new Date(Number(f[0])*1000);out.push(t.toISOString()+';'+dt.format(t)+';'+f.concat(rows.get(f[0])||Array(30).fill('')).map(x=>x.replace('.',',')).join(';'))}}save('Messdaten_'+a+'_'+b+'.csv',out.join('\n'));msg('Export abgeschlossen')}catch(e){msg(e.message,true)}}
const groups=[['SD-Karte',[
['sdMode','Betriebsart','select',[['auto','Automatisch (SDMMC, dann SPI)'],['sdmmc','Nur SDMMC 1-Bit'],['spi','SPI im internen ESPS3-Slot'],['external_spi','Externer SPI-Leser']]],
['sdProfile','SDMMC-Boardprofil','select',[['auto','Bekannte Profile prüfen'],['esps3_re10','ESPS3 RE:1.0 (42/39/41)'],['legacy','Anderes Layout (39/38/40)'],['legacy_swapped','Altes Tauschprofil (39/40/38; unbestätigt)']]],
['sdMHz','Maximaler Takt (MHz; SPI maximal 4)','select',[1,4,10]],
['spiClk','Nur externer SPI: CLK','number',8,48],['spiMiso','Nur externer SPI: MISO','number',8,48],['spiMosi','Nur externer SPI: MOSI','number',8,48],['spiCs','Nur externer SPI: CS','number',8,48]
]],['RGB-LED',[
['rgbPin','Datenpin','select',[[33,'33: ESPS3 RE:1.0'],[48,'48: anderes Boardlayout']]],
['rgbType','LED-Typ (RGB, 24 Bit)','select',[['SK6812_RGB','SK6812-EC20 / SK6812 RGB'],['WS2812_RGB','WS2812 RGB']]],
['rgbOrder','Farbreihenfolge','select',['GRB','RGB']],['rgbBrightness','Helligkeit (1–128)','number',1,128]
]],['DHT22 · Pinbelegung vor Aktivierung prüfen',[['dhtIn','Innen an IO15','check'],['inside','Name innen','text'],['dhtOut','Außen an IO16','check'],['outside','Name außen','text']]],['Messung',[['measure','Messintervall (s)','number',2,30],['interval','Speicherintervall (min)','select',[1,5,10,15,30,60]],['humidity','SHT31 optional aktivieren','check'],['offH','Offset Feuchte (% rF)','number',-15,15,.1]]],['Thermische Analyse',[['volume','Wasservolumen (m³; 0 = unbekannt)','number',0,100000,.01],['target','Solltemperatur (°C)','number',0,50,.1],['cop','COP (1 = Direktheizung)','number',1,10,.1],['predAlarm','Prognosewarnung aktiv','check']]],['Frostalarm',[['airWarn','Luft Vorwarnung (°C)','number',-30,30,.1],['airFrost','Luft Frost (°C)','number',-30,30,.1],['waterWarn','Wasser Vorwarnung (°C)','number',0,50,.1],['waterCritical','Wasser kritisch (°C)','number',0,50,.1],['waterFrost','Wasser Frostgefahr (°C)','number',0,50,.1],['airHyst','Luft Hysterese (K)','number',.1,10,.1],['waterHyst','Wasser Hysterese (K)','number',.1,10,.1],['alarmDelay','Verzögerung (min)','number',0,60]]],['Netzwerk / System',[['name','Gerätename / AP-SSID','text'],['mode','WLAN-Modus','select',[['ap','Nur Access Point'],['both','Access Point + Heim-WLAN'],['sta','AP + Heim-WLAN (bisher STA)']]],['ssid','WLAN SSID','text'],['wifiPass','WLAN Passwort','password'],['apPass','AP Passwort (min. 8)','password'],['adminPass','Web Passwort (min. 10)','password'],['ntp','NTP bei Clientbetrieb','check'],['rgb','RGB-Status-LED','check'],['webOta','Web-Update aktivieren','check']]],['MQTT (optional, lokal)',[['mqtt','MQTT aktivieren','check'],['haControl','Einstellungen über MQTT freigeben','check'],['broker','Broker Host / IP','text'],['port','Broker Port','number',1,65535],['mqttUser','MQTT Benutzer','text'],['mqttPass','MQTT Passwort','password'],['topic','MQTT Basistopic','text']]]];async function loadSettings(){try{let data=await api('/api/config'),root=$('fields');root.replaceChildren();for(let [title,fields] of groups){let h=document.createElement('h2');h.textContent=title;root.append(h);let grid=document.createElement('div');grid.className='formgrid';for(let [id,label,type,min,max,step] of fields){let l=document.createElement('label');l.className=type==='check'?'check':'field';let i=document.createElement(type==='select'?'select':'input');i.id='cfg_'+id;i.dataset.type=type;if(type==='select'){for(let v of min){let o=document.createElement('option');o.value=Array.isArray(v)?v[0]:v;o.textContent=Array.isArray(v)?v[1]:v;i.append(o)}}else{i.type=type==='check'?'checkbox':type;if(type==='number'){i.min=min;i.max=max;i.step=step||1;i.required=true}}if(type==='check'){i.checked=!!data[id];l.append(i,document.createTextNode(label))}else{i.value=type==='password'?'':data[id]??'';l.append(document.createTextNode(label),i)}grid.append(l)}root.append(grid)}editLayout(data);settingsLoaded=true}catch(e){msg(e.message,true)}}$('configForm').onsubmit=async e=>{e.preventDefault();try{let body=layoutBody();for(let [,fields] of groups)for(let [id,,type] of fields){let i=$('cfg_'+id);if(type==='password'&&!i.value)continue;body[id]=type==='check'?i.checked:type==='number'||['interval','sdMHz','rgbPin'].includes(id)?Number(i.value):i.value}let r=await api('/api/config',body);msg(r.restart?'Gespeichert; Gerät startet neu. Bei geänderten Zugangsdaten neu verbinden.':'Gespeichert');settingsLoaded=false}catch(e){msg(e.message,true)}};
$('nav').onclick=e=>{let tab=e.target.dataset.tab;if(tab)showTab(tab)};document.querySelectorAll('[data-period]').forEach(b=>b.onclick=()=>setPeriod(Number(b.dataset.period)));$('loadChart').onclick=chart;$('predict').onclick=predict;$('loadReport').onclick=getReport;$('reportCsv').onclick=()=>reportData&&save('Tagesbericht_'+reportData.day+'.csv',reportsCsv([reportData]));$('compare').onclick=compare;$('refreshFiles').onclick=showFiles;$('export').onclick=exportRaw;$('syncTime').onclick=async()=>{if(!confirm('Gerätezeit auf die aktuelle Browserzeit setzen?'))return;try{await api('/api/time',{epoch:Math.floor(Date.now()/1000)});msg('Zeitübernahme angefordert')}catch(e){msg(e.message,true)}};window.addEventListener('resize',()=>{if(!$('dash').hidden)redrawCurves();if(!$('analysis').hidden)predict()});refresh();setInterval(refresh,5000);setInterval(()=>{if(!$('dash').hidden&&state.sd&&state.epoch&&$('to').value===currentDay()&&state.lastSaved!==lastChartSave)chart()},60000);

let lastHardware={},hardwareRefreshing=false;
async function refreshHardware(){
 if(hardwareRefreshing)return;hardwareRefreshing=true;
 try{let h=await api('/api/hardware');lastHardware=h;
 table($('sdHardware'),[['Status',h.ready&&h.readWriteOK?'Bereit (Schreiben/Lesen geprüft)':'Nicht bereit'],['Aktiver Bus / Profil',h.mode+' / '+(h.profile||'—')],['CLK / CMD-MOSI / D0-MISO / CS',[h.clk,h.cmdMosi,h.d0Miso,h.cs<0?'—':h.cs].join(' / ')],['Takt',h.mhz+' MHz'],['Kartentyp',h.card],['Karte / Dateisystem / belegt (MiB)',[h.cardBytes,h.totalBytes,h.usedBytes].map(x=>fmt(x/1048576,1)).join(' / ')],['Mountversuche / Ausfälle / Tests',h.attempts+' / '+h.failures+' / '+h.tests],['Letzter SD-Auftrag',h.sdJobId+': '+h.sdResult],['Aktueller Fehler',h.error||'—'],['Zuletzt aufgetretener Fehler',h.lastError||'—']]);
 $('sdTrace').textContent=h.trace||'Noch kein Versuch';$('sdTest').disabled=!!h.sdBusy;$('sdReinit').disabled=!!h.sdBusy;
 table($('ledHardware'),[['Datenpin / Typ',h.rgbPin+' / '+h.rgbType],['Farbreihenfolge / Helligkeit',h.rgbOrder+' / '+h.rgbBrightness],['Letzter LED-Auftrag',h.ledJobId+': '+h.ledResult]]);$('ledTest').disabled=!!h.ledBusy;
 }finally{hardwareRefreshing=false;}
}
async function runHardware(path,label){try{let r=await api(path,{});msg(label+' angefordert (Auftrag '+r.jobId+'). Ergebnis steht unten.');await refreshHardware()}catch(e){msg(e.message,true)}}
$('sdTest').onclick=()=>runHardware('/api/sd/test','SD-Test');
$('sdReinit').onclick=()=>runHardware('/api/sd/reinit','SD-Neuinitialisierung');
$('ledTest').onclick=()=>runHardware('/api/led/test','LED-Test');
$('saveDiagnosis').onclick=async()=>{try{let data={status:await api('/api/status'),hardware:await api('/api/hardware'),sensors:await api('/api/sensors'),rtc:await api('/api/rtc')};let u=URL.createObjectURL(new Blob([JSON.stringify(data,null,2)],{type:'application/json;charset=utf-8'}));let a=document.createElement('a');a.href=u;a.download='ThermoLogger-Diagnose.json';a.click();setTimeout(()=>URL.revokeObjectURL(u),1000);msg('Diagnose gespeichert')}catch(e){msg(e.message,true)}};
setInterval(()=>{if(!$('system').hidden)refreshHardware().catch(e=>msg(e.message,true))},1000);

let sensorEditors=[],sensorManagerLoaded=false,sensorManagerLoading=false,sensorManagerDirty=false,sensorSignature='',lastRTC={};
function showTab(tab){for(let s of document.querySelectorAll('main section'))s.hidden=s.id!==tab;for(let b of $('nav').querySelectorAll('button'))b.classList.toggle('active',b.dataset.tab===tab);if(tab==='settings'&&!settingsLoaded)loadSettings();if(tab==='sensors')loadSensorManager();if(tab==='analysis')predict();if(tab==='system'){refreshHardware().catch(e=>msg(e.message,true));refreshRTC().catch(e=>msg(e.message,true))}if(tab==='dash'&&series)redrawCurves()}
function sensorRows(config,s){
 let rows=[{key:'water',name:config.waterName||'Fühler 1',enabled:config.waterEnabled!==false,bus:0,rom:config.waterRom||'',effectiveRom:s.waterRom||'',offset:config.offW||0,primary:true},{key:'air',name:config.airName||'Fühler 2',enabled:config.airEnabled!==false,bus:1,rom:config.airRom||'',effectiveRom:s.airRom||'',offset:config.offA||0,primary:true}];
 for(let i=0;i<6;i++)rows.push({key:'extra'+i,index:i,...(config.extraSensors?.[i]||{enabled:false,bus:0,rom:'',name:'',offset:0}),primary:false});
 rows.forEach((row,i)=>{
  row.number=i+1;row.color=config.probeColors?.[i]??-1;
  row.bound=row.rom||row.effectiveRom||'';
  const actual=s.found?.find(f=>f.rom.toUpperCase()===row.bound.toUpperCase());
  if(actual)row.bus=actual.bus;
 });
 const known=new Set(rows.map(x=>(x.rom||x.effectiveRom||'').toUpperCase()).filter(Boolean));
 for(let f of s.found||[]){if(known.has(f.rom.toUpperCase()))continue;let free=rows.find(x=>!x.primary&&!x.rom);if(!free)continue;Object.assign(free,{rom:f.rom,bus:f.bus,name:free.name||'Fühler '+(free.index+3),proposed:true,enabled:false});known.add(f.rom.toUpperCase())}
 return rows;
}
function markSensorDirty(){sensorManagerDirty=true;$('sensorSaveState').textContent='Änderungen noch nicht gespeichert.'}
function sensorStatusText(row,s=sensorState){
 const channel=(s.channels||[]).find(x=>x.key===row.key),rom=row.rom||row.effectiveRom;
 const f=(s.found||[]).find(x=>x.rom.toUpperCase()===rom.toUpperCase()&&x.bus===row.bus);
 const where='IO'+(row.bus?5:4)+' · '+(rom||'noch keine Adresse');
 if(!f)return where+' · offline';
 return where+' · '+(Number.isFinite(f.value)?fmt(f.value)+' °C (Rohwert)':channel?.error||'Warte auf Messwert');
}
function replacementOptions(rows,found){
 const used=new Set(rows.map(x=>x.bound?.toUpperCase()).filter(Boolean));
 return found.filter(f=>!used.has(f.rom.toUpperCase()));
}
function addReplacement(card,row,s){
 const details=document.createElement('details'),head=document.createElement('summary');
 head.textContent='Fühler ersetzen';details.append(head);
 const options=replacementOptions(sensorEditors,s.found||[]);
 const note=document.createElement('p');
 note.textContent=options.length?'Nummer, Name und Messreihe bleiben erhalten. Die Korrektur startet bei 0 K.':'Ersatzfühler anschließen und Suche starten. Den neuen Fühler vorher nicht als eigenen Kanal speichern.';
 details.append(note);card.append(details);
 if(!options.length)return;
 const select=document.createElement('select'),button=document.createElement('button');
 select.setAttribute('aria-label','Ersatz für Fühler '+row.number);
 for(const f of options)select.append(new Option('IO'+f.pin+' · '+f.rom,f.rom));
 button.type='button';button.textContent='Fühler ersetzen';
 button.onclick=async()=>{
  if(sensorManagerDirty)return msg('Bitte erst Änderungen speichern oder verwerfen.',true);
  const to=select.value;
  if(!confirm('Fühler '+row.number+' ('+row.name+'): '+row.bound+' durch '+to+' ersetzen und Korrektur auf 0 K setzen?'))return;
  button.disabled=true;
  try{
   await api('/api/sensors/replace',{number:row.number,from:row.bound,to});
   settingsLoaded=false;sensorManagerLoaded=false;
   await loadSensorManager(true);await refresh();await chart();
   msg('Fühler '+row.number+' ersetzt. Die Messreihe läuft weiter.');
  }catch(e){msg(e.message,true)}finally{button.disabled=false}
 };
 details.append(select,button);
}
function addColorPicker(card,row){
 const id=row.number<=2?row.number-1:row.number+1;
 const box=document.createElement('div'),input=document.createElement('input'),label=document.createElement('label');
 box.className='swatches';label.textContent='Kurvenfarbe';input.type='color';input.id='color_'+row.key;
 label.htmlFor=input.id;input.setAttribute('aria-label','Farbe für Fühler '+row.number);
 box.append(label,input);
 function paint(){
  if(row.color<0)input.dataset.auto=id;else delete input.dataset.auto;
  input.value=row.color<0?palette[id]:rgbHex(row.color);
  for(const b of box.querySelectorAll('button'))b.setAttribute('aria-pressed',String(Number(b.value)===row.color));
 }
 function choose(color){row.color=color;paint();markSensorDirty()}
 input.oninput=()=>choose(parseInt(input.value.slice(1),16));
 for(const [name,hex] of [['Blau','2589df'],['Rot','e44242'],['Grün','26976d'],['Orange','ee851b'],['Violett','995ada'],['Türkis','0ca5b0'],['Standard',null]]){
  const b=document.createElement('button');b.type='button';b.title=name;
  b.setAttribute('aria-label',name+' für Fühler '+row.number);
  b.value=hex?parseInt(hex,16):-1;
  if(hex){b.dataset.rgb=hex;b.style.setProperty('--rgb','#'+hex)}else b.textContent=name;
  b.onclick=()=>choose(Number(b.value));box.append(b);
 }
 paint();card.append(box);
}
function renderSensorManager(s){
 const root=$('sensorCards');root.replaceChildren();
 for(let row of sensorEditors){if(!row.primary&&!row.rom)continue;
  let card=document.createElement('article');card.className='sensor-card';let head=document.createElement('h2');head.textContent='Fühler '+row.number;card.append(head);
  let stateLine=document.createElement('p');stateLine.id='sensor_'+row.key+'_status';stateLine.className='muted';stateLine.textContent=sensorStatusText(row,s);card.append(stateLine);
  if(row.proposed){let note=document.createElement('p');note.className='notice';note.textContent='Neu gefunden: Name vergeben, aktivieren und Sensoren speichern.';card.append(note)}
  let grid=document.createElement('div');grid.className='formgrid';
  for(let [key,label,type] of [['enabled','Aktiv / im Dashboard anzeigen','checkbox'],['name','Eigener Name','text'],['rom','Fühler auswählen','select'],['offset','Korrektur (K)','text']]){
   let l=document.createElement('label');l.className=type==='checkbox'?'check':'field';let i=document.createElement(type==='select'?'select':'input');i.id='sensor_'+row.key+'_'+key;
   if(type==='select'){
    let options=[['',row.primary?(row.bound||'Automatische Zuordnung'):'Keinen Fühler zugeordnet']];
    for(let f of s.found||[])if(!row.primary||f.bus===row.bus)options.push([f.rom,'IO'+(f.bus?5:4)+' · '+f.rom]);
    if(row.rom&&!options.some(x=>x[0]===row.rom))options.push([row.rom,row.rom+' · aktuell nicht gefunden']);
    for(let [v,t] of options){let o=document.createElement('option');o.value=v;o.textContent=t;i.append(o)}i.value=row.rom;i.disabled=!!row.bound;
    i.onchange=()=>{row.rom=i.value;let f=(sensorState.found||[]).find(x=>x.rom===i.value);if(f&&!row.primary)row.bus=f.bus;$('sensor_'+row.key+'_status').textContent=sensorStatusText(row);markSensorDirty()};
   }else{i.type=type;if(type==='checkbox')i.checked=!!row.enabled;else i.value=row[key]??'';if(type==='number'){i.min=-5;i.max=5;i.step=.01}if(key==='offset'){i.inputMode='decimal';i.placeholder='z. B. +6,5';}if(key==='name')i.maxLength=32;i.oninput=markSensorDirty;i.onchange=markSensorDirty;}
   l.append(document.createTextNode(label),i);grid.append(l);
  }card.append(grid);addColorPicker(card,row);
  if(row.bound)addReplacement(card,row,s);
  root.append(card);
 }
}
async function loadSensorManager(force=false){
 if(sensorManagerLoading||(sensorManagerDirty&&!force))return;sensorManagerLoading=true;
 try{let [config,s]=await Promise.all([api('/api/config'),api('/api/sensors')]);if(sensorManagerDirty&&!force)return;sensorState=s;sensorEditors=sensorRows(config,s);renderSensorManager(s);sensorManagerLoaded=true;sensorManagerDirty=false;sensorSignature=(s.found||[]).map(x=>x.bus+':'+x.rom).sort().join(',');$('sensorSaveState').textContent='Neue Fühler aktivieren und mit „Sensoren speichern“ übernehmen.';}
 catch(e){msg(e.message,true)}finally{sensorManagerLoading=false}
}
function sensorPayload(){
 let result={extraSensors:[],probeColors:sensorEditors.map(row=>row.color??-1)},seen=new Set();
 for(let row of sensorEditors){let get=k=>$('sensor_'+row.key+'_'+k);let enabled=get('enabled')?get('enabled').checked:row.enabled,name=(get('name')?get('name').value:row.name).trim(),rom=(get('rom')?get('rom').value:row.rom).trim().toUpperCase(),offsetText=String(get('offset')?get('offset').value:row.offset).trim(),offset=Number(offsetText.replace(',','.'));if(!offsetText||!/^[+-]?(?:\d+(?:[.,]\d*)?|[.,]\d+)$/.test(offsetText)||!Number.isFinite(offset)||Math.abs(offset)>15)throw Error('Korrektur muss zwischen −15 und +15 K liegen (Komma oder Punkt möglich).');let bus=row.bus;
  let found=(sensorState.found||[]).find(x=>x.rom.toUpperCase()===rom);if(found&&!row.primary)bus=found.bus;
  if((row.primary&&!name)||(enabled&&(!name||(!row.primary&&!rom))))throw Error('Bitte aktivierten Fühlern einen Namen und eine Adresse zuordnen.');
  let effective=rom||(row.primary?row.effectiveRom:'');if(enabled&&effective){if(seen.has(effective))throw Error('Ein Fühler ist mehreren aktiven Kanälen zugeordnet.');seen.add(effective)}
  if(row.primary){const p=row.key;result[p+'Name']=name;result[p+'Enabled']=enabled;result[p+'Rom']=rom;result[p==='water'?'offW':'offA']=offset;}
  else if(row.proposed&&!enabled)result.extraSensors.push({enabled:false,bus:0,rom:'',name:'',offset:0});
  else result.extraSensors.push({enabled,bus,rom,name,offset});
 }return result;
}
$('sensorForm').onsubmit=async e=>{e.preventDefault();try{const desired=sensorPayload();await api('/api/config',desired);const stored=await api('/api/config');for(const key of ['offW','offA']){if(!Number.isFinite(Number(stored[key]))||Math.abs(Number(stored[key])-desired[key])>0.005)throw Error('Korrektur '+key+' wurde nicht zuverlässig gespeichert.')}for(let i=0;i<desired.extraSensors.length;i++){if(Math.abs(Number(stored.extraSensors?.[i]?.offset)-desired.extraSensors[i].offset)>0.005)throw Error('Korrektur Fühler '+(i+3)+' wurde nicht zuverlässig gespeichert.')}if(desired.probeColors.some((x,i)=>stored.probeColors?.[i]!==x))throw Error('Farben konnten nicht gespeichert werden.');sensorManagerDirty=false;sensorManagerLoaded=false;settingsLoaded=false;await loadSensorManager(true);await refresh();msg('Sensoren gespeichert. Aktive Fühler erscheinen im Dashboard.')}catch(e){msg(e.message,true)}};
$('reloadSensors').onclick=()=>{if(sensorManagerDirty&&!confirm('Ungespeicherte Sensoränderungen verwerfen und neu laden?'))return;return loadSensorManager(true)};
$('manageSensors').onclick=()=>showTab('sensors');$('dashSensors').onclick=()=>showTab('sensors');$('systemSensors').onclick=()=>showTab('sensors');
async function refreshSensors(){
 let s=await api('/api/sensors');sensorState=s;
 $('extraTiles').replaceChildren();if(!state.channels)for(let x of s.extra||[])if(x.enabled){let card=tile(x.name||'Fühler '+(x.index+3),x.value,'°C');let label=document.createElement('small');label.textContent='IO'+(x.bus?5:4)+' · '+(Number.isFinite(x.value)?'verbunden':x.error||'kein Messwert');card.append(label);$('extraTiles').append(card)}
 let active=(s.channels||[]).filter(x=>x.enabled).length,found=s.found||[];$('sensorSummary').textContent=found.length+' Fühler erkannt · '+active+' Kanäle aktiviert';$('sensorOverview').textContent=found.length+' Fühler erkannt · '+active+' aktiviert';
 let rows=[];for(let x of found){let assigned=(s.channels||[]).filter(c=>c.bus===x.bus&&c.rom.toUpperCase()===x.rom.toUpperCase()).map(c=>c.name+(c.enabled?' (aktiv)':' (aus)')).join(', ');rows.push(['IO'+(x.bus?5:4)+' · '+x.rom,(Number.isFinite(x.value)?fmt(x.value)+' °C':'Warte auf Messwert')+' · '+(assigned||'noch nicht aktiviert')])}
 if(!rows.length)rows.push(['Keine DS18B20 erkannt','DQ an IO4 oder IO5 sowie 3V3, GND und Pull-up prüfen']);table($('sensorDiscovery'),rows);$('scanSensors').disabled=!!s.busy;
 let signature=found.map(x=>x.bus+':'+x.rom).sort().join(',');
 if(sensorManagerLoaded){for(let row of sensorEditors){let el=$('sensor_'+row.key+'_status');if(el)el.textContent=sensorStatusText(row,s)}if(!sensorManagerDirty&&signature!==sensorSignature)await loadSensorManager(true)}
}
$('scanSensors').onclick=async()=>{try{let r=await api('/api/sensors/scan',{});msg('Sensorsuche angefordert (Auftrag '+r.jobId+'). Neue Fühler erscheinen nach der Suche unten.');await refreshSensors()}catch(e){msg(e.message,true)}};
async function refreshRTC(){
 let r=await api('/api/rtc');lastRTC=r;$('rtcBadge').textContent=r.good?'RTC: OK':r.pending?'RTC: Prüfung angefordert':'RTC: '+(r.message||'noch nicht geprüft');$('rtcBadge').className=r.good?'good':'muted';
 $('rtcState').textContent=r.message;$('rtcState').className=r.good?'good':'bad';
 table($('rtcDetails'),[['Anschluss','SDA IO'+r.sda+' / SCL IO'+r.scl+' / I2C '+r.address],['RTC erreichbar',r.present?'Ja':'Nein'],['Register lesbar',r.readable?'Ja':'Nein'],['RTC-Zeit',dateText(r.epoch)],['Zeit gültig',r.valid?'Ja':'Nein'],['Uhr läuft',r.ticking===1?'Ja':r.ticking===0?'Nein':r.ticking===2?'Zeitsprung erkannt':'Wird geprüft'],['Oszillator-Stoppflag (OSF)',r.readable?(r.osf?'Gesetzt: Zeit prüfen':'Nicht gesetzt'):'Nicht lesbar'],['Oszillator im Batteriebetrieb',r.readable?(r.eosc?'Deaktiviert':'Aktiviert'):'Nicht lesbar'],['RTC minus Gerätezeit',Number.isFinite(r.deltaSeconds)?r.deltaSeconds+' Sekunden':'Nicht vergleichbar'],['Batterie',r.battery]]);$('rtcTest').disabled=!!r.pending;
}
$('rtcTest').onclick=async()=>{try{await api('/api/rtc/test',{});msg('RTC-Prüfung angefordert. Die Laufprüfung benötigt mehrere Sekunden.');await refreshRTC()}catch(e){msg(e.message,true)}};
$('rtcSync').onclick=()=>$('syncTime').onclick();

</script></body></html>)TLHTML";
