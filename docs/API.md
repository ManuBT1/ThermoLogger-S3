# Neue lokale API in V1.0.2

Alle Endpunkte verwenden dieselbe HTTP-Basic-Anmeldung `admin` wie die bestehende API. Keine Passwörter in Diagnosedaten. GET-Diagnosen senden `Cache-Control: no-store`. Bestehende Endpunkte und die 15 CSV-Spalten bleiben erhalten.

| Methode und Pfad | Wirkung |
|---|---|
| GET `/api/hardware` | SD-Bus, Profil, Pins, Takt, Kartentyp/-größe, Fehler, Versuchsliste, Testzähler und SD-/LED-Auftragsstatus |
| POST `/api/sd/reinit` | Geordnetes Beenden und erneute Suche einschließlich Schreib-/Lesetest; FIFO bleibt erhalten |
| POST `/api/sd/test` | Aktuell gemountete Karte mit eigener 512-Byte-Datei prüfen; fehlende Karte ergibt Fehlerstatus und startet die automatische Erholung |
| POST `/api/led/test` | Farbfolge anfordern, danach Status-LED wiederherstellen |
| GET `/api/sensors` | Gefundene DS18B20-Adressen und Busse, gebundene Hauptfühler, sechs optionale Livekanäle; `extraRecorded=false` |
| POST `/api/sensors/scan` | Suche auf beiden 1-Wire-Bussen zwischen Konvertierungen anfordern |

POST ohne Nutzdaten bzw. mit `{}`. Antwort `202 {"queued":true,"jobId":N}` bedeutet angenommen, nicht bereits erfolgreich. `409` bedeutet Auftrag läuft bereits. Die SD-/LED-Ergebnisse anschließend mit GET `/api/hardware`, die Sensorsuche mit GET `/api/sensors` verfolgen. Alle Hardwareoperationen laufen im Logger-Task. Diagnoseantworten können auch während einer Initialisierung gelesen werden; einzelne andere Dateiabfragen warten eventuell auf den SD-Zugriff.

SD-Schlüssel: `ready`, `mounted`, `readWriteOK`, `mode`, `profile`, `clk`, `cmdMosi`, `d0Miso`, `cs` (-1 bei SDMMC), `mhz`, `cardBytes`, `totalBytes`, `usedBytes`, `attempts`, `failures`, `tests`, `lastCheckMs`, `lastOKMs`, `error`, `lastError`, `trace`, `sdJobId`, `sdBusy`, `sdResult`. Zeiten in `*Ms` sind Millisekunden seit Boot und laufen nach etwa 49 Tagen über. Null bedeutet noch nicht geprüft. `lastError` bleibt nach Erholung als Historie erhalten; maßgeblich sind aktueller Status und `error`.

LED-Schlüssel: `rgbPin`, `rgbType`, `rgbOrder`, `rgbBrightness`, `ledJobId`, `ledBusy`, `ledResult`. Es gibt keinen sensorischen LED-Erfolgsnachweis.

Zusätzliche Konfiguration über die bestehende GET/POST-API `/api/config`:

- `sdMode`: `auto`, `sdmmc`, `spi` (interner ESPS3-Slot), `external_spi`.
- `sdProfile`: `auto`, `esps3_re10`, `legacy`, `legacy_swapped`. `spi` akzeptiert ausschließlich `auto` oder `esps3_re10`.
- `sdMHz`: 1, 4 oder 10; SPI maximal 4. `spiClk`, `spiMiso`, `spiMosi`, `spiCs` betreffen ausschließlich `external_spi`. Erlaubte externe GPIOs: 8-18, 21, 38-42, 47, 48; vier unterschiedliche Werte und kein RGB-Pin. Kamera muss abgesteckt bleiben; andere eigene Erweiterungen ebenfalls auf Konflikte prüfen.
- `rgbPin`: 33 oder 48. `rgbType`: `SK6812_RGB` oder `WS2812_RGB`; `rgbOrder`: `GRB` oder `RGB`; `rgbBrightness`: 1-128. Bestehendes `rgb` schaltet die Statusanzeige.
- `waterRom`, `airRom`: leer für gespeicherte automatische Bindung oder gültige DS18B20-ROM (16 Hexzeichen einschließlich CRC).
- `extraSensors`: genau sechs Objekte `{enabled: bool, bus: 0|1, rom: string, name: string, offset: number}`. Aktivierte Kanäle benötigen Namen (max. 32 Zeichen) und gültige eindeutige ROM. Bus 0=IO4, Bus 1=IO5; Offset -5 bis +5 K.

