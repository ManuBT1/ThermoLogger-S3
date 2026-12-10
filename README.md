# ThermoLogger S3 - V1.0.2

Weiterentwicklung des vollständigen Originalarchivs V1.0.1. Vollständiger Quellcode, festgelegte Bibliotheksversionen, ESP32-Firmware-Binaries, korrigierter Anschlussplan und reproduzierbare Tests sind enthalten. **Auf ESP32-S3 kompiliert; noch nicht auf der tatsächlichen Platine getestet.**

## Direkt anfangen

1. ZIP entpacken und den Ordner mit `platformio.ini` in PlatformIO öffnen. Die Kamera bleibt abgesteckt. Bestehende SD-Daten vorher sichern.
2. `pio run -e s3_cam -t upload` ausführen. Beim Update kein `erase_flash` verwenden: Konfiguration, Passwörter und bestehende CSV-Dateien sollen erhalten bleiben. Das Projekt verwendet weiterhin mindestens 8 MB Flash und das bisherige 8-MB-Partitionslayout. PSRAM wird nicht benötigt. Für manuelles Flashen fertiger Binaries siehe `firmware/FLASHEN.txt`.
3. UART/CH340-USB verwenden. Monitor 115200 Baud; DTR und RTS sind im Projekt ausgeschaltet. Der Monitor zeigt AP- und Webpasswort an. AP `ThermoLogger-S3`, Browser `http://192.168.4.1`, Benutzer `admin`. Bereits gespeicherte Zugangsdaten bleiben gültig.
4. Im Browser **System** öffnen: **SD Schreib-/Lesetest**, **SD neu initialisieren**, **LED-Farbtest starten**. Keine zusätzlichen Befehle im Browser oder seriellen Monitor eintippen. Ergebnisse und Versuchsliste erscheinen direkt auf dieser Seite. Diagnose kann als JSON heruntergeladen werden.
5. Uhrzeit vom Browser übernehmen. Bei gültiger Zeit und bereiter SD eine vollständige Speicherperiode warten und eine CSV herunterladen. Für die Abnahme vorübergehend 1 Minute einstellen, danach wieder den gewünschten Wert.

## Korrigierte Boardbelegung

Für das dokumentierte ESPS3 RE:1.0 mit 3D-Antenne, diskretem ESP32-S3 und zwei USB-C-Buchsen:

| Funktion | Anschluss |
|---|---|
| DS18B20 Wasser / Luft | IO4 / IO5; je ein 4,7-kOhm-Pull-up nach 3V3 |
| DS3231 und optional SHT31 | SDA IO6, SCL IO7, Versorgung und Pull-ups 3V3 |
| Interne SD, SDMMC 1 Bit | CLK42, CMD39, D0=41 |
| Interne SD, SPI | SCK42, MOSI39, MISO41, CS38 |
| RGB-LED | SK6812-EC20 an IO33, GRB, 800 kbit/s, 24 Bit RGB |

Die V1.0.1 verwendete für SD und LED ein anderes Platinenlayout. Die belastbaren Nachweise und die Grenzen der Zuordnung stehen in [docs/BOARD_RESEARCH.md](docs/BOARD_RESEARCH.md). Der [Anschlussplan](docs/Anschlussplan.pdf) wurde entsprechend ersetzt. Die physische Platine muss mit diesem Layout übereinstimmen; eine automatische Identifikation der Boardrevision gibt es nicht.

## SD-Erkennung, Diagnose und Wiederanlauf

