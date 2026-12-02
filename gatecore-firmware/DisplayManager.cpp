#include "DisplayManager.h"

void DisplayManager::begin() {
  tft_.init();
  tft_.setRotation(TFT_ROTATION);
  tft_.setBrightness(220);

  cBg_ = tft_.color565(8, 17, 25);
  cPanel_ = tft_.color565(14, 29, 40);
  cPanel2_ = tft_.color565(20, 42, 54);
  cLine_ = tft_.color565(30, 59, 73);
  cText_ = tft_.color565(230, 244, 244);
  cSubtext_ = tft_.color565(139, 167, 179);
  cAccent_ = tft_.color565(45, 212, 191);
  cAccentDim_ = tft_.color565(17, 122, 120);
  cGood_ = tft_.color565(61, 220, 151);
  cBad_ = tft_.color565(255, 93, 115);
  cWarning_ = tft_.color565(255, 180, 84);
}

uint16_t DisplayManager::toneColor_(Tone tone) const {
  switch (tone) {
    case Tone::Good: return cGood_;
    case Tone::Warning: return cWarning_;
    case Tone::Error: return cBad_;
    default: return cAccent_;
  }
}

String DisplayManager::asciiSafe_(const String& in) {
  String out;
  out.reserve(in.length());

  for (size_t i = 0; i < in.length(); i++) {
    uint8_t c = in[i];
    if (c == 0xC3 && i + 1 < in.length()) {
      uint8_t c2 = in[i + 1];
      char repl = 0;
      switch (c2) {
        case 0xA0: case 0xA1: case 0xA2: case 0xA4: repl = 'a'; break;
        case 0x80: case 0x81: case 0x82: case 0x84: repl = 'A'; break;
        case 0xA7: repl = 'c'; break;
        case 0x87: repl = 'C'; break;
        case 0xA8: case 0xA9: case 0xAA: case 0xAB: repl = 'e'; break;
        case 0x88: case 0x89: case 0x8A: case 0x8B: repl = 'E'; break;
        case 0xAE: case 0xAF: repl = 'i'; break;
        case 0x8E: case 0x8F: repl = 'I'; break;
        case 0xB4: case 0xB6: repl = 'o'; break;
        case 0x94: case 0x96: repl = 'O'; break;
        case 0xB9: case 0xBA: case 0xBB: case 0xBC: repl = 'u'; break;
        case 0x99: case 0x9A: case 0x9B: case 0x9C: repl = 'U'; break;
        default: break;
      }
      if (repl) {
        out += repl;
        i++;
        continue;
      }
    }
    out += (char)c;
  }
  return out;
}

String DisplayManager::fitText_(const String& text, int maxWidth) {
  if (tft_.textWidth(text.c_str()) <= maxWidth) return text;

  String shortened = text;
  while (shortened.length() > 0 &&
         tft_.textWidth((shortened + "...").c_str()) > maxWidth) {
    shortened.remove(shortened.length() - 1);
  }
  return shortened + "...";
}

String DisplayManager::uptimeText_(uint32_t seconds) const {
  uint32_t days = seconds / 86400UL;
  seconds %= 86400UL;
  uint32_t hours = seconds / 3600UL;
  seconds %= 3600UL;
  uint32_t minutes = seconds / 60UL;
  seconds %= 60UL;

  char buf[24];
  if (days > 0) {
    snprintf(buf, sizeof(buf), "%lud %02lu:%02lu:%02lu",
             (unsigned long)days, (unsigned long)hours,
             (unsigned long)minutes, (unsigned long)seconds);
  } else {
    snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu",
             (unsigned long)hours, (unsigned long)minutes,
             (unsigned long)seconds);
  }
  return String(buf);
}

void DisplayManager::drawTopRule_(uint16_t color) {
  tft_.fillRect(0, 0, TFT_W, 3, color);
}

