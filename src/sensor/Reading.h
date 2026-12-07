#pragma once
#include <Arduino.h>

// Tek bir olcumun sonucu.
struct Reading {
  float temperatureC;   // Sicaklik (C)
  float humidityPct;    // Bagil nem (%)
  uint32_t timestampMs; // Cihaz acildigindan beri gecen sure (ms)
};
