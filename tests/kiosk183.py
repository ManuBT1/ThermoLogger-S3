"""Isolated browser test of public page, masked groups and history request."""
import os
from pathlib import Path
from playwright.sync_api import sync_playwright, expect
html=Path('include/public_dashboard.h').read_text().split('R"PAGE(')[1].split(')PAGE"')[0]
data=dict(combined=True,epoch=1800000000,rows=[
 dict(id=10,label='Raumtemperatur',value=0,unit='°C'),
 dict(id=11,label='Luftfeuchte',value=55,unit='%'),
 dict(id=18,label='Wetter',unit='°C')])
calls=[]
def mock(route):
    url=route.request.url
    calls.append(url)
    if url.endswith('/api/public'):
        return route.fulfill(json=data)
    if url.endswith('/api/public/history?id=11'):
        return route.fulfill(json={'points':[[1799996000,54],[1799999600,55]]})
    assert url=='http://logger.test/'
    route.fulfill(content_type='text/html;charset=utf-8',body=html)
with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path=os.environ.get('CHROMIUM'),args=['--no-sandbox'])
    p=browser.new_page(viewport={'width':390,'height':844})
    p.route('**/*',mock)
    p.goto('http://logger.test/')
    p.set_default_timeout(3000)
    expect(p.locator('#values article')).to_have_count(2)
    expect(p.locator('#values button')).to_have_count(3)
    expect(p.locator('#values')).to_contain_text('0,0 °C')
    expect(p.locator('#values')).to_contain_text('–')
    p.locator('#values button').nth(1).click()
    expect(p.locator('#range')).to_contain_text('Min 54')
    data['combined']=False
    p.evaluate('refresh()')
    expect(p.locator('#values article')).to_have_count(3)
    data['rows']=[]
    p.evaluate('refresh()')
    expect(p.locator('#history')).to_be_hidden()
    assert not any('/admin' in c for c in calls)
    browser.close()

# Exercise the real administrator form and the data sent to its protected endpoint.
admin=Path('include/web_ui.h').read_text().split('R"TLHTML(')[1].split(')TLHTML"')[0]
preferences=dict(combined=True,rows=[dict(name='',label='Messwert '+str(i),unit='°C',color=0,show=i<2) for i in range(20)])
feed_changes=[]
def mock_admin(route):
    url=route.request.url
    if url=='http://logger.test/admin':
        return route.fulfill(content_type='text/html;charset=utf-8',body=admin)
    if url.endswith('/api/feeds'):
        if route.request.method=='POST':
            feed_changes.append(route.request.post_data_json)
        return route.fulfill(json=dict(ready=True,station=0,lat=49.89746,lon=11.32889,
            feeds=[dict(enabled=True,value=0,code=200,time=1700000000,success=1700000000),dict(enabled=False)]))
    if url.endswith('/api/kiosk'):
        if route.request.method=='POST':
            change=route.request.post_data_json
            preferences['combined']=change['combined']
            for row,values in zip(preferences['rows'],change['rows']):
                row.update(values)
        return route.fulfill(json=preferences)
    route.fulfill(json=dict(epoch=1800000000,day='2027-01-15',channels=[None]*14,alarms=[],probes=['']*6))
with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path=os.environ.get('CHROMIUM'),args=['--no-sandbox'])
    p=browser.new_page(viewport={'width':390,'height':844})
    p.route('**/*',mock_admin)
    p.goto('http://logger.test/admin')
    p.set_default_timeout(4000)
    p.evaluate("document.getElementById('sensors').hidden=false;document.getElementById('channelPrefs').parentElement.open=true")
    rows=p.locator('#channelRows > div')
    expect(rows).to_have_count(20)
    p.locator('#combinedChannels').uncheck()
    rows.nth(18).locator('[type=checkbox]').check()
    rows.nth(11).locator('[type=text]').fill('Raumfeuchte')
    p.locator('#channelPrefs button').click()
    expect(p.locator('#channelNote')).to_contain_text('gespeichert')
    assert not preferences['combined'] and preferences['rows'][18]['show']
    assert preferences['rows'][11]['name']=='Raumfeuchte'
    expect(p.locator('#feedRows')).to_contain_text('veraltet')
    expect(p.locator('#feedRows')).to_contain_text('0 °C')
    p.evaluate("document.getElementById('fRiver').click();document.getElementById('fSave').click()")
    expect(p.locator('#fStatus')).to_have_text('Gespeichert')
    assert feed_changes==[dict(weather=True,river=True,station=0,lat=49.89746,lon=11.32889)]
    browser.close()
