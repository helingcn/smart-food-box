#pragma once
#include <Arduino.h>
#include "../status/Status.h"

// LED ve buzzer uyarilari.
//   NORMAL   -> yesil LED yanar
//   WARNING  -> kirmizi LED yanar
//   CRITICAL -> kirmizi LED yanip soner + buzzer 3 kez oter (belirli araliklarla tekrar)
// Butona basilinca buzzer susturulur (durum degisene kadar).
class Indicators {
public:
  void begin();
  void setStatus(BoxStatus s, uint32_t now);
  void mute();
  void update(uint32_t now);   // loop() icinde surekli cagrilir, bekletmez

private:
  BoxStatus status_ = BoxStatus::Normal;
  bool muted_ = false;
  uint32_t criticalSinceMs_ = 0;
  void setBuzzer(bool on);
};