void DisplayManager::drawBrand_() {
  tft_.setFont(&fonts::Font4);
  tft_.setTextDatum(top_left);
  tft_.setTextColor(cAccent_, cBg_);
  tft_.drawString("GATECORE", 12, 6);

  tft_.setFont(&fonts::Font0);
  tft_.setTextColor(cSubtext_, cBg_);
  tft_.drawString("ACCESS TERMINAL", 12, 30);
}

void DisplayManager::drawCentered_(const String& text, int y,
                                   const lgfx::IFont* font, uint16_t color,
                                   int maxWidth) {
  tft_.setFont(font);
  tft_.setTextDatum(middle_center);
  tft_.setTextColor(color, cBg_);
  String shown = fitText_(asciiSafe_(text), maxWidth);
  tft_.drawString(shown.c_str(), TFT_W / 2, y);
}

void DisplayManager::drawLeft_(const String& text, int x, int y,
                               const lgfx::IFont* font, uint16_t color,
                               int maxWidth) {
  tft_.setFont(font);
  tft_.setTextDatum(top_left);
  tft_.setTextColor(color, cBg_);
  String shown = fitText_(asciiSafe_(text), maxWidth);
  tft_.drawString(shown.c_str(), x, y);
}

void DisplayManager::drawButton_(int x, int y, int w, int h,
                                 const String& label, Tone tone, bool filled) {
  uint16_t color = toneColor_(tone);
  if (filled) {
    tft_.fillRoundRect(x, y, w, h, 5, color);
    tft_.setTextColor(cBg_, color);
  } else {
    tft_.fillRoundRect(x, y, w, h, 5, cPanel_);
    tft_.drawRoundRect(x, y, w, h, 5, color);
    tft_.setTextColor(color, cPanel_);
  }

  tft_.setFont(&fonts::Font0);
  tft_.setTextDatum(middle_center);
  tft_.drawString(label.c_str(), x + w / 2, y + h / 2 + 1);
}

void DisplayManager::drawStatusChip_(int x, int y, int w, const String& label,
                                     const String& value, Tone tone) {
  uint16_t color = toneColor_(tone);
  tft_.fillRoundRect(x, y, w, 28, 4, cPanel_);
  tft_.drawRoundRect(x, y, w, 28, 4, cLine_);
  tft_.fillCircle(x + 9, y + 14, 3, color);

  tft_.setFont(&fonts::Font0);
  tft_.setTextDatum(top_left);
  tft_.setTextColor(cSubtext_, cPanel_);
  tft_.drawString(label.c_str(), x + 17, y + 5);

  tft_.setTextColor(color, cPanel_);
  String shown = fitText_(asciiSafe_(value), w - 22);
  tft_.drawString(shown.c_str(), x + 17, y + 15);
}

void DisplayManager::drawCardGlyph_(int x, int y) {
  tft_.drawRoundRect(x, y, 58, 40, 6, cAccent_);
  tft_.drawCircle(x + 16, y + 20, 7, cAccent_);
  tft_.drawFastHLine(x + 31, y + 14, 17, cAccent_);
  tft_.drawFastHLine(x + 31, y + 22, 17, cAccent_);
}

void DisplayManager::drawBootDiagnostics_() {
  static const char* labels[] = {"STORAGE", "PN532", "NET", "SERIAL"};
  for (uint8_t i = 0; i < static_cast<uint8_t>(BootItem::Count); ++i) {
    int x = 16 + i * 76;
    uint16_t color = toneColor_(bootTone_[i]);
    tft_.fillCircle(x + 3, 218, 3, color);
    tft_.setFont(&fonts::Font0);
    tft_.setTextDatum(top_left);
    tft_.setTextColor(cSubtext_, cBg_);
    tft_.drawString(labels[i], x + 10, 212);
  }
}

void DisplayManager::showBoot() {
  tft_.fillScreen(cBg_);
  drawTopRule_(cAccent_);
  drawBrand_();
  drawCardGlyph_(20, 48);

  for (uint8_t i = 0; i < static_cast<uint8_t>(BootItem::Count); ++i) {
    bootTone_[i] = Tone::Neutral;
  }
  showBootStage(0, "Booting...", Tone::Neutral);
}

