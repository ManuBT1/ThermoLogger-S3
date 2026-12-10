# Boardprüfung: ESPS3 RE:1.0

Stand: 9. Dezember 2026. Geprüft wurde die in den Primärquellen abgebildete Platine mit diskretem ESP32-S3, 3D-Antenne, zwei USB-C-Buchsen, Mikrofon und Aufdruck `ESPS3 RE:1.0`. Das ist eine andere Platine als ein ESP32-S3-WROOM-DevKit mit RGB an IO48. Die konkrete Platine des Anwenders konnte hier weder angesehen noch elektrisch vermessen werden. Die Software erkennt eine funktionierende Schnittstelle, keine elektronische Boardrevision.

## SDMMC und SPI

Der zum ursprünglichen Boardbericht veröffentlichte Schaltplan, Blatt P1, CARD601, zeigt:

| Kartenkontakt | ESP32-S3 GPIO | Verwendung |
|---|---:|---|
| 3 CMD / DI | 39 | SDMMC CMD / SPI MOSI |
| 5 CLK / SCLK | 42 | Takt |
| 7 DAT0 / DO | 41 | SDMMC D0 / SPI MISO |
| 2 DAT3 / CS | 38 | SPI Chip Select |
| 8 DAT1 | 40 | Für 1-Bit und SPI unbenutzt |
| 1 DAT2 | 37 | Für 1-Bit und SPI unbenutzt; auch Mikrofon-SD |

Die V1.0.2 verwendet SDMMC mit **1 Bit**. Das vermeidet die gemeinsame Mikrofonleitung IO37. Für den internen Slot ist außerdem SPI mit **SCK42, MOSI39, MISO41, CS38** implementiert. Ein automatisches Erraten beliebiger CS-Pins findet nicht statt.

Automatik: ESPS3-SDMMC 10/1 MHz, anderes Layout 39/38/40 bei 10/1 MHz, altes Tauschprofil 39/40/38 bei 10/1 MHz, danach ESPS3-SPI bei 4/1 MHz. Bei gewähltem maximalem Takt 4 oder 1 MHz wird die Liste entsprechend reduziert. Ein fest gewähltes SDMMC-Profil verhindert fremde Pinversuche. `spi` verwendet ausschließlich die belegten ESPS3-Pins. `external_spi` verwendet die ausdrücklich konfigurierten vier Anschlüsse; Sensor-, USB-, Flash-/PSRAM- und RGB-Konflikte werden durch eine enge Pinliste vermieden.

Der SPI-Modus einer SD-Karte bleibt unter Umständen bis zur nächsten Unterbrechung ihrer Versorgung aktiv. `end()`/Neustart ersetzt keinen Stromzyklus. Nach SPI kann ein erzwungener SDMMC-Betrieb deshalb fehlschlagen, während SPI weiterhin funktioniert. Automatik kann wieder zu SPI zurückfallen. Bei der Abnahme beide Modi jeweils aus vollständig ausgeschaltetem Zustand prüfen.

