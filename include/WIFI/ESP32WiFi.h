#pragma once

#include "WiFiInterface.h"

#if defined(ARDUINO_ARCH_ESP32)
#include <WiFi.h>
#endif

namespace WIFI {

// ESP32 adapter implementing WiFiInterface. Non-blocking: begin() starts
// the connection and status() reflects the current WL status.
class ESP32WiFiAdapter : public WiFiInterface {
public:
  ESP32WiFiAdapter() = default;

  bool begin(const Config &cfg) override {
#if defined(ARDUINO_ARCH_ESP32)
    _cfg = cfg;
    WiFi.mode(WIFI_STA);
    WiFi.begin(cfg.ssid, cfg.password);
    return true;
#else
    (void)cfg;
    return false;
#endif
  }

  void end() override {
#if defined(ARDUINO_ARCH_ESP32)
    WiFi.disconnect(true, true);
#endif
  }

  Status status() const override {
#if defined(ARDUINO_ARCH_ESP32)
    wl_status_t s = WiFi.status();
    if (s == WL_CONNECTED) {
      return Status::CONNECTED;
    }
    if (s == WL_IDLE_STATUS || s == WL_NO_SSID_AVAIL || s == WL_DISCONNECTED) {
      return Status::DISCONNECTED;
    }
    return Status::CONNECTING;
#else
    return Status::DISCONNECTED;
#endif
  }

  String localIP() const override {
#if defined(ARDUINO_ARCH_ESP32)
    return WiFi.localIP().toString();
#else
    return String();
#endif
  }
};

} // namespace WIFI
