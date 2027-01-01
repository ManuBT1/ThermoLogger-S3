#!/usr/bin/env python3
"""Normalize downloaded, unmodified Deutscher Wetterdienst CDC archives.
Historical overlaps take priority; missing sentinel -999 -> NA, never zero.
No imputation. Run from any path using Python 3 + pandas.
"""
import io, pathlib, hashlib, zipfile
import pandas as pd
import numpy as np
ROOT=pathlib.Path(__file__).resolve().parent
RAW=ROOT/'dwd_raw'
T_STATIONS=['00320','00282','01721']
P_STATIONS=['04801','05034','00227','06195','00320']
START='2012-01-01'
END='2026-12-31'
HOUR=pd.date_range(START,END+' 23:00:00',freq='h',tz='UTC',name='timestamp_utc')
DAY=pd.date_range(START,END,freq='D',name='date_dwd')
REPORT=[]

def read_series(product, station, fields, idx):
    ds=[]
    for tag in ['recent','historical']:
        glob=f'*_{product}_{station}_*'+('_hist.zip' if tag=='historical' else 'akt.zip')
        files=list(RAW.glob(glob))
        assert len(files)==1, (product,station,tag,files)
        with zipfile.ZipFile(files[0]) as z:
            name=next(n for n in z.namelist() if n.startswith('produkt_'))
            d=pd.read_csv(io.BytesIO(z.read(name)),sep=';',encoding='latin-1',dtype={'MESS_DATUM':str},skipinitialspace=True)
        d.columns=d.columns.str.strip()
        assert d['STATIONS_ID'].astype(int).eq(int(station)).all()
        timestamp=pd.to_datetime(d['MESS_DATUM'],format='%Y%m%d' if product=='KL' else '%Y%m%d%H',utc=product!='KL')
        d=d.set_index(timestamp)[list(fields)].rename(columns=fields).replace(-999,np.nan)
        d=d.loc[~d.index.duplicated(keep='last')]
        d['source_archive']=tag
        ds.append(d)
    ## Priority to historical even if missing; no artificial filling of historical gaps.
    d=pd.concat(ds).sort_index(kind='stable');d=d.loc[~d.index.duplicated(keep='last')].reindex(idx)
    # retain quality codes/status, and report measurement completeness by period and station
    for col in fields.values():
        if col.startswith('qn_') or col.endswith('_indicator') or col.endswith('_code'): continue
        s=d[col]; hist=s.loc[:'2025-12-31']; recent=s.loc['2026-01-01':]
        REPORT.append(dict(product=product,station_id=station,variable=col,expected_rows=len(s),valid_rows=int(s.notna().sum()),coverage_pct=round(s.notna().mean()*100,3),historical_2012_2025_pct=round(hist.notna().mean()*100,3),recent_2026_pct=round(recent.notna().mean()*100,3),first_valid=str(s.first_valid_index() or ''),last_valid=str(s.last_valid_index() or ''),min=s.min(),max=s.max()))
    return d.add_suffix('_'+station)

T={'TT_TU':'air_temp_c','RF_TU':'relative_humidity_pct','QN_9':'qn_tu'}
P={'R1':'precip_mm','RS_IND':'precip_indicator','WRTR':'precip_form_code','QN_8':'qn_rr'}
K={'TMK':'air_temp_mean_c','TXK':'air_temp_max_c','TNK':'air_temp_min_c','TGK':'ground_temp_min_c','UPM':'relative_humidity_pct','RSK':'precip_mm','RSKF':'precip_form_code','SDK':'sunshine_h','SHK_TAG':'snow_depth_cm','FM':'wind_speed_mps','FX':'wind_gust_mps','NM':'cloud_cover_oktas','VPM':'vapour_pressure_hpa','PM':'station_pressure_hpa','QN_3':'qn_wind','QN_4':'qn_climate'}
parts=[]
for station in T_STATIONS:
    d=read_series('TU',station,T,HOUR).rename(columns={f'source_archive_{station}':f'tu_archive_{station}'});parts.append(d)
for station in P_STATIONS:
    d=read_series('RR',station,P,HOUR).rename(columns={f'source_archive_{station}':f'rr_archive_{station}'});parts.append(d)
