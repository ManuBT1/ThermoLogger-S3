# Testbericht V1.0.2

Stand: 9. Dezember 2026. **Kein ESP32-Board und keine angeschlossenen Fühler, LED oder SD-Karte standen für Hardwaretests zur Verfügung.** Die folgenden Softwaretests wurden tatsächlich ausgeführt. Sie ersetzen die unten aufgeführte Hardwareabnahme nicht.

## ESP32-Build

- Referenzprofil `s3_cam`: erfolgreich mit PlatformIO Core 6.2.0, `espressif32@6.10.0`, Arduino-ESP32 2.0.17, Xtensa-ESP32S3-Toolchain 8.4.0, esptool 4.5.1.
- Direkte Bibliotheken einschließlich Adafruit BusIO 1.17.4 sind in `platformio.ini` festgelegt. Die Abhängigkeitsliste und Größen stehen im vollständigen Buildlog unter `test-logs/`.
- Anwendungsimage etwa 1,05 MB, deutlich unter dem OTA-Slot von 0x330000 Byte. Statisch reservierter RAM etwa 52,6 kB. Laufzeit-Heap, Stack-Spitzen und Langzeitstabilität sind damit nicht gemessen.
- `s3_cam_sd_swapped` und `s3_cam_legacy` sind Quellcode-Kompatibilitätsprofile mit anderen Voreinstellungen. Sie wurden nicht separat vollständig für ESP32 gebaut; das ausgelieferte Binary ist ausschließlich `s3_cam`. Alle benannten Profile sind im Referenzbinary zur Laufzeit auswählbar.
- esptool `image_info`: ESP32-S3-Image lesbar, Prüfsumme und Validierungshash gültig. Nicht auf ein Gerät geflasht.

## SDMMC und SPI

`tests/storage_test.cpp` testet die tatsächlich verwendete Profil-/Busplanung und denselben 512-Byte-Testalgorithmus mit einem Dateisystemadapter, der gezielt Fehler erzeugt:

- richtige ESPS3-Pins und SPI-CS38, Reihenfolge und reduzierte Taktraten, festes Profil ohne fremde Pinversuche, externer SPI-Leser;
- Ausschluss ungeeigneter, doppelter und mit RGB kollidierender externer SPI-Pins;
- Wiederanlaufwartezeiten, Obergrenze und Millisekundenüberlauf;
- erfolgreicher Schreib-/Lesetest einschließlich Wiederöffnen und Löschen;
- vorhandene Datei gleichen Namens bleibt unverändert;
- fehlgeschlagenes Öffnen zum Schreiben, kurzes Schreiben, fehlgeschlagenes Öffnen zum Lesen, kurzes Lesen, absichtlich verfälschte Lesedaten und fehlgeschlagenes Löschen werden erkannt;
- fremde vorhandene Messdateien werden nicht geändert.

Die Treiber, physische Leitungen, Geschwindigkeit, FAT32-Metadaten, Kartenwechsel, schreibgeschützte oder volle reale Karten und reale Stromausfälle wurden nicht simuliert oder am Board geprüft. Der Adapter testet die Anwendungsschicht; er beweist keine Persistenz nach Versorgungsausfall und keinen Schreibdurchgriff durch einen Kartencontrollercache.

## RGB-LED

Softwaretest für die echte Farbfolgenfunktion: Rot/Grün/Blau/Weiß/Aus und Zeitgrenzen 0,8/1,6/2,4/3,2/4,0 Sekunden. Die Browseraktion und Fehleranzeige wurden mit simulierten Antworten geprüft. RMT-/NeoPixel-Treiber, Signalpegel, Farbreihenfolge und sichtbares Leuchten bleiben Hardwaretests. Das Gerät behauptet ausschließlich „Signal gesendet“.

## Sensorvorbereitung für Felix

`tests/sensor_test.cpp`: DS18B20-Familie und CRC, Groß-/Kleinschreibung, sechs benannte Zusatzkanäle, doppelte Adressen, Konflikte mit konfigurierten Hauptfühlern, unvollständige Einstellungen und ausreichend großer JSON-Speicher. Zusätzliche Kanäle bleiben ausdrücklich außerhalb der CSV, Berichte, Alarme, MQTT und Prognosen.

Die feste automatische Hauptsensorbindung wird im NVS gespeichert; physisches Suchen, 1-Wire-Buslast, NVS-Persistenz, Wiederanstecken und reale Mehrfühler-Messungen wurden nicht auf Hardware geprüft. Eine Zuordnungsänderung eines Hauptfühlers verwirft das laufende Aggregationsintervall, damit Werte verschiedener Fühler nicht in einem Mittelwert vermischt werden.

