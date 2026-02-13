#include <Arduino.h>
#include "ModuleSystem/ModuleManager.h"
#include "ModuleSystem/SensorModule.h"
#include "ModuleSystem/DisplayModule.h"
#include "ModuleSystem/ActuatorModule.h"

// Example: Temperature Sensor Module
class TemperatureSensor : public SensorModule {
  public:
    TemperatureSensor(int pin) : _pin(pin) {}

    const char* getName() const override { return "TempSensor"; }
    const char* getUnit() const override { return "°C"; }

    void init() override {
      pinMode(_pin, INPUT);
      Serial.println("Temperature sensor initialized");
    }

    float readValue() override {
      // Simulate reading from analog temperature sensor
      int raw = analogRead(_pin);
      return (raw * 5.0 / 1023.0 - 0.5) * 100.0; // Example conversion
    }

  private:
    int _pin;
};

// Example: LED Display Module
class LEDDisplay : public DisplayModule {
  public:
    LEDDisplay(int pin) : _pin(pin) {}

    const char* getName() const override { return "LEDDisplay"; }

    void init() override {
      pinMode(_pin, OUTPUT);
      Serial.println("LED Display initialized");
    }

    void clear() override {
      digitalWrite(_pin, LOW);
    }

    void print(const char* text) override {
      // Simple: turn LED on if text is not empty
      if (text != nullptr && strlen(text) > 0) {
        digitalWrite(_pin, HIGH);
      } else {
        digitalWrite(_pin, LOW);
      }
    }

    void printAt(int x, int y, const char* text) override {
      print(text); // Simple LED ignores position
    }

    int getWidth() const override { return 1; }
    int getHeight() const override { return 1; }

  private:
    int _pin;
};

// Example: Servo Actuator Module
class ServoActuator : public ActuatorModule {
  public:
    ServoActuator(int pin) : _pin(pin), _currentValue(0) {}

    const char* getName() const override { return "ServoActuator"; }

    void init() override {
      pinMode(_pin, OUTPUT);
      Serial.println("Servo actuator initialized");
    }

    void setValue(float value) override {
      _currentValue = constrain(value, 0.0f, 180.0f);
      // In real implementation, would control servo here
      Serial.print("Servo set to: ");
      Serial.println(_currentValue);
    }

    float getValue() const override { return _currentValue; }
    float getMaxValue() const override { return 180.0f; }

  private:
    int _pin;
    float _currentValue;
};

// Example: Data Logger Module (custom type)
class DataLogger : public Module {
  public:
    const char* getName() const override { return "DataLogger"; }
    const char* getType() const override { return "logger"; }

    void init() override {
      Serial.println("Data logger initialized");
    }

    void receiveData(const char* channel, const void* data, size_t size) override {
      Serial.print("[LOG] Channel: ");
      Serial.print(channel);
      Serial.print(" - Data: ");

      if (strcmp(channel, "temperature") == 0 && size == sizeof(float)) {
        float temp = *(const float*)data;
        Serial.print(temp);
        Serial.println(" °C");
      } else {
        Serial.println("(unknown format)");
      }
    }
};

// Global module manager
ModuleManager moduleManager;

// Module instances
TemperatureSensor tempSensor(A0);
LEDDisplay ledDisplay(LED_BUILTIN);
ServoActuator servo(9);
DataLogger logger;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== Module System Demo ===\n");

  // Register modules
  moduleManager.registerModule(&tempSensor);
  moduleManager.registerModule(&ledDisplay);
  moduleManager.registerModule(&servo);
  moduleManager.registerModule(&logger);

  // List all registered modules
  moduleManager.listModules();
  Serial.println();

  // Configure temperature sensor
  tempSensor.setReadInterval(2000); // Read every 2 seconds
}

void loop() {
  // Update all modules
  moduleManager.updateAll();

  // Read temperature and broadcast to other modules
  float temp = tempSensor.getLastValue();
  moduleManager.broadcast("temperature", &temp, sizeof(temp));

  // Control display based on temperature
  DisplayModule* display = (DisplayModule*)moduleManager.getModuleByType("display");
  if (display != nullptr) {
    if (temp > 25.0f) {
      display->print("HOT");
    } else {
      display->clear();
    }
  }

  // Control servo based on temperature (0-50°C mapped to 0-180°)
  ActuatorModule* actuator = (ActuatorModule*)moduleManager.getModuleByType("actuator");
  if (actuator != nullptr) {
    float servoAngle = map(temp * 10, 0, 500, 0, 180);
    actuator->setValue(servoAngle);
  }

  // Find module by name
  Module* sensor = moduleManager.getModule("TempSensor");
  if (sensor != nullptr) {
    Serial.print("Found sensor: ");
    Serial.println(sensor->getName());
  }

  delay(100);
}
