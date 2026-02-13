#pragma once

#include <Arduino.h>
#include <Wire.h>

// 5x7 font
static const unsigned char font5x7[][5] = {
  {0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x5F, 0x00, 0x00}, {0x00, 0x07, 0x00, 0x07, 0x00}, {0x14, 0x7F, 0x14, 0x7F, 0x14},
  {0x24, 0x2A, 0x7F, 0x2A, 0x12}, {0x23, 0x13, 0x08, 0x64, 0x62}, {0x36, 0x49, 0x55, 0x22, 0x50}, {0x00, 0x05, 0x03, 0x00, 0x00},
  {0x00, 0x1C, 0x22, 0x41, 0x00}, {0x00, 0x41, 0x22, 0x1C, 0x00}, {0x14, 0x08, 0x3E, 0x08, 0x14}, {0x08, 0x08, 0x3E, 0x08, 0x08},
  {0x00, 0x50, 0x30, 0x00, 0x00}, {0x08, 0x08, 0x08, 0x08, 0x08}, {0x00, 0x60, 0x60, 0x00, 0x00}, {0x20, 0x10, 0x08, 0x04, 0x02},
  {0x3E, 0x51, 0x49, 0x45, 0x3E}, {0x00, 0x42, 0x7F, 0x40, 0x00}, {0x42, 0x61, 0x51, 0x49, 0x46}, {0x21, 0x41, 0x45, 0x4B, 0x31},
  {0x18, 0x14, 0x12, 0x7F, 0x10}, {0x27, 0x45, 0x45, 0x45, 0x39}, {0x3C, 0x4A, 0x49, 0x49, 0x30}, {0x01, 0x71, 0x09, 0x05, 0x03},
  {0x36, 0x49, 0x49, 0x49, 0x36}, {0x06, 0x49, 0x49, 0x29, 0x1E}, {0x00, 0x36, 0x36, 0x00, 0x00}, {0x00, 0x56, 0x36, 0x00, 0x00},
  {0x08, 0x14, 0x22, 0x41, 0x00}, {0x14, 0x14, 0x14, 0x14, 0x14}, {0x00, 0x41, 0x22, 0x14, 0x08}, {0x02, 0x01, 0x51, 0x09, 0x06},
  {0x32, 0x49, 0x79, 0x41, 0x3E}, {0x7E, 0x11, 0x11, 0x11, 0x7E}, {0x7F, 0x49, 0x49, 0x49, 0x36}, {0x3E, 0x41, 0x41, 0x41, 0x22},
  {0x7F, 0x41, 0x41, 0x22, 0x1C}, {0x7F, 0x49, 0x49, 0x49, 0x41}, {0x7F, 0x09, 0x09, 0x09, 0x01}, {0x3E, 0x41, 0x49, 0x49, 0x7A},
  {0x7F, 0x08, 0x08, 0x08, 0x7F}, {0x00, 0x41, 0x7F, 0x41, 0x00}, {0x20, 0x40, 0x41, 0x3F, 0x01}, {0x7F, 0x08, 0x14, 0x22, 0x41},
  {0x7F, 0x40, 0x40, 0x40, 0x40}, {0x7F, 0x02, 0x0C, 0x02, 0x7F}, {0x7F, 0x04, 0x08, 0x10, 0x7F}, {0x3E, 0x41, 0x41, 0x41, 0x3E},
  {0x7F, 0x09, 0x09, 0x09, 0x06}, {0x3E, 0x41, 0x51, 0x21, 0x5E}, {0x7F, 0x09, 0x19, 0x29, 0x46}, {0x46, 0x49, 0x49, 0x49, 0x31},
  {0x01, 0x01, 0x7F, 0x01, 0x01}, {0x3F, 0x40, 0x40, 0x40, 0x3F}, {0x1F, 0x20, 0x40, 0x20, 0x1F}, {0x3F, 0x40, 0x38, 0x40, 0x3F},
  {0x63, 0x14, 0x08, 0x14, 0x63}, {0x07, 0x08, 0x70, 0x08, 0x07}, {0x61, 0x51, 0x49, 0x45, 0x43}, {0x00, 0x7F, 0x41, 0x41, 0x00},
  {0x02, 0x04, 0x08, 0x10, 0x20}, {0x00, 0x41, 0x41, 0x7F, 0x00}, {0x04, 0x02, 0x01, 0x02, 0x04}, {0x40, 0x40, 0x40, 0x40, 0x40},
  {0x00, 0x01, 0x02, 0x04, 0x00}, {0x20, 0x54, 0x54, 0x54, 0x78}, {0x7F, 0x48, 0x44, 0x44, 0x38}, {0x38, 0x44, 0x44, 0x44, 0x20},
  {0x38, 0x44, 0x44, 0x48, 0x7F}, {0x38, 0x54, 0x54, 0x54, 0x18}, {0x08, 0x7E, 0x09, 0x01, 0x02}, {0x0C, 0x52, 0x52, 0x52, 0x3E},
  {0x7F, 0x08, 0x04, 0x04, 0x78}, {0x00, 0x44, 0x7D, 0x40, 0x00}, {0x20, 0x40, 0x44, 0x3D, 0x00}, {0x7F, 0x10, 0x28, 0x44, 0x00},
  {0x00, 0x41, 0x7F, 0x40, 0x00}, {0x7C, 0x04, 0x18, 0x04, 0x78}, {0x7C, 0x08, 0x04, 0x04, 0x78}, {0x38, 0x44, 0x44, 0x44, 0x38},
  {0x7C, 0x14, 0x14, 0x14, 0x08}, {0x08, 0x14, 0x14, 0x18, 0x7C}, {0x7C, 0x08, 0x04, 0x04, 0x08}, {0x48, 0x54, 0x54, 0x54, 0x20},
  {0x04, 0x3F, 0x44, 0x40, 0x20}, {0x3C, 0x40, 0x40, 0x20, 0x7C}, {0x1C, 0x20, 0x40, 0x20, 0x1C}, {0x3C, 0x40, 0x30, 0x40, 0x3C},
  {0x44, 0x28, 0x10, 0x28, 0x44}, {0x0C, 0x50, 0x50, 0x50, 0x3C}, {0x44, 0x64, 0x54, 0x4C, 0x44}
};

