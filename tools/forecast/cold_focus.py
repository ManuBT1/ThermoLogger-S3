#!/usr/bin/env python3
"""Cold-sensitive comparison of small ARX models with a separate warning rule.
This is a daily or hourly oracle hindcast, not operational forecast verification.
No test data are used for weighting, parameter selection, or warning calibration.
"""
import argparse
import json
from pathlib import Path
import numpy as np
import pandas as pd
from train import load, features, fit_model, predict


def cold_weights(y, threshold=3.0, warm=10.0, peak=6.0):
    """Full emphasis up to threshold+2; linear taper to unit warm weight."""
    if peak < 1 or warm <= threshold+2:
        raise ValueError('Invalid cold weighting profile')
    return 1 + (peak-1)*np.clip((warm-y)/(warm-threshold-2), 0, 1)


def blend_prediction(global_model, cold_model, water, f, origins, horizon, threshold, warm):
    """Continuous transition based only on previously predicted/measured water."""
    previous=water[origins].copy(); out=np.empty((len(origins),horizon))
    for k in range(1,horizon+1):
        x=np.column_stack([previous]+[f[n][origins+k] for n in global_model['columns'][1:]])
        global_p=global_model['bias']+x@global_model['weights']
        cold_p=cold_model['bias']+x@cold_model['weights']
        mix=np.clip((warm-previous)/(warm-threshold-2),0,1)
        previous=(1-mix)*global_p+mix*cold_p
        out[:,k-1]=previous
    return out


def episode_metrics(truth,warn):
    """Timing of first overlapping cold run, excluding censored boundaries.
    Count unmatched windows separately. Units are model time steps, not minutes.
    """
    h=truth.shape[1]; ix=np.arange(h)[None,:]
    def episode(mask):
        has=mask.any(axis=1); start=mask.argmax(axis=1)
        end=np.where((~mask)&(ix>start[:,None]),ix,h).min(axis=1)
        return has,start,end
    ta,ts,te=episode(truth); pa,ps,pe=episode(warn)
    overlap=ta&pa&(np.maximum(ts,ps)<np.minimum(te,pe))
    start_ok=overlap&(ts>0)&(ps>0); end_ok=overlap&(te<h)&(pe<h)
    return {'overlapping_first_episode_windows':int(overlap.sum()),
            'observed_first_episode_not_overlapping':int((ta&~overlap).sum()),
            'start_timing_n':int(start_ok.sum()),'end_timing_n':int(end_ok.sum()),
            'first_start_mae_steps':float(np.abs(ts-ps)[start_ok].mean()) if start_ok.any() else None,
            'first_end_mae_steps':float(np.abs(te-pe)[end_ok].mean()) if end_ok.any() else None}


def metrics(actual,pred,threshold,warm,margin=0):
    err=pred-actual; abs_err=np.abs(err)
    masks={'below_threshold':actual<threshold,
           'threshold_to_plus2':(actual>=threshold)&(actual<threshold+2),
           'plus2_to_warm':(actual>=threshold+2)&(actual<warm),
           'warm_and_above':actual>=warm}
    bands={k:{'n':int(m.sum()),'mae_c':float(abs_err[m].mean()) if m.any() else None,
              'bias_c':float(err[m].mean()) if m.any() else None} for k,m in masks.items()}
    weights=[.60,.30,.08,.02]
    score=sum(w*b['mae_c'] for w,b in zip(weights,bands.values()) if b['n'])/sum(w for w,b in zip(weights,bands.values()) if b['n'])
    cold=actual<threshold+2
    truth=actual<threshold; warn=pred<threshold+margin
    tp=int((warn&truth).sum()); fn=int((~warn&truth).sum()); fp=int((warn&~truth).sum()); tn=int((~warn&~truth).sum())
    observed_events=truth.any(axis=1); warned_events=warn.any(axis=1); cold_windows=observed_events
    return {'mae_c':float(abs_err.mean()),'cold_mae_c':float(abs_err[cold].mean()) if cold.any() else None,
            'risk_score_c':float(score),'bands':bands,'warning_margin_c':float(margin),
            'tp':tp,'fn':fn,'fp':fp,'tn':tn,'recall':tp/(tp+fn) if tp+fn else None,
            'precision':tp/(tp+fp) if tp+fp else None,'warning_windows':int(warned_events.sum()),
            'cold_windows':int(observed_events.sum()),'missed_cold_windows':int((observed_events&~(warn&truth).any(axis=1)).sum()),
            'false_warning_windows':int((warned_events&~observed_events).sum()),
            'count_mae_cold_windows':float(np.abs(warn.sum(axis=1)-truth.sum(axis=1))[cold_windows].mean()) if cold_windows.any() else None,
            'episode_timing':episode_metrics(truth,warn)}


def select_margin(actual,pred,threshold,warm,target_recall=.95):
    """Use validation only; choose smallest predeclared margin attaining recall.
    If unavailable, choose best recall then smallest margin. Margins do not alter temperatures.
    """
    choices=[metrics(actual,pred,threshold,warm,m/10) for m in range(0,21)]
    qualifying=[c for c in choices if c['recall'] is not None and c['recall']>=target_recall]
    if qualifying:
        best=qualifying[0]
    elif choices[0]['recall'] is not None:
        best=max(choices,key=lambda c:(c['recall'],-c['warning_margin_c']))
    else:
        return None
    return {'target_recall':target_recall,'attained_on_validation':best['recall']>=target_recall,
            'margin_c':best['warning_margin_c'],'validation_metrics':best}


