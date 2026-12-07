#include "Indicators.h"
#include "config.h"
#include "pins.h"

void Indicators::begin() {
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
}

void Indicators::setStatus(BoxStatus s, uint32_t now) {
  if (s == BoxStatus::Critical && status_ != BoxStatus::Critical) {
    criticalSinceMs_ = now;   // kritik duruma yeni gecildi: uyari en bastan baslar
  }
  if (s != status_) muted_ = false;
  status_ = s;
}

void Indicators::setLidAlert(bool on) {
  lidAlert_ = on;
}

void Indicators::mute() {
  muted_ = true;
}

void Indicators::update(uint32_t now) {
  bool green = false, red = false, buzz = false;

  switch (status_) {
    case BoxStatus::Normal:
      green = true;
      break;
    case BoxStatus::Warning:
      red = true;
      break;
    case BoxStatus::Critical: {
      red = (now / 500) % 2 == 0;                      // 0.5 sn aralikla yanip soner
      uint32_t t = (now - criticalSinceMs_) % BUZZER_REPEAT_MS;
      buzz = !muted_ && t < 1200 && (t / 200) % 2 == 0; // 3 kisa bip
      break;
    }
  }

  // Kapak uzun sure acik kaldiysa: hizli yanip sonen kirmizi LED + kesik kesik bip
  if (lidAlert_) {
    green = false;
    red = (now / 200) % 2 == 0;
    buzz = buzz || (now % 2000) < 150;                 // 2 sn'de bir kisa bip
  }

  digitalWrite(PIN_LED_GREEN, green ? HIGH : LOW);
  digitalWrite(PIN_LED_RED, red ? HIGH : LOW);
  setBuzzer(buzz);
}

void Indicators::setBuzzer(bool on) {
  // Pasif buzzer: ses icin kare dalga (tone) gerekir. Durum degismedikce tekrar cagrilmaz.
  if (on == buzzing_) return;
  buzzing_ = on;
  if (on) {
    tone(PIN_BUZZER, BUZZER_FREQ_HZ);
  } else {
    noTone(PIN_BUZZER);
    digitalWrite(PIN_BUZZER, LOW);
  }
}