// SSD1306 Commands
#define SSD1306_SETCONTRAST 0x81
#define SSD1306_DISPLAYALLON_RESUME 0xA4
#define SSD1306_DISPLAYALLON 0xA5
#define SSD1306_NORMALDISPLAY 0xA6
#define SSD1306_INVERTDISPLAY 0xA7
#define SSD1306_DISPLAYOFF 0xAE
#define SSD1306_DISPLAYON 0xAF
#define SSD1306_SETDISPLAYOFFSET 0xD3
#define SSD1306_SETCOMPINS 0xDA
#define SSD1306_SETVCOMDETECT 0xDB
#define SSD1306_SETDISPLAYCLOCKDIV 0xD5
#define SSD1306_SETPRECHARGE 0xD9
#define SSD1306_SETMULTIPLEX 0xA8
#define SSD1306_SETLOWCOLUMN 0x00
#define SSD1306_SETHIGHCOLUMN 0x10
#define SSD1306_SETSTARTLINE 0x40
#define SSD1306_MEMORYMODE 0x20
#define SSD1306_COLUMNADDR 0x21
#define SSD1306_PAGEADDR 0x22
#define SSD1306_COMSCANINC 0xC0
#define SSD1306_COMSCANDEC 0xC8
#define SSD1306_SEGREMAP 0xA0
#define SSD1306_CHARGEPUMP 0x8D
#define SSD1306_EXTERNALVCC 0x01
#define SSD1306_SWITCHCAPVCC 0x02

// Scrolling commands
#define SSD1306_ACTIVATE_SCROLL 0x2F
#define SSD1306_DEACTIVATE_SCROLL 0x2E
#define SSD1306_SET_VERTICAL_SCROLL_AREA 0xA3
#define SSD1306_RIGHT_HORIZONTAL_SCROLL 0x26
#define SSD1306_LEFT_HORIZONTAL_SCROLL 0x27
#define SSD1306_VERTICAL_AND_RIGHT_HORIZONTAL_SCROLL 0x29
#define SSD1306_VERTICAL_AND_LEFT_HORIZONTAL_SCROLL 0x2A