**Nachweise:** [Originalbericht mit beigefügtem Schaltplan](https://github.com/s60sc/ESP32-CAM_MJPEG2SD/issues/379#issuecomment-1989909960), [Schaltplan, Blatt P1](https://github.com/s60sc/ESP32-CAM_MJPEG2SD/files/14566554/SCH_ESP32-S3-Schematic.Diagram.pdf), [Korrektur von D0=4 auf D0=41 durch Boardbesitzer](https://github.com/s60sc/ESP32-CAM_MJPEG2SD/issues/418), [aktuelle Pin-Definition für CAMERA_MODEL_NEW_ESPS3_RE1_0](https://github.com/s60sc/ESP32-CAM_MJPEG2SD/blob/master/src/camera_pins.h), [ESP3D-UICPAL-Dokumentation](https://esp3d.io/esp3d/version-3x/hardware/esp_boards/esp32-s3/uicpal/).

## RGB-LED: Pin, Typ und Datenformat

Schaltplan Blatt P1, LED3: **SK6812-EC20**, DIN an **GPIO33**, Versorgung +5 V; DOUT ist unbenutzt. Die zweite, grüne Signal-LED LED1 an GPIO34 ist eine andere LED und kein RGB-Ersatz. Der alte Wert GPIO48 passt nicht zu diesem Layout.

Die LED ist ein **RGB-Pixel mit 24 Bit**, kein SK6812-RGBW-Pixel. V1.0.2 sendet standardmäßig **GRB mit 800 kbit/s** über Adafruit NeoPixel. Ein WS2812-RGB-kompatibles Profil und umschaltbares RGB/GRB sind für Varianten verfügbar; Typ und Pin lassen sich nicht durch Rücklesen automatisch bestimmen. Helligkeit standardmäßig 32 von 255; einstellbar 1 bis 128. Der Farbtest bestätigt nur das Senden, nicht das tatsächliche Leuchten.

**Nachweise:** [Originalschaltplan LED3 und IO33](https://github.com/s60sc/ESP32-CAM_MJPEG2SD/files/14566554/SCH_ESP32-S3-Schematic.Diagram.pdf), [zugehörige Board-Spezifikation: SK6812-EC20](https://github.com/s60sc/ESP32-CAM_MJPEG2SD/files/14566576/ESP32-S3.MINI_specification.pdf), [Projektdefinition mit SK6812 an IO33](https://github.com/s60sc/ESP32-CAM_MJPEG2SD/blob/master/src/camera_pins.h), [Herstellerdatenblatt SK6812-EC20, 24-Bit-GRB](https://www.normandled.com/upload/202003/SK6812-EC20%20LED%20Datasheet.pdf).

## Bewertung der Quellen aus V1.0.1

- Das [nulllaborg-Board](https://github.com/nulllaborg/esp32s3-cam) besitzt einen WROOM-ähnlichen anderen Aufbau, Batterieanschluss und Blitzlicht. Seine Belegung 39/38/40 ist kein Nachweis für ESPS3 RE:1.0. Sie bleibt als ausdrücklich benanntes anderes Profil erhalten.
- Die [GOOUUU-Dokumentation](https://github.com/bbhpy/docs/blob/main/GOOUUU_ESP32-S3-CAM.md) beschreibt eine andere WROOM-Platine mit RGB an 48. Das erklärt die alte Annahme, bestätigt aber nicht die hier relevante Revision. Das CMD/D0-Tauschprofil bleibt nur aus Kompatibilitätsgründen und ausdrücklich als unbestätigt erhalten.
- Manuals.plus wurde nicht als technischer Nachweis verwendet. Die passende Abbildung wurde gegen den ursprünglichen Schaltplan, den Boardbericht und die gepflegte Pin-Definition abgeglichen.
- Der Schaltplan enthält auch eine 4-MB-Flash-Teilenummer, während das Produktblatt 16 MB nennt. Eine universelle Flashgröße lässt sich daraus nicht ableiten. Das Projekt behält das bestehende **8-MB-Partitionslayout** und benötigt tatsächlich mindestens 8 MB Flash. Der Buildname `esp32-s3-devkitc-1` ist das Software-Buildziel, keine Behauptung über die physische Platine. PSRAM wird nicht benötigt oder aktiviert.

## Grenzen der Verifikation

Kein Schaltplan beweist, dass jede unter gleichem Aufdruck verkaufte Charge identisch bestückt ist. Pinbelegung und LED-Typ sind für das dokumentierte ESPS3-Layout belastbar belegt; die Übereinstimmung mit der vorhandenen Hardware und das elektrische Verhalten bleiben Gegenstand der Hardwareabnahme. SD-Mountfehler erlauben ohne separaten Kartendetektor keine sichere Unterscheidung zwischen fehlender Karte, falschem Profil, Versorgung, Kontaktfehler und defektem Dateisystem. V1.0.2 meldet diese Unsicherheit ausdrücklich.
