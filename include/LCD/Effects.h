#pragma once

#include "LCD.h"
#include "Effect.h"
#include <cstring>
#include <algorithm>

// Several ready-to-use effect implementations

// FlashEffect: toggles the display of the text on/off
// Reads text from lcd.getText() when the effect begins
class FlashEffect : public Effect {
  public:
    FlashEffect(unsigned long interval = 500, unsigned int flashes = 0)
      : _interval(interval), _maxFlashes(flashes) {}

  protected:
    void begin(LCD &lcd) override {
      // copy text from param or fallback to LCD's stored text
      if (_textParam) {
        size_t n = strlen(_textParam);
        if (n >= sizeof(_buf)) n = sizeof(_buf) - 1;
        memcpy(_buf, _textParam, n);
        _buf[n] = '\0';
      } else {
        String s = lcd.getText();
        size_t n = std::min<size_t>(s.length(), sizeof(_buf) - 1);
        memcpy(_buf, s.c_str(), n);
        _buf[n] = '\0';
      }
      _len = strlen(_buf);
      _on = false;
      _count = 0;
      _last = millis();
      lcd.clearScreen();
    }

    bool update(LCD &lcd, unsigned long now) override {
      if ((now - _last) < _interval) return true;
      _last = now;
      _on = !_on;
      if (_on) {
        // print up to lcd width
        size_t draw = std::min<size_t>(_len, lcd.cols());
        if (draw > 0) {
          char tmpbuf[33];
          if (draw >= sizeof(tmpbuf)) {
            draw = sizeof(tmpbuf) - 1;
          }
          memcpy(tmpbuf, _buf, draw);
          tmpbuf[draw] = '\0';
          lcd.printAt(0, 0, tmpbuf);
        }
      } else {
        lcd.clearScreen();
      }

      if (_maxFlashes > 0) {
        // count transitions (on/off). One flash counts as one on+off cycle
        if (!_on) {
          _count++; // completed one flash when turning off
        }
        if (_count >= _maxFlashes) {
          return false;
        }
      }
      return true;
    }

    void end(LCD &lcd) override {
      // ensure display is left showing the text
      if (!_on) {
        if (_len > 0) {
          char tmpbuf[33];
          size_t draw = std::min<size_t>(_len, lcd.cols());
          if (draw >= sizeof(tmpbuf)) {
            draw = sizeof(tmpbuf) - 1;
          }
          memcpy(tmpbuf, _buf, draw);
          tmpbuf[draw] = '\0';
          lcd.printAt(0, 0, tmpbuf);
        }
      }
    }

  private:
    const char* _textParam = nullptr;
    char _buf[33] = {};
    size_t _len = 0;
    unsigned long _interval = 500;
    unsigned long _last = 0;
    bool _on = false;
    unsigned int _maxFlashes = 0; // 0 means infinite
    unsigned int _count = 0;
};


// StaticEffect: display text once and stop
class StaticEffect : public Effect {
  public:
    StaticEffect(const char* text = nullptr, uint8_t row = 0) : _textParam(text), _row(row) {}

  protected:
    void begin(LCD &lcd) override {
      lcd.clearScreen();
      // copy text from param or fallback to LCD's stored text
      if (_textParam) {
        size_t n = strlen(_textParam);
        if (n >= sizeof(_buf)) n = sizeof(_buf) - 1;
        memcpy(_buf, _textParam, n);
        _buf[n] = '\0';
      } else {
        String s = lcd.getText();
        size_t n = std::min<size_t>(s.length(), sizeof(_buf) - 1);
        memcpy(_buf, s.c_str(), n);
        _buf[n] = '\0';
      }
      // print clipped to width
      size_t len = strlen(_buf);
      size_t draw = std::min<size_t>(len, lcd.cols());
      char tmpbuf[33];
      if (draw >= sizeof(tmpbuf)) {
        draw = sizeof(tmpbuf) - 1;
      }
      memcpy(tmpbuf, _buf, draw);
      tmpbuf[draw] = '\0';
      lcd.printAt(0, _row, tmpbuf);
    }

    bool update(LCD &lcd, unsigned long now) override {
      (void)lcd; (void)now; // unused
      return false; // stop immediately after begin
    }

  private:
    const char* _textParam = nullptr;
    char _buf[33] = {};
    uint8_t _row;
};


class ProgressiveEffect : public Effect {
  public:
    ProgressiveEffect(unsigned long interval = 300)
      : _interval(interval) {}

  protected:
    void begin(LCD &lcd) override {
      String s = lcd.getText();
      size_t n = std::min<size_t>(s.length(), sizeof(_buf) - 1);
      memcpy(_buf, s.c_str(), n);
      _buf[n] = '\0';
      _len = strlen(_buf);
      _index = 0;
      _last = millis();
      lcd.clearScreen();
    }

    bool update(LCD &lcd, unsigned long now) override {
      if ((now - _last) < _interval) return true;
      _last = now;
      if (_index < _len && _index < lcd.cols()) {
        // print single character at position
        char ch = _buf[_index];
        lcd.printAt((uint8_t)_index, 0, ch);
        _index++;
        return true;
      }
      // reached end: pause, then clear and restart
      delay(_interval);
      lcd.clearScreen();
      _index = 0;
      return true;
    }

  private:
    char _buf[33] = {};
    size_t _len = 0;
    size_t _index = 0;
    unsigned long _interval = 300;
    unsigned long _last = 0;
};


// UpsideDownEffect: print the provided text inverted vertically (rows swapped)
class UpsideDownEffect : public Effect {
  public:
    UpsideDownEffect(const char* text) : _text(text) {}

  protected:
    void begin(LCD &lcd) override {
      lcd.clearScreen();
      _len = _text ? strlen(_text) : 0;
      // print the string reversed on the bottom row (rows-1) and also
      // mirror horizontally so it roughly looks upside-down
      uint8_t R = lcd.rows();
      uint8_t row_num = (R == 0) ? 0 : (R - 1);
      size_t draw = std::min<size_t>(_len, lcd.cols());
      // build reversed buffer
      char buf[33];
      if (draw >= sizeof(buf)) {
        draw = sizeof(buf)-1;
      }
      for (size_t i = 0; i < draw; ++i) {
        buf[i] = _text[draw - 1 - i];
      }
      buf[draw] = '\0';
      lcd.printAt(0, row_num, buf);
    }
    bool update(LCD &lcd, unsigned long now) override {
      (void)now;
      return false; // static; stop after one frame
    }

  private:
    const char* _text = nullptr;
    size_t _len = 0;
};
