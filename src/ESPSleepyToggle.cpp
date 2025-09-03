#include "ESPSleepyToggle.h"

ESPSleepyToggle::ESPSleepyToggle(int buttonPin, int powerPin, unsigned long longPressTime, bool enableSerial) {
  _buttonPin = buttonPin;
  _powerPin = powerPin;
  _longPressTime = longPressTime;
  _serialEnabled = enableSerial;
  
  _justWokeFromSleep = false;
  _buttonPressStart = 0;
  _buttonBeingPressed = false;
  _deepAwake = false;
}

void ESPSleepyToggle::begin() {
  pinMode(_powerPin, OUTPUT);
  digitalWrite(_powerPin, LOW);
  _deepAwake = false;
  
  if (_serialEnabled && !Serial) {
    Serial.begin(115200);
    delay(1000);
  }

  pinMode(_buttonPin, INPUT_PULLUP); // Button with pull-up
  
  // Check if we woke up from deep sleep
  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_GPIO) {
    _serialPrintln("Woke up from GPIO, waiting for long press confirmation...");
    _justWokeFromSleep = true;
  } else {
    _serialPrintln("Normal startup, system running normally");
    digitalWrite(_powerPin, HIGH);
    _deepAwake = true;
  }
}

bool ESPSleepyToggle::update() {
  // --- Long button press handling ---
  if (digitalRead(_buttonPin) == LOW && _justWokeFromSleep == false) { // Button pressed
    if (!_buttonBeingPressed) {
      _buttonBeingPressed = true;
      _buttonPressStart = millis();
    } else {
      // If enough time has passed, enter deep sleep
      if (millis() - _buttonPressStart >= _longPressTime) {
        _serialPrintln("Long button press detected, entering Deep Sleep...");
        goToSleep();
      }
    }
  } else {
    _buttonBeingPressed = false;
  }

  // --- If we just woke from deep sleep, check for long press ---
  if (_justWokeFromSleep) {
    delay(2500);
    if (digitalRead(_buttonPin) == LOW) {
      _serialPrintln("Long press detected after waking up, continuing loop...");
      _justWokeFromSleep = false; // Only executes once
      digitalWrite(_powerPin, HIGH);
      _deepAwake = true;
    } else {
      _serialPrintln("Not a long press, going back to sleep");
      goToSleep();
    }
  }

  _serialPrintln("Loop running normally...");
  return _deepAwake;
}

bool ESPSleepyToggle::isDeepAwake() {
  return _deepAwake;
}

void ESPSleepyToggle::goToSleep() {
  _serialPrintln("Configuring GPIO wakeup...");
  // Wake up when pin is LOW
  esp_deep_sleep_enable_gpio_wakeup(1ULL << _buttonPin, ESP_GPIO_WAKEUP_GPIO_LOW);

  delay(100); // For Serial print
  _serialPrintln("Entering Deep Sleep...");
  esp_deep_sleep_start();
}

void ESPSleepyToggle::printWakeupReason() {
  if (!_serialEnabled) return;
  
  esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();

  switch (wakeup_reason) {
    case ESP_SLEEP_WAKEUP_GPIO:
      _serialPrintln("Wakeup caused by GPIO");
      break;
    case ESP_SLEEP_WAKEUP_EXT0:
      _serialPrintln("Wakeup caused by button (EXT0)");
      break;
    case ESP_SLEEP_WAKEUP_EXT1:
      _serialPrintln("Wakeup caused by EXT1");
      break;
    case ESP_SLEEP_WAKEUP_TIMER:
      _serialPrintln("Wakeup caused by timer");
      break;
    default:
      _serialPrintln("Wakeup not caused by deep sleep or unknown");
      break;
  }
}

void ESPSleepyToggle::_serialPrint(const char* message) {
  if (_debugEnabled && Serial) {
    Serial.print(message);
  }
}

void ESPSleepyToggle::_serialPrintln(const char* message) {
  if (_debugEnabled && Serial) {
    Serial.println(message);
  }
}