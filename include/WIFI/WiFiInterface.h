#pragma once

#include <Arduino.h>

namespace WIFI {

enum class Status {
  DISCONNECTED = 0,
  CONNECTING,
  CONNECTED
};

struct Config {
  const char* ssid = nullptr;
  const char* password = nullptr;
  unsigned long timeoutMs = 3000; // default connection timeout
};

// Abstract interface for WiFi adapters. Implement this for platform-specific
// WiFi stacks (ESP32, ESP8266, etc.). A simple Mock implementation is
// provided in MockWiFi.h for testing.
class WiFiInterface {
public:
  virtual ~WiFiInterface() = default;

  // Begin or configure the WiFi adapter with the provided config.
  // Return true if the request was accepted (not necessarily connected yet).
  virtual bool begin(const Config &cfg) = 0;

  // End / disconnect and cleanup
  virtual void end() = 0;

  // Current connection status
  virtual Status status() const = 0;

  // Human readable IP or empty string if not connected. Default implementation
  // returns an empty String, platform adapters may override it.
  virtual String localIP() const { return String(); }

  bool isConnected() const { return status() == Status::CONNECTED; }
};

} // namespace WIFI
