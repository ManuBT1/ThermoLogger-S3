"""Embedded settings UI against deterministic responses. No device credentials."""
import os
from pathlib import Path
from playwright.sync_api import sync_playwright, expect
html=Path('include/web_ui.h').read_text().split('R"TLHTML(')[1].split(')TLHTML"')[0]
wifi=dict(state='idle',verified=True,verifiedAt=1797807600,passwordSet=True,connected=True,ssid='Testnetz',mode='both')
config=dict(name='ThermoLogger',ssid='Testnetz',mode='both',extraSensors=[dict(name='')]*6)
requests=[]
def mock(r):
    url=r.request.url
    if '/api/' not in url:
        return r.fulfill(content_type='text/html; charset=utf-8',body=html)
    if r.request.method=='POST':
        requests.append(r.request.post_data_json)
        if url.endswith('/wifi'):
            if requests[-1]['wifiPass']=='12345678':
                wifi.update(state='failed',error='Prüfung fehlgeschlagen')
            else:
                wifi.update(state='ok',ssid=requests[-1]['ssid'])
            return r.fulfill(status=202,json={'state':'pending'})
    data={'wifi':wifi,'config':config,'status':dict(name='ThermoLogger',sd=True,epoch=1797807600,day='2026-12-21',alarms=[],probes=['']*6,channels=[None]*14,version='1.8.2',wifiConnected=True)}
    r.fulfill(json=data.get(url.split('/')[-1],{}))
with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path=os.environ.get('CHROMIUM'),args=['--no-sandbox'])
    p=browser.new_page(viewport={'width':390,'height':844},has_touch=True,is_mobile=True)
    p.route('**/*',mock)
    p.set_default_timeout(4000)
    p.goto('http://logger.test/')
    p.evaluate("showTab('settings')")
    expect(p.locator('#settingsSave')).to_be_enabled()
    panels=p.locator('.settingPanel')
    expect(panels).to_have_count(9)
    expect(p.locator('.settingPanel[open]')).to_have_count(0)
    for panel in panels.all():
        panel.locator(':scope > summary').click()
        assert p.evaluate("document.body.scrollWidth <= innerWidth")
        panel.locator(':scope > summary').click()
    if os.environ.get('PREVIEW'):
        p.locator('#settings').screenshot(path=os.environ['PREVIEW']+'.overview.png',style='#settingsActions{position:static}')
    p.evaluate("openPanel('wifi')")
    field=p.locator('#cfg_wifiPass')
    expect(field).to_have_value('')
    expect(field).to_have_attribute('placeholder','********')
    expect(p.locator('#wifiVerified')).to_contain_text('✓')
    for theme in range(2):
        p.locator('#themeSwitch').click()
        assert p.evaluate('document.body.scrollWidth <= innerWidth')
    if os.environ.get('PREVIEW'):
        p.locator('#tipsOn').uncheck()
        p.locator('#panel_wifi').screenshot(path=os.environ['PREVIEW'],style='#settingsActions{position:static}')
    field.fill('12345678')
    p.locator('.showWifi').click()
    expect(field).to_have_attribute('type','text')
    p.locator('#panel_wifi > summary').click()
    p.locator('#panel_wifi > summary').click()
    expect(field).to_have_attribute('type','password')
    expect(field).to_have_value('12345678')
    p.locator('#checkWifi').click()
    expect(p.locator('#wifiResult')).to_contain_text('fehlgeschlagen')
    field.fill('  Testnetz  ')
    p.locator('#checkWifi').click()
    expect(field).to_have_value('')
    assert requests[-1]['wifiPass']=='  Testnetz  '
    p.evaluate("""for(const input of document.querySelectorAll('#fields input[type=number]'))input.value=input.min""")
    p.locator('#settingsSave').click()
    expect(p.locator('#settingsSaveState')).to_contain_text('gespeichert')
    assert 'wifiPass' not in requests[-1] and 'ssid' not in requests[-1]
    p.evaluate("document.getElementById('cfg_measure').value='0'")
    p.locator('#settingsSave').click()
    expect(p.locator('#panel_sensors')).to_have_attribute('open','')
    browser.close()