def evaluate_cold(df,step,train_end,validation_end,threshold=3.0,warm=10.0):
    ppd=24 if step=='hourly' else 1; h=7*ppd
    before=pd.Timestamp(train_end,tz='UTC'); vend=pd.Timestamp(validation_end,tz='UTC')
    if before>=vend or warm<=threshold+2: raise ValueError('Invalid dates or temperature bands')
    f=features(df,ppd)
    # Two predeclared cold-spell features: thermal memory and freezing-degree exposure.
    f['air_7d']=df.air_c.rolling(7*ppd,min_periods=7*ppd).mean()
    f['frost_3d']=(-df.air_c).clip(lower=0).rolling(3*ppd,min_periods=3*ppd).mean()
    arrays={k:v.to_numpy() for k,v in f.items()}; water=df.water_c.to_numpy()
    cols=['air','air_1d','air_3d','season_sin','season_cos','rain_1d','rain_3d']
    base=fit_model(df,f,cols,[],before)
    models={'baseline':base}; peaks=(3,6,12,24)
    for p in peaks:
        models[f'weighted_{p}']=fit_model(df,f,cols,[],before,lambda y,p=p:cold_weights(y,threshold,warm,p))
    # Extend the compact model with an explicit frost and seven-day air memory.
    for p in (1,6,12):
        models[f'frost_{p}']=fit_model(df,f,cols+['air_7d','frost_3d'],[],before,lambda y,p=p:cold_weights(y,threshold,warm,p))
    origins=np.arange(0,max(0,len(df)-h),ppd)
    actual=water[origins[:,None]+np.arange(1,h+1)]
    common=np.isfinite(water[origins])&np.isfinite(actual).all(axis=1)
    predictions={n:predict(m,water,arrays,origins,h) for n,m in models.items()}
    for p in peaks:
        predictions[f'blend_{p}']=blend_prediction(base,models[f'weighted_{p}'],water,arrays,origins,h,threshold,warm)
    for pred in predictions.values():common &= np.isfinite(pred).all(axis=1)
    partitions={'validation':common&(df.index[origins]>=before)&(df.index[origins+h]<vend),'test':common&(df.index[origins]>=vend)}
    result={'mode':'oracle hindcast, test period reused after previous evaluation; not blind or operational','step':step,
            'train_before':str(before),'validation_before':str(vend),'threshold_c':threshold,'warm_boundary_c':warm,
            'selection_score_band_weights':[.60,.30,.08,.02],'weight_profiles':list(peaks),'metrics':{},'parameters':{},
            'unique_water_samples_by_period':{part:{'valid':int((mask&df.water_c.notna()).sum()),'below_threshold':int((mask&(df.water_c<threshold)).sum())} for part,mask in {'training':df.index<before,'validation':(df.index>=before)&(df.index<vend),'test':df.index>=vend}.items()}}
    for part,mask in partitions.items():
        if not mask.any():raise ValueError(f'No eligible {part} forecast windows')
        result['metrics'][part]={'origins':int(mask.sum()),'models':{n:metrics(actual[mask],pred[mask],threshold,warm) for n,pred in predictions.items()}}
    v=result['metrics']['validation']['models']
    if not v['baseline']['bands']['below_threshold']['n'] or not v['baseline']['bands']['threshold_to_plus2']['n']:
        raise ValueError('Not enough cold validation coverage to select a cold model')
    chosen=min(v,key=lambda n:v[n]['risk_score_c']);result['selected_on_validation']=chosen
    for n,m in models.items():result['parameters'][n]={**m,'weights':m['weights'].tolist()}
    vk=partitions['validation'];tk=partitions['test']
    rule=select_margin(actual[vk],predictions[chosen][vk],threshold,warm)
    if rule:
        rule['test_metrics']=metrics(actual[tk],predictions[chosen][tk],threshold,warm,rule['margin_c'])
    result['warning_rule']=rule
    # Predeclared scenario comparison; no margin chosen using the reused test set.
    result['warning_sensitivity']={part:{str(m):metrics(actual[mask],predictions[chosen][mask],threshold,warm,m) for m in (0,.3,.5,1,1.5,2)} for part,mask in partitions.items()}
    result['notes']=['Point forecast is unchanged by warning margin.','Seven overlapping outputs may refer to a single actual day; not independent events.', 'Daily forecast cannot quantify hours; daily-mean target does not predict actual minima.','Test data are reused from the pilot, so a new independent period is required for final validation.']
    return result


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('input',type=Path);p.add_argument('--step',choices=['daily','hourly'],required=True)
    p.add_argument('--train-end',required=True);p.add_argument('--validation-end',required=True);p.add_argument('--threshold',type=float,default=3.0);p.add_argument('--warm',type=float,default=10.0);p.add_argument('--target',choices=['mean','minimum'],default='mean');p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();df=load(a.input,a.step)
    if a.target=='minimum':
        if a.step!='daily' or 'water_min_c' not in df: p.error('Minimum target requires daily water_min_c')
        df['water_c']=pd.to_numeric(df.water_min_c,errors='raise').replace([np.inf,-np.inf],np.nan)
    r=evaluate_cold(df,a.step,a.train_end,a.validation_end,a.threshold,a.warm);r['target']=a.target
    a.out.write_text(json.dumps(r,indent=2,allow_nan=False)+'\n');print('selected:',r['selected_on_validation'],'; report:',a.out)

if __name__=='__main__':main()
