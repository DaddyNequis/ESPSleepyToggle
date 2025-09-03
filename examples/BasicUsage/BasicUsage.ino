#include "ESPSleepyToggle.h"

// Create an instance of the library
// ESPSleepyToggle(buttonPin, longPressTime, powerPin)
// powerPin is optional (-1 means no power pin)
ESPSleepyToggle sleepyToggle(4, 3000, 0);  // With power pin
// ESPSleepyToggle sleepyToggle(4, 3000);   // Without power pin

void setup() {
  // Initialize the library
  sleepyToggle.begin();
  
  // Enable debug output (optional)
  sleepyToggle.debug(true);
  
  // Optional: Print wakeup reason
  sleepyToggle.printWakeupReason();
}

void loop() {
  // Update the library and get the deep awake state
  bool isAwake = sleepyToggle.update();
  
  // Your main code here - only runs when device is "deep awake"
  if (isAwake) {
    // Do your main program logic here
    // This code will only run when the device is properly awake
    
    // You can also check the state directly:
    // if (sleepyToggle.isDeepAwake()) {
    //   // Your code here
    // }
  }
  
  delay(100);
}