#!/usr/bin/env python3
"""Join aligned daily hydrology and weather without imputation.

Input files must already share the same documented definition of day (e.g.
fixed CET/UTC+1). Date strings are day labels, not instantaneous timestamps.
For min/max data, report only fully below/above or unresolved sampled days;
never estimate actual hours below threshold from daily min/max/mean.
"""
import argparse
import json
from pathlib import Path

import pandas as pd


def indexed(path):
    frame = pd.read_csv(path)
    date = pd.to_datetime(frame.pop('date'), format='%Y-%m-%d', errors='raise')
    if date.duplicated().any():
        raise ValueError(f'{path}: duplicate day labels')
    frame.index = pd.DatetimeIndex(date, name='time')
    return frame.sort_index()


def prepare(water_path, weather_path, flow_path=None, threshold=3.0):
    water, weather = indexed(water_path), indexed(weather_path)
    df = water.join(weather, how='left', validate='one_to_one')
    if flow_path is not None:
        flow = indexed(flow_path)
        df = df.join(flow[['flow_m3s']], how='left', validate='one_to_one')
    df = df.asfreq('D')
    required = ['water_c','air_c','precip_mm']
    for key in required:
        if key not in df:
            raise ValueError(f'Missing {key}')
    df = df[[key for key in ('water_c','water_min_c','water_max_c','air_c','precip_mm','flow_m3s','snow_cm') if key in df]].apply(pd.to_numeric,errors='raise')
    if {'water_min_c','water_max_c'} <= set(df):
        extrema = df[['water_min_c','water_max_c']].notna().all(axis=1)
        bad = extrema & ((df.water_min_c>df.water_max_c) | (df.water_c<df.water_min_c) | (df.water_c>df.water_max_c))
        if bad.any():
            raise ValueError(f'Inconsistent min/mean/max on {int(bad.sum())} days; review source')
        below = extrema & (df.water_max_c<threshold)
        above = extrema & (df.water_min_c>=threshold)
        cold = {'all_recorded_values_below_days':int(below.sum()),'no_recorded_values_below_days':int(above.sum()),
                'mixed_or_boundary_days':int((extrema & ~below & ~above).sum()),'missing_extrema_days':int((~extrema).sum())}
    else:
        cold = None
    summary = {'first_day':str(df.index.min().date()),'last_day':str(df.index.max().date()),'calendar_days':len(df),
               'valid_by_column':{k:int(df[k].notna().sum()) for k in df},'complete_weather_water_days':int(df[required].notna().all(axis=1).sum()),
               'threshold_c':threshold,'extrema_classification':cold,'daily_means_below':int((df.water_c<threshold).sum()),
               'note':'Daily aggregates cannot determine start, end or duration in hours.'}
    return df, summary


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--water',required=True,type=Path); p.add_argument('--weather',required=True,type=Path)
    p.add_argument('--flow',type=Path); p.add_argument('--out',required=True,type=Path)
    p.add_argument('--qa',required=True,type=Path);p.add_argument('--threshold',type=float,default=3.0)
    p.add_argument('--day-basis',required=True,help='Document confirmed common day boundary (no automatic alignment performed).')
    a=p.parse_args(); df, summary=prepare(a.water,a.weather,a.flow,a.threshold)
    summary['day_basis']=a.day_basis
    df.to_csv(a.out,date_format='%Y-%m-%d');a.qa.write_text(json.dumps(summary,indent=2)+'\n')
    print(json.dumps(summary,indent=2))

if __name__=='__main__':
    main()