void DisplayManager::setBootStatus(BootItem item, Tone tone) {
  bootTone_[static_cast<uint8_t>(item)] = tone;
}

void DisplayManager::showBootStage(uint8_t progress, const String& status,
                                   Tone tone) {
  if (progress > 100) progress = 100;

  tft_.fillRect(0, 88, TFT_W, 152, cBg_);

  const int barX = 24;
  const int barY = 100;
  const int barW = TFT_W - 48;
  const int barH = 8;
  tft_.fillRoundRect(barX, barY, barW, barH, 4, cPanel_);
  int fillW = (barW - 4) * progress / 100;
  if (fillW > 0) {
    tft_.fillRoundRect(barX + 2, barY + 2, fillW, barH - 4, 2, cAccent_);
  }

  char pct[6];
  snprintf(pct, sizeof(pct), "%u%%", (unsigned)progress);
  tft_.setFont(&fonts::Font0);
  tft_.setTextDatum(top_right);
  tft_.setTextColor(cAccent_, cBg_);
  tft_.drawString(pct, TFT_W - 24, 112);

  drawCentered_(status, 138, &fonts::Font2, toneColor_(tone), TFT_W - 28);
  drawBootDiagnostics_();
}

void DisplayManager::showIdle(const HomeStatus& status) {
  home_ = status;
  screen_ = Screen::Home;

  tft_.fillScreen(cBg_);
  drawTopRule_(cAccent_);
  drawBrand_();

  bool ready = status.dbReady && status.readerReady;
  tft_.fillRoundRect(12, 52, 92, 26, 4, ready ? cGood_ : cBad_);
  tft_.setFont(&fonts::Font0);
  tft_.setTextDatum(middle_center);
  tft_.setTextColor(cBg_, ready ? cGood_ : cBad_);
  tft_.drawString(ready ? "READY" : "ATTENTION", 58, 66);

  drawLeft_("Waiting for card", 12, 91, &fonts::Font4, cText_, 220);
  drawLeft_("Present a badge", 12, 124, &fonts::Font2, cSubtext_);
  drawCardGlyph_(232, 84);

  drawStatusChip_(12, 154, 92, "PN532",
                  status.readerReady ? "READY" : "FAULT",
                  status.readerReady ? Tone::Good : Tone::Error);
  drawStatusChip_(110, 154, 92, "DATABASE",
                  status.dbReady ? String(status.users) + " USERS" : "OFFLINE",
                  status.dbReady ? Tone::Good : Tone::Error);
  drawStatusChip_(208, 154, 100, "NETWORK",
                  status.wifi ? (status.ntp ? "ONLINE" : "NTP PENDING")
                              : "OFFLINE",
                  status.wifi && status.ntp ? Tone::Good : Tone::Warning);

  drawButton_(70, 194, 180, 40, "SYSTEM INFO", Tone::Neutral);
}

void DisplayManager::showInfo(InfoPage page, const InfoData& info) {
  info_ = info;
  infoPage_ = page;
  screen_ = Screen::Info;
  tft_.fillScreen(cBg_);
  drawTopRule_(cAccent_);

  drawButton_(8, 6, 38, 28, "<", Tone::Neutral);
  drawLeft_("SYSTEM INFO", 54, 6, &fonts::Font4, cText_, 160);
  drawButton_(226, 6, 34, 28, ">", Tone::Neutral);
  drawButton_(270, 6, 42, 28, "REF", Tone::Neutral);
  tft_.drawFastHLine(8, 38, TFT_W - 16, cLine_);

  drawInfoPage_();
}

