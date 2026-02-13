#include <Arduino.h>
#include "ModuleSystem/ModuleManager.h"
#include "ModuleSystem/DigitalInputModule.h"
#include "ModuleSystem/AnalogInputModule.h"

// Custom button module with callback
class ButtonModule : public DebouncedDigitalInputModule {
  public:
    ButtonModule(int pin, const char* name)
      : DebouncedDigitalInputModule(pin, 50), _name(name) {}

    const char* getName() const override { return _name; }

  protected:
    void onRising() override {
      Serial.print(_name);
      Serial.println(" pressed!");
    }

    void onFalling() override {
      Serial.print(_name);
      Serial.println(" released!");
    }

  private:
    const char* _name;
};

// Custom potentiometer module
class PotentiometerModule : public SmoothedAnalogInputModule {
  public:
    PotentiometerModule(int pin, const char* name)
      : SmoothedAnalogInputModule(pin, 10), _name(name) {}

    const char* getName() const override { return _name; }

    void update() override {
      float oldValue = getNormalized();
      SmoothedAnalogInputModule::update();
      float newValue = getNormalized();

      // Broadcast if changed significantly (more than 1%)
      if (abs(newValue - oldValue) > 0.01f) {
        // Send normalized value (0.0-1.0)
        char channel[32];
        snprintf(channel, sizeof(channel), "pot_%s", _name);

        float value = getNormalized();
        sendData(channel, &value, sizeof(value));
      }
    }

  private:
    const char* _name;
};

// LED output module that responds to input changes
class LEDOutputModule : public Module {
  public:
    LEDOutputModule(int pin, const char* name)
      : _pin(pin), _name(name), _brightness(0) {}

    const char* getName() const override { return _name; }
    const char* getType() const override { return "led_output"; }

    void init() override {
      pinMode(_pin, OUTPUT);
      analogWrite(_pin, 0);
    }

    void receiveData(const char* channel, const void* data, size_t size) override {
      // Listen for potentiometer data
      if (strncmp(channel, "pot_", 4) == 0 && size == sizeof(float)) {
        float value = *(const float*)data;
        _brightness = (int)(value * 255);
        analogWrite(_pin, _brightness);

        Serial.print("LED ");
        Serial.print(_name);
        Serial.print(" brightness: ");
        Serial.println(_brightness);
      }
    }

  private:
    int _pin;
    const char* _name;
    int _brightness;
};

// Global module manager
ModuleManager moduleManager;

// Module instances
ButtonModule button1(2, "Button1");
ButtonModule button2(3, "Button2");
PotentiometerModule pot1(A0, "Volume");
PotentiometerModule pot2(A1, "Speed");
LEDOutputModule led1(9, "LED1");
LEDOutputModule led2(10, "LED2");

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== Input Module System Demo ===\n");

  // Register all modules
  moduleManager.registerModule(&button1);
  moduleManager.registerModule(&button2);
  moduleManager.registerModule(&pot1);
  moduleManager.registerModule(&pot2);
  moduleManager.registerModule(&led1);
  moduleManager.registerModule(&led2);

  // List registered modules
  moduleManager.listModules();
  Serial.println();

  Serial.println("Instructions:");
  Serial.println("- Press buttons on pins 2 and 3");
  Serial.println("- Turn potentiometers on A0 (controls LED pin 9) and A1 (controls LED pin 10)");
  Serial.println();
}

void loop() {
  // Update all modules - buttons, potentiometers, LEDs
  moduleManager.updateAll();

  // Query digital input states directly
  DigitalInputModule* btn1 = (DigitalInputModule*)moduleManager.getModule("Button1");
  if (btn1 != nullptr && btn1->isHigh()) {
    // Button is pressed
  }

  // Query analog input values directly
  AnalogInputModule* potVol = (AnalogInputModule*)moduleManager.getModule("Volume");
  if (potVol != nullptr) {
    float voltage = potVol->getVoltage();
    int percentage = (int)(potVol->getNormalized() * 100);

    // Print every 2 seconds
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 2000) {
      lastPrint = millis();
      Serial.print("Volume pot: ");
      Serial.print(voltage, 2);
      Serial.print("V (");
      Serial.print(percentage);
      Serial.println("%)");
    }
  }

  delay(10);
}
