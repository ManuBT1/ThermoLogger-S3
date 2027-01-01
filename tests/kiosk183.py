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
