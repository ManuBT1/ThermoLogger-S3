# Testprotokoll ThermoLogger-S3 1.8.4

Stand: 01.01.2027. Hardwareabnahme ausstehend.

## Build- und Testläufe

| GitHub Actions | Ergebnis | Erkenntnis |
|---|---|---|
| [Lauf 1](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/53136792758) | Build erfolgreich, Browser fehlgeschlagen | Systembericht-Download gab dem Browser keinen zuverlässigen Dateinamen vor; korrigiert. |
| [Lauf 2](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/53137064760) | Build erfolgreich, Browser fehlgeschlagen | Bericht inklusive Inhalt korrekt, Test betätigte OTA-Knopf in eingeklapptem Bereich. Test korrigiert, keine Freigabe. |
| [Lauf 3](https://github.com/ManuBT1/ThermoLogger-S3/actions/runs/53137210098) | Build, Browser und Candidate erfolgreich | Alle Host-/Browserprüfungen der Pipeline erfolgreich; s3_cam und rescue_lab kompiliert; Release veröffentlicht. |

## Automatisierte Hosttests / Simulationen

- Netzwerk: IPv4-Parser, statische IP/Gateway/Masken/DNS-Validierung, Subnetzüberlappung, Backoff/Überlauf, simulierte Treiberereignisse, temporäres WLAN-Profil, Rückfall bei fehlerhafter Prüfung/NVS, Passwort-Leerzeichen und Maskierung.
- OTA: Host-Flash-Simulation des Rescue-Pfads (12 negative Fälle und erfolgreicher Transfer), Chunk-Größe/Reihenfolge/Timeout, SHA-Syntax, Snapshot-Struktur, 24-h-Policy, Snapshot-Codec auf simuliertem NVS einschließlich SHA-Verfälschung, Image-ID, Kapazitätsablehnung, unterbrochene Mehrschlüssel-Wiederherstellung.
- Diagnose: strukturierte Positivliste, Ereignisfilter, Ring-/Puffergrenzen und Überlauf; Admin-Guard und Bericht-Streaming im Quellcode. Kein Beleg, dass alle kritischen Laufzeitwerte auf jedem ESP32-Modell verfügbar sind.
- Regression: alte CSV- und Archivformate, Kalibrierung, Sensortausch, RTC, Speicher-/Pinvalidierung, Kurven, Kiosk, Heizung, Online-Fallback und Portalregeln.
- Browser (Chromium, simulierte API): Mobile Einstellungspanels, Passwortmaske und Sichtbarkeit, Zeilenüberlauf, statische IP-Konfiguration und Konflikt, Diagnose-Fehlermeldungen, JSON-Bericht und Dateiinhalt, OTA-Fortschritt/Blockdaten und Prüfsummenfehlersimulation. Separat Kiosk, Kurven und Online-Fehler-/Wiederherstellung.

Der Bericht und Browser-Tests verwenden ausschließlich synthetische Daten. Diese Tests sind kein Nachweis einer physischen WLAN-, SD-, TLS-, OTA- oder Bootloaderintegration. Nicht jedes der 44 Soll-Szenarien ist damit vollständig abgedeckt. Einzelstatus siehe 501-zeilige CSV.

## Hardwareabnahme – Priorität

1. **Vor Installation:** SD und Konfiguration sichern, kompatiblen S3-Bootloader und Partitionslayout bestätigen, USB-Rettung bereithalten.
2. **Lokale Erreichbarkeit:** AP, Android-Captive-Portal, Login, AP-/STA-Betrieb, DHCP, falsches Kennwort, Router-/Kanalwechsel, statische IP und überlappende Subnetze, Smartphone-Hotspot. Messungen weiter erfassen.
3. **Offline:** WLAN ohne Internet und ganz ohne Router; DNS- und HTTPS-Timeouts, Quellen-Ausfall, Wiederkehr der Internetverbindung. Zeitbasis, lokale Historie, CSV, Kiosk und Diagnose kontrollieren.
4. **OTA:** Test mit Zugriff direkt per AP und separat per Router. 120-s-Timeout, Abbruch, Übertragungsstillstand, beschädigte BIN, falscher Hash, zu wenig Speicher, Stromunterbrechung nur am Laborgerät.
5. **Rückfall:** Kritischer Bootfehler, automatische Rückkehr auf letzte bestätigte Firmware, vollständige passende Konfiguration, alte Zugangsdaten, Kalibrierungshistorie und neue Messwerte erhalten; manueller Rückfall inklusive Kennwortprüfung.
6. **Langzeit:** 24-h-Selbsttest, mehrtägiger Lasttest, Heap-Minimum, größte zusammenhängende Allokation, Task-Stack, Watchdog. SD-Ausfall, volle oder fehlerhafte Karte, RAM-Puffer und nachträgliches Schreiben, Originalzeiten und keine Duplikate. Lösch-/Defekttests nur mit synthetischen Testdateien.
7. **Hardwarevarianten:** mit/ohne PSRAM, RTC, erkannte Sensoren und Busse; Bericht auf sensible Werte prüfen.

Keine Stable-Freigabe bis zur echten Geräteabnahme.

## Verifizierte Release-Artefakte

GitHub-Commit: `a6ec05cc22d2a1f1ca1eb7f8b686d5fdcbef55e0`; [Pre-Release v1.8.4-rc.1](https://github.com/ManuBT1/ThermoLogger-S3/releases/tag/v1.8.4-rc.1).

| Asset | Bytes |
|---|---:|
| [ThermoLogger-S3-1.8.4.bin](https://github.com/ManuBT1/ThermoLogger-S3/releases/download/v1.8.4-rc.1/ThermoLogger-S3-1.8.4.bin) | 1555920 |
| [ThermoLogger-1.8.4-OTA.zip](https://github.com/ManuBT1/ThermoLogger-S3/releases/download/v1.8.4-rc.1/ThermoLogger-1.8.4-OTA.zip) | 945911 |
| [SHA256SUMS.txt](https://github.com/ManuBT1/ThermoLogger-S3/releases/download/v1.8.4-rc.1/SHA256SUMS.txt) | 92 |

Alle drei Assets per öffentlichem Direktlink tatsächlich geladen; SHA-256 der BIN und der aus ZIP entpackten BIN abgeglichen, ZIP-Test und Bytevergleich erfolgreich. SHA-256:

```
9166cd3f894fa03786e7a00a441fec85595eb929abd154ee343f214991dd0587
```

Compiler: s3_cam Flash 1.555.549 von 3.342.336 Byte (46,5 %); statischer RAM 65.824 von 327.680 Byte (20,1 %). Rescue-Laborbuild ebenfalls erfolgreich. OneWire-Bibliothek erzeugt zwei vorhandene Präprozessor-Warnungen; kein Buildfehler. Laufzeitheap und Reserven erst auf Hardware messen.
