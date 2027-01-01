# DWD-Datenbestand für das Wiesent-Prognosemodul
Stand des tatsächlichen Abrufs: 2027-01-01. Keine Firmwareänderungen; keine Prognosegenauigkeit abgeleitet.

## Quellen und Stationswahl
- Deutscher Wetterdienst, Climate Data Center (CDC), stündliche [Lufttemperatur / Feuchte](https://opendata.dwd.de/climate_environment/CDC/observations_germany/climate/hourly/air_temperature/) und [Niederschlag](https://opendata.dwd.de/climate_environment/CDC/observations_germany/climate/hourly/precipitation/), [Tagesklimawerte](https://opendata.dwd.de/climate_environment/CDC/observations_germany/climate/daily/kl/).
- 22 tatsächliche ZIP-Archive inkl. Stations- und Parametermetadaten erfolgreich heruntergeladen und verarbeitet. Die Archiv-URLs und SHA-256-Fingerabdrücke stehen in `dwd_sources.csv`. `dwd_raw/` enthält Originalarchive, Stationsbeschreibungen und amtliche Formatbeschreibungen; `prepare_dwd.py` reproduziert daraus die normalisierten Dateien (Python 3, pandas, numpy).
- DWD unterscheidet den qualitätsgeprüften `historical`-Bestand (hier bis 2025-12-31) und den noch nicht abschließend geprüften `recent`-Bestand (hier überwiegend bis 2026-12-31). Bei Überschneidungen wird ausschließlich der historische Wert gewählt, auch wenn dieser fehlt; kein automatisches Auffüllen aus provisionalen Messungen. DWD-Qualitätskennungen bleiben erhalten.
- GKD Stammdaten: [Pegel Hollfeld / Wiesent, 24240503](https://www.gkd.bayern.de/de/fluesse/abfluss/bayern/hollfeld-24240503), Einzugsgebiet 135,4 km². [WWA Hof / Landkreis Bayreuth, Erläuterungsbericht Überschwemmungsgebiet Wiesent (S. 5)](https://www.landkreis-bayreuth.de/fileadmin/user_upload/Redaktion/Formulare_und_Merkbl%C3%A4tter/Wasserrecht/%C3%9Cberschwemmungsgebiete/Wiesent/erlaeuterung_festsetzung_ue-geb_wiesent.pdf) belegt Karstquelle bei Steinfeld und Karbonatgesteine der Frankenalb. **Eine Station ist nicht allein wegen ihrer Luftliniennähe repräsentativ für das tatsächliche ober- und unterirdische Einzugsgebiet; dies ist bei der späteren Modellierung zu überprüfen.** Kein Niederschlag aus einem angenommenen, aber noch nicht nachgewiesenen Flächenmittel.

| ID | Name | Koordinaten DWD (WGS 84) | Höhe | Entfernung zu ungefährem Ortszentrum Hollfeld | Verwendete Produkte |
|---|---|---|---:|---:|---|
| 00320 | Heinersreuth-Vollhof | 49.9666, 11.5198 | 350 m | 16,7 km | Temperatur/Feuchte stündlich, Niederschlag stündlich, KL täglich |
| 00282 | Bamberg | 49.8743, 10.9206 | 240 m | 27,4 km | Temperatur/Feuchte stündlich, KL täglich |
| 01721 | Gräfenberg-Kasberg | 49.6640, 11.2239 | 506 m | 31,0 km | Temperatur/Feuchte stündlich, KL täglich |
| 04801 | Stadelhofen | 50.0070, 11.2052 | 460 m | 9,6 km | Niederschlag stündlich – in der Region des Quellgebiets |
| 05034 | Thurnau-Tannfeld | 49.9842, 11.4008 | 513 m | 9,3 km | Niederschlag stündlich – hochwertige regionale Proxy-Reihe |
| 00227 | Aufseß-Hochstahl | 49.8823, 11.2656 | 432 m | 6,6 km | Niederschlag stündlich – südliche Region |
| 06195 | Scheßlitz-Köttensdorf | 49.9560, 11.0189 | 305 m | 19,4 km | Niederschlag stündlich – westliche Region |

Die Orte und Koordinaten stammen aus den heruntergeladenen DWD-Stationslisten; die Distanzen sind equirektangulär angenähert mit Ortsmittelpunkt 49.94°N / 11.29°E, nicht tatsächliche Entfernungen zur Wasserscheide oder zum Pegel.

## Datenumfang und Prüfergebnisse
2012-01-01 bis 2026-12-31 inkl., 131.496 UTC-Stunden und 5.479 Kalendertage; Stadelhofen endet am 10.12.2026 (letzter gültiger Messwert 14 UTC). Daten auf durchgehendes Zeitraster gebracht, `-999` als fehlend behandelt und als leeres CSV-Feld ausgegeben. Kein Ersetzen durch Null oder Interpolation. Original-IDs, Werte, Qualitätscodes und Herkunft je Stunde bzw. Reihe bleiben nachvollziehbar. Kein Ausreißerfilter über DWD-Prüfungen hinaus; bei Training zusätzliche Plausibilitätsprüfung erforderlich. Die Werte `RS_IND` (Niederschlagsindikator) und `WRTR` (Niederschlagsform) sind keine eigenen Niederschlagshöhen; insbesondere `WRTR` ist häufig nicht verfügbar. Alle Niederschlagssummen nichtnegativ; relative Feuchte nur innerhalb plausibler 0–100 % (siehe Daten).

| Reihe | Anteil gültiger Stunden, 2012–2026 |
|---|---:|
| Heinersreuth-Vollhof Temperatur | 99,992 % |
| Bamberg Temperatur | 99,520 % |
| Gräfenberg-Kasberg Temperatur | 99,641 % |
| Stadelhofen Niederschlag | 72,137 % |
| Thurnau-Tannfeld Niederschlag | 99,997 % |
| Aufseß-Hochstahl Niederschlag | 99,821 % |
| Scheßlitz-Köttensdorf Niederschlag | 99,541 % |
| Heinersreuth-Vollhof Niederschlag | 99,970 % |

`dwd_coverage.csv` enthält sämtliche Variablen inkl. Temperatur, Feuchte, Niederschlag, Schnee, Sonnenschein und weitere KL-Parameter, getrennte Abdeckung historisch/recent, Minima/Maxima sowie ersten/letzten gültigen Zeitstempel. KL-Tageswerte Heinersreuth: Temperatur 100 %, Schnee 58,11 % (Oktober–April vollständig vorhanden, Mai–September saisonal fehlend), Sonnenschein 84,50 % (letzter gültiger Messwert 2024-09-06). Schnee 0 bedeutet explizite Messung ohne Schneedecke, fehlend ist keine Schneeabwesenheitsmessung.

## Dateischema und Zeitbezug
- `dwd_hourly.csv`: breite CSV (UTC ISO 8601 `timestamp_utc` mit `Z`), 131.496 Zeilen; je Station eigene Spalten, Stationskennung fünfstellig als Suffix. `air_temp_c`, `relative_humidity_pct`, `precip_mm`, `precip_indicator`, `precip_form_code`, QN-Felder und `tu_archive` / `rr_archive`. Stundenstempel direkt aus der DWD-Originalzeit (`MESS_DATUM`); Metadaten bestätigen UTC. R1 als Stundensumme in mm; Bedeutung Start-/Endezeitpunkt aus Parameterdatei nicht eindeutig belegt, daher originale Zeitmarke beibehalten, nicht künstlich verschieben.
- `dwd_daily_utc.csv`: abgeleitete UTC-Tageswerte je Station, `date_utc` entspricht Originalstundenstempeln von 00 bis 23 UTC; Temperaturarithmetik (Mittel, Min, Max) und Feuchtemittel, Niederschlagssumme jeweils nur bei exakt 24 gültigen Stunden; gezählte gültige Stunden zusätzlich ausgegeben. Keine Teil-Niederschlagssummen als gültige Tagessummen. Tagesgrenzen können von GKD-Tageswerten abweichen; keine stündlichen Zusammenhänge aus unklarer Tageszuordnung ableiten.
- `dwd_daily.csv`: originale DWD KL-Klimatageswerte je Station, `date_dwd` ist natives Kalenderdatum (keine vorgetäuschte UTC-Grenze). Die Bezugszeiten unterscheiden sich je Parameter: bei Heinersreuth im betrachteten Zeitraum native RSK-Niederschlagssumme 06–06 UTC Folgetag (05:51–05:50), Schneehöhe 06 UTC (Momentaufnahme), Sonnenscheindauer 00–24 UTC; Temperatur-Tagesmittel aus mindestens 21 Stundentemperaturen. Deshalb bevorzugt unabhängige UTC-Stundenaggregation als Pilot.
- `dwd_pilot_daily.csv`: 5.479 Tage, Spalten `date,air_c,precip_mm,snow_cm`. Lufttemperatur von Heinersreuth 00320; Niederschlag Thurnau-Tannfeld 05034 wegen wesentlich besserer Datenvollständigkeit als quellnahes Stadelhofen; Schnee-Momentaufnahme Heinersreuth 06 UTC auf nativer DWD-Datumsspalte. 5.474 Tage mit gleichzeitig vollständigen Temperatur- und Niederschlagsdaten, 5.110 davon bis Ende 2025. Keine Mittelung oder Ersetzung anderer Stationen; separate regionalen Reihen in den anderen CSVs. Ortswahl ist Pilotentscheidung, keine hydrologische Kausalitätsbehauptung.
- `dwd_pilot_daily_mez.csv`: Sensitivitätsvariante mit fester MEZ (UTC+1, 23 UTC am Vortag bis 22 UTC heute), dieselben Stationen. GKD-Tageszeitgrenze für Wasserwerte noch nicht konkret belegt. LfU-Niederschlagsdienst verwendet laut [Erläuterungen](https://www.lfu.bayern.de/wasser/niederschlagsmessdaten/erlaeuterungen/index.htm) grundsätzlich MEZ, sofern nicht anders angegeben; daraus folgt nicht, dass die GKD-Wassertageswerte identisch abgegrenzt sind. Sensitivitätsvergleich erforderlich; Sommerzeit nicht willkürlich anwenden.

## Für Modellierung beachten
- Später tatsächliche hydrologische Plausibilität/Einzugsgebietsgrenzen und Niederschlagsverteilungen verifizieren. Karstzuflüsse und Schneeschmelze lassen sich durch verzögerte Temperatur-/Niederschlagsmerkmale und ggf. Schneehöhe/Abfluss als physikalisch plausible Proxygrößen prüfen, nicht durch unbelegte feste Verzögerung oder freie Standortgewichte.
- Wetterbeobachtungen der Zukunft sind keine echten zum Ausgabedatum bekannten Prognosen: Ein Modell mit beobachtetem Wetter in der Zukunft misst zunächst die bedingte (Oracle-)Leistung. Für eine belastbare reale Sieben-Tage-Validierung historische, zeitlich versionierte DWD-Wetterprognosen (z. B. MOSMIX/ICON) beschaffen oder ein reales fortlaufendes Prognoselog führen. Bei Schnee und Abfluss beachten, welcher Wert zum Prognosestart schon verfügbar war.
- Stationen und meteorologische Variablen erst im Trainingszeitraum auswählen, nicht auf Basis des späteren unabhängigen Testzeitraums; saisonale Schnee-/Niederschlagsverfügbarkeit in der Eingangsprüfung berücksichtigen.
- Quellen: Deutscher Wetterdienst CDC Originaldaten, Abruf 01.01.2027; DWD-Produktbeschreibungen und ZIP-Metadaten in `dwd_raw/`. Die unvalidierten aktuellen Werte separat kennzeichnen.
