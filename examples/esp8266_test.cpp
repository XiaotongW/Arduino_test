#include <Arduino.h>

// ESP8266 simple message test
// Connect ESP8266 TX to Arduino RX (Pin 0)
// Connect ESP8266 RX to Arduino TX (Pin 1) with level shifter!
// ESP8266 VCC to 3.3V, GND to GND, CH_PD/EN to 3.3V

bool testBaudRate(long baudRate) {
  Serial1.begin(baudRate);
  delay(100);

  // Clear buffer
  while (Serial1.available() > 0) {
    Serial1.read();
  }

  // Send AT command
  Serial1.println("AT");

  // Wait for response
  unsigned long timeout = millis() + 1000;
  String response = "";

  while (millis() < timeout) {
    if (Serial1.available() > 0) {
      char c = Serial1.read();
      response = response + c;

      if (response.indexOf("OK") >= 0) {
        return true;
      }
    }
  }

  return false;
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("\n=== ESP8266 Hardware Diagnostics ===\n");

  Serial.println("CHECKLIST:");
  Serial.println("1. ESP8266 VCC -> 3.3V (NOT 5V!)");
  Serial.println("2. ESP8266 GND -> Arduino GND");
  Serial.println("3. ESP8266 TX  -> Arduino Pin 0 (RX)");
  Serial.println("4. ESP8266 RX  -> Arduino Pin 1 (TX) via level shifter");
  Serial.println("5. ESP8266 EN  -> 3.3V (MUST be connected!)");
  Serial.println("6. Power LED on ESP8266 should be ON\n");

  Serial.println("Testing baud rates...\n");

  long baudRates[] = {1200, 2400, 4800, 9600, 14400, 19200, 38400, 57600, 74880, 115200, 230400, 460800};
  bool found = false;

  for (int i = 0; i < 12; i = i + 1) {
    Serial.print("Testing ");
    Serial.print(baudRates[i]);
    Serial.print(" baud... ");

    if (testBaudRate(baudRates[i]) == true) {
      Serial.println("SUCCESS!");
      Serial.print("\nESP8266 is using ");
      Serial.print(baudRates[i]);
      Serial.println(" baud");
      Serial.println("================================\n");
      found = true;
      break;
    } else {
      Serial.println("failed");
    }
  }

  if (found == false) {
    Serial.println("\n=== TROUBLESHOOTING ===");
    Serial.println("No response from ESP8266. Common issues:");
    Serial.println("1. EN pin not connected to 3.3V (chip disabled)");
    Serial.println("2. Insufficient power (ESP8266 needs ~300mA)");
    Serial.println("3. TX/RX pins swapped");
    Serial.println("4. Level shifter not working (RX line)");
    Serial.println("5. ESP8266 not powered (check power LED)");
    Serial.println("\nTry: Connect ESP8266 EN pin to 3.3V!");
    Serial.println("\n=== LEVEL SHIFTER TEST ===");
    Serial.println("To verify level shifter:");
    Serial.println("1. Measure voltage on ESP8266 RX pin with multimeter");
    Serial.println("2. Should pulse between 0V and 3.3V (NOT 5V!)");
    Serial.println("3. If 5V detected, level shifter failed - DO NOT POWER ON!");
  }
}

void loop() {
  static unsigned long lastSend = 0;
  unsigned long now = millis();

  // Send 'AT' to ESP8266 every 3 seconds
  if (now - lastSend >= 3000) {
    lastSend = now;

    Serial1.println("AT");
    Serial.println("Sent: AT");
  }

  // Check if ESP8266 sent something back
  if (Serial1.available() > 0) {
    String message = Serial1.readStringUntil('\n');
    message.trim();

    if (message.length() > 0) {
      Serial.print("Received: ");
      Serial.println(message);
    }
  }

  delay(10);
}