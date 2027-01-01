#!/usr/bin/env python3
"""Offline comparison of small autoregressive river-temperature models.

Input: regularized CSV (time, water_c, air_c, precip_mm, optional flow_m3s,
snow_cm). Use continuous UTC (hourly) or aligned, explicitly documented day
bins (daily). Missing observations remain missing. Future observed weather
makes this an oracle hindcast, not operational forecast verification.
"""
import argparse
import json
from pathlib import Path

import numpy as np
import pandas as pd
from sklearn.linear_model import Ridge
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler


def load(path, step):
    df = pd.read_csv(path)
    required = {'time', 'water_c', 'air_c', 'precip_mm'}
    if not required <= set(df):
        raise ValueError(f'Missing columns: {sorted(required - set(df))}')
    df['time'] = pd.to_datetime(df['time'], utc=True, errors='raise')
    if df.time.duplicated().any():
        raise ValueError('Duplicate timestamps; resolve against source first')
    freq = 'h' if step == 'hourly' else 'D'
    if (df.time != df.time.dt.floor(freq)).any():
        raise ValueError('Timestamps not on requested grid')
    df = df.set_index('time').sort_index().asfreq(freq)
    for key in ('water_c', 'air_c', 'precip_mm', 'flow_m3s', 'snow_cm'):
        if key in df:
            vals = pd.to_numeric(df[key], errors='raise').replace([np.inf, -np.inf], np.nan)
            if key in ('precip_mm', 'flow_m3s', 'snow_cm'):
                vals = vals.where(vals >= 0)
            df[key] = vals
    return df


def features(df, ppd):
    f = pd.DataFrame(index=df.index)
    f['air'] = df.air_c
    f['air_1d'] = df.air_c.shift(1).rolling(ppd, min_periods=ppd).mean()
    f['air_3d'] = df.air_c.rolling(3*ppd, min_periods=3*ppd).mean()
    f['rain_1d'] = np.log1p(df.precip_mm.rolling(ppd, min_periods=ppd).sum())
    f['rain_3d'] = np.log1p(df.precip_mm.rolling(3*ppd, min_periods=3*ppd).sum())
    # Seasonal features known at the issue time; no target data used.
    angle = 2*np.pi*(df.index.dayofyear.to_numpy()-1)/365.2425
    f['season_sin'], f['season_cos'] = np.sin(angle), np.cos(angle)
    for name in ('flow_m3s', 'snow_cm'):
        if name in df:
            f[name] = np.log1p(df[name])
    return f


def fit_model(df, f, cols, frozen, before, sample_weight=None):
    data = f[cols].copy()
    for key in frozen:
        data[key] = data[key].shift(1)
    data.insert(0, 'previous_water', df.water_c.shift(1))
    good = data.notna().all(axis=1) & df.water_c.notna() & (df.index < before)
    if good.sum() < max(30, 5*len(data.columns)):
        raise ValueError('Too few complete training observations')
    model = make_pipeline(StandardScaler(), Ridge(alpha=10.0))
    x, y = data.loc[good].to_numpy(), df.water_c.loc[good].to_numpy()
    if sample_weight is None:
        model.fit(x, y)
    else:
        w = np.asarray(sample_weight(y), dtype=float)
        if w.shape != y.shape or not np.isfinite(w).all() or (w <= 0).any():
            raise ValueError('Invalid sample weights')
        w = w / w.mean()  # keep Ridge regularization comparable across candidates
        model.fit(x, y, ridge__sample_weight=w)
    scale, ridge = model.steps[0][1], model.steps[1][1]
    weights = ridge.coef_/scale.scale_
    bias = ridge.intercept_-np.dot(weights, scale.mean_)
    return {'columns': list(data.columns), 'weights': weights, 'bias': float(bias),
            'frozen': frozen, 'n_train': int(good.sum())}


def predict(model, water, f, origins, horizon):
    """Never read water after origin. Flow/snow, if used, freeze at origin."""
    previous = water[origins].copy()
    out = np.empty((len(origins), horizon))
    if model is None:
        out[:] = previous[:, None]
        return out
    for k in range(1, horizon+1):
        inputs = [previous]
        for name in model['columns'][1:]:
            inputs.append(f[name][origins if name in model['frozen'] else origins+k])
        previous = model['bias'] + np.column_stack(inputs) @ model['weights']
        out[:, k-1] = previous
    return out


