# ThermoLogger-S3 1.8.4 · Entwicklungsstand

Stand 01.01.2027. Phase: Mock-up freigegeben, Release Candidate kompiliert, softwareseitig getestet und veröffentlicht. Hardwareabnahme ausstehend.

## Ausgangsbasis

- Branch: `feature/1.8.4-stability` (aus dem neueren `fix/portal-wifi-diagnostics-184` erstellt).
- Basis-Commit: `841006c266ca285dddef6903843df19011a52f1e`. Zwei Commits nach 1.8.3 RC 2 (`d43a0e7b1bb8720c1f192b3096c4025a13848db3`): WLAN-Hinweise und Subnetzvergleich; HEAD-Antworten für Portalrouten. Ein erfolgreicher CI-Lauf dieser beiden Fixes ist noch nicht belegt.
- main, develop und feature/next-release-audit liegen hinter 1.8.3 RC 2. Bisherige Releases bleiben unverändert.
- PlatformIO: Arduino, ESP32-S3 devkitc-1, espressif32 6.10.0, s3_cam, konservatives 8-MB-Layout `default_8MB.csv`; zwei App-Partitionen je 0x330000 (3.342.336 Byte). `rescue_lab` nutzt eine eigene Laborpartitionierung. Keine automatische Migration des Bootloaders oder der Partitionstabelle.
- 1.8.3-Prüfliste: alle 176 Anforderungen als Regression R183-* übernommen, vorhandene Ergebnisse und offene Punkte im neuen CSV erhalten. Keine ungeprüfte Übernahme als bestanden.

## Abgeschlossene Vorarbeiten

