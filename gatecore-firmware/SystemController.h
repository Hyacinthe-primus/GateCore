#pragma once
/*
 * SystemController.h
 * Orchestrates DatabaseManager + DisplayManager + RFIDManager + SerialProtocol.
 * Only class that knows the full state machine.
 */

#include <Arduino.h>
#include "DatabaseManager.h"
#include "DisplayManager.h"
#include "RFIDManager.h"
#include "SerialProtocol.h"
#include "NetworkManager.h"
#include "BuzzerManager.h"
#include "StatusLed.h"

// Persisted access-control mode. SystemState below is the transient UI state
// and is only advanced while OperatingMode is NORMAL.
enum class OperatingMode : uint8_t {
  NORMAL,
  MAINTENANCE
};

enum class SystemState {
  BOOT,
  IDLE,
  INFO,
  SCAN_MODE,
  RESULT_DISPLAY,
  UID_DISPLAY,       // follows RESULT_DISPLAY
  DB_BUSY,
  LOCKOUT            // too many denied badges
};

class SystemController {
public:
  void begin();
  void update(); // call every loop()

private:
  DatabaseManager db_;
  DisplayManager display_;
  RFIDManager rfid_;
  SerialProtocol serial_;
  WifiTimeManager network_;
  BuzzerManager buzzer_;
  StatusLed led_;

  OperatingMode operatingMode_ = OperatingMode::NORMAL;
  SystemState state_ = SystemState::BOOT;
  uint32_t stateEnteredMs_ = 0;

  // Pending card result, consumed by RESULT_DISPLAY -> UID_DISPLAY.
  bool pendingAccessGranted_ = false;
  String pendingName_;
  String pendingUid_;

  bool scanModeActive_ = false;
  bool scanContinuous_ = false;      // stay in scan mode after each card (CLI scan --infinite)
  bool renewalActive_ = false;
  double renewalValidDays_ = 0.0;

  bool dbReady_ = false;
  bool readerReady_ = false;
  bool bootReady_ = false;
  bool infoRefreshPending_ = false;
  bool infoPagePending_ = false;
  DisplayManager::InfoPage pendingInfoPage_ = DisplayManager::InfoPage::Overview;

  SystemState importReturnState_ = SystemState::IDLE;
  bool importOverlayActive_ = false;

  // Anti-brute-force lockout state (see Config.h).
  int consecutiveDenials_ = 0;
  int32_t lockoutLastShownSec_ = -1;  // display refresh throttle

  // Serial connection tracking (USB CDC reflects host DTR)
  bool serialWasConnected_ = false;
  bool serialNoticeActive_ = false;
  uint32_t serialNoticeStartMs_ = 0;

  void enterState_(SystemState s);
  void handleCardDetected_(const String& uid);
  void handleSerialMessage_(JsonDocument& doc);
  void handleSerialConnectionChange_();

  // Granted while now <= registered + valid_days. Denies (fails safe)
  // when the clock has not been NTP-synced.
  bool isUserExpired_(const UserRecord& user, bool& timeAvailableOut) const;

  // Pauses RFID, shows "DATABASE UPDATING", runs the operation, then
  // restores the previous screen.
  template <typename Fn>
  bool withDbBusyScreen_(Fn&& operation, bool saving = false) {
    const SystemState previous = state_;
    const bool showOverlay =
        !maintenanceActive_() &&
        (previous == SystemState::IDLE || previous == SystemState::SCAN_MODE);

    if (showOverlay) {
      state_ = SystemState::DB_BUSY;
      if (saving) {
        display_.showSavingDatabase();
      } else {
        display_.showDatabaseUpdating();
      }
      led_.showBusy();
    }

    const bool result = operation();

    // Restore only the screen we replaced. INFO, results and lockout keep
    // their own state and are never overwritten by a background DB operation.
    if (showOverlay && state_ == SystemState::DB_BUSY) {
      state_ = previous;
      if (previous == SystemState::SCAN_MODE && renewalActive_) {
        display_.showRenewingTag();
        led_.showRenewal();
      } else if (previous == SystemState::SCAN_MODE) {
        display_.showScanMode();
        led_.showScan();
      } else {
        display_.showIdle(homeStatus_());
        led_.showIdle();
      }
    }
    return result;
  }

  DisplayManager::HomeStatus homeStatus_() const;
  DisplayManager::InfoData buildInfo_() const;
  void restoreIdleOrScanScreen_();

  bool maintenanceActive_() const {
    return operatingMode_ == OperatingMode::MAINTENANCE;
  }
  void showMaintenanceScreen_();

  // Discards an unfinished import (import mode, RAM-only changes) and
  // reloads the last persisted database. Safe to call when not importing.
  void abortImport_();
  uint32_t lastSerialActivityMs_ = 0;
};