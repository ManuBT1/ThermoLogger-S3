import unittest
import numpy as np
import pandas as pd
from cold_focus import cold_weights, blend_prediction, evaluate_cold, metrics, select_margin
from train import features,fit_model

class ColdFocusTests(unittest.TestCase):
    def test_temperature_weight(self):
        x=np.array([-2,3,5,7.5,10,20.])
        np.testing.assert_array_equal(cold_weights(x,3,10,6),[6,6,6,3.5,1,1])
        with self.assertRaises(ValueError):cold_weights(x,3,5,6)

    def test_separate_warning_not_a_temperature_edit(self):
        truth=np.array([[2.9,3.1,9.0,12.0]])
        pred=np.array([[3.2,3.4,8.5,13.0]])
        old=metrics(truth,pred,3,10);new=metrics(truth,pred,3,10,.5)
        self.assertEqual(old['fn'],1);self.assertEqual(new['fn'],0);self.assertEqual(new['fp'],1)
        self.assertEqual(old['mae_c'],new['mae_c']);self.assertEqual(old['risk_score_c'],new['risk_score_c'])
        self.assertEqual(select_margin(truth,pred,3,10)['margin_c'],.3)

    def test_no_cold_data_no_warning_calibration(self):
        truth=np.array([[5.,6.]])
        self.assertIsNone(select_margin(truth,truth,3,10))

    def test_blending_uses_no_future_water(self):
        idx=pd.date_range('2019-01-01',periods=100,tz='UTC',freq='D')
        x=np.arange(len(idx));df=pd.DataFrame({'air_c':np.cos(x/10)*7,'water_c':4+np.cos(x/10)*3,'precip_mm':0.},index=idx)
        f=features(df,1);cols=['air','air_1d','air_3d'];base=fit_model(df,f,cols,[],idx[70]);cold=fit_model(df,f,cols,[],idx[70],lambda y:cold_weights(y))
        arr={k:v.to_numpy() for k,v in f.items()};water=df.water_c.to_numpy().copy();origin=np.array([80]);p=blend_prediction(base,cold,water,arr,origin,7,3,10)
        water[81:88]=999;np.testing.assert_array_equal(p,blend_prediction(base,cold,water,arr,origin,7,3,10))

    def test_selection_not_affected_by_test_targets(self):
        idx=pd.date_range('2018-01-01','2022-01-01',freq='D',tz='UTC',inclusive='left');x=np.arange(len(idx))
        air=6+10*np.sin(2*np.pi*x/365.25-1.5)
        df=pd.DataFrame({'air_c':air,'water_c':5+4*np.sin(2*np.pi*(x-3)/365.25-1.5),'precip_mm':np.zeros(len(idx))},index=idx)
        a=evaluate_cold(df,'daily','2020-01-01','2021-01-01')
        df.loc[df.index>=pd.Timestamp('2021-01-01',tz='UTC'),'water_c']+=1.2
        b=evaluate_cold(df,'daily','2020-01-01','2021-01-01')
        self.assertEqual(a['selected_on_validation'],b['selected_on_validation']);self.assertEqual(a['warning_rule']['margin_c'],b['warning_rule']['margin_c'])
        self.assertNotEqual(a['metrics']['test'],b['metrics']['test'])

if __name__=='__main__':unittest.main()