- [Bestandsaufnahme WLAN und Captive Portal](mockup-1.8.4/network-audit.md)
- [Bestandsaufnahme OTA und Rückfall](mockup-1.8.4/ota-audit.md)
- [Bestandsaufnahme Systemdiagnose](mockup-1.8.4/diagnostics-audit.md)
- [Interaktive Oberfläche und Quellen](mockup-1.8.4/index.html), Simulation ohne Netzwerkzugriff auf einen Logger. [Direkt benutzbare private Vorschau](https://thermologger-184-vorschau.exquisitejoust17.chatgpt.site). Alle 12 Situationen auswählbar.
- [Prüfliste](PRUEFLISTE-1.8.4.csv) mit 501 Zeilen einschließlich 176 geerbter Regressionen und 44 geforderter Testszenarien. Nummern in der neuen Liste sind eigene prüfbare Kennungen.
- In der Designphase kein produktiver Firmwarecode geändert. Alte Messdaten und Speicherarchitektur bleiben bei der Umsetzung erhalten.

## Erkenntnisse und technische Entscheidungen

1. AP und STA haben bereits separate IP-Schnittstellen. DHCP ist im bisherigen Quellcode Standard. Statische IP ist keine nachgewiesene Ursache. Ein überlappendes Netz (z. B. Router ebenfalls 192.168.4.0/24) ist ein plausibler separater Konflikt. AP 192.168.4.1/24 fest, STA mit DHCP als Default; statisch nur optional und mit Validierung. Überschneidung sicher melden und neuen Verbindungsversuch abbrechen, bisherige Konfiguration erhalten.
2. Funkhardware wird geteilt. Kanalwechsel kann AP-Clients vorübergehend trennen. Ereignisgesteuerter, serialisierter Verbindungsmanager, definierte Fristen und keine unkontrollierten Retry-Aufrufe. Diagnose aus Ereignissen und zeitlich begrenzten Probes, Gateway nicht allein anhand ICMP, Quellenfehler und DNS getrennt.
3. Der vorhandene synchrone WebServer-Multipart-Upload kann Status/Abbruch blockieren. OTA-Transfer muss klein portioniert, zeitlich begrenzt und mit Ressourcenreserve ausgeführt werden. Beide Zugriffspfade und Stromausfall am Gerät abnehmen. Für den Mock-up ist der Übertragungszustand nur eine Simulation.
4. Vorhandener OTA-Snapshot sichert die Hauptkonfiguration, weitere NVS-Schlüssel fehlen. Vollständigen versionsbezogenen, integritätsgesicherten Snapshot mit Transaktionsstatus entwickeln; Altversionen können neue Restore-Metadaten nicht lesen. Bei Erstmigration aus 1.8.3 Änderungen an alten Schlüsseln in Bewährung einfrieren bzw. rückwärtskompatibel halten. Browser-lokale Einstellungen separat behandeln. NVS-Kapazität am Gerät prüfen, keine automatische Partitionsmigration.
5. Die bisherigen Diagnosefelder und vorhandenen RAM-Logs wiederverwenden. Diagnose-JSON nur über Admin-Endpunkt, auf Positivliste strukturierter Felder begrenzen, default anonymisieren. Keine sensiblen Daten, auch im erweiterten Bericht. Statusbericht darf keine neuen Netzwerk-/SD-Tests starten. Gewöhnliche Logs ausschließlich RAM. Mess-/Kalibrierprotokoll bleibt erhalten.
6. Hardwarewerte, insbesondere PSRAM, Flash und Notpuffergröße, werden im Mock-up als ausdrücklich fiktive Beispieldaten dargestellt. Firmware muss sie dynamisch auslesen.

## Nachweise

- `node mockup-1.8.4/test-preview.cjs` und `node mockup-1.8.4/test-ota.cjs` im docs-Verzeichnis (Skripte verwenden den konkreten Vorschaucode): 12 Szenarien, simulierte Diagnose, Maskierung, Scan, gemeinsamer Schnittstellenstatus, JSON-Anonymisierung, PSRAM/SD-Alternativen, 120 s Frist, Upload-Stillstand, Prüfsummenfehler, Platzmangel, Sicherungsfehler und simulierte Bewährung/Rückfall bestanden.
- Browser-Smoke-Test in der Entwicklungsansicht: WLAN-Scan gestartet, DHCP-Fehlerdiagnose gestartet, OTA-Modus aktiviert und Systemdiagnose dargestellt. Keine vollständige mobile Browserabnahme. JS-Syntaxprüfungen erfolgreich.
- Bestehende Hosttests `tests/net183.py` und `tests/ota_test.py` im lokalen 1.8.3-Basisstand erfolgreich (keine Abnahme der neueren zwei Fixes).
- Kein neuer Build, keine neue OTA-Datei, kein neuer Release, kein Hardwaretest. Jeder reale Hardwarefall bleibt offen.

## Umsetzung nach Freigabe

- WLAN-Manager und Diagnose-Assistent, statisches IPv4 optional, Ereignis-/Verbindungsstatistik und Backoff. Neue Host-Policytests.
- Chunk-OTA und verifizierter Konfigurationssnapshot, Schutz alter Konfiguration in 24-h-Bewährungsphase. Neue OTA-Policytests und vorhandene Rescue-Simulation.
- System-/Hardwarediagnose und datensparsamer Report, MQTT-Worker, Quellendiagnose, Verbindungsassistent und UI-Integration.
- Lokale Hosttests: bisherige Node-/Python-/C++-Regressionen (Archiv, CSV, Kalibrierung, Sensortausch, Dashboard, Kiosk, Portal- und Netzwerkregeln) bestanden. Neue Tests werden im Workflow zusätzlich ausgeführt.
- Lokales Chromium nicht nutzbar; der vollständige GitHub-Actions-Browserjob ist im dritten Lauf erfolgreich. Die ersten beiden Läufe fanden einen Bericht-Downloadfehler sowie einen Fehler im neuen Test (eingeklapptes Update-Panel); beide korrigiert.
- Weder reale Geräteabnahme noch 24-h-Langzeittest durchgeführt; keine Stable-Freigabe.

## Veröffentlichter Stand

- Release-Commit: `a6ec05cc22d2a1f1ca1eb7f8b686d5fdcbef55e0` (Branch feature/1.8.4-stability; nachfolgende reine Dokumentationsänderungen ändern die getestete Firmware nicht).
- [GitHub Actions 53137210098](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/53137210098): Build, Browser und Candidate erfolgreich.
- [Pre-Release v1.8.4-rc.1](https://github.com/ManuBT1/ThermoLogger-S3/releases/tag/v1.8.4-rc.1) veröffentlicht und als Pre-Release verifiziert (kein Draft, keine Stable-Freigabe).
- OTA-BIN: 1.555.920 Byte, ZIP: 945.911 Byte.
- Linker: Flash 1.555.549/3.342.336 Byte (46,5 %); statischer RAM 65.824/327.680 Byte (20,1 %). Keine Aussage über tatsächlichen freien Heap im Betrieb.
- SHA-256: `9166cd3f894fa03786e7a00a441fec85595eb929abd154ee343f214991dd0587`.
- Alle drei Release-Assets unabhängig per direktem Download geladen. SHA-256, ZIP-Integrität und Identität der entpackten BIN erfolgreich geprüft.
- [Testprotokoll](TESTPROTOKOLL-1.8.4.md), [Installation und technische Grenzen](OTA-1.8.4.md), [Prüfliste](PRUEFLISTE-1.8.4.csv).

## Nächster konkreter Schritt

Hardwareabnahme auf Test-ESP32 mit SD-Sicherung und USB-Rettungszugang. Insbesondere beide OTA-Wege, AP/STA-Kanalwechsel, DHCP/static, Smartphone-Hotspot, Android-Portal, Offline/Online-Quellen, Langzeit-/NVS-Ressourcen, 24-h-Bewährung und Rückfall prüfen. Keine produktive Stable-Freigabe bis zur Hardwareabnahme. Fehler mit dem neuen anonymisierten Systembericht dokumentieren.
