#pragma once

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "WiFiInterface.h"

namespace WIFI {

class ESP8266ATSerial : public WiFiInterface {
private:
  SoftwareSerial _serial;
  Status _status;
  String _localIP;
  unsigned long _lastCommandTime;
  unsigned long _commandTimeout;
  bool _waitingForResponse;
  String _responseBuffer;
  static const unsigned long RESPONSE_TIMEOUT = 2000; // 2 seconds

public:
  // Constructor: rxPin, txPin
  ESP8266ATSerial(uint8_t rxPin = A0, uint8_t txPin = A1)
    : _serial(rxPin, txPin), _status(Status::DISCONNECTED),
      _lastCommandTime(0), _commandTimeout(0), _waitingForResponse(false) {}

  virtual ~ESP8266ATSerial() {}

  // Initialize serial communication
  bool init() {
    Serial.println("[ESP8266] Starting SoftwareSerial at 115200...");
    _serial.begin(115200);
    delay(1000); // Give module time to boot

    Serial.println("[ESP8266] Sending test AT command...");
    // Test connection with AT command
    bool result = sendCommand("AT", 1000);

    if (!result) {
      Serial.println("[ESP8266] No response! Trying 9600 baud...");
      _serial.end();
      delay(500);
      _serial.begin(9600);
      delay(500);
      result = sendCommand("AT", 1000);
    }

    return result;
  }

  // Implement WiFiInterface
  virtual bool begin(const Config& config) override {
    if (!init()) {
      _status = Status::DISCONNECTED;
      return false;
    }

    _status = Status::CONNECTING;
    _lastCommandTime = millis();

    // Send WiFi connection command
    String cmd = "AT+CWJAP=\"" + String(config.ssid) + "\",\"" + String(config.password) + "\"";
    sendCommand(cmd.c_str(), config.timeoutMs);

    return true;
  }

  virtual void end() override {
    sendCommand("AT+CWQAP", 1000); // Disconnect from WiFi
    _status = Status::DISCONNECTED;
  }

  virtual Status status() const override {
    // tick() is called separately in loop(); status() just returns current state
    return _status;
  }

  virtual String localIP() const override {
    if (_status == Status::CONNECTED) {
      // Parse IP from response buffer
      return _localIP.length() > 0 ? _localIP : "0.0.0.0";
    }
    return "0.0.0.0";
  }

  // Non-blocking tick to handle serial data (must be called from non-const context)
  void tick() {
    // Read any incoming data from ESP8266
    while (_serial.available()) {
      char c = _serial.read();
      _responseBuffer += c;

      // Echo to serial for debugging (show all characters including non-printable)
      if (c == '\n') {
        Serial.println("[RX] newline");
      } else if (c == '\r') {
        Serial.print("[RX] carriage return\n");
      } else if (c >= 32 && c <= 126) {
        Serial.write(c);
      } else {
        Serial.print("[RX] 0x");
        Serial.println(c, HEX);
      }

      // Check for connection confirmation
      if (_responseBuffer.indexOf("WIFI CONNECTED") >= 0) {
        _status = Status::CONNECTED;
        Serial.println("\n[WiFi] CONNECTED");
        _responseBuffer = "";
      } else if (_responseBuffer.indexOf("WIFI DISCONNECT") >= 0) {
        _status = Status::DISCONNECTED;
        Serial.println("\n[WiFi] DISCONNECTED");
        _responseBuffer = "";
      }

      // Clear buffer if it gets too large
      if (_responseBuffer.length() > 256) {
        Serial.println("[RX] Buffer overflow, clearing");
        _responseBuffer = "";
      }
    }

    // Check for timeout
    if (_status == Status::CONNECTING &&
        (millis() - _lastCommandTime) > _commandTimeout) {
      _status = Status::DISCONNECTED;
      Serial.println("[WiFi] Connection timeout");
      _responseBuffer = "";
    }
  }

private:
  // Send AT command and wait for response
  bool sendCommand(const char* cmd, unsigned long timeout) {
    Serial.print("[AT] Sending: ");
    Serial.println(cmd);

    _serial.println(cmd);
    Serial.println("[AT] Waiting for response...");

    _lastCommandTime = millis();
    _commandTimeout = timeout;
    _waitingForResponse = true;
    _responseBuffer = "";

    unsigned long startTime = millis();
    while ((millis() - startTime) < timeout) {
      tick();
      if (_responseBuffer.indexOf("OK") >= 0 ||
          _responseBuffer.indexOf("WIFI CONNECTED") >= 0) {
        _waitingForResponse = false;
        Serial.println("[AT] Got OK/CONNECTED");
        return true;
      }
      delay(10);
    }

    _waitingForResponse = false;
    Serial.print("[AT] TIMEOUT after ");
    Serial.print(timeout);
    Serial.println("ms");
    Serial.print("[AT] Received: ");
    Serial.println(_responseBuffer);
    return false;
  }
};

} // namespace WIFI
