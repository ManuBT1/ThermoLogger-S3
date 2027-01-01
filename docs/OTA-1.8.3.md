# ThermoLogger-S3 1.8.3 · Erprobung

Ausgangspunkt ist 1.8.2 RC1, c6ca49ea. Der Kandidat dient der Erprobung auf einem Testgerät. Die Installation in der Mühle setzt die Hardwareabnahme voraus.

## Installation und Rückweg

1. SD-Karte sichern, Konfiguration dokumentieren, Zugriff über USB vorbereiten. Eine zweite Karte mit synthetischen Testdaten verwenden. Keine automatische Löschung auf Produktivdaten einschalten.
2. Nur mit bestätigter Web-OTA-Bereitschaft auf dem 8-MB-S3 mit bekanntem Rollback-Bootloader und zwei gleich großen App-Slots zu 0x330000 Byte fortfahren. Bei abweichendem Layout stoppen. Erst vollständige Sicherung und kontrollierte USB-Migration mit zum Board passendem Bootloader und Partitionstabelle planen. Das OTA-Image ändert beides nicht.
3. ZIP entpacken und SHA256SUMS.txt mit der BIN vergleichen, unter Windows mit Get-FileHash. Für die erste Installation aus 1.8.2 das Haus-WLAN wie beim erfolgreichen Versuch pausieren. Direkt mit ThermoLogger verbinden, http://192.168.4.1 öffnen und als Administrator die s3_cam-BIN samt Prüfsumme übermitteln. Der neue Update-Modus steht erst ab 1.8.3 bereit.
4. Übertragung und Neustart abwarten. 24 Stunden unter stabiler Versorgung prüfen. Reset während der Bewährung kann die vorige App starten. Die Bestätigung erfolgt am Gerät. Ausbleibender Messzyklus oder HTTP-Ausfall sind kritisch, fehlendes Internet, einzelne fehlende Fühler und Kartenausfall allein nicht.
5. Manuelle Rückkehr nur bei angezeigter Zielversion nach erneuter Kennwortprüfung. Die Sicherung der Hauptkonfiguration vor dem Upload erfordert bereits den neuen Updatepfad. Bei der ersten Migration aus 1.8.2 fehlt dieser Schnappschuss. Separate NVS-Einträge für Kiosk und Quellen sind nicht Teil der Hauptsicherung. Alte Firmware kann das neue Jahresformat nicht auswerten. Vorhandene Tagesdaten bleiben erhalten.

## Bauen und prüfen

Python 3.11, PlatformIO 6.1.18, Arduino, espressif32 6.10.0, esp32-s3-devkitc-1. In der Projektwurzel ausführen.

```sh
python -m pip install platformio==6.1.18
pio run -e s3_cam -e rescue_lab
sha256sum .pio/build/s3_cam/firmware.bin
```

