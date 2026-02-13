#pragma once

#include "Module.h"

/**
 * Base class for sensor modules
 */
class SensorModule : public Module {
  public:
    virtual ~SensorModule() = default;

    const char* getType() const override {
      return "sensor";
    }

    // Sensor-specific interface
    virtual float readValue() = 0;

    virtual const char* getUnit() const {
      return "";
    }

    void update() override {
      if (millis() - _lastRead >= _readInterval) {
        _lastRead = millis();
        _lastValue = readValue();
      }
    }

    float getLastValue() const {
      return _lastValue;
    }

    void setReadInterval(unsigned long intervalMilliseconds) {
      _readInterval = intervalMilliseconds;
    }

  protected:
    float _lastValue = 0.0f;
    unsigned long _lastRead = 0;
    unsigned long _readInterval = 1000; // Default: read every 1 second
};
