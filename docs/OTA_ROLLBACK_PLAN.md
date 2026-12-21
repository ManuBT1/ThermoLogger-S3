# OTA-Sicherheit: Implementierungsstand (21.12.2026)

Zielversion: 1.1.0. Ausgangsversion 1.0.3 bleibt auf main unangetastet.

## Bereits implementiert
Ein authentifizierter Diagnose-Endpunkt `GET /api/ota/readiness` liefert laufende und nächste OTA-Partition samt Größe, Image-State und den kompilierten Rollback-Schalter. `safeWebOtaReady` ist bewusst immer `false`, bis die Sicherheitskette umgesetzt und getestet ist. Der Endpunkt flasht nichts und verändert keine Daten.

## Blockierende Voraussetzungen für sicheres Web-OTA
1. Flashgröße und tatsächlich geflashte Partitionstabelle auf ESP32-S3 prüfen; zwei ausreichend große OTA-Slots und OTA-Datenpartition sind erforderlich. Die vorhandene `default_8MB.csv` ist noch nicht als Rollback-tauglich verifiziert.
2. Rollback im ESP-IDF-Bootloader explizit aktivieren und die tatsächlich installierte Bootloader-Binärdatei prüfen. Ein C++-Schalter allein genügt nicht. ArduinoOTA allein liefert keine Garantie für automatisches Rollback.
3. Authentifizierten Firmware-Upload mit Größenlimit, Flash-Integritätsprüfung, Schutz vor parallelen Uploads und kontrolliertem Neustart implementieren. Authentifizierung über HTTP Basic ohne TLS ist im untrusted Netzwerk nicht ausreichend; Zugriff auf vertrauenswürdiges LAN/VPN beschränken.
4. Bei erstmaligem Booten `ESP_OTA_IMG_PENDING_VERIFY` erkennen, Sensor-/Speicher-/Webserver-Selbsttest durchführen und erst danach `esp_ota_mark_app_valid_cancel_rollback()` aufrufen; bei Fehler `esp_ota_mark_app_invalid_rollback_and_reboot()`. Verhalten bei Stromausfall und Watchdog prüfen.
5. Einstellungen und SD-Messdaten vor Schemaänderungen sichern. OTA darf diese nicht überschreiben.
6. Build, Regressionstests und reale Hardwaretests: unterbrochener Upload, ungültiges Image, fehlgeschlagener Erststart, wiederholter Neustart und Wiederherstellung.

**Keine Freigabe für OTA oder Firmware 1.1.0 vor bestandenem Hardware-Rollback-Test.**
