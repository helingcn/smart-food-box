#pragma once
#include <Arduino.h>

// Tek buton, dahili pull-up ile (buton basilinca pin GND'ye cekilir).
// Titresim (debounce) filtreli; her basista pressed() bir kez true doner.
class Button {
public:
  explicit Button(uint8_t pin) : pin_(pin) {}
  void begin();
  bool pressed(uint32_t now);

private:
  uint8_t pin_;
  int stable_ = HIGH;
  int lastRaw_ = HIGH;
  uint32_t changedAtMs_ = 0;
};
