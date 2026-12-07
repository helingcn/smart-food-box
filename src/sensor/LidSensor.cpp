#include "LidSensor.h"
#include "config.h"

bool LidSensor::rawIsOpen(int raw) const {
  return raw != LID_CLOSED_LEVEL;
}

void LidSensor::begin() {
  // KY-021 uzerinde kendi direnci var; dahili pull-up yine de zarar vermez
  pinMode(pin_, INPUT_PULLUP);
  lastRaw_ = digitalRead(pin_);
  open_ = rawIsOpen(lastRaw_);
}

LidSensor::Event LidSensor::update(uint32_t now) {
  int raw = digitalRead(pin_);
  if (raw != lastRaw_) {
    lastRaw_ = raw;
    changedAtMs_ = now;
  }
  bool openNow = rawIsOpen(raw);
  if (now - changedAtMs_ >= LID_DEBOUNCE_MS && openNow != open_) {
    open_ = openNow;
    if (open_) {
      openCount_++;
      return Event::Opened;
    }
    return Event::Closed;
  }
  return Event::None;
}
