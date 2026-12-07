#include "Bme280Sensor.h"
#include <Wire.h>

bool Bme280Sensor::begin() {
  // Modul kartina gore adres 0x76 veya 0x77 olabilir, ikisini de dene
  if (bme_.begin(0x76, &Wire)) return true;
  if (bme_.begin(0x77, &Wire)) return true;
  return false;
}

bool Bme280Sensor::read(Reading &out) {
  float t = bme_.readTemperature();
  float h = bme_.readHumidity();
  if (isnan(t) || isnan(h)) return false;
  out.temperatureC = t;
  out.humidityPct = h;
  out.timestampMs = millis();
  return true;
}
