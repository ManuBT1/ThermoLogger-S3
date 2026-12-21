# Nächste Firmware: Bestandsaufnahme (21.12.2026)

Status: **Planung und Code-Sichtung, keine implementierte neue Firmware**. Ausgangspunkt: main, v1.0.3. Hardwaretests stehen aus.

## Im Quellcode nachgewiesen
- Arduino/PlatformIO auf ESP32-S3, `src/main.cpp` Version 1.0.3.
- `ArduinoOTA` ist eingebunden, wird bei aktivierter Option gestartet und im Loop bedient. Das ist **noch kein Firmware-Upload im Web-Dashboard**.
- WLAN startet in AP bzw. AP+STA; im Modus `sta` wird der AP nach erfolgreicher Verbindung ausdrücklich abgeschaltet. Für dauerhaftes AP+STA ist das zu ändern.
- MQTT sendet bereits einen Status-JSON an `<topic>/status`; Discovery und steuerbare Home-Assistant-Entitäten sind in den geprüften Stellen nicht belegt.
- Bestehende Sensorverwaltung für DS18B20 und CSV-Export sind in README beschrieben. Zusätzliche DS18B20-Kanäle werden bislang nur live angezeigt, **nicht aufgezeichnet**.
- Vorhandener SHT31 ist optional. DHT22-Unterstützung ist noch zu prüfen/ergänzen.
- `platformio.ini` verwendet `default_8MB.csv` als Partitionstabelle; die konkrete Tabelle und die OTA-Slot-Größen müssen vor Rollback-Implementierung überprüft werden. Keine Rollback-Garantie ohne Partitionierungs- und Bootloaderprüfung.

## Geplanter Umfang
1. Zwei DHT22 (innen/außen), Temperatur, relative Feuchte, Taupunkt, absolute Feuchte; GPIO-Zuordnung und Datenmodell prüfen.
2. Statistikzeitfilter in 15-Minuten-Schritten; Zeitzone und Sommerzeit berücksichtigen.
3. Sensorname, Reihenfolge, Sichtbarkeit für Dashboard und Statistik; Aufzeichnung unabhängig von Sichtbarkeit. Bestehendes CSV-Schema und Migration explizit behandeln.
4. AP+STA dauerhaft parallel, Netzwerkeinstellungen im Dashboard.
5. Geschützter Web-OTA-Upload mit zwei Firmware-Slots, Integritätsprüfung, Selbsttest und Rollback; Einstellungen und SD-Daten erhalten. Fehlgeschlagene Erststarts zurückrollen, spätere Laufzeitfehler separat überwachen.
6. Home Assistant: MQTT Discovery mit eindeutigen IDs, availability, Sensoren und validierten steuerbaren Einstellungen. Logger muss ohne Broker weiterarbeiten.

## Vor Freigabe zu prüfen
- Gesamte Projektstruktur und alle Implementierungsdateien, vorhandene OTA-Partitionierung, freier Flash/RAM.
- Ob bestehende Firmware ohne USB auf ein neues Partitionierungsschema wechseln kann (nicht voraussetzen).
- Sicherheitskonzept für HTTP-Basic-Auth, ArduinoOTA-Passwort und MQTT; Zugangsdaten nicht protokollieren.
- Firmware kompilieren, vorhandene Tests ausführen, OTA-Erfolgs-/Fehlschlag/Rollback auf echter Hardware prüfen.
- CSV-Export und bisherige gespeicherte Daten/Einstellungen regressionsprüfen.

**Keine Änderungen an main, keine installierbare neue Firmware und noch keine abgeschlossenen Tests.**
