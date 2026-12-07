#pragma once
#include <Arduino.h>
#include "../status/Status.h"

// LED ve buzzer uyarilari.
//   NORMAL       -> yesil LED yanar
//   WARNING      -> kirmizi LED yanar
//   CRITICAL     -> kirmizi LED yanip soner + buzzer 3 kez oter (belirli araliklarla tekrar)
//   KAPAK ACIK   -> (30 sn'den uzun) kirmizi LED hizli yanip soner + buzzer kesik kesik oter
// Butona basilinca kritik durum uyarisi susturulur (durum degisene kadar).
// Kapak uyarisi susturulamaz; kapak kapaninca kendiliginden biter.
class Indicators {
public:
  void begin();
  void setStatus(BoxStatus s, uint32_t now);
  void setLidAlert(bool on);
  void mute();
  void update(uint32_t now);   // loop() icinde surekli cagrilir, bekletmez

private:
  BoxStatus status_ = BoxStatus::Normal;
  bool muted_ = false;
  bool lidAlert_ = false;
  bool buzzing_ = false;
  uint32_t criticalSinceMs_ = 0;
  void setBuzzer(bool on);
};
