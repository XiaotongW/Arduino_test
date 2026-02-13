#pragma once

#include "Module.h"

/**
 * Traffic Light Module with red, yellow, and green LEDs
 * Manages automatic cycling through traffic light states
 */
class TrafficLightModule : public Module {
  public:
    enum State {
      RED,
      RED_YELLOW,
      GREEN,
      YELLOW
    };

    TrafficLightModule(const char* name, int redPin, int yellowPin, int greenPin)
      : _name(name), _redPin(redPin), _yellowPin(yellowPin), _greenPin(greenPin),
        _currentState(RED), _lastStateChange(0), _autoMode(false),
        _redDuration(5000), _redYellowDuration(2000),
        _greenDuration(5000), _yellowDuration(2000) {}

    virtual ~TrafficLightModule() = default;

    const char* getName() const override { return _name; }
    const char* getType() const override { return "traffic_light"; }

    void init() override {
      pinMode(_redPin, OUTPUT);
      pinMode(_yellowPin, OUTPUT);
      pinMode(_greenPin, OUTPUT);

      setState(RED);
      _lastStateChange = millis();
    }

    void update() override {
      if (_autoMode == false) {
        return;
      }

      unsigned long now = millis();
      unsigned long elapsed = now - _lastStateChange;

      switch (_currentState) {
        case RED:
          if (elapsed >= _redDuration) {
            setState(RED_YELLOW);
            _lastStateChange = now;
          }
          break;

        case RED_YELLOW:
          if (elapsed >= _redYellowDuration) {
            setState(GREEN);
            _lastStateChange = now;
          }
          break;

        case GREEN:
          if (elapsed >= _greenDuration) {
            setState(YELLOW);
            _lastStateChange = now;
          }
          break;

        case YELLOW:
          if (elapsed >= _yellowDuration) {
            setState(RED);
            _lastStateChange = now;
          }
          break;
      }
    }

    void cleanup() override {
      turnOffAll();
    }

    // Manual control
    void setState(State state) {
      _currentState = state;

      switch (state) {
        case RED:
          digitalWrite(_redPin, HIGH);
          digitalWrite(_yellowPin, LOW);
          digitalWrite(_greenPin, LOW);
          break;

        case RED_YELLOW:
          digitalWrite(_redPin, HIGH);
          digitalWrite(_yellowPin, HIGH);
          digitalWrite(_greenPin, LOW);
          break;

        case GREEN:
          digitalWrite(_redPin, LOW);
          digitalWrite(_yellowPin, LOW);
          digitalWrite(_greenPin, HIGH);
          break;

        case YELLOW:
          digitalWrite(_redPin, LOW);
          digitalWrite(_yellowPin, HIGH);
          digitalWrite(_greenPin, LOW);
          break;
      }

      onStateChange(state);
    }

    State getState() const { return _currentState; }

    const char* getStateName() const {
      switch (_currentState) {
        case RED: return "RED";
        case RED_YELLOW: return "RED_YELLOW";
        case GREEN: return "GREEN";
        case YELLOW: return "YELLOW";
        default: return "UNKNOWN";
      }
    }

    // Auto mode control
    void enableAutoMode() {
      _autoMode = true;
      _lastStateChange = millis();
    }

    void disableAutoMode() {
      _autoMode = false;
    }

    bool isAutoMode() const { return _autoMode; }

    // Timing configuration
    void setRedDuration(unsigned long milliseconds) {
      _redDuration = milliseconds;
    }

    void setRedYellowDuration(unsigned long milliseconds) {
      _redYellowDuration = milliseconds;
    }

    void setGreenDuration(unsigned long milliseconds) {
      _greenDuration = milliseconds;
    }

    void setYellowDuration(unsigned long milliseconds) {
      _yellowDuration = milliseconds;
    }

    // Individual LED control (for testing)
    void setRed(bool on) {
      digitalWrite(_redPin, on == true ? HIGH : LOW);
    }

    void setYellow(bool on) {
      digitalWrite(_yellowPin, on == true ? HIGH : LOW);
    }

    void setGreen(bool on) {
      digitalWrite(_greenPin, on == true ? HIGH : LOW);
    }

    void turnOffAll() {
      digitalWrite(_redPin, LOW);
      digitalWrite(_yellowPin, LOW);
      digitalWrite(_greenPin, LOW);
    }

  protected:
    // Override in derived classes for custom behavior
    virtual void onStateChange(State newState) {}

    const char* _name;
    int _redPin;
    int _yellowPin;
    int _greenPin;
    State _currentState;
    unsigned long _lastStateChange;
    bool _autoMode;
    unsigned long _redDuration;
    unsigned long _redYellowDuration;
    unsigned long _greenDuration;
    unsigned long _yellowDuration;
};
