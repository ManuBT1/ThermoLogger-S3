#!/usr/bin/env python3
"""Cache independent ECMWF IFS archived runs, never stitched/reanalysis data.

Open-Meteo Single Runs API (CC BY 4.0 data, free endpoint non-commercial only).
Each JSON stores request parameters, retrieval time and unchanged response.
UTC 00Z initialization; request 8 days to retain a 168 h horizon after 08Z.
No assumptions about exact original publication time are made by this fetcher.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
import json
from pathlib import Path
import time
from urllib.parse import urlencode
from urllib.request import urlopen
import pandas as pd

ENDPOINT = 'https://single-runs-api.open-meteo.com/v1/forecast'
MODEL = 'ecmwf_ifs'
# Approximate Hollfeld gauge, at the resolution of the 9 km model.
LAT, LON = 49.94, 11.29


def run_dates(start, end, stride=3):
    """Fixed calendar sampling; no use of water outcomes to select runs."""
    if stride < 1:
        raise ValueError('stride must be positive')
    return [t for t in pd.date_range(start, end, freq=f'{stride}D')
            if t.month in (10, 11, 12, 1, 2, 3)]


def request_params(t):
    return {'latitude': LAT, 'longitude': LON, 'run': t.strftime('%Y-%m-%dT00:00'),
            'hourly': 'temperature_2m,precipitation', 'models': MODEL,
            'timezone': 'GMT', 'forecast_days': 8}


def fetch(t, directory, retries=2):
    params = request_params(t)
    path = directory / (t.strftime('%Y-%m-%d') + '.json')
    if path.exists():
        previous = json.loads(path.read_text())
        if previous.get('request') != params:
            raise ValueError(f'Cache parameters differ for {path}')
        return {'date': str(t.date()), 'status': 'cached'}
    for attempt in range(retries+1):
        try:
            with urlopen(ENDPOINT+'?'+urlencode(params),timeout=30) as f:
                result = json.load(f)
            if result.get('error') or not result.get('hourly'):
                raise ValueError(f'No hourly forecast: {result.get("reason", "unknown")}')
            record = {'endpoint':ENDPOINT, 'request':params,
                      'retrieved_utc':datetime.now(timezone.utc).isoformat(), 'response': result}
            tmp = path.with_suffix('.tmp')
            tmp.write_text(json.dumps(record, separators=(',',':'), allow_nan=False)+'\n')
            tmp.replace(path)
            return {'date': str(t.date()), 'status': 'downloaded'}
        except Exception as exc:
            last = f'{type(exc).__name__}: {exc}'
            if attempt < retries:
                time.sleep(2**(attempt+1))
    return {'date': str(t.date()), 'status': 'failed', 'error': last}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--start',required=True); p.add_argument('--end',required=True)
    p.add_argument('--stride',type=int,default=3)
    p.add_argument('--workers',type=int,default=4)
    p.add_argument('--out',type=Path,required=True)
    a=p.parse_args()
    if not 1<=a.workers<=8: p.error('workers must be between 1 and 8')
    a.out.mkdir(parents=True,exist_ok=True)
    dates=run_dates(a.start,a.end,a.stride)
    records=[]
    with ThreadPoolExecutor(max_workers=a.workers) as pool:
        for record in pool.map(lambda d:fetch(d,a.out),dates):
            records.append(record)
            print(record,flush=True)
    summary={'sample_start':a.start,'sample_end':a.end,'stride_days':a.stride,
             'months':[10,11,12,1,2,3], 'records':records}
    (a.out/'manifest.json').write_text(json.dumps(summary,indent=2)+'\n')
    print(f'{sum(r["status"]!="failed" for r in records)}/{len(records)} runs available')
    if any(r['status']=='failed' for r in records):
        raise SystemExit(2)

if __name__=='__main__':main()
