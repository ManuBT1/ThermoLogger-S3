# P0: Wetterprognose-Archiv und Kälteepisoden-Replay (01.01.2027)

## Status

Die erste archivinduzierte Rückprüfung des unveränderten thermischen
Stundenmodells `tau_120_weight_24` ist abgeschlossen. Keine ESP-Firmware,
kein OTA/Release, keine autonome Abschaltung. Daten von Bayerischem Landesamt
für Umwelt (GKD Hollfeld 24240503, vom Nutzer zur Verfügung gestellt) und DWD
bleiben privat; keine Einzelmessungen oder Wetterarchivdateien im Git-Repo.

## Tatsächliche Forecast-Quelle

Open-Meteo [Single Runs API](https://open-meteo.com/en/docs/single-runs-api):
einzelne ECMWF IFS HRES (9 km)-Läufe seit 14.03.2024, kein nachträglich
zusammengesetzter Verlauf und keine Reanalyse. Request: Modell `ecmwf_ifs`,
ungefährer Messort Hollfeld 49,94° N/11,29° E, UTC, 00 UTC-Lauf,
Lufttemperatur und Niederschlag, 8 Tage (192 Stunden). Die 168-h-
Wasserprognose beginnt nominell 08 UTC; damit sind 8 h Abstand zur
Modellinitialisierung berücksichtigt. Die tatsächliche historische
Veröffentlichungszeit und die Verfügbarkeit der GKD/DWD-Messungen am
nominellen Ausgabezeitpunkt sind nicht nachgewiesen. Das ist deshalb ein
retrospektives Replay echter archivierter Prognosen, keine nachgewiesene
Live-Betriebsgenauigkeit. Wettermodell/-Auflösung unterscheiden sich von
den Trainingsstationen des DWD; zwischen den Zeiträumen können auch
Modellversionsänderungen liegen.

150/150 geplante Läufe erfolgreich geladen: alle drei Kalendertage ab
01.10.2024 bis 23.12.2026, Monate Oktober–März, kein Sampling nach späteren
Wassertemperaturen. Rohantworten und Anforderungsparameter werden mit
Abholzeitpunkt privat gespeichert. Open-Meteo-Daten: [CC BY 4.0](https://open-meteo.com/en/license),
Anbieterbedingungen: [Terms](https://open-meteo.com/en/terms); freier API-
Zugang nur für nicht-kommerzielle Nutzung. Für einen gewerblichen
Ferienhausbetrieb ist vor Live-Integration ein geeigneter zulässiger
Anbieter-/Lizenzzugang zu klären. Keine bezahlte API beauftragt.

## Reproduzierbarkeit

DWD und GKD (SHA-256 siehe vorherige Dokumentation) aus dem bisherigen
Projekt übernommen. Stundenpipeline erneut mit Original-GKD-ZIP und
dwd_hourly.csv ausgeführt: identisches aligned_hourly.csv, SHA-256
`7129c69547c23e569673f781b5a27ba1bd12cf449c1dd39f935a7d4cf81ec498`.

```bash
python tools/forecast/archive_single_runs.py --start 2024-10-01 --end 2026-12-23 --stride 3 --workers 6 --out archive
python tools/forecast/validate_archived_runs.py hourly/aligned_hourly.csv archive docs/forecast/thermal_metrics.json --gkd-zip ORIGINAL_GKD.zip --out archive_replay_metrics.json
(cd tools/forecast && python -m unittest -v)
```

Zum Zeitpunkt der Ausgabe wird das letzte Stundenmittel als verfügbar
angenommen. 72 h gemessene Wetterhistorie bis zum Ursprung, danach nur
ein eingefrorener archivierter Wetterlauf. Kein Rückgriff auf zukünftige
Wasser- oder Abflusswerte. Tatsächlich später gemessenes Wetter wird
ausschließlich zum Vergleichs-Oracle verwendet. 144 vollständige
Fenster, sechs wegen fehlender Wasserstunden ausgeschlossen. 61
Kalibrierungsfenster (Herbst/Winter 2024/25, vor 01.10.2025), 83
chronologisch spätere Replay-Testfenster (02.10.2025–23.12.2026).
Der Testzeitraum wurde bereits im Oracle-Hindcast betrachtet und ist
kein vollständig blinder Test. Die Punktparameter wurden nicht neu auf
diesem Testdatensatz trainiert. Überlappende Horizonte führen zu
Mehrfachzählung derselben tatsächlichen Stunden: 967 kalte Testpunkte
entsprechen 411 eindeutigen kalten Zielstunden.

## Ergebnis (83 Replay-Testfenster, mittlerer absoluter Fehler)

| Modell | Alle Temperaturen | <3 °C | 3–5 °C |
|---|---:|---:|---:|
| Persistenz (letztes Stundenmittel) | 1,350 K | 1,615 K | 1,378 K |
| Unverändert, mit später gemessenem Wetter (Oracle) | 0,508 K | 0,594 K | 0,457 K |
| Unverändert, echter Archivlauf | 0,717 K | 1,152 K | 0,705 K |
| Explorative Kältekorrektur, echter Archivlauf | 0,718 K | 1,168 K | 0,713 K |

| Vorlauf | MAE alle | MAE tatsächlich <3 °C | MAE tatsächlich 3–5 °C |
|---|---:|---:|---:|
| 1–24 h | 0,512 | 0,436 | 0,433 |
| 25–72 h | 0,671 | 0,942 | 0,656 |
| 73–168 h | 0,791 | 1,440 | 0,809 |

Die Explorationskorrektur (zwei begrenzte, kältegewichtete Parameter;
nur Kalibrierungszeitraum) verschlechtert die Kälte-MAE und wird **nicht**
übernommen. Systematisch zu warme Punktprognosen im kalten Band
(Bias +0,998 K im Replay-Test). Das unveränderte Modell erkennt nur
41,1 % der tatsächlich kalten Vorhersagepunkte. Greedy 1:1-Matching
aller überlappenden Episoden pro Fenster: 61 beobachtete Fensterepisoden,
19 Treffer, 42 verfehlt, 2 falsche, bei 21 prognostizierten Episoden.
Keine unabhängigen 61 Ereignisse. Fehler nur für nicht zensierte,
überlappende Fälle: Start 16,2 h (n=9), Ende 9,9 h (n=16),
Dauer 24,3 h (n=6). Kaltstundenanzahl-MAE je kaltem Fenster 28,45 h.
Die Stichprobe ist für belastbare zeitgenaue Aussagen zu klein.

## Warnung und Unsicherheit (getrennt vom Punktwert)

| Vorwarnung | Recall kalte Punkte | Präzision | falsch positive Punkte |
|---|---:|---:|---:|
| Punktwert <3 °C | 41,1 % | 72,2 % | 153 |
| Punktwert <4 °C | 74,7 % | 51,0 % | 694 |
| Nur auf Kalibrierung gewählte Marge 1,6 K (Punktwert <4,6 °C) | 90,9 % | 33,8 % | 1718 |
| Untergrenze empirisches Band <3 °C | 64,4 % | 57,3 % | 464 |

Die Marge 1,6 K wurde auf Kalibrierung anhand eines angestrebten
Recalls von 95 % ausgewählt; dort 97,2 %, im Replay nur 90,9 %.
Keine Warnschwelle für eine automatische Abschaltung freigegeben.
Bei Warnungen handelt es sich um Punkte überlappender Fenster, nicht
um unabhängige Alarme. 80%-Residualband, konditioniert auf
Prognosewert und Vorlaufgruppe, Quantile nur auf Kalibrierung.
Bei dünn besetzten Zellen Rückfall auf Vorlaufgruppe bzw. global.
Banddeckung im späteren Replay 76,0 % gesamt, unter 3 °C nur 40,4 %;
mittlere Bandbreite 2,06 K. **Keine hinreichende Kälte-Risikokalibrierung**.
Die Kalibrierung hat nur 30 eindeutige kalte Zielstunden; Quantile sind
korreliert und keine garantierten Konfidenzintervalle.

## Qualitätsstatus

Zusätzlicher Offline-Sprungtest (beide direkt benachbarten Viertelstunden
innerhalb 0,6 K, beidseitige Abweichung des mittleren Wertes mindestens 3 K
in derselben Richtung) flaggt 55 Einzelwerte/50 Stunden in der gesamten
Historie. Keine Änderung der Replay-Ergebnisse durch Maskierung dieser
Stunden. Das ist lediglich eine Sensitivitätsprüfung, keine amtliche
Korrektur und wegen beidseitiger Nachbarn kein kausaler Live-QC-Filter.
Nur amtlich geprüfte Wasserstunden: 61 Kalibrierungsfenster, aber
kein vollständiges Replay-Testfenster nach 01.10.2025, da 2026 noch
Rohdaten. Aussage zum Rohdaten-Einfluss im Test nicht möglich.
Alle 25 Python-Softwaretests erfolgreich (17 Bestand, 8 neue).

## Entscheidung und nächster Schritt

Das Prognosemodul bringt einen Vorteil gegenüber Persistenz, ist jedoch
für präzise Kälteepisoden noch unzureichend. Noch keine produktive
Warnung oder Wärmepumpensteuerung. Nächste Priorität: ab Januar 2027
unveränderliche Live-Läufe mitsamt tatsächlichem Abrufzeitpunkt
und lokalen Messwerten sammeln; unabhängigen Winter nicht für laufende
Parameterauswahl verwenden. Außerdem DWD-Stations-/ECMWF-Forcing-
Differenz im Kältebereich, alternative meteorologische Modelle,
mehr Kälteepisoden für Kalibrierung und lokale Wadendorf-Sensorik prüfen.
Architekturentscheidung ESP32 vs. Home Assistant noch nicht getroffen.

Privates Roharchiv: `ThermoLogger_Wiesent_ECMWF_Archiv_2027-01-01.zip`,
SHA-256 `c5dcfa45b17b10816f199c4124cf7498e0ce1c55d6d4fbc5078cb34fa4b4d9dc`.
