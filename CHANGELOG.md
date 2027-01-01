# 1.8.4 RC 1 – Stabilität und Systemdiagnose

- WLAN: Ereignisverwaltung und begrenzte Wiederverbindung, DHCP oder validierte statische STA-IP, AP 192.168.4.1, 13-stufiger manueller Diagnose-Assistent.
- Update: blockweiser 4-KiB-Transfer, Fortschritt, Zeitgrenzen, Abbruch, Schutz der tatsächlich genutzten Schnittstelle und Prüfung des bestehenden Bootloaders/Partitionslayouts.
- Rückfall: SHA-256-gesicherter, versionsbezogener Konfigurationssnapshot einschließlich separater Einstellungen; Wiederherstellungsjournal und 24-h-Bewährungsphase mit eingefrorenen Einstellungen.
- Diagnose: Hardware/Partition/Heap/Task-Reserven, DNS/HTTP/TLS-Statistik, RAM-Ereignisring, direkt gestreamter anonymisierter administrativer JSON-Bericht.
- Offline: MQTT-Netzwerkoperationen in eigener Task; Quellenzugriff und Diagnose serialisiert; bestehende Datenformate unverändert.
- Mobile UI: Netzwerk- und IP-Konfiguration, verständliche Statussymbole, einklappbare Diagnose, Systembericht und OTA-Fortschritt.
- Release Candidate, keine Hardwarefreigabe. Details: [OTA-1.8.4](docs/OTA-1.8.4.md).

## 1.8.3 · Testkandidat

RC 2 behebt die Zeitsteuerung beim Nachladen nach Internetausfall und schützt vorhandene Jahreswerte beim Zusammenführen mit dem Index.

Manuelle WLAN-Suche und geschützter Update-Modus, Rückkehr zur gesicherten Konfiguration, Kiosk-Freigabe je Kanal, autonomer Wetter- und Gewässerabruf, Teilintervalle für Kalibrierungen sowie Jahresarchiv mit RAM-Puffer. [Einschränkungen und Teststand](docs/OTA-1.8.3.md)

# ThermoLogger S3 – Änderungsprotokoll