void DisplayManager::drawInfoPage_() {
  const char* pageName = "OVERVIEW";
  switch (infoPage_) {
    case InfoPage::Access: pageName = "ACCESS CONTROL"; break;
    case InfoPage::Network: pageName = "NETWORK"; break;
    case InfoPage::Hardware: pageName = "HARDWARE"; break;
    default: break;
  }
  drawLeft_(pageName, 12, 45, &fonts::Font2, cAccent_, TFT_W - 24);

  switch (infoPage_) {
    case InfoPage::Overview:
      drawInfoRow_("Firmware", info_.firmware, 68);
      drawInfoRow_("Protocol", info_.protocol, 90);
      drawInfoRow_("Build", info_.build, 112);
      drawInfoRow_("Board", info_.platform, 134);
      drawInfoRow_("Uptime", uptimeText_(info_.uptimeSec), 156);
      break;

    case InfoPage::Access:
      drawInfoRow_("Users", String(info_.users), 68,
                   info_.dbReady ? Tone::Good : Tone::Error);
      drawInfoRow_("Database", info_.dbReady ? "AVAILABLE" : "UNAVAILABLE", 90,
                   info_.dbReady ? Tone::Good : Tone::Error);
      drawInfoRow_("PN532", info_.readerReady ? "READY" : "FAULT", 112,
                   info_.readerReady ? Tone::Good : Tone::Error);
      drawInfoRow_("DB path", info_.dbPath, 134);
      drawInfoRow_("LittleFS used",
                   String(info_.fsUsed / 1024UL) + " / " +
                       String(info_.fsTotal / 1024UL) + " KiB",
                   156);
      break;

    case InfoPage::Network: {
      String wifiText = info_.wifi ? "CONNECTED" : "OFFLINE";
      String ipText = info_.wifi && info_.ip.length() ? info_.ip : "-";
      String rssiText = info_.wifi ? String(info_.rssi) + " dBm" : "-";
      String ntpText = info_.ntp
                           ? (info_.timeText.length() ? info_.timeText : "SYNCED")
                           : "NOT SYNCED";
      drawInfoRow_("Wi-Fi", wifiText, 68,
                   info_.wifi ? Tone::Good : Tone::Error);
      drawInfoRow_("SSID", info_.wifi && info_.ssid.length() ? info_.ssid : "-",
                   90);
      drawInfoRow_("IP", ipText, 112);
      drawInfoRow_("RSSI", rssiText, 134);
      drawInfoRow_("NTP", ntpText, 156,
                   info_.ntp ? Tone::Good : Tone::Warning);
      break;
    }

    case InfoPage::Hardware:
      drawInfoRow_("Free heap", String(info_.heapFree / 1024UL) + " KiB", 68);
      drawInfoRow_("Min heap", String(info_.heapMin / 1024UL) + " KiB", 90);
      drawInfoRow_("PSRAM free",
                   String(info_.psramFree / 1024UL) + " / " +
                       String(info_.psramTotal / 1024UL) + " KiB",
                   112);
      drawInfoRow_("LittleFS used",
                   String(info_.fsUsed / 1024UL) + " KiB", 134);
      drawInfoRow_("LittleFS total",
                   String(info_.fsTotal / 1024UL) + " KiB", 156);
      break;

    default:
      break;
  }

  // Persistent footer navigation. The middle four controls select a page.
  drawButton_(8, 194, 48, 40, "HOME", Tone::Neutral);
  drawButton_(62, 194, 50, 40, "SYS", Tone::Neutral,
              infoPage_ == InfoPage::Overview);
  drawButton_(116, 194, 50, 40, "ACC", Tone::Neutral,
              infoPage_ == InfoPage::Access);
  drawButton_(170, 194, 50, 40, "NET", Tone::Neutral,
              infoPage_ == InfoPage::Network);
  drawButton_(224, 194, 50, 40, "HW", Tone::Neutral,
              infoPage_ == InfoPage::Hardware);
  drawButton_(278, 194, 34, 40, "R", Tone::Neutral);
}