class OLED {
private:
  uint8_t _addr;
  uint8_t _width;
  uint8_t _height;
  uint8_t* _buffer;
  bool _externalVcc;

  void sendCommand(uint8_t cmd);
  void sendData(uint8_t* data, size_t size);

public:
  OLED(uint8_t addr = 0x3C, uint8_t width = 128, uint8_t height = 64);
  ~OLED();

  bool begin(bool externalVcc = false);
  void clearDisplay();
  void display();
  void invertDisplay(bool invert);
  void dim(bool dim);

  // Drawing functions
  void drawPixel(int16_t x, int16_t y, bool color = true);
  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color = true);
  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, bool color = true);
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, bool color = true);
  void drawCircle(int16_t x0, int16_t y0, int16_t r, bool color = true);
  void fillCircle(int16_t x0, int16_t y0, int16_t r, bool color = true);

  // Text functions
  void setCursor(int16_t x, int16_t y);
  void setTextSize(uint8_t size);
  void setTextColor(bool color);
  void print(const char* text);
  void print(const String& text) { print(text.c_str()); }
  void println(const char* text);
  void println(const String& text) { println(text.c_str()); }
  void print(int value);
  void print(unsigned int value);
  void print(long value);
  void print(unsigned long value);
  void print(float value, int decimals = 2);
  void println(int value);
  void println(unsigned int value);
  void println(long value);
  void println(unsigned long value);
  void println(float value, int decimals = 2);

  // Scrolling
  void startScrollRight(uint8_t start, uint8_t stop);
  void startScrollLeft(uint8_t start, uint8_t stop);
  void stopScroll();

  // Getters
  uint8_t width() const { return _width; }
  uint8_t height() const { return _height; }
  uint8_t* getBuffer() { return _buffer; }

private:
  int16_t _cursorX = 0;
  int16_t _cursorY = 0;
  uint8_t _textSize = 1;
  bool _textColor = true;

  void drawChar(int16_t x, int16_t y, unsigned char c, bool color, uint8_t size);
};

// Inline implementations
inline OLED::OLED(uint8_t addr, uint8_t width, uint8_t height)
  : _addr(addr), _width(width), _height(height), _externalVcc(false) {
  _buffer = new uint8_t[_width * _height / 8];
}

inline OLED::~OLED() {
  delete[] _buffer;
}

inline void OLED::sendCommand(uint8_t cmd) {
  Wire.beginTransmission(_addr);
  Wire.write(0x00);
  Wire.write(cmd);
  Wire.endTransmission();
}

inline void OLED::sendData(uint8_t* data, size_t size) {
  for (size_t i = 0; i < size; i += 16) {
    Wire.beginTransmission(_addr);
    Wire.write(0x40);
    size_t chunk = (size - i < 16) ? (size - i) : 16;
    Wire.write(data + i, chunk);
    Wire.endTransmission();
  }
}

inline bool OLED::begin(bool externalVcc) {
  Wire.begin();
  _externalVcc = externalVcc;
  sendCommand(SSD1306_DISPLAYOFF);
  sendCommand(SSD1306_SETDISPLAYCLOCKDIV);
  sendCommand(0x80);
  sendCommand(SSD1306_SETMULTIPLEX);
  sendCommand(_height - 1);
  sendCommand(SSD1306_SETDISPLAYOFFSET);
  sendCommand(0x00);
  sendCommand(SSD1306_SETSTARTLINE | 0x0);
  sendCommand(SSD1306_CHARGEPUMP);
  sendCommand(_externalVcc ? 0x10 : 0x14);
  sendCommand(SSD1306_MEMORYMODE);
  sendCommand(0x00);
  sendCommand(SSD1306_SEGREMAP | 0x1);
  sendCommand(SSD1306_COMSCANDEC);
  if (_height == 64) {
    sendCommand(SSD1306_SETCOMPINS);
    sendCommand(0x12);
    sendCommand(SSD1306_SETCONTRAST);
    sendCommand(_externalVcc ? 0x9F : 0xCF);
  } else if (_height == 32) {
    sendCommand(SSD1306_SETCOMPINS);
    sendCommand(0x02);
    sendCommand(SSD1306_SETCONTRAST);
    sendCommand(0x8F);
  }
  sendCommand(SSD1306_SETPRECHARGE);
  sendCommand(_externalVcc ? 0x22 : 0xF1);
  sendCommand(SSD1306_SETVCOMDETECT);
  sendCommand(0x40);
  sendCommand(SSD1306_DISPLAYALLON_RESUME);
  sendCommand(SSD1306_NORMALDISPLAY);
  sendCommand(SSD1306_DEACTIVATE_SCROLL);
  sendCommand(SSD1306_DISPLAYON);
  clearDisplay();
  display();
  return true;
}