[Zur Startseite](README.md) · [Firmware 1.1.5 und Rückfallversion 1.1.4](https://github.com/ManuBT1/ThermoLogger-S3/releases/tag/v1.1.5)

Die Einträge sind nach Version absteigend sortiert. **GitHub-Stand** bezeichnet das Datum des verlinkten Commits. Ein gesondertes Veröffentlichungsdatum ist für diese Einträge nicht belegt.

## 1.8.2 – Release Candidate

Öffentliche Messwertseite, geschützte Verwaltung, kontrollierter WLAN-Wechsel mit Wiederanlauf, begrenzte Online-Abrufe, einklappbare Einstellungen, RAM-Diagnose und gruppierte Rohdatenspeicherung. [Hinweise und Hardwareprüfung](docs/OTA-1.8.2.md)

## 1.1.8 · OTA-Kandidat

- Reale Geräteoberfläche aus der Testumgebung übernommen (ohne simulierte Daten und Test-Schalter).
- Zwei mitlaufende Einstellungsbuttons, Hilfetexte und Sensor-Aktivierung getrennt von Dashboard-Anzeige.
- DHT22 IO15: Name, Temperatur/Feuchte-Anzeige, gültigkeitsgeprüfte Korrekturen und bestätigter Austausch bei gleicher Messreihe. Temperatur-Rohwerte und Korrekturen im bestehenden CSV-Format; Änderungshistorie bleibt im persistenten Puffer.
- Online-Wetter, auswählbare Flussmessstellen, Heizgrenztemperatur mit Presets/Freieingabe, Steilheit und Parallelverschiebung als Regler, thermische Leistung, Bivalenzschwellen getrennt nach Luft/Wasser. Soll/Ist aus Archiv, Vorlauffühler frei zuordnen.
- Auflösung der Dashboard-Zeichnung an die verfügbare Breite angepasst. Fehlende Messwerte und vorhandene Extremwerte bleiben sichtbar; physisches Archiv unverändert. Online-Werte getrennt von Messdaten.
- GitHub CI mit Hosttests, OTA-Abbildprüfung, Rückfall-BIN 1.1.7 und Browserregression. GKD-CORS, Hardwareabnahme und automatische Rückkehr am Gerät sind separat zu prüfen.

## 1.1.7 · Testversion auf Basis von 1.1.6

- Der Messwertverlauf zeigt alle Kurven im selben Diagramm. Temperatur steht links, relative Luftfeuchte und weitere Einheiten rechts.
- Unter „Sensoren“ lässt sich pro Fühler eine Farbe für Kachelrand, Legende und Verlauf speichern. „Standard“ nutzt die Farben des gewählten Modus. Die Farbe bleibt beim Austausch erhalten.
- Unter „Aktuelle Werte“ öffnet jede Kachel ihren Einzelverlauf. „Zurück zur Auswahl“ stellt die vorherige Ansicht wieder her. Der Hell-Dunkel-Schalter speichert die Einstellung im Browser.

- Die acht DS18B20-Messkanäle heißen in der Verwaltung Fühler 1 bis 8. Vorhandene Namen bleiben erhalten. Die bisherigen Spalten Wasser, Luft und ds1 bis ds6 entsprechen in dieser Reihenfolge den Nummern 1 bis 8. Die thermische Analyse nutzt weiterhin Kanal 1 für Wasser und Kanal 2 für Luft.
- Die Legende zeigt den aktuellen Messwert, auch wenn ein historischer Zeitraum ausgewählt ist. Ein Strich steht für einen fehlenden Wert.
- Für einen Austausch den neuen Fühler am bisherigen Bus anschließen, die Suche starten und einen aktuellen Rohwert abwarten. Unter dem bisherigen Kanal „Fühler ersetzen“ öffnen, die freie Adresse wählen und bestätigen. Den Ersatz vorher nicht als eigenen Kanal aktivieren. Nummer, Aktivierung, Name und Historie bleiben erhalten. Die Korrektur startet bei 0 K.
- Ein anderer IO-Anschluss ändert bei gleicher ROM-Adresse die Kanalnummer nicht. Für die Erkennung die Suche starten oder den nächsten Scan abwarten.
- Ein Austausch erfordert gültige Gerätezeit. Das Gerät puffert das Protokoll im NVS und schreibt es auf SD in replacements.csv (UTC in Sekunden, Sequenz, Kanalnummer, alte und neue ROM). Nach der Übertragung sind die Markierungen beim nächsten Laden des Diagramms sichtbar. Vor einem Downgrade den Export prüfen.
- Abgeschlossene Intervalle bleiben unverändert. Im laufenden Intervall verwirft der betroffene Kanal die bisherigen Teilwerte, damit kein Mittelwert aus zwei Fühlern entsteht. Fehlende Werte werden nicht rekonstruiert.

## 1.1.6 · Testversion

Der Logger wartet nach dem Messbefehl auf beiden 1-Wire-Bussen mindestens 800 ms, bevor er die DS18B20 ausliest. Ein älterer Zeitstempel konnte die Wartezeit überspringen. Kalibrierwerte und Messdateien bleiben unverändert.

## 1.1.5 · Veröffentlicht am 23.12.2026

**Kalibrierung und CSV-Export**

- Der Excel-Export und die tägliche Kalibrierungsdatei enthalten für jeden Temperaturkanal den unkorrigierten Mittelwert in °C, den angewendeten Offset in K und den korrigierten Mittelwert in °C. Das gilt für Wasser, Luft, sechs Zusatzfühler und zwei DHT-Kanäle. Die DHT-Kanäle verwenden 0 K.
- Unter **Rohdaten / CSV → Offsetänderungen (CSV)** lässt sich die Änderungshistorie herunterladen. Jede Zeile enthält UTC-Zeitstempel, laufende Nummer, Kanal sowie alten und neuen Offset.
- Bei SD-Ausfall speichert der Logger Offsetänderungen zusammen mit der Konfiguration im nichtflüchtigen Speicher. Nach einem Neustart kann er die Einträge nachtragen und abgebrochene Schreibvorgänge fortsetzen.
- Bei Verbindungsverlust versucht der Logger regelmäßig, das Haus-WLAN wieder zu erreichen.

**Update und Datenbestand**

Die bisherigen Tagesdateien mit 15 Spalten bleiben erhalten. Im Excel-Export bleiben unbekannte frühere Kalibrierungswerte leer. Die neuen Tagesdateien mit der Endung `-calibration.csv` ergänzen die Messdateien.

Offsetänderungen erfordern eine gültige Gerätezeit. Bei vollem Puffer wird das Speichern abgelehnt. Noch ungesicherte Messintervalle im RAM gehen bei einem Neustart verloren. Vor einem Downgrade auf 1.1.4 alle ausstehenden Offsetänderungen auf die SD-Karte übertragen.

[Release und Prüfsummen](https://github.com/ManuBT1/ThermoLogger-S3/releases/tag/v1.1.5) · [Build und Softwaretests](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/51400209108) · [Quellcode](https://github.com/ManuBT1/ThermoLogger-S3/tree/21ec6b63f7abb2a953194800d6fa6718c84d315a)

Die Tests umfassten 77 Abbruchstellen beim Schreiben, simulierte Speicherfehler, Neustarts und den Export alter und neuer Messdateien. Ein Test am Gerät einschließlich des automatischen Rücksprungs steht aus.

## 1.1.4 · GitHub-Stand vom 23.12.2026

- Der Logger speichert ausgewählte und ausgeblendete Kurven auf dem Gerät. Die Auswahl ist dadurch auch in einem anderen Browser verfügbar.
- Nach dem Speichern liest der Logger die Konfiguration zurück. Die Weboberfläche prüft die gespeicherten Sensor-Offsets.
- Nach einem OTA-Update bestätigt der Logger den erfolgreichen Probestart selbst, sobald die Systemprüfungen bestanden sind. Der Browser muss dafür nicht geöffnet bleiben. Bei fehlgeschlagener Prüfung bleibt der Rücksprung mit passendem Bootloader möglich.

**Updatehinweis** Die BIN-Datei für den manuellen Rückfall liegt dem [Release 1.1.5](https://github.com/ManuBT1/ThermoLogger-S3/releases/tag/v1.1.5) bei.

[Quellcode](https://github.com/ManuBT1/ThermoLogger-S3/tree/b95dcfb68058e2e43931dfde85103f6705d5069b) · [Build und Tests](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/51333043659)

## 1.1.3 · GitHub-Stand vom 23.12.2026

- Temperaturkorrekturen werden in der Sensorverwaltung eingegeben. Der Bereich reicht von −15 bis +15 K. Dezimalkomma und Dezimalpunkt werden akzeptiert, ungültige Eingaben abgewiesen.
- Der Browser merkt sich die ausgewählten und ausgeblendeten Kurven beim Neuladen.
- Fußzeile und Diagnose verwenden dieselbe Firmware-Versionsangabe.

**Updatehinweis** Die Kurvenauswahl gilt in dieser Version für den jeweiligen Browser. Ab 1.1.4 speichert sie der Logger selbst.

[Quellcode](https://github.com/ManuBT1/ThermoLogger-S3/tree/0f3e5c63229fa5f36b77314238aeb8dc8b3562c6) · [Build und Tests](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/51325952902)

## 1.1.2 · GitHub-Stand vom 23.12.2026

- Die Oberfläche zeigt WLAN-Signalstärke, Funkkanal, freien SD-Speicher und aktive Temperaturalarme an.
- Das Ereignisprotokoll erfasst WLAN-Kanalwechsel, Verbindungsstatus, regelmäßige Signalwerte und den Verlauf von OTA-Updates.
- In den Einstellungen lassen sich Konfigurationen als JSON exportieren und nach Prüfung wieder importieren. Ein manueller Neustart erfordert eine Bestätigung und ist während laufender Updates oder Hardwareaufträge gesperrt.
- Home Assistant erhält über MQTT zusätzliche Diagnose- und Alarmwerte.

**Updatehinweis** Der JSON-Export enthält keine Passwörter. Zugangsdaten bei einem Gerätewechsel separat bereithalten.

[Quellcode](https://github.com/ManuBT1/ThermoLogger-S3/tree/39e632be3a2d485776de78eda72583c419fae31a) · [Build](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/51302221835)

## 1.1.1 · GitHub-Stand vom 21.12.2026

- Unter **Übersicht → Messwertverlauf → Weitere Kurven anzeigen** lassen sich zusätzliche Messreihen auswählen. Antippen der Legende blendet einzelne Reihen ein oder aus.
- Die Auswahl gilt bis zum Neuladen. Aufzeichnung und CSV-Export bleiben davon unberührt.

**Updatehinweis** Mit 1.1.0 und passendem Bootloader genügt das Web-Update mit der neuen BIN-Datei und ihrer Prüfsumme.

[Installationsanleitung](firmware/1.1.1/START-HIER.txt) · [Dashboard-Anleitung](docs/ThermoLogger-Dashboard-1.1.1.pdf) · [Quellcode](https://github.com/ManuBT1/ThermoLogger-S3/tree/18b7e850decf5496e3de44488c73b62686446873)

## 1.1.0 · GitHub-Stand vom 21.12.2026

- Das Web-Update prüft die OTA-Bereitschaft, die Firmware und ihre Prüfsumme. Das USB-Paket enthält den Bootloader für den Rücksprung nach einem fehlgeschlagenen Probestart.
- Zusatzfühler und optionale DHT22-Sensoren für innen und außen erhalten eine eigene Messhistorie. Die Zusatzwerte werden separat als CSV gespeichert.
- Zeiträume können in Viertelstundenschritten eingegrenzt werden. Der eigene WLAN-Zugangspunkt bleibt bei paralleler Verbindung mit dem Haus-WLAN aktiv.
- Home Assistant kann den Logger über MQTT erkennen.

**Updatehinweis** Für den Einstieg von 1.0.x das vollständige USB-Paket verwenden und vorher SD-Daten und Einstellungen sichern. Die USB-Installation ersetzt unter anderem den Bootloader und bietet selbst keinen automatischen Rücksprung.

[USB- und OTA-Anleitung](firmware/1.1.0/START-HIER.txt) · [Quellcode](https://github.com/ManuBT1/ThermoLogger-S3/tree/6ad931a69cf0f5dc867c42c25eaa3864d3690bcb)

## 1.0.3 · GitHub-Stand vom 10.12.2026

- Die Sensorverwaltung erkennt DS18B20-Fühler an IO4 und IO5. Zwei Hauptkanäle und bis zu sechs Zusatzkanäle lassen sich benennen und einzeln aktivieren. Doppelte aktive Zuordnungen werden verhindert.
- Die DS3231-Diagnose prüft unter anderem die Erreichbarkeit, die Gültigkeit der Uhrzeit und den Lauf der Uhr. Die Uhr lässt sich über den Browser stellen.

**Updatehinweis** Die 15-spaltige Messdatei bleibt unverändert. Zusatzfühler liefern in dieser Version nur Livewerte. Bestehende Einstellungen beim USB-Update durch Verzicht auf `erase_flash` erhalten.

[Quellcode](https://github.com/ManuBT1/ThermoLogger-S3/tree/7a1fc50383b114ceda23f5d11b6c3c1cec27d49a) · [Testbericht](https://github.com/ManuBT1/ThermoLogger-S3/blob/7a1fc50383b114ceda23f5d11b6c3c1cec27d49a/docs/TEST_REPORT.md)

## 1.0.2 · GitHub-Stand vom 10.12.2026

- Die Anschlussbelegung für die interne SD-Karte und die RGB-LED wurde an die Platine ESPS3 RE:1.0 angepasst.
- Unter **System** lassen sich SD-Schreib- und Lesetest, Neuinitialisierung und LED-Farbtest starten. Die Diagnose ist als JSON abrufbar.

**Updatehinweis** Gegenüber 1.0.1 hat sich die Pinbelegung für SD und LED geändert. Vor dem Flashen Platinenprofil und Anschlussplan prüfen. Das 8-MB-Partitionslayout bleibt erhalten.

[Quellcode und Anschlussbelegung](https://github.com/ManuBT1/ThermoLogger-S3/tree/95239414a0ed3d8145085165e30969128ae6572f) · [Testbericht](https://github.com/ManuBT1/ThermoLogger-S3/blob/95239414a0ed3d8145085165e30969128ae6572f/docs/TEST_REPORT.md)

## Frühere Versionen

Das [README von 1.0.2](https://github.com/ManuBT1/ThermoLogger-S3/blob/95239414a0ed3d8145085165e30969128ae6572f/README.md) nennt 1.0.1 als Vorgängerarchiv. Für dieses Archiv sind im untersuchten Git-Verlauf weder ein eigener Versionsstand noch einzelne Änderungen belegt.
