#include "Button.h"
#include "config.h"

void Button::begin() {
  pinMode(pin_, INPUT_PULLUP);
  stable_ = lastRaw_ = digitalRead(pin_);
}

bool Button::pressed(uint32_t now) {
  int raw = digitalRead(pin_);
  if (raw != lastRaw_) {
    lastRaw_ = raw;
    changedAtMs_ = now;
  }
  if (now - changedAtMs_ >= BUTTON_DEBOUNCE_MS && raw != stable_) {
    stable_ = raw;
    return stable_ == LOW;   // basildi
  }
  return false;
}
