#ifndef ESP_SLEEPY_TOGGLE_H
#define ESP_SLEEPY_TOGGLE_H

#include <Arduino.h>
#include "esp_sleep.h"

class ESPSleepyToggle {
  public:
    // Constructor
    ESPSleepyToggle(int buttonPin, int powerPin, unsigned long longPressTime = 3000, bool enableSerial = false);
    
    // Initialize the library (call in setup())
    void begin();
    
    // Main loop function (call in loop())
    bool update();
    
    // Get the current deep awake state
    bool isDeepAwake();
    
    // Manually put device to sleep
    void goToSleep();
    
    // Print wakeup reason (only if serial is enabled)
    void printWakeupReason();
    
  private:
    // Pin definitions
    int _buttonPin;
    int _powerPin;
    
    // Timing
    unsigned long _longPressTime;
    unsigned long _buttonPressStart;
    
    // State variables
    bool _justWokeFromSleep;
    bool _buttonBeingPressed;
    bool _deepAwake;
    bool _debugEnabled;
    
    // Internal methods
    void _serialPrint(const char* message);
    void _serialPrintln(const char* message);
};

#endif