void DisplayManager::drawInfoRow_(const String& label, const String& value,
                                  int y, Tone tone) {
  tft_.setFont(&fonts::Font2);
  tft_.setTextDatum(top_left);
  tft_.setTextColor(cSubtext_, cBg_);
  tft_.drawString(label.c_str(), 14, y);

  tft_.setFont(&fonts::Font0);
  uint16_t color = tone == Tone::Neutral ? cText_ : toneColor_(tone);
  tft_.setTextColor(color, cBg_);
  String shown = fitText_(asciiSafe_(value), TFT_W - 132);
  tft_.drawString(shown.c_str(), 120, y + 5);
}

void DisplayManager::showResult_(const String& title, const String& detail,
                                 Tone tone) {
  tft_.fillScreen(cBg_);
  drawTopRule_(toneColor_(tone));
  drawBrand_();
  drawCentered_(title, 76, &fonts::Font4, toneColor_(tone), TFT_W - 28);
  drawCentered_(detail, 126, &fonts::Font2, cText_, TFT_W - 36);
  drawCentered_("TAP TO CONTINUE", 202, &fonts::Font0, cSubtext_);
}

void DisplayManager::showAccessGranted(const String& name) {
  screen_ = Screen::Result;
  showResult_("ACCESS GRANTED", name, Tone::Good);
}

void DisplayManager::showAccessDenied(const String& reason) {
  screen_ = Screen::Result;
  showResult_("ACCESS DENIED", reason, Tone::Error);
}

void DisplayManager::showUid(const String& uid) {
  screen_ = Screen::Uid;
  tft_.fillScreen(cBg_);
  drawTopRule_(cAccent_);
  drawBrand_();
  drawCentered_("CARD UID", 76, &fonts::Font4, cAccent_, TFT_W - 28);
  drawCentered_(uid, 128, &fonts::Font4, cText_, TFT_W - 28);
  drawCentered_("TAP TO CONTINUE", 202, &fonts::Font0, cSubtext_);
}

void DisplayManager::showOperation_(const String& title, const String& detail,
                                    Tone tone, const String& footer) {
  tft_.fillScreen(cBg_);
  drawTopRule_(toneColor_(tone));
  drawBrand_();
  drawCentered_(title, 76, &fonts::Font4, toneColor_(tone), TFT_W - 28);
  drawCentered_(detail, 126, &fonts::Font2, cText_, TFT_W - 36);
  if (footer.length() > 0) {
    drawCentered_(footer, 202, &fonts::Font0, cSubtext_);
  }
}

void DisplayManager::showDatabaseUpdating() {
  screen_ = Screen::Database;
  showOperation_("DATABASE", "UPDATING...", Tone::Warning);
}

void DisplayManager::showSavingDatabase() {
  screen_ = Screen::Database;
  showOperation_("DATABASE", "Saving...", Tone::Warning);
}

void DisplayManager::showLoadingDatabase() {
  screen_ = Screen::Database;
  showOperation_("DATABASE", "Loading...", Tone::Warning);
}

void DisplayManager::showScanMode() {
  screen_ = Screen::Scan;
  showOperation_("SCAN MODE", "Present card", Tone::Neutral,
                 "UID FORWARDED TO CLI");
}

void DisplayManager::showSerialConnected() {
  screen_ = Screen::Serial;
  showOperation_("SERIAL LINK", "Connected", Tone::Good);
}

void DisplayManager::showSerialDisconnected() {
  screen_ = Screen::Serial;
  showOperation_("SERIAL LINK", "Disconnected", Tone::Error);
}

void DisplayManager::showWifiConnecting() {
  screen_ = Screen::Wifi;
  showOperation_("NETWORK", "Connecting...", Tone::Warning);
}

void DisplayManager::showWifiResult(bool connected) {
  screen_ = Screen::Wifi;
  showOperation_("NETWORK", connected ? "Connected" : "Connection failed",
                 connected ? Tone::Good : Tone::Error);
}

void DisplayManager::showError(const String& message) {
  screen_ = Screen::Result;
  showResult_("ERROR", message, Tone::Error);
}

void DisplayManager::showRenewingTag() {
  screen_ = Screen::Renewal;
  showOperation_("RENEWAL MODE", "Present card", Tone::Warning,
                 "ADMIN BADGES SKIPPED");
}

