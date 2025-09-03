# ESPSleepyToggle
![alt text](image.png)
A button-controlled deep sleep/wake library for ESP32 microcontrollers. Perfect for battery-powered projects that need user-controlled sleep states with confirmation mechanisms.

## Features

- **Button-controlled deep sleep** - Long press to enter deep sleep mode
- **Wake confirmation** - Requires long press after wakeup to prevent accidental wake
- **Power pin management** - Optional power pin control for external components
- **Configurable timing** - Customizable long press duration
- **Debug output** - Optional serial debugging
- **Wakeup reason detection** - Identify what caused the device to wake up
- **ESP32 optimized** - Uses ESP32 deep sleep and GPIO wakeup features

## How It Works

1. **Normal Operation**: Device runs normally when "deep awake"
2. **Sleep Trigger**: Long press button to enter deep sleep
3. **Wake Up**: Button press wakes device from deep sleep
4. **Wake Confirmation**: Must hold button for long press duration to stay awake
5. **Auto Sleep**: If not confirmed, device returns to sleep automatically

## Installation

### Arduino Library Manager
1. Open Arduino IDE
2. Go to Tools > Manage Libraries
3. Search for "ESPSleepyToggle"
4. Click Install

### Manual Installation
1. Download or clone this repository
2. Extract to your Arduino libraries folder (`~/Arduino/libraries/`)
3. Restart Arduino IDE

## Quick Start

```cpp
#include "ESPSleepyToggle.h"

// ESPSleepyToggle(buttonPin, powerPin, longPressTime, enableSerial)
ESPSleepyToggle sleepy(4, 0, 3000, true);

void setup() {
    sleepy.begin();
    sleepy.printWakeupReason();
}

void loop() {
    bool isAwake = sleepy.update();
    
    if (isAwake) {
        // Your main code runs here only when device is "deep awake"
        // This ensures your code doesn't run during sleep transitions
        
        // Your application logic goes here
    }
    
    delay(100);
}
```

## Constructor Parameters

```cpp
ESPSleepyToggle(buttonPin, powerPin, longPressTime, enableSerial)
```

- **buttonPin** (int): GPIO pin connected to button (with pull-up)
- **powerPin** (int): GPIO pin to control external power (optional, set to -1 if unused)
- **longPressTime** (unsigned long): Duration in ms for long press detection (default: 3000)
- **enableSerial** (bool): Enable debug serial output (default: false)

## API Reference

### Core Methods

- **`begin()`** - Initialize the library (call in setup())
- **`update()`** - Main update function (call in loop()) - returns true when deep awake
- **`isDeepAwake()`** - Check if device is in deep awake state
- **`goToSleep()`** - Manually trigger deep sleep
- **`printWakeupReason()`** - Print the reason device woke up (debug only)

### State Management

The library manages three main states:
1. **Deep Awake**: Normal operation, main code runs
2. **Sleep Transition**: Preparing for or confirming wake from sleep
3. **Deep Sleep**: Device in low power mode, waiting for button press

## Wiring

```
ESP32 GPIO Pin ----[Button]---- GND
                      |
                   [10kΩ pullup to 3.3V] (optional, library uses internal pullup)

Optional Power Pin:
ESP32 GPIO Pin ---- External Component Power
```

## Examples

### Basic Usage
```cpp
#include "ESPSleepyToggle.h"

ESPSleepyToggle sleepy(4, 0, 3000, true);

void setup() {
    sleepy.begin();
    sleepy.printWakeupReason();
}

void loop() {
    if (sleepy.update()) {
        // Your code here - only runs when deep awake
        Serial.println("Device is active!");
    }
    delay(100);
}
```

### Without Power Pin
```cpp
// No power pin management
ESPSleepyToggle sleepy(4, -1, 3000, false);
```

### Custom Timing
```cpp
// 5 second long press required
ESPSleepyToggle sleepy(4, 0, 5000, true);
```

## Hardware Requirements

- ESP32 microcontroller
- Push button connected to GPIO pin
- Arduino IDE with ESP32 board support

## Power Consumption

- **Deep Sleep**: ~10μA (ESP32 dependent)
- **Active**: Normal ESP32 power consumption
- **Wake Transition**: Brief higher consumption during GPIO monitoring

## Troubleshooting

- **Device won't wake**: Check button wiring and GPIO pin number
- **Immediate sleep after wake**: Button may not be held long enough during confirmation
- **No debug output**: Ensure `enableSerial` is true and Serial.begin() is called

## License

MIT License - see LICENSE file for details.

## Contributing

1. Fork the repository
2. Create your feature branch
3. Commit your changes
4. Push to the branch
5. Create a Pull Request

## Changelog

### v1.0.0
- Initial release
- Button-controlled deep sleep/wake
- Long press confirmation system
- Power pin management
- ESP32 GPIO wakeup integration

