# GKD Hollfeld / Wiesent – Datenstand 01.01.2027

**Datenquelle: Bayerisches Landesamt für Umwelt, www.lfu.bayern.de**

## Quellen und Messstelle

- Wassertemperatur: GKD Bayern, Hollfeld / Wiesent, Stationsnummer 24240503, Wasserwirtschaftsamt Hof, Beobachtung seit 2012. [Stammdaten](https://www.gkd.bayern.de/de/fluesse/wassertemperatur/regnitz/hollfeld-24240503).
- Abfluss: gleiche Messstelle 24240503; Einzugsgebiet 135,40 km², Flusskilometer 64,80. [Stammdaten](https://www.gkd.bayern.de/de/fluesse/abfluss/elbe/hollfeld-24240503). Tageswerte werden seit 1958 angeboten.
- Quelle Wassertemperatur-Tageswerte: [GKD-Gesamtzeitraum-Tabelle](https://www.gkd.bayern.de/de/fluesse/wassertemperatur/naab_regen/hollfeld-24240503/gesamtzeitraum/tabelle). Die unterschiedlichen Gebietsteile in den URLs sind beim GKD Navigationselemente; maßgeblich sind Messgröße, Name und eindeutige ID.
- Quelle Abfluss-Tageswerte: [GKD-Gesamtzeitraum-Tabelle](https://www.gkd.bayern.de/de/fluesse/abfluss/regnitz/hollfeld-24240503/gesamtzeitraum/tabelle).
- 15-Minuten-Wassertemperatur: [GKD-Wochenwerte](https://www.gkd.bayern.de/en/rivers/watertemperature/regnitz/hollfeld-24240503/current-values?method=tabellen%3Fmethod%3Dtabellen). Nachweis Einzelwerte im Abstand 15 Minuten, **keine vollständige historische Einzelwertdatei erworben**.
- [GKD-Downloadcenter](https://www.gkd.bayern.de/de/downloadcenter/wizard) unterstützt Einzelwerte, Tageswerte und Filter „Nur geprüfte Werte“. Individuelle Zeiträume können E-Mail-Anforderung benötigen.
- [GKD-Impressum / Nutzungsbedingungen](https://www.gkd.bayern.de/de/impressum): CC BY 4.0 für Download-Daten, mit sichtbarer Attribution wie oben. Der GKD erklärt, dass derzeit keine öffentliche maschinenlesbare JSON/CSV/XML-API für diese Daten angeboten wird. Die hier vorliegenden Rohdaten sind numerische Tabellenzellenauszüge für die private Analyse, keine amtliche Download-Datei. Vor öffentlicher Weiterverteilung offizielle Download-Dateien mit Lizenzhinweis beschaffen.

## Herkunft der Dateien / Reproduzierbarkeit

Der direkte HTTP-Abruf im Arbeitsumfeld wurde durch die GKD-Firewall mit einer Blockseite abgelehnt. Die offiziellen Tabellen konnten unabhängig über den Web-Lesezugang in nummerierten Zeilen gelesen werden. Es wurden alle Kalendertage ab 30.09.2012 bis einschließlich 01.01.2027 erfasst. Überlappende Leseausschnitte wurden nach Datum dedupliziert; **keine Widersprüche** zwischen überlappenden Zeilen. Deutsches Dezimalformat und "--" sind in den TSV-Quellauszügen erhalten.

- `source/gkd_hollfeld_water_table.tsv`: extrahierte Zellen der GKD-Wassertemperatur-Tageswerttabelle (Datum, Mittel, Maximum, Minimum).
- `source/gkd_hollfeld_flow_table.tsv`: entsprechend Abfluss.
- `normalize_gkd.py`: Standardbibliotheks-Python; rekonstruiert unveränderte normalisierte Rohdateien und separate QC-Dateien, prüft lückenlose Datumsabdeckung, Duplikate, Wertebereich und Min/Mittel/Max-Anordnung.
- `gkd_hollfeld_water_daily_full.csv` / `gkd_hollfeld_flow_daily_full.csv`: normalisierte Rohwerte mit Datum-Label und Quellenstatus. Keine Interpolation.
- `gkd_hollfeld_water_daily_qc.csv` / `gkd_hollfeld_flow_daily_qc.csv`: Modellinput mit transparenten Flags, Verdachtswerte bleiben in Rohdaten erhalten. Verdächtige Tageswerte und der laufende Tag werden für das Training geleert.
- `gkd_hollfeld_water_daily.csv` ist **nur ein früherer Pilot** (1000 über Library-Textauszug gelesene Tage 2012–2015); durch die neuen vollständigen Dateien ersetzt. Materialisierung der ursprünglichen Library-Datei war blockiert, die Werte wurden nicht als Hauptquelle verwendet.

## Datenqualität und Abdeckung

Die CSVs enthalten je 5.207 Kalendertage 2012-09-30 bis 2027-01-01. Der laufende 01.01.2027 ist nicht vollständig und aus den Modellwerten ausgeschlossen; endgültige Zeitgrenze: 2026-12-31. Die Tageswerttabelle weist keine amtlichen Einzelwert-Prüfkennzeichen, Anzahl Rohmessungen oder Datenabdeckung innerhalb eines Tages aus. "PASS_SCREEN" bedeutet nur eigene Plausibilitätsprüfung, keine amtliche Prüfung.

| Prüfmerkmal | Wassertemperatur | Abfluss |
| --- | ---: | ---: |
| vorhandene Zeilen | 5207 | 5207 |
| völlig fehlend | 924 | 6 |
| teilweise fehlend (nur Tmin) | 2 | 0 |
| verdächtige Tageswerte | 9 | 0 |
| laufender Tag ausgeschlossen | 1 | 1 |
| verwertbare Tagesmittel nach QC | 4273 | 5200 |
| Datumsduplikate | 0 | 0 |
| Min/Mittel/Max-Fehler | 0 | 0 |

Wassertemperatur-QC:
- 2023-06-22 bis 2023-06-27: negative Wasserwerte bis -13,4 °C im Juni. Offensichtlicher Plausibilitätsverdacht (Ursache unbekannt).
- 2024-06-03 bis 2024-06-05: Tagesmittel 37,4–38,8 °C; für dieses Gewässer hochgradig verdächtig. Offizielle Stammdaten nennen Maximum 22,1 °C für 2013–2024. Nicht eigenmächtig korrigiert.
- 2017-01-06/07: Tagesmittel und Tagesmaxima vorhanden, Tagesminima fehlen. Für Modellierung des Tagesmittels zulässig, nicht für Minima-Schätzung.
- Konservatives Prüfintervall: Verdachtsflag für irgendeinen der drei Wasserwerte < -0,5 °C bzw. > 25 °C. Keine universelle physikalische Aussage, sondern lokale heuristische QC. Negative Abflüsse würden markiert und ausgeschlossen.

Nach QC 54 Tage mit Tagesmittel unter 3 °C, 110 Tage mit gemessenem Tagesminimum unter 3 °C und 24 Tage mit Tagesmaximum unter 3 °C. Tagesmittel und Tagesminimum markieren unterschiedliche Sachverhalte. Weder der Zeitpunkt noch die Dauer der Grenzwertunterschreitung innerhalb eines Tages ist aus Mittel/Min/Max ableitbar.

## Zeitbezug

GKD-Tabellen enthalten Kalendertage ohne explizite Tagesintervallgrenzen oder Zeitzonenhinweise. Die [LfU-Erläuterungen zum Niederschlagsdatendienst](https://www.lfu.bayern.de/wasser/niederschlagsmessdaten/erlaeuterungen/index.htm) erklären als generelle Ausgabekonvention MEZ (fest UTC+1), sofern nichts anderes angegeben wird. Das belegt nicht separat die Tagesabgrenzung der hier vorhandenen Wasser- und Abflusswerte. Für den Tages-Pilot kann daher feste MEZ-Aggregation (Arbeitshypothese: 23:00 UTC Vortag bis 22:59 UTC des bezeichneten Tages) genutzt werden; vor stündlicher Modellierung beim LfU per Exportmetadaten oder Auskunft verifizieren. Historische Tagesdatumslabels wurden unverändert erhalten und nicht als UTC-Zeitstempel ausgegeben.

## Nächster Schritt

Originale GKD-Einzelwertdateien für 24240503, Messgrößen Wassertemperatur und Abfluss, 30.09.2012–31.12.2026 herunterladen und insbesondere Messqualität, Zeitzone, Zeitstempelkonvention, fehlende Messwerte und Aggregationsregeln abklären. Insbesondere zur Validierung von Beginn, Dauer, Ende und stündlichen Übergangswahrscheinlichkeiten unter 3 °C sind die Einzelwerte notwendig. Bis dahin Tagesmodell als klar gekennzeichneter Pilot, keine stundengenaue Aussage.
