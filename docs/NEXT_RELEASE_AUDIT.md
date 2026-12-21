# ThermoLogger S3 1.1.0

Die Version ist für den Test auf der ESPS3 RE:1.0 gebaut. Die Lüftersteuerung ist nicht enthalten. Die Dateien der Version 1.0.3 im übergeordneten Firmware-Ordner sind Altbestand.

## Messwerte

- Zwei DHT22 sind optional unter Einstellungen zuschaltbar. IO15 für innen und IO16 für außen sind vorgeschlagene, auf der tatsächlichen Platine noch zu prüfende Anschlüsse. Beide sind zunächst aus. Bei externer SPI-Belegung derselben Pins wird die Konfiguration abgelehnt. Die Sensoren liefern Temperatur und relative Feuchte. Taupunkt und absolute Feuchte werden berechnet.
- Bis zu sechs weitere DS18B20 behalten ihre Zuordnung zu den beiden Bussen. Die ursprüngliche Tages-CSV mit 15 Spalten bleibt erhalten. Parallel liegen bei aktiven Zusatzkanälen unter /data/ Dateien mit der Endung -extra.csv. Die erste Spalte ist das Intervallende in UTC-Sekunden. Es folgen sechs Temperaturen und je DHT22 Temperatur, relative Feuchte, Taupunkt und absolute Feuchte. Einheiten sind °C, %, °C und g/m³. Leer bedeutet fehlender Messwert. Die Zuordnung erfolgt nach Kanal, historische Umbenennungen werden nicht archiviert.
- Unter Einstellungen lassen sich Übersicht und Statistik unabhängig auswählen und die Kacheln verschieben. Namen stehen in der Sensorverwaltung und den DHT-Einstellungen. Die Anzeige beeinflusst die Aufzeichnung nicht. Zusatzdiagramme werden auf Anforderung aus den CSV-Dateien geladen. Lange Zeiträume können entsprechend dauern.
- Zeitgrenzen sind lokale Viertelstunden in Europe/Berlin. Standard ist 00:00 bis 00:00 am Folgetag. Ein ausdrücklich gewähltes 00:00 bezeichnet den Anfang des Datums. Nicht existierende Uhrzeiten im Frühjahr sind ungültig. Bei doppelten Ortszeiten im Herbst entscheidet die Systembibliothek. Diagramm und Tagesbericht enthalten Intervalle mit Ende nach dem Start und bis einschließlich Ende. Die gespeicherten Intervalle bestimmen die Auflösung. Der Teilbericht ersetzt keinen Tagescache. Zusatzwerte im Bericht sind arithmetische Mittel der gespeicherten Intervallmittel.

## Netzwerk und Home Assistant

Der AP bleibt auch im Clientbetrieb aktiv. Das eigene WLAN ist kein Internet-Fernzugang. Für Fernzugriff VPN im Heimnetz einrichten. Für den Web-Upload gilt die separate OTA-Anleitung.

MQTT unter Einstellungen mit lokalem Broker, individuellen Zugangsdaten und eigenem Basistopic pro Gerät einrichten. Home Assistant mit demselben Broker verbinden und Discovery aktivieren. Der Logger sendet die bisherige Nachricht unter Basistopic/status sowie Discovery unter homeassistant und Zustandsdaten unter Basistopic/tl_<Geräte-ID>/state. Verfügbarkeit wird über availability mit Last Will gemeldet. Die Messaufgabe läuft ohne Broker weiter.

Nur bei gesonderter Freigabe sind Messintervall (2–30 Sekunden), Zieltemperatur (0–50 °C) und Speicherintervall (1, 5, 10, 15, 30 oder 60 Minuten) beschreibbar. Die Befehle lauten set/measure, set/target und set/interval unterhalb des Gerätepfads. Keine retained Befehle verwenden. Schreibrechte am Broker auf Home Assistant begrenzen. MQTT ist hier unverschlüsselt. WLAN-Passwörter und Updates sind über diese Befehle nicht änderbar.

## Prüfstand

PlatformIO espressif32 6.10.0, Arduino-ESP32 2.0.17, Profil s3_cam. Für den Paketbuild lagen die Bibliotheken in den in platformio.ini angegebenen Versionen lokal vor. Die ausführbaren Tests prüfen Konfiguration, Sensoren, Uhr, thermische Berechnungen, Speicherlogik, Oberfläche mit simulierten Daten, OTA-Callbacks mit Flash-Attrappe und Binärdateien. Ein erfolgreicher Upload auf ein echtes Board, Bootloader-Rücksprung, AP+STA, DHT22, SD und Home Assistant müssen noch gemeinsam geprüft werden.