Nur s3_cam ist für Web-OTA vorgesehen. rescue_lab hat eine eigene Laborpartitionierung. Der Workflow .github/workflows/firmware-183-check.yml enthält die vollständigen Host-, Browser- und Buildbefehle und prüft das Image vor Veröffentlichung. Maßgeblich sind die [Läufe am jeweiligen Commit](https://github.com/ManuBT1/ThermoLogger-S3/actions/workflows/firmware-183-check.yml).

## Daten und Grenzen

* Der AP und das Heimnetz haben getrennte Schnittstellen. Bei unklarer Zuordnung oder weiteren AP-Clients bleibt der AP erhalten. Die Beobachtung eines erfolgreichen Updates im AP-Betrieb beweist keine bestimmte IP-Fehlerursache. Für den Scan gilt eine Zeitgrenze. Das Ergebnis kann früher vorliegen.
* Der öffentliche Verlauf enthält höchstens sieben Tage. Eine Stichprobe pro Stunde liegt im RAM. Nach Neustart liest ein Hintergrundprozess die Fünf-Minuten-Einträge zur vollen Stunde aus dem Jahresarchiv. Ohne passenden Eintrag bleibt eine Lücke.
* Wetterdaten sind Modellwerte von [Open-Meteo](https://open-meteo.com/en/docs). Der Wetterabruf nutzt UTC und Grad Celsius. Für [Hollfeld](https://www.gkd.bayern.de/de/fluesse/wassertemperatur/regnitz/hollfeld-24240503/messwerte/tabelle) wird eine HTML-Tabelle mit deutscher Ortszeit angenommen. Uneindeutige Herbstzeiten werden verworfen. TLS, Tabellenformat, Zeitbasis und Verfügbarkeit aller Stationen müssen am Gerät bestätigt werden. Abruf regulär alle 15 Minuten, sieben Tage Rückblick bei WLAN-Rückkehr und periodisch. Browser-Zusatzwerte bleiben getrennt. Standortwechsel führt den bestehenden Kanal fort.
* /annual/JJJJ.bin nutzt Little Endian, UTC-Sekunden und Kalenderjahre nach Europe/Berlin. Kopf mit 40 Byte laut annual183.h, Version 1, Gerätekennung, Prüfsumme. Je 332 Byte folgen Intervallbeginn, Aktivmaske, 20 Felder mit Minimum, Mittel, Maximum in Tausendsteln und gültiger Anzahl sowie Prüfsumme. Anzahl null bedeutet fehlend. Reihenfolge laut archive_web.h von water bis out_abs, dann online_air und online_water. Eine Erweiterung über die 20 Plätze benötigt ein neues Schema. Bei 105120 Intervallen pro Normaljahr rund 34,9 MB, in zehn Jahren rund 349 MB allein für BIN, auch bei 16 aktiven Kanälen. Zeitraum der aktuellen Datumslogik bis 2037 beachten.
* Je zwei abgeschlossene Intervalle werden zusammen geschrieben, am Jahreswechsel geteilt. Zusätzliche Dateien für Altformate, Kalibrierung, Wechsel und Teilintervalle erhöhen den Platzbedarf und die Schreibfrequenz. Der jährliche .idx ergänzt verspätete Online-Werte im CSV bei passendem Zeitstempel. Ein isolierter BIN-Download enthält diese Ergänzungen nicht. Ohne lokalen Datensatz fehlt die CSV-Zeile. Die bestehende Diagrammansicht ist kein vollständiger Leser dieses Index.
* Der RAM-Puffer für Jahresdaten fasst abhängig von der Speicherreserve 2 bis 288 Intervalle. Die Warteschlange für Teilintervalle ist getrennt und auf 52 Einträge begrenzt. Stromverlust verwirft offene und noch nicht gesicherte Daten. Die automatische Bereinigung ist ab Werk aus und erfordert Freigabe. Nur eine verifizierte abgeschlossene eigene Jahres-BIN ist löschbar. Zusatzdateien bleiben erhalten. Die Kartenprüfung ersetzt keine Sicherung.

## Prüfprotokoll und Freigabe

Die [Prüfliste](PRUEFLISTE-1.8.3.csv) trennt Prüfziele von Nachweisen. Lokal wurden C++-Regeln für Zeiten, Sensoren, Archive und WLAN, Python- und Node-Regressionen sowie simulierte Browserzugriffe in Chromium ausgeführt. CSV-Tests prüfen die alten Datenbreiten. Der Browser nutzt simulierte Antworten, einschließlich Nullwert, veralteter Messung, Kurswechsel zwischen online und offline und getrennter Quellenwahl. Kein Nachweis echter Funk- oder SD-Vorgänge.

Hardware offen. Beide OTA-Wege, Android-Portal, DHCP und Kanalwechsel, Uploadstillstand, Abbruch, Stromausfall, Bootschleife, 24-Stunden-Bewährung und Rückfall mit Konfiguration prüfen. Dazu echte TLS-Abrufe bei schwachem WLAN, Heap-Minimum, Kalenderwechsel, Sensortausch, volle und defekte Karte, Rückschreiben und Altdatenexport prüfen. Löschversuche ausschließlich mit synthetischen Dateien. Keine Stable-Freigabe.
