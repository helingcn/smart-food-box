#pragma once
#include "../sensor/Reading.h"

// Kutunun yerel durumu (LED ve buzzer icin).
// Not: Uygulamadaki asil uyarilari backend uretir; bu yerel bir on kontroldur.
enum class BoxStatus : uint8_t {
  Normal,
  Warning,
  Critical
};

// Saf fonksiyon: donanim kodu icermez, test edilmesi kolaydir.
BoxStatus evaluateStatus(const Reading &r);

const char *statusToString(BoxStatus s);
