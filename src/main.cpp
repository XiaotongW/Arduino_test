#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include "OLED/OLED.h"
#include <Adafruit_BMP280.h>

// Create sensors
OLED display(0x3C, 128, 64);
Adafruit_BMP280 bmp;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

  Wire.begin();

  // Initialize OLED
  if (!display.begin()) {
    // failed to initialize OLED
    while(1) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(100);
      digitalWrite(LED_BUILTIN, LOW);
      delay(100);
    }
  }

  // Initialize BMP280
  if (!bmp.begin(0x76)) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(true);
    display.setCursor(0, 0);
    display.println("BMP280 Error!");
    display.display();
    while(1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(true);
  display.setCursor(0, 0);
  display.println("Weather Station");
  display.println("Ready!");
  display.display();
  delay(2000);
}

void loop() {
  // Get BMP280 readings
  float temp = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100.0;

  // Update OLED display
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(true);

  // Title
  display.setCursor(0, 0);
  display.println("Weather Station");
  display.println("===============");
  display.println("");

  // Temperature
  display.println("Temp: ");
  display.print(temp, 1);
  display.println(" C");

  // Pressure
  display.println("Pressure: ");
  display.print(pressure, 1);
  display.println(" hPa");

  display.display();

  // Serial output
  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C | Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  delay(1000);
}
