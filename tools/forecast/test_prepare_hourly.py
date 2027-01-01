import tempfile
import unittest
from pathlib import Path
from zipfile import ZipFile
import pandas as pd
import numpy as np
from prepare_hourly import read_gkd,screen,hour_mean,cold_summary
from cold_focus import episode_metrics
from thermal_horizon import design,fit_design

class HourlyTests(unittest.TestCase):
    def test_fixed_mez_and_original_quality(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'archive.zip'
            with ZipFile(p,'w') as z:
                z.writestr('fluesse-wassertemperatur/24240503_beginn_bis_31.12.2026_ezw_0.csv','Zeitbezug:;MEZ\nMessstellen-Nr.:;24240503\n\nDatum;Wassertemperatur [°C];Prüfstatus\n2024-07-01 12:00;3,1;Geprueft\n2024-07-01 12:15;;Rohdaten\n')
            with ZipFile(p) as z:q,_=read_gkd(z,'wassertemperatur')
            self.assertEqual(q.index[0],pd.Timestamp('2024-07-01T11:00:00Z'));self.assertEqual(q.iloc[0].water_c,3.1);self.assertEqual(q.iloc[1].status,'Rohdaten');self.assertTrue(pd.isna(q.iloc[1].water_c))

    def test_hour_end_and_gap_no_interpolation(self):
        idx=pd.date_range('2024-01-01T00:15:00Z',periods=8,freq='15min')
        q=pd.DataFrame({'water_c':[1,2,3,4,1,np.nan,3,4]},index=idx)
        h=hour_mean(q,'water_c');self.assertEqual(h.index[0],pd.Timestamp('2024-01-01T01:00:00Z'));self.assertEqual(h.iloc[0].water_c,2.5);self.assertTrue(pd.isna(h.iloc[1].water_c))

    def test_cold_duration_does_not_bridge_missing_quarters(self):
        idx=pd.DatetimeIndex(['2024-01-01T00:00Z','2024-01-01T00:15Z','2024-01-01T00:45Z','2024-01-01T01:00Z','2024-01-01T01:15Z'])
        q=pd.DataFrame({'water_c':[2,2,2,2,4]},index=idx)
        r=cold_summary(q,3);self.assertEqual(r['both_endpoints_below_hours'],.5);self.assertEqual(r['left_sampled_cold_hours_with_next_sample'],.75);self.assertEqual(r['longest_adjacent_below_run_hours'],.25)

    def test_first_episode_censoring_and_overlap(self):
        a=np.array([[False,True,True,False],[True,True,False,False],[False,False,True,True]])
        p=np.array([[False,False,True,False],[True,False,False,False],[True,False,False,False]])
        m=episode_metrics(a,p);self.assertEqual(m['start_timing_n'],1);self.assertEqual(m['first_start_mae_steps'],1);self.assertEqual(m['end_timing_n'],2);self.assertEqual(m['observed_first_episode_not_overlapping'],1)

    def test_thermal_design_equals_recurrence(self):
        f={'air':np.array([2.,3.,5.,4.,1.])};origins=np.array([0]);h=4;tau=24;b=np.array([2.,.5]);x,carry=design(f,['air'],origins,h,tau)
        got=6*carry+x[0]@b;a=np.exp(-1/tau);t=6;expected=[]
        for k in range(1,5):t=a*t+(1-a)*(b[0]+b[1]*f['air'][k]);expected.append(t)
        np.testing.assert_allclose(got,expected)

if __name__=='__main__':unittest.main()
