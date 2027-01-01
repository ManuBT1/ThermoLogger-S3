# ThermoLogger-S3 1.8.4 – Stabilitätskandidat

## Änderungen gegenüber 1.8.3 RC 2

- AP 192.168.4.1/24 bleibt lokaler Verwaltungszugang; STA DHCP standardmäßig, optional validierte statische IPv4-Konfiguration. Adressbereiche dürfen nicht überlappen. Funkkanal ist hardwarebedingt gemeinsam; ein Kanalwechsel kann AP-Endgeräte kurz trennen.
- Ereignisbasierte WLAN-Verwaltung, pro Versuch 25 s Frist, gestaffelte Wiederverbindung, keine automatische Hintergrundsuche. Prüfzeit und aktuelle Verbindung getrennt. Bestehende Zugangsdaten und IP-Parameter erst nach erfolgreicher IP-Verbindung gemeinsam speichern. Fehlercodes sind Indizien, keine eindeutige Passwortdiagnose.
- Manueller Verbindungsassistent mit 13 Schritten. Der ICMP-Gatewaytest kann von Routern geblockt werden; ein fehlgeschlagener Test oder zwei nicht erreichbare Quellen beweisen für sich keinen Internetausfall. HTTPS-HEAD prüft Erreichbarkeit, nicht den Inhalt eines Datensatzes.
- OTA-Update-Modus nutzt den lokalen Serverendpunkt; nur ungenutzte Schnittstelle pausieren, bei mehreren AP-Clients oder unklarem Eingang beide erhalten. Maximal 120 s bis zum ersten Upload, danach 15 s ohne Fortschritt und 15 min Gesamtdauer. Web-Upload in 4-KiB-Blöcken, SHA-256 und Firmwarefamilie, finale App-Validierung durch SDK. Firmwareübertragung und Status weiterhin über HTTP, nur im vertrauenswürdigen lokalen Netz. Alte Multipart-Schnittstelle im unabhängigen Rescue bleibt erhalten.
- Typisierte, SHA-256-verifizierte, an das konkrete App-Image gebundene Sicherung aller inventarisierten persistenten Konfigurationsschlüssel (config inklusive Zugangsdaten, kiosk183, feeds183, annualClean, curves, primaryA/W). Nicht zur Konfiguration gehören Laufzeitstatistiken, Logs, irreversible Löschmarken und Browser-LocalStorage. Aktuelle Kalibrierungssequenzen und ausstehende Historienrecords bleiben beim manuellen Rückfall erhalten. Falls NVS-Speicher nicht reicht oder der Snapshot nicht vollständig lesbar ist, Update bzw. manuelle Wiederherstellung sicher ablehnen.
- 24 Stunden Bewährung; persistente Einstellungen werden in dieser Phase nicht verändert. Damit kann auch 1.8.3 beim ersten Upgrade automatisch zurückfallen. Der vollständige Altsnapshot wird auf dem ersten 1.8.4-Start nur rekonstruiert, wenn die passende alte Hauptkonfiguration unverändert verifiziert werden kann. Ein fehlendes Internet, ein einzelner fehlender Sensor und eine fehlende SD-Karte sind keine Rückfallgründe.
- MQTT-Netzwerkoperationen in eigener Task, Konfigurationskommandos über begrenzte Queue. Quellenabrufe und Diagnose serialisiert, strukturierte HTTP-/TLS-Fehler und Dauer. MQTT/Quellen/Scan und teure Webabfragen im Update-Modus pausieren.
- Dynamische Systeminformationen, Speicherverlauf, RAM-Ereignisring. JSON-Bericht direkt vom Gerät (Admin), Netzwerkdetails nur nach bewusster Auswahl, keine Kennwörter, Tokens, Rohprotokolle, vollständigen Einstellungen oder dauerhafte Berichtsdatei. Sensor-/Alarmhistorie und Kalibrierung werden separat weitergeführt. Nicht ermittelbare Hardware-/Diagnosewerte werden als unbekannt ausgewiesen.

## Installation und Rückweg

1. SD und Konfiguration sichern, USB-Rettungszugang bereithalten. Nicht zuerst auf dem produktiven Logger in der Mühle testen. Keine automatische Löschung auf Produktivdaten aktivieren.
2. ZIP entpacken, SHA256SUMS.txt gegen BIN prüfen. Windows: `Get-FileHash .\ThermoLogger-S3-1.8.4.bin -Algorithm SHA256`.
3. Aus 1.8.3 RC 2 direkt über ThermoLogger-AP mit `http://192.168.4.1` anmelden, Web-OTA erlauben, Update-Modus aktivieren. Vorhandenes **1.8.3-UI** überträgt das 1.8.4-Image noch mit dessen Multipart-Pfad. Neue Chunk-Oberfläche gilt für spätere Updates aus 1.8.4. Kein automatischer Bootloader- oder Partitionstabellenwechsel.
4. App-BIN und Prüfsumme eintragen und Übertragung starten. Auf stabile Versorgung und die 24-stündige Bewährung achten. Bei abweichendem Partitionslayout oder unbekanntem Bootloader stoppen; kontrollierte USB-Migration separat prüfen.
5. Manuelle Wiederherstellung zeigt Zielversion und Sicherungszeit. Dazu erneut das Admin-Kennwort eingeben. Die damaligen Zugangsdaten müssen verfügbar sein. Keine Löschung der neuen Messhistorie.

## Build und Test

```sh
python -m pip install platformio==6.1.18
pio run -e s3_cam -e rescue_lab
sha256sum .pio/build/s3_cam/firmware.bin
```

Der [Workflow](https://github.com/ManuBT1/ThermoLogger-S3/actions/workflows/firmware-184-check.yml) enthält die Host-, Browser- und Buildtests. Der Kandidat wird nur nach beiden erfolgreichen Jobs erstellt; die Release-Assets werden danach erneut heruntergeladen und abgeglichen. Nur s3_cam ist OTA-Image; rescue_lab ist Laborbuild. Zwei App-Slots mit 0x330000 Byte im konservativen 8-MB-Layout, Bootloader-Hash Prüfung unverändert. Speicherarchitektur und Datenformate aus [1.8.3](OTA-1.8.3.md) bleiben erhalten.

## Grenzen und Hardwareprüfung

Keine Hardwareabnahme durch Hosttests oder CI. Testliste: [PRUEFLISTE-1.8.4.csv](PRUEFLISTE-1.8.4.csv). Speziell beide OTA-Wege, AP/STA-Kanalwechsel, Android-Portal, DHCP/Hotspot, Netzwerkverlust bei OTA, echter Stromausfall, beschädigte SD, Heap/Task-Reserven, Bootloader-Rollback, vollständige NVS-Wiederherstellung und 24-h-Bewährung prüfen. Die SHA-256-Prüfung ist eine Integritätsprüfung, keine digitale Signatur. Bei gemeinsamem Funkkanal keine Garantie für unterbrechungsfreien AP-Zugriff. NVS kann bei großem Konfigurations-/Kalibrierprotokoll nicht ausreichend Speicher für Snapshot oder Wiederherstellungsjournal bereitstellen. Keine produktive Stable-Freigabe ohne Hardwaretests.