- Standard: `sdMode=auto`, `sdProfile=auto`. Es werden ausschließlich die drei benannten SDMMC-Profile mit reduziertem Takt und danach die belegte SPI-Belegung des ESPS3-Slots versucht. Das erste vollständig geprüfte Ergebnis wird verwendet. In den Einstellungen können Bus, Profil und maximaler Takt festgelegt werden; dafür ist kein Neubauen nötig.
- Erfolgreiches Mounten reicht nicht aus: Kartentyp, `/data` und `/reports` als Verzeichnisse sowie Schreiben, Schließen, erneutes Öffnen, vollständiges Lesen/Vergleichen und Löschen einer 512-Byte-Testdatei werden geprüft. Vorhandene Dateien werden für den Test nicht überschrieben; Testdateinamen sind zufällig und auf Nichtvorhandensein geprüft. Es wird niemals automatisch formatiert.
- Jede Minute läuft derselbe kleine Schreib-/Lesetest, auch ohne gültige Uhr oder Messdatei. Dadurch werden entfernte bzw. unbrauchbare Karten im laufenden Betrieb erkannt. Die Testnutzdaten verursachen etwa 720 KiB Schreibvolumen pro Tag, zusätzlich Dateisystem-Metadaten. Bei Schreib-/Lesefehlern wird die Schnittstelle beendet und erneut initialisiert. Ein physisches Entfernen während des Schreibens kann dennoch FAT-Schäden verursachen.
- Browser und serieller Monitor zeigen Bus, Profil, Pins, Takt, Kapazität/Belegung, Mountversuche, Ausfälle, Testzähler, aktuellen/letzten Fehler und Versuchsliste. Mountfehler werden nicht fälschlich als sicherer Beweis für „keine Karte“ ausgegeben.
- Messzeilen bleiben bei fehlgeschlagenem Schreiben im bestehenden FIFO. Nach dem Schließen wird auch die gespeicherte Zeile erneut gelesen, bevor sie aus dem FIFO entfernt wird. Jeder Remount verwirft den Cache des letzten gespeicherten Zeitstempels, damit ein Kartenwechsel keine Zeilen irrtümlich unterdrückt. Eine laufende Dateiübertragung wird bei einem Remount abgebrochen, statt Daten zweier Karten zu vermischen.
- FIFO weiterhin 144 Datensätze im RAM, ältester Datensatz bei Überlauf verworfen, Verlustzähler sichtbar. Nichtflüchtige Pufferung bei Stromausfall wird nicht versprochen.
- Nach Verwendung von SPI kann für den Wechsel zu SDMMC ein vollständiges Aus- und Einschalten nötig sein. Die Karte hat keinen separat geschalteten Versorgungsanschluss. SD-Treiberaufrufe und gegenseitige SD-Zugriffe können die Messung kurz anhalten; dies ist keine Echtzeitgarantie. Fehlende Messungen werden nicht erfunden.

Die vorhandenen Buildnamen `s3_cam_sd_swapped` sowie `s3_cam_legacy` setzen nur andere Voreinstellungen. Bereits gespeicherte Hardwareeinstellungen haben Vorrang. Das Tauschprofil ist unbestätigt und ausschließlich eine ausdrücklich gekennzeichnete Kompatibilitätsoption.

## LED-Test

Unter System wird Rot, Grün, Blau, Weiß und Aus jeweils 0,8 Sekunden gesendet. Danach kehrt die LED zur Statusanzeige zurück. Der ausdrücklich gestartete Test funktioniert auch bei deaktivierter Status-LED. Pin 33/48, Typ SK6812 RGB/WS2812 RGB, Farbreihenfolge GRB/RGB und Helligkeit sind einstellbar. Es gibt keinen Rückkanal: „Signal gesendet“ bedeutet nicht, dass die LED tatsächlich geleuchtet hat. Für das belegte Board sind IO33 und SK6812-EC20 RGB korrekt; ein RGBW-Datenformat ist nicht vorgesehen.

## Vorbereitung für Felix: zusätzliche Temperaturfühler

Bis zu **acht DS18B20 insgesamt**: Wasser, Luft und sechs optionale Zusatzkanäle. Zusätzliche Fühler hängen an einem der beiden bestehenden 1-Wire-Busse IO4/IO5. Jeder Fühler: VDD 3V3, gemeinsame Masse, DQ an den ausgewählten Bus. Pro Bus ein geeigneter Pull-up; zusätzliche Module mit eigenen Pull-ups nicht unbesehen parallel schalten. Kein parasitärer Betrieb. Bei langen Leitungen sind Topologie, Leitungslänge und Pull-up elektrisch zu prüfen; acht Kanäle sind kein Nachweis für acht beliebig lange Fühlerleitungen.

