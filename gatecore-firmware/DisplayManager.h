#pragma once
/*
 * DisplayManager.h
 * Owns the ST7789 TFT and renders the GateCore interface.
 * Callers (SystemController) own state and decide when to switch screens.
 */

#include <Arduino.h>
#include <LovyanGFX.hpp>
#include "Config.h"

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_XPT2046 _touch_instance;

public:
  LGFX() {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_host = SPI3_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 80000000;
      cfg.freq_read = 16000000;
      cfg.spi_3wire = false;
      cfg.use_lock = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk = TFT_SCK;
      cfg.pin_mosi = TFT_MOSI;
      cfg.pin_miso = TFT_MISO;
      cfg.pin_dc = TFT_DC;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }
    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs = TFT_CS;
      cfg.pin_rst = TFT_RST;
      cfg.pin_busy = -1;
      cfg.panel_width = 240;
      cfg.panel_height = 320;
      cfg.offset_rotation = 0;
      cfg.readable = false;
      cfg.invert = false;
      cfg.rgb_order = false;
      cfg.bus_shared = true;
      _panel_instance.config(cfg);
    }
    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = TFT_BL;
      cfg.invert = false;
      cfg.freq = 44100;
      cfg.pwm_channel = 7;
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }
    {
      auto cfg = _touch_instance.config();
      cfg.x_min = 3800;
      cfg.x_max = 200;
      cfg.y_min = 200;
      cfg.y_max = 3800;
      cfg.pin_int = TOUCH_IRQ;
      cfg.bus_shared = true;
      cfg.offset_rotation = 0;
      cfg.spi_host = SPI3_HOST;
      cfg.freq = 2500000;
      cfg.pin_sclk = TFT_SCK;
      cfg.pin_mosi = TFT_MOSI;
      cfg.pin_miso = TFT_MISO;
      cfg.pin_cs = TOUCH_CS;
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance);
    }
    setPanel(&_panel_instance);
  }
};

class DisplayManager {
public:
  enum class Tone { Neutral, Good, Warning, Error };
  enum class BootItem { Storage, Reader, Network, Serial, Count };
  enum class InfoPage { Overview, Access, Network, Hardware, Count };

  enum class Action {
    None,
    Info,
    Home,
    Previous,
    Next,
    Refresh,
    TabOverview,
    TabAccess,
    TabNetwork,
    TabHardware,
    Dismiss
  };

  struct HomeStatus {
    bool dbReady = false;
    bool readerReady = false;
    bool wifi = false;
    bool ntp = false;
    bool serial = false;
    uint32_t users = 0;
  };

  struct InfoData {
    String firmware;
    String protocol;
    String build;
    String platform;
    uint32_t uptimeSec = 0;

    bool dbReady = false;
    bool readerReady = false;
    uint32_t users = 0;
    String dbPath;
    uint32_t fsTotal = 0;
    uint32_t fsUsed = 0;

    bool wifi = false;
    bool ntp = false;
    String ssid;
    String ip;
    int32_t rssi = 0;
    String timeText;

    uint32_t heapFree = 0;
    uint32_t heapMin = 0;
    uint32_t psramTotal = 0;
    uint32_t psramFree = 0;
  };

  void begin();

  void showBoot();
  void showBootStage(uint8_t progress, const String& status,
                     Tone tone = Tone::Neutral);
  void setBootStatus(BootItem item, Tone tone);

  void showIdle(const HomeStatus& status);
  void showInfo(InfoPage page, const InfoData& info);
  InfoPage currentInfoPage() const { return infoPage_; }

  void showAccessGranted(const String& name);
  void showAccessDenied(const String& reason = "Unknown Card");
  void showUid(const String& uid);
  void showDatabaseUpdating();
  void showSavingDatabase();
  void showLoadingDatabase();
  void showScanMode();
  void showSerialConnected();
  void showSerialDisconnected();
  void showWifiConnecting();
  void showWifiResult(bool connected);
  void showError(const String& message);
  void showRenewingTag();
  void showLockout(uint32_t secondsRemaining);
  void showMaintenance();

  Action touchAction();

private:
  enum class Screen {
    Boot,
    Home,
    Info,
    Result,
    Uid,
    Database,
    Scan,
    Serial,
    Wifi,
    Renewal,
    Lockout,
    Maintenance
  };

  LGFX tft_;
  Screen screen_ = Screen::Boot;
  InfoPage infoPage_ = InfoPage::Overview;
  InfoData info_;
  HomeStatus home_;
  Tone bootTone_[static_cast<uint8_t>(BootItem::Count)] = {
      Tone::Neutral, Tone::Neutral, Tone::Neutral, Tone::Neutral};

  uint16_t cBg_ = 0;
  uint16_t cPanel_ = 0;
  uint16_t cPanel2_ = 0;
  uint16_t cLine_ = 0;
  uint16_t cText_ = 0;
  uint16_t cSubtext_ = 0;
  uint16_t cAccent_ = 0;
  uint16_t cAccentDim_ = 0;
  uint16_t cGood_ = 0;
  uint16_t cBad_ = 0;
  uint16_t cWarning_ = 0;

  bool rawDown_ = false;
  bool candidateValid_ = false;
  int32_t candidateX_ = 0;
  int32_t candidateY_ = 0;
  uint32_t candidateSinceMs_ = 0;
  bool touchDown_ = false;
  uint32_t lastTouchMs_ = 0;

  static constexpr uint32_t kTouchStableMs = 20;
  static constexpr uint32_t kTouchDebounceMs = 250;
  static constexpr int32_t kTouchJitterPx = 12;

  void drawBrand_();
  void drawTopRule_(uint16_t color);
  void drawHeader_(const String& title, uint16_t color);
  void drawCardGlyph_(int x, int y);
  void drawStatusChip_(int x, int y, int w, const String& label,
                       const String& value, Tone tone);
  void drawButton_(int x, int y, int w, int h, const String& label,
                   Tone tone, bool filled = false);
  void drawCentered_(const String& text, int y, const lgfx::IFont* font,
                     uint16_t color, int maxWidth = TFT_W - 24);
  void drawLeft_(const String& text, int x, int y, const lgfx::IFont* font,
                 uint16_t color, int maxWidth = TFT_W - 24);
  void drawInfoRow_(const String& label, const String& value, int y,
                    Tone tone = Tone::Neutral);
  void drawInfoPage_();
  void drawBootDiagnostics_();
  void showOperation_(const String& title, const String& detail, Tone tone,
                      const String& footer = "");
  void showResult_(const String& title, const String& detail, Tone tone);
  String fitText_(const String& text, int maxWidth);
  String asciiSafe_(const String& text);
  String uptimeText_(uint32_t seconds) const;
  uint16_t toneColor_(Tone tone) const;
  bool readTouch_(int32_t& x, int32_t& y);
  bool inRect_(int32_t x, int32_t y, int rx, int ry, int rw, int rh) const;
};
