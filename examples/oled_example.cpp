/**
 * OLED Display Example
 *
 * This example demonstrates usage of the OLED library (SSD1306)
 *
 * Hardware Setup:
 * - SSD1306 OLED Display (128x64 or 128x32)
 *   VCC -> 3.3V or 5V (check your module)
 *   GND -> GND
 *   SCL -> SCL (A5 on Uno)
 *   SDA -> SDA (A4 on Uno)
 *
 * Common I2C addresses: 0x3C or 0x3D
 */

#include <Arduino.h>
#include "OLED/OLED.h"

// Create OLED object
// Parameters: I2C address (0x3C or 0x3D), width, height
OLED display(0x3C, 128, 64);

void setup() {
  Serial.begin(115200);
  Serial.println("OLED Example Starting...");

  // Initialize OLED
  if (!display.begin()) {
    Serial.println("OLED initialization failed!");
    while (1);
  }

  Serial.println("OLED initialized");

  // Example 1: Simple text
  Serial.println("Example 1: Text display");
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(true);
  display.setCursor(0, 0);
  display.println("Hello, OLED!");
  display.println("Arduino Uno R4");
  display.display();
  delay(2000);

  // Example 2: Different text sizes
  Serial.println("Example 2: Text sizes");
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Size 1");
  display.setTextSize(2);
  display.println("Size 2");
  display.display();
  delay(2000);

  // Example 3: Numbers
  Serial.println("Example 3: Numbers");
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Integer: ");
  display.println(42);
  display.print("Float: ");
  display.println(3.14159, 2);
  display.display();
  delay(2000);

  // Example 4: Drawing pixels
  Serial.println("Example 4: Pixels");
  display.clearDisplay();
  for (int i = 0; i < 20; i++) {
    display.drawPixel(random(128), random(64), true);
  }
  display.display();
  delay(2000);

  // Example 5: Lines
  Serial.println("Example 5: Lines");
  display.clearDisplay();
  display.drawLine(0, 0, 127, 63, true);
  display.drawLine(127, 0, 0, 63, true);
  display.drawLine(0, 31, 127, 31, true);
  display.drawLine(63, 0, 63, 63, true);
  display.display();
  delay(2000);

  // Example 6: Rectangles
  Serial.println("Example 6: Rectangles");
  display.clearDisplay();
  display.drawRect(10, 10, 40, 30, true);
  display.fillRect(60, 10, 40, 30, true);
  display.display();
  delay(2000);

  // Example 7: Circles
  Serial.println("Example 7: Circles");
  display.clearDisplay();
  display.drawCircle(32, 32, 20, true);
  display.fillCircle(96, 32, 20, true);
  display.display();
  delay(2000);

  // Example 8: Complex graphics
  Serial.println("Example 8: Complex graphics");
  display.clearDisplay();
  display.drawRect(0, 0, 128, 64, true);
  display.fillCircle(64, 32, 15, true);
  display.setTextSize(1);
  display.setTextColor(false);
  display.setCursor(48, 28);
  display.print("OLED");
  display.display();
  delay(2000);

  // Example 9: Scrolling text
  Serial.println("Example 9: Scrolling");
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(true);
  display.setCursor(0, 20);
  display.println("Scrolling");
  display.display();
  delay(1000);
  display.startScrollRight(0, 7);
  delay(3000);
  display.stopScroll();
  delay(1000);
  display.startScrollLeft(0, 7);
  delay(3000);
  display.stopScroll();

  // Example 10: Invert display
  Serial.println("Example 10: Invert");
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(10, 20);
  display.print("INVERTED");
  display.display();
  for (int i = 0; i < 3; i++) {
    display.invertDisplay(true);
    delay(500);
    display.invertDisplay(false);
    delay(500);
  }

  // Example 11: Animation
  Serial.println("Example 11: Animation");
  for (int i = 0; i < 64; i++) {
    display.clearDisplay();
    display.fillCircle(i * 2, 32, 10, true);
    display.display();
    delay(50);
  }

  Serial.println("All examples completed!");
  Serial.println("Entering loop mode...");
}

void loop() {
  // Display runtime information
  static unsigned long lastUpdate = 0;

  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();

    display.clearDisplay();

    // Title
    display.setTextSize(1);
    display.setTextColor(true);
    display.setCursor(0, 0);
    display.println("Arduino OLED");

    // Uptime
    unsigned long seconds = millis() / 1000;
    unsigned long minutes = seconds / 60;
    unsigned long hours = minutes / 60;
    seconds = seconds % 60;
    minutes = minutes % 60;

    display.print("Uptime: ");
    if (hours < 10) display.print("0");
    display.print(hours);
    display.print(":");
    if (minutes < 10) display.print("0");
    display.print(minutes);
    display.print(":");
    if (seconds < 10) display.print("0");
    display.println(seconds);

    // Millis counter
    display.print("Millis: ");
    display.println(millis());

    // Simple animation - moving bar
    static int barPos = 0;
    display.drawRect(0, 40, 128, 10, true);
    display.fillRect(2, 42, barPos, 6, true);
    barPos = (barPos + 2) % 124;

    // Update display
    display.display();
  }
}
