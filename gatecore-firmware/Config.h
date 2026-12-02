#pragma once
/*
 * Config.h
 * Hardware pin map and system constants.
 *
 * Board tested: ESP32-S3 (QFN56, rev v0.2), 8MB Octal PSRAM, 40MHz XTAL.
 * Some S3 dev boards route PSRAM over GPIO 33-37/26-32; check Tools > PSRAM
 * before assuming the pins below are free on a different module.
 */

#include <Arduino.h>

// PN532 on its own SPI bus. The display and touch panel use SPI3 below.
#define PN532_SCK   4
#define PN532_MISO  5
#define PN532_MOSI  15
#define PN532_SS    16

// ST7789 320x240 landscape + XPT2046 touch panel.
#define TFT_SCK     12
#define TFT_MOSI    11
#define TFT_MISO    13
#define TFT_CS      10
#define TFT_DC      9
#define TFT_RST     8
#define TFT_BL      7
#define TOUCH_CS    14
#define TOUCH_IRQ   -1
#define TFT_ROTATION 1

#define TFT_W       320
#define TFT_H       240

// Filesystem
// USERS_DB_PATH: binary DB (see DatabaseManager.h). Legacy JSON is
// auto-migrated on first boot, kept as .bak for recovery.
#define USERS_DB_PATH             "/users.bin"
#define USERS_DB_LEGACY_JSON_PATH "/users.json"
#define USERS_DB_TMP_PATH         "/users.tmp"

// Timing (all non-blocking, millis()-based)
#define BOOT_SCREEN_MIN_MS     2500
#define BOOT_READY_HOLD_MS      800
#define RESULT_DISPLAY_MS      2000
#define UID_DISPLAY_MS         2000
#define CARD_COOLDOWN_MS       2500
#define RFID_POLL_TIMEOUT_MS   50
#define SERIAL_BAUD            2000000

// Validation
#define MAX_NAME_LEN   48
#define MAX_USERS      70000   // PSRAM-backed; SRAM-only limit was ~2000
#define MIN_UID_HEX_LEN 8      // 4 bytes minimum (MIFARE Classic UID)
#define MAX_UID_HEX_LEN 20     // 10 bytes maximum (triple-size UID)
#define REGISTERED_DATE_LEN 10 // strlen("YYYY-MM-DD")

// Wi-Fi / NTP -- credentials provisioned at runtime via 'configure_wifi'.
#define WIFI_CONNECT_TIMEOUT_MS   10000
#define NTP_SERVER_1              "pool.ntp.org"
#define NTP_SERVER_2              "time.nist.gov"
// Timezone: first-boot defaults, overridden by 'configure_timezone' (NVS).
// Device timezone must match the CLI machine's timezone.
#define NTP_GMT_OFFSET_SEC        0   // UTC+0
#define NTP_DAYLIGHT_OFFSET_SEC   0
#define NTP_SYNC_TIMEOUT_MS       8000    // how long to wait for time() to become sane
#define NTP_RESYNC_INTERVAL_MS    (6UL * 60UL * 60UL * 1000UL)  // re-sync every 6h to correct drift

// Buzzer (passive, driven via ledc/tone -- never a delay()-blocking tone)
#define BUZZER_PIN   6

// Onboard ESP32-S3 RGB LED. The generic esp32s3 variant uses GPIO 48 and
// defines RGB_BUILTIN; override RGB_LED_PIN for a board with a different LED.
#ifndef RGB_BUILTIN
#define RGB_BUILTIN 48
#endif
#define RGB_LED_PIN RGB_BUILTIN

// Anti-brute-force: consecutive denied badges → lockout.
// Serial/CLI still works during lockout.
#define MAX_CONSECUTIVE_DENIALS   5
#define LOCKOUT_DURATION_MS       (30UL * 1000UL)   // 30s

// Import mode pauses the RFID reader. If the host vanishes mid-import
// (cable pulled, CLI killed), revert to the flash copy after this much
// serial silence instead of staying offline until reboot.
#define IMPORT_IDLE_TIMEOUT_MS    (120UL * 1000UL)  // 2 min
