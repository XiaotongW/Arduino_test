#pragma once

#include "Module.h"

/**
 * Module for reading analog inputs
 */
class AnalogInputModule : public Module {
  public:
    AnalogInputModule(int pin)
      : _pin(pin), _rawValue(0), _voltage(0.0f), _referenceVoltage(5.0f),
        _resolution(1023), _lastRead(0), _readInterval(100) {}

    virtual ~AnalogInputModule() = default;

    const char* getType() const override { return "analog_input"; }

    void init() override {
      pinMode(_pin, INPUT);
      _rawValue = analogRead(_pin);
      _voltage = rawToVoltage(_rawValue);
    }

    void update() override {
      unsigned long now = millis();
      if (now - _lastRead >= _readInterval) {
        _lastRead = now;
        _rawValue = analogRead(_pin);
        _voltage = rawToVoltage(_rawValue);
      }
    }

    // Raw ADC value (0-1023 on most Arduinos)
    int getRawValue() const { return _rawValue; }

    // Voltage (0.0 - referenceVoltage)
    float getVoltage() const { return _voltage; }

    // Normalized value (0.0 - 1.0)
    float getNormalized() const {
      return (float)_rawValue / (float)_resolution;
    }

    // Mapped value to custom range
    float getMapped(float minValue, float maxValue) const {
      return minValue + getNormalized() * (maxValue - minValue);
    }

    int getPin() const { return _pin; }

    // Configuration
    void setReadInterval(unsigned long milliseconds) {
      _readInterval = milliseconds;
    }

    void setReferenceVoltage(float voltage) {
      _referenceVoltage = voltage;
    }

    void setResolution(int resolution) {
      _resolution = resolution;
    }

  protected:
    float rawToVoltage(int raw) const {
      return ((float)raw / (float)_resolution) * _referenceVoltage;
    }

    int _pin;
    int _rawValue;
    float _voltage;
    float _referenceVoltage;
    int _resolution;
    unsigned long _lastRead;
    unsigned long _readInterval;
};

/**
 * Module for reading analog inputs with averaging/smoothing
 */
class SmoothedAnalogInputModule : public AnalogInputModule {
  public:
    SmoothedAnalogInputModule(int pin, int samples = 10)
      : AnalogInputModule(pin), _numSamples(samples), _currentIndex(0), _total(0) {
      if (_numSamples > MAX_SAMPLES) {
        _numSamples = MAX_SAMPLES;
      }
      for (int i = 0; i < MAX_SAMPLES; i++) {
        _readings[i] = 0;
      }
    }

    const char* getType() const override { return "smoothed_analog_input"; }

    void init() override {
      pinMode(_pin, INPUT);

      // Fill buffer with initial readings
      for (int i = 0; i < _numSamples; i++) {
        _readings[i] = analogRead(_pin);
        _total += _readings[i];
      }

      _rawValue = _total / _numSamples;
      _voltage = rawToVoltage(_rawValue);
    }

    void update() override {
      unsigned long now = millis();
      if (now - _lastRead >= _readInterval) {
        _lastRead = now;

        // Remove oldest reading
        _total = _total - _readings[_currentIndex];

        // Add new reading
        _readings[_currentIndex] = analogRead(_pin);
        _total = _total + _readings[_currentIndex];

        // Move to next position
        _currentIndex = (_currentIndex + 1) % _numSamples;

        // Calculate average
        _rawValue = _total / _numSamples;
        _voltage = rawToVoltage(_rawValue);
      }
    }

    void setNumSamples(int samples) {
      if (samples > 0 && samples <= MAX_SAMPLES) {
        _numSamples = samples;
        // Reinitialize buffer
        init();
      }
    }

  private:
    static const int MAX_SAMPLES = 20;
    int _readings[MAX_SAMPLES];
    int _numSamples;
    int _currentIndex;
    long _total;
};
