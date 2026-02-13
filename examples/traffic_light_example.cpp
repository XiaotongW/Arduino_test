#include <Arduino.h>
#include "ModuleSystem/ModuleManager.h"
#include "ModuleSystem/TrafficLightModule.h"

// Custom traffic light with logging
class VerboseTrafficLightModule : public TrafficLightModule {
  public:
    VerboseTrafficLightModule(const char* name, int redPin, int yellowPin, int greenPin)
      : TrafficLightModule(name, redPin, yellowPin, greenPin) {}

  protected:
    void onStateChange(State newState) override {
      Serial.print(getName());
      Serial.print(" changed to: ");
      Serial.println(getStateName());

      // Broadcast state change to other modules
      char channel[32];
      snprintf(channel, sizeof(channel), "traffic_%s", getName());
      int state = (int)newState;
      sendData(channel, &state, sizeof(state));
    }
};

// Global module manager
ModuleManager moduleManager;

// Traffic light module (R=8, Y=9, G=10)
VerboseTrafficLightModule trafficLight("Main", 8, 9, 10);

void printMenu() {
  Serial.println("\n=== Traffic Light Control ===");
  Serial.println("1 - Set RED");
  Serial.println("2 - Set RED+YELLOW");
  Serial.println("3 - Set GREEN");
  Serial.println("4 - Set YELLOW");
  Serial.println("5 - Enable AUTO mode");
  Serial.println("6 - Disable AUTO mode");
  Serial.println("7 - Turn off all LEDs");
  Serial.println("8 - Test each LED");
  Serial.println("9 - Show current state");
  Serial.println("m - Show this menu");
  Serial.println("============================\n");
}

void testLEDs() {
  Serial.println("\nTesting LEDs...");

  Serial.println("RED on");
  trafficLight.setRed(true);
  delay(1000);
  trafficLight.setRed(false);

  Serial.println("YELLOW on");
  trafficLight.setYellow(true);
  delay(1000);
  trafficLight.setYellow(false);

  Serial.println("GREEN on");
  trafficLight.setGreen(true);
  delay(1000);
  trafficLight.setGreen(false);

  Serial.println("Test complete\n");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== Traffic Light Module Demo ===");
  Serial.println("Red=Pin 8, Yellow=Pin 9, Green=Pin 10\n");

  // Register traffic light module
  moduleManager.registerModule(&trafficLight);

  // Configure timing (optional)
  trafficLight.setRedDuration(5000);        // 5 seconds
  trafficLight.setRedYellowDuration(2000);  // 2 seconds
  trafficLight.setGreenDuration(5000);      // 5 seconds
  trafficLight.setYellowDuration(2000);     // 2 seconds

  printMenu();
}

void loop() {
  // Update all modules (handles auto mode timing)
  moduleManager.updateAll();

  // Handle serial commands
  if (Serial.available() > 0) {
    char command = Serial.read();

    switch (command) {
      case '1':
        trafficLight.disableAutoMode();
        trafficLight.setState(TrafficLightModule::RED);
        break;

      case '2':
        trafficLight.disableAutoMode();
        trafficLight.setState(TrafficLightModule::RED_YELLOW);
        break;

      case '3':
        trafficLight.disableAutoMode();
        trafficLight.setState(TrafficLightModule::GREEN);
        break;

      case '4':
        trafficLight.disableAutoMode();
        trafficLight.setState(TrafficLightModule::YELLOW);
        break;

      case '5':
        Serial.println("AUTO mode enabled");
        trafficLight.enableAutoMode();
        break;

      case '6':
        Serial.println("AUTO mode disabled");
        trafficLight.disableAutoMode();
        break;

      case '7':
        trafficLight.disableAutoMode();
        trafficLight.turnOffAll();
        Serial.println("All LEDs off");
        break;

      case '8':
        trafficLight.disableAutoMode();
        testLEDs();
        break;

      case '9':
        Serial.print("Current state: ");
        Serial.print(trafficLight.getStateName());
        Serial.print(" (AUTO mode: ");
        Serial.print(trafficLight.isAutoMode() == true ? "ON" : "OFF");
        Serial.println(")");
        break;

      case 'm':
      case 'M':
        printMenu();
        break;
    }
  }

  delay(10);
}