1. Zunächst die bisherigen Wasser-/Luftfühler allein anschließen und starten. Ihre ROM-Adressen werden getrennt von den Einstellungen im NVS fest gespeichert. Ein später fehlender Hauptfühler wird nicht automatisch durch den nun ersten Busfund ersetzt. Bei mehreren bereits angeschlossenen Fühlern die Hauptadressen ausdrücklich zuordnen.
2. Zusatzfühler anschließen, unter System **DS18B20 suchen** wählen. Die Suche läuft zwischen Messkonvertierungen. Bis zu 16 gefundene Adressen werden zur Diagnose aufgelistet; nutzbar sind zwei Haupt- und sechs Zusatzkanäle.
3. Einstellungen öffnen: bei Bedarf Wasser-/Luft-ROM fest eintragen; im Abschnitt Zusatzfühler Name, Bus, 16-stellige ROM, Offset und Aktivierung einstellen. Die Eingabe prüft DS18B20-Familie und ROM-CRC, doppelte aktive Adressen und ausdrücklich konfigurierte Hauptadressen. Ein Konflikt mit einer automatisch gebundenen Hauptadresse wird zusätzlich im Livekanal angezeigt.
4. Die nächsten Werte erscheinen in der Übersicht und unter System. Nicht erreichbare, noch nicht frisch gemessene oder fehlerhafte Fühler erscheinen ohne erfundenen Temperaturwert. Name/Zuordnung bleiben nach Neustart erhalten.

**Wie beauftragt nur Vorbereitung, Erkennung, Namen und Livewerte:** Zusatzkanäle werden in dieser Version nicht in CSV, Tagesberichten, Alarmgrenzen, MQTT oder Prognosen verwendet. Das bisherige 15-spaltige Messformat und alle bestehenden Auswertungen bleiben erhalten. Die Sensor-API liefert die Zusatzwerte separat. Späterer Ausbau der Aufzeichnung kann darauf aufsetzen.

## Bestehende Funktionen


