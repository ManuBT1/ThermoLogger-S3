# Web-OTA und Rücksprung in 1.1.0

## Implementiert

Das Installationspaket für den ESP32-S3 enthält einen fest zugeordneten Bootloader. Beim Start vergleicht die Firmware die ersten 15.104 Flash-Bytes mit dessen SHA-256. Der Build erfordert ein SDK mit aktivierter Rollback-Option. Die Partitionstabelle enthält otadata ab 0xe000 und zwei App-Slots ab 0x10000 und 0x340000 mit jeweils 0x330000 Bytes.

Der Upload ist standardmäßig gesperrt. Die alte ArduinoOTA-Schnittstelle wird nicht mehr gestartet. Das alte Konfigurationsfeld ota schaltet den neuen Upload nicht frei. Der Webserver prüft Admin-Anmeldung, Freigabe, Startzustand, Größe und Zielpartition vor dem Schreiben. Nur das inaktive Image wird beschrieben. Familienkennung, SHA-256 und ESP-Imageprüfung müssen stimmen. Die Bootauswahl ändert sich erst beim Abschluss der POST-Anfrage.

Der Arduino-Hook verifyRollbackLater verschiebt die Bestätigung bis nach dem Start. Bei PENDING_VERIFY läuft ein 120-Sekunden-Timer. Frühestens nach 15 Sekunden bestätigt ein angemeldeter POST des Update-Tabs die App, wenn Konfiguration, AP, SD-Schreib-/Lesetest und aktuelle Messung der eingeschalteten Hauptfühler in Ordnung sind. Andernfalls führt der Neustart zum Rücksprung durch den Bootloader. Die Frist beginnt in setup(). Hänger vor setup() benötigen einen unabhängigen Reset. Fehler nach der Bestätigung, NVS- und SD-Inhalte werden nicht zurückgerollt.

Die Oberfläche verwendet HTTP Basic. Nur über ein vertrauenswürdiges lokales Netz oder VPN bedienen. Prüfsumme und Gerätekennung sind kein Ersatz für eine digitale Signatur.

## Abnahme auf dem Gerät steht aus

1. USB-Kit installieren. Zugangsdaten und Datenbestand prüfen. GET /api/ota/readiness muss nach Aktivierung knownLoader und safeWebOtaReady melden. Slot notieren.
2. Falsche Prüfsumme und abgebrochenen Transfer testen. Die alte App muss im selben Slot bleiben.
3. Das mitgelieferte App-Image erneut per Web einspielen. Den Tab offen halten. Nach dem Test müssen Slotwechsel und pending=false sichtbar sein. Noch einmal neu starten und Slot vergleichen.
4. Image erneut einspielen, diesmal nach Annahme den Tab schließen. Nach mindestens zwei Minuten neu verbinden. Prüfen, ob der zuvor bestätigte Slot aktiv ist.
5. Mit Testgerät den Reset während des unbestätigten Starts und ein fehlgeschlagenes Einbinden der SD-Karte prüfen. Nach dem Rücksprung WLAN, Konfiguration und CSV-Fortsetzung prüfen.

[ESP-IDF OTA und Rollback](https://docs.espressif.com/projects/esp-idf/en/v4.4.7/esp32s3/api-reference/system/ota.html)
