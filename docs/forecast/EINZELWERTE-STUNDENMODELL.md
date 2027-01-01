# GKD-Einzelwerte und thermisches Stundenmodell – 01.01.2027

Datenquelle: Bayerisches Landesamt für Umwelt, www.gkd.bayern.de.
Original-Export vom Benutzer bereitgestellt (ZIP, SHA-256
`62480b5f2f776ef0ad06d96bc50245bc73639e0ce9e041e971a50d2425ad91db`).
Originaldaten bleiben privat und unverändert. Dieses Repository speichert nur
Verarbeitungscode, aggregierte Prüfberichte und Modellparameter für Entwicklung.

## Datenqualität und Zeitbezug

| Messgröße | Originalzeilen | Gültige Analysewerte nach QC |
|---|---:|---:|
| Wassertemperatur | 420489 | 403237 |
| Abfluss | 1969441 | 499529 |
| Wasserstand | 2214817 | 499681 |

Wassertemperatur beginnt 30.09.2012 00:00 MEZ, endet 31.12.2026 00:00 MEZ;
Abfluss beginnt 01.11.1970, Wasserstand 01.11.1963. Auswertung beschränkt auf
30.09.2012–31.12.2026. Keine Duplikate oder Zeitstempel außerhalb des 15-Minuten-
Gitters. Zeitbezug MEZ (fest UTC+1) ist jetzt explizit durch Export belegt;
Sommerzeit darf nicht angewandt werden. Wassertemperatur: 16.630 explizit
fehlende Werte, zusätzliche Zeitlücken, 622 vorhandene Werte an Tagen mit
mindestens einem lokal unplausiblen Wert <−0,5 oder >25 °C ausgefiltert.
337.646 gültige amtlich geprüfte Werte, 65.591 gültige Rohdatenwerte nach eigener
Plausibilitätsprüfung (2026 ausschließlich Rohdaten). Kein Ersatz fehlender
Werte, Rohdaten und Prüfstatus bleiben getrennt. Wasserstand nur QA, nicht
als Ersatz für Abfluss. 100.737 Stundenmittel aus je vier gültigen, aufeinander-
folgenden 15-Minuten-Werten; 100.723 gemeinsam mit den DWD-Wetterwerten.
Stundenmittel sind am Ende des Intervalls gelabelt, damit kein Wasserwert nach
Ausgabezeit im Modell verwendet wird. Niederschlag und Temperatur DWD mit
Original-UTC-Stundenlabels, keine künstliche Verschiebung.

5719 Viertelstundenwerte unter 3 °C. 1429,5 h im beobachteten Linksabtastungs-
Intervallverfahren (nur mit vorhandener Nachbarstichprobe), 1402,5 h mit beiden
Endpunkten <3 °C. 216 Übergangsintervalle; exakte Zeitpunkte innerhalb der 15
Minuten und Lücken sind unbekannt. Längste Folge benachbarter kalter Werte
207,75 h. Jahreswerte in `hourly_qa.json`; 2012–2014 keine kalten Werte in der
lückenhaften Stichprobe, nicht als Nachweis frostfreier Jahre interpretieren.

## Modelle und Vorläufigkeit

Zeittrennung wie früher: bis 30.09.2021 Training, bis 30.09.2024 Validierung,
ab 01.10.2024 Test. 846 eindeutige Stundenmittel unter 3 °C im Training,
174 in Validierung, 451 im Test. Ausgabe einmal pro Tag, 168 aufeinanderfolgende
Stunden; nur komplette Wasser-/Wetterfenster. Verglichen werden vorhandene
Ein-Schritt-ARX, Kältegewichtung, Blend, Frostgedächtnis, Abfluss sowie neues
Horizontmodell. Abfluss im Horizont am Ursprung eingefroren; kein wahrer
zukünftiger Abfluss verwendet. Gewässerzufluss/Schnee und Gebietshydrologie
später weiter prüfen.

`thermal_horizon.py`: stabiler autoregressiver Temperaturansatz
`T[k]=a*T[k-1]+(1-a)*(b + w·Wetter[k])` mit `a=exp(-1/tau)`.
Für festes tau linearer Fit über den gesamten Sieben-Tage-Horizont (nicht
nur MSE nächster Stunde), Gewichte 1/6/24 und tau 12/24/48/72/120 Stunden
verglichen. Modellwahl über Validierungs-Risikoscore (60 % unter 3 °C,
30 % 3–5 °C, 8 % 5–10 °C, 2 % ab 10 °C). Validierung wählt tau=120 h,
Kältegewicht=24. Das ist ein effektiver Modellparameter, **kein Nachweis**
einer physikalischen Aufenthaltszeit oder Grundwasserlaufzeit.

