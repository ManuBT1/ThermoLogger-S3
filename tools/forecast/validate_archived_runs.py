#!/usr/bin/env python3
"""Evaluate the frozen thermal model with real archived weather runs.

The origin is nominally 08 UTC, eight hours after the 00 UTC initialization.
Actual historic publication/measurement delivery times are not archived:
this is an archive-driven retrospective replay, not a fully logged live test.
Only past measured weather + a single archived run supply the forcing.
Future observations are used solely as verification and a labeled oracle comparator.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
from zipfile import ZipFile
import numpy as np
import pandas as pd

from archive_single_runs import ENDPOINT, request_params
from train import load, features
from cold_focus import metrics, select_margin
from prepare_hourly import read_gkd, screen

H = 168
LEADS = [(1,24),(25,72),(73,168)]
SPANS = [(-np.inf,3),(3,5),(5,10),(10,np.inf)]


def read_run(path):
    record=json.loads(path.read_text())
    p=record['request']; r=record['response']
    init=pd.Timestamp(p['run'],tz='UTC')
    if record.get('endpoint')!=ENDPOINT or p!=request_params(init):
        raise ValueError('Unexpected archive request/model or location')
    if init.hour!=0 or r['utc_offset_seconds']!=0:
        raise ValueError('UTC 00Z runs required')
    if r['hourly_units']['temperature_2m']!='°C' or r['hourly_units']['precipitation']!='mm':
        raise ValueError('Unexpected units')
    h=r['hourly']; dates=pd.to_datetime(h['time'],utc=True,errors='raise')
    if not dates.equals(pd.date_range(init,periods=len(dates),freq='h')):
        raise ValueError('Non-contiguous or inconsistent archived valid-time grid')
    f=pd.DataFrame({'air_c':h['temperature_2m'],'precip_mm':h['precipitation']},index=dates,dtype=float)
    f=f.replace([np.inf,-np.inf],np.nan)
    f['precip_mm']=f['precip_mm'].where(f.precip_mm>=0)
    return init,f


def forecast(history,future,initial,p):
    """Only supplied past observations and forecast forcing are accepted."""
    if len(history)!=72 or len(future)!=H:
        raise ValueError('Need 72 measured past hours and 168 forecast hours')
    if not future.index.equals(pd.date_range(history.index[-1]+pd.Timedelta(hours=1),periods=H,freq='h')):
        raise ValueError('Forecast grid must be strictly after origin')
    if not history.index.equals(pd.date_range(end=history.index[-1],periods=72,freq='h')):
        raise ValueError('History grid must be contiguous')
    cols=['air_c','precip_mm']
    inp=pd.concat([history[cols],future[cols]])
    if not np.isfinite(inp.to_numpy()).all() or not np.isfinite(initial):
        raise ValueError('Incomplete forcing/initial state')
    f=features(inp,24).iloc[-H:]
    x=np.column_stack([np.ones(H),f[p['columns'][1:]].to_numpy()])
    equilibrium=x@np.array(p['weights']); a=float(p['a'])
    if not 0<a<1 or not np.isfinite(equilibrium).all():
        raise ValueError('Invalid model or forcing')
    v=float(initial); out=[]
    for e in equilibrium:
        v=a*v+(1-a)*e;out.append(v)
    return np.array(out)


def episodes(mask):
    """Half-open intervals, left/right censorship at output-window boundaries."""
    edges=np.flatnonzero(np.diff(np.r_[False,mask,False].astype(int)))
    return list(zip(edges[::2],edges[1::2]))


def episode_scores(truth,pred):
    # Deterministic greedy one-to-one pairing by largest overlap. No credit
    # for nonoverlapping episodes. Splits/merges count unmatched episodes.
    ntrue=npred=nmatch=0; starts=[]; ends=[]; durations=[]
    for t,p in zip(truth,pred):
        a,b=episodes(t),episodes(p); ntrue+=len(a); npred+=len(b)
        candidates=[]
        for i,(s,e) in enumerate(a):
            for j,(u,v) in enumerate(b):
                overlap=min(e,v)-max(s,u)
                if overlap>0:candidates.append((-overlap,abs(s-u),i,j))
        used_a=set();used_b=set()
        for _,__,i,j in sorted(candidates):
            if i in used_a or j in used_b:continue
            used_a.add(i);used_b.add(j);nmatch+=1
            s,e=a[i];u,v=b[j]
            if s>0 and u>0:starts.append(u-s)
            if e<len(t) and v<len(t):ends.append(v-e)
            if s>0 and u>0 and e<len(t) and v<len(t):durations.append((v-u)-(e-s))
    def summarize(values):
        return {'n':len(values),'mae_h':float(np.mean(np.abs(values))) if values else None,
                'bias_h':float(np.mean(values)) if values else None}
    return {'measured_window_episodes':ntrue,'predicted_window_episodes':npred,
            'matched':nmatch,'missed':ntrue-nmatch,'false':npred-nmatch,
            'start':summarize(starts),'end':summarize(ends),'duration':summarize(durations)}


def model_scores(y,p,threshold=3):
    score=metrics(y,p,threshold,10.)
    score['episodes_all']=episode_scores(y<threshold,p<threshold)
    score['by_lead']={}
    for lo,hi in LEADS:
        sl=slice(lo-1,hi);a=y[:,sl];b=p[:,sl];cold=a<threshold;near=(a>=threshold)&(a<threshold+2)
        score['by_lead'][f'{lo}-{hi}']={'mae_c':float(np.mean(abs(a-b))),
            'below3_n':int(cold.sum()),'below3_mae_c':float(np.mean(abs(a[cold]-b[cold]))) if cold.any() else None,
            '3_to_5_n':int(near.sum()),'3_to_5_mae_c':float(np.mean(abs(a[near]-b[near]))) if near.any() else None}
    return score


def quantile_bounds(y,p):
    """80% empirical residual interval, binned by *prediction* and lead only.
    Calibration set separate from replay test. Sparse cells fall back to lead-only
    then global. Point counts are correlated; require >=5 distinct origins too.
    """
    residual=y-p; result={}
    if y.shape[0]<5:raise ValueError('Too few calibration origins')
    for lo,hi in LEADS:
        z=np.zeros(p.shape,dtype=bool);z[:,lo-1:hi]=True
        for n,(a,b) in enumerate(SPANS):
            m=z&(p>=a)&(p<b); orig=int(m.any(axis=1).sum()); count=int(m.sum())
            if orig>=5 and count>=60:
                v=residual[m];source='forecast_band_and_lead'
            elif z.any(axis=1).sum()>=5 and z.sum()>=60:
                v=residual[z];source='lead_fallback'
            else:
                v=residual.ravel();source='global_fallback'
            lower,upper=np.quantile(v,[.1,.9])
            result[f'{lo}-{hi}:{n}']={'lower_residual_c':float(lower),'upper_residual_c':float(upper),
                'calibration_cell_n':count,'calibration_cell_origins':orig,'used_n':int(len(v)),'source':source}
    return result


def apply_bounds(p,bounds):
    lower=np.empty_like(p);upper=np.empty_like(p)
    for lo,hi in LEADS:
        z=np.zeros(p.shape,dtype=bool);z[:,lo-1:hi]=True
        for n,(a,b) in enumerate(SPANS):
            m=z&(p>=a)&(p<b);v=bounds[f'{lo}-{hi}:{n}']
            lower[m]=p[m]+v['lower_residual_c'];upper[m]=p[m]+v['upper_residual_c']
    return lower,upper


def interval_scores(y,p,lower,upper,threshold=3):
    contained=(y>=lower)&(y<=upper)
    def cell(m):
        return {'n':int(m.sum()),'coverage':float(contained[m].mean()) if m.any() else None,
                'mean_width_c':float((upper-lower)[m].mean()) if m.any() else None}
    result={'overall':cell(np.ones_like(y,dtype=bool)),'actual_below3':cell(y<threshold),'by_lead':{}}
    for lo,hi in LEADS:
        z=np.zeros(y.shape,dtype=bool);z[:,lo-1:hi]=True
        result['by_lead'][f'{lo}-{hi}']=cell(z)
    truth=y<threshold; warning=lower<threshold
    tp=int((truth&warning).sum());fp=int((~truth&warning).sum());fn=int((truth&~warning).sum())
    result['lower_band_as_warning']={'tp':tp,'fp':fp,'fn':fn,'recall':tp/(tp+fn) if tp+fn else None,
        'precision':tp/(tp+fp) if tp+fp else None,'episodes':episode_scores(truth,warning)}
    return result



def cold_correction_design(p):
    # Smooth gate: no correction above 6 C and full effect below 3 C.
    gate=np.clip((6-p)/3,0,1)
    lead=np.arange(1,p.shape[1]+1)/H
    return np.stack([gate,gate*lead],axis=-1)


def fit_cold_correction(y,p):
    """Exploratory two-parameter correction; fit only calibration outcomes.

    Weight near-threshold observations; regularize correction toward zero.
    Never use a future measured temperature when applying the correction.
    """
    x=cold_correction_design(p).reshape(-1,2)
    d=(y-p).ravel()
    weight=(1+11*np.clip((6-y)/3,0,1)).ravel()
    w=weight/weight.mean()
    b=np.linalg.solve(x.T@(x*w[:,None])+100*np.eye(2),x.T@(w*d))
    return {'coefficients':b.tolist(),'ridge_penalty':100,'max_abs_correction_c':1.5,
            'gate_full_at_c':3,'gate_zero_at_c':6,'weight_max':12}


def apply_cold_correction(p,correction):
    delta=cold_correction_design(p)@np.array(correction['coefficients'])
    cap=correction['max_abs_correction_c']
    return p+np.clip(delta,-cap,cap)


def unique_coverage(origins,actual,threshold=3):
    times=np.array([o.value for o in origins])[:,None]+np.arange(1,H+1)*3600*10**9
    return {'unique_target_hours':int(np.unique(times).size),
            'unique_cold_target_hours':int(np.unique(times[actual<threshold]).size)}


def evaluate(df, archive, params, split, checked_only=False):
    if checked_only:
        df=df.copy()
        df['water_c']=pd.to_numeric(df['water_c_checked'],errors='raise')
    results=[]; skips=Counter()
    for path in sorted(archive.glob('????-??-??.json')):
        init,run=read_run(path)
        # 8 h fixed availability buffer; actual publication timing not verifiable.
        origin=init+pd.Timedelta(hours=8)
        history_grid=pd.date_range(end=origin,periods=72,freq='h')
        future_grid=pd.date_range(origin+pd.Timedelta(hours=1),periods=H,freq='h')
        if origin<split<=future_grid[-1]:
            skips['crosses_calibration_test_boundary']+=1;continue
        obs=df.reindex(history_grid); future_obs=df.reindex(future_grid)
        initial=obs.water_c.iloc[-1];actual=future_obs.water_c.to_numpy()
        if not np.isfinite(initial) or not np.isfinite(actual).all():
            skips['missing_water_or_qc']+=1;continue
        forcing=run.reindex(future_grid)
        cols=['air_c','precip_mm']
        if not np.isfinite(obs[cols].to_numpy()).all() or not np.isfinite(future_obs[cols].to_numpy()).all():
            skips['missing_observed_weather']+=1;continue
        if not np.isfinite(forcing[cols].to_numpy()).all():
            skips['missing_archived_weather']+=1;continue
        archived=forecast(obs,forcing,initial,params)
        oracle=forecast(obs,future_obs[cols],initial,params)
        results.append((origin,actual,archived,oracle,np.full(H,initial)))
    cal=[r for r in results if r[0]<split]; test=[r for r in results if r[0]>=split]
    result={'mode':'archived real ECMWF runs; retrospective replay; no live-delivery or blind test verification',
            'model':params,'nominal_origin_utc_hour':8,'initialization_utc_hour':0,'horizon_hours':H,
            'calibration_test_boundary':str(split),'checked_only':checked_only,
            'archive_files':len(list(archive.glob('????-??-??.json'))),'excluded':dict(skips),'partitions':{}}
    arrays={}
    for label,rows in [('calibration',cal),('replay_test',test)]:
        origins=[r[0] for r in rows]
        m={'origins':len(rows),'first_origin':str(origins[0]) if rows else None,
           'last_origin':str(origins[-1]) if rows else None}
        result['partitions'][label]=m
        if not rows:continue
        y,p,o,base=[np.stack([r[i] for r in rows]) for i in range(1,5)]
        arrays[label]=(y,p)
        m.update(unique_coverage(origins,y));m['models']={n:model_scores(y,v) for n,v in [('archive',p),('oracle',o),('persistence',base)]}
        m['archive_fixed_4c_warning']=metrics(y,p,3,10,1.0)
    if len(cal)>=5 and 'replay_test' in arrays:
        bounds=quantile_bounds(*arrays['calibration'])
        result['calibration_bounds']=bounds
        y,p=arrays['replay_test'];lower,upper=apply_bounds(p,bounds)
        result['partitions']['replay_test']['intervals']=interval_scores(y,p,lower,upper)
        yc,pc=arrays['calibration']
        # The correction is a separate candidate, not a replacement of the frozen
        # model. Neither its coefficients nor the warning margin use replay-test outcomes.
        correction=fit_cold_correction(yc,pc);corrected_cal=apply_cold_correction(pc,correction)
        corrected_test=apply_cold_correction(p,correction)
        correction['calibration_metrics_in_sample']=model_scores(yc,corrected_cal)
        correction['replay_test_metrics']=model_scores(y,corrected_test)
        result['exploratory_cold_correction']=correction
        for key,pcal,ptest in [('archive',pc,p),('corrected',corrected_cal,corrected_test)]:
            rule=select_margin(yc,pcal,3,10)
            if rule:
                rule['replay_test_metrics']=metrics(y,ptest,3,10,rule['margin_c'])
                result.setdefault('calibration_only_warning_rules',{})[key]=rule
    return result



def isolated_spikes(q):
    """Offline sensitivity check, not a causal live-QC rule.

    Both adjacent 15-min readings must exist, agree within 0.6 K and
    differ from the center by >=3 K in the same direction.
    """
    q=q.asfreq('15min');before=q.shift(1);after=q.shift(-1)
    agree=(before-after).abs()<=.6
    jump=((q-before>=3)&(q-after>=3))|((before-q>=3)&(after-q>=3))
    return q.index[agree&jump]


def isolated_spike_hours(gkd_zip):
    with ZipFile(gkd_zip) as z:
        q=screen(read_gkd(z,'wassertemperatur')[0],'wassertemperatur').water_c
    flags=isolated_spikes(q)
    return flags,flags.ceil('h').unique()


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('aligned',type=Path);p.add_argument('archive',type=Path);p.add_argument('model',type=Path)
    p.add_argument('--split',default='2025-10-01');p.add_argument('--out',type=Path,required=True)
    p.add_argument('--gkd-zip',type=Path,help='Optional original GKD ZIP for isolated-spike sensitivity')
    a=p.parse_args()
    model=json.loads(a.model.read_text());name=model['selected_on_validation'];params=model['parameters'][name]
    df=load(a.aligned,'hourly')
    split=pd.Timestamp(a.split,tz='UTC')
    result={'frozen_model_name':name,'all_plausible':evaluate(df,a.archive,params,split),
            'official_checked_only':evaluate(df,a.archive,params,split,checked_only=True)}
    if a.gkd_zip:
        flags,hours=isolated_spike_hours(a.gkd_zip)
        screened=df.copy(); screened.loc[screened.index.intersection(hours),['water_c','water_c_checked']]=np.nan
        comparison=evaluate(screened,a.archive,params,split)
        result['isolated_spike_sensitivity']={'quarters_flagged':int(len(flags)),
            'hourly_means_masked':int(len(hours)),
            'identical_replay_metrics':comparison==result['all_plausible'],
            'replay_partitions':comparison['partitions']}
    a.out.write_text(json.dumps(result,indent=2,allow_nan=False)+'\n')
    print('Run replay complete:',a.out)


if __name__=='__main__':main()