Fehlerhafte Konfiguration: `400`; SD-Hardwareeinstellungen während laufendem SD-Auftrag: `409`. Änderungen am SD-Backend werden ohne Neustart an den Logger übergeben. Neue Felder fehlen im V1.0.1-NVS: Sie erhalten automatisch die neuen Voreinstellungen; vorhandene gültige Einstellungen und Passwörter werden übernommen.


## Ergänzungen V1.0.3

`GET /api/status`: zusätzlich `waterName`, `airName`, `waterEnabled`, `airEnabled`. Namen beeinflussen die Dashboardanzeige; die bisherigen JSON-Schlüssel `water` und `air` bleiben bestehen.

`GET /api/sensors`: zusätzlich `channels` mit acht Kanälen (`key`, `name`, `enabled`, `rom`, `bus`, `pin`, `detected`, `online`, `recorded`, `value`, `error`), `scannedMs`; jeder `found`-Eintrag zusätzlich `pin`, roher `value`, `online`, `readMs`. Die bisherige `extra`-Liste bleibt erhalten. Der Browser schlägt unbekannte gefundene Adressen für freie Zusatzkanäle vor, aktiviert sie aber erst mit ausdrücklichem Speichern. Suche automatisch etwa jede Minute.

Konfiguration: zusätzliche Felder `waterName`, `airName` (nicht leer, maximal 32 UTF-8-Bytes), `waterEnabled`, `airEnabled` (bool). Bestehende Versionen ohne diese Felder bekommen die bisherigen Namen und beide Hauptkanäle aktiv. Sensorverwaltung speichert eine partielle Konfiguration mit diesen Feldern, `waterRom`, `airRom`, `offW`, `offA` und allen sechs `extraSensors`. Allgemeine Einstellungen senden kein `extraSensors` mehr.

`GET /api/rtc`: `present`, `readable`, `valid`, `osf`, `eosc`, `ticking` (-1=noch nicht bestätigt, 0=steht, 1=läuft, 2=unerwarteter Sprung), `good`, `fresh`, `pending`, `jobId`, `epoch`, `checkedMs`, `message`, `sda`, `scl`, `address`, `deltaSeconds` (oder null), `battery` (Hinweis, keine Spannung). `good` erfordert erreichbare/lesbare gültige RTC ohne OSF/EOSC-Warnung, beobachteten Lauf und aktuellen Check. `st.rtc` bzw. das bisherige Statusfeld `rtc` bedeutet weiterhin lesbare RTC, nicht den vollständigen Gesundheitsnachweis.

`POST /api/rtc/test`: `{}` oder leer, authentifiziert wie alle neuen Endpunkte. Antwort 202 mit jobId; 409 bei bereits ausstehender Anforderung. Die Probe wird im Logger abgearbeitet. `POST /api/time` stellt weiterhin Gerätezeit und, bei initialisierter Verbindung, die RTC; die Laufprüfung wird danach neu begonnen. Der Readback erfolgt bei der anschließenden RTC-Prüfung.

Für Rohvorschauen werden auch noch nicht aktivierte gefundene DS18B20 gelesen. Deaktivierung unterbricht nicht ihre Versorgung. Die RTC-Prüfung misst keine Batteriespannung und verändert keine Alarm-/Kontrollregister; die vorhandene Zeitstellfunktion aktualisiert Zeitregister und löscht OSF entsprechend RTClib.
