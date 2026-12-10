# Testbericht ThermoLogger S3 V1.0.3

Stand: 9. Dezember 2026. **Nicht auf dem tatsächlichen ESP32-S3, echten DS18B20 oder DS3231 getestet.** Die folgenden Softwaretests wurden tatsächlich ausgeführt.

## Sensorverwaltung und dritter Fühler

- C++11-Hosttests für bestehende Einstellungsübernahme, neue Hauptnamen/Ein-Aus, DS18B20-Familie und ROM-CRC, sechs Zusatzkanäle, doppelte Adressen und Hauptkanalkonflikte erfolgreich.
- Node-Test mit simuliertem DOM/API: drei erkannte Fühler an IO4/IO5, dritter Fühler noch nicht aktiviert; Zusatzkanal wird angeboten, bekommt den Namen Technikraum, wird aktiviert und gespeichert; ROM und IO4 werden automatisch übernommen; Dashboard zeigt dritte Kachel.
- Eigene Namen für Wasser/Luft, Ausschalten der Luftkachel, Erhalt ungespeicherter Namensänderungen während neuer Sensorfunde, Dublettenabwehr und Isolation der allgemeinen Konfiguration von Sensorzuordnungen geprüft.
- Bestehende Mathematik-/Alarmtests sowie SD-Profil-/Fehlerinjektionstests unverändert erfolgreich. Thermische Funktionen, SD-Verwaltung und CSV-Header gegenüber V1.0.2 unverändert.

## RTC-Prüfung

`tests/rtc_test.cpp` testet die tatsächlich verwendete Registerdekodierung und Laufprüfung: gültige BCD-/Kalenderdaten, 12/24-Stunden-Format einschließlich 12 AM/PM, Schaltjahr, ungültige Daten und Reservierungsbits, beobachteter Lauf, Stillstand, unerwarteter Sprung, Reset nach Zeitstellung und Millisekundenüberlauf.

RTC-OK-/OSF-Warnanzeige und RTC-Test-POST wurden im UI-Test mit simulierten Antworten geprüft. Keine echten I2C-Zeit-/Statusregister gelesen, kein Batterieausfall simuliert. Ein OSF ist kein direkter Batterietest. Implementierungsgrundlage: [Herstellerdatenblatt DS3231, Zeit-/Status-/Kontrollregister](https://www.analog.com/media/en/technical-documentation/data-sheets/ds3231.pdf) und [RTClib 2.1.4](https://github.com/adafruit/RTClib/blob/2.1.4/src/RTC_DS3231.cpp).

## Echter Browser mit simulierten Gerätedaten

Die gebündelte Weboberfläche wurde in einem separaten, unsichtbaren Chrome-Profil als lokale Testseite mit simulierten API-Antworten geladen. Der dritte Fühler wurde über die tatsächlichen DOM-Felder aktiviert und benannt; Dashboardtext und RTC-Badge wurden kontrolliert. Desktopdarstellung, schmale Sensoransicht mit 500 CSS-Pixeln ohne horizontalen Seitenüberlauf und isolierte RTC-Karte wurden dargestellt und visuell kontrolliert. Dies ist kein Test im tatsächlichen Geräte-WLAN und kein Test auf einem echten Smartphone. Die RTC-Karte wurde zur visuellen Prüfung im Test isoliert; der Produktcode bleibt unverändert.

## ESP32-Build und Paket

Referenzprofil `s3_cam` mit PlatformIO 6.2.0, espressif32 6.10.0, Arduino-ESP32 2.0.17 und festgelegten Bibliotheksversionen erfolgreich. Statischer RAM 52.884 Byte; Flash-Anwendung 1.063.585 Byte, innerhalb des bisherigen OTA-Slots. Das ist keine Messung des Laufzeit-Heaps oder der Stack-Spitzen.

Fertiges ESP32-S3-Image mit esptool 4.5.1 geprüft: Prüfsumme und Validierungshash gültig. Quellcode meldet VERSION 1.0.3; ausgelieferte Binärdateien stammen vom finalen Build. Bisherige REST-Routen und 15-spaltiger CSV-Header erhalten. Paketdateien und ZIP-Integrität mit SHA256 erneut geprüft. Alternative Buildprofile nicht separat vollständig gebaut; das Referenzbinary enthält alle bisherigen Laufzeitprofile.

## Protokolle und Reproduktion

`docs/test-logs/` enthält Build, fünf Hosttests, Node-UI-Test, Chrome-Testresultate und Imageprüfung. Nach einem Referenzbuild mit installierten Headern:

```powershell
tests/run-host-tests.ps1 -Compiler g++
node tests/web_ui_test.cjs
```

Hier wurden die Hosttests mit Zig 0.13.0 im C++11-Modus ausgeführt. Die Testdatei `tests/browser_fixture.html` enthält die lokale Browser-Simulation mit ausschließlich erfundenen Testdaten. Sie kann ohne ESP32 geöffnet werden und ist kein Ersatz für Hardwaretests.

## Noch auf Hardware abnehmen

1. V1.0.2-Einstellungen behalten, V1.0.3 hochladen und Footer/API-Version prüfen. Kein Flash-Erase.
2. Mit drei DS18B20 suchen; tatsächliche IO4/IO5-Zuordnung bestätigen, dritten Fühler aktivieren/benennen und nach Neustart prüfen.
3. Fühler abziehen, wieder anstecken und etwa eine Minute bzw. neue Suche warten; keine erfundenen Werte oder stillschweigende Hauptsensor-Neubindung. Eigene Namen, Ein/Aus, ROM-Zuordnung, Offset und Dashboard prüfen.
4. RTC bei normalem Betrieb und bei I2C-Ausfall prüfen. Zeit stellen und Laufkontrolle abwarten. Batteriepuffer mit mehrminütiger Trennung der Hauptversorgung und Neustart ohne NTP prüfen. Batterietyp zur RTC-Modul-Ladeschaltung passend wählen.
5. SD, FIFO/Wiederanlauf, RTC/NTP-/Browserzeit, CSV-/Tagesberichte, Alarme, MQTT, OTA sowie mindestens 48-72 Stunden Dauerbetrieb erneut am Gerät abnehmen.

Grenzen: Zusatzkanäle bleiben Livewerte; keine zusätzliche CSV-/MQTT-Aufzeichnung. Kein Batterie-Spannungssensor, keine elektrische Ortsbestimmung jenseits der zwei durchsuchten IO-Leitungen und keine Echtzeitgarantie während Treiberzugriffen.
