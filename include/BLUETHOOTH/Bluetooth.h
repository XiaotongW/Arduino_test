#pragma once

#include <Arduino.h>
#include <SoftwareSerial.h>
#include <Stream.h>

class Bluetooth : public Stream {
 public:
  using LineHandler = void (*)(const String &);

  Bluetooth(uint8_t rxPin, uint8_t txPin, uint32_t baudRate = 9600);

  void begin();

  // Process incoming bytes; returns true if any data was read.
  bool poll();

  // Stream interface
  int available() override;
  int read() override;
  int peek() override;
  void flush() override { _serial.flush(); }
  size_t write(uint8_t value) override;
  using Stream::write; // bring in base overloads

  void write(char value) { _serial.write(value); }
  void write(const String &text) { _serial.print(text); }

  void onLine(LineHandler handler) { _lineHandler = handler; }

  unsigned long lastActivity() const { return _lastActivityMilliseconds; }
  bool bufferEmpty() const { return _buffer.length() == 0; }
  void refreshIdleTimer();

 private:
  void flushBuffer();

  SoftwareSerial _serial;
  uint32_t _baudRate;
  String _buffer;
  LineHandler _lineHandler = nullptr;
  unsigned long _lastActivityMilliseconds = 0;
  static constexpr size_t _bufferCapacity = 32;
};

// ---- Inline implementation ----

inline Bluetooth::Bluetooth(uint8_t rxPin, uint8_t txPin, uint32_t baudRate)
  : _serial(rxPin, txPin), _baudRate(baudRate) {}

inline void Bluetooth::begin() {
  _serial.begin(_baudRate);
  _buffer.reserve(_bufferCapacity);
  _lastActivityMilliseconds = millis();
}

inline bool Bluetooth::poll() {
  bool receivedData = false;
  while (_serial.available()) {
    int incomingByte = _serial.read();
    if (incomingByte < 0) {
      break;
    }
    receivedData = true;
    _lastActivityMilliseconds = millis();

    // Mirror to USB serial for debugging if available
    if (Serial) {
      Serial.write(incomingByte);
    }

    if (incomingByte == '\r') {
      continue;  // ignore CR
    }

    if (incomingByte == '\n') {
      flushBuffer();
      continue;
    }

    if (_buffer.length() < _bufferCapacity) {
      _buffer += static_cast<char>(incomingByte);
    }

    if (_buffer.length() >= _bufferCapacity) {
      flushBuffer();
    }
  }
  return receivedData;
}

inline int Bluetooth::available() { return _serial.available(); }

inline int Bluetooth::read() { return _serial.read(); }

inline int Bluetooth::peek() { return _serial.peek(); }

inline size_t Bluetooth::write(uint8_t value) { return _serial.write(value); }

inline void Bluetooth::flushBuffer() {
  if (_buffer.length() == 0) {
    return;
  }
  if (_lineHandler) {
    _lineHandler(_buffer);
  }
  _buffer = "";
}

inline void Bluetooth::refreshIdleTimer() {
  _lastActivityMilliseconds = millis();
}
