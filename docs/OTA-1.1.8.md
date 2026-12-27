# ThermoLogger S3 1.1.8 · OTA-Kandidat

## Status

Vorhandene Firmware: 1.1.7 (Basiscommit 5ca8579c34c0394de5c520d5b5953b9f811980ce).
Neue Firmware: 1.1.8, Zielprofil s3_cam, Arduino/ESP32-S3, 8-MB-Partitionierung.
Die GitHub-Action **Firmware 1.1.8 OTA candidate** erzeugt App-BIN, Rückfall-BIN 1.1.7 und SHA256SUMS.txt.
Nur aus einem erfolgreich abgeschlossenen Lauf installieren. Die OTA-Funktion wurde im Softwaretest geprüft; eine physische Abnahme ist noch erforderlich.

## Vor dem Update

1. Im System Firmwareversion, Uhrzeit, SD-Status, Messwerte, RAM-Puffer und OTA-Bereitschaft prüfen. Einstellungen als JSON sichern, Messdateien einschließlich Kalibrierung und Tauschprotokoll von der SD-Karte sichern. Passwörter werden nicht exportiert.
2. Wenn möglich unmittelbar nach Speicherung eines regulären Messintervalls aktualisieren. Nicht gespeicherte RAM-Daten können beim Neustart verloren gehen.
3. Ausschließlich das Profil s3_cam und den vorhandenen kompatiblen Rollback-Bootloader verwenden. Falls /api/ota/readiness safeWebOtaReady nicht meldet, nicht per Browser flashen; die USB-Installation mit dem passenden Bootloader prüfen.
4. App-BIN ThermoLogger-S3-1.1.8.bin und deren SHA-256 aus dem GitHub-Aktionsartefakt laden. SHA in PowerShell mit Get-FileHash -Algorithm SHA256 überprüfen. Rückfall-BIN ebenfalls lokal aufbewahren. Keinen kompletten Flashdump, keine Partitionstabelle und keinen Bootloader über OTA übertragen.
5. Updates in Einstellungen erlauben, speichern und Verbindung erneut aufbauen. Gerät und Smartphone im gleichen vertrauenswürdigen Netzwerk halten. Keine Portweiterleitung aus dem Internet.

## Installation

In Einstellungen unter Firmware aktualisieren die App-BIN auswählen, exakt deren 64-stelligen SHA-256 eintragen und Installation bestätigen. Tab offen lassen, Stromversorgung stabil halten. Bei Neustart nötigenfalls erneut mit dem Logger-WLAN verbinden. Die Bestätigung erfolgt erst nach bestandenem Selbsttest über die bestehende OTA-Logik. Anschließend die Seite neu laden und Version 1.1.8 kontrollieren.

Falls das Gerät nicht erreichbar ist, nicht wiederholt ausschalten. Rücksprung abwarten, WLAN und Version prüfen. Automatischer Rücksprung setzt die kompatible Bootloader-/Partitionstabelle voraus. Bei dauerhaftem Ausfall USB-Zugriff nutzen. Ein Downgrade auf 1.1.7 ignoriert neue DHT-Offsets und kann sie beim Speichern entfernen. Deshalb vorher Konfiguration sichern und Kalibrierungs-/Tauschwarteschlange auf SD schreiben lassen.

## Abnahme auf dem Gerät

- [ ] AP und gegebenenfalls Haus-WLAN erreichbar; korrekte lokale Zeit/RTC.
- [ ] DS18B20 und DHT22 liefern plausible frische Werte.
- [ ] Sensor aktivieren, Dashboard-Häkchen, Name und Farbe speichern. DHT22: Temperatur und relative Feuchte unabhängig sichtbar.
- [ ] DHT22 IO15: Referenz vergleichen, Offset speichern, Historie kontrollieren. Austausch erst nach tatsächlichem Wechsel registrieren.
- [ ] Tagesdatei, Zusatzdatei und Kalibrierdatei exportieren; alte Zeilen unverändert; korrigierter Temperaturwert = Rohwert + Offset.
- [ ] 7-/30-/90-Tage-Kurve, Mehrfachachsen, Einzelwerte, Legende, Hell-/Dunkelmodus.
- [ ] Einstellungen: beide mitlaufenden Buttons, Validierungsfehler bleiben sichtbar.
- [ ] Standortwetter und 72-h-Prognose; Flusswerte mit Quellenzeit bzw. sichtbarer Fehlermeldung. Online-Abruf setzt Internet am Browser voraus.
- [ ] Heizkurve inkl. eigener Heizgrenztemperatur, Steilheit, Verschiebung, Heizlast, unabhängige Bivalenzschwellen. Tatsächlich aufgezeichneten Vorlauffühler zuordnen.
- [ ] Nach mindestens einem vollen Speicherintervall neuen SD-Datensatz prüfen.
- [ ] OTA-Rückfall auf Testhardware kontrollieren. Keine absichtlichen Stromausfälle auf dem produktiven Logger.

## Messdaten und Grenzen

DHT22 besitzt keine abfragbare Seriennummer. Die Wechselnummer kennzeichnet einen bestätigten physischen Austausch, und die Messreihe bleibt bestehen. Temperaturkorrekturen werden ab dem Speichern angewendet, nicht rückwirkend. Vorhandene CSV-Spalten bleiben gleich. Die Korrektur der relativen Feuchte wird in Prozentpunkten dokumentiert, auf 0–100 % begrenzt und der korrigierte Wert im Zusatzarchiv gespeichert. Der historische Rohwert der relativen Feuchte ist bisher nicht separat gespeichert. Für den Außen-DHT sind die Offsetfelder über die Konfigurations-API verfügbar; die Kombifühlerkarte ist für IO15 ausgelegt. 

Das Soll-Ist-Diagramm verwendet gemessene Außenluft (Hauptkanal Luft) und den ausgewählten Ist-Kanal. Die Heizkurve ist ein lineares Planungsmodell, keine Regelung. Standort, Flussmessstelle, Heizkurve und Design werden im Browser gespeichert. Für die Abkühlung eines Wasserspeichers wird aus Messung/Modell oder manuellen Werten eine 72-Stunden-Prognose berechnet. Keine Flussabkühlung, keine automatische WP-Umschaltung. Online-Daten werden nicht als lokale Sensorwerte archiviert.

## GKD-Datenserver (optional)

Der Browser ruft öffentliche GKD-Messwertseiten direkt ab. Falls der Anbieter CORS unterbindet, bleiben die Werte als nicht verfügbar gekennzeichnet. Die Messstelle ist verlinkt. Als Alternative enthält das Repository gateway/server.mjs, einen kleinen Node-20+-Dienst mit fest vorgegebenen GKD-Messstellen. Er benötigt einen Internetzugang und HTTPS-Reverse-Proxy. ALLOWED_ORIGINS enthält die exakte(n) Logger-Origin(s), z. B. http://192.168.4.1, PORT ist standardmäßig 8787; der Dienst bindet nur 127.0.0.1. Keine freie URL-Weiterleitung und keine Logger-Zugangsdaten. Die HTTPS-Basisadresse unter Einstellungen → Standort und Fluss eintragen. Der Dienst gehört nicht zur ESP32-BIN. Live-Netzwerk und CORS sind vor der Abnahme zu prüfen.
