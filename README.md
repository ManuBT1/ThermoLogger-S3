# ThermoLogger S3 · 1.8.4 (Entwicklungskandidat)

[Installation, Build und Prüfprotokoll](docs/OTA-1.8.4.md) · [Prüfliste](docs/PRUEFLISTE-1.8.4.csv)

# ThermoLogger S3 · 1.8.2 (OTA-Kandidat)

[Version 1.8.2 – Testversion, Installation und mobile Vorschau](docs/OTA-1.8.2.md)

## Frühere Version 1.1.8

[OTA-Anleitung, Checkliste und Einschränkungen](docs/OTA-1.1.8.md) · [GitHub Actions](https://github.com/ManuBT1/ThermoLogger-S3/actions/workflows/firmware-118-check.yml) · [Änderungsprotokoll](CHANGELOG.md)

Der neue Stand enthält die überarbeitete echte Geräteoberfläche mit Standortwetter, Heizkurve, Bivalenzanzeige, Sensorverwaltung und reduzierter Zeichenauflösung. Die GitHub-Action baut die S3-App-BIN und Rückfall-BIN mit SHA-256. Die Online-/Heizungsberechnung läuft im Browser und steuert keine Anlage. Die Hardwareabnahme bleibt offen. Der frühere 1.1.5-Stand ist nachfolgend archiviert.

---

# ThermoLogger S3 · 1.1.5

Temperaturlogger für den ESP32-S3 mit Weboberfläche, SD-Aufzeichnung und Kalibrierungshistorie.

**[Firmware 1.1.5 für das Web-Update herunterladen](https://github.com/ManuBT1/ThermoLogger-S3/releases/download/v1.1.5/ThermoLogger-S3-1.1.5.bin)** · [SHA-256-Prüfsummen](https://github.com/ManuBT1/ThermoLogger-S3/releases/download/v1.1.5/SHA256SUMS.txt) · [Release 1.1.5](https://github.com/ManuBT1/ThermoLogger-S3/releases/tag/v1.1.5)

[Änderungsprotokoll · Alle dokumentierten Versionen](CHANGELOG.md)

## So funktioniert der ThermoLogger

Wie stark kühlt das Wasser über Nacht ab? Der ThermoLogger zeichnet Wasser- und Lufttemperatur auf einer microSD-Karte auf. Im Browser kannst du die Kurven übereinanderlegen, einzelne Nächte vergleichen und sehen, wie sich die Temperaturdifferenz entwickelt. Dafür brauchst du keine zusätzliche App.

**[ThermoLogger-S3-1.1.5.pdf](docs/ThermoLogger-S3-1.1.5.pdf)** · 12 Seiten mit Bedienung, Kalibrierbeispiel und zwei Anschlusszeichnungen

![Übersicht mit Livewerten und Temperaturverlauf](docs/screenshots/1.1.5/01.jpg)

*Alle Aufnahmen zeigen die Weboberfläche der Firmware 1.1.5 mit simulierten Mess- und Gerätedaten.*

- **Messen** – Neben den beiden Hauptfühlern lassen sich bis zu sechs weitere DS18B20 zuordnen. Optionale DHT-Sensoren liefern Temperatur und Luftfeuchte.
- **Auswerten** – Wähle Zeitfenster im Viertelstundenraster, blende Kurven über die Legende aus und vergleiche Tagesberichte. Die Analyse schätzt die Abkühlung über 72 Stunden bei konstanter Außenlufttemperatur.
- **Kalibrierung nachvollziehen** – Aus 12,30 °C Rohwert und +0,25 K Korrektur ergeben sich im Beispiel 12,55 °C. Mit Version 1.1.5 kannst du im Export prüfen, welcher Offset zum Messzeitpunkt galt und wann er geändert wurde.

<details>
<summary>Neun weitere Screenshots von der Kurvenauswahl bis zur Gerätediagnose</summary>

### Kurven auswählen und über die Legende ein- oder ausblenden

![Kurven auswählen und über die Legende ein- oder ausblenden](docs/screenshots/1.1.5/02.jpg)

### Haupt- und Zusatzfühler zuordnen und den Offset in Kelvin einstellen

![Haupt- und Zusatzfühler zuordnen und den Offset in Kelvin einstellen](docs/screenshots/1.1.5/03.jpg)

### Tagesbericht mit Mittelwerten, Extremwerten und Datenabdeckung

![Tagesbericht mit Mittelwerten, Extremwerten und Datenabdeckung](docs/screenshots/1.1.5/04.jpg)

### Abkühlung für 72 Stunden bei konstanter Außenluft abschätzen

![Abkühlung für 72 Stunden bei konstanter Außenluft abschätzen](docs/screenshots/1.1.5/05.jpg)

### Tagesdateien, Excel-Export und Protokoll der Offsetänderungen

![Tagesdateien, Excel-Export und Protokoll der Offsetänderungen](docs/screenshots/1.1.5/06.jpg)

### Firmwareversion, letzte Speicherung und WLAN prüfen

![Firmwareversion, letzte Speicherung und WLAN prüfen](docs/screenshots/1.1.5/07.jpg)

### Web-Update mit App-BIN und SHA-256-Prüfsumme

![Web-Update mit App-BIN und SHA-256-Prüfsumme](docs/screenshots/1.1.5/08.jpg)

### Schreib- und Lesetest der microSD-Karte

![Schreib- und Lesetest der microSD-Karte](docs/screenshots/1.1.5/09.jpg)

### Echtzeituhr DS3231 prüfen und stellen

![Echtzeituhr DS3231 prüfen und stellen](docs/screenshots/1.1.5/10.jpg)

</details>

## Web-Update

1. Im Logger die OTA-Bereitschaft prüfen. Das Update setzt das Profil `s3_cam`, den passenden Rollback-Bootloader und eine funktionsfähige SD-Karte voraus.
2. Die BIN-Datei für 1.1.5 auswählen und die zugehörige SHA-256-Prüfsumme aus der verlinkten Datei verwenden.
3. Nach dem Neustart Firmwareversion, Messwerte und SD-Status kontrollieren.

[Version 1.1.4 für den manuellen Rückfall](https://github.com/ManuBT1/ThermoLogger-S3/releases/download/v1.1.5/ThermoLogger-S3-1.1.4.bin) · Vor dem Downgrade alle ausstehenden Offsetänderungen auf die SD-Karte übertragen. Der automatische Rücksprung hängt vom Bootloader und der zuvor installierten Firmware ab.

## Messdaten und Kalibrierung

Der Excel-Export enthält je Temperaturkanal den unkorrigierten Mittelwert, den Offset in Kelvin und den korrigierten Mittelwert. Die zwei Hauptfühler, sechs Zusatzfühler und zwei DHT-Kanäle sind berücksichtigt. Für DHT gilt ein Offset von 0 K. Bei älteren Messungen ohne Kalibrierungsdaten bleiben die zusätzlichen Felder leer.

Unter **Rohdaten / CSV → Offsetänderungen (CSV)** stehen UTC-Zeitstempel, laufende Nummer, Kanal sowie alter und neuer Offset. Änderungen erfordern eine gültige Gerätezeit. Bei SD-Ausfall bleiben sie im nichtflüchtigen Speicher erhalten. Ist der Puffer voll, lehnt das Gerät weitere Speicherungen ab. Noch ungesicherte Messintervalle im RAM gehen bei einem Neustart verloren.

## Entwicklung und Tests

`main` enthält den freigegebenen Stand. Neue Entwicklungen beginnen auf [develop](https://github.com/ManuBT1/ThermoLogger-S3/tree/develop). Der [Build für 1.1.5](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/51400209108) prüfte die CSV-Ausgabe, simulierte Speicherfehler und beide OTA-Dateien. Die Prüfung am Gerät einschließlich des automatischen Rücksprungs steht aus.

<details>
<summary>Archiv · Anleitungen und Hinweise bis Version 1.1.1</summary>

Die folgenden Angaben zu Installation, CSV-Format und Prüfsummen gelten für die jeweils genannte ältere Version.

# ThermoLogger S3 1.1.1 · Kurven im Dashboard

[Anleitung mit Bildschirmfoto](docs/ThermoLogger-Dashboard-1.1.1.pdf) · [Installationsdateien](firmware/1.1.1/) · [USB und Web-Update](firmware/1.1.1/START-HIER.txt)

Unter **Übersicht → Messwertverlauf → Weitere Kurven anzeigen** die gewünschten Sensoren und Messwerte auswählen. Tippen auf einen Legendeneintrag blendet die betreffende Reihe aus und wieder ein. Die Auswahl gilt bis zum Neuladen und ändert weder Aufzeichnung noch CSV-Export. Kurven gleicher Einheit haben eine gemeinsame Achse.

Mit 1.1.0 und passendem Bootloader reicht ein Web-Update mit der neuen firmware.bin und ihrer Prüfsumme. Die mobile Bedienung wurde mit simulierten Messdaten geprüft. Die Abnahme auf dem ESP32-S3 steht noch aus.

---

# ThermoLogger S3 1.1.0 · Hardwaretest

[Installation per USB](firmware/1.1.0/START-HIER.txt) · [Binärdateien](firmware/1.1.0/) · [Änderungen](docs/NEXT_RELEASE_AUDIT.md) · [OTA und Rücksprung](docs/OTA_ROLLBACK_PLAN.md)

Für die erste Installation das vollständige USB-Paket aus firmware/1.1.0 verwenden. Der automatische Rücksprung ist implementiert und auf der Zielplatine noch zu testen. Die bisherigen Root-Prüfsummen, das Manifest, die PDFs und die folgenden Hinweise gehören zum alten Stand.

---

# ThermoLogger S3 - V1.0.3

Sensorverwaltung und RTC-Diagnose für ESPS3 RE:1.0. Vollständiger Quellcode und fertige ESP32-S3-Binärdateien. Referenzbuild erfolgreich, Software- und Browserprüfungen erfolgreich; noch kein Test auf der tatsächlichen Platine.

## Projektdokumentation mit Screenshots

- [PDF herunterladen: Projektdokumentation mit neun Screenshots und Anschlussplan](docs/ThermoLogger-S3_Projektdokumentation_mit_Screenshots.pdf)
- [Screenshots, lokale Vorschau und Anleitung zur Neuerstellung](docs/screenshots/README.md)

Dokumentation v2 vom 10.12.2026 für Firmware v1.0.3. Die Aufnahmen zeigen die Original-Weboberfläche mit **simulierten Beispieldaten**; sie sind kein Test am tatsächlichen Gerät.

## Dritten Fühler einschalten

1. Wie bisher V1.0.3 mit PlatformIO-Profil `s3_cam` hochladen. Bestehende Einstellungen und Passwörter werden übernommen. Kein `erase_flash` verwenden. Alternativ fertige Binaries nach `firmware/FLASHEN.txt` verwenden. Mindestens 8 MB Flash; bestehende Partitionen unverändert.
2. Im Browser den neuen Reiter **Sensoren** öffnen. Alternativ: **Einstellungen -> Sensorverwaltung öffnen**.
3. **Fühler suchen** wählen. Zusätzlich findet eine Suche beim Start und ungefähr jede Minute statt. Die Diagnose sucht auf IO4 und IO5; mehrere DS18B20 dürfen an derselben der beiden Datenleitungen hängen.
4. Für den dritten Fühler erscheint automatisch ein freier Zusatzkanal. Seine ROM-Adresse und sein erkannter Anschluss werden vorgeschlagen. **Aktiv / im Dashboard anzeigen** einschalten, einen eigenen Namen eingeben und **Sensoren speichern** wählen. Hex-Adressen müssen nicht von Hand übertragen werden.
5. Nach der nächsten Messung erscheint die zusätzliche Kachel mit Name, Temperatur und IO-Anschluss im Dashboard. Fehlende Messwerte werden als fehlend angezeigt, nicht als 0 °C.

Wasser und Luft können ebenfalls eigene Namen erhalten und einzeln deaktiviert werden. Ihre Rollen bleiben die beiden Quellen für CSV-Aufzeichnung, Berichte, Modell und Alarme. Deaktivierte Hauptkanäle werden ohne Temperaturwert verarbeitet, im Dashboard ausgeblendet und für ihre zugehörigen Livealarme/MQTT-Werte unterdrückt. Historische Dateien bleiben lesbar. Ein Wechsel der Aktivierung oder der Hauptfühleradresse verwirft das laufende Aggregationsintervall, damit Werte nicht vermischt werden.

Es gibt weiterhin maximal acht Kanäle insgesamt: zwei Hauptkanäle und sechs Zusatzkanäle. Zusatzkanäle bleiben wie zuvor vereinbart **Livewerte ohne zusätzliche CSV-Aufzeichnung**, Berichte, Prognosen oder MQTT. Der bisherige 15-spaltige CSV-Header bleibt unverändert.

## Wo hängt welcher Fühler?

Im Reiter Sensoren enthält **Erkannte Fühler und Anschlüsse** jede gefundene ROM-Adresse, IO4 bzw. IO5, einen Rohwert zur Zuordnung und den zugeordneten Namen. Auch noch nicht aktivierte Fühler werden erkannt und für die Vorschau ausgelesen. Die Aktivierung schaltet die Nutzung im Dashboard bzw. im jeweiligen Messkanal, nicht die elektrische Versorgung des Fühlers.

Jede Kanalkarte zeigt Anschluss, Adresse und Rohwert bzw. Fehler. Gespeicherte, inzwischen abgezogene Fühler bleiben konfiguriert und werden als nicht gefunden/ohne frischen Messwert dargestellt. Namen und Ein/Aus bleiben im NVS gespeichert. Ungespeicherte Eingaben werden durch die automatische Liveaktualisierung nicht überschrieben; **Einstellungen neu laden** verwirft sie erst nach Rückfrage. Die allgemeine Einstellungsseite überschreibt die Sensorzuordnungen nicht mehr mit einer möglicherweise veralteten Kopie.

Hauptfühler bleiben fest gebunden. Ein neu angeschlossener dritter Fühler ersetzt nicht automatisch Wasser oder Luft. Falls an einer Leitung bereits mehrere Fühler angeschlossen waren, lässt sich die Hauptadresse in der jeweiligen Kanalkarte gezielt auswählen. Doppelte aktive Zuordnungen werden verhindert. Zum Identifizieren einen einzelnen Fühler vorsichtig erwärmen und seinen Rohwert beobachten.

## RTC-Zustand

Im Dashboard erscheint ein kompakter RTC-Status. Unter **System -> RTC DS3231 prüfen** stehen:

- Anschluss **SDA IO6 / SCL IO7**, I2C-Adresse **0x68**;
- I2C-Erreichbarkeit und vollständiges Lesen von Zeit-/Kontroll-/Statusregistern;
- gültiges Datum/Uhrzeit im bestehenden Bereich 2024-2037;
- beobachtetes Weiterlaufen der Uhr zwischen zwei Prüfungen;
- Oszillator-Stoppflag **OSF** und Oszillatorfreigabe für Batteriebetrieb **EOSC**;
- RTC-Zeit und Differenz zur Gerätezeit;
- **RTC prüfen** sowie **RTC auf Browserzeit stellen**.

Die RTC wird im Betrieb wiederholt geprüft. Nach Verbindungsverlust wird die Bibliothek bei erneut erreichbarer RTC wieder initialisiert. Die Laufprüfung benötigt anfangs mehrere Sekunden. Ein gesetztes OSF bedeutet eine frühere oder aktuelle Taktunterbrechung, auch bei erstmaliger Versorgung; es ist **kein Beweis für eine leere Batterie**. Die Batteriespannung wird nicht gemessen. Zum Batterieabnahmetest Uhr stellen, Hauptversorgung einige Minuten trennen und ohne NTP neu starten.

Die Prüfung läuft ausschließlich im Logger-Task und teilt den I2C-Bus mit dem optionalen SHT31. I2C- und SD-Treiberaufrufe können die Aktualisierung verzögern. Ein nicht aktueller Prüfstatus wird nicht als RTC OK ausgegeben. Ein anderer I2C-Baustein an 0x68 kann nicht allein durch einen ACK eindeutig als DS3231 identifiziert werden.

## Bestehende Anschlüsse und Funktionen

Temperaturleitungen weiterhin IO4/IO5, RTC/SHT31 SDA6/SCL7, Sensorversorgung und Pull-ups 3V3. Kamera bleibt abgesteckt. SDMMC/SPI-Erkennung und RGB-LED aus V1.0.2 sind erhalten. Die grafischen Anschlusspläne im Ordner docs zeigen dieselbe unveränderte Belegung; ihre Beschriftung nennt noch V1.0.2.



- Zwei unabhängige 1-Wire-Busse, Messung alle 5 s, 12 Bit, Offset, Mittel/Min/Max je Speicherintervall. Fehlerwerte leer, keine erfundenen Daten. Start-/Konfigurationswechsel können Teilintervalle ergeben. Abtastung und SD-Speicherung in eigenem FreeRTOS-Task; Modell und Web separat. Watchdog für Logger; SD-Lesezugriffe sind synchronisiert und können kurze Verzögerungen verursachen.
- UTC intern, lokale Tagesgrenze Europe/Berlin (23/25 Stunden bei Zeitumstellung). RTC muss nach erstmaliger Inbetriebnahme gültig gestellt werden. Zeitbereich 2024–2037 wegen Arduino-2.x-Zeitkompatibilität. Bei ungültiger Zeit Live-Messung, aber keine SD-Zeilen. Datenlücken werden nicht aufgefüllt. Zeitkorrekturen oder Änderungen der Konfiguration können ein laufendes Intervall verwerfen.
- `/data/YYYY-MM-DD.csv` pro lokalem Tag statt Monats-Rohdateien: kleine Dateien, einfache Wiederherstellung und schnelle Abfragen. Zeitstempel `epoch_utc` bezeichnet das Ende des Messintervalls; der Datensatz um Mitternacht gehört zum vorherigen Tag. `expected_n` ist die erwartete Abtastzahl, `water_n/air_n/rh_n` sind gültige Messungen. Rohdaten mit Punkt als Dezimalzeichen; Excel-Export mit Semikolon, Dezimalkomma, UTC-ISO und Ortszeit. Downloads maximal 93 Tage pro Zeitraum, Einzeldateien jederzeit. Diagramm maximal ca. 1000 Punkte, mindestens 10-Minuten-Bins (bzw. gewähltes längeres Speicherintervall); keine Rohdatengenauigkeit im Diagramm.
- `/reports/YYYY-MM-DD.json` persistierte Tagesberichte. Vortag wird nach Tageswechsel erzeugt; bei Neustart werden die vergangenen 31 Tage schrittweise nachgeholt, ältere auf Abruf. Vergleich bis 366 Tage und CSV-Export im Browser. Froststunden/Gradstunden aus Intervallmittelwerten und gültiger Abtastdauer, daher Näherungswerte. Tages-Nettoenergie basiert auf erstem/letztem gültigen Intervallmittel und gespeichertem Volumen, nicht exakten Mitternachtswerten. Vorzeichen: negativ = Abnahme. Keine Energie bei wechselndem Volumen im Berichtszeitraum. Fehlende Zeiträume und Mischvolumen nicht extrapolieren. Summe von Tagesenergien enthält keine Übergänge zwischen Tagesmessfenstern.
- `/events.log` protokolliert Start, Sensorstatus, SD-Status, Zeitstellung und Alarmwechsel, soweit SD verfügbar. Alarmzustände mit Hysterese/Verzögerung; nur optisch und Dashboard/MQTT. Alarmstatus wird nach Neustart neu bewertet; kein persistenter Quittierungsstatus, keine garantierte Alarmzustellung, keine Aktorik.
- Thermische Kapazität 1,163 kWh/(m³ K). Modell lernt aus 6-h-Blöcken der letzten 8 Tage, der jüngste Tag wird für Validierung zurückgehalten. Mindestens 48 h Daten und 6 brauchbare Trainingsblöcke; in der Praxis kann das deutlich länger dauern. Modell verwirft nichtpositive/unplausible Koeffizienten und Blöcke mit Messlücken. MAE beschreibt nur den Fehler der geprüften 6-h-Blöcke; kein statistisches Konfidenzintervall. Training wird aus SD-Daten nach Neustart neu aufgebaut. Kurzfristige lineare Trends über 6/24 h; keine verlässliche Langfristprognose aus Trend allein. 72-h-Szenario mit konstanter angenommener Außentemperatur. Kein Wetterdienst. Heizbedarf als empirische stationäre Schätzung (COP einstellbar), nicht als Auslegungsnachweis. Ein einzelner Wasserfühler muss repräsentativ sein. Wind, Verdunstung, Sonneneinstrahlung, Bodenwärme, Wasserzuflüsse, Heizung, Eisbildung und Schichtung sind nicht separat modelliert.
- SHT31 standardmäßig deaktiviert. Bei Aktivierung I²C-Suche, Feuchte/Taupunkt/absolute Feuchte/Reifpunkt/Dampfdruckdifferenz im Dashboard. Fehlende Werte leer; keine Modellabhängigkeit. Optionale Datenfelder bleiben in der CSV vorhanden.
- SD-Fehler: Wiederanlauf mit Wartezeiten bis maximal 30 s (zusätzlich Dauer der Treiber-/Mountversuche); FIFO für 144 Datensätze im RAM (bei 10 min bis 24 h; bei 1 min bis 144 min). Bei Überlauf ältester Datensatz verloren, Zähler seit Start. RAM-Puffer geht bei Stromausfall verloren. SD-Datei wird je Intervall geschlossen; keine Garantie gegen FAT32-Schäden durch abruptes Abschalten. Keine automatische Löschung. Regelmäßig sichern. Konfiguration persistent im NVS, kein separates UI-Konfigurationsbackup in diesem Stand.
- Keine externen Webbibliotheken/CDNs. HTML/CSS/JS im Firmware-Flash, responsive Oberfläche, Live-Aktualisierung, Touch-/Maus-Zeitwertanzeige, CSV-Export, Tagesreport, Diagnose, Konfiguration, Szenario. Lokale REST-API mit Basic Auth (`/api/status`, `/api/history?from=...&to=...`, `/api/day?date=...`, `/api/files`, `/api/download?date=...`, GET/POST `/api/config`, POST `/api/time`). Zusätzliche Diagnose-/Test- und Sensor-Endpunkte siehe `docs/API.md`.



## Dokumentation und Abnahme

- `docs/TEST_REPORT.md`: tatsächlich ausgeführte Prüfungen und offene Hardwaretests.
- `docs/API.md`: bestehende API sowie Ergänzungen für V1.0.3.
- `docs/BOARD_RESEARCH.md`: belegte Board-/SD-/RGB-Pins, unverändert aus V1.0.2.
- `docs/Anschlussplan-grafisch.pdf`: Grundverdrahtung und Mehrfühler-Beispiel.
- `SHA256SUMS.txt` und `MANIFEST.json`: Paketinhalt und Prüfsummen.

Die Root-Webseite und API-Antworten werden nicht mehr als veraltete Browserkopie zwischengespeichert. Die Firmwareversion wird im Footer und in `/api/status` mit 1.0.3 gemeldet. Nach Upload bei Bedarf einmal vollständig neu laden.

</details>
