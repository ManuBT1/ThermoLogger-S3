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
.settingPanel{border-top:1px solid var(--line);scroll-margin-top:90px;padding:4px 0;overflow-wrap:anywhere}
.settingPanel>summary{cursor:pointer;padding:12px 0;font-size:16px;color:var(--text);font-weight:600}
.settingPanel>summary small{display:block;color:var(--muted);font-weight:400;margin-left:19px}
.settingPanel article{padding:10px 0;border:none;box-shadow:none}
.settingPanel button,.settingPanel input,.settingPanel select{max-width:100%;min-width:0}
.settingPanel .formgrid{margin-bottom:20px}
.settingPanel .cfgItem:has(.showWifi){position:relative}
#cfg_wifiPass{padding-right:50px}
.showWifi{position:absolute;right:2px;top:24px;padding:5px;background:transparent;border:none}
.showWifi[aria-pressed=true]{color:var(--accent);background:var(--wash)}
.wifiActions{display:grid;gap:8px;margin-bottom:16px}
.wifiActions [aria-busy=true]:before{content:"";display:inline-block;width:12px;height:12px;border:2px solid currentColor;border-top-color:transparent;border-radius:50%;animation:spinWifi 1s linear infinite;margin-right:8px}
@keyframes spinWifi{to{transform:rotate(360deg)}}
</style><style>:root{--bg:#0b131e;--panel:#131f2e;--line:#29394a;--text:#f1f6fc;--muted:#a8b8cb;--alt:#1b2b3d;--focus:#50dfc8;--accent:#50dfc8;--wash:#163438;--shadow:0 6px 18px #0209111c}
:root[data-theme=light]{--bg:#f3f6fa;--panel:white;--line:#d5dfe9;--text:#132639;--muted:#526781;--alt:#edf2f7;--focus:#006e65;--accent:#006e65;--wash:#dff5f0;--shadow:0 4px 14px #14334b08}
body{font:15px/1.5 system-ui,sans-serif;font-variant-numeric:tabular-nums}
main,header,nav,footer{max-width:1232px;padding-inline:28px}
button,input,select,#moreCharts{background:var(--alt);border:1px solid var(--line);font-size:14px;min-height:40px;padding:8px 13px;color:var(--text);border-radius:9px;max-width:100%}
button,#moreCharts{font-weight:550;transition:background .16s,border-color .16s,box-shadow .16s;cursor:pointer}
button:hover,#moreCharts:hover,summary:hover{border-color:var(--focus);color:var(--focus)}
button.primary,[data-theme=light] button.primary{background:#44dfc5;color:#092723;border-color:transparent;font-weight:650}
button.primary:hover{background:#6cebd6;color:#082c26}
button:focus-visible,summary:focus-visible,a:focus-visible,input:focus-visible,select:focus-visible{outline:3px solid var(--focus);outline-offset:3px}
svg{vertical-align:middle;flex-shrink:0;pointer-events:none}
header{padding-block:22px 14px}
.brand,.tools,.dashhead,.chartHead,.periods,.chartTools,#nav button,#moreCharts,#helpOpen,#dataOpen,#dateButton,.tileIcons,footer,.quick{display:flex;align-items:center;gap:9px}
.brand{gap:12px}
h1{font-size:22px;letter-spacing:-.7px}
h2{font-size:20px;letter-spacing:-.5px}
h3{font-size:16px}
.badge,.eyebrow{font-size:11px;font-weight:700;text-transform:uppercase;letter-spacing:1.3px;color:var(--focus)}
.badge{padding:4px 8px;border-radius:6px;letter-spacing:.7px;background:var(--wash)}
#themeSwitch,#helpOpen{min-height:40px;background:transparent}
#themeSwitch{min-width:94px;justify-content:center}
#themeSwitch:before{color:var(--focus)}
#nav{flex-wrap:nowrap;overflow-x:auto;border-bottom:1px solid var(--line);gap:22px;scrollbar-width:thin}
#nav button{color:var(--muted);background:none;border:0;border-bottom:3px solid transparent;white-space:nowrap;min-width:max-content;border-radius:0;padding:13px 3px 12px}
#nav button:is(.active,:hover){color:var(--focus);background:none;border-color:var(--focus)}
main{padding-top:26px}
#message:empty,#extraTiles:empty,#curveNote:empty,#additional:empty{display:none}
#message:not(:empty),.hint{padding:10px 15px;background:var(--wash);border-radius:10px;margin-bottom:16px}
.dashhead,.quick{justify-content:space-between;flex-wrap:wrap}
.dashhead h2{font-size:29px;letter-spacing:-1px;margin:2px 0}
#dataOpen,#dateButton,footer button{border:0;background:transparent;color:var(--muted);padding-inline:0}
#dataOpen:hover,#dateButton:hover,footer button:hover{color:var(--focus)}
.instruction,#tip,#axisInfo,#heatTip,small,.quick p{font-size:13px;color:var(--muted)}
.instruction{margin:0 0 17px}
#tiles{grid-template-columns:repeat(6,minmax(0,1fr));gap:12px}
#tiles .tile{display:flex;flex-direction:column;justify-content:flex-start;background:var(--panel);box-shadow:var(--shadow);border-radius:15px;padding:16px 15px 9px;min-height:160px;gap:0;overflow:hidden}
.tile:after{display:none}
#tiles .tile:hover{outline:none;border-color:var(--swatch);color:var(--text)}
.tileIcons{width:100%;justify-content:space-between;color:var(--swatch);margin-bottom:10px}
.tileIcons svg:last-child{color:var(--muted);width:15px}
.tile small{font-weight:500;line-height:1.3;padding:0;min-height:18px}
.tile .value{color:var(--text);letter-spacing:-1px;font-size:clamp(23px,2.25vw,30px);margin:2px 0 8px;line-height:1.35;font-weight:650}
.unit{font-size:16px;color:var(--muted);letter-spacing:0;font-weight:450}
.spark{color:var(--swatch);width:100%;height:37px;display:block;margin:auto 0 0}
article,dialog{padding:22px;border-radius:16px;box-shadow:var(--shadow);margin-bottom:16px}
#historyPanel{margin-top:20px}
#historyPanel:focus{outline:none}
.chartHead,.chartTools{flex-wrap:wrap;justify-content:space-between}
#historyPanel .chartHead h2{font-size:21px}
.periods{gap:2px;background:var(--bg);border-radius:10px;padding:3px}
.periods button{background:transparent;border:0;color:var(--muted);min-height:34px;padding:6px 12px}
.periods button[aria-pressed=true]{background:var(--wash);color:var(--focus)}
.chartTools{margin:5px 0 10px}
#moreCharts{background:none;color:var(--focus);text-decoration:none;padding:6px 10px;min-height:36px}
#dateFields,#curvePicker{background:var(--bg);border-radius:10px;padding:16px;margin:10px 0}
#dateFields{align-items:flex-end}
#dateFields label{display:grid;gap:5px;font-size:13px}
#legend{gap:8px;margin:8px 0 14px}
#legend button{background:none;min-height:36px;display:inline-flex;align-items:center;gap:8px;font-size:13px;border-radius:8px}
#legend button:before{content:'';display:block;flex-shrink:0;width:9px;height:9px;border-radius:50%;background:var(--swatch)}
#legend button[aria-pressed=false]:before{background:var(--muted)}
#axisInfo{margin:0 0 6px}
#chart,#heatChart{height:310px}
#tip,#heatTip{padding-block:8px}
#historyPanel details,.sensor-card details,#heat details:not(.hint){border-top:1px solid var(--line);margin-top:8px;padding-top:5px}
summary{font-size:14px;line-height:1.5;color:var(--focus);font-weight:550;min-height:38px}
.hint{margin:14px 0;padding:2px 14px}
.hint p,dialog p,details p{font-size:14px;max-width:72ch;line-height:1.65;margin:0 0 12px}
.quick h2,.quick p{margin:0}
.devices{font-size:13px;color:var(--muted);padding-block:13px}
.devices .row{gap:16px}
#connection{display:block;margin-top:6px}
#fields h2{margin:26px 0 8px;border-top:1px solid var(--line);padding-top:18px}
.formgrid{gap:17px}
input[type=checkbox]{min-height:0;accent-color:var(--focus)}
#sensorForm>article:last-child,#settingsActions{position:sticky;bottom:8px;z-index:2;display:flex;gap:12px;align-items:center;flex-wrap:wrap;box-shadow:0 0 24px #0002;padding:12px 16px}
#sensorSaveState,#settingsSaveState{margin:0;flex:1;font-size:13px;min-width:150px}
#sensorCards article{scroll-margin-bottom:105px}
#sensorCards select{max-width:100%}
p,.row>*,td,small{overflow-wrap:anywhere;min-width:0}
dialog{background:var(--panel);color:var(--text);border:1px solid var(--line);width:min(540px,92vw);max-height:85dvh;margin:auto;padding:25px}
dialog::backdrop{background:#041120a1;backdrop-filter:blur(4px)}
dialog form{float:right}
dialog form button{font-size:23px;line-height:1;padding:5px 12px}
dialog details{border-top:1px solid var(--line)}
dialog h2{padding:5px 35px 5px 0}
dialog summary{padding:15px 0}
#sourceDialog small{display:inline-block;margin-top:12px}
footer{padding-block:3px 28px;gap:20px;flex-wrap:wrap;font-size:13px}
footer span:first-child{margin-right:auto}
@media(max-width:1090px){#tiles{grid-template-columns:repeat(3,minmax(0,1fr))}#nav{gap:15px}#tiles .tile{min-height:140px}.tile .value{font-size:26px}}
@media(max-width:800px){#nav{display:grid;grid-template-columns:repeat(4,1fr);gap:4px;padding-bottom:10px}#nav button{padding:7px 2px;min-width:0;flex-direction:column;gap:3px;font-size:12px;border-radius:8px;border-bottom:0}#nav button.active{background:var(--wash)}main,header,nav,footer{padding-inline:14px}header{padding-block:14px}main{padding-top:18px}.badge{display:none}article{padding:16px}.dashhead h2{font-size:24px}.dashhead{gap:0}#dataOpen{font-size:12px}.chartHead{align-items:flex-start}#historyPanel .chartHead h2{font-size:19px}}
@media(max-width:580px){#tiles{grid-template-columns:repeat(2,minmax(0,1fr));gap:9px}#tiles .tile{padding:12px 12px 6px;min-height:139px}.tile small{font-size:12px}.tile .value{font-size:24px}.tileIcons{margin-bottom:7px}.spark{height:30px}.brand{gap:7px}.brand svg{width:30px;height:30px}h1{font-size:17px;letter-spacing:-.5px}header .tools{gap:5px}#themeSwitch,#helpOpen{font-size:12px;padding:6px 8px;min-width:0;gap:4px}#helpOpen svg{width:15px}#nav button{font-size:11px}.eyebrow{font-size:10px}.instruction{font-size:12px}#dataOpen{min-height:28px;margin-bottom:5px}.periods{width:100%}.periods button{flex:1;font-size:12px;padding-inline:4px}#dateButton{font-size:12px}#moreCharts{font-size:12px;padding-inline:6px}#legend{display:grid;grid-template-columns:repeat(2,minmax(0,1fr))}#legend button{padding:7px;line-height:1.45;font-size:12px;text-align:left}#dateFields{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));padding:10px}#dateFields input,#dateFields select{width:100%;padding-inline:5px;font-size:12px}#historyPanel{padding:13px}#chart,#heatChart{height:242px}footer{gap:8px 15px}footer span:first-child{width:100%}dialog{padding:18px}#sensorForm>article:last-child,#settingsActions{gap:7px}.quick{gap:14px}}
.configTools{display:flex;flex-wrap:wrap;gap:12px 24px;align-items:center;padding:16px;background:var(--wash);border-radius:14px}
.configTools .field{flex:1 1 270px;min-width:0}.configTools select{width:100%;max-width:100%}
#fields .formgrid{grid-template-columns:repeat(auto-fit,minmax(min(100%,290px),1fr));gap:22px}
.cfgItem{min-width:0}.cfgItem label{font-size:14px;font-weight:600;color:var(--text);line-height:1.45}
.cfgItem input:not([type=checkbox]),.cfgItem select{width:100%;min-width:0;max-width:100%;font-weight:400}
.cfgItem input[type=checkbox]{flex-shrink:0}.cfgItem p{font-size:13px;color:var(--muted);line-height:1.55;margin:7px 0 0}
.noTips .cfgItem p{display:none}#settings h2{scroll-margin-top:85px}
.heatInputs{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,245px),1fr));gap:18px;margin:18px 0}
.heatInputs label,#curveForm>label{display:block;font-weight:600}
.heatInputs input{display:block;width:100%;margin:6px 0}
.heatInputs small{display:block;font-weight:400;color:var(--muted)}
#curvePreview svg{width:100%;max-width:620px;display:block;margin:auto}
#example,#designInfo{color:var(--accent);font-weight:600}
#sampleAir{accent-color:var(--accent)}
#weatherPanel select,#weatherPanel input,#airSource{max-width:100%;min-width:0}
#weatherPanel .row{margin-bottom:10px}
#weatherPanel small{color:var(--muted)}
#weatherNow{color:var(--accent);font-weight:600}
#wo{padding:9px 14px;background:var(--wash);color:var(--accent);border:1px solid var(--line);border-radius:10px;text-decoration:none}
#goCooling{display:block;margin-top:12px}
#cooling{scroll-margin-top:90px}
#onlineSettings,#weatherPanel{scroll-margin-top:90px}
#onlineSettings select,#onlineSettings input{max-width:100%;min-width:0}
#weatherPanel h2,#weatherPanel h3{margin-block:0}
#weatherPanel h3,#onlineSettings h3{font-size:16px}
#weatherPanel .onlineGrid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:12px;margin:6px 0 16px}
.onlineCard{display:grid;align-content:space-between;gap:6px;background:var(--alt);border-radius:12px;padding:14px;min-width:0}
.onlineCard span{font-weight:550;font-size:14px}
.onlineCard strong{font-size:25px;line-height:1.25;color:var(--accent)}
.onlineCard strong small{font-size:15px}
.onlineCard small{font-size:12px}
#weatherPanel .old{color:var(--text);font-weight:700}
#weatherPanel .onlineActions{margin-top:12px}
#weatherPanel #goCooling{margin:0}
#riverStatus,#weatherNow{font-size:14px}
@media(max-width:660px){
#weatherPanel .onlineGrid{grid-template-columns:1fr;gap:6px}
.onlineCard{grid-template-columns:minmax(0,1fr) auto;align-items:center;gap:2px 6px;padding:10px}
.onlineCard strong{grid-row:1/3;grid-column:2;font-size:20px}
.onlineCard span{font-size:13px;overflow-wrap:anywhere}
.onlineCard strong small{font-size:12px}
}
#limitPreset{display:block;width:100%;max-width:100%;margin:6px 0;font:inherit;font-weight:400}
.heatControl{min-width:0}
.heatInputs .heatControl input[type=range]{appearance:auto;accent-color:var(--accent);height:40px;padding:0;margin:0;border:none;background:transparent;cursor:pointer;touch-action:pan-y}
.rangeEnds{display:flex;justify-content:space-between;font-size:12px;color:var(--muted);margin:-4px 0 7px}
#curvePreview{--loadColor:#ffb65c;--bivColor:#c1a8ff}
:root[data-theme=light] #curvePreview{--loadColor:#a54c00;--bivColor:#6742a5}
#curvePreview svg{max-width:820px}
.bivReadout{color:var(--bivColor);text-align:center;font-weight:600}
#bivSource{width:100%;margin:6px 0;display:block;font:inherit;font-weight:400}
.bivPanel,#bivDashboard{border-left:3px solid var(--accent);border-radius:8px;background:var(--alt);padding:14px 16px;margin-block:16px}
.bivPanel strong{display:block;margin-top:6px}
.bivPanel p{color:var(--accent);margin:5px 0}
.bivPanel small{color:var(--muted)}
#comboCard .check{display:flex;align-items:center;gap:10px;background:var(--alt);border-radius:12px;padding:14px;flex-wrap:wrap}
#comboCard strong,#comboSaved{color:var(--accent)}
#comboSaved{margin-inline:10px}

#settingsActions{bottom:max(8px,env(safe-area-inset-bottom))}
#settingsSaveState:empty{display:none}
#settings input,#settings select,#settings button{scroll-margin-bottom:130px}
#settingsActions button:disabled{opacity:.6;cursor:wait}
@media(max-width:540px){#settingsActions{padding:9px}#settingsActions button{padding-inline:8px;flex:1 0 auto}#settingsSaveState{flex-basis:100%}}
</style></head><body>
<header>
<div class="brand"><svg width="40" height="40" viewBox="0 0 40 40" aria-hidden="true"><rect width="40" height="40" rx="12" fill="#39d8c3"/><path d="M6 22h7l4-12 6 20 4-12 2 4h5" fill="none" stroke="#05282d" stroke-width="3" stroke-linecap="round" stroke-linejoin="round"/></svg><h1 id="device">ThermoLogger S3</h1><span class="badge">ESP32-S3</span></div>
<div class="tools"><button id="helpOpen" aria-haspopup="dialog">Hilfe</button><button id="themeSwitch" type="button" role="switch" aria-label="Dunkelmodus" aria-checked="true">Dunkel</button></div>
</header><nav id="nav"><button data-tab="dash" class="active">Übersicht</button><button data-tab="analysis">Auswertung</button><button data-tab="reports">Tagesberichte</button><button data-tab="files">Messdaten</button><button data-tab="sensors">Sensoren</button><button data-tab="settings">Einstellungen</button><button data-tab="system">System</button></nav><main>
<div id="alarms" class="notice" hidden></div><div id="message" role="status"></div>
<section id="dash"><button hidden id="annualWarning" class="bad" onclick="showTab('files')">SD-Karte ab 75 % belegt · Daten sichern und automatische Löschung prüfen</button><article id="weatherPanel">
<div class="row"><div style="margin-right:auto"><div class="eyebrow">Digitale Fühler</div><h2>Online-Werte</h2></div>
<button id="editOnline">Standort und Fluss ändern</button></div>
<h3>Messkanäle des Loggers</h3><div id="feedRows">Status wird geladen …</div><h3>Ergänzende Browserdaten</h3><p id="onlineNetwork" class="muted"></p><div class="row"><h3 id="weatherTitle" style="margin-right:auto">Standortwetter</h3><a id="wo" target="_blank" rel="noopener noreferrer">WetterOnline ↗</a></div><div class="onlineGrid"><div class="onlineCard"><span>Außentemperatur</span><strong><b id="airOnline">—</b> <small>°C</small></strong><small id="airOnlineTime">Wird abgerufen …</small></div><div class="onlineCard"><span>Luftfeuchte</span><strong><b id="humOnline">—</b> <small>%</small></strong><small id="humOnlineTime">Wird abgerufen …</small></div><div class="onlineCard"><span>Wind</span><strong><b id="windOnline">—</b> <small>km/h</small></strong><small id="windOnlineTime">Wird abgerufen …</small></div></div>
<div id="weatherNow" role="status"></div>
<div class="row"><h3 id="riverTitle" style="margin-right:auto">Fluss</h3><a id="riverLink" target="_blank" rel="noopener noreferrer">Messstelle ↗</a></div><div class="onlineGrid"><div class="onlineCard"><span>Wassertemperatur</span><strong><b id="waterOnline">—</b> <small>°C</small></strong><small id="waterOnlineTime">Wird abgerufen …</small></div><div class="onlineCard"><span>Abfluss</span><strong><b id="flowOnline">—</b> <small>m³/s</small></strong><small id="flowOnlineTime">Wird abgerufen …</small></div><div class="onlineCard"><span>Wasserstand</span><strong><b id="levelOnline">—</b> <small>cm</small></strong><small id="levelOnlineTime">Wird abgerufen …</small></div></div>
<div id="riverStatus" role="status"></div><p id="bivDashboard" hidden></p><div class="row onlineActions"><button id="goCooling">Zur Abkühlprognose</button><button id="refreshAll">Aktualisieren</button></div>
<small>Wettermodell von <a href="https://open-meteo.com/" target="_blank" rel="noopener">Open-Meteo</a> · GeoNames · <a href="https://creativecommons.org/licenses/by/4.0/">CC BY 4.0</a>. Flussmesswerte vom Bayerischen Landesamt für Umwelt, GKD. Alle Zeiten in deutscher Ortszeit.</small></article>
<div class="dashhead"><div><div class="eyebrow">Lokale Messdaten</div><h2>Aktuelle Werte</h2><small id="trialInfo" style="display:block;overflow-wrap:anywhere"></small><details><summary>Im Haus-WLAN öffnen</summary><a href="http://thermologger.local/">thermologger.local</a> · <span id="lanIP"></span><br>Optional mit lokalem DNS-Eintrag — thermo.logger</details></div>
<button id="dataOpen" aria-haspopup="dialog">Gerätezeit</button></div>
<div class="instruction">Tippe auf eine Kachel für den Einzelverlauf.</div><div class="grid" id="tiles"></div><div class="grid" id="extraTiles" style="margin-top:12px"></div><article id="historyPanel" tabindex="-1"><div class="chartHead"><h2>Messwertverlauf</h2><button id="restoreView" hidden>Zurück zur Auswahl</button><div class="periods"><button data-period="1">1 Tag</button><button data-period="7">7 Tage</button><button data-period="30">30 Tage</button><button data-period="90">90 Tage</button></div></div><div class="chartTools"><button id="dateButton" aria-expanded="false" aria-controls="dateFields">Zeitraum anpassen</button><a href="#curvePicker" id="moreCharts" aria-controls="curvePicker" aria-expanded="false">Kurven wählen</a></div><div class="row" id="dateFields" hidden><label>Von <input type="date" id="from"></label><label>Uhrzeit <select id="fromTime"><option value="00:00">00:00</option><option value="00:15">00:15</option><option value="00:30">00:30</option><option value="00:45">00:45</option><option value="01:00">01:00</option><option value="01:15">01:15</option><option value="01:30">01:30</option><option value="01:45">01:45</option><option value="02:00">02:00</option><option value="02:15">02:15</option><option value="02:30">02:30</option><option value="02:45">02:45</option><option value="03:00">03:00</option><option value="03:15">03:15</option><option value="03:30">03:30</option><option value="03:45">03:45</option><option value="04:00">04:00</option><option value="04:15">04:15</option><option value="04:30">04:30</option><option value="04:45">04:45</option><option value="05:00">05:00</option><option value="05:15">05:15</option><option value="05:30">05:30</option><option value="05:45">05:45</option><option value="06:00">06:00</option><option value="06:15">06:15</option><option value="06:30">06:30</option><option value="06:45">06:45</option><option value="07:00">07:00</option><option value="07:15">07:15</option><option value="07:30">07:30</option><option value="07:45">07:45</option><option value="08:00">08:00</option><option value="08:15">08:15</option><option value="08:30">08:30</option><option value="08:45">08:45</option><option value="09:00">09:00</option><option value="09:15">09:15</option><option value="09:30">09:30</option><option value="09:45">09:45</option><option value="10:00">10:00</option><option value="10:15">10:15</option><option value="10:30">10:30</option><option value="10:45">10:45</option><option value="11:00">11:00</option><option value="11:15">11:15</option><option value="11:30">11:30</option><option value="11:45">11:45</option><option value="12:00">12:00</option><option value="12:15">12:15</option><option value="12:30">12:30</option><option value="12:45">12:45</option><option value="13:00">13:00</option><option value="13:15">13:15</option><option value="13:30">13:30</option><option value="13:45">13:45</option><option value="14:00">14:00</option><option value="14:15">14:15</option><option value="14:30">14:30</option><option value="14:45">14:45</option><option value="15:00">15:00</option><option value="15:15">15:15</option><option value="15:30">15:30</option><option value="15:45">15:45</option><option value="16:00">16:00</option><option value="16:15">16:15</option><option value="16:30">16:30</option><option value="16:45">16:45</option><option value="17:00">17:00</option><option value="17:15">17:15</option><option value="17:30">17:30</option><option value="17:45">17:45</option><option value="18:00">18:00</option><option value="18:15">18:15</option><option value="18:30">18:30</option><option value="18:45">18:45</option><option value="19:00">19:00</option><option value="19:15">19:15</option><option value="19:30">19:30</option><option value="19:45">19:45</option><option value="20:00">20:00</option><option value="20:15">20:15</option><option value="20:30">20:30</option><option value="20:45">20:45</option><option value="21:00">21:00</option><option value="21:15">21:15</option><option value="21:30">21:30</option><option value="21:45">21:45</option><option value="22:00">22:00</option><option value="22:15">22:15</option><option value="22:30">22:30</option><option value="22:45">22:45</option><option value="23:00">23:00</option><option value="23:15">23:15</option><option value="23:30">23:30</option><option value="23:45">23:45</option></select></label><label>Bis <input type="date" id="to"></label><label>Uhrzeit <select id="toTime"><option value="">Tagesende (00:00 Folgetag)</option><option value="00:00">00:00</option><option value="00:15">00:15</option><option value="00:30">00:30</option><option value="00:45">00:45</option><option value="01:00">01:00</option><option value="01:15">01:15</option><option value="01:30">01:30</option><option value="01:45">01:45</option><option value="02:00">02:00</option><option value="02:15">02:15</option><option value="02:30">02:30</option><option value="02:45">02:45</option><option value="03:00">03:00</option><option value="03:15">03:15</option><option value="03:30">03:30</option><option value="03:45">03:45</option><option value="04:00">04:00</option><option value="04:15">04:15</option><option value="04:30">04:30</option><option value="04:45">04:45</option><option value="05:00">05:00</option><option value="05:15">05:15</option><option value="05:30">05:30</option><option value="05:45">05:45</option><option value="06:00">06:00</option><option value="06:15">06:15</option><option value="06:30">06:30</option><option value="06:45">06:45</option><option value="07:00">07:00</option><option value="07:15">07:15</option><option value="07:30">07:30</option><option value="07:45">07:45</option><option value="08:00">08:00</option><option value="08:15">08:15</option><option value="08:30">08:30</option><option value="08:45">08:45</option><option value="09:00">09:00</option><option value="09:15">09:15</option><option value="09:30">09:30</option><option value="09:45">09:45</option><option value="10:00">10:00</option><option value="10:15">10:15</option><option value="10:30">10:30</option><option value="10:45">10:45</option><option value="11:00">11:00</option><option value="11:15">11:15</option><option value="11:30">11:30</option><option value="11:45">11:45</option><option value="12:00">12:00</option><option value="12:15">12:15</option><option value="12:30">12:30</option><option value="12:45">12:45</option><option value="13:00">13:00</option><option value="13:15">13:15</option><option value="13:30">13:30</option><option value="13:45">13:45</option><option value="14:00">14:00</option><option value="14:15">14:15</option><option value="14:30">14:30</option><option value="14:45">14:45</option><option value="15:00">15:00</option><option value="15:15">15:15</option><option value="15:30">15:30</option><option value="15:45">15:45</option><option value="16:00">16:00</option><option value="16:15">16:15</option><option value="16:30">16:30</option><option value="16:45">16:45</option><option value="17:00">17:00</option><option value="17:15">17:15</option><option value="17:30">17:30</option><option value="17:45">17:45</option><option value="18:00">18:00</option><option value="18:15">18:15</option><option value="18:30">18:30</option><option value="18:45">18:45</option><option value="19:00">19:00</option><option value="19:15">19:15</option><option value="19:30">19:30</option><option value="19:45">19:45</option><option value="20:00">20:00</option><option value="20:15">20:15</option><option value="20:30">20:30</option><option value="20:45">20:45</option><option value="21:00">21:00</option><option value="21:15">21:15</option><option value="21:30">21:30</option><option value="21:45">21:45</option><option value="22:00">22:00</option><option value="22:15">22:15</option><option value="22:30">22:30</option><option value="22:45">22:45</option><option value="23:00">23:00</option><option value="23:15">23:15</option><option value="23:30">23:30</option><option value="23:45">23:45</option></select></label><button id="loadChart">Anzeigen</button></div>
<div id="curvePicker" hidden>
<strong>Kurven auswählen</strong><p>Wähle die Messreihen für das gemeinsame Diagramm. Die Auswahl wird am Gerät gespeichert.</p>
<div id="curveOptions" class="formgrid"></div>
<div class="row"><button id="applyCurves" class="primary">Auswahl übernehmen</button><button id="cancelCurves">Abbrechen</button><button id="curveSettings">Zu den Einstellungen</button></div></div>
<div role="status" id="curveNote"></div>
<div class="row" id="legend" role="group" aria-label="Zeitreihen ein- und ausblenden"></div>

<div id="axisInfo" class="muted"></div><div style="overflow-x:auto"><canvas style="touch-action:pan-x pan-y" id="chart" aria-label="Messwertverlauf"></canvas></div><div id="tip"></div><div id="additional"></div>
<details><summary>Hilfe zu den Kurven</summary><p>Tippe auf die Datumsangabe, um einen eigenen Zeitraum einzustellen. Mit „Anzeigen“ übernimmst du ihn. Über „Kurven wählen“ kannst du aktive Fühler und Messwerte ergänzen. Temperatur steht links, relative Luftfeuchte rechts auf einer Skala von 0 bis 100 %. Weitere Einheiten erhalten jeweils eine eigene Skala rechts. Kurven gleicher Einheit teilen sich eine Skala.</p><p>Durchgestrichene Namen sind ausgeblendet. Erneutes Tippen zeigt die Kurve wieder. Die Aufzeichnung läuft unverändert weiter.</p><p> Eine Lücke in der Linie bedeutet, dass für den Zeitraum Messwerte fehlen.</p></details></article>
<article class="quick"><div><h2>Heizkurve prüfen</h2><p>Wie gut folgt der gemessene Vorlauf dem Sollwert bei wechselnder Außentemperatur?</p></div><button id="goHeat" class="primary">Soll und Ist vergleichen</button></article>
<article class="devices"><div class="row"><strong id="sensorOverview">Sensorstatus wird geladen …</strong><button id="dashSensors">Sensoren verwalten</button><span id="rtcBadge" class="muted">RTC wird geprüft …</span></div><span id="connection"></span></article>
</section>
<section id="analysis" hidden><article id="heat">
<div class="row"><h2 style="margin:0 auto 0 0">Vorlauf · Soll und Ist</h2><select id="heatRange" aria-label="Zeitraum Vorlauf"><option value="1" selected>24 Stunden</option><option value="7">7 Tage</option><option value="30">30 Tage</option><option value="90">90 Tage</option></select></div>
<p class="muted" id="heatDates"></p>
<div class="row" id="heatLegend"><button id="sollLine" aria-pressed="true">Soll</button><button id="istLine" aria-pressed="true">Ist</button><strong id="delta"></strong></div>
<div style="overflow-x:auto"><canvas id="heatChart"></canvas></div><div class="muted" id="heatTip"></div>
<label class="field">Ist-Vorlauffühler<select id="heatProbe"></select></label><p id="designInfo"></p><p>Sollwerte werden aus der aufgezeichneten Außenluft berechnet. Wähle den aufgezeichneten Vorlauffühler als Istwert.</p>
<details open><summary>Heizkurve und Auslegungspunkt</summary><form id="curveForm"><div class="heatInputs"><label>Auslegungsaußentemperatur (°C)<input id="design" type="number" step="any" min="-60" max="25" value="-12" required><small>Bei dieser Außentemperatur gilt die angegebene Heizleistung.</small></label><label>Maximaler Vorlauf (°C)<input id="maximum" type="number" step="any" min="10" max="120" value="50" required><small>Obergrenze und Ausgangswert der Heizkurve am Auslegungspunkt.</small></label><label>Maximale thermische Leistung (kW)<input id="power" type="number" step="any" min="0.001" max="1000000" value="" placeholder="Optional"><small>Für die rechte Achse hier die benötigte Heizleistung des Gebäudes am Auslegungspunkt eintragen. Das Modell rechnet linear bis 0 kW bei der Heizgrenztemperatur. Unterhalb des Auslegungspunkts steigt der Bedarf weiter.</small></label>
<div><label>Bivalenzumschaltung<select id="bivSource">
<option value="water" selected>Gewässertemperatur</option>
<option value="air">Außentemperatur</option></select></label>
<small>Für die Flusswärmepumpe in Wadendorf gilt die Wassertemperatur der gewählten Messstelle. Die Heizkurve folgt weiterhin der Außenluft.</small></div>
<label id="waterField">Umschalttemperatur Wasser (°C)<input id="waterLimit" type="number" step="any" value="" placeholder="Optional"><small>Bei oder unter diesem Wert ist die Umschaltschwelle erreicht. Die Messstelle dient als Referenz für die Anzeige.</small></label>
<label id="airField" hidden>Umschalttemperatur Luft (°C)<input id="bivalent" type="number" step="any" min="-60" value="" placeholder="Optional" disabled><small>Bei oder unter dieser Außentemperatur ist die Umschaltschwelle erreicht. Die Raute zeigt sie auf der Heizkurve.</small></label><div><label>Heizgrenztemperatur<select id="limitPreset">
<option value="15" selected>15 °C (Altbau)</option>
<option value="12">12 °C (Neubau)</option>
<option value="10">10 °C (Niedrigenergiehaus)</option>
<option value="custom">Eigener Wert</option></select></label>
<label id="limitCustom" hidden>Eigener Wert (°C)<input id="footAir" type="number" step="any" inputmode="decimal" value="15" required disabled></label>
<small>Ab dieser Außentemperatur schaltet die Heizung im Modell ab. Mit „Eigener Wert“ kannst du auch Zwischenwerte wie 13,5 °C eingeben.</small></div><label>Minimaler Vorlauf (°C)<input id="footWater" type="number" step="any" min="5" max="100" value="20" required><small>Unter diese Temperatur fällt der Sollwert im Heizbetrieb nicht.</small></label><div class="heatControl"><label>Steilheit (K/K)<input id="slope" type="number" step="any" min="0" max="20" value="1.11111111" required></label>
<input id="slopeRange" aria-label="Steilheit (K/K) einstellen" type="range" min="0" max="3" step="0.01" value="1.11">
<div class="rangeEnds" aria-hidden="true"><span id="slopeLow">0</span><span id="slopeHigh">3</span></div>
<small>So viele Grad sinkt der Vorlauf je Grad Erwärmung draußen. Änderungen an den Temperaturgrenzen setzen die Steilheit auf die Verbindung der beiden Eckpunkte zurück.</small></div><div class="heatControl"><label>Parallelverschiebung (K)<input id="shift" type="number" step="any" min="-50" max="50" value="0" required></label>
<input id="shiftRange" aria-label="Parallelverschiebung (K) einstellen" type="range" min="-10" max="10" step="0.1" value="0">
<div class="rangeEnds" aria-hidden="true"><span id="shiftLow">-10</span><span id="shiftHigh">10</span></div>
<small>Positive Werte erhöhen den Sollwert, negative senken ihn. Minimum und Maximum bleiben wirksam.</small></div></div><div class="bivPanel"><div class="eyebrow">Bivalenzumschaltung · Vorschau</div><strong id="bivReading"></strong><p id="bivResult" role="status"></p><small>Die Anzeige vergleicht den aktuellen Online-Wert mit der Schwelle. Sie steuert keine Anlage.</small></div><div id="curvePreview"></div><label>Außentemperatur prüfen <output id="example"></output><input type="range" id="sampleAir" step="0.1" value="0" style="width:100%"></label>
<p id="previewText" aria-live="polite"></p><button class="primary" id="applyFoot">Anwenden</button>
<p class="muted" id="heatFormula" role="status"></p></form></details>
</article>
<article id="cooling"><h2>Abkühlprognose · 72 Stunden</h2>
<p>Modell für einen unbeheizten Wasserspeicher. Starttemperatur und Zeitkonstante können aus dem Logger übernommen oder eingegeben werden. Die Zeitkonstante gibt an, nach wie vielen Stunden bei konstanter Außenluft noch rund 37 % des ursprünglichen Temperaturunterschieds bestehen.</p>
<div class="heatInputs">
<label>Außenluft<select id="airSource"><option value="weather">Standortwetter</option><option value="manual">Konstante Temperatur</option></select></label>
<label id="fixedAir" hidden>Außenluft (°C)<input id="scenario" type="number" step="any" value="0"></label>
<label>Speicher zu Beginn (°C)<input type="number" min="0" max="100" step="any" id="startWater" placeholder="Messwert oder eingeben"></label>
<label>Zeitkonstante (h)<input type="number" min="0.1" max="100000" step="any" id="timeConstant" placeholder="Modell oder eingeben"></label></div>
<button id="predict">Berechnen</button><p id="modelInfo" role="status"></p>
<div id="coolLegend"><b id="waterKey">━ Speicher</b> · <b id="airKey">━ Außenluft</b></div><canvas id="forecast"></canvas><div id="forecastResult"></div><p class="muted">Ohne Sonne, Wind, Zuflüsse oder Phasenwechsel. Die Rechnung endet bei 0 °C. Keine Prognose für die Wiesent und kein Frostschutzalarm.</p></article><article><h2>Heizbedarfsabschätzung</h2><div id="heating"></div><small>Empirischer Wärmeverlustkoeffizient; kein Nachweis zur Heizungsdimensionierung.</small></article></section>
<section id="reports" hidden><article><h2>Statistischer Tagesbericht</h2><div class="row"><input type="date" id="reportDate"><label>Von <select id="reportStart"></select></label><label>Bis <select id="reportStop"></select></label><button id="loadReport">Anzeigen</button><button id="reportCsv">CSV exportieren</button></div><div id="reportBody"></div><div id="probeReport"></div></article><article><h2>Monats- und Jahresvergleich</h2><div class="row"><label>Von <input type="date" id="reportFrom"></label><label>Bis <input type="date" id="reportTo"></label><button id="compare">Vergleichen / CSV</button></div><div id="compareBody"></div><small>Es werden vorhandene Tagesberichte einzeln geladen. Maximal 366 Tage.</small></article></section>
<section id="files" hidden>
<article>
<h2>Jahresarchiv · fünf Minuten</h2>
<p>Je zwei Zeitfenster werden gemeinsam auf microSD gespeichert. Fehlende Werte bleiben leer. UTC-Zeit und Ortszeit mit Zeitversatz stehen in jeder CSV.</p>
<form action="/api/annual" method="get" class="row">
<label>Von<input type="date" name="from" required></label><label>Bis<input type="date" name="to" required></label>
<button class="primary">CSV · bis zu zwei Jahre</button></form>
<p id="annualYears" class="row"></p>
<div style="position:relative;background:var(--alt);border-radius:8px;overflow:hidden;height:14px"><div id="annualBar" style="height:100%"></div><span style="position:absolute;inset:0 auto 0 90%;border-left:2px solid currentColor"></span></div>
<p id="annualSpace"></p><p id="annualResult" role="status"></p><button id="annualCheck" type="button">SD-Karte prüfen</button>
<p id="annualAction"></p>
<h3>Altarchiv bis 1.8.2 · nur lesen</h3>
<form action="/api/archive" method="get" class="row">
<label>Zeitraum<select id="archiveYear" name="year" required></select></label>
<label>Auflösung<select name="level">
<option value="ten">10 Minuten</option><option value="raw">Einzelmessungen</option>
<option value="day">Tag</option><option value="month">Monat</option><option value="year">Jahr</option>
</select></label><button type="submit" class="primary">CSV herunterladen</button>
</form>
<p class="muted">Jede CSV umfasst bis zu zwei Kalenderjahre ab Beginn der Archivierung. Einzelmessungen können sehr große Dateien ergeben.</p>
<div class="row"><strong id="archiveStatus" role="status"></strong><button id="archiveRefresh" type="button">Status aktualisieren</button></div>
<details><summary>Speicher und Aufbewahrung</summary>
<p id="archiveMemory"></p>
<p>Keine Altersgrenze. Optionale Bereinigung ab 90 % nach NTP-Zeitprüfung. Pro Überschreitung wird höchstens eine verifizierte Jahresdatei dieses Geräts entfernt, das älteste abgeschlossene Jahr zuerst. Details im Ereignisprotokoll.</p>
<button type="button" disabled id="archiveCleanup">Bereinigung prüfen</button>
</details></article>
<article><h2>Rohdaten / CSV</h2><div class="row"><button id="refreshFiles">Dateiliste laden</button><a href="/api/download?date=events">Ereignisprotokoll</a><a href="/api/download?date=calibration-history">Offsetänderungen (CSV)</a><a href="/api/download?date=replacements">Fühlertausch (CSV)</a></div><form action="/api/download" method="get" class="row"><label>Teilintervalle ab Version 1.8.3<input type="date" name="date" required></label><input type="hidden" name="segments" value="1"><button>Teilintervalle (CSV)</button></form>
<p class="muted">UTC-Sekunden · gültige Messungen · Rohmittel · Offset in K oder Prozentpunkten (pp) · korrigiertes Mittel. Der Wechsel markiert die erste Messung mit neuer Zuordnung. Ohne gültige Messung bleibt der Wert leer.</p>
<div id="fileList"></div><hr><h2>Excel-Export</h2><div class="row"><label>Von <input id="exportFrom" type="date"></label><label>Bis <input id="exportTo" type="date"></label><button id="export">Zeitraum exportieren</button></div><p class="muted">Bis 93 Tage pro Export. Deutsche Dezimaltrennzeichen, UTC-ISO und Ortszeit mit Zeitzonenabkürzung. Rohdatei bleibt unverändert.</p></article></section>
<section id="settings" hidden><article id="onlineSettings"><div class="eyebrow">Digitale Fühler</div><h2>Standort und Fluss</h2>
<fieldset style="min-width:0"><legend>Automatischer Abruf am Logger</legend>
<label><input type="checkbox" id="fAir"> Wetter · Open-Meteo</label>
<label>Breitengrad<input id="fLat" type="number" step="any" min="-90" max="90" required></label>
<label>Längengrad<input id="fLon" type="number" step="any" min="-180" max="180" required></label>
<label><input type="checkbox" id="fRiver"> Wassertemperatur · GKD Bayern</label>
<select id="fStation" aria-label="Messstelle"><option>Wiesent · Hollfeld</option><option>Pegnitz · Güntersthal</option><option>Regnitz · Pettstadt</option></select>
<p>Der Logger ruft Werte auch bei geschlossenem Browser ab. Ein Standortwechsel führt den bisherigen Kanal fort.</p>
<button type="button" disabled id="fSave">Logger-Quellen speichern</button> <span role="status" id="fStatus"></span></fieldset><h3>Separate Browseransicht</h3>
<h3>Wetterstandort</h3><form id="locationForm" class="row"><select aria-label="Wetterstandort" id="locationPick"></select>
<input type="search" required minlength="2" placeholder="Ort oder PLZ" aria-label="Ort oder PLZ" id="placeQuery"><button>Ort suchen</button><button type="button" id="retryWeather">Aktualisieren</button></form>
<div role="status" id="searchInfo"></div>
<p class="muted">Wähle einen Ort für Wetter und Abkühlprognose. Bei mehreren Suchtreffern öffne die Auswahlliste.</p>
<h3>Fluss und Messstelle</h3><label class="field">Optionaler GKD-Datenserver (HTTPS)<input type="url" id="riverGateway" placeholder="https://…"><small>Nur erforderlich, wenn der Datenabruf im Browser blockiert wird. Die Adresse bleibt lokal gespeichert.</small></label><select aria-label="Fluss und Messstelle" id="riverPick"></select>
<p class="muted">Die Messstelle ist unabhängig vom Wetterstandort. Alle drei Flusswerte stammen vom gewählten Pegel. Deine Auswahl wird sofort in diesem Browser gespeichert. Das Messarchiv bleibt unverändert.</p>
<button class="primary" id="backOnline">Online-Werte anzeigen</button></article><article><h2>Konfiguration</h2><p class="muted">Die Geräteeinstellungen werden dauerhaft gespeichert. „Verbindung prüfen“ speichert das Haus-WLAN bei Erfolg sofort. Leere Passwortfelder behalten das bisherige Passwort.</p><div class="configTools"><label class="field">Direkt zum Abschnitt<select id="sectionJump"><option value="">Abschnitt auswählen …</option></select></label><label class="check"><input type="checkbox" checked id="tipsOn">Erklärungen anzeigen</label></div><div id="fields"></div><form id="configForm"><h2>Messwerte und Reihenfolge</h2><p>Mit den Pfeilen verschiebst du einen Messwert nach oben oder unten. „Übersicht“ zeigt seine Kachel, „Statistik“ nimmt ihn in die Standardauswahl für den Verlauf auf. Ausblenden beendet die Aufzeichnung nicht.</p><div id="layout"></div></form></article><article><h2>Firmware aktualisieren</h2>
<p>Die Firmware ist die Gerätesoftware des ESP32. Nur die passende App-BIN installieren. Am Gerät zuerst unter „Firmware und Updates“ Updates erlauben und speichern. Nur im vertrauenswürdigen Netz oder über VPN aktualisieren. Kopiere die Prüfsumme der gewählten Datei aus SHA256SUMS.txt ins zweite Feld. Einzelne fehlende Sensoren und SD-Ausfall verhindern die Prüfung nicht. Bei fehlender SD ist der RAM-Puffer begrenzt. Nur die App-BIN verwenden. Selbsttest und 24-Stunden-Bewährung laufen auch bei geschlossenem Tab weiter. Während der 24-Stunden-Bewährung bleiben die gespeicherten Einstellungen unverändert, damit auch die Rückfallversion sie lesen kann. Kalibrierung, Einstellungen und Neustart sind vorübergehend gesperrt.</p>
<p>Für eine zuverlässige Firmware-Übertragung pausiert der ThermoLogger vorübergehend ungenutzte Netzwerkverbindungen und Hintergrunddienste. Dadurch stehen mehr Ressourcen zur Verfügung und das Risiko eines Übertragungsabbruchs sinkt. Anschließend wird der vorherige Betriebszustand wiederhergestellt.</p>
<button type="button" id="otaMode">Update-Modus aktivieren</button><span id="modeStatus" role="status"></span>
<details><summary>Installationsverlauf und Rückfall</summary><div id="otaHistory"></div>
<div id="rollbackBox" hidden><p id="rollbackTarget"></p><label>Admin-Passwort erneut eingeben<input id="rollbackPass" type="password" autocomplete="off"></label><button type="button" id="rollbackGo">Rückfall bestätigen</button></div></details>
<div class="row"><input type="file" id="image" accept=".bin"><input id="checksum" placeholder="SHA-256 aus SHA256SUMS.txt" maxlength="64"><button id="install">Update installieren</button></div><progress id="otaProgress" max="100" value="0" hidden style="width:100%"></progress><p role="status" id="otaInfo"></p></article><article><h2>Sensoren und Anschlüsse</h2><p>Temperaturfühler ein-/ausschalten, Namen vergeben und ihre erkannten Anschlüsse prüfen.</p><button id="manageSensors">Sensorverwaltung öffnen</button></article><article><h2>Gerät neu starten</h2><p>Die Messung wird kurz unterbrochen. Gespeicherte Messdaten und Einstellungen werden nicht gelöscht.</p><button id="restartDevice" type="button">Gerät neu starten</button><p id="restartInfo" role="status"></p></article><article><h2>Einstellungen sichern und wiederherstellen</h2><p>Lade vor größeren Änderungen deine Einstellungen als JSON-Datei herunter. Mit „Konfiguration importieren“ spielst du sie wieder ein. Passwörter und Messdaten sind in der Sicherung nicht enthalten und bleiben beim Import unverändert.</p><div class="row"><button id="backupConfig" type="button">Konfiguration herunterladen</button><input id="restoreConfigFile" type="file" accept=".json,application/json"><button id="restoreConfig" type="button">Konfiguration importieren</button></div><p id="backupInfo" role="status"></p></article>
<article id="settingsActions">
<button type="submit" form="configForm" id="settingsSave" class="primary" disabled>Speichern</button>
<button type="button" id="settingsBack">Zurück zur Übersicht</button>
<p id="settingsSaveState" role="status"></p>
</article></section>
<section id="system" hidden><article><h2>Live-Diagnose</h2><p id="tlInfo" aria-live="polite"></p><div id="system184"></div><p id="system184Build" class="muted"></p><button id="system184Refresh" type="button">Systemstatus aktualisieren</button><label class="field">Schweregrad im Ereignisprotokoll / Bericht<select id="reportLevel"><option value="all">Alle</option><option value="info">Information</option><option value="warn">Warnung</option><option value="error">Fehler</option><option value="critical">Kritischer Fehler</option></select></label><label><input id="reportExtended" type="checkbox"> Netzwerkdetails im Bericht freigeben</label><p class="muted">Standardmäßig anonymisiert. Passwörter, Zugangsdaten und Sitzungsschlüssel werden nicht exportiert.</p><pre id="onlineDiagnostics" style="white-space:pre-wrap;overflow-wrap:anywhere"></pre><button type="button" id="tlPause">Pause</button> <label><input id="tlFilter" type="checkbox"> Nur Fehler und Warnungen</label><pre id="tlLog" style="white-space:pre-wrap;overflow:auto;max-height:18rem"></pre></article>
<article><h2>Zeit und Diagnose</h2><div id="diagnostics"></div><button id="syncTime">Uhrzeit vom Smartphone übernehmen</button><p class="muted">Interne Zeit UTC; Anzeige Europe/Berlin. Bei ungültiger Uhrzeit wird nicht auf SD protokolliert. OTA und MQTT sind optionale lokale Dienste; kein Internetzugriff auf das Gerät freigeben.</p></article>
<article><h2>SD-Karte prüfen</h2><p>Automatisch: bekannte SDMMC-Profile mit reduziertem Takt, danach SPI für ESPS3 RE:1.0. Eine Karte gilt erst nach einem erfolgreichen Schreib-/Lesetest als bereit. Es wird niemals automatisch formatiert.</p><div class="row"><button id="sdTest">SD Schreib-/Lesetest</button><button id="sdReinit">SD neu initialisieren</button><button id="saveDiagnosis">Systembericht herunterladen</button></div><div id="sdHardware"></div><details><summary>Versuchsprotokoll</summary><pre id="sdTrace"></pre></details><p class="muted">SDHC/FAT32, stabile Versorgung und saubere Kontakte prüfen. Ein Softwaretest kann „keine Karte“, falsche Pins und Kontaktfehler beim fehlgeschlagenen Mount nicht sicher unterscheiden. Nach SPI-Betrieb kann zum Wechsel auf SDMMC ein vollständiges Aus- und Einschalten nötig sein.</p></article>
<article><h2>RGB-LED prüfen</h2><div id="ledHardware"></div><button id="ledTest">LED-Farbtest starten</button><p>Je 0,8 Sekunden: Rot → Grün → Blau → Weiß → Aus, anschließend wieder die Statusanzeige. Der Test funktioniert auch bei abgeschalteter Status-LED. Bitte die Farben am Gerät beobachten; die LED besitzt keinen Rückkanal.</p></article>
<article><h2>Sensoranschlüsse</h2><p>Die Sensorverwaltung zeigt jede erkannte ROM-Adresse mit IO4 oder IO5 und aktuellem Rohwert.</p><button id="systemSensors">Sensorverwaltung öffnen</button></article>
<article><h2>RTC DS3231 prüfen</h2><p id="rtcState">Noch nicht geprüft</p><div id="rtcDetails"></div><div class="row"><button id="rtcTest">RTC prüfen</button><button id="rtcSync">RTC auf Browserzeit stellen</button></div><p class="muted">SDA an IO6, SCL an IO7, Versorgung und Pull-ups nach 3V3. Ein gesetztes OSF zeigt eine frühere Taktunterbrechung; die Batteriespannung kann diese Hardware nicht messen.</p></article></section>
<section id="sensors" hidden><article><details><summary>Kiosk · Namen, Farben und öffentliche Freigaben</summary>
<p>Nur angehakte Messgrößen sind ohne Anmeldung sichtbar, einschließlich bis zu sieben Tagen Stundenverlauf seit dem Start. Leere Namen folgen dem Sensor. Die Diagrammauswahl findest du unter Einstellungen → Sensoren.</p>
<form id="channelPrefs"><label><input type="checkbox" id="combinedChannels"> DHT22 je Fühler gruppieren</label>
<div id="channelRows"></div><button class="primary">Freigaben speichern</button><span id="channelNote" role="status"></span></form></details></article><article><h2>Temperatursensoren</h2><p>Die Suche erkennt DS18B20 an IO4 und IO5. Der DHT22 hat eine eigene Karte. Für eine neue Messreihe den vorgeschlagenen Fühler aktivieren, benennen und speichern. Für einen Austausch am bisherigen Kanal „Fühler ersetzen“ wählen.</p><div class="row"><button id="scanSensors">Fühler suchen</button><button id="reloadSensors">Einstellungen neu laden</button><strong id="sensorSummary"></strong></div><details><summary>Erkannte Fühler und Anschlüsse</summary><div id="sensorDiscovery"></div></details></article>
<article class="sensor-card"><details><summary>DHT22 außen · Fühler 10 · IO16</summary>
<p id="outsideStatus"></p><div class="row">
<label>Temperaturkorrektur (K)<input id="outsideT" type="number" step="0.01" min="-15" max="15"></label>
<label>Feuchtekorrektur (Prozentpunkte)<input id="outsideRH" type="number" step="0.01" min="-15" max="15"></label>
<button type="button" id="outsideApply">Korrekturen speichern</button>
<button type="button" id="outsideSwap">DHT22 außen ersetzen</button></div><p id="outsideNote" role="status"></p></details></article>
<form id="sensorForm"><article class="sensor-card" id="comboCard">
<div class="eyebrow">Kombifühler · DHT22 · IO15</div>
<h2 id="comboTitle">Innen</h2>
<label class="field">Eigener Name des DHT22<input id="roomName" maxlength="32" required></label>
<p id="roomId"></p>
<p>Welche Messwerte sollen auf der Übersicht erscheinen? Beide stammen vom selben Fühler und haben jeweils einen eigenen Verlauf.</p>
<div class="row">
<label class="check"><input type="checkbox" id="comboTemp"> Temperatur <strong id="comboTempValue"></strong></label>
<label class="check"><input type="checkbox" id="comboHumidity"> Relative Luftfeuchte <strong id="comboHumidityValue"></strong></label>
</div>
<p class="muted" id="comboHint">Die Häkchen bestimmen die Anzeige. Beide Messwerte bleiben im Verlauf verfügbar.</p>
<div class="formgrid">
<label class="field">Temperaturkorrektur (K)<input id="roomTemp" type="text" required><small id="roomTempRaw"></small></label>
<label class="field">Feuchtekorrektur (Prozentpunkte)<input id="roomRh" type="text" required><small id="roomRhRaw"></small></label>
</div>
<p class="muted">Die Korrektur wird zum Rohwert addiert. Bei 52 % und +3 Prozentpunkten zeigt die Übersicht 55 %. Änderungen werden mit gültiger Gerätezeit ab jetzt protokolliert.</p>
<button type="submit" class="primary">Sensoren speichern und übernehmen</button>
<span id="comboSaved" role="status"></span>
<details id="roomSwap"><summary>Fühler ersetzen</summary>
<p>Registriere nach dem physischen Austausch einen neuen DHT22 am selben Anschluss. Name und Messreihen bleiben erhalten. Beide Korrekturen starten bei null. Der Logger protokolliert eine neue Wechselnummer.</p>

<button type="button" id="roomReplace">DHT22 ersetzen</button>
<p id="roomFeedback" role="status"></p></details>
<details><summary>Tausch und Korrekturen</summary>
<a href="/api/download?date=replacements">Fühlertausch (CSV)</a> · <a href="/api/download?date=calibration-history">Korrekturen (CSV)</a></details>
<small>Name, Auswahl, Wechsel und Korrekturen werden am Gerät gespeichert.</small>
</article><div id="sensorCards"></div><article><button type="submit" class="primary">Sensoren speichern</button><button type="button" id="sensorDashboard">Zur Übersicht</button><p id="sensorSaveState" role="status"></p></article></form></section>
</main><footer><span>ThermoLogger · Firmware <span id="footerVersion">–</span> · Lokaler Betrieb</span><button id="dataFoot">Datenquellen</button></footer>
<dialog id="helpDialog" aria-labelledby="helpTitle"><form method="dialog"><button aria-label="Hilfe schließen">×</button></form><h2 id="helpTitle">Hilfe</h2><div id="helpBody"></div></dialog>
<dialog id="sourceDialog" aria-labelledby="sourceTitle"><form method="dialog"><button aria-label="Datenquellen schließen">×</button></form><h2 id="sourceTitle">Datenstand und Quellen</h2><p>Lokale Messwerte von der SD-Karte, Online-Wetter von Open-Meteo und Flussdaten vom GKD (sofern erreichbar). Online-Daten werden separat angezeigt und nicht als lokale Messwerte archiviert.</p></dialog><script>
const byId=id=>document.getElementById(id);
const symbols={
 dash:'M3 3h7v7H3z M14 3h7v7h-7z M3 14h7v7H3z M14 14h7v7h-7z',
 analysis:'M3 4v16h18 M6 15l4-6 4 3 6-8',
 reports:'M4 5h16v16H4z M4 10h16 M8 3v4 M16 3v4 M8 14h3 M8 17h7',
 files:'M5 3h9l5 5v13H5z M14 3v6h5 M9 13h6 M9 17h6',
 sensors:'M10 14V5a3 3 0 0 1 6 0v9a5 5 0 1 1-6 0 M13 16v-6 M4 6h3 M4 10h3',
 settings:'M3 6h8m4 0h6M3 12h2m4 0h12M3 18h10m4 0h4 M15 6a2 2 0 1 1-4 0 2 2 0 1 1 4 0 M9 12a2 2 0 1 1-4 0 2 2 0 1 1 4 0 M17 18a2 2 0 1 1-4 0 2 2 0 1 1 4 0',
 system:'M3 4h18v13H3z M8 21h8 M12 17v4 M6 11h3l2-4 3 7 2-3h2',
 help:'M22 12a10 10 0 1 1-20 0 10 10 0 1 1 20 0 M9 9a3 3 0 1 1 4 3q-1 .4-1 2 M12 17h.01',
 time:'M22 12a10 10 0 1 1-20 0 10 10 0 1 1 20 0 M12 6v6l4 2',
 choose:'M12 5v14 M5 12h14',arrow:'M6 18 18 6 M7 6h11v11',
 river:'M2 7q2-3 5 0t5 0 5 0 5 0 M2 12q2-3 5 0t5 0 5 0 5 0 M2 17q2-3 5 0t5 0 5 0 5 0',
 air:'M2 8h11a3 3 0 1 0-3-3 M3 12h16a2 2 0 1 0-2-2 M5 16h9a3 3 0 1 1-3 3',
 drop:'M12 2C10 6 5 10 5 14a7 7 0 0 0 14 0C19 10 14 6 12 2z M9 14q0 3 3 3',
 out:'M3 16h18 M3 9h18 M15 3l6 6-6 6',back:'M3 16h18 M3 9h18 M9 10l-6 6 6 6'
};
const icon=k=>'<svg width="18" height="18" aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="'+symbols[k]+'"/></svg>';
const guidance={
 dash:['Übersicht','Welche Werte sind echt?','Die lokalen Werte stammen von angeschlossenen Fühlern. Online-Werte sind getrennt und tragen ihre eigene Quellenzeit.','Wie vergleiche ich zwei Kurven?','Öffne „Kurven wählen“, markiere beide Messwerte und übernimm die Auswahl. Tippe auf einen Namen in der Legende, um die Linie vorübergehend auszublenden. Ein weiterer Tipp holt sie zurück.','Was bedeutet der Strich?','Ein Strich bedeutet, dass ein Wert fehlt. Die Linie bleibt an dieser Stelle unterbrochen. Der Taupunkt ist die Temperatur, bei der die Luft beim Abkühlen gesättigt ist.','Wie sehe ich nur einen Wert?','Tippe auf eine Kachel. „Zurück zur Auswahl“ stellt danach die vorherigen Kurven wieder her. Die Kacheln zeigen immer den letzten Datenstand, auch wenn du im Diagramm ein anderes Datum auswählst.'],
 analysis:['Auswertung','Wie lese ich die Differenz?','Ist minus Soll zeigt die Abweichung in Kelvin. Bei −2 K liegt der gemessene Vorlauf 2 °C unter dem Sollwert. Tippe auf eine Linie, um den Zeitpunkt und beide Werte abzulesen.','Wie ändere ich die Heizkurve?','Unter „Heizkurve und Auslegungspunkt“ kannst du die Temperaturen und die thermische Leistung eingeben. Prüfe den Vorlauf mit dem Schieberegler. „Anwenden“ berechnet Sollwerte neu. Rechts siehst du den geschätzten Heizbedarf des Gebäudes in kW. Für die Bivalenzumschaltung wählst du Gewässer oder Außenluft. Nur eine Luftschwelle lässt sich direkt auf der Außenluftachse markieren. Bei Wasser vergleicht die Vorschau den aktuellen Wert der gewählten Flussmessstelle mit deiner Eingabe. Die Grafik enthält keine gemessene Leistungskennlinie der Wärmepumpe.','Wie funktioniert die Prognose?','Die Oberfläche berechnet die Speichertemperatur stündlich mit dem Standortwetter oder einer festen Außentemperatur. Starttemperatur und Zeitkonstante können eingegeben werden. Die Wiesent-Messung fließt nicht ein.'],
 reports:['Tagesberichte','Wie vergleiche ich Zeiträume?','Wähle ein Datum und ein Zeitfenster und lade den Bericht. Für einen fairen Vergleich verwende an beiden Tagen dieselben Uhrzeiten.','Was bedeutet Abdeckung?','Die Abdeckung zeigt den Anteil verfügbarer Werte. Bei Lücken fehlen Messungen im Mittelwert. Ein Tag mit wenigen Messungen ist nur eingeschränkt mit einem vollständigen Tag vergleichbar.'],
 files:['Messdaten','Welche Datei brauche ich?','Die Tagesdatei enthält Wasser, Außenluft und Feuchte. Die Zusatzdatei enthält die weiteren Fühler. In der Kalibrierdatei stehen Rohwert, Korrektur und korrigierter Wert nebeneinander.','Was passiert beim Austausch?','Der Tauschbericht enthält Zeitpunkt, Kanal und beide Fühleradressen. Die Messreihe bleibt unter derselben Nummer. Der Zeitstempel in der Datei zählt Sekunden seit dem 1. Januar 1970 in UTC.'],
 sensors:['Sensoren','Was ist eine ROM-Adresse?','Sie identifiziert den einzelnen DS18B20. Die Fühlernummer bezeichnet seinen Platz in der Messreihe. Ein neuer Name verändert die Zuordnung nicht.','Wie berechne ich die Korrektur?','Korrektur = Referenzwert minus Rohwert. Zeigt die Referenz 21,0 °C und der Fühler 20,4 °C, trägst du +0,6 K ein. Vergleiche beide am gleichen Ort nach Temperaturausgleich. Prüfe große Abweichungen an einem zweiten Temperaturpunkt.','Wie ersetze ich einen Fühler?','Am bisherigen Kanal wählst du den freien Ersatzfühler und bestätigst. Nummer, Name und Farbe bleiben erhalten. Die Korrektur startet bei 0 K.','Wie ändere ich die Farbe?','Tippe auf einen Farbpunkt oder das Farbfeld für eine eigene Farbe. „Standard“ passt die Farbe an den Hell- oder Dunkelmodus an. Zum Schluss „Sensoren speichern“ wählen.'],
 settings:['Einstellungen','Was wird gespeichert?','Geräteeinstellungen werden dauerhaft gespeichert. Standort, Heizkurve und Design bleiben in diesem Browser erhalten.','Was ist der Unterschied zwischen Messen und Speichern?','Das Messintervall bestimmt, wie oft der Logger abliest. Das Speicherintervall fasst diese Messungen zusammen. Bei 5 Sekunden und 15 Minuten sind das bis zu 180 Messungen je Speicherwert.','Was ist SPI?','SPI verbindet den ESP32 zum Beispiel mit einem externen SD-Kartenmodul. Das integrierte Kartenlesegerät kann SDMMC nutzen. Die Temperaturfühler haben ihren eigenen 1-Wire-Bus.'],
 system:['System','Was bedeutet RTC?','Die Echtzeituhr hält die Gerätezeit auch ohne WLAN. Eine falsche Uhrzeit verschiebt die Messungen im Verlauf.','Was bedeutet RAM-Puffer?','Bei einer gestörten SD-Karte kann das Gerät Messungen vorübergehend im Arbeitsspeicher sammeln. Noch nicht auf die Karte geschriebene Daten gehen bei einem Neustart verloren.','Welche Tests kann ich hier machen?','Die Statusanzeigen für SD-Karte, Uhr und LED zeigen die Ergebnisse des ESP32.']
};
function changeGuide(tab){
 const [title,...items]=guidance[tab]||guidance.dash;
 byId('helpTitle').textContent='Hilfe · '+title;
 const box=byId('helpBody');box.replaceChildren();
 for(let i=0;i<items.length;i+=2){
  const block=document.createElement('details'),head=document.createElement('summary'),p=document.createElement('p');
  head.textContent=items[i];p.textContent=items[i+1];block.open=i===0;block.append(head,p);box.append(block);
 }
 for(const b of document.querySelectorAll('#nav button'))b.setAttribute('aria-current',b.dataset.tab===tab?'page':'false');
}
function fieldGuide(root,title){
 const txt=title.startsWith('Messung')?'Messen legt die Abtastrate fest. Speichern legt fest, über wie viele Minuten der Logger den Mittelwert bildet.':title.startsWith('Frost')?'Die Hysterese bestimmt, um wie viele Grad die Temperatur wieder steigen muss, bevor der Alarm endet.':title.startsWith('MQTT')?'Über MQTT kann der Logger Messwerte an Home Assistant senden.':title.startsWith('Netzwerk')?'Netzwerkänderungen können die Verbindung zum Logger unterbrechen.':title.startsWith('Thermische')?'Die Berechnung setzt einen Wasserspeicher voraus. Für die Flusstemperatur der Wiesent ist sie nicht geeignet.':'';
 if(txt){const p=document.createElement('p');p.className='muted';p.textContent=txt;root.append(p)}
}
function selectRange(n){
 for(const b of document.querySelectorAll('[data-period]'))b.setAttribute('aria-pressed',String(Number(b.dataset.period)===n));
 byId('dateFields').hidden=true;byId('dateButton').setAttribute('aria-expanded','false');
}
function updateDates(){
 const short=d=>d.split('-').reverse().join('.');
 byId('dateButton').innerHTML=icon('reports')+short(byId('from').value)+' – '+short(byId('to').value)+' ⌄';
}
function decorateTile(card,i,label,u,v,color){
 card.style.setProperty('--swatch',color);
 const top=card.querySelector('small'),num=card.querySelector('.value');
 top.insertAdjacentHTML('beforebegin','<span class="tileIcons">'+icon(['river','air','drop','sensors','out','back'][i]||'sensors')+icon('arrow')+'</span>');
 num.textContent=fmt(v,2);
 const unit=document.createElement('span');unit.className='unit';unit.textContent=u;num.append(' ',unit);
 if(!window.lastDayValues?.[i]||!Number.isFinite(v))return;
 const vals=window.lastDayValues[i],lo=Math.min(...vals.filter(Number.isFinite)),hi=Math.max(...vals.filter(Number.isFinite));
 let d='',open=false;
 vals.forEach((v,k)=>{if(!Number.isFinite(v)){open=false;return}
 d+=(open?'L':'M')+k*2+' '+(31-26*(v-lo)/(hi-lo||1)).toFixed(2);open=true});
 if(d)card.insertAdjacentHTML('beforeend','<svg aria-hidden="true" class="spark" viewBox="0 0 192 38" preserveAspectRatio="none"><defs><linearGradient id="wash'+i+'" x2="0" y2="1"><stop stop-color="currentColor" stop-opacity=".2"/><stop offset="1" stop-color="currentColor" stop-opacity="0"/></linearGradient></defs>'+(vals.every(Number.isFinite)?'<path fill="url(#wash'+i+')" d="'+d+'L192 38H0Z"/>':'')+'<path d="'+d+'" stroke="currentColor" stroke-width="1.7" fill="none" vector-effect="non-scaling-stroke" stroke-linejoin="round"/></svg>');
}
for(const b of document.querySelectorAll('#nav button'))b.insertAdjacentHTML('afterbegin',icon(b.dataset.tab));
for(const [id,k] of [['helpOpen','help'],['dataOpen','time'],['moreCharts','choose']])byId(id).insertAdjacentHTML('afterbegin',icon(k));
changeGuide('dash');
byId('helpOpen').onclick=()=>byId('helpDialog').showModal();
byId('dataOpen').onclick=byId('dataFoot').onclick=()=>byId('sourceDialog').showModal();
byId('dateButton').onclick=()=>{const f=byId('dateFields');f.hidden=!f.hidden;byId('dateButton').setAttribute('aria-expanded',String(!f.hidden))};
byId('loadChart').addEventListener('click',()=>selectRange(0));
for(const [key,idx] of Object.entries({reports:1,files:1,sensors:3,settings:1,system:5,analysis:1})){
 const heading=document.querySelector('#'+key+' h2'),note=document.createElement('details');
 note.className='hint';note.innerHTML='<summary>'+guidance[key][idx]+'</summary><p>'+guidance[key][idx+1]+'</p>';
 (key==='analysis'?heading.parentElement:heading).after(note);
}

const configTips={
sdMode:['Anschluss der Speicherkarte','Lass „Automatisch“ gewählt. Der ESP32 probiert zuerst die direkte Kartenverbindung (SDMMC), dann die serielle Verbindung (SPI). Für einen separat verkabelten Leser wählst du „Externer SPI-Leser“.'],
sdProfile:['Kontakte des eingebauten Lesers','„Bekannte Profile prüfen“ sucht die passende Verdrahtung. Wähle nur dann ein festes Profil, wenn du die Platinenversion kennst. Die Zahlen sind die Anschlussnummern am ESP32.'],
sdMHz:['Übertragungstakt in MHz','Bestimmt die Geschwindigkeit der Kartenverbindung. Bei Lesefehlern kannst du 1 MHz testen. SPI nutzt höchstens 4 MHz. Das Speicherintervall bleibt gleich.'],
spiClk:['Taktleitung (CLK)','Nur für einen externen Leser. Trage die Nummer des ESP32-Anschlusses ein, der mit CLK oder SCK verbunden ist. Er gibt den Takt vor.'],
spiMiso:['Daten vom Leser (MISO)','Nur für einen externen Leser. Hier kommt die Anschlussnummer für die Leitung vom Kartenleser zum ESP32 hinein. Am Modul steht oft DO.'],
spiMosi:['Daten zum Leser (MOSI)','Nur für einen externen Leser. Gib den Anschluss an, über den der ESP32 Daten zur Karte sendet. Am Modul steht oft DI.'],
spiCs:['Leser auswählen (CS)','Nur für einen externen Leser. Über diesen Anschluss spricht der ESP32 gezielt den Kartenleser an. Am Modul steht CS oder SS.'],
rgbPin:['Anschluss der Statusleuchte','Beim ESPS3 RE 1.0 ist IO33 vorgesehen. Ändere die Nummer nur, wenn deine Platine die Leuchte an einem anderen Anschluss ansteuert.'],
rgbType:['Modell der Leuchtdiode','SK6812 und WS2812 sind verschiedene LED-Modelle. Wenn der Farbtest unter „System“ funktioniert, behalte die Auswahl bei.'],
rgbOrder:['Reihenfolge der Farben','Blinkt beim Farbtest Grün statt Rot und Rot statt Grün? Wechsle zwischen GRB und RGB und teste erneut.'],
rgbBrightness:['Helligkeit der Statusleuchte','1 ist die niedrigste, 128 die höchste Stufe. Ganz ausschalten kannst du die Leuchte unter „Netzwerk / System“.'],
dhtIn:['Raumfühler an IO15 einschalten','Nur aktivieren, wenn am Anschluss IO15 ein DHT22 für Temperatur und Luftfeuchte angeschlossen ist.'],
inside:['Anzeigename des Raumfühlers','Wähle einen eindeutigen Ort, zum Beispiel „Technikraum“. Der Anschluss bleibt IO15.'],
dhtOut:['Außenfühler an IO16 einschalten','Aktivieren, wenn ein DHT22 an IO16 angeschlossen ist. Ein einfacher Temperaturfühler an IO4 oder IO5 braucht diese Option nicht.'],
outside:['Anzeigename des Außenfühlers','Zum Beispiel „Nordfassade“. So erkennst du später, wo die Werte erfasst wurden.'],
measure:['Fühler ablesen alle … Sekunden','Zulässig sind 2 bis 30 Sekunden. Bei 5 Sekunden liest der Logger jeden Fühler zwölfmal pro Minute aus.'],
interval:['Mittelwert speichern alle … Minuten','Bei 15 Minuten landen vier Mittelwerte pro Stunde auf der Karte. Wähle kürzere Abstände, wenn du schnelle Änderungen im Verlauf sehen möchtest.'],
humidity:['Zusätzlichen Feuchtefühler SHT31 nutzen','Nur einschalten, wenn ein SHT31 angeschlossen ist. Für einen DHT22 verwendest du die Schalter für innen und außen.'],
offH:['Feuchte des SHT31 korrigieren','Gib die Differenz in Prozentpunkten ein. Zeigt der Fühler 58 % und die Referenz 60 %, trägst du 2 ein. Ohne Vergleich bei 0 lassen.'],
volume:['Wasserinhalt des Speichers in m³','1.000 Liter entsprechen 1 m³. Bei unbekanntem Volumen gib 0 ein. Für einen fließenden Bach lässt sich hier kein sinnvoller Speicherinhalt angeben.'],
target:['Gewünschte Wassertemperatur in °C','Auf welche Temperatur soll das Wasser im Speicher erwärmt werden? Dieser Wert dient der Energieberechnung. Den Vorlauf stellst du separat unter „Auswertung“ ein.'],
cop:['Wärme pro Kilowattstunde Strom (COP)','Bei COP 3 liefert die Wärmepumpe aus 1 kWh Strom etwa 3 kWh Wärme. Für einen elektrischen Heizstab trägst du 1 ein.'],
predAlarm:['Frühwarnung bei erwarteter Abkühlung','Warnt, wenn das Modell die kritische Wassertemperatur innerhalb der nächsten 72 Stunden erwartet. Dafür braucht es geeignete Messdaten und eine funktionierende Speicherkarte.'],
airWarn:['Luft · erste Warnung in °C','Bei 2 °C erhältst du bereits vor dem Gefrierpunkt eine Warnung. Der Wert muss mindestens so hoch sein wie die Luftfrostgrenze.'],
airFrost:['Luft · Frostgrenze in °C','Bei 0 °C beginnt die Alarmverzögerung, sobald Fühler 2 auf 0 °C oder darunter fällt.'],
waterWarn:['Wasser · erste Warnung in °C','Höchste der drei Warnstufen für Fühler 1. Bei 4 °C bekommst du frühzeitig einen Hinweis auf die Abkühlung.'],
waterCritical:['Wasser · kritische Temperatur in °C','Mittlere Schwelle, zum Beispiel 2 °C. Auch die Prognose berechnet, wann das Wasser diese Temperatur erreichen könnte.'],
waterFrost:['Wasser · Frostgefahr in °C','Niedrigste Schwelle, zum Beispiel 0,5 °C. Die Warnung zeigt die gemessene Temperatur an und erkennt keine Eisbildung.'],
airHyst:['Luft · Abstand zum Abschalten (K)','Die Hysterese verhindert ständiges Ein- und Ausschalten. Bei 0 °C Frostgrenze und 1 K Abstand endet der Frostalarm erst bei 1 °C.'],
waterHyst:['Wasser · Abstand zum Abschalten (K)','Gilt für jede Wasserwarnung einzeln. Bei 2 °C Warnschwelle und 0,5 K Abstand endet diese Warnung bei 2,5 °C.'],
alarmDelay:['Wartezeit vor dem Alarm in Minuten','Bei 5 Minuten muss der Messwert durchgehend auf oder unter der Grenze bleiben. So lösen kurze Ausreißer keinen Alarm aus. 0 bedeutet sofort.'],
name:['Name des Logger-WLANs','Unter diesem Namen findest du das eigene Funknetz des Loggers auf deinem Handy. Zum Beispiel „ThermoLogger-Muehle“.'],
mode:['Wie soll der Logger erreichbar sein?','„Nur Access Point“ verbindet dein Handy direkt mit dem Logger. Mit „Access Point + Heim-WLAN“ erreichst du ihn zusätzlich über deinen Router. STA ist die frühere Bezeichnung für den Betrieb als WLAN-Teilnehmer.'],
ssid:['Name deines Heim-WLANs (SSID)','Nur für die Verbindung zum Router. Übernimm den Netzwerknamen genau so, wie er auf deinem Handy erscheint.'],
wifiPass:['Passwort deines Heim-WLANs','Damit meldet sich der Logger beim Router an.'],
apPass:['Passwort für das Logger-WLAN','Mindestens 8 Zeichen. Dieses Passwort fragt dein Handy ab, wenn du es direkt mit dem Funknetz des Loggers verbindest.'],
adminPass:['Passwort für die Bedienoberfläche','Mindestens 10 Zeichen. Damit meldest du dich im Browser am Logger an. Es ist unabhängig von den beiden WLAN-Passwörtern.'],
ntp:['Uhr über das Netzwerk stellen (NTP)','Wenn der Logger über den Router einen Zeitserver erreicht, kann er seine Uhr automatisch abgleichen. Ohne Netz kannst du die Uhr unter „System“ stellen.'],
rgb:['Statusleuchte einschalten','Die farbige Leuchte am ESP32 zeigt den Gerätestatus an. Schaltest du sie aus, läuft die Messung weiter.'],
webOta:['Updates über den Browser erlauben','Zum Einspielen neuer Gerätesoftware aktivieren und speichern. Nach dem Update kannst du die Funktion wieder abschalten.'],
mqtt:['Messwerte per MQTT senden','MQTT überträgt Messwerte an einen Nachrichtenserver, zum Beispiel für Home Assistant. Wenn du nur die Logger-Oberfläche nutzt, lass die Option aus.'],
haControl:['Änderungen aus Home Assistant erlauben','Erlaubt über MQTT Änderungen an Messintervall, Speicherintervall und Wasser-Solltemperatur. Zum reinen Auslesen ausgeschaltet lassen.'],
broker:['Adresse des Nachrichtenservers','Der MQTT-Server heißt auch Broker. Trage seinen Netzwerknamen oder seine IP-Adresse ein, zum Beispiel 192.168.1.20. Der Port kommt ins nächste Feld.'],
port:['Anschlussnummer des Servers (Port)','Übernimm den Port aus den Einstellungen deines MQTT-Servers. Häufig ist es 1883.'],
mqttUser:['Benutzername am MQTT-Server','Verwende den Namen des Kontos, das du auf dem Nachrichtenserver für den Logger eingerichtet hast.'],
mqttPass:['Passwort am MQTT-Server','Gehört zum MQTT-Benutzerkonto. Auf dem Gerät bleibt ein vorhandenes Passwort bei leerem Feld erhalten.'],
topic:['Gemeinsamer Nachrichtenpfad (Basistopic)','Unter diesem Namen bündelt der Logger seine Nachrichten. Nutze bei mehreren Loggern unterschiedliche Pfade, zum Beispiel „muehle/keller“ und „muehle/dach“.']
};
function describeSetting(id,labelWrap,input){
 const wrap=document.createElement('div'),tip=document.createElement('p');
 wrap.className='cfgItem';tip.id='tip_'+id;tip.textContent=configTips[id][1];
 input.setAttribute('aria-describedby',tip.id);wrap.append(labelWrap,tip);return wrap;
}


'use strict';document.getElementById('restartDevice').onclick=async()=>{if(!confirm('ThermoLogger jetzt neu starten?'))return;const b=document.getElementById('restartDevice'),p=document.getElementById('restartInfo');b.disabled=true;try{const r=await fetch('/api/restart',{method:'POST',headers:{'X-Thermo':'restart','Content-Type':'application/json'},body:'{}'});if(!r.ok)throw Error(await r.text());p.textContent='Neustart angefordert. Bitte nach kurzer Wartezeit neu verbinden.';await refresh();setTimeout(()=>{b.disabled=false},15000)}catch(e){p.textContent='Neustart nicht bestätigt: '+e.message;b.disabled=false}}; const $=id=>document.getElementById(id);let sensorState={},state={},series=null,forecastSeries=null,reportData=null,settingsLoaded=false,chartRequest=0,lastChartSave=null,lastDay='';const fmt=(x,n=2)=>Number.isFinite(x)?formatters[n].format(x):'—';
const formatters=Array.from({length:6},(_,n)=>new Intl.NumberFormat('de-DE',{minimumFractionDigits:n,maximumFractionDigits:n}));
const localDate=new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',dateStyle:'short',timeStyle:'medium'});
const dateText=t=>t?localDate.format(t*1000):'—';
const dt=new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit',hour:'2-digit',minute:'2-digit',second:'2-digit',timeZoneName:'short'});
const keyDate=new Intl.DateTimeFormat('sv-SE',{timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit'}).format;
const dateFmt=new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',day:'2-digit',month:'2-digit',hour:'2-digit',minute:'2-digit'});
function shift(d,n){let t=new Date(d+'T12:00:00Z');t.setUTCDate(t.getUTCDate()+n);return t.toISOString().slice(0,10)}function msg(t,bad=false){$('message').textContent=t;$('message').className=bad?'bad':'good'}async function api(url,body){let r=await fetch(url,body===undefined?{cache:'no-store'}:{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});if(!r.ok)throw Error(await r.text());return r.json()}function tile(label,v,unit,klass=''){let d=document.createElement('button');d.type='button';d.className='tile';let a=document.createElement('small');a.textContent=label;let b=document.createElement('span');b.className='value '+klass;b.textContent=fmt(v)+' '+unit;d.append(a,b);return d}function table(el,rows){el.replaceChildren();let t=document.createElement('table');for(let [k,v] of rows){let r=t.insertRow();r.insertCell().textContent=k;let cell=r.insertCell();if(v instanceof Node)cell.append(v);else cell.textContent=v}el.append(t)}function wifiIndicator(s){const connected=s.wifiConnected&&Number.isFinite(s.wifiRssi),v=s.wifiRssi;const level=connected?(v>=-55?4:v>=-67?3:v>=-75?2:1):0;const labels=['Nicht verbunden','Schwach','Mäßig','Gut','Sehr gut'];const wrap=document.createElement('span');wrap.style.cssText='display:inline-flex;align-items:center;gap:8px;flex-wrap:wrap';const bars=document.createElement('span');bars.setAttribute('aria-hidden','true');bars.style.cssText='display:inline-flex;align-items:flex-end;gap:3px;height:20px';for(let i=1;i<=4;i++){const b=document.createElement('span');b.style.cssText='display:inline-block;width:5px;border-radius:2px;height:'+ (4+i*4)+'px;background:currentColor;opacity:'+(i<=level?1:0.2);bars.append(b)}wrap.append(bars,document.createTextNode(labels[level]+(connected?' ('+v+' dBm)':'')));return wrap}function currentDay(){return state.day||keyDate(new Date())}function dates(d){for(let id of ['from','to','reportDate','reportFrom','reportTo','exportFrom','exportTo'])if(!$(id).value)$(id).value=d}const orderDefault='ABCDEFGHIJKLMNOPQRSTUVWXY';
let kioskPrefs=null;
async function kioskLoad(){
 try{
  const data=await api('/api/kiosk');
  if(!Array.isArray(data.rows))return;
  kioskPrefs=data;
  const root=$('channelRows');root.replaceChildren();
  $('combinedChannels').checked=data.combined;
  data.rows.forEach((v,i)=>{
   const row=document.createElement('div');row.className='row';row.style.marginBottom='12px';
   row.innerHTML='<label class="field"><span></span><input type="text" maxlength="32"></label><label>Farbe <input type="color"></label><label><input type="checkbox"> Kiosk</label>';
   row.querySelector('span').textContent=(i<2?'Fühler '+(i+1):i<4?'SHT31':i<10?'Fühler '+(i-1):i<14?'DHT22 innen':i<18?'DHT22 außen':'Online')+' · '+v.label+' ('+v.unit+')';
   const [name,color,share]=row.querySelectorAll('input');
   name.placeholder=v.label;name.value=v.name;
   color.value=v.color?rgbHex(v.color-1):lineColor(i);
   color.oninput=()=>{color.dataset.edited='1'};
   share.checked=v.show;root.append(row);
  });
  displayTiles();if(series)redrawCurves();
 }catch(e){$('channelNote').textContent='Freigaben nicht verfügbar'}
}
$('channelPrefs').onsubmit=async e=>{
 e.preventDefault();if(!kioskPrefs)return;
 const rows=Array.from($('channelRows').children,(row,i)=>{
  const [name,color,share]=row.querySelectorAll('input');
  return {name:name.value,color:color.dataset.edited?parseInt(color.value.slice(1),16)+1:kioskPrefs.rows[i].color,show:share.checked};
 });
 try{
  await api('/api/kiosk',{rows,combined:$('combinedChannels').checked});
  await kioskLoad();$('channelNote').textContent='Freigaben gespeichert';
 }catch(e){$('channelNote').textContent=e.message}
};
function metricsFor(c){
 let rows=[[c.waterName||'Fühler 1','°C',c.water,c.waterEnabled!==false],[c.airName||'Fühler 2','°C',c.air,c.airEnabled!==false],['Luftfeuchte','%',c.rh,c.humidityEnabled],['Taupunkt','°C',c.dew,c.humidityEnabled]];
 for(let i=0;i<6;i++)rows.push([c.probes?.[i]||'Fühler '+(i+3),'°C',c.channels?.[i],!!c.probes?.[i]]);
 for(let b=0;b<2;b++)for(let k=0;k<4;k++)rows.push([(b?c.outside:c.inside)+' · '+['Temperatur','Luftfeuchte','Taupunkt','Absolute Feuchte'][k],['°C','%','°C','g/m³'][k],c.channels?.[6+4*b+k],b?c.dhtOut:c.dhtIn]);
 rows.push(['Differenz','K',c.difference,true],['Wärmekapazität','kWh/K',c.heatCapacity,true],['Trend Wasser 6 h','K/h',c.trend6,true],['Trend Wasser 24 h','K/h',c.trend24,true],['Absolute Feuchte','g/m³',c.absHumidity,c.humidityEnabled],['Reifpunkt','°C',c.frostPoint,c.humidityEnabled],['Dampfdruckdifferenz','hPa',c.vaporDeficit,c.humidityEnabled]);
 if(kioskPrefs)for(let i=0;i<18;i++)if(kioskPrefs.rows[i]?.name)rows[i][0]=kioskPrefs.rows[i].name;
 return rows;
}
function ordered(c){return [...(c.displayOrder||orderDefault)].map(x=>orderDefault.indexOf(x))}
function displayTiles(){
 let rows=metricsFor(state),root=$('tiles'),focused=document.activeElement?.dataset?.tile;
 root.replaceChildren();const groups={};
 for(let i of ordered(state)){
  let [label,u,v,on]=rows[i];
  if(on&&((state.dashboard??33554431)&1<<i)){
   const card=tile(label,v,u,i===0?'water':i===1?'air':'');
   decorateTile(card,i,label,u,v,lineColor(i));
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
   if(kioskPrefs?.combined&&i>=10&&i<18){
    const b=i<14?0:1;
    if(!groups[b]){groups[b]=document.createElement('div');groups[b].className='grid';groups[b].style.cssText='grid-column:1/-1;border-left:3px solid var(--accent);padding-left:10px';root.append(groups[b])}
    groups[b].append(card);
   }else root.append(card);if(String(i)===focused)card.focus({preventScroll:true});
  }
 }
}
$('backupConfig').onclick=async()=>{try{const data=await api('/api/config');const url=URL.createObjectURL(new Blob([JSON.stringify(data,null,2)],{type:'application/json'}));const a=document.createElement('a');a.href=url;a.download='thermologger-config.json';a.click();setTimeout(()=>URL.revokeObjectURL(url),1000);$('backupInfo').textContent='Sicherung erstellt (ohne Passwörter).'}catch(e){$('backupInfo').textContent=e.message}};
$('restoreConfig').onclick=async()=>{const b=$('restoreConfig'),f=$('restoreConfigFile').files[0];if(!f||f.size>8192){$('backupInfo').textContent='Bitte eine JSON-Datei bis 8 KiB auswählen.';return}try{const data=JSON.parse(await f.text());if(!data||Array.isArray(data)||typeof data!=='object'||typeof data.name!=='string'||!Array.isArray(data.extraSensors))throw Error('Keine gültige ThermoLogger-Konfiguration');for(const key of ['apPass','adminPass','wifiPass','mqttPass','ssid','mode'])delete data[key];if(!confirm('Gespeicherte Einstellungen überschreiben? Ein Neustart kann erforderlich sein.'))return;b.disabled=true;const result=await api('/api/config',data);$('backupInfo').textContent=result.restart?'Import gespeichert; Gerät startet neu.':'Import gespeichert.';settingsLoaded=false;if(!result.restart){await refresh();await loadSettings();await chart()}}catch(e){$('backupInfo').textContent='Import fehlgeschlagen: '+e.message}finally{b.disabled=false}};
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
 if(i<18&&kioskPrefs?.rows[i]?.color)return rgbHex(kioskPrefs.rows[i].color-1);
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

let selectedCurves=null,solo=null,soloHidden=false,hiddenCurves=new Set(),curveJob=0,curvesLoaded=false,curveSaveQueue=Promise.resolve();const curveStoreKey='thermologger.curves.v1';try{const saved=JSON.parse(localStorage.getItem(curveStoreKey)||'null');if(Array.isArray(saved?.selected))selectedCurves=new Set(saved.selected.filter(i=>Number.isInteger(i)&&i>=0&&i<25));if(Array.isArray(saved?.hidden))hiddenCurves=new Set(saved.hidden.filter(i=>Number.isInteger(i)&&i>=0&&i<25));}catch(e){}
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
 tip.textContent=series.swapError?'Tauschprotokoll nicht verfügbar.':'Tippe auf die Kurve für Werte zum gewählten Zeitpunkt. Die Legende zeigt den letzten Datenstand.';
 const swaps=(series.swaps||[]).filter(s=>s.room?active.some(i=>i>=(s.number===9?10:14)&&i<=(s.number===9?13:17)):active.includes(s.number<=2?s.number-1:s.number+1));
 for(const swap of swaps){
  const note=document.createElement('small');
  note.textContent=dateText(swap.time)+' · '+(swap.room?'DHT22 (IO'+(swap.number===9?15:16)+')':'Fühler '+swap.number)+' ersetzt · '+swap.from+' → '+swap.to;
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
  b.style.setProperty('--swatch',lineColor(i));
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
 note.textContent=ids.length?'':'Über „Kurven wählen“ Messwerte auswählen.';
 if(!s.extra)s.extra={};
 if(ids.includes(2)&&!s.extra[2])s.extra[2]=s.points.map(r=>r[3]);
 const missing=ids.filter(i=>i>=2&&!s.extra?.[i]);
 if(!missing.length){redrawCurves();return}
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
let otaActive=false,otaSending=false,otaAbort=null,otaPrevious='';
function otaView(r){
 otaActive=!!r.paused;otaPrevious=r.rollbackVersion||'';
 $('otaMode').textContent=otaActive?'Update-Modus beenden':'Update-Modus aktivieren';
 window.modeUntil=Date.now()+1000*(r.remaining??120);window.modeVia=r.via||'Schnittstelle nicht eindeutig';
 const progress=$('otaProgress');progress.hidden=!r.uploading&&!otaSending;
 if(r.uploading&&r.total>0)progress.value=100*r.received/r.total;
 if(r.uploading&&!otaSending)$('otaInfo').textContent='Übertragung: '+(r.received||0)+' / '+r.total+' Bytes';
 showMode();
 $('rollbackBox').hidden=!otaPrevious||!r.safeWebOtaReady||otaActive;
 $('rollbackTarget').textContent='Zielversion '+otaPrevious+' · Konfigurationssicherung: '+(r.snapshotComplete?'vollständig':'nicht bestätigt')+(r.snapshotTime?' · '+dateText(r.snapshotTime):'')+'. Die Messhistorie bleibt erhalten.';
 $('otaHistory').replaceChildren(...(r.history||[]).map(line=>{
  const p=document.createElement('p');p.textContent=line.replace(/ · ([0-9]{10}) · /,(_,n)=>' · '+new Date(+n*1000).toLocaleString('de-DE')+' · ');return p
 }));
}
$('otaMode').onclick=async()=>{
 if(otaSending){otaAbort?.abort();return}
 try{
  await api('/api/ota/mode',{enable:!otaActive});
  nextReadiness=0;await refreshReadiness()
 }catch(e){$('otaInfo').textContent=e.message}
};
$('rollbackGo').onclick=async()=>{
 const password=$('rollbackPass').value;$('rollbackPass').value='';
 if(!password||!confirm('Gesicherte Einstellungen einschließlich der damaligen Zugangsdaten und Firmware '+otaPrevious+' wiederherstellen? Halte die damaligen WLAN-/Admin-Zugangsdaten bereit.'))return;
 try{await api('/api/ota/rollback',{password,version:otaPrevious});$('otaInfo').textContent='Rückfall angefordert. Nach dem Neustart neu verbinden.'}
 catch(e){$('otaInfo').textContent=e.message}
};
$('install').onclick=async()=>{
 const file=$('image').files[0],sha=$('checksum').value.trim(),out=$('otaInfo');
 if(!file||!file.name.endsWith('.bin')||!/^[a-f0-9]{64}$/i.test(sha)){out.textContent='App-BIN und 64-stelligen SHA-256-Wert angeben.';return}
 $('install').disabled=true;
 try{
  let before=await api('/api/ota/readiness');
  if(!before.paused)throw Error('Zuerst Update-Modus aktivieren.');
  if(before.pending)throw Error('24-Stunden-Prüfung läuft. Die Rückfallversion bleibt geschützt.');if(!before.safeWebOtaReady)throw Error(before.knownLoader?'Web-Update aktivieren, internen Speicher und Messbetrieb prüfen.':'USB-Installation mit passendem Bootloader erforderlich.');
  if(!confirm('Firmware installieren? Diesen Tab bis zur Bestätigung geöffnet lassen.'))return;
  out.textContent='Übertrage und prüfe Firmware …';
  otaSending=true;otaAbort=new AbortController();$('otaMode').textContent='Übertragung abbrechen';
  const progress=$('otaProgress');progress.hidden=false;progress.value=0;
  async function send(path,body){
   if(otaAbort.signal.aborted)throw Error('Übertragung abgebrochen');
   const res=await fetch('/api/ota/'+path,{signal:otaAbort.signal,method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});
   if(!res.ok)throw Error(await res.text());return res.json()
  }
  const transfer=await send('begin',{size:file.size,sha256:sha});
  let offset=0,chunkSize=Math.min(4096,Math.max(1,transfer.chunkSize||4096));
  while(offset<file.size){
   const bytes=new Uint8Array(await file.slice(offset,offset+chunkSize).arrayBuffer());
   const reply=await send('chunk',{id:transfer.id,offset,data:btoa(String.fromCharCode(...bytes))});
   if(reply.received!==offset+bytes.length)throw Error('Unvollständige Übertragungsbestätigung.');
   offset=reply.received;progress.value=100*offset/file.size;
   out.textContent='Übertragung '+Math.floor(progress.value)+' % · '+offset.toLocaleString('de-DE')+' / '+file.size.toLocaleString('de-DE')+' Bytes';
  }
  $('otaMode').disabled=true;out.textContent='Integritätsprüfung und Installation …';
  let target=await send('finish',{id:transfer.id});otaSending=false;otaAbort=null;
  out.textContent='Neustart und Selbsttest. Tab geöffnet lassen und ggf. WLAN neu verbinden.';
  let end=Date.now()+150000;
  while(Date.now()<end){
   await new Promise(resolve=>setTimeout(resolve,3000));
   let data;
   try{let r=await fetch('/api/ota/confirm',{method:'POST',headers:{'X-Thermo':'confirm'},body:'{}',signal:AbortSignal.timeout(4500)});if(!r.ok)continue;data=await r.json()}catch{continue}
   if(data.boot===before.boot)continue;if(data.pending){out.textContent='Firmware '+data.firmware+' gestartet. 24-Stunden-Prüfung läuft. Seite neu laden.';return;}
   out.textContent=(data.slot===target.slot?'Update bestätigt. ':'Rückkehr zur vorherigen Version. ')+'Firmware '+data.firmware+' · Seite neu laden.';return;
  }
  throw Error('Keine Bestätigung erhalten. WLAN und aktive Version prüfen.');
 }catch(e){
  out.textContent=e.message;
  if(otaSending)try{await api('/api/ota/mode',{enable:false})}catch{}
 }finally{otaSending=false;otaAbort=null;nextReadiness=0;$('install').disabled=false;$('otaMode').disabled=false;refreshReadiness()}
};

let refreshing=false;
let nextReadiness=0;
async function refreshReadiness(){
 if(!$('trialInfo')||Date.now()<nextReadiness)return;
 nextReadiness=Date.now()+(otaActive?2000:60000);
 try{
 const r=await api('/api/ota/readiness');
 if(!otaSending)otaView(r);
 const minutes=Math.ceil(r.secondsLeft/60);
 $('trialInfo').textContent='Firmware '+r.firmware+' · '+(r.pending?'Prüfung läuft, noch '+Math.floor(minutes/60)+' h '+minutes%60+' min':'Kein Update in Prüfung')+' · Rückfall '+(r.fallback?'verfügbar':'nicht bestätigt');
 $('lanIP').textContent=r.lan?'http://'+r.lan:'kein Haus-WLAN verbunden';
 }catch{$('trialInfo').textContent='Update-Status derzeit nicht verfügbar';}
}
async function refresh(){if(refreshing)return;refreshing=true;try{const oldColors=state.probeColors;state=await api('/api/status');$('annualWarning').hidden=!(state.sdTotalBytes>0&&state.sdFreeBytes<=state.sdTotalBytes/4);panelStatus();onlineSummary();refreshReadiness();if(JSON.stringify(oldColors)!==JSON.stringify(state.probeColors)&&series){renderLegend();redrawCurves()}if(!curvesLoaded){if(!kioskPrefs)kioskLoad();try{await loadSavedCurves()}catch(e){$('curveNote').textContent='Kurvenauswahl vom Gerät nicht verfügbar: '+e.message}}$('footerVersion').textContent=state.version||'unbekannt';$('device').textContent=state.name;$('connection').textContent=(state.sd?'SD bereit':'SD gestört')+' · '+(state.epoch?dateText(state.epoch):'Uhr ungültig');$('connection').className=state.sd&&state.epoch?'good':'bad';dates(currentDay());displayTiles();updateLegend();$('dataOpen').textContent=dateText(state.epoch);try{await refreshSensors()}catch(e){sensorState={};$('sensorOverview').textContent='Sensorstatus nicht erreichbar'}try{await refreshRTC()}catch(e){$('rtcBadge').textContent='RTC-Status nicht erreichbar'}let notes=[];if(!state.sd)notes.push('SD nicht verfügbar; RAM-Puffer '+state.pending);if(!state.epoch)notes.push('Uhrzeit einstellen');if((state.waterEnabled!==false&&!Number.isFinite(state.water))||(state.airEnabled!==false&&!Number.isFinite(state.air)))notes.push('Aktivierten Temperatursensor prüfen');if(state.humidityEnabled&&!state.sht)notes.push('SHT31 nicht verfügbar');let names=['Luft Vorwarnung','Luft Frost','Wasser Vorwarnung','Wasser kritisch','Wasser Frostgefahr'];(state.alarms||[]).forEach((a,i)=>{if(a)notes.push(names[i])});if(state.forecastAlarm)notes.push('Prognose: kritischer Wassergrenzwert in ≤72 h');$('alarms').hidden=!notes.length;$('alarms').textContent=notes.join(' · ');table($('diagnostics'),[['Firmware',state.version],['Uhrzeit',dateText(state.epoch)],['Zeitquelle',state.source],['RTC erkannt',state.rtc?'Ja':'Nein'],['Letzte Speicherung',dateText(state.lastSaved)],['RAM-Puffer / verworfen seit Start',state.pending+' / '+state.lost],['Starts',state.boots],['Betriebszeit',fmt(state.uptime/3600,1)+' h'],['Freier Heap',state.heap+' Bytes'],['Flash / PSRAM',fmt(state.flash/1048576,0)+' / '+fmt(state.psram/1048576,0)+' MB'],['AP-IP',state.apIP],['WLAN-IP',state.staIP],['WLAN-Kanal (Funkmodul)',state.wifiChannel>0?state.wifiChannel:'Nicht verfügbar'],['WLAN-Signal',wifiIndicator(state)],['SD frei / gesamt',Number.isFinite(state.sdFreeBytes)&&Number.isFinite(state.sdTotalBytes)?fmt(state.sdFreeBytes/1073741824,2)+' / '+fmt(state.sdTotalBytes/1073741824,2)+' GiB':'Nicht verfügbar'],['Messwerte aktuell',state.fresh?'Ja':'Nein'],['Temperaturfühler',Array.isArray(sensorState.channels)?sensorState.channels.filter(x=>x.enabled).map(x=>x.name+': '+(x.online?'OK':(x.error||'Fehler'))).join(' · ')||'Keine aktiviert':'Nicht verfügbar'],['MQTT',state.mqtt?'Verbunden':'Nicht verbunden']]);if(!lastDay&&state.epoch&&state.sd){lastDay=state.day;setPeriod(7)}if(!$('analysis').hidden)window.redrawHeat?.();}catch(e){updateLegend(false);$('connection').textContent='Verbindung unterbrochen';$('connection').className='bad'}finally{refreshing=false}}
// Only drawing uses the reduced series. Keep extrema in time order and
// separate contiguous runs so an outage never becomes a connecting line.
function dashboardTrace(rows,col,from,to,width){
 const bins=Math.floor(width/2);
 if(bins<1||rows.length<=bins*2||to<=from)return rows;
 const trace=[],scale=bins/(to-from);
 let k=0;
 while(k<rows.length){
  if(!Number.isFinite(rows[k][col])){
   trace.push(rows[k++]);
   while(k<rows.length&&!Number.isFinite(rows[k][col]))k++;
   continue;
  }
  const start=k,bin=Math.floor((rows[k][0]-from)*scale);
  let min=k,max=k;
  while(++k<rows.length&&Number.isFinite(rows[k][col])&&Math.floor((rows[k][0]-from)*scale)===bin){
   if(rows[k][col]<rows[min][col])min=k;
   if(rows[k][col]>rows[max][col])max=k;
  }
  if((start===0||!Number.isFinite(rows[start-1][col]))&&start!==min&&start!==max)trace.push(rows[start]);
  trace.push(rows[Math.min(min,max)]);
  if(max!==min)trace.push(rows[Math.max(min,max)]);
  if((k===rows.length||!Number.isFinite(rows[k][col]))&&k-1!==max&&k-1!==min)trace.push(rows[k-1]);
 }
 return trace;
}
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
  if(canvas.id==='chart')$('axisInfo').textContent=names.join(' · ');
 }
 const w=canvas.clientWidth,h=canvas.clientHeight,ratio=Math.min(devicePixelRatio||1,canvas.id==="chart"?1.5:Infinity);
 if(w<10)return;
 const width=Math.floor(w*ratio),height=Math.floor(h*ratio);
 if(canvas.width!==width)canvas.width=width;
 if(canvas.height!==height)canvas.height=height;
 ctx.setTransform(ratio,0,0,ratio,0,0);
 ctx.clearRect(0,0,w,h);ctx.setLineDash([]);ctx.lineWidth=1;ctx.textAlign='left';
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

 ctx.font='11px system-ui';
 for(let i=0;i<=ticks;i++){
  const t=data.from+(data.to-data.from)*i/ticks;
  ctx.textAlign=i===0?'left':i===ticks?'right':'center';
  ctx.fillText(forecast?Math.round(t)+' h':dateFmt.format(new Date(t*1000)),xx(t),h-8);
 }
 ctx.textAlign='left';ctx.lineWidth=2.2;
 let hasData=false;
 lines.forEach((line,i)=>{
  const a=axes.find(axis=>axis.unit===line.unit);
  ctx.strokeStyle=ctx.fillStyle=line.color;ctx.beginPath();
  const trace=canvas.id==='chart'?dashboardTrace(p,i+1,data.from,data.to,x1-x0):p;
  let open=false;
  for(let k=0;k<trace.length;k++){
   const v=trace[k][i+1];
   if(!Number.isFinite(v)){open=false;continue}
   const x=xx(trace[k][0]),y=y1-(v-a.lo)/(a.hi-a.lo)*(y1-y0);
   if(open)ctx.lineTo(x,y);
   else{ctx.moveTo(x,y);if(!Number.isFinite(trace[k+1]?.[i+1]))ctx.fillRect(x-2,y-2,4,4)}
   open=hasData=true;
  }
  ctx.stroke();
 });
 if(!hasData){ctx.fillStyle=muted;ctx.fillText('Keine Messdaten im Zeitraum',x0+5,y0+22);return}
 if(forecast)return;
 ctx.lineWidth=1;ctx.setLineDash([4,4]);
 for(const swap of data.swaps){
  const x=xx(swap.time);
  ctx.strokeStyle=ctx.fillStyle=lineColor(swap.room?(swap.number===9?10:14):swap.number<=2?swap.number-1:swap.number+1);
  ctx.beginPath();ctx.moveTo(x,y0);ctx.lineTo(x,y1);ctx.stroke();
  ctx.fillText('↻ '+(swap.room?'DHT':swap.number),Math.min(x,x1-42),14);
 }
 canvas.onpointerdown=canvas.onpointermove=e=>{
  if(e.offsetX<x0||e.offsetX>x1)return;
  const r=p[Math.min(p.length-1,Math.floor((e.offsetX-x0)/(x1-x0)*(data.to-data.from)/data.step))];
  if(r)data.tip.textContent=[dateText(r[0]),...lines.map((l,i)=>l.label+' '+fmt(r[i+1])+' '+l.unit)].join(' · ');
 };
}
async function loadReplacements(data){
 data.swapError=false;data.swaps=[];
 try{
  const res=await fetch('/api/download?date=replacements',{cache:'no-store'});
  if(res.status===404)return;
  if(!res.ok)throw Error();
  data.swaps=(await res.text()).split('\n').slice(1).map(line=>{
   const [time,,number,from,to]=line.trim().split(';');
   return {time:Number(time),number:Number(number),room:Number(number)===9||Number(number)===10,from,to};
  }).filter(x=>(x.room||x.to?.length===16)&&x.time>=data.from&&x.time<=data.to);
 }catch(e){data.swapError=true}
}
async function chart(){
 if(otaActive)return;
 updateDates();
 const request=++chartRequest;
 const params=new URLSearchParams(Object.fromEntries(['from','to','fromTime','toTime'].map(key=>[key,$(key).value])));
 try{
  const saved=state.lastSaved;
  const next=await api('/api/history?'+params);
  if(request!==chartRequest)return;
  await loadReplacements(next);
  if(request!==chartRequest)return;
  series=next;lastChartSave=saved;
  await loadCurves();
  if(request===chartRequest)msg('');
 }catch(e){if(request===chartRequest)msg(e.message,true)}
}
function setPeriod(n){selectRange(n);$('fromTime').value='00:00';$('toTime').value='';$('to').value=currentDay();$('from').value=shift(currentDay(),1-n);chart()}
function predict(){window.renderHeat?.();window.coolingForecast?.()}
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
]],['DHT22 · Pinbelegung vor Aktivierung prüfen',[['dhtIn','Innen an IO15','check'],['inside','Name innen','text'],['dhtOut','Außen an IO16','check'],['outside','Name außen','text']]],['Messung',[['measure','Messintervall (s)','number',2,30],['interval','Speicherintervall (min)','select',[1,5,10,15,30,60]],['humidity','SHT31 optional aktivieren','check'],['offH','Offset Feuchte (% rF)','number',-15,15,.1]]],['Thermische Analyse',[['volume','Wasservolumen (m³; 0 = unbekannt)','number',0,100000,.01],['target','Solltemperatur (°C)','number',0,50,.1],['cop','COP (1 = Direktheizung)','number',1,10,.1],['predAlarm','Prognosewarnung aktiv','check']]],['Frostalarm',[['airWarn','Luft Vorwarnung (°C)','number',-30,30,.1],['airFrost','Luft Frost (°C)','number',-30,30,.1],['waterWarn','Wasser Vorwarnung (°C)','number',0,50,.1],['waterCritical','Wasser kritisch (°C)','number',0,50,.1],['waterFrost','Wasser Frostgefahr (°C)','number',0,50,.1],['airHyst','Luft Hysterese (K)','number',.1,10,.1],['waterHyst','Wasser Hysterese (K)','number',.1,10,.1],['alarmDelay','Verzögerung (min)','number',0,60]]],['Netzwerk / System',[['name','Gerätename / AP-SSID','text'],['mode','WLAN-Modus','select',[['ap','Nur Access Point'],['both','Access Point + Heim-WLAN'],['sta','AP + Heim-WLAN (bisher STA)']]],['ssid','WLAN SSID','text'],['wifiPass','WLAN Passwort','password'],['apPass','AP Passwort (min. 8)','password'],['adminPass','Web Passwort (min. 10)','password'],['ntp','NTP bei Clientbetrieb','check'],['rgb','RGB-Status-LED','check'],['webOta','Web-Update aktivieren','check']]],['MQTT (optional, lokal)',[['mqtt','MQTT aktivieren','check'],['haControl','Einstellungen über MQTT freigeben','check'],['broker','Broker Host / IP','text'],['port','Broker Port','number',1,65535],['mqttUser','MQTT Benutzer','text'],['mqttPass','MQTT Passwort','password'],['topic','MQTT Basistopic','text']]]];const settingPanels={
 wifi:'WLAN und Netzwerk',sensors:'Sensoren und Kalibrierung',online:'Online-Datenquellen',
 heat:'Heizungsparameter',time:'Zeit und Standort',sd:'Datenspeicherung und SD-Karte',
 security:'Benutzerverwaltung und Sicherheit',update:'Firmware und Updates',system:'System und Live-Diagnose'
};
function openPanel(key){
 const d=$('panel_'+key);
 d.open=true;d.scrollIntoView({block:'start'});
}
function initPanels(){
 const root=$('fields');
 for(const [key,title] of Object.entries(settingPanels)){
  const section=document.createElement('details');
  section.id='panel_'+key;section.className='settingPanel';
  section.innerHTML='<summary>'+title+'<small id="summary_'+key+'"></small></summary><div id="grid_'+key+'"></div>';
  root.append(section);
 }
 for(const [key,id] of Object.entries({online:'onlineSettings',update:'install',sensors:'manageSensors',system:'restartDevice',security:'backupConfig'})){
  $('panel_'+key).append($(id).closest('article'));
 }
 $('panel_sensors').append($('configForm'));
 for(const [key,target,label] of [['time','system','Uhrzeit und RTC prüfen'],['time','online','Wetterstandort wählen'],['heat','analysis','Heizkurve einstellen'],['system','system','Live-Diagnose öffnen'],['sd','system','SD-Karte prüfen']]){
  const button=document.createElement('button');button.type='button';button.textContent=label;
  button.onclick=()=>{if(target==='online')openPanel('online');else{
   showTab(target);$(key==='sd'?'sdTest':key==='time'?'syncTime':key==='heat'?'curveForm':'tlInfo').closest('article')?.scrollIntoView();
  }};
  $('panel_'+key).append(button);
 }
 $('settings').addEventListener('invalid',e=>{
  const d=e.target.closest('.settingPanel');if(d)d.open=true;
 },true);
}
initPanels();
function panelStatus(){
 $('summary_wifi').textContent=state.wifiConnected?'Verbunden':'Getrennt';
 $('summary_sd').textContent=state.sd?'SD bereit':'SD nicht verfügbar';
 $('summary_update').textContent=state.version||'';
}
let wifiTimer,wifiBusy=false;
function setupWifi(data){
 clearTimeout(wifiTimer);
 const pass=$('cfg_wifiPass'),ssid=$('cfg_ssid'),mode=$('cfg_mode'),panel=$('panel_wifi');
 const row=document.createElement('div');
 row.className='wifiActions';
 row.innerHTML='<button type="button" class="primary" id="checkWifi">Verbindung prüfen</button><span id="wifiResult" role="status"></span><small id="wifiVerified"></small>';
 pass.closest('.formgrid').after(row);
 const scan=document.createElement('div');
 scan.innerHTML='<small>Der ThermoLogger unterstützt ausschließlich 2,4-GHz-WLAN. Ohne kompatibles WLAN mit Internetzugang sind keine Online-Daten verfügbar. Die lokale Messwerterfassung läuft weiter.</small><p><button type="button">WLAN suchen · max. 10 s</button></p><div role="status"></div>';
 row.after(scan);
 const launch=scan.querySelector('button'),list=scan.lastElementChild;
 launch.onclick=async()=>{
  launch.disabled=true;list.replaceChildren();
  try{
   await api('/api/wifi/scan',{});
   for(let i=0;i<12;i++){
    list.textContent='WLAN-Suche … '+Math.max(0,10-i)+' s';
    await new Promise(resolve=>setTimeout(resolve,1000));
    if(!scan.isConnected)return;
    const data=await api('/api/wifi/scan');
    if(data.busy)continue;
    if(data.failed)throw Error('Suche abgebrochen. Bitte erneut versuchen.');
    list.textContent=data.nets?.length?'':'Keine Netze gefunden. SSID manuell eingeben.';
    for(const net of data.nets||[]){
     const b=document.createElement('button');b.type='button';b.disabled=!net.ssid;
     b.style.cssText='display:block;width:100%;white-space:normal;overflow-wrap:anywhere;margin-bottom:8px';
     b.append(document.createTextNode((net.ssid||'Verborgen')+' · '+(net.linked?'Verbunden':'Verfügbar')+' · '),wifiIndicator({wifiConnected:true,wifiRssi:net.db}),document.createTextNode(' · '+net.security+' · Kanal '+net.ch+' · 2,4 GHz'));
     b.onclick=()=>{if(wifiBusy)return;ssid.value=net.ssid;pass.value='';if(net.ssid!==data.ssid)applyIP({ipMode:'dhcp'});ssid.dispatchEvent(new Event('input',{bubbles:true}));pass.focus()};
     list.append(b)
    }
    return
   }
   throw Error('Zeitlimit der WLAN-Suche erreicht.')
  }catch(e){list.textContent=e.message}finally{launch.disabled=false}
 };
 const network=document.createElement('details');
 network.innerHTML='<summary>IP-Konfiguration</summary><p class="muted">DHCP bezieht eine IP-Adresse automatisch. Der Geräte-Access-Point nutzt weiterhin 192.168.4.1. Ein überlappendes Netz wird abgelehnt.</p><label>IP-Bezug<select id="wifiIpMode"><option value="dhcp">Automatisch (DHCP)</option><option value="static">Statische IP-Adresse</option></select></label><div id="wifiStatic" class="formgrid"></div><p id="wifiActual" role="status"></p>';
 scan.after(network);
 const ipKeys=['ip','gateway','mask','dns1','dns2'],ipLabels=['IP-Adresse','Gateway','Subnetzmaske','Primärer DNS','Sekundärer DNS (optional)'];
 for(let i=0;i<ipKeys.length;i++){
  const label=document.createElement('label'),input=document.createElement('input');label.className='field';
  label.textContent=ipLabels[i];input.id='wifi_'+ipKeys[i];input.inputMode='decimal';input.maxLength=15;input.autocomplete='off';input.spellcheck=false;label.append(input);$('wifiStatic').append(label)
 }
 const ipMode=$('wifiIpMode'),readIP=()=>Object.fromEntries([['ipMode',ipMode.value],...ipKeys.map(k=>[k,$('wifi_'+k).value])]);
 function applyIP(w){ipMode.value=w.ipMode||'dhcp';for(const k of ipKeys)$('wifi_'+k).value=w[k]||'';$('wifiStatic').hidden=ipMode.value!=='static'}
 applyIP(data);
 const assistant=document.createElement('details');
 assistant.innerHTML='<summary>WLAN-Verbindungsassistent</summary><p class="muted">Prüft die vorhandene Verbindung schrittweise, ohne die gespeicherten Zugangsdaten zu ändern. Nicht prüfbare Schritte bleiben grau.</p><button id="diagnoseWifi" type="button">Verbindung diagnostizieren</button><p id="wifiDiagStatus" role="status"></p><div id="wifiDiagSteps"></div>';
 network.after(assistant);
 const diagButton=$('diagnoseWifi');
 function renderDiag(d){
  $('wifiDiagSteps').replaceChildren(...(d.steps||[]).map(step=>{
   const div=document.createElement('div'),heading=document.createElement('strong'),result=document.createElement('p'),help=document.createElement('small');
   const style={ok:['✓','good'],warn:['!','air'],error:['✕','bad'],pending:['○','muted'],running:['◌','muted'],unknown:['–','muted']}[step.status]||['–','muted'];
   div.style.cssText='padding:8px 0;border-bottom:1px solid var(--border,#8884);overflow-wrap:anywhere';
   heading.textContent=style[0]+' '+step.label;heading.className=style[1];result.textContent=step.result||({pending:'Ausstehend',running:'Prüfung läuft',unknown:'Nicht prüfbar'}[step.status]||'');help.textContent=step.help||'';div.append(heading,result,help);return div
  }));
  $('wifiDiagStatus').textContent=d.state==='running'?'Prüfung läuft …':d.state==='complete'?'Prüfung beendet':'Noch nicht geprüft'
 }
 diagButton.onclick=async()=>{
  diagButton.disabled=true;
  try{
   await api('/api/wifi/diagnose',{});
   for(let i=0;i<65&&assistant.isConnected;i++){
    const d=await api('/api/wifi/diagnose');renderDiag(d);if(d.state!=='running')return;
    await new Promise(resolve=>setTimeout(resolve,1000))
   }
   $('wifiDiagStatus').textContent='Status derzeit nicht verfügbar. Diagnose am Gerät kann noch laufen.'
  }catch(e){$('wifiDiagStatus').textContent=e.message}finally{diagButton.disabled=false}
 };
 assistant.ontoggle=()=>{if(assistant.open&&!diagButton.disabled)api('/api/wifi/diagnose').then(renderDiag).catch(()=>{})};
 const show=document.createElement('button');
 show.type='button';show.className='showWifi';show.title='Passwort anzeigen';show.setAttribute('aria-label',show.title);
 show.innerHTML='<svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true"><path d="M2 12Q12 -3 22 12Q12 27 2 12Z"/><circle cx="12" cy="12" r="3"/></svg>';
 pass.closest('.cfgItem').append(show);
 pass.autocomplete='new-password';pass.spellcheck=ssid.spellcheck=false;
 for(const i of [ssid,pass]){i.setAttribute('autocapitalize','none');i.setAttribute('autocorrect','off')}
 function reveal(on){pass.type=on?'text':'password';show.title=on?'Passwort ausblenden':'Passwort anzeigen';show.setAttribute('aria-label',show.title);show.setAttribute('aria-pressed',String(on))}
 reveal(false);show.onclick=()=>reveal(pass.type==='password');
 panel.ontoggle=()=>{if(!panel.open)reveal(false)};
 const check=$('checkWifi'),result=$('wifiResult'),previous=$('wifiVerified');
 let checking=false,misses=0;
 function busy(on){
  wifiBusy=on;check.disabled=ssid.disabled=mode.disabled=pass.disabled=show.disabled=ipMode.disabled=on;for(const k of ipKeys)$('wifi_'+k).disabled=on;
  check.textContent=on?'Prüfung läuft …':'Verbindung prüfen';check.setAttribute('aria-busy',String(on));
 }
 function note(text,style=''){result.textContent=text;result.className=style}
 function dirty(){
  ssid.dataset.changed=ssid.value!==data.ssid||(mode.value!=='ap'&&mode.value!==data.mode)||Object.entries(readIP()).some(([k,v])=>v!==(data[k]||(k==='ipMode'?'dhcp':'')))?'1':'0';
  note('Zum Übernehmen Verbindung prüfen.');
  previous.hidden=true;
  pass.placeholder=ssid.value===data.ssid&&pass.dataset.saved==='1'?'********':'';
 }
 for(const i of [ssid,pass,mode,...ipKeys.map(k=>$('wifi_'+k))])i.oninput=dirty;ipMode.onchange=()=>{$('wifiStatic').hidden=ipMode.value!=='static';dirty()};
 async function poll(){
  try{
   const timeout=new AbortController(),timer=setTimeout(()=>timeout.abort(),5000);
   let w;
   try{
    const reply=await fetch('/api/wifi',{cache:'no-store',signal:timeout.signal});
    if(!reply.ok)throw Error('WLAN-Status nicht verfügbar');
    w=await reply.json();
   }finally{clearTimeout(timer)}
   if(!pass.isConnected)return;
   misses=0;
   $('summary_wifi').textContent=w.connected?'Verbunden':'Getrennt';$('wifiActual').textContent='Aktuell: '+(w.connected?'verbunden':'getrennt')+(w.staIP?' · IP '+w.staIP:'')+(w.staGateway?' · Gateway '+w.staGateway:'');
   if(w.state==='pending'){
    busy(true);checking=true;wifiTimer=setTimeout(poll,1600);return;
   }
   busy(false);
   pass.dataset.saved=w.passwordSet?'1':'0';
   if(checking&&w.state==='ok'){
    ssid.dataset.changed='0';data.ssid=ssid.value=w.ssid;data.mode=mode.value=w.mode;for(const [k,v] of Object.entries(readIP()))data[k]=w[k]??v;applyIP(data);pass.value='';reveal(false);
   }
   pass.placeholder=ssid.value===w.ssid&&w.passwordSet?'********':'';
   previous.hidden=!w.verified;
   previous.className='good';
   previous.textContent='✓ Gespeicherte Zugangsdaten geprüft'+(w.verifiedAt?' · '+dt.format(w.verifiedAt*1000):'');
   if(w.state==='failed')note('✕ '+(w.error||'Keine Verbindung. Bisherige Daten bleiben gespeichert.'),'bad');
   else note(w.state==='ok'?'✓ Zugangsdaten gespeichert':'',w.state==='ok'?'good':'');
   checking=false;
  }catch(e){
   if(!pass.isConnected)return;
   note('Logger nicht erreichbar. WLAN-Verbindung prüfen.','bad');
   if(++misses<8)wifiTimer=setTimeout(poll,3000);else busy(false);
  }
 }
 check.onclick=async()=>{
  if(!ssid.value||pass.value==='********'){note('Bitte Netzwerkname und ein gültiges Passwort eingeben.','bad');return}
  clearTimeout(wifiTimer);reveal(false);busy(true);checking=true;misses=0;
  previous.hidden=true;note('Bei Erfolg wird das Haus-WLAN gespeichert.');
  try{
   await api('/api/wifi',{ssid:ssid.value,wifiPass:pass.value,mode:mode.value==='sta'?'sta':'both',...readIP()});
   wifiTimer=setTimeout(poll,1500);
  }catch(e){
   if(e instanceof TypeError){wifiTimer=setTimeout(poll,2000);return}
   checkedError(e);
  }
 };
 function checkedError(e){busy(false);checking=false;note('✕ '+e.message,'bad')}
 busy(true);poll();
}
async function loadSettings(){
 $('settingsSave').disabled=true;
 $('settingsSaveState').textContent='';
 try{let data=await api('/api/config'),root=$('fields');const jump=$('sectionJump');jump.options.length=1;
 for(const [key,title] of Object.entries(settingPanels)){
  jump.add(new Option(title,key));$('grid_'+key).replaceChildren();
 }
 jump.onchange=()=>{if(jump.value){openPanel(jump.value);jump.value=''}};
 $('tipsOn').onchange=()=>root.classList.toggle('noTips',!$('tipsOn').checked);
 const byGroup=['sd','system','sensors','sensors','heat','heat','wifi','wifi'];
 const override={adminPass:'security',apPass:'security',ntp:'time',rgb:'system',webOta:'update'};
 for(const [index,[title,fields]] of groups.entries()){
  const grids={};
  for(let [id,label,type,min,max,step] of fields){label=configTips[id][0];let l=document.createElement('label');l.className=type==='check'?'check':'field';let i=document.createElement(type==='select'?'select':'input');i.id='cfg_'+id;i.dataset.type=type;if(type==='select'){for(let v of min){let o=document.createElement('option');o.value=Array.isArray(v)?v[0]:v;o.textContent=Array.isArray(v)?v[1]:v;i.append(o)}}else{i.type=type==='check'?'checkbox':type;if(type==='number'){i.min=min;i.max=max;i.step=step||1;i.required=true}}if(type==='check'){i.checked=!!data[id];l.append(i,document.createTextNode(label))}else{i.value=type==='password'?'':data[id]??'';l.append(document.createTextNode(label),i)}i.setAttribute('form','configForm');
   const key=override[id]||byGroup[index];let holder=$('grid_'+key);
   if(!grids[key]){
    if(title.startsWith('MQTT')){
     const sub=document.createElement('details'),head=document.createElement('summary');
     head.textContent=title;sub.append(head);holder.append(sub);holder=sub;fieldGuide(holder,title);
    }else if(byGroup[index]===key){
     const h=document.createElement('h3');h.textContent=title;holder.append(h);fieldGuide(holder,title);
    }
    const grid=document.createElement('div');grid.className='formgrid';grids[key]=grid;holder.append(grid);
   }
   grids[key].append(describeSetting(id,l,i));
  }
 }
 panelStatus();
 setupWifi(data);
 editLayout(data);
 settingsLoaded=true;
 $('settingsSave').disabled=false;
 }catch(e){$('settingsSaveState').textContent=e.message;msg(e.message,true)}
}
const configForm=$('configForm'),saveState=$('settingsSaveState');
configForm.addEventListener('invalid',()=>{
 saveState.textContent='Bitte prüfe die markierten Eingaben.';
},true);
const configSaveButton=$('settingsSave'),configBackButton=$('settingsBack');
configBackButton.onclick=()=>{
 showTab('dash');
 window.scrollTo(0,0);
};
configForm.onsubmit=async e=>{
 e.preventDefault();
 if(configSaveButton.disabled||!settingsLoaded)return;
 configSaveButton.disabled=configBackButton.disabled=true;
 saveState.textContent='Wird gespeichert …';
 try{
  if($('cfg_wifiPass')&&(wifiBusy||$('cfg_wifiPass').value||$('cfg_ssid').dataset.changed==='1')){
   openPanel('wifi');throw Error('Bitte zuerst die WLAN-Verbindung prüfen.');
  }
  const body=layoutBody();
  for(const [,fields] of groups)for(const [id,,type] of fields){
   const i=$('cfg_'+id);
   if(id==='wifiPass'||id==='ssid'||(id==='mode'&&i.value!=='ap'))continue;
   if(type==='password'&&!i.value)continue;
   body[id]=type==='check'?i.checked:type==='number'||['interval','sdMHz','rgbPin'].includes(id)?Number(i.value):i.value;
  }
  const r=await api('/api/config',body);
  if(!r.restart)await refresh();
  const status=r.restart?'Gespeichert. Gerät startet neu. Bei geänderten Zugangsdaten neu verbinden.':'Einstellungen gespeichert.';
  msg(status);
  saveState.textContent=status;
  for(const input of ($('fields')||configForm).querySelectorAll('input[type="password"]'))input.value='';
 }catch(err){
  saveState.textContent=err.message;
  msg(err.message,true);
 }finally{
  configSaveButton.disabled=configBackButton.disabled=false;
 }
};
$('nav').onclick=e=>{let tab=e.target.closest('button')?.dataset.tab;if(tab)showTab(tab)};document.querySelectorAll('[data-period]').forEach(b=>b.onclick=()=>setPeriod(Number(b.dataset.period)));$('loadChart').onclick=chart;$('predict').onclick=predict;$('loadReport').onclick=getReport;$('reportCsv').onclick=()=>reportData&&save('Tagesbericht_'+reportData.day+'.csv',reportsCsv([reportData]));$('compare').onclick=compare;$('refreshFiles').onclick=showFiles;$('export').onclick=exportRaw;$('syncTime').onclick=async()=>{if(!confirm('Gerätezeit auf die aktuelle Browserzeit setzen?'))return;try{await api('/api/time',{epoch:Math.floor(Date.now()/1000)});msg('Zeitübernahme angefordert')}catch(e){msg(e.message,true)}};
// The simulation clock is frozen. All writes below trigger explicit refreshes.
// Live weather and gauge readings have independent refresh schedules.
let resizeFrame=0;
window.addEventListener('resize',()=>{
 if(resizeFrame)return;
 resizeFrame=requestAnimationFrame(()=>{
  resizeFrame=0;
  if(!$('dash').hidden)redrawCurves();
  if(!$('analysis').hidden){window.redrawHeat?.();window.coolingForecast?.()}
 });
});
// Live logger. Avoid overlapping polling or background work while hidden.
setInterval(async()=>{
 if(document.hidden)return;
 await refresh();
 if(!$('dash').hidden && series && state.lastSaved && state.lastSaved!==lastChartSave){
  await chart();
 }
 if(!$('system').hidden){await refreshHardware().catch(()=>{});await refreshSystem184()}
},5000);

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
const sysGroups={system:'System',hardware:'Hardwareinformationen',memory:'Speicher und Task-Reserven',network:'WLAN und Netzwerk',connectionAssistant:'WLAN-Verbindungsassistent',online:'Internet und Online-Daten',sensors:'Sensoren',storage:'Speicher und SD-Karte',ota:'Firmware und OTA',events:'Ereignisprotokoll'};
const sysLabels={model:'ESP32-Modell',revision:'Chip-Revision',cores:'Prozessorkerne',cpuMHz:'CPU-Takt (MHz)',flashBytes:'Flash (Bytes)',firmwareBytes:'Firmware (Bytes)',otaFreeBytes:'Freier OTA-Speicher (Bytes)',flashAppPartitionBytes:'Aktive App-Partition (Bytes)',activePartition:'Aktive Partition',fallbackPartition:'Rückfallpartition',partitions:'Partitionen',psramPresent:'PSRAM vorhanden',rtcAvailable:'RTC verfügbar',internalBytes:'Interner RAM (Bytes)',internalFreeBytes:'Interner RAM frei (Bytes)',heapFreeBytes:'Heap frei (Bytes)',heapMinBytes:'Minimaler Heap (Bytes)',largestBlockBytes:'Größter freier Block (Bytes)',psramBytes:'PSRAM (Bytes)',psramFreeBytes:'PSRAM frei (Bytes)',history:'Speicherverlauf',taskStacks:'Task-Stack-Reserven',uptimeSeconds:'Betriebsdauer (s)',resetCode:'Reset-Code',resetReason:'Neustartursache',boots:'Starts',clockEpoch:'Gerätezeit (UTC)',clockSource:'Zeitquelle',watchdog:'Watchdog',cardType:'Kartentyp',cardBytes:'Kapazität (Bytes)',totalBytes:'Dateisystem gesamt (Bytes)',usedBytes:'Belegt (Bytes)',lastWriteEpoch:'Letzte SD-Schreibung (UTC)',pending:'Gepufferte Messwerte',lost:'Verlorene Messwerte',bufferCapacityMinutes:'Pufferkapazität (min)',bufferAvailableMinutes:'Verbleibende Pufferzeit (min)',internetStatus:'Internetstatus',feeds:'Datenquellen',checking:'Bewährungsphase aktiv',rollbackAvailable:'Rückfall verfügbar',rollbackVersion:'Rückfallversion',bootloaderKnown:'Bootloader erkannt',secondsLeft:'Restzeit (s)'};
function sysValue(v){
 if(v==null)return 'Nicht verfügbar';
 if(typeof v==='boolean')return v?'Ja':'Nein';
 if(typeof v==='object'){
  const pre=document.createElement('pre');pre.style.cssText='white-space:pre-wrap;overflow-wrap:anywhere;margin:0;font:inherit';pre.textContent=JSON.stringify(v,null,2);return pre
 }
 return String(v)
}
async function refreshSystem184(){
 const button=$('system184Refresh');if(button.disabled||otaActive)return;button.disabled=true;
 try{
  const data=await api('/api/system?level='+$('reportLevel').value),root=$('system184'),opened=new Set([...root.querySelectorAll('details[open]')].map(e=>e.dataset.group));
  $('system184Build').textContent='Firmware '+(data.firmware||'Nicht verfügbar')+' · Build '+(data.buildId||'Nicht verfügbar');root.replaceChildren();
  for(const [key,title] of Object.entries(sysGroups)){
   const group=data[key];if(group==null)continue;const panel=document.createElement('details'),head=document.createElement('summary'),body=document.createElement('div');panel.dataset.group=key;head.textContent=title;panel.open=opened.has(key);panel.append(head,body);root.append(panel);
   if(Array.isArray(group))table(body,group.map((v,i)=>[v.level?String(v.level):String(i+1),sysValue(v.message??v)]));
   else table(body,Object.entries(group).map(([k,v])=>[sysLabels[k]||k,sysValue(v)]))
  }
 }catch(e){msg('Systemstatus nicht verfügbar: '+e.message,true)}finally{button.disabled=false}
}
$('system184Refresh').onclick=refreshSystem184;$('reportLevel').onchange=refreshSystem184;
$('saveDiagnosis').onclick=async()=>{
 const button=$('saveDiagnosis');button.disabled=true;
 try{
  const path='/api/system/report?extended='+($('reportExtended').checked?'1':'0')+'&level='+$('reportLevel').value;
  const response=await fetch(path,{cache:'no-store'});
  if(!response.ok)throw Error(await response.text());
  const file=await response.blob(),header=response.headers.get('Content-Disposition')||'';
  const name=header.match(/filename="([A-Za-z0-9._-]+)"/)?.[1]||'ThermoLogger_Diagnose.json';
  const url=URL.createObjectURL(file),link=document.createElement('a');link.href=url;link.download=name;link.click();setTimeout(()=>URL.revokeObjectURL(url),1000);
  msg('Systembericht heruntergeladen')
 }catch(e){msg('Systembericht: '+e.message,true)}finally{button.disabled=false}
};


let sensorEditors=[],sensorManagerLoaded=false,sensorManagerLoading=false,sensorManagerDirty=false,sensorSignature='',lastRTC={};
async function archiveStatus(change=false){
 const status=$('archiveStatus'),toggle=$('archiveCleanup'),refreshButton=$('archiveRefresh');
 if(refreshButton.disabled)return;
 const enable=toggle.dataset.active!=='true';
 if(change&&enable&&!confirm('Automatische Bereinigung einschalten? Ab 90 % wird die älteste abgeschlossene BIN-Jahresdatei dieses Geräts unwiderruflich gelöscht. Vorher sichern.'))return;
 refreshButton.disabled=toggle.disabled=true;
 status.textContent='Archiv wird geprüft …';
 $('archiveMemory').textContent='';
 try{
  if(change){
   const response=await fetch('/api/archive/cleanup',{method:'POST',headers:{'X-Thermo':enable?'enable':'disable'}});
   if(!response.ok)throw Error(await response.text());
  }
  const s=await api('/api/archive/status');
  if(typeof s.cleanup!=='boolean')throw Error('Archivstatus unvollständig');
  const usage=Number.isFinite(s.usedPct)?Math.round(s.usedPct)+' % belegt':'Belegung unbekannt';
  status.textContent=(s.paused?'Archiv pausiert · ':'')+'SD-Karte '+usage+' · Bereinigung '+(s.cleanup?'aktiv':'aus');
  status.className=s.paused||s.usedPct>=90?'bad':'';
  $('archiveMemory').textContent='Freier RAM '+Math.floor(s.freeHeap/1024)+' KiB · Größter freier Block '+Math.floor(s.largest/1024)+' KiB · Verlorene Messungen '+s.lost+' · Fehler '+s.errors;
  if($('annualSpace')){
   const mb=x=>(x/1e6).toFixed(1)+' MB',pct=s.usedPct;
   $('annualSpace').textContent=(s.ready&&s.total?mb(s.used)+' belegt · '+mb(s.total-s.used)+' frei von '+mb(s.total)+' · Marke 90 %':'Karte nicht bereit oder Kapazität unbekannt')+
    ' · RAM '+s.buffer+'/'+s.slots+' Blöcke · '+5*(s.slots-s.buffer)+' min Reserve · '+s.overflow+' Überläufe · Letzter Schreibvorgang '+dateText(s.last);
   Object.assign($('annualBar').style,{width:(s.ready?pct:0)+'%',background:pct>=75?'#cc4242':pct>=50?'#dca51a':'#27996c'});
   $('annualAction').textContent=s.action||'Noch keine Bereinigung in dieser Sitzung';
   $('annualYears').replaceChildren();
   for(const f of s.years||[]){
    const a=document.createElement('a');
    a.href='/api/annual?from='+f.year+'-01-01&to='+f.year+'-12-31';
    a.textContent=f.year+'.bin · '+mb(f.size)+' · CSV';$('annualYears').append(a);
   }
   const result=$('annualResult'),check=$('annualCheck');
   check.disabled=!!s.scan||!s.ready;
   if(s.scan){result.textContent='Prüfung läuft · '+(s.scan===1?'Testdatei':s.scan);setTimeout(()=>archiveStatus(),2000)}
   else if(s.probe||s.bad){
    result.className=s.bad||s.torn||s.dup?'bad':s.gaps?'muted':'good';
    result.textContent=(s.bad||s.torn||s.dup?'🔴 Fehler':s.gaps?'🟡 Messlücken':'🟢 OK')+' · Defekte '+s.bad+' · unvollständig '+s.torn+' · doppelt '+s.dup+' · fehlende Fenster '+s.gaps+' · Testdatei 512 B schreiben und lesen '+s.probe+' µs';
   }
   check.onclick=async()=>{try{check.disabled=true;await api('/api/annual/check',{});await archiveStatus()}catch(e){result.textContent=e.message;check.disabled=false}};
  }
  toggle.dataset.active=String(s.cleanup);
  toggle.textContent=s.cleanup?'Bereinigung ausschalten':'Bereinigung einschalten';
  toggle.disabled=false;
 }catch(e){status.textContent='Archivstatus unbekannt · '+e.message;status.className='bad'}
 finally{refreshButton.disabled=false}
}
function openArchive(){
 const years=$('archiveYear');
 if(!years.options.length){
  const current=Math.min(2036,Math.max(2024,new Date().getFullYear()));
  for(let y=current-current%2;y>=2024;y-=2)years.add(new Option(y+' – '+(y+1),String(y)));
  $('archiveRefresh').onclick=()=>archiveStatus();
  $('archiveCleanup').onclick=()=>archiveStatus(true);
 }
 return archiveStatus();
}
function showTab(tab){changeGuide(tab);if(tab==='files')openArchive();for(let s of document.querySelectorAll('main section'))s.hidden=s.id!==tab;for(let b of $('nav').querySelectorAll('button'))b.classList.toggle('active',b.dataset.tab===tab);if(tab!=='settings'&&$('cfg_wifiPass')){$('cfg_wifiPass').type='password';document.querySelector('.showWifi').setAttribute('aria-pressed','false')}if(tab==='settings'&&!settingsLoaded)loadSettings();if(tab==='sensors'){loadSensorManager();if(!kioskPrefs)kioskLoad()}if(tab==='analysis')predict();if(tab==='system'){refreshHardware().catch(e=>msg(e.message,true));refreshRTC().catch(e=>msg(e.message,true))}if(tab==='dash'&&series)redrawCurves()}
function sensorRows(config,s){
 let rows=[{key:'water',name:config.waterName||'Fühler 1',enabled:config.waterEnabled!==false,bus:0,rom:config.waterRom||'',effectiveRom:s.waterRom||'',offset:config.offW||0,primary:true},{key:'air',name:config.airName||'Fühler 2',enabled:config.airEnabled!==false,bus:1,rom:config.airRom||'',effectiveRom:s.airRom||'',offset:config.offA||0,primary:true}];
 for(let i=0;i<6;i++)rows.push({key:'extra'+i,index:i,...(config.extraSensors?.[i]||{enabled:false,bus:0,rom:'',name:'',offset:0}),primary:false});
 rows.forEach((row,i)=>{
  row.number=i+1;row.metric=i<2?i:i+2;
  row.onDashboard=!!((config.dashboard??33554431)&(1<<row.metric));
  row.color=config.probeColors?.[i]??-1;
  row.bound=row.rom||row.effectiveRom||'';
  const actual=s.found?.find(f=>f.rom.toUpperCase()===row.bound.toUpperCase());
  if(actual)row.bus=actual.bus;
 });
 const known=new Set(rows.map(x=>(x.rom||x.effectiveRom||'').toUpperCase()).filter(Boolean));
 for(let f of s.found||[]){if(known.has(f.rom.toUpperCase()))continue;let free=rows.find(x=>!x.primary&&!x.rom);if(!free)continue;Object.assign(free,{rom:f.rom,bus:f.bus,name:free.name||'Fühler '+(free.index+3),proposed:true,enabled:false});known.add(f.rom.toUpperCase())}
 return rows;
}
function roomEdit(){
 const read=id=>{
  const value=$(id).value.trim().replace(',','.');
  if(!/^[+-]?(?:\d+(?:\.\d*)?|\.\d+)$/.test(value)||Math.abs(Number(value))>15)throw Error('Korrektur muss zwischen −15 und +15 liegen.');
  return Number(value)
 };
 return {temp:read('roomTemp'),rh:read('roomRh')};
}
let outsideGeneration=0;
async function outsideApply(swap){
 const note=$('outsideNote');
 if(sensorManagerDirty){note.textContent='Bitte zuerst übrige Sensoränderungen speichern.';return}
 try{
  if(swap){
   if(!confirm('Physisch ersetzten Außenfühler registrieren und beide Korrekturen zurücksetzen?'))return;
   await api('/api/dht-replace',{channel:1,generation:outsideGeneration});
  }else{
   const t=$('outsideT').valueAsNumber,h=$('outsideRH').valueAsNumber;
   if(!Number.isFinite(t)||!Number.isFinite(h)||Math.abs(t)>15||Math.abs(h)>15)throw Error('Korrekturen zwischen −15 und +15 eingeben.');
   await api('/api/config',{offOutT:t,offOutH:h,dhtGenOut:outsideGeneration});
  }
  await loadSensorManager(true);await refresh();
  note.textContent=swap?'Fühlertausch gespeichert. Historie bleibt erhalten.':'Korrekturen gespeichert.';
 }catch(e){note.textContent=e.message}
}
$('outsideApply').onclick=()=>outsideApply(false);
$('outsideSwap').onclick=()=>outsideApply(true);
let roomGeneration=0;
function renderRoom(config){
 outsideGeneration=config.dhtGenOut||0;
 $('outsideT').value=config.offOutT??0;$('outsideRH').value=config.offOutH??0;
 $('outsideSwap').disabled=!config.dhtOut;
 $('outsideStatus').textContent='Wechselnummer '+outsideGeneration+' · '+(!config.dhtOut?'deaktiviert':Number.isFinite(state.dhtRaw?.[2])?'verbunden':'Keine frische Messung');
 roomGeneration=config.dhtGenIn||0;
 $('roomName').value=config.inside||'Innen';
 $('roomId').textContent='Fühler 9 · IO15 · Wechselnummer '+roomGeneration;
 $('roomTemp').value=String(config.offInT??0).replace('.',',');
 $('roomRh').value=String(config.offInH??0).replace('.',',');
 $('roomTempRaw').textContent='Temperatur Rohwert '+fmt(state.dhtRaw?.[0],1)+' °C';
 $('roomRhRaw').textContent='Feuchte Rohwert '+fmt(state.dhtRaw?.[1],1)+' %';
 $('roomReplace').disabled=!config.dhtIn;
}
for(const key of ['roomName','roomTemp','roomRh'])$(key).oninput=markSensorDirty;
$('roomReplace').onclick=async()=>{
 const note=$('roomFeedback'),button=$('roomReplace');
 if(sensorManagerDirty){note.textContent='Bitte zuerst die Sensoränderungen speichern.';return}
 if(!confirm('Physisch ausgetauschten DHT22 registrieren? Beide Korrekturen werden zurückgesetzt.'))return;
 button.disabled=true;
 try{
  await api('/api/dht-replace',{channel:0,generation:roomGeneration});
  await loadSensorManager(true);await refresh();
  if(series){series.extra={};await loadReplacements(series);await loadCurves()}
  note.textContent='Tausch gespeichert. Die bisherigen Messreihen werden fortgeführt.';
 }catch(err){note.textContent=err.message}finally{button.disabled=!state.dhtIn}
};
const comboFields=['comboTemp','comboHumidity'];
function updateComboValues(){
 const active=state.dhtIn;
 $('comboTempValue').textContent=active?fmt(state.channels?.[6],1)+' °C':'';
 $('comboHumidityValue').textContent=active?fmt(state.channels?.[7],0)+' %':'';
}
function renderCombo(config){
 renderRoom(config);
 $('comboTitle').textContent=(config.inside||'Innen')+' · Temperatur und Luftfeuchte';
 comboFields.forEach((key,i)=>{
  $(key).checked=!!((config.dashboard??33554431)&(1<<(10+i)));
  $(key).disabled=!config.dhtIn;
 });
 $('comboHint').textContent=config.dhtIn?'Die Häkchen bestimmen die Anzeige. Beide Messwerte bleiben im Verlauf verfügbar.':'Der Raumfühler ist deaktiviert. Du kannst ihn in den Einstellungen unter DHT22 wieder einschalten.';
 $('comboSaved').textContent='';
 updateComboValues()
}
for(const key of comboFields)$(key).onchange=markSensorDirty;
function markSensorDirty(){sensorManagerDirty=true;$('comboSaved').textContent='Noch nicht gespeichert.';$('sensorSaveState').textContent='Änderungen noch nicht gespeichert.'}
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
  if(row.proposed){let note=document.createElement('p');note.className='notice';note.textContent='Neu gefunden. „Aktiv“ schaltet die Dashboard-Kachel automatisch ein. Anschließend „Sensoren speichern“ wählen.';card.append(note)}
  let grid=document.createElement('div');grid.className='formgrid';
  for(let [key,label,type] of [['enabled','Aktiv','checkbox'],['dashboard','Im Dashboard anzeigen','checkbox'],['name','Eigener Name','text'],['rom','Fühler auswählen','select'],['offset','Korrektur (K)','text']]){
   let l=document.createElement('label');l.className=type==='checkbox'?'check':'field';let i=document.createElement(type==='select'?'select':'input');i.id='sensor_'+row.key+'_'+key;
   if(type==='select'){
    let options=[['',row.primary?(row.bound||'Automatische Zuordnung'):'Keinen Fühler zugeordnet']];
    for(let f of s.found||[])if(!row.primary||f.bus===row.bus)options.push([f.rom,'IO'+(f.bus?5:4)+' · '+f.rom]);
    if(row.rom&&!options.some(x=>x[0]===row.rom))options.push([row.rom,row.rom+' · aktuell nicht gefunden']);
    for(let [v,t] of options){let o=document.createElement('option');o.value=v;o.textContent=t;i.append(o)}i.value=row.rom;i.disabled=!!row.bound;
    i.onchange=()=>{row.rom=i.value;let f=(sensorState.found||[]).find(x=>x.rom===i.value);if(f&&!row.primary)row.bus=f.bus;$('sensor_'+row.key+'_status').textContent=sensorStatusText(row);markSensorDirty()};
   }else{i.type=type;if(type==='checkbox'){
    i.checked=key==='enabled'?!!row.enabled:!!row.enabled&&row.onDashboard;
    if(key==='dashboard')i.disabled=!row.enabled;
    if(key==='enabled')i.addEventListener('change',()=>{
     const dash=$('sensor_'+row.key+'_dashboard');
     dash.disabled=!i.checked;dash.checked=i.checked;
    });
   }else i.value=row[key]??'';if(type==='number'){i.min=-5;i.max=5;i.step=.01}if(key==='offset'){i.inputMode='decimal';i.placeholder='z. B. +6,5';}if(key==='name')i.maxLength=32;i.oninput=markSensorDirty;i.onchange=markSensorDirty;}
   l.append(document.createTextNode(label),i);grid.append(l);
  }card.append(grid);addColorPicker(card,row);
  if(row.bound)addReplacement(card,row,s);
  root.append(card);
 }
}
async function loadSensorManager(force=false){
 if(sensorManagerLoading||(sensorManagerDirty&&!force))return;sensorManagerLoading=true;
 try{let [config,s]=await Promise.all([api('/api/config'),api('/api/sensors')]);if(sensorManagerDirty&&!force)return;sensorState=s;sensorEditors=sensorRows(config,s);renderCombo(config);renderSensorManager(s);sensorManagerLoaded=true;sensorManagerDirty=false;sensorSignature=(s.found||[]).map(x=>x.bus+':'+x.rom).sort().join(',');$('sensorSaveState').textContent='Neue Fühler aktivieren und mit „Sensoren speichern“ übernehmen.';}
 catch(e){msg(e.message,true)}finally{sensorManagerLoading=false}
}
function sensorPayload(){
 let result={dashboard:state.dashboard??33554431,extraSensors:[],probeColors:sensorEditors.map(row=>row.color??-1)},seen=new Set();
 for(let row of sensorEditors){let get=k=>$('sensor_'+row.key+'_'+k);let enabled=get('enabled')?get('enabled').checked:row.enabled,name=(get('name')?get('name').value:row.name).trim(),rom=(get('rom')?get('rom').value:row.rom).trim().toUpperCase(),offsetText=String(get('offset')?get('offset').value:row.offset).trim(),offset=Number(offsetText.replace(',','.'));if(!offsetText||!/^[+-]?(?:\d+(?:[.,]\d*)?|[.,]\d+)$/.test(offsetText)||!Number.isFinite(offset)||Math.abs(offset)>15)throw Error('Korrektur muss zwischen −15 und +15 K liegen (Komma oder Punkt möglich).');let bus=row.bus;
  if(get('dashboard')){
   const mask=1<<row.metric;
   if(enabled&&get('dashboard').checked)result.dashboard|=mask;
   else result.dashboard&=~mask;
  }
  let found=(sensorState.found||[]).find(x=>x.rom.toUpperCase()===rom);if(found&&!row.primary)bus=found.bus;
  if((row.primary&&!name)||(enabled&&(!name||(!row.primary&&!rom))))throw Error('Bitte aktivierten Fühlern einen Namen und eine Adresse zuordnen.');
  let effective=rom||(row.primary?row.effectiveRom:'');if(enabled&&effective){if(seen.has(effective))throw Error('Ein Fühler ist mehreren aktiven Kanälen zugeordnet.');seen.add(effective)}
  if(row.primary){const p=row.key;result[p+'Name']=name;result[p+'Enabled']=enabled;result[p+'Rom']=rom;result[p==='water'?'offW':'offA']=offset;}
  else if(row.proposed&&!enabled)result.extraSensors.push({enabled:false,bus:0,rom:'',name:'',offset:0});
  else result.extraSensors.push({enabled,bus,rom,name,offset});
 }
 const edit=roomEdit();
 result.inside=$('roomName').value.trim();result.offInT=edit.temp;result.offInH=edit.rh;
 comboFields.forEach((key,i)=>{
  const mask=1<<(10+i);
  if(!$(key).disabled)result.dashboard=$(key).checked?result.dashboard|mask:result.dashboard&~mask;
 });
 return result;
}
$('sensorForm').onsubmit=async e=>{e.preventDefault();try{const desired=sensorPayload();await api('/api/config',desired);const stored=await api('/api/config');for(const key of ['offW','offA']){if(!Number.isFinite(Number(stored[key]))||Math.abs(Number(stored[key])-desired[key])>0.005)throw Error('Korrektur '+key+' wurde nicht zuverlässig gespeichert.')}for(let i=0;i<desired.extraSensors.length;i++){if(Math.abs(Number(stored.extraSensors?.[i]?.offset)-desired.extraSensors[i].offset)>0.005)throw Error('Korrektur Fühler '+(i+3)+' wurde nicht zuverlässig gespeichert.')}for(const key of ['offInT','offInH'])if(!Number.isFinite(stored[key])||Math.abs(stored[key]-desired[key])>0.005)throw Error('DHT-Korrektur nicht gespeichert.');if(stored.dashboard!==desired.dashboard)throw Error('Dashboard-Auswahl wurde nicht gespeichert.');if(desired.probeColors.some((x,i)=>stored.probeColors?.[i]!==x))throw Error('Farben konnten nicht gespeichert werden.');sensorManagerDirty=false;sensorManagerLoaded=false;settingsLoaded=false;await loadSensorManager(true);await refresh();if(series){series.extra={};await loadReplacements(series);await loadCurves()}
 const status='Sensoren dauerhaft gespeichert.';
 $('comboSaved').textContent='Auswahl gespeichert.';$('sensorSaveState').textContent=status;msg(status);
 }catch(e){$('comboSaved').textContent=e.message;$('sensorSaveState').textContent=e.message;msg(e.message,true)}};
$('sensorDashboard').onclick=()=>{
 if(sensorManagerDirty){$('sensorSaveState').textContent='Bitte zuerst „Sensoren speichern“ wählen.';return}
 showTab('dash');$('tiles').scrollIntoView({block:'center'});
};
$('reloadSensors').onclick=()=>{if(sensorManagerDirty&&!confirm('Ungespeicherte Sensoränderungen verwerfen und neu laden?'))return;return loadSensorManager(true)};
$('manageSensors').onclick=()=>showTab('sensors');$('dashSensors').onclick=()=>showTab('sensors');$('systemSensors').onclick=()=>showTab('sensors');
async function refreshSensors(){
 let s=await api('/api/sensors');sensorState=s;updateComboValues();
 $('extraTiles').replaceChildren();if(!state.channels)for(let x of s.extra||[])if(x.enabled){let card=tile(x.name||'Fühler '+(x.index+3),x.value,'°C');let label=document.createElement('small');label.textContent='IO'+(x.bus?5:4)+' · '+(Number.isFinite(x.value)?'verbunden':x.error||'kein Messwert');card.append(label);$('extraTiles').append(card)}
 let active=(s.channels||[]).filter(x=>x.enabled).length,found=s.found||[];$('sensorSummary').textContent=found.length+' DS18B20 erkannt · '+active+' aktiv'+(state.dhtIn?' · 1 DHT22 innen':'');$('sensorOverview').textContent=found.length+' DS18B20 erkannt · '+active+' aktiv'+(state.dhtIn?' · 1 DHT22 innen':'');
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


(()=>{
const el=id=>document.getElementById(id);
const form=el('curveForm'),sample=el('sampleAir');
const params=()=>({source:el('bivSource').value,...Object.fromEntries(['design','maximum','power','bivalent','waterLimit','footAir','footWater','slope','shift'].map(id=>[id,id==="footAir" && el("limitPreset").value!=="custom" ? Number(el("limitPreset").value) : el(id).valueAsNumber]))});
let applied=params();
const number=new Intl.NumberFormat('de-DE',{maximumFractionDigits:4}).format;
function target(air,c=applied){
 return air>=c.footAir?null:Math.min(c.maximum,Math.max(c.footWater,c.maximum+c.shift-(air-c.design)*c.slope))
}
function loadAt(air,c){
 return Math.max(0,c.power*(c.footAir-air)/(c.footAir-c.design))
}
const sources={};
const threshold=c=>c.source==='water'?c.waterLimit:c.bivalent;
const sourceLabel=c=>c.source==='water'?'Gewässer':'Außenluft';
function switching(c,now=Date.now()/1000){
 const data=sources[c.source],limit=threshold(c);
 const label=sourceLabel(c)+' · '+(data?.name||'Online-Wert');
 const valid=Number.isFinite(data?.value)&&Number.isFinite(data.time)&&now-data.time<=(c.source==='water'?7200:5400)&&data.time<=now+600;
 const reading=valid?label+' · '+number(data.value)+' °C · '+dateText(data.time).slice(0,-3)+' Uhr':label+' · kein aktueller Wert';
 if(!Number.isFinite(limit))return {reading,result:'Noch keine Umschalttemperatur eingegeben.'};
 const prefix='Schwelle '+number(limit)+' °C · ';
 if(!valid)return {reading,result:prefix+'Keine Bewertung möglich.'};
 const reached=data.value<=limit;
 const gap=Math.abs(data.value-limit);
 return {reading,reached,result:prefix+(reached?'Umschaltschwelle erreicht':'Umschaltschwelle nicht erreicht')+(gap?' · '+number(gap)+' K '+(reached?'darunter':'darüber'):' · genau auf der Schwelle')};
}
function showSwitch(){
 const draft=switching(params()),live=switching(applied);
 el('bivReading').textContent=draft.reading;
 el('bivResult').textContent=draft.result;
 const dash=el('bivDashboard');
 dash.hidden=!Number.isFinite(threshold(applied));
 dash.textContent='Bivalenz · '+live.reading+' · '+live.result;
}
function summary(c){
 return 'Auslegung bei '+number(c.design)+' °C außen · '+number(target(c.design,c))+' °C Soll-Vorlauf · Heizgrenztemperatur '+number(c.footAir)+' °C · '+(Number.isFinite(c.power)?number(c.power)+' kW thermisch':'Leistung offen')+(Number.isFinite(threshold(c))?' · Umschaltschwelle '+sourceLabel(c)+' '+number(threshold(c))+' °C':'')
}
function syncRanges(){
 for(const key of ['slope','shift']){
  const value=el(key).valueAsNumber,range=el(key+'Range');
  if(!Number.isFinite(value))continue;
  const extent=Math.max(key==='shift'?10:3,Math.ceil(Math.abs(value)));
  range.min=key==='shift'?-extent:0;
  range.max=extent;
  range.value=value;
  el(key+'Low').textContent=range.min;
  el(key+'High').textContent=range.max;
 }
}
function preview(e){
 const water=el('bivSource').value==='water';
 el('waterField').hidden=el('waterLimit').disabled=!water;
 el('airField').hidden=el('bivalent').disabled=water;
 showSwitch();
 const input=e?.target.id;
 const slider=input==='slopeRange'||input==='shiftRange';
 if(slider)el(input.slice(0,-5)).value=e.target.value;
 else if(input==='shift'||input==='slope')syncRanges();
 const custom=el('limitPreset').value==='custom';
 el('limitCustom').hidden=!custom;
 el('footAir').disabled=!custom;
 const c=params(),out=el('previewText'),graph=el('curvePreview');
 graph.replaceChildren();
 el('heatFormula').textContent='';
 if(!form.checkValidity()||c.design>=c.footAir||c.maximum<c.footWater){
 out.textContent='Prüfe die Eingaben. Die Heizgrenztemperatur muss über der Auslegungstemperatur liegen und der maximale Vorlauf mindestens dem minimalen entsprechen.';
 return false
 }
 if(['limitPreset','footAir','footWater','design','maximum'].includes(e?.target.id)){
 c.slope=(c.maximum-c.footWater)/(c.footAir-c.design);
 el('slope').value=+c.slope.toFixed(8);
 c.slope=el('slope').valueAsNumber
 }
 if(!slider && input!=='sampleAir')syncRanges();
 const hasPower=Number.isFinite(c.power)&&c.power>0,hasBiv=!water&&Number.isFinite(c.bivalent);
 if(hasBiv&&c.bivalent>=c.footAir){
  out.textContent='Der Bivalenzpunkt muss unter der Heizgrenztemperatur liegen.';
  return false
 }
 sample.min=Math.floor(Math.min(c.design,hasBiv?c.bivalent:c.design)-3);
 sample.max=Math.ceil(c.footAir+2);
 const a=sample.valueAsNumber,t=target(a,c),lo=+sample.min,hi=+sample.max;
 const x=v=>66+468*(v-lo)/(hi-lo);
 const ceiling=Math.ceil(c.maximum/10)*10;
 const y=v=>248-200*v/ceiling;
 const peak=hasPower?loadAt(lo,c):1;
 const scale=10**Math.floor(Math.log10(peak));
 const top=Math.ceil(peak/scale*2)*scale/2;
 const py=v=>248-200*v/top;
 const kw=v=>number(+v.toPrecision(4));
 const readout=v=>number(v)+' °C außen · '+number(target(v,c))+' °C Vorlauf'+(hasPower?' · '+kw(loadAt(v,c))+' kW Heizbedarf':'');
 el('example').textContent=number(a)+' °C';
 out.textContent=(t===null?'Heizung aus'+(hasPower?' · 0 kW':''):readout(a))+' · '+summary(c);
 // A clipped straight line changes direction only at its two limits.
 const pts=[lo,c.footAir-1e-8];
 if(c.slope>0){
  for(const level of [c.maximum,c.footWater]){
   const air=c.design+(c.maximum+c.shift-level)/c.slope;
   if(air>lo&&air<c.footAir)pts.push(air);
  }
  pts.sort((a,b)=>a-b);
 }
 const ticks=Array.from({length:5},(_,i)=>i/4);
 const marks=[c.design,c.footAir];
 for(let v=Math.ceil(lo/5)*5;v<hi;v+=5)if(marks.every(m=>Math.abs(x(m)-x(v))>55))marks.push(v);
 const bx=hasBiv?x(c.bivalent):0,by=hasBiv?(hasPower?py(loadAt(c.bivalent,c)):y(target(c.bivalent,c))):0;
 graph.innerHTML=`<svg viewBox="0 0 600 310" role="img" aria-label="Soll-Vorlauf in Grad Celsius${hasPower?', geschätzte Heizleistung in Kilowatt':''}${hasBiv?', Bivalenzpunkt bei '+readout(c.bivalent):''}" fill="currentColor" font-size="16">
 <text x="12" y="23" fill="var(--accent)">Vorlauf (°C)</text>
 ${hasPower?'<text x="588" y="23" text-anchor="end" fill="var(--loadColor)">Heizleistung (kW)</text>':''}
 ${ticks.map(f=>`<path stroke="var(--line)" d="M66 ${y(f*ceiling)}H534"/><text x="57" y="${y(f*ceiling)+5}" text-anchor="end" fill="var(--accent)">${number(f*ceiling)}</text>${hasPower?`<text x="541" y="${y(f*ceiling)+5}" fill="var(--loadColor)" font-size="${kw(f*top).length>6?11:15}">${kw(f*top)}</text>`:''}`).join('')}
 <path stroke="currentColor" opacity=".4" fill="none" d="M66 48V248H534${hasPower?'V48':''}"/>
 ${marks.map(v=>`<path stroke="currentColor" opacity=".3" stroke-dasharray="4 4" d="M${x(v)} 48V254"/><text x="${x(v)}" y="273" text-anchor="middle">${number(v)}</text>`).join('')}
 <text x="300" y="302" text-anchor="middle">Außentemperatur (°C)</text>
 <polyline stroke="var(--accent)" stroke-width="3.5" fill="none" points="${pts.map(v=>x(v)+','+y(target(v,c))).join(' ')}"/>
 <circle cx="${x(c.design)}" cy="${y(target(c.design,c))}" r="5" fill="var(--accent)"/>
 ${hasPower?`<path stroke="var(--loadColor)" stroke-width="3" fill="none" d="M66 ${py(peak)}L${x(c.footAir)} 248H534"/><circle cx="${x(c.design)}" cy="${py(c.power)}" r="5" fill="var(--loadColor)"/>`:''}
 <path stroke="currentColor" opacity=".65" d="M${x(a)} 48V248"/>
 ${t===null?'':`<circle cx="${x(a)}" cy="${y(t)}" r="5" stroke="currentColor" fill="var(--accent)"/>`}
 ${hasPower?`<circle cx="${x(a)}" cy="${py(loadAt(a,c))}" r="5" stroke="currentColor" fill="var(--loadColor)"/>`:''}
 ${hasBiv?`<g stroke="var(--bivColor)" stroke-width="2.5"><path stroke-dasharray="6 4" d="M${bx} 40V248"/><path fill="var(--bivColor)" d="M${bx} ${by-7}l7 7-7 7-7-7Z"/></g>`:''}</svg>
 ${hasBiv?`<p class="bivReadout">◆ Bivalenzpunkt · ${readout(c.bivalent)}</p>`:''}
 ${hasPower?'':'<p class="muted">Trage die thermische Leistung am Auslegungspunkt ein, um die rechte kW-Achse einzublenden.</p>'}`;
 return true
}
form.oninput=preview;
window.updateBivalence=(source,name,value,time)=>{
 sources[source]={name,value,time};
 showSwitch();
};
setInterval(()=>{if(!document.hidden)showSwitch()},60000);
preview();

let history=null,heatJob=0,heatKey='';
const heatVisible=[true,true];
function redrawHeat(){
 if(el('analysis').hidden||!history)return;
 const {data,actual}=history,points=[],lines=[],enabled=[],names=['Soll','Ist'],colors=[lineColor(0),lineColor(1)];
 for(let i=0;i<2;i++){
  const b=el(i?'istLine':'sollLine');b.style.borderLeft='5px solid '+colors[i];
  b.textContent=names[i];b.setAttribute('aria-pressed',String(heatVisible[i]));
  if(heatVisible[i]){lines.push({label:names[i],unit:'°C',color:colors[i]});enabled.push(i)}
 }
 for(let k=0;k<data.points.length;k++){const r=data.points[k],goal=Number.isFinite(r[2])?target(r[2]):null;points.push([r[0],...enabled.map(i=>i?actual[k]:goal)])}
 const r=data.points.at(-1),goal=r&&Number.isFinite(r[2])?target(r[2]):null,measured=actual.at(-1);
 el('delta').textContent=Number.isFinite(measured)&&Number.isFinite(goal)?'Ist − Soll '+fmt(measured-goal,1)+' K':'Kein gemeinsamer aktueller Messwert';
 el('heatDates').textContent=dateText(data.from)+' – '+dateText(data.to);
 el('designInfo').textContent=summary(applied);
 el('heatTip').textContent='Soll aus archivierter Außenluft; Ist aus gewähltem Messkanal.';
 draw(el('heatChart'),{...data,points,lines,tip:el('heatTip'),swaps:[]});
}
async function renderHeat(){
 if(el('analysis').hidden||!state.day)return;
 const select=el('heatProbe'),old=select.value||localStorageSafe('tl.heatProbe')||'4';
 select.replaceChildren(new Option('Kein Messkanal','none'));
 metricsFor(state).forEach((r,i)=>{if((i<2||i>=4&&i<10||i===10||i===14)&&r[3])select.add(new Option(r[0],i))});
 select.value=[...select.options].some(o=>o.value===old)?old:'none';
 const key=[state.day,state.lastSaved,el('heatRange').value,select.value].join(':');
 if(key===heatKey&&history){redrawHeat();return}
 const job=++heatJob;heatKey=key;history=null;
 el('heatTip').textContent='Messdaten werden geladen …';
 try{
  const data=await api('/api/history?from='+shift(state.day,1-Number(el('heatRange').value))+'&to='+state.day);
  const channel=select.value==='none'?-1:Number(select.value),actual=Array(data.points.length).fill(null);
  if(channel===0||channel===1)data.points.forEach((p,k)=>actual[k]=p[channel+1]);
  else if(channel>=4){
   const sum=new Float64Array(actual.length),count=new Uint32Array(actual.length);
   for(let d=keyDate(new Date(data.from*1000));d<=keyDate(new Date((data.to-1)*1000));d=shift(d,1)){
    if(job!==heatJob)return;
    for(const row of await extraRows(d)){const k=Math.floor((row[0]-1-data.from)/data.step);if(k>=0&&k<actual.length&&Number.isFinite(row[channel-3])){sum[k]+=row[channel-3];count[k]++}}
   }
   for(let k=0;k<actual.length;k++)if(count[k])actual[k]=sum[k]/count[k];
  }
  if(job===heatJob){history={data,actual};redrawHeat()}
 }catch(e){if(job===heatJob)el('heatTip').textContent=e.message}
}
function localStorageSafe(key){try{return localStorage.getItem(key)}catch{return null}}
window.renderHeat=renderHeat;window.redrawHeat=redrawHeat;
el('heatRange').onchange=renderHeat;
el('heatProbe').onchange=()=>{try{localStorage.setItem('tl.heatProbe',el('heatProbe').value)}catch{}renderHeat()};
['sollLine','istLine'].forEach((id,i)=>el(id).onclick=()=>{heatVisible[i]=!heatVisible[i];redrawHeat()});
const stored=localStorageSafe('tl.heating');
if(stored)try{
 const c=JSON.parse(stored);
 for(const id of ['design','maximum','power','bivalent','waterLimit','footAir','footWater','slope','shift'])if(Number.isFinite(c[id]))el(id).value=c[id];
 el('limitPreset').value=[15,12,10].includes(c.footAir)?String(c.footAir):'custom';
 el('bivSource').value=c.source==='water'?'water':'air';
 if(preview())applied=params();
}catch{}
form.onsubmit=e=>{
 e.preventDefault();if(!preview())return;
 applied=params();try{localStorage.setItem('tl.heating',JSON.stringify(applied))}catch{}
 showSwitch();el('heatFormula').textContent='Heizkurve übernommen (in diesem Browser gespeichert).';redrawHeat()
};
el('goHeat').onclick=()=>{showTab('analysis');el('heat').scrollIntoView()};
})();

// Online values are browser-side. The logger may be offline while the phone has mobile data.
const onlineSources=[],onlineEvents=[];
let onlineActive=null,onlineTimer,onlineLastResponse=0;
function onlineSummary(){
 const now=Date.now(),offline=navigator.onLine===false;
 const internet=offline?'offline':onlineLastResponse&&now-onlineLastResponse<2100000?'erreichbar':
  onlineSources.every(s=>s.errors)?'nicht erreichbar oder Abruf blockiert':'ungeprüft';
 const wifi=state.wifiConnected;
 $('onlineNetwork').textContent='Haus-WLAN (Logger) · '+(wifi==null?'unbekannt':wifi?'verbunden':'getrennt')+' | Internet (Browser) · '+internet+' | Internet (Logger) · '+({available:'erreichbar',unavailable:'nicht verfügbar',unknown:'nicht nachgewiesen'}[state.internetStatus]||'ungeprüft');
 for(const s of onlineSources){
  const next=!Number.isFinite(s.due)?'ausstehend':offline?'bei Netzwerkverbindung':s===onlineActive?'läuft':s.due<=now?'ausstehend':dateText(s.due/1000);
  $(s.status).textContent=[offline?'Offline':s===onlineActive?'Abruf läuft …':s.error||(s.last?'Erreichbar':'Warte auf Abruf'),
    'Letzter Abruf erfolgreich '+dateText(s.last/1000),'Nächster Versuch '+next].join(' · ');
  s.keys.forEach((key,i)=>{
   const item=s.rows[i],stamp=$(key+'Time');
   const stale=offline||s.errors>0||!s.confirmed||now/1000-item?.time>s.maxAge;
   $(key).textContent=item?fmt(item.value,s.precision[i]):'—';
   stamp.className=item&&stale?'old':'';
   stamp.textContent=item?(stale?'Veraltet · ':'')+dateText(item.time).slice(0,-3)+' Uhr':'Kein Wert';
  });
 }
 $('onlineDiagnostics').textContent=[$('onlineNetwork').textContent,...onlineSources.map(s=>s.name+' · '+s.duration+' ms · '+s.errors+' Fehlversuche · '+$(s.status).textContent),...onlineEvents.slice(-4)].join('\n');
}
function onlineJob(name,status,keys,precision,interval,maxAge,read){
 const s={name,status,keys,precision,interval,maxAge,read,rows:[],due:Infinity,errors:0,last:0,duration:0};
 onlineSources.push(s);
 return key=>{
  if(key!==s.key){
   Object.assign(s,{key,last:0,errors:0,error:'',duration:0,confirmed:false,rows:[]});
   try{
    const cache=JSON.parse(localStorage.getItem('tl.last.'+name));
    if(cache?.key===key&&cache.last>0&&cache.last<=Date.now()&&Array.isArray(cache.rows)){
     s.last=cache.last;s.rows=keys.map((_,i)=>validOnline(cache.rows[i])?cache.rows[i]:null);
    }
   }catch{}
   if(onlineActive===s)s.controller?.abort();
  }else if(onlineActive===s)return;
  s.due=0;runOnline();
 }
}
function validOnline(r){return Number.isFinite(r?.value)&&Number.isFinite(r.time)&&r.time>0&&r.time<=Date.now()/1000+600}
async function onlineRequest(url,s,html=false){
 if(navigator.onLine===false)throw Error('Offline');
 const c=new AbortController();if(s)s.controller=c;
 // Limit both waiting for response headers and consuming the body.
 let timer=setTimeout(()=>c.abort(),5000);
 try{
  const response=await fetch(url,{credentials:'omit',cache:'no-store',signal:c.signal,referrerPolicy:'no-referrer'});
  clearTimeout(timer);timer=setTimeout(()=>c.abort(),5000);
  if(s)onlineLastResponse=Date.now();
  if(!response.ok){c.abort();throw Error('HTTP '+response.status)}
  return html?await response.text():await response.json();
 }catch(e){
  if(/^HTTP \d{3}$/.test(e.message))throw e;
  throw Error(c.signal.aborted?'Zeitüberschreitung':e instanceof SyntaxError?'Ungültige Antwort':'Verbindungsfehler (Netz, DNS oder CORS)');
 }finally{clearTimeout(timer);if(s)s.controller=null}
}
async function runOnline(){
 clearTimeout(onlineTimer);onlineSummary();
 if(onlineActive||document.hidden||navigator.onLine===false)return;
 if(typeof otaActive!=='undefined'&&otaActive){onlineTimer=setTimeout(runOnline,5000);return}
 const eligible=onlineSources.filter(x=>window.deviceFeeds?.[x.name==='Fluss'?1:0]?.enabled!==false);
 if(!eligible.length)return;
 const s=eligible.reduce((a,b)=>a.due<=b.due?a:b);
 if(s.due>Date.now()){onlineTimer=setTimeout(runOnline,Math.min(60000,s.due-Date.now()));return}
 onlineActive=s;onlineSummary();
 const start=Date.now(),key=s.key;
 try{
  const rows=await s.read(s);
  if(key!==s.key)return;
  let received=0;
  s.keys.forEach((_,i)=>{if(validOnline(rows?.[i])){s.rows[i]=rows[i];received++}});
  if(received){
   s.last=Date.now();s.confirmed=true;
   try{localStorage.setItem('tl.last.'+s.name,JSON.stringify({key,last:s.last,rows:s.rows}))}catch{}
  }
  if(received!==s.keys.length)throw Error('Daten unvollständig');
  s.errors=0;s.error='';
 }catch(e){
  if(key!==s.key)return;
  s.errors++;
  s.error=/^(HTTP \d{3}|Zeitüberschreitung|Verbindungsfehler \(Netz, DNS oder CORS\)|Ungültige Antwort|Daten unvollständig)$/.test(e.message)?e.message:'Quelle nicht verfügbar';
 }finally{
  if(key===s.key){
   s.duration=Date.now()-start;
   s.due=Date.now()+(s.errors?Math.min(900000,30000*2**Math.min(5,s.errors-1)):s.interval);
   onlineEvents.push(dateText(Date.now()/1000)+' '+s.name+' '+(s.error||'OK')+' '+s.duration+' ms');
   if(onlineEvents.length>24)onlineEvents.shift();
  }
  onlineActive=null;runOnline();
 }
}
window.addEventListener('offline',()=>{onlineLastResponse=0;onlineActive?.controller?.abort();onlineSummary()});
window.addEventListener('online',()=>{for(const s of onlineSources)s.due=0;runOnline()});
document.addEventListener('visibilitychange',runOnline);

(()=>{
const stations=[
 ['Wiesent · Hollfeld','hollfeld-24240503'],
 ['Pegnitz · Güntersthal','guentersthal-24222002'],
 ['Regnitz · Pettstadt','pettstadt-24208806']
];
const pick=$('riverPick'),keys=['waterOnline','flowOnline','levelOnline'];
stations.forEach(([name,id])=>pick.add(new Option(name,id)));
try{const saved=localStorage.getItem('tl.river');if(stations.some(s=>s[1]===saved))pick.value=saved}catch{}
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

const metrics=['wassertemperatur','abfluss','wasserstand'];
const gateway=$('riverGateway');
try{gateway.value=localStorage.getItem('tl.riverGateway')||''}catch{}
gateway.onchange=()=>{
 try{
  if(gateway.value&&new URL(gateway.value).protocol!=='https:')throw Error('HTTPS erforderlich');
  localStorage.setItem('tl.riverGateway',gateway.value);
  loadRiver()
 }catch(e){$('riverStatus').textContent='Gültige HTTPS-Adresse eingeben.'}
};
const requestRiver=onlineJob('Fluss','riverStatus',keys,[1,3,0],900000,7200,async s=>{
 const id=pick.value,key=s.key;
 let rows=[];
 if(gateway.value){
  const base=new URL(gateway.value);
  if(base.protocol!=='https:'||base.username||base.password)throw Error('Ungültiger Datenserver');
  rows=await onlineRequest(new URL('river/'+id,base.href.replace(/\/?$/,'/')),s);
 }else for(const metric of metrics){
  if(key!==s.key)return;
  const url='https://www.gkd.bayern.de/de/fluesse/'+metric+'/regnitz/'+id+'/messwerte/tabelle';
  rows.push(parseRow(await onlineRequest(url,s,true)));
 }
 if(key===s.key&&validOnline(rows?.[0]))window.updateBivalence('water',$('riverTitle').textContent,rows[0].value,rows[0].time);
 return rows;
});
function loadRiver(){
 const id=pick.value;
 $('riverTitle').textContent=stations[pick.selectedIndex][0];
 window.updateBivalence('water',$('riverTitle').textContent);
 $('riverLink').href='https://www.gkd.bayern.de/de/fluesse/wassertemperatur/regnitz/'+id+'/messwerte';
 requestRiver(id);
}
pick.onchange=()=>{try{localStorage.setItem('tl.river',pick.value)}catch{}loadRiver()};
window.loadRiver=loadRiver;
})();

(()=>{
const pick=$('locationPick'),info=$('weatherNow'),search=$('searchInfo');
const places=[
 {name:'Wadendorf · Plankenfels',town:'Plankenfels',latitude:49.89746,longitude:11.32889},
 {name:'Bayreuth',latitude:49.945,longitude:11.57},
 {name:'Hollfeld',latitude:49.937,longitude:11.292},
 {name:'Berlin',latitude:52.52,longitude:13.41}
];
function add(p){
 let index=places.findIndex(x=>x.latitude===p.latitude&&x.longitude===p.longitude);
 if(index<0){index=places.length;places.push(p)}
 if(!pick.options[index])pick.add(new Option(p.name,index));
 return index
}
places.forEach(add);
try{
 const saved=JSON.parse(localStorage.getItem('tl.weather'));
 if(saved?.name&&Number.isFinite(saved.latitude)&&Number.isFinite(saved.longitude))pick.value=add(saved)
}catch{}
let weather=null,query=0;
const place=()=>places[pick.selectedIndex];
$('locationForm').onsubmit=async e=>{
 e.preventDefault();
 const q=++query,term=$('placeQuery').value.trim();
 search.textContent='Suche läuft …';
 try{
 const data=await onlineRequest('https://geocoding-api.open-meteo.com/v1/search?language=de&count=12&name='+encodeURIComponent(term));
 if(q!==query)return;
 const ids=(data.results||[]).map(r=>add({name:[r.name,r.admin3,r.admin1,r.country_code].filter(Boolean).join(' · '),town:r.name,latitude:r.latitude,longitude:r.longitude}));
 if(ids.length===1){pick.value=ids[0];load()}
 search.textContent=ids.length>1?'Mehrere Treffer. Bitte im Standortmenü auswählen.':ids.length?'Standort übernommen.':'Kein Treffer. Bitte Ortsnamen prüfen.'
 }catch{if(q===query)search.textContent='Ortssuche nicht erreichbar. Die gespeicherten Orte bleiben auswählbar.'}
};
const ids=['airOnline','humOnline','windOnline'];
function load(){
 const p=place();
 try{localStorage.setItem('tl.weather',JSON.stringify(p))}catch{}
 const slug=(p.town||p.name).toLowerCase().replaceAll('ä','ae').replaceAll('ö','oe').replaceAll('ü','ue').replaceAll('ß','ss').normalize('NFD').replace(/[\u0300-\u036f]/g,'').replace(/[^a-z0-9]+/g,'-').replace(/^-|-$/g,'');
 $('wo').href='https://www.wetteronline.de/'+(slug?'wetter/'+slug:'');
 $('weatherTitle').textContent='Wetter · '+p.name;
 window.updateBivalence('air',p.name);
 weather=null;update();
 requestWeather(p.latitude+','+p.longitude);
}
const requestWeather=onlineJob('Wetter','weatherNow',ids,[1,0,1],1800000,5400,async s=>{
 const p=place();
 const data=await onlineRequest('https://api.open-meteo.com/v1/forecast?'+new URLSearchParams({latitude:p.latitude,longitude:p.longitude,current:'temperature_2m,relative_humidity_2m,wind_speed_10m',hourly:'temperature_2m',forecast_days:5,timeformat:'unixtime'}),s);
 if(p!==place())return;
 const c=data.current,h=data.hourly,now=Date.now()/1000;
 if(!Number.isFinite(c.time)||Math.abs(c.time-now)>5400||!Number.isFinite(c.temperature_2m))throw Error('Daten veraltet oder unvollständig');
 const i=h.time.findIndex(t=>t>c.time);
 const temps=[c.temperature_2m];
 for(let k=1;k<=72;k++){
 const j=i+k,a=h.temperature_2m[j-1],b=h.temperature_2m[j],t=c.time+k*3600;
 if(!Number.isFinite(a)||!Number.isFinite(b)||h.time[j]-h.time[j-1]!==3600||t<h.time[j-1]||t>h.time[j])throw Error('Stundenwerte unvollständig');
 temps.push(a+(b-a)*(t-h.time[j-1])/3600)
 }
 weather={temps,time:c.time};
 window.updateBivalence('air',p.name,c.temperature_2m,c.time);
 update();
 return [c.temperature_2m,c.relative_humidity_2m,c.wind_speed_10m].map(value=>({value,time:c.time}));
});
function simulate(start,tau,temps){
 const points=[[0,start,temps[0]]];
 let w=start;
 for(let h=1;h<=72;h++){
 const air=(temps[h-1]+temps[h])/2;
 if(w!==null)w=air+(w-air)*Math.exp(-1/tau);
 if(w<=0)w=null; points.push([h,w,temps[h]]);
 }
 return points
}
function update(){if(!$('analysis').hidden)predict()}
window.coolingForecast=()=>{
 if(!$('startWater').dataset.edited&&Number.isFinite(state.water))$('startWater').value=state.water;
 if(!$('timeConstant').dataset.edited&&Number.isFinite(state.k)&&state.k>0)$('timeConstant').value=1/state.k;
 const manual=$('airSource').value==='manual',start=$('startWater').valueAsNumber,tau=$('timeConstant').valueAsNumber,air=$('scenario').valueAsNumber;
 $('fixedAir').hidden=!manual;
 const note=$('modelInfo'),canvas=$('forecast'),box=$('forecastResult'),heat=$('heating');
 canvas.hidden=$('coolLegend').hidden=true;box.replaceChildren();heat.textContent='Für die Berechnung fehlen Eingaben.';forecastSeries=null;
 if(!manual&&(!weather||Math.abs(Date.now()/1000-weather.time)>5400)){note.textContent=info.textContent+' Für die Rechnung werden 72 aktuelle Stundenwerte benötigt.';return}
 if(!(start>0&&start<=100&&tau>=0.1&&tau<=100000)||manual&&!Number.isFinite(air)){note.textContent='Bitte eine Starttemperatur über 0 bis 100 °C, eine positive Zeitkonstante ab 0,1 h und gültige Außenluftwerte angeben.';return}
 const temps=manual?Array(73).fill(air):weather.temps;
 const points=simulate(start,tau,temps);
 note.textContent=(manual?'Konstant '+fmt(air,1)+' °C':place().name+' · ab '+dateText(weather.time)+' Uhr (Berlin)')+' · Beispielrechnung ohne Heizung';
 canvas.hidden=$('coolLegend').hidden=false;
 $('waterKey').style.color=lineColor(0);$('airKey').style.color=lineColor(1);
 forecastSeries={from:0,to:72,points};draw(canvas,forecastSeries,true);
 const rows=[12,24,48,72].map(h=>['Nach '+h+' h',points[h][1]===null?'Modellgrenze erreicht':fmt(points[h][1],1)+' °C']);
 const threshold=state.waterCritical??2,hit=points.findIndex(p=>p[1]===null||p[1]<=threshold);
 rows.push(['Schwelle '+fmt(threshold,1)+' °C',hit<0?'In 72 h nicht erreicht':hit===0?'Bereits erreicht':'Innerhalb von '+hit+' h']);
 table(box,rows);
 const H=1.163*state.volume/tau;
 if(H>0&&Number.isFinite(state.target)){
 const energy=temps.slice(1,25).reduce((s,t,i)=>s+H*Math.max(0,state.target-(temps[i]+t)/2),0);
 const results=[['Speicher',fmt(state.volume,2)+' m³'],['Solltemperatur halten',fmt(state.target,1)+' °C'],['Wärmeverlustkoeffizient',fmt(H*1000,1)+' W/K'],['Wärmebedarf für 24 h',fmt(energy,2)+' kWh']];
 if(state.cop>0)results.push(['Strombedarf bei COP '+fmt(state.cop,1),fmt(energy/state.cop,2)+' kWh']);
 table(heat,results)
 }
};
pick.onchange=()=>{query++;search.textContent='';load()};
$('retryWeather').onclick=load;
$('refreshAll').onclick=()=>{load();window.loadRiver()};
$('editOnline').onclick=()=>{showTab('settings');openPanel('online')};
$('backOnline').onclick=()=>{showTab('dash');$('weatherPanel').scrollIntoView()};
$('airSource').onchange=update;
$('goCooling').onclick=()=>{showTab('analysis');$('cooling').scrollIntoView()};
for(const key of ['startWater','timeConstant'])$(key).oninput=()=>$(key).dataset.edited='1';
load();window.loadRiver();
})();

refresh();

;(()=>{
const el=id=>document.getElementById(id);
let paused=false,cursor=0,lines=[];
function draw(){
 const box=el('tlLog');
 box.textContent=lines.filter(x=>!el('tlFilter').checked||/fehl|warn|alarm|reset|abbruch|überschrieben|getrennt/i.test(x)).join('\n');
 box.scrollTop=box.scrollHeight;
}
el('tlPause').onclick=()=>{paused=!paused;el('tlPause').textContent=paused?'Fortsetzen':'Pause'};
el('tlFilter').onchange=draw;
async function poll(){
 let timer;
 try{
  if(paused||document.hidden||el('system').hidden)return;
  const c=new AbortController();timer=setTimeout(()=>c.abort(),5000);
  const r=await fetch('/api/live?after='+cursor,{cache:'no-store',signal:c.signal});
  if(!r.ok)throw Error();
  const [info,...rows]=(await r.text()).split('\n');
  if(paused)return;
  el('tlInfo').textContent=info;
  for(const row of rows)if(/^\d+ /.test(row)){cursor=parseInt(row,10);lines.push(row.slice(row.indexOf(' ')+1))}
  lines=lines.slice(-200);draw();
 }catch{el('tlInfo').textContent='Diagnose unterbrochen – neuer Versuch folgt.'}
 finally{clearTimeout(timer);setTimeout(poll,3000)}
}
setTimeout(poll,1000);
})();
function showMode(){
 $('modeStatus').textContent=otaActive?' · '+window.modeVia+' · '+(otaSending?'Upload läuft':Math.max(0,Math.ceil((window.modeUntil-Date.now())/1000))+' s bis zum automatischen Ende'):'';
}
setInterval(()=>{showMode();if(otaActive&&!otaSending)refreshReadiness()},1000);
(()=>{
 let initialized=false;
 const date=t=>t?new Date(t*1000).toLocaleString('de-DE'):'–';
 async function refresh(body){
  if(otaActive||(!body&&document.hidden))return;
  try{
   const r=await api('/api/feeds',body);
   if(!r.feeds?.length)return;
   window.deviceFeeds=r.feeds;
   if(!initialized){
    $('fLat').value=r.lat;$('fLon').value=r.lon;$('fStation').selectedIndex=r.station;
    $('fAir').checked=r.feeds[0].enabled;$('fRiver').checked=r.feeds[1].enabled;
    initialized=true;$('fSave').disabled=false;
   }
   $('feedRows').replaceChildren(...r.feeds.map((f,i)=>{
    const row=document.createElement('p'), age=Math.max(0,Math.floor((Date.now()/1000-f.time)/60));
    const status=({'-1':'Netz oder TLS prüfen','-2':'Speicher knapp','-3':'Datenformat unbekannt','-4':'Archiv nicht beschreibbar'})[f.code]||(f.code===200?'Abruf erfolgreich':f.code?'HTTP '+f.code:r.ready?'Warte auf WLAN, Uhrzeit und Speicher':'Dienst gestoppt');
    row.textContent=(i?'GKD · '+$('fStation').options[r.station].text:'Open-Meteo')+' · '+(!f.enabled?'deaktiviert':(Number.isFinite(f.value)?f.value.toFixed(1)+' °C · '+date(f.time)+' · '+(age>90||f.failures?'veraltet · ':'')+age+' min':'Noch kein Wert')+' · '+status+' · Letzter Erfolg '+date(f.success));
    return row;
   }));
   if(body){$('fStatus').textContent='Gespeichert';runOnline()}
  }catch(e){if(body)$('fStatus').textContent=e.message;else $('feedRows').textContent='Logger-Status nicht erreichbar'}
 }
 $('fSave').onclick=()=>{
  if($('fLat').reportValidity()&&$('fLon').reportValidity())refresh({lat:$('fLat').valueAsNumber,lon:$('fLon').valueAsNumber,weather:$('fAir').checked,river:$('fRiver').checked,station:$('fStation').selectedIndex});
 };
 refresh();setInterval(()=>refresh(),30000);
})();
</script></body></html>)TLHTML";