- Zwei unabhängige 1-Wire-Busse, Messung alle 5 s, 12 Bit, Offset, Mittel/Min/Max je Speicherintervall. Fehlerwerte leer, keine erfundenen Daten. Start-/Konfigurationswechsel können Teilintervalle ergeben. Abtastung und SD-Speicherung in eigenem FreeRTOS-Task; Modell und Web separat. Watchdog für Logger; SD-Lesezugriffe sind synchronisiert und können kurze Verzögerungen verursachen.
- UTC intern, lokale Tagesgrenze Europe/Berlin (23/25 Stunden bei Zeitumstellung). RTC muss nach erstmaliger Inbetriebnahme gültig gestellt werden. Zeitbereich 2024–2037 wegen Arduino-2.x-Zeitkompatibilität. Bei ungültiger Zeit Live-Messung, aber keine SD-Zeilen. Datenlücken werden nicht aufgefüllt. Zeitkorrekturen oder Änderungen der Konfiguration können ein laufendes Intervall verwerfen.
- `/data/YYYY-MM-DD.csv` pro lokalem Tag statt Monats-Rohdateien: kleine Dateien, einfache Wiederherstellung und schnelle Abfragen. Zeitstempel `epoch_utc` bezeichnet das Ende des Messintervalls; der Datensatz um Mitternacht gehört zum vorherigen Tag. `expected_n` ist die erwartete Abtastzahl, `water_n/air_n/rh_n` sind gültige Messungen. Rohdaten mit Punkt als Dezimalzeichen; Excel-Export mit Semikolon, Dezimalkomma, UTC-ISO und Ortszeit. Downloads maximal 93 Tage pro Zeitraum, Einzeldateien jederzeit. Diagramm maximal ca. 1000 Punkte, mindestens 10-Minuten-Bins (bzw. gewähltes längeres Speicherintervall); keine Rohdatengenauigkeit im Diagramm.
- `/reports/YYYY-MM-DD.json` persistierte Tagesberichte. Vortag wird nach Tageswechsel erzeugt; bei Neustart werden die vergangenen 31 Tage schrittweise nachgeholt, ältere auf Abruf. Vergleich bis 366 Tage und CSV-Export im Browser. Froststunden/Gradstunden aus Intervallmittelwerten und gültiger Abtastdauer, daher Näherungswerte. Tages-Nettoenergie basiert auf erstem/letztem gültigen Intervallmittel und gespeichertem Volumen, nicht exakten Mitternachtswerten. Vorzeichen: negativ = Abnahme. Keine Energie bei wechselndem Volumen im Berichtszeitraum. Fehlende Zeiträume und Mischvolumen nicht extrapolieren. Summe von Tagesenergien enthält keine Übergänge zwischen Tagesmessfenstern.
- `/events.log` protokolliert Start, Sensorstatus, SD-Status, Zeitstellung und Alarmwechsel, soweit SD verfügbar. Alarmzustände mit Hysterese/Verzögerung; nur optisch und Dashboard/MQTT. Alarmstatus wird nach Neustart neu bewertet; kein persistenter Quittierungsstatus, keine garantierte Alarmzustellung, keine Aktorik.
- Thermische Kapazität 1,163 kWh/(m³ K). Modell lernt aus 6-h-Blöcken der letzten 8 Tage, der jüngste Tag wird für Validierung zurückgehalten. Mindestens 48 h Daten und 6 brauchbare Trainingsblöcke; in der Praxis kann das deutlich länger dauern. Modell verwirft nichtpositive/unplausible Koeffizienten und Blöcke mit Messlücken. MAE beschreibt nur den Fehler der geprüften 6-h-Blöcke; kein statistisches Konfidenzintervall. Training wird aus SD-Daten nach Neustart neu aufgebaut. Kurzfristige lineare Trends über 6/24 h; keine verlässliche Langfristprognose aus Trend allein. 72-h-Szenario mit konstanter angenommener Außentemperatur. Kein Wetterdienst. Heizbedarf als empirische stationäre Schätzung (COP einstellbar), nicht als Auslegungsnachweis. Ein einzelner Wasserfühler muss repräsentativ sein. Wind, Verdunstung, Sonneneinstrahlung, Bodenwärme, Wasserzuflüsse, Heizung, Eisbildung und Schichtung sind nicht separat modelliert.
- SHT31 standardmäßig deaktiviert. Bei Aktivierung I²C-Suche, Feuchte/Taupunkt/absolute Feuchte/Reifpunkt/Dampfdruckdifferenz im Dashboard. Fehlende Werte leer; keine Modellabhängigkeit. Optionale Datenfelder bleiben in der CSV vorhanden.
- SD-Fehler: Wiederanlauf mit Wartezeiten bis maximal 30 s (zusätzlich Dauer der Treiber-/Mountversuche); FIFO für 144 Datensätze im RAM (bei 10 min bis 24 h; bei 1 min bis 144 min). Bei Überlauf ältester Datensatz verloren, Zähler seit Start. RAM-Puffer geht bei Stromausfall verloren. SD-Datei wird je Intervall geschlossen; keine Garantie gegen FAT32-Schäden durch abruptes Abschalten. Keine automatische Löschung. Regelmäßig sichern. Konfiguration persistent im NVS, kein separates UI-Konfigurationsbackup in diesem Stand.
- Keine externen Webbibliotheken/CDNs. HTML/CSS/JS im Firmware-Flash, responsive Oberfläche, Live-Aktualisierung, Touch-/Maus-Zeitwertanzeige, CSV-Export, Tagesreport, Diagnose, Konfiguration, Szenario. Lokale REST-API mit Basic Auth (`/api/status`, `/api/history?from=...&to=...`, `/api/day?date=...`, `/api/files`, `/api/download?date=...`, GET/POST `/api/config`, POST `/api/time`). Zusätzliche Diagnose-/Test- und Sensor-Endpunkte siehe `docs/API.md`.


## Prüfungen und Grenzen

Siehe [docs/TEST_REPORT.md](docs/TEST_REPORT.md) für tatsächlich ausgeführte Tests und noch offene Hardwareabnahme. [docs/API.md](docs/API.md) beschreibt die neuen Endpunkte. Sensoren, SD, RGB-LED, RTC, WLAN, MQTT, OTA, Stromausfall- und Langzeittests müssen auf dem konkreten Gerät geprüft werden. Der Quellcode der thermischen Berechnungen ist gegenüber V1.0.1 unverändert. Kein sicherheitsgerichtetes Frostschutzsystem und keine Aktorik.

## Herkunft

Ausgangsarchiv: `ThermoLogger-S3-v1.0.1.zip`, SHA256 `cb445d0001ab29365d014978c902f093e3223c710bf3ebe04dadec1361107a0c`. Das Original wurde unverändert im Download-Ordner belassen. Geänderte Dateien und Paket-Prüfsummen stehen in `MANIFEST.json` bzw. `SHA256SUMS.txt`.