| Testtemperaturbereich | Referenz ARX MAE K | Gewähltes Horizontmodell MAE K |
|---|---:|---:|
| unter 3 °C | 0,633 | 0,578 |
| 3 bis <5 °C | 0,554 | 0,442 |
| 5 bis <10 °C | 0,457 | 0,494 |
| ab 10 °C | 0,701 | 0,981 |

Test: 771 vollständige Ausgabefenster (925 Validierung), 3087 kalte
Vorhersagepunkte aus überlappenden Horizonten, nicht 3087 unabhängige
Stunden. Referenz 1161 verfehlt / 375 falsch positiv, gewähltes Modell
1064 / 384. MAE der Gesamtzahl kalter Stunden pro tatsächlich kaltem
7-Tage-Fenster 15,5 h → 14,7 h. Für erste überlappende, nicht links-/rechts-
zensierte Episode: Start-MAE 2,29 h (14 Fälle), Ende-MAE 14,66 h (32 Fälle).
34/66 beobachtete erste Episodenfenster ohne Überlappung der ersten
prognostizierten Episode (Referenz 21/66). Daher kein Beleg für zuverlässige
Start-/Endezeit, keine automatische WP-Steuerung. Die Kälte-MAE verbessert
sich, das Ende ist noch deutlich zu ungenau. Keine Wahl anhand des Tests.

Vorwarnung getrennt vom punktgenauen Temperaturwert. Vorab definierte
Sensitivität im wiederverwendeten Test (Stunden-Vorhersagepunkte):
3,0 °C 65,5 % erkannt/384 Fehlwarnungen; 3,5 °C 82,2 %/1174;
4,0 °C 94,8 %/3154; 4,5 °C 99,8 %/6892. Die auf Validierung gewählte
Marge 0,6 K erreicht im Test 84,5 % (1424 Fehlwarnpunkte). Keine der Margen
ist eine geprüfte operative Sicherheitsgrenze.

**Oracle-Hindcast:** Zukunftswetter sind gemessene historische Beobachtungen,
keine zum Ausgabezeitpunkt bekannten Wettervorhersagen. Der testweise
Zeitabschnitt wurde im Vorprojekt bereits betrachtet, und enthält Rohdaten.
Vor produktivem Einsatz echte historische Vorhersage-Ausgaben, unabhängige
Kälteperioden, lokaler Vergleich zur Mühle, Prognoseintervalle und Hardware-
Messungen erforderlich. Die Firmware ist nicht geändert.

## Reproduzieren

```bash
python tools/forecast/prepare_hourly.py ORIGINAL_GKD.zip dwd_hourly.csv --out-dir hourly
python tools/forecast/train.py hourly/aligned_hourly.csv --step hourly --train-end 2021-10-01 --validation-end 2024-10-01 --out hourly/hourly_pilot_metrics.json
python tools/forecast/cold_focus.py hourly/aligned_hourly.csv --step hourly --train-end 2021-10-01 --validation-end 2024-10-01 --out hourly/hourly_cold_metrics.json
python tools/forecast/thermal_horizon.py hourly/aligned_hourly.csv --train-end 2021-10-01 --validation-end 2024-10-01 --out hourly/thermal_metrics.json
(cd tools/forecast && python -m unittest -v)
```

17 synthetische Pipeline-Tests bestanden. Neu: MEZ-Umrechnung, fehlende
Viertelstunden, Nichtüberbrückung von Lücken, Episodenzensierung und
exakte Übereinstimmung der ungerollten Horizontberechnung mit rekursiver
Firmware-fähiger Formel. Keine ESP-Kompilierung oder Hardwaretests.

**P0-Update:** Der Rücktest mit 150 echten archivierten ECMWF-Wetterläufen
und getrennten Kälteepisoden-/Unsicherheitskennzahlen ist in
[ARCHIVPROGNOSEN-P0.md](ARCHIVPROGNOSEN-P0.md) dokumentiert.
Kein produktiver Prognosebetrieb oder Release freigegeben.