inline void OLED::clearDisplay() {
  memset(_buffer, 0, _width * _height / 8);
}

inline void OLED::display() {
  sendCommand(SSD1306_COLUMNADDR);
  sendCommand(0);
  sendCommand(_width - 1);
  sendCommand(SSD1306_PAGEADDR);
  sendCommand(0);
  sendCommand((_height / 8) - 1);
  sendData(_buffer, _width * _height / 8);
}

inline void OLED::invertDisplay(bool invert) {
  sendCommand(invert ? SSD1306_INVERTDISPLAY : SSD1306_NORMALDISPLAY);
}

inline void OLED::dim(bool dim) {
  sendCommand(SSD1306_SETCONTRAST);
  sendCommand(dim ? 0 : (_externalVcc ? 0x9F : 0xCF));
}

inline void OLED::drawPixel(int16_t x, int16_t y, bool color) {
  if ((x < 0) || (x >= _width) || (y < 0) || (y >= _height)) {
    return;
  }
  if (color) {
    _buffer[x + (y / 8) * _width] |= (1 << (y & 7));
  } else {
    _buffer[x + (y / 8) * _width] &= ~(1 << (y & 7));
  }
}

inline void OLED::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color) {
  int16_t steep = abs(y1 - y0) > abs(x1 - x0);
  if (steep) {
    int16_t t = x0;
    x0 = y0;
    y0 = t;
    t = x1;
    x1 = y1;
    y1 = t;
  }
  if (x0 > x1) {
    int16_t t = x0;
    x0 = x1;
    x1 = t;
    t = y0;
    y0 = y1;
    y1 = t;
  }
  int16_t dx = x1 - x0;
  int16_t dy = abs(y1 - y0);
  int16_t err = dx / 2;
  int16_t ystep = (y0 < y1) ? 1 : -1;

  for (; x0 <= x1; x0++) {
    if (steep) {
      drawPixel(y0, x0, color);
    } else {
      drawPixel(x0, y0, color);
    }
    err -= dy;
    if (err < 0) {
      y0 += ystep;
       err += dx;
    }
  }
}

inline void OLED::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, bool color) {
  drawLine(x, y, x + w - 1, y, color);
  drawLine(x + w - 1, y, x + w - 1, y + h - 1, color);
  drawLine(x + w - 1, y + h - 1, x, y + h - 1, color);
  drawLine(x, y + h - 1, x, y, color);
}

inline void OLED::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, bool color) {
  for (int16_t i = x; i < x + w; i++) {
    for (int16_t j = y; j < y + h; j++) {
      drawPixel(i, j, color);
    }
  }
}

inline void OLED::drawCircle(int16_t x0, int16_t y0, int16_t r, bool color) {
  int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r;
  drawPixel(x0, y0 + r, color);
  drawPixel(x0, y0 - r, color);
  drawPixel(x0 + r, y0, color);
  drawPixel(x0 - r, y0, color);
  while (x < y) {
    if (f >= 0) {
      y--;
      ddF_y += 2;
      f += ddF_y;
    }
    x++;
    ddF_x += 2;
    f += ddF_x;
    drawPixel(x0 + x, y0 + y, color);
    drawPixel(x0 - x, y0 + y, color);
    drawPixel(x0 + x, y0 - y, color);
    drawPixel(x0 - x, y0 - y, color);
    drawPixel(x0 + y, y0 + x, color);
    drawPixel(x0 - y, y0 + x, color);
    drawPixel(x0 + y, y0 - x, color);
    drawPixel(x0 - y, y0 - x, color);
  }
}

