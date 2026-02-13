/**
 * LCD Example - Demonstrates usage of the LCD class with various effects
 *
 * This example shows:
 * - Basic LCD initialization and text display
 * - Using built-in effects (Static, Flash, Scroll)
 * - Cursor and backlight control
 * - Custom character creation
 * - Multiple display modes
 */

#include <Arduino.h>
#include "LCD/LCD.h"
#include "LCD/Effects.h"

// Create LCD object
// Parameters: I2C address, columns, rows
// Common I2C addresses: 0x27 or 0x3F
LCD lcd(0x27, 16, 2);

// Create effect objects
StaticEffect staticEffect;
FlashEffect flashEffect(500, 5);  // 500ms interval, 5 flashes
ProgressiveEffect progressiveEffect(200);  // 200ms interval between characters

void setup() {
  Serial.begin(115200);
  Serial.println("LCD Example Starting...");

  // Initialize LCD
  lcd.init();

  // Example 1: Simple static text
  Serial.println("Example 1: Static text");
  lcd.clearScreen();
  lcd.printAt(0, 0, "Hello, World!");
  lcd.printAt(0, 1, "LCD Example");
  delay(3000);

  // Example 2: Using setText and print with default effect
  Serial.println("Example 2: Using print()");
  lcd.setText("Arduino LCD");
  lcd.print("Arduino LCD");
  delay(3000);

  // Example 3: Flash effect
  Serial.println("Example 3: Flash effect");
  lcd.clearScreen();
  lcd.setText("Flashing!");
  lcd.startEffect(&flashEffect, 500);

  // Let the effect run for a few seconds via tick()
  unsigned long flashStart = millis();
  while (millis() - flashStart < 6000) {
    lcd.tick();
    delay(10);
  }
  lcd.stopEffect();
  delay(1000);

  // Example 4: Progressive effect (types out character by character)
  Serial.println("Example 4: Progressive effect");
  lcd.clearScreen();
  lcd.setText("Hello Arduino!");
  lcd.startEffect(&progressiveEffect, 200);

  // Let it run for 10 seconds
  unsigned long progressStart = millis();
  while (millis() - progressStart < 10000) {
    lcd.tick();
    delay(10);
  }
  lcd.stopEffect();

  // Example 5: Cursor control
  Serial.println("Example 5: Cursor control");
  lcd.clearScreen();
  lcd.printAt(0, 0, "Cursor demo");
  lcd.setCursor(0, 1);
  lcd.enableCursor();
  lcd.cursorBlink();
  delay(3000);
  lcd.disableCursor();
  lcd.disableCursorBlink();

  // Example 6: Backlight control
  Serial.println("Example 6: Backlight control");
  lcd.clearScreen();
  lcd.printAt(0, 0, "Backlight test");
  delay(1000);

  for (int i = 0; i < 3; i++) {
    lcd.noBacklight();
    delay(500);
    lcd.backlight();
    delay(500);
  }

  // Example 7: Custom characters
  Serial.println("Example 7: Custom characters");
  lcd.clearScreen();

  // Create a heart symbol
  uint8_t heart[8] = {
    0b00000,
    0b01010,
    0b11111,
    0b11111,
    0b11111,
    0b01110,
    0b00100,
    0b00000
  };

  // Create a smiley face
  uint8_t smiley[8] = {
    0b00000,
    0b01010,
    0b01010,
    0b00000,
    0b10001,
    0b01110,
    0b00000,
    0b00000
  };

  lcd.createChar(0, heart);
  lcd.createChar(1, smiley);

  lcd.printAt(0, 0, "Custom chars:");
  lcd.setCursor(0, 1);
  lcd.printChar(0);  // Print heart
  lcd.printChar(' ');
  lcd.printChar(1);  // Print smiley
  lcd.printChar(' ');
  lcd.printChar(0);  // Print heart again

  delay(3000);

  // Example 8: Displaying numbers and variables
  Serial.println("Example 8: Dynamic data");
  lcd.clearScreen();

  for (int i = 0; i < 10; i++) {
    lcd.setCursor(0, 0);
    lcd.print("Count: ");
    lcd.print(i);
    lcd.printAt(0, 1, "Temperature: ");
    lcd.setCursor(13, 1);
    lcd.print(20 + i);
    lcd.print("C");
    delay(500);
  }

  // Example 9: Scrolling display
  Serial.println("Example 9: Display scrolling");
  lcd.clearScreen();
  lcd.printAt(0, 0, "Scroll ->      ");

  for (int i = 0; i < 8; i++) {
    lcd.scrollTextLeft();
    delay(300);
  }

  delay(1000);

  for (int i = 0; i < 8; i++) {
    lcd.scrollTextRight();
    delay(300);
  }

  // Final message
  lcd.clearScreen();
  lcd.printAt(0, 0, "Examples done!");
  lcd.printAt(0, 1, "Loop starting...");
  delay(2000);
}

void loop() {
  // Display current millis
  lcd.clearScreen();
  lcd.printAt(0, 0, "Uptime (ms):");
  lcd.setCursor(0, 1);
  lcd.print(millis());

  delay(1000);

  // Show a simple animation
  const char* frames[] = {"|", "/", "-", "\\"};
  for (int i = 0; i < 4; i++) {
    lcd.printAt(15, 0, frames[i]);
    delay(250);
  }
}
