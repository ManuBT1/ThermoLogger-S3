# Gewässertemperaturprognose – Vorarbeiten

Stand: 2027-01-01. Separater Entwicklungszweig auf Basis 1.8.4 RC 1
(`0cd08f3bd25efb40dd46b57ef4e502d583a62c85`). **Keine Änderung an Firmware,
Partitionen, persistenten Einstellungen oder Release.**

## Ziel und Grenzen

Sieben-Tage-Prognose für die Wiesent bei der Unteren Mühle in Wadendorf;
Standardgrenze 3 °C einstellbar. Der Pegel Hollfeld liegt nicht am Standort der
Mühle: ein standortspezifischer Versatz muss mit gleichzeitig gemessenen
lokalen Wassertemperaturen kalibriert werden. Prognose dient der Information,
nicht als alleinige Freigabe/Abschaltung einer Gewässerwärmepumpe.

## Quellen und Datenvertrag

* [GKD Bayern – Wassertemperatur Hollfeld, 24240503](https://www.gkd.bayern.de/de/fluesse/wassertemperatur/regnitz/hollfeld-24240503)
  (seit 2012), [Tageswerte](https://www.gkd.bayern.de/de/fluesse/wassertemperatur/regnitz/hollfeld-24240503/jahreswerte).
* [GKD Bayern – Abfluss Hollfeld](https://www.gkd.bayern.de/de/fluesse/abfluss/bayern/hollfeld-24240503),
  offizielles Einzugsgebiet 135,40 km². Einzugsgebiet am Pegel ist nicht
  automatisch Einzugsgebiet an der Mühle. Karstgrundwasser, Quellen und
  Speicherwirkung können von der oberirdischen Wasserscheide abweichen; eine
  belastbare Zuordnung der Regenstationen erfordert GIS-/hydrogeologische Prüfung.
* [DWD CDC – Stundenwerte Lufttemperatur](https://opendata.dwd.de/climate_environment/CDC/observations_germany/climate/hourly/air_temperature/),
  [Niederschlag](https://opendata.dwd.de/climate_environment/CDC/observations_germany/climate/hourly/precipitation/),
  [Tagesklima](https://opendata.dwd.de/climate_environment/CDC/observations_germany/climate/daily/kl/).
  Primär für den Pilot: Heinersreuth-Vollhof 00320 (Temperatur und Schnee),
  Thurnau-Tannfeld 05034 (Niederschlag); regionaler Ersatzvergleich u. a.
  Stadelhofen 04801, Aufseß-Hochstahl 00227, Scheßlitz-Köttensdorf 06195,
  Bamberg 00282, Gräfenberg-Kasberg 01721. Auswahl nach Verfügbarkeit, noch
  nicht als hydrologische Gewichtung validiert.
* Historische Beobachtungen sind keine historischen Wettervorhersagen. Der
  Pilot mit beobachtetem zukünftigen Wetter ist nur ein **Oracle-Hindcast**.
  Vor Einsatz reale, zeitgestempelte Wetterprognosen (z. B. DWD MOSMIX oder
  vorhandener Open-Meteo-Zugang, Eignung/Verfügbarkeit separat prüfen) aus
  archivierten Ausgaben und anschließend rollierend protokollieren.
* Rohdaten und Metadaten getrennt halten. Keine Imputation, kein Ersatz
  fehlender Werte durch Null. Zeitzone, Niederschlags-Intervall, Quellen-ID,
  Prüfstatus und Abrufzeit erfassen. UTC-Stundenraster; bei Tagespilot gemeinsame
  Tagesgrenze explizit dokumentieren. Unvollständige laufende Tage ausschließen.

## Modell und Validierung

`tools/forecast/train.py` vergleicht Persistenz (letzter Wert bleibt konstant),
kleine lineare Ridge-ARX-Modelle mit Lufttemperatur/Verzögerung/Saison,
Niederschlagssummen, optional Abfluss und Schnee. Lag 1–3 Tage als Startpunkt;
Temperaturträgheit kommt über autoregressive Wassertemperatur. Abfluss/Schnee
werden im Horizont am letzten bekannten Stand gehalten, nie durch zukünftige
beobachtete Abflusswerte ersetzt. Bei fehlenden Kovariaten Vergleich nur auf
identischen, vollständigen Ausgabefenstern; zusätzliche Modellgruppen halten
die breitere Wetterstichprobe verfügbar. Weitere Lags (bis 14 Tage),
Schmelzindex, gleitender Basisabfluss, Niederschlag über mehrere Stationen und
karsttypische Dämpfung später anhand Validierung untersuchen; keine
hydrogeologischen Kausalbehauptungen aus Korrelationen ableiten.

Trainings-, Validierungs- und Testperioden chronologisch trennen; Fenster, die
in die nächste Periode hineinragen, ausschließen. Auswahl und Unsicherheitsband
auf Validierung, Test nur zur nachgelagerten Bewertung. MAE nach Tag/Horizont,
Winter-MAE, Recall/Precision für Grenzwert, Fehlzahl der Unterschreitungen
und Stichprobenabdeckung vergleichen. Die Auswahl im Pilot erfolgt nach MAE;
für die Freigabe gezielt Kälteereignisse und Dauerfehler bewerten. Empirische
90-%-Residualbänder sind keine Garantie und keine simultanen Ereignisintervalle.
Sie sind aus realen historischen Ausgabe-Wetterprognosen zu kalibrieren.

Tagesmittel sind **nicht** Stunden unter 3 °C: Tagesminimum/-maximum erlaubt nur
Zuordnung aller beobachteten Werte oberhalb/unterhalb bzw. unklare Mischfälle.
Stunden-/15-Minuten-Daten sind für Dauer, Beginn und Ende nötig. Auch dort
zeitliche Auflösung und fehlende Samples berücksichtigen; nicht über Lücken
interpolieren. Episoden, die an Anfang oder Ende des Prognosefensters reichen,
als zensiert anzeigen.

## Firmware-Integration (noch nicht begonnen)

Bestehende Hintergrundabrufe in `include/feed_runtime.h` wiederverwenden;
Online-Wetter derzeit Open-Meteo, Gewässer GKD. Keine neue parallele
WLAN-Verwaltung. Nur generierte Koeffizienten und kompakte Puffer auf dem ESP,
kein Python/Training. Modell und Datenstatus separat vom Messkanal halten,
keine Prognosen als tatsächliche Messwerte speichern.

Vorgesehen: 168 Stundenwerte mit Prognoseband, Bezugszeit, letzte reale
Wassertemperatur, Grenzwertphasen und Alter der Wetterprognose. Ein float-Puffer
mit 168 × 3 Werten belegt rechnerisch 2.016 Bytes (nur Kurve; zusätzlicher
RAM-Bedarf für Wetterdaten, Task und JSON noch messen). In der vorhandenen
begrenzten Hintergrundtask rechnen; keine Netzanforderung pro Webaufruf.
Offline zuletzt gültigen Forecast im Cache als veraltet kennzeichnen, keine
künstliche Verlängerung. Lokale Kalibrierung robust, nur mit zeitgleichen
Messungen und ausreichender Stichprobe, begrenzen und rücksetzbar machen.
Firmware-Integration, Profiling, Build und Hardwaretest erst im Folgeschritt.

## Reproduzierbarkeit

Python-Abhängigkeiten: `tools/forecast/requirements.txt`.
Eingangsformat: `time,water_c,air_c,precip_mm[,flow_m3s,snow_cm]`.
Einheiten: °C, mm pro Zeitintervall, m³/s, cm. Fehlend = leeres Feld.
`prepare_daily.py` verbindet normierte Tagesdaten nach Tageslabel; nimmt
keine automatische Zeitzonenkorrektur vor. Beispiel:

```bash
python tools/forecast/prepare_daily.py --water water_qc.csv --weather weather_daily.csv \
  --flow flow_daily.csv --day-basis 'hier geprüfte Zeitbasis dokumentieren' \
  --out aligned.csv --qa qa.json
python tools/forecast/train.py aligned.csv --step daily --train-end 2021-10-01 \
  --validation-end 2024-10-01 --out pilot_metrics.json
(cd tools/forecast && python -m unittest -v)
```

## Tatsächlich erzielte Ergebnisse des Pilotlaufs

Datenquelle der Gewässerwerte: Bayerisches Landesamt für Umwelt, www.lfu.bayern.de.
GKD-Tabellenzellen für private Analyse (keine amtliche Download-Datei); DWD
CDC-Originalarchive. Details und Qualitätskennzeichen: [`docs/forecast/`](forecast/).
Rohdaten verbleiben im separaten Datenpaket; die amtlichen GKD-Einzelwerte
müssen noch beschafft werden. 5.207 Tageslabels 30.09.2012–01.01.2027;
laufender 01.01.2027 ausgeschlossen. 4.273 verwertbare Wassertagesmittel,
5.200 Abflussmittel, 4.268 vollständig gemeinsame Wetter-/Wassertage.
924 fehlende Wassertagesmittel, 9 unplausible Sommertage im QC ausgeschlossen.
54 Wassertagesmittel unter 3 °C. 22 Tage mit vollständigen Extrema liegen ganz
unter dem Grenzwert (nur bezogen auf die aufgezeichneten Extremwerte), 88
Misch-/Grenztage. Zwei weitere Tage ohne Tmin haben ein Tmax unter 3 °C.
Keine Berechnung der tatsächlichen Stunden unter 3 °C.

DWD: 22 tatsächliche ZIP-Archive, sieben Stationen, 131.496 UTC-Stunden
2012–2026. Primärer Temperaturkanal 99,992 %, Niederschlag 99,997 % vollständig.
MEZ-Tagesaggregat (feste UTC+1) als Arbeitshypothese; GKD-Tageszeitgrenze
noch nicht zweifelsfrei bestätigt. Schnee 06 UTC mit Original-Datumslabel.

Pilot: Training vor 01.10.2021, Validierung 01.10.2021–30.09.2024,
Test 01.10.2024–31.12.2026. Ausgabe täglich, sieben nachfolgende Tagesmittel,
796 vollständige Testausgaben (966 Validierung) für Wettergruppe. Alle Daten
und Modellvergleiche nur in der jeweils gemeinsamen Stichprobe.

| Kandidat | Validierung MAE °C | Test MAE °C | Test Tag 7 MAE °C |
|---|---:|---:|---:|
| Persistenz | 0,905 | 1,102 | 1,393 |
| Luft-/Saison-ARX | 0,542 | 0,377 | 0,421 |
| Wetter-ARX mit Regen | 0,542 | 0,376 | 0,420 |

Der nach Validierungs-MAE gewählte Wetter-ARX verfehlt im Test 53 von 126
unter 3 °C liegenden Tagesmittel-Vorhersagepunkten (42 %); sechs falsch
positive Warnpunkte. Rollierende Ausgaben überlappen, Punkte sind keine
unabhängigen Tage oder Kälteereignisse. Optionaler Abfluss als am Ursprung
festgehaltener Wert liefert in der gemeinsamen Stichprobe keinen robusten
Zusatznutzen (Test 0,401 °C gegenüber 0,376 °C). Schnee liefert in seiner
kleineren Stichprobe ebenfalls keine eindeutige Testverbesserung. Dies zeigt
nicht, dass Abfluss/Regen/Schnee hydrologisch irrelevant sind. Für kurze
Kälteereignisse muss die Zielgröße gezielt optimiert werden.

Ergebnis ist ein optimistischer Hindcast mit real beobachtetem zukünftigem
Wetter, kein Nachweis einer 7-Tage-Prognosegenauigkeit. Werte werden nicht in
Firmware übernommen. Die zeitpunktbezogene Kalibrierung anhand der vorhandenen
Validierungsperiode ist für tatsächliche Prognosefehler noch nicht geeignet.

Automatisierte synthetische Pipeline-Tests: 7 Stück (Zeitgitter, Duplikate,
fehlende Werte, widersprüchliche Extrema, Grenzwertklassifikation, keine
künftigen Wasser-/Abflusswerte, chronologische Trennung, 168-Stunden-Horizont).
Keine ESP-Kompilierung, keine Hardwaretests, keine produktive Freigabe.

### Nächste Schritte
1. GKD-Original-Einzelwerte ab 2012 (Wassertemperatur und Abfluss) mit
   Qualitätsflags und bestätigter Zeitdefinition beziehen. GKD-Downloadcenter:
   https://www.gkd.bayern.de/de/downloadcenter/wizard
2. Stündliche Kälteereignisse, Quellgebiet/Regenstationen, Schneeschmelze und
   verzögerte Abflussreaktion prüfen. Lokale Mühlenmessung gegen Hollfeld
   zeitgleich erfassen, auch bei Frost.
3. Historische Wetterprognose-Ausgaben beschaffen oder mit aktuellen
   Ausgabezeitpunkten sammeln. Kälteerkennung und Unsicherheitsband prüfen,
   dann Modellgröße und Laufzeit auf tatsächlicher Hardware messen.

**Ergänzung Kältefokus:** Temperaturabhängige Gewichtung, getrennte
Tagesminimum-Prognose und Warnmargen-Sensitivität sind in
[`forecast/KAELTEFOKUS.md`](forecast/KAELTEFOKUS.md) dokumentiert. Keine
wesentliche robuste Verbesserung durch bloße Gewichtung; zusätzliche
hochauflösende Kälteereignisse weiterhin erforderlich.

**Update mit GKD-Original-Einzelwerten:** Amtliche 15-Minuten-Reihen sind
inzwischen bereitgestellt; die stündliche Analyse und das über den gesamten
168-Stunden-Horizont trainierte thermische Modell sind in
[`forecast/EINZELWERTE-STUNDENMODELL.md`](forecast/EINZELWERTE-STUNDENMODELL.md)
dokumentiert. Keine Änderung der Firmware. Nächster Fokus: zeitgestempelte
Wettervorhersage-Ausgaben, ortsspezifische Validierung und bessere Episodenenden.
