#!/usr/bin/env python3
"""Read official GKD Hollfeld Einzelwerte ZIP and align to DWD UTC hours.
Original GKD timestamp is fixed MEZ (UTC+1, no DST). Preserve raw flags and
missing observations, screen implausible local river temperatures, never fill gaps.
Hourly target is a trailing-hour mean of four consecutive quarter-hour samples,
labeled at the hour END (already available at forecast issue time).
"""
import argparse
import csv
import io
import json
from pathlib import Path
from zipfile import ZipFile
import numpy as np
import pandas as pd

PERIOD_START='2012-09-30'; PERIOD_END='2027-01-01'
CHOSEN={'wassertemperatur':'water_c','abfluss':'flow_m3s','wasserstand':'level_cm'}


def read_gkd(z,kind):
    matches=[n for n in z.namelist() if n.startswith(f'fluesse-{kind}/') and 'beginn_bis_' in n and n.endswith('.csv')]
    if len(matches)!=1:raise ValueError(f'Expected exactly one historical {kind} CSV, got {matches}')
    member=matches[0]
    metadata={}; nskip=0
    with z.open(member) as f:
        for b in f:
            line=b.decode('utf-8-sig'); parts=next(csv.reader([line],delimiter=';'))
            if parts and parts[0]=='Datum':break
            if len(parts)>=2:metadata[parts[0]]=parts[1]
            nskip+=1
        else:raise ValueError('Missing data header')
    if metadata.get('Zeitbezug:')!='MEZ' or metadata.get('Messstellen-Nr.:')!='24240503':
        raise ValueError(f'Unexpected station/time reference {metadata}')
    with z.open(member) as f:df=pd.read_csv(f,sep=';',skiprows=nskip,decimal=',',low_memory=False)
    if len(df.columns)!=3 or df.columns[0]!='Datum' or df.columns[2]!='Prüfstatus':raise ValueError('Unexpected GKD CSV columns')
    df.columns=['time_mez',CHOSEN[kind],'status']; local=pd.to_datetime(df.pop('time_mez'),format='%Y-%m-%d %H:%M',errors='raise')
    if local.duplicated().any():raise ValueError(f'Duplicate timestamps {kind}')
    df.index=pd.DatetimeIndex(local-pd.Timedelta(hours=1),tz='UTC',name='time');df=df.sort_index()
    if (df.index!=df.index.floor('15min')).any():raise ValueError(f'Off-grid timestamps {kind}')
    row_summary={'archive_member':member,'rows_all':len(df),'first_mez':str(local.min()),'last_mez':str(local.max()),
                 'status_all':{str(k):int(v) for k,v in df.status.value_counts(dropna=False).items()}}
    start=pd.Timestamp(PERIOD_START,tz='UTC')-pd.Timedelta(hours=1);end=pd.Timestamp(PERIOD_END,tz='UTC')-pd.Timedelta(hours=1)
    df=df.loc[(df.index>=start)&(df.index<end)].copy()
    return df,row_summary


def screen(df,kind):
    key=CHOSEN[kind];v=pd.to_numeric(df[key],errors='raise');bad=~np.isfinite(v)&v.notna();
    if kind=='wassertemperatur':
        bad |= (v<-.5)|(v>25)
        # Whole days flagged by any obviously implausible reading: local QC, not official correction.
        dates=(df.index+pd.Timedelta(hours=1)).floor('D'); suspect_dates=dates[bad].unique()
        bad |= dates.isin(suspect_dates)
    elif kind=='abfluss':bad |= v<0
    flags=np.where(v.isna(),'MISSING',np.where(bad,'SUSPECT','PASS_SCREEN'))
    out=pd.DataFrame({key:v.where(~bad),key+'_raw':v,key+'_status':df.status,key+'_qc':flags},index=df.index)
    return out


def hour_mean(q,key):
    g=q[key].resample('h',closed='right',label='right')
    cnt=g.count(); out=g.mean().where(cnt==4)
    return pd.DataFrame({key:out,key+'_valid_quarters':cnt})


