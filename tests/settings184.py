"""Simulated firmware responses with actual embedded UI; no radio or flash."""
import base64, os, json
from pathlib import Path
from playwright.sync_api import sync_playwright, expect
html=Path('include/web_ui.h').read_text().split('R"TLHTML(')[1].split(')TLHTML"')[0]
wifi=dict(state='idle',verified=True,verifiedAt=1797807600,passwordSet=True,connected=True,ssid='Testnetz',mode='both',ipMode='dhcp',staIP='192.168.40.10',staGateway='192.168.40.1')
config=dict(name='ThermoLogger',ssid='Testnetz',mode='both',ipMode='dhcp',extraSensors=[dict(name='')]*6)
calls=[]
received=bytearray()
ready=dict(paused=False,pending=False,safeWebOtaReady=True,firmware='1.8.4',boot=3,remaining=120,via='Access Point',snapshotComplete=True,rollbackVersion='1.8.3')
steps=[dict(id=i,label='Schritt '+str(i),status='error' if i==7 else 'ok' if i<7 else 'unknown',result='DHCP-Server antwortet nicht' if i==7 else 'Test',help='DHCP-Server überprüfen' if i==7 else '') for i in range(1,14)]
def mock(r):
    url=r.request.url
    if '/api/' not in url:
        return r.fulfill(content_type='text/html; charset=utf-8',body=html)
    path=url.split('/api/')[1].split('?')[0]
    if r.request.method=='POST':
        body=r.request.post_data_json
        calls.append((path,body))
        if path=='wifi':
            if body.get('ip')=='192.168.4.10':return r.fulfill(status=400,body='Subnetzkonflikt')
            wifi.update(body);wifi.pop('wifiPass',None);wifi.update(state='ok')
        if path=='ota/mode':ready.update(paused=body['enable'])
        if path=='ota/begin':return r.fulfill(json={'id':'test-id','received':0,'total':body['size'],'chunkSize':4096})
        if path=='ota/chunk':
            assert body['id']=='test-id' and body['offset']==len(received)
            received.extend(base64.b64decode(body['data'],validate=True))
            return r.fulfill(json={'received':len(received),'total':9000})
        if path=='ota/finish':
            assert body['id']=='test-id'
            return r.fulfill(status=400,body='Prüfsumme falsch (Simulation)')
        return r.fulfill(json={})
    data={'wifi':wifi,'config':config,'wifi/diagnose':dict(state='complete',steps=steps),'wifi/scan':dict(busy=False,nets=[dict(ssid='Testnetz',db=-57,security='WPA2',ch=6,linked=True)]),'status':dict(name='ThermoLogger',sd=True,epoch=1797807600,day='2026-12-21',alarms=[],probes=['']*6,channels=[None]*14,version='1.8.4',wifiConnected=True),'ota/readiness':ready,'system':dict(hardware=dict(model='ESP32-S3',psramPresent=False),memory=dict(heapFreeBytes=123456),network=dict(connected=True),events=[dict(level='warn',message='Hinweis')])}
    if path=='system/report':
        return r.fulfill(content_type='application/json',headers={'Content-Disposition':'attachment; filename="test-system.json"'},json={'firmware':'1.8.4','redacted':True})
    r.fulfill(json=data.get(path,{}))
with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path=os.environ.get('CHROMIUM'),args=['--no-sandbox'])
    p=browser.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True,accept_downloads=True)
    p.route('**/*',mock);p.set_default_timeout(6000);p.on('dialog',lambda dialog:dialog.accept())
    p.goto('http://logger.test/');p.evaluate("showTab('settings')")
    expect(p.locator('#settingsSave')).to_be_enabled();p.evaluate("openPanel('wifi')")
    p.locator('#panel_wifi details').filter(has_text='IP-Konfiguration').locator(':scope > summary').click()
    expect(p.locator('#wifiStatic')).to_be_hidden()
    p.locator('#wifiIpMode').select_option('static')
    for k,v in [('ip','192.168.4.10'),('gateway','192.168.4.1'),('mask','255.255.255.0'),('dns1','1.1.1.1')]:p.locator('#wifi_'+k).fill(v)
    p.locator('#checkWifi').click()
    expect(p.locator('#wifiResult')).to_contain_text('Subnetzkonflikt')
    p.locator('#wifi_ip').fill('192.168.40.10');p.locator('#wifi_gateway').fill('192.168.40.1');p.locator('#checkWifi').click()
    expect(p.locator('#wifiResult')).to_contain_text('gespeichert')
    p.locator('#panel_wifi details').filter(has_text='WLAN-Verbindungsassistent').locator(':scope > summary').click()
    p.locator('#diagnoseWifi').click()
    expect(p.locator('#wifiDiagSteps')).to_contain_text('DHCP-Server überprüfen')
    for _ in range(2):
        p.locator('#themeSwitch').click()
        assert p.evaluate('document.body.scrollWidth <= innerWidth')
    p.evaluate("showTab('system')")
    p.locator('#system184Refresh').click()
    p.locator('#system184 details').filter(has_text='Hardwareinformationen').locator('summary').click()
    expect(p.locator('#system184')).to_contain_text('ESP32-S3')
    with p.expect_download() as dl:p.locator('#saveDiagnosis').click()
    assert dl.value.suggested_filename=='test-system.json'
    assert json.loads(Path(dl.value.path()).read_text())=={'firmware':'1.8.4','redacted':True}
    p.evaluate("showTab('settings')")
    p.evaluate("openPanel('update')")
    p.locator('#otaMode').click()
    expect(p.locator('#otaMode')).to_contain_text('beenden')
    p.locator('#image').set_input_files({'name':'test.bin','mimeType':'application/octet-stream','buffer':bytes(9000)})
    p.locator('#checksum').fill('a'*64)
    p.locator('#install').click()
    expect(p.locator('#otaInfo')).to_contain_text('Prüfsumme falsch')
    expect(p.locator('#install')).to_be_enabled()
    assert len(received)==9000 and ready['paused']==False
    browser.close()
print('1.8.4 mobile UI simulation: IP mode, conflict, verification, diagnostic, report, OTA chunks and error recovery')