hourly=pd.concat(parts,axis=1)
assert len(hourly)==len(HOUR) and hourly.index.is_unique and hourly.columns.is_unique
hourly.to_csv(ROOT/'dwd_hourly.csv',na_rep='',date_format='%Y-%m-%dT%H:%M:%SZ',float_format='%.4g')
# Strict UTC-day aggregations (not original DWD climate-day observations).
daily=pd.DataFrame(index=pd.date_range(START,END,freq='D',tz='UTC',name='date_utc'))
for station in T_STATIONS:
    s=hourly[f'air_temp_c_{station}'];g=s.resample('D');cnt=g.count();daily[f'air_temp_valid_hours_{station}']=cnt
    for v in ['mean','min','max']:
        daily[f'air_temp_{v}_c_{station}']=getattr(g,v)().where(cnt==24)
    s=hourly[f'relative_humidity_pct_{station}'];g=s.resample('D');cnt=g.count();daily[f'relative_humidity_valid_hours_{station}']=cnt;daily[f'relative_humidity_mean_pct_{station}']=g.mean().where(cnt==24)
for station in P_STATIONS:
    s=hourly[f'precip_mm_{station}'];g=s.resample('D');cnt=g.count();daily[f'precip_valid_hours_{station}']=cnt;daily[f'precip_mm_{station}']=g.sum(min_count=24)
daily.to_csv(ROOT/'dwd_daily_utc.csv',na_rep='',date_format='%Y-%m-%d',float_format='%.5g')
# Original DWD daily station observations; label retained rather than falsely recasting exact UTC boundaries.
kl=pd.concat([read_series('KL',station,K,DAY) for station in T_STATIONS],axis=1)
kl.to_csv(ROOT/'dwd_daily.csv',na_rep='',date_format='%Y-%m-%d',float_format='%.5g')
pd.DataFrame(REPORT).to_csv(ROOT/'dwd_coverage.csv',index=False)
manifest=pd.read_csv(RAW/'sources.tsv',sep='\t'); manifest['sha256']=manifest['archive'].map(lambda x:hashlib.sha256((RAW/x).read_bytes()).hexdigest()); manifest.to_csv(ROOT/'dwd_sources.csv',index=False)
print('hourly',hourly.shape,'daily_utc',daily.shape,'native_dwd_daily',kl.shape)
# Flat pilot table: fixed station choice determined by proximity/data completeness.
# No cross-station averaging or gap substitution. Optional Snow snapshot on native DWD date label.
pilot=pd.DataFrame({'date':daily.index.strftime('%Y-%m-%d'),'air_c':daily['air_temp_mean_c_00320'].to_numpy(),'precip_mm':daily['precip_mm_05034'].to_numpy(),'snow_cm':kl['snow_depth_cm_00320'].to_numpy()})
pilot.to_csv(ROOT/'dwd_pilot_daily.csv',index=False,na_rep='',float_format='%.5g')
# Fixed MEZ (UTC+01:00, no summertime) sensitivity series for GKD daily labels.
# First day lacks previous hour in published normalized hourly CSV; use raw archive for this hour.
mez_idx=pd.date_range(pd.Timestamp(START,tz='UTC')-pd.Timedelta(hours=1),pd.Timestamp(END+' 22:00:00',tz='UTC'),freq='h')
mez_t=read_series('TU','00320',T,mez_idx)['air_temp_c_00320']
mez_p=read_series('RR','05034',P,mez_idx)['precip_mm_05034']
mez_t.index=mez_t.index+pd.Timedelta(hours=1);mez_p.index=mez_p.index+pd.Timedelta(hours=1)
tgroup=mez_t.resample('D');pgroup=mez_p.resample('D')
mez_pilot=pd.DataFrame({'date':tgroup.count().index.strftime('%Y-%m-%d'),'air_c':tgroup.mean().where(tgroup.count()==24).to_numpy(),'precip_mm':pgroup.sum(min_count=24).to_numpy(),'snow_cm':kl['snow_depth_cm_00320'].to_numpy()})
mez_pilot.to_csv(ROOT/'dwd_pilot_daily_mez.csv',index=False,na_rep='',float_format='%.5g')
