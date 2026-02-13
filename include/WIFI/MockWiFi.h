#pragma once

#include "WiFiInterface.h"

namespace WIFI {

// Very small, header-only mock WiFi adapter useful for testing on host
// or when hardware WiFi is not available. It simulates a connection after
// a timeout configured in Config.
class MockWiFi : public WiFiInterface {
public:
  MockWiFi() : _status(Status::DISCONNECTED), _ip("192.168.0.123"), _start(0) {}

  bool begin(const Config &cfg) override {
    _cfg = cfg;
    _status = Status::CONNECTING;
    _start = millis();
    return true;
  }

  void end() override {
    _status = Status::DISCONNECTED;
    _start = 0;
  }

  Status status() const override { return _status; }

  String localIP() const override { return _ip; }

  // Call periodically (e.g. from loop()) to advance the mock connection.
  void tick() {
    if (_status == Status::CONNECTING) {
      if (millis() - _start >= _cfg.timeoutMs) {
        _status = Status::CONNECTED;
      }
    }
  }

private:
  Config _cfg;
  Status _status;
  String _ip;
  unsigned long _start;
};

} // namespace WIFI
