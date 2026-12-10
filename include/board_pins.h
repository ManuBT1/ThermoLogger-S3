#pragma once
// Camera must remain disconnected: sensor pins share its connector.
constexpr int PIN_WATER=4, PIN_AIR=5, PIN_SDA=6, PIN_SCL=7;
// ESPS3 RE:1.0, discrete ESP32-S3 + 3D antenna. See docs/BOARD_RESEARCH.md.
constexpr int PIN_SD_CLK=42, PIN_SD_CMD=39, PIN_SD_D0=41;
constexpr int PIN_RGB=33; // SK6812-EC20: RGB 24 bit, GRB, 800 kbit/s
#if defined(SD_SWAP)
#define DEFAULT_SD_PROFILE "legacy_swapped"
#define DEFAULT_RGB_PIN 48
#elif defined(BOARD_LEGACY)
#define DEFAULT_SD_PROFILE "legacy"
#define DEFAULT_RGB_PIN 48
#else
#define DEFAULT_SD_PROFILE "auto"
#define DEFAULT_RGB_PIN 33
#endif
