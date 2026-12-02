#pragma once
/*
 * RFIDManager.h
 * Wraps Adafruit_PN532 over hardware SPI.
 * The short poll timeout (RFID_POLL_TIMEOUT_MS) lets update() poll every
 * loop() iteration without stalling the serial/display state machine.
 */

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_PN532.h>
#include "Config.h"

class RFIDManager {
public:
  bool begin();

  // Non-blocking-ish: returns true if a NEW card (different from the one
  // currently under cooldown) was detected within RFID_POLL_TIMEOUT_MS.
  // uidOut is the normalized (uppercase hex, no separators) UID string.
  bool poll(String& uidOut);

  // Ignore detections for a short grace period after maintenance resumes,
  // so a card left on the reader is not treated as a fresh presentation.
  void holdOff(uint32_t durationMs);

  // After maintenance, ignore any card until the reader has seen one poll
  // with no card present. A badge left on the antenna cannot authenticate.
  void requireCardRemoval();

  bool isReady() const { return ready_; }

private:
  Adafruit_PN532 nfc_{PN532_SS, &SPI};
  bool ready_ = false;

  String lastUid_;
  uint32_t lastDetectMs_ = 0;
  bool holdActive_ = false;
  uint32_t holdUntilMs_ = 0;
  bool requireClearBeforeNextUid_ = false;

  static String uidBytesToHex_(const uint8_t* uid, uint8_t len);
};
