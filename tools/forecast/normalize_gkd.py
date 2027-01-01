#!/usr/bin/env python3
"""Normalize GKD Hollfeld daily table extract (decimal comma, native date labels).

Input TSV is the verbatim numerical cell extract from the official table, NOT the
official downloadable GKD CSV. It does not contain GKD quality flags, counts or
timezone metadata. No imputation. Separate quality-controlled output retains all
dates and diagnostic flags; only excludes suspect values from model columns.
Run from any directory: python3 normalize_gkd.py
"""
from csv import DictReader, DictWriter
from datetime import datetime, date, timedelta
from pathlib import Path
import math
BASE = Path(__file__).resolve().parent
WATER = "water"
FLOW = "flow"
CURRENT_DAY = date(2027, 1, 1)
FIRST_DAY = date(2012, 9, 30)
def parse_value(v):
    if v in ("--", ""): return None
    return float(v.replace(",", "."))
def read_raw(kind):
    inp = BASE / "source" / f"gkd_hollfeld_{kind}_table.tsv"
    rows = {}
    with inp.open(encoding="utf-8", newline="") as f:
        for row in DictReader(f, delimiter="\t"):
            d = datetime.strptime(row["Datum"], "%d.%m.%Y").date()
            if d in rows: raise ValueError(f"{kind}: duplicate {d}")
            rows[d] = tuple(parse_value(row[c]) for c in ("Mittelwert", "Minimum", "Maximum"))
    assert set(rows) == {FIRST_DAY+timedelta(days=i) for i in range((CURRENT_DAY-FIRST_DAY).days+1)}, f"{kind}: date coverage mismatch"
    return rows
def parse_rows(kind, rows):
    fields = ("water_c","water_min_c","water_max_c") if kind==WATER else ("flow_m3s","flow_min_m3s","flow_max_m3s")
    raw, qc = [], []
    for d, (mean, low, high) in sorted(rows.items()):
        source_status = "Tageswert laufender Tag (unvollständig)" if d==CURRENT_DAY else (
            "Datenlücke" if mean is None else "Tageswerte (Prüfstatus unbekannt)"
        )
        raw_row = {"date": d.isoformat(), **dict(zip(fields, (mean, low, high))), "source_status": source_status}
        raw.append(raw_row)
        flags = []
        values = (mean, low, high)
        finite = [v for v in values if v is not None]
        exclude = False
        if not finite:
            flags.append("MISSING")
        elif len(finite)!=3:
            flags.append("PARTIAL_MISSING")
        if any(not math.isfinite(v) for v in finite):
            flags.append("NONFINITE"); exclude=True
        if any(a>b for a,b in [(low,mean),(mean,high),(low,high)] if a is not None and b is not None):
            flags.append("INCONSISTENT_MIN_MEAN_MAX"); exclude=True
        # A conservative screen for this particular cool freshwater river, not
        # a universal physical range nor an official GKD quality decision.
        if kind==WATER and any(v < -0.5 or v > 25.0 for v in finite):
            flags.append("SUSPECT_WATER_OUTLIER"); exclude=True
        if kind==FLOW and any(v < 0 for v in finite):
            flags.append("NEGATIVE_DISCHARGE"); exclude=True
        if d==CURRENT_DAY:
            flags.append("INCOMPLETE_CURRENT_DAY"); exclude=True
        qc_row = dict(raw_row)
        if exclude:
            qc_row.update({c:None for c in fields})
        qc_row["qc_flags"] = ";".join(flags) if flags else "PASS_SCREEN"
        qc_row["model_mean_available"] = int(qc_row[fields[0]] is not None)
        qc.append(qc_row)
    return raw, qc
def write_csv(name, rows):
    with (BASE / name).open("w",encoding="utf-8",newline="") as f:
        w=DictWriter(f, fieldnames=list(rows[0]), lineterminator="\n"); w.writeheader(); w.writerows(rows)
if __name__=="__main__":
    for kind in (WATER,FLOW):
        raw,qc=parse_rows(kind, read_raw(kind))
        write_csv(f"gkd_hollfeld_{kind}_daily_full.csv",raw)
        write_csv(f"gkd_hollfeld_{kind}_daily_qc.csv",qc)
        print(kind,len(qc),"model means:",sum(r["model_mean_available"] for r in qc))
        from collections import Counter
        print(Counter(r["qc_flags"] for r in qc))
