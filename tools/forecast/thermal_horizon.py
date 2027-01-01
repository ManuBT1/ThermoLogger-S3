#!/usr/bin/env python3
"""Fit a compact, stable thermal-response model to the full forecast horizon.

T[k] = a*T[k-1] + (1-a)*(b + coefficients dot weather[k]); a = exp(-1/tau).
For fixed tau the entire unrolled trajectory is linear in coefficients. Train
against all 168 future targets, not just next-hour error. No future measured
water/flow can be an input. Observed future weather = oracle hindcast only.
"""
import argparse
import json
from pathlib import Path
import numpy as np
import pandas as pd
from sklearn.linear_model import Ridge
from train import load,features,fit_model,predict
from cold_focus import cold_weights,metrics,select_margin


def design(arrays,cols,origins,h,tau,freeze=()):
    a=np.exp(-1/tau); running=np.zeros((len(origins),len(cols)+1));out=np.empty((len(origins),h,len(cols)+1))
    for k in range(1,h+1):
        x=np.column_stack([np.ones(len(origins))]+[arrays[n][origins if n in freeze else origins+k] for n in cols])
        running=a*running+(1-a)*x; out[:,k-1]=running
    return out, a**np.arange(1,h+1)


def fit_design(x,y,w):
    x=x.reshape(-1,x.shape[-1]); y=y.ravel(); w=w.ravel();w=w/w.mean()
    scale=np.sqrt(np.mean(x*x,axis=0));scale[scale==0]=1
    m=Ridge(alpha=10,fit_intercept=False).fit(x/scale,y,sample_weight=w)
    return m.coef_/scale


def evaluate(df,train_end,validation_end,threshold=3.,warm=10.):
    h=168;before=pd.Timestamp(train_end,tz='UTC');vend=pd.Timestamp(validation_end,tz='UTC')
    if before>=vend:raise ValueError('Chronological split required')
    f=features(df,24); arrays={k:v.to_numpy() for k,v in f.items()};water=df.water_c.to_numpy()
    cols=['air','air_1d','air_3d','season_sin','season_cos','rain_1d','rain_3d']
    origins=np.arange(0,max(0,len(df)-h),24); target=water[origins[:,None]+np.arange(1,h+1)]
    valid=np.isfinite(water[origins])&np.isfinite(target).all(axis=1)
    for n in cols:valid &= np.isfinite(arrays[n][origins[:,None]+np.arange(1,h+1)]).all(axis=1)
    origins=origins[valid];target=target[valid];dates=df.index[origins]
    masks={'train':df.index[origins+h]<before,'validation':(dates>=before)&(df.index[origins+h]<vend),'test':dates>=vend}
    if any(not m.any() for m in masks.values()):raise ValueError('Incomplete data split')
    baseline=fit_model(df,f,cols,[],before)
    preds={'baseline_arx':predict(baseline,water,arrays,origins,h)}; params={}
    for tau in (12,24,48,72,120):
        x,carry=design(arrays,cols,origins,h,tau)
        initial=water[origins,None]*carry; y=target-initial
        tr=masks['train']
        for peak in (1,6,24):
            name=f'tau_{tau}_weight_{peak}';weights=cold_weights(target[tr],threshold,warm,peak)
            b=fit_design(x[tr],y[tr],weights)
            preds[name]=initial+x@b
            params[name]={'tau_hours':tau,'a':float(np.exp(-1/tau)),'columns':['equilibrium_bias']+cols,'weights':b.tolist(),'training_origins':int(tr.sum())}
    result={'mode':'oracle hindcast, previously examined periods; not operational forecast validation','step':'hourly','selection_band_weights':[.60,.30,.08,.02],
            'train_before':str(before),'validation_before':str(vend),'threshold_c':threshold,'metrics':{},'parameters':params}
    for part in ('validation','test'):
        m=masks[part];result['metrics'][part]={'origins':int(m.sum()),'models':{n:metrics(target[m],p[m],threshold,warm) for n,p in preds.items()}}
    v=result['metrics']['validation']['models'];chosen=min(v,key=lambda n:v[n]['risk_score_c']);result['selected_on_validation']=chosen
    vm=masks['validation'];tm=masks['test'];rule=select_margin(target[vm],preds[chosen][vm],threshold,warm)
    if rule:rule['test_metrics']=metrics(target[tm],preds[chosen][tm],threshold,warm,rule['margin_c'])
    result['warning_rule']=rule
    result['warning_sensitivity']={part:{str(m):metrics(target[mask],preds[chosen][mask],threshold,warm,m) for m in (0,.3,.5,1,1.5,2)} for part,mask in masks.items() if part!='train'}
    return result


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('input',type=Path);p.add_argument('--train-end',required=True);p.add_argument('--validation-end',required=True);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();r=evaluate(load(a.input,'hourly'),a.train_end,a.validation_end);a.out.write_text(json.dumps(r,indent=2,allow_nan=False)+'\n');print('selected',r['selected_on_validation'])

if __name__=='__main__':main()
