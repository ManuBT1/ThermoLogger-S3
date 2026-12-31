# ThermoLogger S3 1.8.2 · Testversion

Basis ist 1.8.1-recovery (2423059). Der Hardwaretest steht aus.

## Installation und Rückfall

Vorher Messdaten exportieren und Konfiguration sichern. Nur die s3_cam-App-BIN bei positiver OTA-Bereitschaft auf dem kompatiblen 8-MB-System installieren. SHA-256 aus dem zugehörigen Release prüfen. Im geschützten Bereich unter Firmware und Updates die BIN und ihren Prüfschlüssel verwenden. Bei abgewiesener Bereitschaft den Schutz aktiv lassen. Nicht die Rettungs-App hochladen.

Während des Updates und der 24-stündigen Bewährungszeit Stromversorgung sichern. Bei Reset vor Bestätigung kann der Bootloader zur gültigen Vorgängerversion zurückkehren. Die Konfiguration in NVS und das Archiv auf SD bleiben versionsübergreifend bestehen. Nur bei leerem Konfigurationsspeicher sind für die Erstinstallation zwei Eingaben über USB (115200 Baud, jeweils LF) nötig. Erst das Geräte-WLAN-Passwort, dann das Admin-Passwort eingeben. Keine Aufzeichnung der seriellen Sitzung verwenden.

## Bedienung

Im Geräte-WLAN http://192.168.4.1/ aufrufen. Die Startseite zeigt Luft, Wasser und Feuchte für jeden mit Netzwerkzugriff an. Anmelden öffnet /admin. HTTP überträgt Anmeldedaten ohne Transportverschlüsselung. Nur in vertrauenswürdigen Netzen einsetzen.

„Verbindung prüfen“ speichert nach erfolgreicher WLAN-Verbindung mit IP. Das kann bei einem Kanalwechsel das Handy kurz trennen. Bei Problemen nach ca. 30 Sekunden wieder über das Geräte-WLAN öffnen. Ein Haken bestätigt die letzte erfolgreiche Prüfung. Den aktuellen Status separat beachten. Ohne gültige Uhr gibt es zunächst keinen Zeitstempel.

Online-Werte bezieht der Browser. Mobilfunk kann Internet ermöglichen, während der Logger kein Haus-WLAN hat. Fehlgeschlagene Abrufe werden nach 30 Sekunden bis 15 Minuten wiederholt. Browser können DNS-, CORS- und andere Netzwerkfehler zusammenfassen. Die letzten Werte liegen lokal im jeweiligen Browser.

## Speicherung und Hardwareabnahme

Das Roharchiv sammelt bis zu 60 Messungen im RAM. Es schreibt spätestens nach fünf Minuten bei betriebsbereiter Karte, bei einminütigem Speicherintervall nach einer Minute. Tageswechsel, volle Gruppe und geplanter Neustart lösen eine frühere Speicherung aus. Bei knappem RAM erfolgt Einzelaufzeichnung. Ein Stromausfall kann die noch nicht geschriebenen Werte kosten. Ohne SD sind die Puffer begrenzt. Verlustzähler in der Live-Diagnose prüfen. Das bisherige Format der Rohdaten, CSV-Mittelwerte und Kalibrierhistorie bleibt erhalten.

Am Testgerät prüfen: Android-Anmeldefenster, Browserzugriff, falscher WLAN-Schlüssel, DHCP-Ausfall, fehlendes Internet, Wiederkehr des Routers, Live-Wetter und Pegel, RTC und Sensoren, SD-Ausfall, Tageswechsel, CSV-Vergleich, Heap über 24 Stunden, OTA-Bestätigung und separater Rollbackversuch. Keine Stable-Freigabe vor Abnahme.

## Mobile Vorschau mit simulierten Antworten

![Einstellungen](settings182.png)
![WLAN](wifi182.png)