def cold_summary(q,threshold):
    """Observed 15-min samples and uninterrupted cold runs, no bridging gaps.
    Count left-sampled cold durations only where next quarter is also observed.
    Both below gives confirmed adjacent-sample duration, not sub-sample certainty.
    """
    v=q.water_c;valid=v.notna();cold=v<threshold; next_ok=valid.shift(-1,fill_value=False)
    consecutive=pd.Series(q.index.to_series().shift(-1).eq(q.index+pd.Timedelta(minutes=15)).to_numpy(),index=q.index)
    interval=valid&next_ok&consecutive;next_cold=cold.shift(-1,fill_value=False)
    both=cold&next_cold&interval; crossing=(cold!=next_cold)&interval
    groups=(~both).cumsum(); durations=both.groupby(groups).sum(); longest=float(durations.max()/4) if len(durations) else 0.
    local=q.index+pd.Timedelta(hours=1)
    years=pd.DataFrame({'valid':valid,'cold':cold,'interval':interval,'both':both,'starts_cold':cold&interval,'crossing':crossing},index=q.index).groupby(local.year).sum()
    by_year={str(y):{**{k:int(row[k]) for k in ('valid','cold')},'adjacent_cold_hours':float(row['both']/4),'sampled_cold_hours':float(row['starts_cold']/4),'crossing_intervals':int(row['crossing'])} for y,row in years.iterrows()}
    return {'threshold_c':threshold,'cold_quarter_samples':int(cold.sum()),'valid_quarter_samples':int(valid.sum()),
            'left_sampled_cold_hours_with_next_sample':float((cold&interval).sum()/4),'both_endpoints_below_hours':float(both.sum()/4),
            'crossing_intervals':int(crossing.sum()),'longest_adjacent_below_run_hours':longest,'by_calendar_year_mez':by_year,
            'note':'Count on observed intervals only; missing intervals and sub-quarter crossings unknown. Not continuous exact duration.'}


def prepare(zip_path,dwd_path,out_dir,threshold):
    out_dir.mkdir(parents=True,exist_ok=True)
    qa={'time_basis':'GKD fixed MEZ UTC+1, converted to UTC; hourly trailing 4 quarters labeled at end','source':'Bayerisches Landesamt für Umwelt, www.gkd.bayern.de','files':{}}
    with ZipFile(zip_path) as z:
        for kind,key in CHOSEN.items():
            raw,info=read_gkd(z,kind);q=screen(raw,kind)
            info.update({'rows_analysis_period':len(q),'valid_raw':int(q[key+'_raw'].notna().sum()),'valid_screened':int(q[key].notna().sum()),
                         'qc_counts':{str(k):int(v) for k,v in q[key+'_qc'].value_counts().items()},'status_analysis_period':{str(k):int(v) for k,v in q[key+'_status'].value_counts(dropna=False).items()},
                         'valid_screened_checked':int((q[key].notna()&(q[key+'_status']=='Geprueft')).sum()),'valid_min':float(q[key].min()),'valid_max':float(q[key].max())})
            qa['files'][kind]=info
            q.to_csv(out_dir/f'gkd_{key}_15min_qc.csv',date_format='%Y-%m-%dT%H:%M:%SZ')
            if key=='water_c':
                qa['cold_15min']=cold_summary(q,threshold); water=hour_mean(q,key)
                checked=q.copy();checked[key]=checked[key].where(checked[key+'_status']=='Geprueft');water['water_c_checked']=hour_mean(checked,key)[key]
            elif key=='flow_m3s':flow=hour_mean(q,key)
    dwd=pd.read_csv(dwd_path,usecols=['timestamp_utc','air_temp_c_00320','precip_mm_05034'])
    dwd.index=pd.to_datetime(dwd.pop('timestamp_utc'),utc=True); dwd=dwd.rename(columns={'air_temp_c_00320':'air_c','precip_mm_05034':'precip_mm'})
    if dwd.index.duplicated().any():raise ValueError('DWD duplicate hours')
    df=water.join(flow,how='left').join(dwd,how='left').asfreq('h');df.index.name='time'
    df.to_csv(out_dir/'aligned_hourly.csv',date_format='%Y-%m-%dT%H:%M:%SZ')
    qa['hourly']={'rows':len(df),'first_utc':str(df.index.min()),'last_utc':str(df.index.max()),'valid_by_column':{k:int(df[k].notna().sum()) for k in df},
                  'fully_aligned_water_weather_hours':int(df[['water_c','air_c','precip_mm']].notna().all(axis=1).sum()),'below_threshold_hourly_means':int((df.water_c<threshold).sum())}
    (out_dir/'hourly_qa.json').write_text(json.dumps(qa,indent=2,allow_nan=False)+'\n')
    return qa


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('gkd_zip',type=Path);p.add_argument('dwd_hourly',type=Path);p.add_argument('--out-dir',type=Path,required=True);p.add_argument('--threshold',type=float,default=3.)
    a=p.parse_args();q=prepare(a.gkd_zip,a.dwd_hourly,a.out_dir,a.threshold);print(json.dumps(q,indent=2,allow_nan=False))

if __name__=='__main__':main()
