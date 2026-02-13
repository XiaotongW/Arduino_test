#pragma once

#include "CommunicationModule.h"

/**
 * ESP8266 WiFi Module using AT commands
 * Connect: ESP8266 TX -> Arduino RX, ESP8266 RX -> Arduino TX (with level shifter!)
 * ESP8266 requires 3.3V power and 3.3V logic levels
 */
class ESP8266Module : public CommunicationModule {
  public:
    ESP8266Module(const char* name, HardwareSerial& serial, long baudRate = 115200)
      : _name(name), _serial(&serial), _baudRate(baudRate),
        _connected(false), _initialized(false) {}

    virtual ~ESP8266Module() = default;

    const char* getName() const override { return _name; }
    const char* getType() const override { return "esp8266_wifi"; }

    void init() override {
      _serial->begin(_baudRate);
      delay(1000);

      Serial.println("Initializing ESP8266...");

      // Test AT command
      if (sendCommand("AT", "OK", 2000) == false) {
        Serial.println("ERROR: ESP8266 not responding");
        _initialized = false;
        return;
      }

      Serial.println("ESP8266 responding");

      // Get version info
      sendCommand("AT+GMR", "OK", 2000);

      // Set WiFi mode to Station
      sendCommand("AT+CWMODE=1", "OK", 2000);

      // Enable multiple connections
      sendCommand("AT+CIPMUX=1", "OK", 2000);

      _initialized = true;
      Serial.println("ESP8266 initialized");
    }

    void update() override {
      // Process any incoming data
      while (_serial->available() > 0) {
        char c = _serial->read();
        Serial.write(c);
      }
    }

    void cleanup() override {
      disconnect();
      _initialized = false;
    }

    // CommunicationModule interface
    bool connect() override {
      return _connected;
    }

    bool disconnect() override {
      if (_connected == true) {
        sendCommand("AT+CWQAP", "OK", 5000);
        _connected = false;
      }
      return true;
    }

    bool isConnected() const override {
      return _connected;
    }

    bool send(const uint8_t* data, size_t length) override {
      // Implementation depends on connection type (TCP/UDP)
      return false;
    }

    int receive(uint8_t* buffer, size_t maxLength) override {
      int count = 0;
      while (_serial->available() > 0 && count < (int)maxLength) {
        buffer[count] = _serial->read();
        count = count + 1;
      }
      return count;
    }

    size_t available() const override {
      return _serial->available();
    }

    // ESP8266 specific methods
    bool connectToWiFi(const char* ssid, const char* password) {
      Serial.print("Connecting to WiFi: ");
      Serial.println(ssid);

      char command[128];
      snprintf(command, sizeof(command), "AT+CWJAP=\"%s\",\"%s\"", ssid, password);

      if (sendCommand(command, "OK", 20000) == true) {
        _connected = true;
        Serial.println("WiFi connected!");

        // Get IP address
        sendCommand("AT+CIFSR", "OK", 2000);
        return true;
      }

      Serial.println("WiFi connection failed");
      _connected = false;
      return false;
    }

    bool disconnectFromWiFi() {
      return disconnect();
    }

    bool getIPAddress(char* buffer, size_t bufferSize) {
      // Send command to get IP
      _serial->println("AT+CIFSR");

      unsigned long timeout = millis() + 2000;
      while (millis() < timeout) {
        if (_serial->available() > 0) {
          String response = _serial->readStringUntil('\n');
          if (response.indexOf("STAIP") >= 0) {
            // Extract IP address
            int start = response.indexOf("\"") + 1;
            int end = response.lastIndexOf("\"");
            String ip = response.substring(start, end);
            strncpy(buffer, ip.c_str(), bufferSize - 1);
            buffer[bufferSize - 1] = '\0';
            return true;
          }
        }
      }
      return false;
    }

    bool sendATCommand(const char* command) {
      _serial->println(command);
      Serial.print("Sent: ");
      Serial.println(command);
      return true;
    }

    bool checkConnection() {
      return sendCommand("AT+CIPSTATUS", "OK", 2000);
    }

    bool reset() {
      Serial.println("Resetting ESP8266...");
      if (sendCommand("AT+RST", "OK", 5000) == true) {
        delay(2000);
        _connected = false;
        return true;
      }
      return false;
    }

    bool isInitialized() const { return _initialized; }

  private:
    bool sendCommand(const char* command, const char* expectedResponse, unsigned long timeoutMilliseconds) {
      // Clear input buffer
      while (_serial->available() > 0) {
        _serial->read();
      }

      // Send command
      _serial->println(command);
      Serial.print(">> ");
      Serial.println(command);

      // Wait for response
      String response = "";
      unsigned long timeout = millis() + timeoutMilliseconds;

      while (millis() < timeout) {
        if (_serial->available() > 0) {
          char c = _serial->read();
          response = response + c;
          Serial.write(c);

          if (response.indexOf(expectedResponse) >= 0) {
            Serial.println();
            return true;
          }

          if (response.indexOf("ERROR") >= 0) {
            Serial.println();
            return false;
          }
        }
      }

      Serial.println("\n<< TIMEOUT");
      return false;
    }

    const char* _name;
    HardwareSerial* _serial;
    long _baudRate;
    bool _connected;
    bool _initialized;
};