inline void OLED::fillCircle(int16_t x0, int16_t y0, int16_t r, bool color) {
  drawLine(x0, y0 - r, x0, y0 + r, color);
  for (int16_t i = 1; i <= r; i++) {
    int16_t h = sqrt(r * r - i * i);
    drawLine(x0 - i, y0 - h, x0 - i, y0 + h, color);
    drawLine(x0 + i, y0 - h, x0 + i, y0 + h, color);
  }
}

inline void OLED::setCursor(int16_t x, int16_t y) {
  _cursorX = x;
  _cursorY = y;
}

inline void OLED::setTextSize(uint8_t size) {
  _textSize = (size > 0) ? size : 1;
}

inline void OLED::setTextColor(bool color) {
  _textColor = color;
}

inline void OLED::drawChar(int16_t x, int16_t y, unsigned char c, bool color, uint8_t size) {
  if (c < 32 || c > 122) {
    return;
  }
  const unsigned char* glyph = font5x7[c - 32];
  for (uint8_t i = 0; i < 5; i++) {
    uint8_t line = glyph[i];
    for (uint8_t j = 0; j < 8; j++, line >>= 1) {
      if (line & 1) {
        if (size == 1) {
          drawPixel(x + i, y + j, color);
        } else {
          fillRect(x + i * size, y + j * size, size, size, color);
        }
      }
    }
  }
}

inline void OLED::print(const char* text) {
  while (*text) {
    if (*text == '\n') {
      _cursorY += 8 * _textSize;
      _cursorX = 0;
    } else if (*text != '\r') {
      drawChar(_cursorX, _cursorY, *text, _textColor, _textSize);
      _cursorX += 6 * _textSize;
      if (_cursorX + 6 * _textSize > _width) {
        _cursorX = 0;
        _cursorY += 8 * _textSize;
      }
    }
    text++;
  }
}

inline void OLED::println(const char* text) {
  print(text);
  _cursorX = 0;
  _cursorY += 8 * _textSize;
}

inline void OLED::print(int value) {
  char buf[12];
  itoa(value, buf, 10);
  print(buf);
}

inline void OLED::print(unsigned int value) {
  char buf[12];
  utoa(value, buf, 10);
  print(buf);
}

inline void OLED::print(long value) {
  char buf[20];
  ltoa(value, buf, 10);
  print(buf);
}

inline void OLED::print(unsigned long value) {
  char buf[20];
  ultoa(value, buf, 10);
  print(buf);
}

inline void OLED::print(float value, int decimals) {
  char buf[32];
  dtostrf(value, 0, decimals, buf);
  print(buf);
}
inline void OLED::println(int value) {
  print(value);
  println("");
}

inline void OLED::println(unsigned int value) {
  print(value);
  println("");
}

inline void OLED::println(long value) {
  print(value);
  println("");
}

inline void OLED::println(unsigned long value) {
  print(value);
  println("");
}

inline void OLED::println(float value, int decimals) {
  print(value, decimals);
  println("");
}

inline void OLED::startScrollRight(uint8_t start, uint8_t stop) {
  sendCommand(SSD1306_RIGHT_HORIZONTAL_SCROLL);
  sendCommand(0x00);
  sendCommand(start);
  sendCommand(0x00);
  sendCommand(stop);
  sendCommand(0x00);
  sendCommand(0xFF);
  sendCommand(SSD1306_ACTIVATE_SCROLL);
}

inline void OLED::startScrollLeft(uint8_t start, uint8_t stop) {
  sendCommand(SSD1306_LEFT_HORIZONTAL_SCROLL);
  sendCommand(0x00);
  sendCommand(start);
  sendCommand(0x00);
  sendCommand(stop);
  sendCommand(0x00);
  sendCommand(0xFF);
  sendCommand(SSD1306_ACTIVATE_SCROLL);
}

inline void OLED::stopScroll() {
  sendCommand(SSD1306_DEACTIVATE_SCROLL);
}
