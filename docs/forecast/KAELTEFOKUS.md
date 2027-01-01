# Differenzierter Kältefokus – Pilot 01.01.2027

## Ziel

Wassertemperaturen im für die Wärmepumpe kritischen Bereich priorisieren,
ohne warme Messungen zu löschen. Ab 10 °C sind Fehler bei der Grenzwertfrage
weniger bedeutsam. Physikalische Temperaturträgheit/Übergänge bleiben lernbar.

## Versuchsaufbau

Auf dem vorbereiteten Tagesdatensatz (`aligned_daily.csv`, private Datenbasis)
vergleicht `tools/forecast/cold_focus.py` zwölf einfache Kandidaten: unverändertes
ARX, Ridge-ARX mit 3-, 6-, 12- und 24-facher Gewichtung bis 5 °C (linear gegen
1 ab 10 °C), vier kontinuierliche Zwei-Modell-Blends, drei zusätzliche
Modelle mit 7-Tage-Lufttemperaturgedächtnis und 3-Tage-Frostindex. Alle Prognosen
nutzen nur den zuletzt bekannten Wasserwert, die historisch beobachteten
Wetterdaten im Horizont sind ein optimistischer Oracle-Hindcast. Die Gewichtung
wird aus der Trainingszieltemperatur bestimmt und auf Mittel 1 normalisiert.
Die Validierungs-Auswahl erfolgt nach balanciertem Band-MAE, mit Gewichten
60 % unter Grenzwert, 30 % Grenzwert bis +2 K, 8 % bis 10 °C, 2 % ab 10 °C.
Das sind bewusst gewählte technische Prioritäten, nicht aus Kosten kalibriert.
Warmdaten bleiben im Training. Punktprognose und Vorwarnung sind getrennt.
Zusätzliche explizite Tagesminimum-Zielgröße wird getrennt bewertet; keine
Schätzung von Unterschreitungsstunden aus Tagesaggregaten.

Zeiträume unverändert: Training vor 01.10.2021, Validierung bis 30.09.2024,
Test 01.10.2024–31.12.2026. Nur Fenster mit vollständigen Ziel- und
Prädiktorwerten für alle Kandidaten; 958 Validierungs- und 796 Testausgaben
(gegenüber 966 im alten Vergleich aufgrund des 7-Tage-Wettergedächtnisses).
Der Test ist derselbe bereits im früheren Pilot eingesehene Zeitraum, kein
neuer blinder Test. Die neuen Auswahlregeln wurden auf der Validierung
angewandt, der Test dient nur der retrospektiven Gegenprobe.

## Tagesmittel: tatsächlich erzielte Resultate

| Real gemessene Temperatur | Validierungspunkte | Testpunkte | Baseline Test-MAE (K) | Gewicht 6 Test-MAE (K) |
|---|---:|---:|---:|---:|
| <3 °C | 49 | 126 | 0,735 | 0,732 |
| 3 bis <5 °C | 273 | 434 | 0,394 | 0,396 |
| 5 bis <10 °C | siehe JSON | 2553 | 0,285 | 0,292 |
| ≥10 °C | siehe JSON | 2459 | 0,449 | 0,516 |

Validierungs-Risikoscore: Baseline rund 0,359 K, gewähltes `weighted_6`
0,354 K. Test-Risikoscore 0,591 / 0,592 K. Im Test werden 52 statt 53 von
126 kritischen Tagesmittelpunkten (überlappende Forecasts, keine 126 separaten
Tage) verfehlt. Keine robuste Verbesserung durch Kältegewichtung, Blend oder
längeres Frostgedächtnis. Trainiert wurden 29 eindeutige kalte Tagesmittel;
in der Validierung 7 und im Test 18: kleine Stichprobe. Tagesminimum-Modell
separat: 62/14/34 Tage mit Tmin <3 °C in Training/Validierung/Test;
Validierungswahl `weighted_24`, Test-MAE für Tmin <3 °C 0,909 K gegenüber
0,865 K Baseline; auch dort keine robuste Verbesserung.

## Warnlogik als eigene Ebene

Punktwerte nicht absichtlich absenken. Eine frühe Warnung kann schon bei einem
vorhergesagten Wert unter Grenzwert + Sicherheitsabstand ausgelöst werden.
Vorschlag für hochkritischen Betrieb: Sensitivität und Fehlalarmkosten explizit
abwägen (nicht automatisch abschalten, keine Freigabe aus einem Modell allein).
Mit einer nur auf der Validierung gewählten Warnmarge von 0,3 K wurden dort
49/49 kritische Punkte erkannt, im Test nur 80/126. Das zeigt, wie wenig
verlässlich die Kalibrierung derzeit ist. Vorab definierte Szenarien des
gewählten Tagesmittelmodells, wiederverwendeter Testzeitraum:

| Warnung unter | erkannt /126 | verfehlt | falsch positive Vorhersagepunkte |
|---|---:|---:|---:|
| 3,0 °C | 74 | 52 | 4 |
| 3,3 °C | 80 | 46 | 19 |
| 3,5 °C | 94 | 32 | 39 |
| 4,0 °C | 112 | 14 | 121 |
| 4,5 °C | 125 | 1 | 269 |
| 5,0 °C | 126 | 0 | 487 |

Warnabstände sind nur Szenarien, keine aus dem Test ausgewählten produktiven
Grenzwerte. Falsch positive Punkte = Warnung trotz Tagesmittel >=3 °C; ein
solcher Tag kann dennoch stundenweise unter der Grenze liegen. 95 % Recall
als vorab gesetztes Validierungsziel ist weder Sicherheitsnachweis noch eine
statistische Garantie. Für Einsatz echte Einzelwerte, unabhängige Winter,
archivierte Wetterprognosen, örtliche Sensorvalidierung und Warnkosten nötig.

## Reproduzieren und Tests

```bash
python tools/forecast/cold_focus.py aligned_daily.csv --step daily \
  --train-end 2021-10-01 --validation-end 2024-10-01 --target mean \
  --out cold_focus_metrics.json
python tools/forecast/cold_focus.py aligned_daily.csv --step daily \
  --train-end 2021-10-01 --validation-end 2024-10-01 --target minimum \
  --out cold_minimum_metrics.json
(cd tools/forecast && python -m unittest -v)
```

12 synthetische Pipeline-Tests bestanden, davon 5 neu (Gewichte, getrennte
Warnlogik, fehlende Kältewerte, keine Nutzung zukünftigen Wassers im Blend,
Modell- und Margenauswahl unverändert bei manipulierten Testzielwerten).
Keine ESP-Kompilierung, Firmwareänderung, Hardwaremessung oder operative
Freigabe. Nächster Schritt: genuine GKD-Einzelwerte (15 min), warme Daten
beibehalten, Kälteepisoden als eigene Validierungsgruppen und Dauer-/Start-/Ende-
Fehler, Wetterprognose-Hindcast mit Ausgabezeitpunkten; zusätzliche
Unsicherheitsbandkalibrierung im niedrigen Temperaturbereich.
