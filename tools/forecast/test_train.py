"""Synthetic pipeline/regression checks; not measurements or model-quality evidence."""
import tempfile
import unittest
from pathlib import Path

import numpy as np
import pandas as pd

from train import load, features, fit_model, predict, evaluate


class ForecastTests(unittest.TestCase):
    def make_data(self, step='daily'):
        idx = pd.date_range('2019-01-01', '2022-01-01', freq='D' if step=='daily' else 'h', tz='UTC', inclusive='left')
        n = len(idx); ppd = 1 if step=='daily' else 24
        rng = np.random.default_rng(42)
        air = 7+11*np.sin(2*np.pi*np.arange(n)/(365.25*ppd)-1.5)+rng.normal(0,1,n)
        rain = rng.gamma(.5,.4,n)
        water = np.empty(n); water[0]=4
        for i in range(1,n):
            water[i] = .86*water[i-1]+.14*(.6*air[i]+2.5)+rng.normal(0,.05)
        return pd.DataFrame({'water_c':water,'air_c':air,'precip_mm':rain},index=idx)

    def test_grid_duplicate_and_gap(self):
        with tempfile.TemporaryDirectory() as d:
            path=Path(d)/'data.csv'
            df=self.make_data().iloc[:8].drop(self.make_data().index[3]); df.index.name='time'
            df.to_csv(path)
            restored=load(path,'daily')
            self.assertEqual(len(restored),8); self.assertTrue(np.isnan(restored.water_c.iloc[3]))
            pd.concat([df,df.iloc[:1]]).to_csv(path)
            with self.assertRaisesRegex(ValueError,'Duplicate'):
                load(path,'daily')

    def test_prediction_does_not_read_future_water_or_flow(self):
        df=self.make_data(); df['flow_m3s']=2+df.precip_mm
        f=features(df,1); model=fit_model(df,f,['air','flow_m3s'],['flow_m3s'],pd.Timestamp('2020-01-01',tz='UTC'))
        origin=np.array([400]); values=df.water_c.to_numpy().copy(); feat={k:v.to_numpy().copy() for k,v in f.items()}
        p=predict(model,values,feat,origin,7)
        values[401:408]=999; feat['flow_m3s'][401:408]=999
        np.testing.assert_array_equal(p,predict(model,values,feat,origin,7))

    def test_separate_intervals_and_threshold_metrics(self):
        df=self.make_data()
        report=evaluate(df,'daily','2020-01-01','2021-01-01',3.0)
        g=report['groups']['weather']; self.assertGreater(g['metrics']['test']['origins'],300)
        self.assertIn(g['selected_on_validation'],['air_arx','weather_arx','persistence'])
        self.assertEqual(g['metrics']['test']['models']['air_arx']['threshold_count_unit'],'daily means (NOT hours)')
        self.assertEqual(len(g['empirical_90pct_halfwidth_c']),7)
        self.assertTrue(0<=g['test_pointwise_coverage']<=1)
        # Removing a target observation removes every seven-day origin crossing it.
        df.loc[pd.Timestamp('2021-06-01',tz='UTC'),'water_c']=np.nan
        after=evaluate(df,'daily','2020-01-01','2021-01-01',3.0)
        self.assertEqual(after['groups']['weather']['metrics']['test']['origins'],g['metrics']['test']['origins']-8)

    def test_hourly_horizon(self):
        df=self.make_data('hourly')
        report=evaluate(df,'hourly','2020-01-01','2021-01-01',3.0)
        g=report['groups']['weather']
        self.assertEqual(len(g['empirical_90pct_halfwidth_c']),168)
        self.assertEqual(g['metrics']['test']['models']['weather_arx']['threshold_count_unit'],'hourly samples')

    def test_no_selection_without_validation(self):
        df=self.make_data()
        report=evaluate(df,'daily','2020-01-01','2020-01-02',3.0)
        self.assertNotIn('selected_on_validation',report['groups']['weather'])

if __name__=='__main__':
    unittest.main()
