"""Playwright touch tests against the embedded dashboard and deterministic API responses."""
import math
import os
from pathlib import Path
from playwright.sync_api import sync_playwright, expect

html=(Path(__file__).resolve().parents[1]/'include/web_ui.h').read_text().split('R"TLHTML(')[1].split(')TLHTML"')[0]
start=1797807600
status=dict(name='ThermoLogger',sd=True,epoch=start+86000,day='2026-12-21',waterName='Wasser',airName='Außenluft',
            water=12,air=4,alarms=[],probes=['Vorlauf','','','','',''],channels=[10]*14,dhtIn=True,
            inside='Innen',humidityEnabled=True,sht=True)
points=[[start+i*600+300,12+2*math.cos(i/25),6-3*math.sin(i/23),62+4*math.cos(i/17)] for i in range(144)]
rows='epoch;ds1;ds2;ds3;ds4;ds5;ds6;t;rh;dew;abs;t;rh;dew;abs\n'+''.join(
    f'{start+(i+1)*600};{15+2*math.sin(i/9)};;;;;;20;{53+4*math.cos(i/16)};9;8;;;;\n' for i in range(144))
downloads=[]
requests=[]
config=dict(waterName='Vorlauf',airName='Außen',offW=1.5,extraSensors=[dict(rom='',bus=0,enabled=False,offset=0,name='') for i in range(6)])
sensors=dict(waterRom='2800000000000001',airRom='2800000000000002',found=[dict(rom='2800000000000003',pin=4,bus=0,online=True,value=16.5)])
def mock(route):
    url=route.request.url
    if '/api/' not in url:
        return route.fulfill(content_type='text/html; charset=utf-8',body=html)
    if 'date=replacements' in url:
        return route.fulfill(content_type='text/csv',body=f'header\n{start+1234};1;1;2800000000000004;2800000000000001\n')
    if '/api/sensors/replace' in url:
        requests.append(route.request.post_data_json)
        config.update(waterRom=requests[-1]['to'],offW=0)
        return route.fulfill(json={'saved':True})
    if '/api/download' in url:
        downloads.append(url)
        return route.fulfill(content_type='text/csv',body=rows if 'extra=1' in url else 'epoch;interval;w;a;wl;wh;al;ah;rh;dew\n'+str(start+600)+';10;12;6;;;;;67;4\n')
    data={'sensors':sensors,'config':config,'status':status,'rtc':{'good':True},'history':{'from':start,'to':start+86400,'step':600,'points':points}}
    route.fulfill(json=data.get(url.split('/')[-1].split('?')[0],{}))

with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path=os.environ.get('CHROMIUM'),args=['--no-sandbox'])
    p=browser.new_page(viewport={'width':390,'height':844},locale="de-DE",has_touch=True,is_mobile=True)
    errors=[]
    p.on('pageerror',lambda e: errors.append(str(e)))
    p.route('**/*',mock)
    p.goto('http://logger.test/')
    p.set_default_timeout(4000)
    legend=p.locator('#legend button')
    expect(legend).to_have_count(2)
    expect(legend.first).to_contain_text('Wasser · 12,00 °C')
    expect(p.locator('#additional small')).to_contain_text('Fühler 1 ersetzt')
    status['water']=0
    p.evaluate('refresh()')
    expect(legend.first).to_contain_text('0,00 °C')
    p.locator('#moreCharts').tap()
    for i in [2,4,11,13]:
        p.locator(f'#curveOptions input[value="{i}"]').check()
    p.locator('#applyCurves').tap()
    expect(legend).to_have_count(6)
    p.wait_for_function('series.extra?.[4][0]===15 && series.extra[2][0]===66')
    expect(p.locator('#additional canvas')).to_have_count(0)
    expect(p.locator('#axisInfo')).to_have_text('Links: Temperatur (°C) · Rechts: relative Luftfeuchte (%) · Rechts: g/m³')
    assert len(downloads)==1
    before=p.locator('#chart').evaluate('c=>c.toDataURL()')
    legend.nth(1).tap()
    expect(legend.nth(1)).to_have_attribute('aria-pressed','false')
    assert before!=p.locator('#chart').evaluate('c=>c.toDataURL()')
    if os.getenv('CURVE_SCREENSHOT'):
        p.wait_for_timeout(450)
        p.locator('#dash article').last.screenshot(path=os.environ['CURVE_SCREENSHOT'])
    legend.nth(1).tap()
    assert before==p.locator('#chart').evaluate('c=>c.toDataURL()')
    assert len(downloads)==1
    for i in range(6):
        legend.nth(i).tap()
    assert p.evaluate("document.getElementById('chart').onpointermove===null")
    legend.nth(3).tap()
    p.locator('#dateButton').tap()
    p.locator('#fromTime').select_option('06:15')
    p.locator('#loadChart').tap()
    p.wait_for_function('series && series.points.length > 0')
    p.set_viewport_size({'width':844,'height':390})
    expect(legend.nth(3)).to_have_attribute('aria-pressed','true')
    expect(legend.nth(1)).to_have_attribute('aria-pressed','false')
    assert p.evaluate('series.points[0][1]===14')
    p.locator('#moreCharts').tap()
    p.locator('#cancelCurves').tap()
    expect(p.locator('#curvePicker')).to_be_hidden()
    p.locator('#dashSensors').click()
    expect(p.locator('#sensorCards h2').first).to_have_text('Fühler 1')
    p.on('dialog',lambda dialog:dialog.accept())
    p.locator('#sensorCards summary').first.click()
    p.locator('#sensorCards details button').first.click()
    expect(p.locator('#sensor_water_offset')).to_have_value('0')
    assert requests==[dict(number=1,**{'from':sensors['waterRom']},to=sensors['found'][0]['rom'])]
    status['sd']=False
    p.reload()
    expect(legend.first).to_contain_text('0,00 °C')
    assert not errors,errors
    browser.close()
    print('Touch selection, overlaid curves, independent legend toggles, time change and rotation OK')
