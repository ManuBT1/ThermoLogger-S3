import tempfile
import unittest
from pathlib import Path
import pandas as pd
from prepare_daily import prepare

class PrepareTests(unittest.TestCase):
    def test_missing_and_daily_cold_classification(self):
        with tempfile.TemporaryDirectory() as d:
            water=Path(d)/'water.csv'; weather=Path(d)/'weather.csv'
            water.write_text('date,water_c,water_min_c,water_max_c\n2025-01-01,2,1,2.9\n2025-01-02,3,2,4\n2025-01-04,4,3,5\n')
            weather.write_text('date,air_c,precip_mm\n2025-01-01,-2,0\n2025-01-02,-1,\n2025-01-04,1,2\n')
            df,summary=prepare(water,weather)
            self.assertEqual(len(df),4); self.assertTrue(pd.isna(df.iloc[2].water_c))
            self.assertEqual(summary['complete_weather_water_days'],2)
            self.assertEqual(summary['extrema_classification'],{'all_recorded_values_below_days':1,'no_recorded_values_below_days':1,'mixed_or_boundary_days':1,'missing_extrema_days':1})

    def test_invalid_extrema(self):
        with tempfile.TemporaryDirectory() as d:
            water=Path(d)/'water.csv'; weather=Path(d)/'weather.csv'
            water.write_text('date,water_c,water_min_c,water_max_c\n2025-01-01,1,2,3\n')
            weather.write_text('date,air_c,precip_mm\n2025-01-01,3,0\n')
            with self.assertRaisesRegex(ValueError,'Inconsistent'):
                prepare(water,weather)

if __name__=='__main__':
    unittest.main()
