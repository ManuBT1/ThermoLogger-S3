import json
from pathlib import Path
import tempfile
import unittest
import numpy as np
import pandas as pd
from archive_single_runs import ENDPOINT, request_params, run_dates
from validate_archived_runs import (read_run, forecast, episodes, episode_scores,
    quantile_bounds, apply_bounds, fit_cold_correction, apply_cold_correction, isolated_spikes,H)


class ReplayTests(unittest.TestCase):
    def setUp(self):
        self.init=pd.Timestamp('2026-01-15',tz='UTC')
        self.origin=self.init+pd.Timedelta(hours=8)
        self.history=pd.DataFrame({'air_c':0.,'precip_mm':0.},
            index=pd.date_range(end=self.origin,periods=72,freq='h'))
        self.future=pd.DataFrame({'air_c':2.,'precip_mm':0.},
            index=pd.date_range(self.origin+pd.Timedelta(hours=1),periods=H,freq='h'))
        self.params={'a':.5,'columns':['equilibrium_bias','air'],'weights':[0.,1.]}

    def test_calendar_sampling_not_based_on_outcomes(self):
        dates=run_dates('2025-03-30','2025-10-06',3)
        self.assertTrue(all(d.month in (10,11,12,1,2,3) for d in dates))
        self.assertEqual(dates[0],pd.Timestamp('2025-03-30'))

    def test_forecast_runs_on_archive_not_future_observation(self):
        first=forecast(self.history,self.future,4.,self.params)
        self.assertAlmostEqual(first[0],3.)
        self.assertAlmostEqual(first[-1],2.)
        changed=self.future.copy();changed['air_c']=4.
        self.assertAlmostEqual(forecast(self.history,changed,4.,self.params)[0],4.)
        extra=self.future.assign(water_c=999.)
        np.testing.assert_array_equal(first,forecast(self.history,extra,4.,self.params))

    def test_missing_and_wrong_time_forcing_rejected(self):
        bad=self.future.copy();bad.iloc[4,0]=np.nan
        with self.assertRaises(ValueError):forecast(self.history,bad,4.,self.params)
        bad=self.future.copy();bad.index=bad.index+pd.Timedelta(hours=1)
        with self.assertRaises(ValueError):forecast(self.history,bad,4.,self.params)

    def test_archive_metadata_and_grid(self):
        ticks=pd.date_range(self.init,periods=192,freq='h')
        data={'endpoint':ENDPOINT,'request':request_params(self.init),'response':{
          'utc_offset_seconds':0,'hourly_units':{'temperature_2m':'°C','precipitation':'mm'},
          'hourly':{'time':[t.strftime('%Y-%m-%dT%H:%M') for t in ticks],
          'temperature_2m':[2.]*192,'precipitation':[None]+[0.]*191}}}
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'run.json';p.write_text(json.dumps(data))
            t,f=read_run(p);self.assertEqual(t,self.init);self.assertEqual(len(f),192)
            self.assertTrue(np.isnan(f.precip_mm.iloc[0]))
            data['response']['hourly']['time'][2]=data['response']['hourly']['time'][1]
            p.write_text(json.dumps(data))
            with self.assertRaises(ValueError):read_run(p)

    def test_episode_split_and_censored_boundary(self):
        t=np.array([[True,True,False,True,True,True,False,False]])
        p=np.array([[True,False,False,False,True,False,True,False]])
        self.assertEqual(episodes(t[0]),[(0,2),(3,6)])
        r=episode_scores(t,p)
        self.assertEqual(r['matched'],2);self.assertEqual(r['false'],1)
        self.assertEqual(r['start']['n'],1);self.assertEqual(r['end']['n'],2)
        self.assertEqual(r['duration']['n'],1)

    def test_intervals_use_calibration_only_and_sparse_fallback(self):
        p=np.full((6,H),6.);y=p-1
        bounds=quantile_bounds(y,p)
        self.assertEqual(bounds['1-24:0']['source'],'lead_fallback')
        later=np.full((2,H),2.);lo,hi=apply_bounds(later,bounds)
        np.testing.assert_array_equal(lo,later-1);np.testing.assert_array_equal(hi,later-1)

    def test_offline_spike_requires_adjacent_agreeing_neighbors(self):
        ticks=pd.date_range(self.init,periods=7,freq='15min')
        q=pd.Series([10.,1.,10.1,np.nan,2.,10.,11.],index=ticks)
        self.assertEqual(list(isolated_spikes(q)),[ticks[1]])

    def test_correction_is_bounded_and_no_effect_above_six(self):
        p=np.full((6,H),3.);y=p-2
        correction=fit_cold_correction(y,p)
        changed=apply_cold_correction(p,correction)
        self.assertLess(float(changed.mean()),3.)
        self.assertLessEqual(float(np.abs(changed-p).max()),1.5)
        warm=np.full((1,H),7.)
        np.testing.assert_array_equal(warm,apply_cold_correction(warm,correction))

if __name__=='__main__':unittest.main()
