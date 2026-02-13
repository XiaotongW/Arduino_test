#pragma once

#include <Arduino.h>
#include "LiquidCrystal_I2C.h"
#include <cstring>
#include "Effect.h"

// Forward declaration
class StaticEffect;

class LCD {
  protected:
    LiquidCrystal_I2C _lcd;
    uint8_t _cols = 0;
    uint8_t _rows = 0;
    String _text;

    // Effect management
    Effect* _activeEffect = nullptr;
    Effect* _defaultEffect = nullptr;
    unsigned long _effectInterval = 100;
    unsigned long _lastEffectTick = 0;
    bool _useDefaultEffect = true;

  public:
    LCD(uint8_t lcdAddr, uint8_t lcdCols, uint8_t lcdRows)
      : _lcd(lcdAddr, lcdCols, lcdRows), _cols(lcdCols), _rows(lcdRows) {}

    virtual ~LCD() = default;

    void init() {
      _lcd.init();
      _lcd.backlight();
    }

    // Public cursor/print helpers so derived classes can use the LCD
    void setCursor(uint8_t col, uint8_t row) {
      _lcd.setCursor(col, row);
    }

    void printAt(uint8_t col, uint8_t row, char character) {
      _lcd.setCursor(col, row);
      _lcd.print(character);
    }

    void printAt(uint8_t col, uint8_t row, const char* text) {
      _lcd.setCursor(col, row);
      _lcd.print(text);
    }

    uint8_t cols() const { return _cols; }
    uint8_t rows() const { return _rows; }

    void clearScreen() {
      _lcd.clear();
    }

    void printChar(char character) {
      _lcd.print(character);
    }

    void setText(const char* text) {
      if (text != nullptr) {
        _text = String(text);
      } else {
        _text = String();
      }
    }
    void setText(const String &string) { _text = string; }
    const String &getText() const {
      return _text;
    }

    void clearText() {
      _text = String();
    }

    void print(const char* text);

    void print(const String &text) {
      print(text.c_str());
    }

    // Effect management
    void setDefaultEffect(Effect* effect) {
      _defaultEffect = effect;
    }

    Effect* getDefaultEffect() const {
      return _defaultEffect;
    }

    void startEffect(Effect* effect, unsigned long interval = 100);
    void stopEffect();
    void resetDefaultEffect();

    // Non-blocking tick - call from loop()
    void tick();

    // Getters/setters for dimensions
    void setCols(uint8_t cols) {
      _cols = cols;
    }

    void setRows(uint8_t rows) {
      _rows = rows;
    }

    void printStored(uint8_t col = 0, uint8_t row = 0) {
      if (_text.length() == 0) {
        return;
      }
      size_t draw = std::min<size_t>(_text.length(), (size_t)cols());
      String text = _text.substring(0, draw);
      _lcd.setCursor(col, row);
      _lcd.print(text);
    }

    // Backlight control
    void backlight() { _lcd.backlight(); }
    void noBacklight() { _lcd.noBacklight(); }

    // Basic cursor/display controls
    void setCursorHome() { _lcd.home(); }
    void enableCursor() { _lcd.cursor(); }
    void disableCursor() { _lcd.noCursor(); }
    void cursorBlink() { _lcd.blink(); }
    void disableCursorBlink() { _lcd.noBlink(); }
    void displayCursor() { _lcd.display(); }
    void disableCursorDisplay() { _lcd.noDisplay(); }

    // Scrolling / autoscroll
    void scrollTextLeft() { _lcd.scrollDisplayLeft(); }
    void scrollTextRight() { _lcd.scrollDisplayRight(); }
    void enableTextAutoscroll() { _lcd.autoscroll(); }
    void disableTextAutoscroll() { _lcd.noAutoscroll(); }

    // Custom characters
    void createChar(uint8_t location, uint8_t charmap[]) { _lcd.createChar(location, charmap); }

    // Printing helpers (delegates to Print interface for raw output without effects)
    size_t print(char value) { return _lcd.print(value); }
    size_t print(unsigned char value, int base = DEC) { return _lcd.print(value, base); }
    size_t print(int value, int base = DEC) { return _lcd.print(value, base); }
    size_t print(unsigned int value, int base = DEC) { return _lcd.print(value, base); }
    size_t print(long value, int base = DEC) { return _lcd.print(value, base); }
    size_t print(unsigned long value, int base = DEC) { return _lcd.print(value, base); }
    size_t print(double value, int decimals = 2) { return _lcd.print(value, decimals); }
};

// Include Effects.h after LCD is fully defined
#include "Effects.h"

// Static default effect instance
static StaticEffect defaultStaticEffect;

// Implementations
inline void LCD::print(const char* text) {
  // Initialize default effect on first use
  if (_defaultEffect == nullptr) {
    _defaultEffect = &defaultStaticEffect;
  }
  setText(text);
  if (_useDefaultEffect && _defaultEffect) {
    stopEffect();
    startEffect(_defaultEffect, _effectInterval);
  } else {
    clearScreen();
    printAt(0, 0, text);
  }
}

inline void LCD::startEffect(Effect* effect, unsigned long interval) {
  if (_activeEffect) {
    _activeEffect->end(*this);
  }
  _activeEffect = effect;
  _effectInterval = interval;
  _lastEffectTick = millis();
  if (_activeEffect) {
    _activeEffect->begin(*this);
  }
}

inline void LCD::stopEffect() {
  if (_activeEffect) {
    _activeEffect->end(*this);
    _activeEffect = nullptr;
  }
}

inline void LCD::resetDefaultEffect() {
  if (_activeEffect) {
    _activeEffect->end(*this);
  }
  _activeEffect = _defaultEffect;
  if (_activeEffect) {
    _activeEffect->begin(*this);
  }
}

inline void LCD::tick() {
  if (_activeEffect == nullptr) {
    return;
  }
  unsigned long now = millis();
  const unsigned long elapsedMilliseconds = now - _lastEffectTick;
  if (elapsedMilliseconds < _effectInterval) {
    return;
  }
  _lastEffectTick = now;
  bool keepShowingEffect = _activeEffect->update(*this, now);
  if (keepShowingEffect == false) {
    stopEffect();
  }
};
