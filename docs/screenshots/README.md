# Bedienaufnahmen und PDF-Dokumentation

Die [Projektdokumentation als PDF](../ThermoLogger-S3_Projektdokumentation_mit_Screenshots.pdf) enthält neun Screenshots und den grafischen Anschlussplan. Dokumentation v2 vom 10.12.2026 für Firmware v1.0.3, Quellstand `d8439b5eb21d98beaec287c4e6f20816778de783`.

Die Screenshots stammen aus der unveränderten HTML/CSS/JavaScript-Weboberfläche in `include/web_ui.h`. Die API-Antworten werden ausschließlich in der lokalen Dokumentationsvorschau simuliert. Temperaturen, Sensoradressen, CSV-Dateiliste und SD-/RTC-Zustände sind Beispieldaten. Es wurde kein ESP32 angesprochen. Die Aufnahmen sind kein Hardware-Funktionsnachweis.

| Ansicht | Screenshot |
| --- | --- |
| Übersicht und Temperaturverlauf | [01-dashboard.png](01-dashboard.png) |
| Erkannte Fühler und Anschlüsse | [02-sensors-found.png](02-sensors-found.png) |
| Zusatzsensor aktivieren und benennen | [03-extra-sensor.png](03-extra-sensor.png) |
| SD-Diagnose und Schreib-/Lesetest | [04-sd.png](04-sd.png) |
| RGB-LED und Farbtest | [05-led.png](05-led.png) |
| DS3231-RTC-Diagnose | [06-rtc.png](06-rtc.png) |
| SD- und LED-Einstellungen | [07-settings.png](07-settings.png) |
| Tagesdateien und Excel-Export | [08-files.png](08-files.png) |
| Analyse während der Lernphase | [09-analysis.png](09-analysis.png) |

![Übersicht mit simulierten Beispieldaten](01-dashboard.png)

## Vorschau ohne Gerät

Die Datei [screenshot-demo.html](../screenshot-demo.html) herunterladen und lokal im Browser öffnen. Die Vorschau arbeitet ohne Netzwerkzugriff mit simulierten API-Antworten. Sie dient nur zur Illustration der dokumentierten Ansichten und ist kein vollständiger Gerätesimulator. Speichern und Diagnosetests betreffen ausschließlich den flüchtigen Zustand dieser Vorschau. Exporte, Tagesberichte und andere nicht nachgebildete Endpunkte sind kein Bestandteil der Vorschau.

## Screenshots neu aufnehmen

Im Repository-Stamm mit Node.js und npm:

```sh
npm install --prefix tools/documentation
npm exec --prefix tools/documentation -- playwright install chromium
node tools/documentation/capture.cjs
```

Alternativ einen bereits installierten Google Chrome verwenden. In PowerShell:

```powershell
$env:THERMOLOGGER_BROWSER_CHANNEL = 'chrome'
node tools/documentation/capture.cjs
```

Die Aufnahme läuft in einem separaten, unsichtbaren Browser. Das Skript liest die bestehende Browser-Testfixture, übernimmt deren Sensor-/Hardware-Simulation und ergänzt feste Beispieldaten. Es schreibt die neun PNGs, die Vorschau und `capture-result.json`. Die Produkt-Weboberfläche und die Firmware werden dabei nicht geändert. `capture-result.json` enthält Browserfehler und den dokumentierten Quellstand.

## Prüfung dieser Fassung

- Alle neun Browseraufnahmen erstellt; keine JavaScript-Laufzeitfehler gemeldet.
- PDF mit neun Seiten und zehn eingebetteten Bildern geprüft.
- Alle PDF-Seiten gerendert und auf Überlagerungen, abgeschnittene Inhalte und Lesbarkeit kontrolliert.
- Quellcode, Anschlussplan und Firmwareversion 1.0.3 abgeglichen. Die Firmware wurde durch die Dokumentation nicht geändert.
