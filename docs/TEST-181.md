# ThermoLogger S3 1.8.1 · Laborstand

Die separat bereitgestellte Offline-Vorschau enthält ausschließlich Testdaten. Die Demo-Zugangsdaten gelten niemals für das Gerät.

## Prüfung an der Mühle

1. Vor dem Auslesen laufende Aufzeichnungen berücksichtigen. USB kann einen Neustart auslösen. Windows mit esptool 5 und passendem COM-Port verwenden. `python -m esptool --port COM4 flash-id` liest die physische Flashgröße. Bei esptool 4 lautet der Unterbefehl `flash_id`.
2. Installierte Version, Bootloader, Partitionen und SD prüfen. Flash und SD getrennt sichern. Die vorherige App muss vor der ersten Umstellung tatsächlich funktionieren. Das Programm kann die Vorgeschichte einer alten Firmware nicht verifizieren.
3. Im Geräte-WLAN den Anmeldehinweis prüfen. Ersatzweise http://192.168.4.1/anmelden bei Standard-IP. Im Hausnetz http://thermologger.local/ oder angezeigte IP nutzen. Für thermo.logger die reservierte IPv4-Adresse im lokalen DNS hinterlegen. mDNS benötigt Multicast und einen unterstützenden Client.
4. Ein OTA-Kandidat muss den Starttest innerhalb von zwei Minuten bestehen. Während der Prüfung führt ein Reset einschließlich Stromausfall zum Bootloader-Rollback, sofern ein gültiger Vorgänger existiert. Nach 24 Stunden durchgehend erfolgreicher Prüfungen wird das Image bestätigt. 25 Stunden sind das Zeitlimit. Ein zweites Update bleibt bis zur Bestätigung gesperrt. Der lokale HTTP-Test erfasst keine Störungen des Routers, DNS oder des Browsers.
5. Auf einem Testgerät HTTP-Ausfall, fehlende SD, Stromausfall, Wiederanlauf, Langzeitexport und Zugang nach 24 Stunden prüfen. Erst danach produktiv verwenden.

## Separate Rettungs-App

Das Produktionslayout bleibt unverändert. rescue8.csv ist nur ein Laborentwurf für 8 MiB, ersetzt den Dateisystembereich und darf nicht auf ein belegtes Gerät geschrieben werden. Beide OTA-Adressen bleiben gleich. rescue_lab separat bauen. Kein gewöhnliches OTA installiert die Factory-App. Keine USB-Migration freigegeben.

Nach drei fehlgeschlagenen lokalen HTTP-Proben folgt ein Neustart. Nach drei solchen Folgen ohne fünf Minuten Erholung wird bei passender Partition die Rettungs-App angefordert. Ältere Firmware nach einem Rollback kennt diesen Zähler eventuell nicht. Die Rettungs-App startet ein eigenes WLAN. Das zufällige Passwort ist über den lokalen seriellen Befehl KEY abrufbar. Die Rettung überschreibt nur OTA 0 nach Anmeldung und SHA-256-Prüfung. SD bleibt ungemountet. Vorher sichern. Keine kryptografische Herausgeberprüfung. 
