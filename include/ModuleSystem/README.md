# Module System

A flexible, extensible module system for Arduino that allows you to create and manage custom hardware and software modules.

## Architecture

### Core Components

1. **Module** - Base class for all modules
   - Lifecycle methods: `init()`, `update()`, `cleanup()`
   - Identification: `getName()`, `getType()`, `getVersion()`
   - State management: `enable()`, `disable()`, `isEnabled()`
   - Communication: `sendData()`, `receiveData()`

2. **ModuleManager** - Central registry and coordinator
   - Module registration and lookup
   - Lifecycle management
   - Inter-module communication via broadcast
   - Module statistics and listing

### Predefined Module Types

- **SensorModule** - For reading sensor data
- **DisplayModule** - For output displays
- **CommunicationModule** - For WiFi, Bluetooth, Serial, etc.
- **ActuatorModule** - For motors, servos, relays, etc.

## Usage

### 1. Creating a Custom Module

```cpp
class MyCustomSensor : public SensorModule {
  public:
    const char* getName() const override { return "MyCustomSensor"; }

    void init() override {
      // Initialize hardware
    }

    float readValue() override {
      // Read and return sensor value
      return analogRead(A0);
    }

    const char* getUnit() const override { return "units"; }
};
```

### 2. Registering Modules

```cpp
ModuleManager moduleManager;
MyCustomSensor sensor;

void setup() {
  moduleManager.registerModule(&sensor);
  // Module is automatically initialized
}
```

### 3. Using Modules

```cpp
void loop() {
  // Update all modules
  moduleManager.updateAll();

  // Find specific module
  Module* module = moduleManager.getModule("MyCustomSensor");

  // Find by type
  SensorModule* sensor = (SensorModule*)moduleManager.getModuleByType("sensor");
  float value = sensor->readValue();

  // Broadcast data to all modules
  moduleManager.broadcast("data_channel", &value, sizeof(value));
}
```

## Features

- **Type-safe base classes** for common module types
- **Dynamic module registration** up to 16 modules
- **Inter-module communication** via broadcast channels
- **Lifecycle management** with init/update/cleanup
- **Module discovery** by name or type
- **Enable/disable** modules at runtime
- **Configuration system** with key-value pairs
- **Version tracking** for modules

## Creating New Module Types

Extend the `Module` base class:

```cpp
class CustomModule : public Module {
  public:
    const char* getName() const override { return "CustomName"; }
    const char* getType() const override { return "custom_type"; }

    void init() override {
      // Initialization code
    }

    void update() override {
      // Called every loop iteration
    }

    void receiveData(const char* channel, const void* data, size_t size) override {
      // Handle broadcast messages
    }
};
```

## Best Practices

1. **Keep modules independent** - Each module should be self-contained
2. **Use broadcast for communication** - Avoid direct module dependencies
3. **Initialize in init()** - Don't do heavy initialization in constructors
4. **Check enabled state** - Modules can be disabled at runtime
5. **Use appropriate base class** - Extend SensorModule, DisplayModule, etc. when possible
6. **Implement cleanup()** - Release resources properly

## Example Projects

See `examples/module_system_example.cpp` for a complete working example with:
- Temperature sensor module
- LED display module
- Servo actuator module
- Data logger module
- Inter-module communication

## Limitations

- Maximum 16 modules (configurable in ModuleManager)
- No dynamic memory allocation (uses fixed-size array)
- Broadcast is synchronous (blocks during delivery)
- No built-in serialization (use simple data structures or implement custom protocol)