def evaluate(df, step, train_end, validation_end, threshold, stride_days=1):
    ppd = 24 if step == 'hourly' else 1
    horizon = 7*ppd
    train_end, validation_end = pd.Timestamp(train_end, tz='UTC'), pd.Timestamp(validation_end, tz='UTC')
    if not train_end < validation_end:
        raise ValueError('Chronological split required')
    f = features(df, ppd)
    f_array = {k: v.to_numpy() for k,v in f.items()}
    water = df.water_c.to_numpy()
    base = ['air', 'air_1d', 'air_3d', 'season_sin', 'season_cos']
    rain = base + ['rain_1d','rain_3d']
    specs = {'air_arx': (base, []), 'weather_arx': (rain, [])}
    optional = [name for name in ('flow_m3s','snow_cm') if name in f and f[name].notna().any()]
    if 'flow_m3s' in optional:
        specs['flow_arx'] = (rain+['flow_m3s'], ['flow_m3s'])
    if 'snow_cm' in optional:
        specs['snow_arx'] = (rain+optional, optional)
    models = {'persistence': None}
    for name, (cols, frozen) in specs.items():
        try:
            models[name] = fit_model(df, f, cols, frozen, train_end)
        except ValueError:
            # Missing optional hydro data must not prevent weather pilot.
            if name not in ('flow_arx','snow_arx'):
                raise
    origins = np.arange(0, max(0,len(df)-horizon), ppd*stride_days)
    target = water[origins[:,None] + np.arange(1,horizon+1)]
    valid = np.isfinite(water[origins]) & np.isfinite(target).all(axis=1)
    partitions = {'validation': (df.index[origins] >= train_end) & (df.index[origins+horizon] < validation_end),
                  'test': df.index[origins] >= validation_end}
    predictions = {name: predict(model,water,f_array,origins,horizon) for name,model in models.items()}
    # Score all candidates on identical origins. Optional hydro is compared
    # separately if it would otherwise remove useful weather-only periods.
    groups = {'weather': ['persistence','air_arx','weather_arx']}
    if 'flow_arx' in models:
        groups['with_flow'] = ['persistence','air_arx','weather_arx','flow_arx']
    if 'snow_arx' in models:
        groups['with_snow'] = ['persistence','air_arx','weather_arx']+(['flow_arx'] if 'flow_arx' in models else [])+['snow_arx']
    result = {'mode':'oracle hindcast using observed future weather, NOT operational forecast validation',
              'step':step,'threshold_c':threshold,'training_before':str(train_end),
              'validation_before':str(validation_end),'first':str(df.index.min()),'last':str(df.index.max()),
              'rows':len(df),'missing':{x:int(df[x].isna().sum()) for x in df},'groups':{}}
    for group, names in groups.items():
        common = valid.copy()
        for name in names:
            common &= np.isfinite(predictions[name]).all(axis=1)
        record = {'metrics':{}}
        for part, partition in partitions.items():
            keep = common & partition
            n = int(keep.sum())
            record['metrics'][part] = {'origins': n, 'models': {}}
            if n == 0:
                continue
            actual = target[keep]
            for name in names:
                pred = predictions[name][keep]
                err = pred-actual
                below, truth = pred < threshold, actual < threshold
                count_error = below.sum(axis=1)-truth.sum(axis=1)
                tp = int((below & truth).sum()); fn = int((~below & truth).sum()); fp = int((below & ~truth).sum())
                record['metrics'][part]['models'][name] = {
                    'mae_c':float(np.abs(err).mean()),'bias_c':float(err.mean()),
                    'mae_by_day_c':[float(np.abs(err[:, i*ppd:(i+1)*ppd]).mean()) for i in range(7)],
                    'threshold_count_mae':float(np.abs(count_error).mean()),
                    'threshold_count_unit':'hourly samples' if ppd==24 else 'daily means (NOT hours)',
                    'true_below_samples':int(truth.sum()),'missed_below_samples':fn,'false_below_samples':fp,
                    'origins_with_observed_below':int(truth.any(axis=1).sum()),
                    'origins_with_predicted_below':int(below.any(axis=1).sum()),
                    'threshold_count_mae_on_observed_cold_origins':float(np.abs(count_error[truth.any(axis=1)]).mean()) if truth.any() else None,
                    'winter_mae_c':float(np.abs(err[np.isin(df.index[origins[keep]].month,[11,12,1,2,3])]).mean()) if np.isin(df.index[origins[keep]].month,[11,12,1,2,3]).any() else None,
                    'recall':tp/(tp+fn) if tp+fn else None,'precision':tp/(tp+fp) if tp+fp else None}
        v = record['metrics']['validation']; test = record['metrics']['test']
        if v['origins'] and test['origins']:
            # Selection and uncertainty calibration use validation only.
            best = min(names,key=lambda name:v['models'][name]['mae_c'])
            keep_v, keep_t = common & partitions['validation'], common & partitions['test']
            record['selected_on_validation'] = best
            if int(keep_v.sum()) >= 30:
                residual = np.abs(predictions[best][keep_v]-target[keep_v])
                bands = np.quantile(residual, .9, axis=0)
                covered = np.abs(predictions[best][keep_t]-target[keep_t]) <= bands
                record['empirical_90pct_halfwidth_c'] = bands.tolist()
                record['test_pointwise_coverage'] = float(covered.mean())
                record['uncertainty_note'] = 'Empirical pointwise oracle hindcast residuals; not a simultaneous or operational weather interval.'
            model = models[best]
            record['candidate_parameters'] = None if model is None else {**model,'weights':model['weights'].tolist()}
        result['groups'][group] = record
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('input',type=Path); p.add_argument('--step',choices=['hourly','daily'],required=True)
    p.add_argument('--train-end',required=True); p.add_argument('--validation-end',required=True)
    p.add_argument('--threshold',type=float,default=3.0); p.add_argument('--out',type=Path,required=True)
    a=p.parse_args()
    result=evaluate(load(a.input,a.step),a.step,a.train_end,a.validation_end,a.threshold)
    a.out.write_text(json.dumps(result,indent=2,allow_nan=False)+'\n')
    print(f'{result["rows"]} rows; report: {a.out}; {result["mode"]}')

if __name__=='__main__':
    main()
