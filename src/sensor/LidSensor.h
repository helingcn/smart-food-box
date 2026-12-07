#pragma once
#include <Arduino.h>

// KY-021 reed anahtar ile kapak algilama.
// Kapaga bir miknatis, kutuya modul yerlestirilir.
class LidSensor {
public:
  enum class Event : uint8_t { None, Opened, Closed };

  explicit LidSensor(uint8_t pin) : pin_(pin) {}
  void begin();
  Event update(uint32_t now);         // degisiklik olunca Opened/Closed doner
  bool isOpen() const { return open_; }
  uint32_t openCount() const { return openCount_; }

private:
  uint8_t pin_;
  bool open_ = false;
  int lastRaw_ = HIGH;
  uint32_t changedAtMs_ = 0;
  uint32_t openCount_ = 0;
  bool rawIsOpen(int raw) const;
};
