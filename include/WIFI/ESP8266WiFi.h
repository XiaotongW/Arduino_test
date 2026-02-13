#pragma once

#include "WiFiInterface.h"

#if defined(ARDUINO_ARCH_ESP8266)
#include <ESP8266WiFi.h>
#endif

namespace WIFI {

// ESP8266 adapter implementing WiFiInterface.
class ESP8266WiFiAdapter : public WiFiInterface {
public:
  ESP8266WiFiAdapter() = default;

  bool begin(const Config &cfg) override {
#if defined(ARDUINO_ARCH_ESP8266)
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
#if defined(ARDUINO_ARCH_ESP8266)
    WiFi.disconnect(true);
#endif
  }

  Status status() const override {
#if defined(ARDUINO_ARCH_ESP8266)
    wl_status_t s = WiFi.status();
    if (s == WL_CONNECTED) {
      return Status::CONNECTED;
    }
    if (s == WL_NO_SSID_AVAIL || s == WL_DISCONNECTED) {
      return Status::DISCONNECTED;
    }
    return Status::CONNECTING;
#else
    return Status::DISCONNECTED;
#endif
  }

  String localIP() const override {
#if defined(ARDUINO_ARCH_ESP8266)
    return WiFi.localIP().toString();
#else
    return String();
#endif
  }
};

} // namespace WIFI
