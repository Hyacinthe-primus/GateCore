#include "StatusLed.h"

namespace {
void writeRgb(uint8_t r, uint8_t g, uint8_t b) {
  rgbLedWrite(RGB_LED_PIN, r, g, b);
}
}

void StatusLed::begin() {
  off();
}

void StatusLed::setSolid_(uint8_t r, uint8_t g, uint8_t b) {
  r_ = r;
  g_ = g;
  b_ = b;
  blinking_ = false;
  on_ = true;
  writeRgb(r_, g_, b_);
}

void StatusLed::setBlink_(uint8_t r, uint8_t g, uint8_t b, uint16_t periodMs) {
  r_ = r;
  g_ = g;
  b_ = b;
  periodMs_ = periodMs;
  blinking_ = true;
  on_ = true;
  lastToggleMs_ = millis();
  writeRgb(r_, g_, b_);
}

void StatusLed::update() {
  if (!blinking_ || periodMs_ == 0) return;

  uint32_t now = millis();
  if (now - lastToggleMs_ < periodMs_) return;

  lastToggleMs_ = now;
  on_ = !on_;
  if (on_) {
    writeRgb(r_, g_, b_);
  } else {
    writeRgb(0, 0, 0);
  }
}

void StatusLed::showBoot() {
  setBlink_(0, 0, 70, 600);
}

void StatusLed::showIdle() {
  setSolid_(18, 8, 36);
}

void StatusLed::showGranted() {
  setSolid_(0, 80, 0);
}

void StatusLed::showDenied() {
  setSolid_(90, 0, 0);
}

void StatusLed::showBusy() {
  setBlink_(80, 35, 0, 450);
}

void StatusLed::showScan() {
  setBlink_(0, 60, 60, 700);
}

void StatusLed::showRenewal() {
  setBlink_(70, 0, 70, 700);
}

void StatusLed::showLockout() {
  setBlink_(100, 0, 0, 250);
}

void StatusLed::showMaintenance() {
  setBlink_(90, 45, 0, 1200);
}

void StatusLed::showAttention() {
  setBlink_(90, 45, 0, 700);
}

void StatusLed::showWifiConnecting() {
  setBlink_(0, 0, 90, 400);
}

void StatusLed::showWifiResult(bool connected) {
  if (connected) {
    setSolid_(0, 80, 0);
  } else {
    setSolid_(90, 0, 0);
  }
}

void StatusLed::off() {
  r_ = g_ = b_ = 0;
  blinking_ = false;
  on_ = false;
  writeRgb(0, 0, 0);
}
