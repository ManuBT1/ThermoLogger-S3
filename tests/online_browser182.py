"""Simulate successful, offline and failed online requests in the embedded dashboard."""
from pathlib import Path
import os, time
from playwright.sync_api import sync_playwright, expect
html = Path('include/web_ui.h').read_text().split('R"TLHTML(')[1].split(')TLHTML"')[0]
now = int(time.time())
external = []
failure = False

def mock(route):
    url = route.request.url
    if url.startswith('http://logger.test/'):
        if '/api/' not in url:
            return route.fulfill(content_type='text/html; charset=utf-8', body=html)
        return route.fulfill(json={'epoch':now,'day':'2026-12-21','wifiConnected':True,'channels':[None]*14,'alarms':[]})
    external.append(url)
    headers = {'Access-Control-Allow-Origin':'*'}
    if failure:
        return route.fulfill(status=503, headers=headers)
    if 'open-meteo.com' in url:
        return route.fulfill(headers=headers, json={
            'current':dict(temperature_2m=0, time=now, relative_humidity_2m=80, wind_speed_10m=9),
            'hourly':dict(time=[now+3600*i for i in range(90)], temperature_2m=[1]*90)})
    return route.fulfill(headers=headers, json=[dict(value=n,time=now) for n in (6,2,47)])

with sync_playwright() as pw:
    browser = pw.chromium.launch(executable_path=os.environ.get('CHROMIUM'),args=['--no-sandbox'])
    p = browser.new_page(viewport={'width':390,'height':844})
    errors = []
    p.on('pageerror',lambda e: errors.append(e.stack))
    p.route('**/*',mock)
    p.add_init_script("localStorage.setItem('tl.riverGateway','https://gateway.test/')")
    p.goto('http://logger.test/')
    expect(p.locator('#waterOnline')).to_have_text('6,0')
    expect(p.locator('#airOnline')).to_have_text('0,0')
    expect(p.locator('#onlineNetwork')).to_contain_text('erreichbar')
    assert len(external)==2
    p.evaluate("Object.defineProperty(navigator,'onLine',{configurable:true,value:false});window.dispatchEvent(new Event('offline'))")
    p.locator('#refreshAll').click()
    expect(p.locator('#airOnlineTime')).to_contain_text('Veraltet')
    expect(p.locator('#onlineNetwork')).to_contain_text('offline')
    assert len(external)==2
    failure=True
    p.evaluate("delete navigator.onLine;window.dispatchEvent(new Event('online'))")
    expect(p.locator('#riverStatus')).to_contain_text('HTTP 503')
    expect(p.locator('#weatherNow')).to_contain_text('HTTP 503')
    expect(p.locator('#waterOnline')).to_have_text('6,0')
    failure=False
    p.locator('#refreshAll').click()
    expect(p.locator('#riverStatus')).to_contain_text('Erreichbar')
    expect(p.locator('#airOnlineTime')).not_to_contain_text('Veraltet')
    assert not errors,errors
    browser.close()
    print('Browser mock: zero reading, offline, retained data, HTTP 503 and recovery passed')
