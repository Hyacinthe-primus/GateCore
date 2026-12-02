#pragma once
/*
 * StatusLed.h
 * Onboard ESP32-S3 RGB LED feedback. Non-blocking, like the buzzer.
 */

#include <Arduino.h>
#include "Config.h"

class StatusLed {
public:
  void begin();
  void update();

  void showBoot();
  void showIdle();
  void showGranted();
  void showDenied();
  void showBusy();
  void showScan();
  void showRenewal();
  void showLockout();
  void showMaintenance();
  void showAttention();
  void showWifiConnecting();
  void showWifiResult(bool connected);
  void off();

private:
  void setSolid_(uint8_t r, uint8_t g, uint8_t b);
  void setBlink_(uint8_t r, uint8_t g, uint8_t b, uint16_t periodMs);

  uint8_t r_ = 0;
  uint8_t g_ = 0;
  uint8_t b_ = 0;
  uint16_t periodMs_ = 0;
  uint32_t lastToggleMs_ = 0;
  bool blinking_ = false;
  bool on_ = false;
};
