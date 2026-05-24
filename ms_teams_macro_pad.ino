#include <Keyboard.h>

#define BUTTON_PIN 9
#define DEBOUNCE_MS 50
#define HOLD_MS 50

bool lastButtonState = HIGH;
bool stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Keyboard.begin();
}

void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  // Reset debounce timer whenever the raw reading changes
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  lastButtonState = reading;

  // Do nothing if we are still within the debounce period.
  if ((millis() - lastDebounceTime) < DEBOUNCE_MS) {
    return;
  }
  // Do nothing if the stable button state has not changed.
  if (reading == stableButtonState) {
    return;
  }
  stableButtonState = reading; // Stable button state has changed, update it.

  // Button is pressed.
  if (stableButtonState == LOW) {
    // Mute/unmute in Microsoft Teams: Ctrl + Shift + M.
    Keyboard.press(KEY_LEFT_CTRL);
    Keyboard.press(KEY_LEFT_SHIFT);
    Keyboard.press('m');
    delay(HOLD_MS);
    Keyboard.releaseAll();
  }
}