void DisplayManager::showLockout(uint32_t secondsRemaining) {
  screen_ = Screen::Lockout;
  showOperation_("LOCKED", "Too many attempts", Tone::Error,
                 String(secondsRemaining) + " s remaining");
}

void DisplayManager::showMaintenance() {
  screen_ = Screen::Maintenance;
  tft_.fillScreen(cBg_);
  drawTopRule_(cWarning_);
  drawBrand_();

  drawCentered_("SYSTEM UNDER", 54, &fonts::Font4, cWarning_, TFT_W - 24);
  drawCentered_("MAINTENANCE", 86, &fonts::Font4, cWarning_, TFT_W - 24);
  tft_.drawFastHLine(70, 108, TFT_W - 140, cLine_);
  drawCentered_("The system is temporarily", 132, &fonts::Font2,
                cText_, TFT_W - 24);
  drawCentered_("unavailable.", 154, &fonts::Font2, cText_, TFT_W - 24);
  drawCentered_("The system will be back soon.", 184, &fonts::Font2,
                cSubtext_, TFT_W - 24);
  drawCentered_("RFID POLLING SUSPENDED", 214, &fonts::Font0,
                cWarning_, TFT_W - 24);
}

bool DisplayManager::readTouch_(int32_t& x, int32_t& y) {
  lgfx::v1::touch_point_t tp;
  uint_fast8_t count = tft_.getTouch(&tp, 1);
  bool down = count > 0 && tp.x >= 0 && tp.x < TFT_W && tp.y >= 0 && tp.y < TFT_H;
  uint32_t now = millis();

  if (!down) {
    rawDown_ = false;
    candidateValid_ = false;
    touchDown_ = false;
    return false;
  }

  if (!rawDown_) {
    rawDown_ = true;
    candidateValid_ = false;
  }

  if (touchDown_) return false;

  if (!candidateValid_ ||
      abs((int)tp.x - (int)candidateX_) > kTouchJitterPx ||
      abs((int)tp.y - (int)candidateY_) > kTouchJitterPx) {
    candidateValid_ = true;
    candidateX_ = tp.x;
    candidateY_ = tp.y;
    candidateSinceMs_ = now;
    return false;
  }

  if (now - candidateSinceMs_ < kTouchStableMs) return false;
  if (now - lastTouchMs_ < kTouchDebounceMs) return false;

  touchDown_ = true;
  lastTouchMs_ = now;
  x = tp.x;
  y = tp.y;
  return true;
}

bool DisplayManager::inRect_(int32_t x, int32_t y, int rx, int ry, int rw,
                             int rh) const {
  return x >= rx && x < rx + rw && y >= ry && y < ry + rh;
}

DisplayManager::Action DisplayManager::touchAction() {
  int32_t x = 0;
  int32_t y = 0;
  if (!readTouch_(x, y)) return Action::None;

  switch (screen_) {
    case Screen::Home:
      if (inRect_(x, y, 70, 194, 180, 40)) return Action::Info;
      break;

    case Screen::Info:
      if (inRect_(x, y, 8, 6, 38, 28)) return Action::Previous;
      if (inRect_(x, y, 226, 6, 34, 28)) return Action::Next;
      if (inRect_(x, y, 8, 194, 48, 40)) return Action::Home;
      if (inRect_(x, y, 270, 6, 42, 28) ||
          inRect_(x, y, 278, 194, 34, 40)) return Action::Refresh;
      if (inRect_(x, y, 62, 194, 50, 40)) return Action::TabOverview;
      if (inRect_(x, y, 116, 194, 50, 40)) return Action::TabAccess;
      if (inRect_(x, y, 170, 194, 50, 40)) return Action::TabNetwork;
      if (inRect_(x, y, 224, 194, 50, 40)) return Action::TabHardware;
      break;

    case Screen::Result:
    case Screen::Uid:
      return Action::Dismiss;

    default:
      break;
  }
  return Action::None;
}
