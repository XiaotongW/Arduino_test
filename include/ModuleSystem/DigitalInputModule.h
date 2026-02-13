#pragma once

#include "Module.h"

/**
 * Module for reading digital inputs (buttons, switches, etc.)
 */
class DigitalInputModule : public Module {
  public:
    DigitalInputModule(int pin, int pinMode = INPUT_PULLUP)
      : _pin(pin), _pinMode(pinMode), _lastState(LOW), _currentState(LOW) {}

    virtual ~DigitalInputModule() = default;

    const char* getType() const override { return "digital_input"; }

    void init() override {
      pinMode(_pin, _pinMode);
      _currentState = digitalRead(_pin);
      _lastState = _currentState;
    }

    void update() override {
      _lastState = _currentState;
      _currentState = digitalRead(_pin);

      // Detect state changes
      if (_currentState != _lastState) {
        if (_currentState == HIGH) {
          onRising();
        } else {
          onFalling();
        }
        onChange();
      }
    }

    // State queries
    bool isHigh() const { return _currentState == HIGH; }
    bool isLow() const { return _currentState == LOW; }
    int getState() const { return _currentState; }

    // Edge detection
    bool hasRisingEdge() const {
      return _lastState == LOW && _currentState == HIGH;
    }
    bool hasFallingEdge() const {
      return _lastState == HIGH && _currentState == LOW;
    }
    bool hasChanged() const {
      return _currentState != _lastState;
    }

    int getPin() const { return _pin; }

  protected:
    // Override these in derived classes for custom behavior
    virtual void onRising() {}
    virtual void onFalling() {}
    virtual void onChange() {}

    int _pin;
    int _pinMode;
    int _lastState;
    int _currentState;
};

/**
 * Module for reading digital inputs with debouncing
 */
class DebouncedDigitalInputModule : public DigitalInputModule {
  public:
    DebouncedDigitalInputModule(int pin, unsigned long debounceMilliseconds = 50)
      : DigitalInputModule(pin), _debounceDelay(debounceMilliseconds),
        _lastDebounceTime(0), _debouncedState(LOW) {}

    const char* getType() const override { return "debounced_digital_input"; }

    void init() override {
      DigitalInputModule::init();
      _debouncedState = _currentState;
    }

    void update() override {
      int reading = digitalRead(_pin);

      // Check if state changed
      if (reading != _lastState) {
        _lastDebounceTime = millis();
      }

      // Only update if stable for debounce period
      if ((millis() - _lastDebounceTime) > _debounceDelay) {
        if (reading != _debouncedState) {
          _debouncedState = reading;
          _currentState = _debouncedState;

          if (_currentState == HIGH) {
            onRising();
          } else {
            onFalling();
          }
          onChange();
        }
      }

      _lastState = reading;
    }

    void setDebounceDelay(unsigned long milliseconds) {
      _debounceDelay = milliseconds;
    }

  private:
    unsigned long _debounceDelay;
    unsigned long _lastDebounceTime;
    int _debouncedState;
};