## Einstellungen und bisherige Funktionen

`tests/config_test.cpp`: V1.0.1-JSON ohne neue Felder übernimmt Einstellungen und Passwörter; neue Hardwarefelder erhalten Standardwerte. Ungültige Typen/Pins/Busse werden abgelehnt; leere Passwortfelder behalten ihren Wert; öffentliche Konfiguration enthält keine Passwortfelder. Hostadapter verwendet `std::string` statt ESP32-String; die tatsächliche NVS-Lese-/Schreibintegration ist nicht getestet.

`tests/thermal_test.cpp`: bestehende Berechnungen, Modell und Alarmhysterese erfolgreich. `include/thermal.h` und dieser Originaltest sind bytegleich mit V1.0.1. Quellprüfung bestätigt alle bisherigen registrierten Routen und exakt den bisherigen 15-spaltigen CSV-Header. Dies ist keine vollständige End-to-End-Abnahme aller bisherigen Funktionen.

## Web-Test

`tests/web_ui_test.cjs`: JavaScript-Syntax, eindeutige statische IDs, Darstellung mit simuliertem DOM/API, SD-Test-/Neuinitialisierungs-/LED-/Sensorsuche-POST, Anzeige eines HTTP-409-Fehlers, numerische Hardwarefelder und sechs Zusatzkanäle beim Speichern, keine doppelten Livekacheln nach Aktualisierung. Ausgeführt im Node-Runtime mit den Standardmodulen.

Kein echter Browser am ESP32, keine echte HTTP-Anmeldung, kein WLAN-Ausfall und keine reale Dateiübertragung wurden getestet. Die lokalen API-/DOM-Antworten sind Testdaten. Die Authentifizierungsprüfung der neuen Endpunkte wurde im Quellcode kontrolliert.

## Dokumente und Paket

Korrigierter zweitseitiger Anschlussplan neu erzeugt, beide Seiten gerendert und visuell kontrolliert. ZIP-Inhalt, Pfade und SHA256-Dateien nach Erstellung erneut verifiziert. Originalarchiv unverändert, SHA256 im README und Manifest.

## Reproduzieren

Nach `pio run -e s3_cam` sind die Bibliotheksheader vorhanden. Unter Windows:

```powershell
tests/run-host-tests.ps1 -Compiler g++
# Alternativ: vollständiger Pfad zu zig.exe (Zig 0.13.0 wurde hier benutzt).
node tests/web_ui_test.cjs
```

Host-C++: C++11. Der Node-Test benötigt eine aktuelle Node-Version mit `Array.findLast` (Node 18 oder neuer). `test-logs/` enthält die hier beobachteten Ergebnisse.

## Noch am tatsächlichen Board abnehmen

1. Hardwarelayout vergleichen, Flashgröße prüfen; Referenzimage benötigt mindestens 8 MB. Kamera abgesteckt lassen.
2. SDMMC und SPI jeweils aus vollständig ausgeschaltetem Zustand mit einer gesicherten FAT32-Testkarte testen; Pins/Takt im Web prüfen. Nach SPI kann ein Stromzyklus für SDMMC erforderlich sein.
3. Ohne Karte starten, Fehleranzeige und weiterhin bedienbares Web prüfen; Karte wieder bereitstellen und FIFO-Nachschreiben kontrollieren. Entfernen im Betrieb, volle/defekte Karte und Abschalten beim Schreiben ausschließlich mit einer Testkarte prüfen. Kein Versprechen gegen FAT-Schäden oder RAM-Verlust.
4. Jeden LED-Farbschritt sichtbar prüfen; Status-LED deaktivieren und expliziten Test erneut starten.
5. Zuerst bisherige Fühler binden, dann mehrere Zusatzfühler anschließen. Adressen und Namen zuordnen, fehlende Fühler, Neustart und unveränderte Wasser-/Luftrollen kontrollieren. Mehrere Fühler in gleicher Temperatur vergleichen und Bus elektrisch prüfen.
6. RTC-Batteriepuffer, Browser-/NTP-Zeit, Mitternacht/Sommerzeit, CSV-/Tagesberichte und Prognosen mit realen Daten prüfen. WLAN-Modi, MQTT, OTA und mindestens 48-72 Stunden Dauerbetrieb testen.

Grenzen: keine Echtzeitgarantie während SD-Treiberaufrufen oder längeren gegenseitigen Zugriffen; kein Ersatz für Kartendetektor, Durchgangsmessung oder Oszilloskop. Kein sicherheitsgerichtetes Frostschutzsystem.
