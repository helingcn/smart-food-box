#pragma once
#include <Adafruit_BME280.h>
#include "ISensor.h"

// Gercek BME280 sensoru (I2C).
// Not: I2C hatti (Wire) main.cpp'de bir kez baslatilir; ekranla ortak kullanilir.
class Bme280Sensor : public ISensor {
public:
  bool begin() override;
  bool read(Reading &out) override;
  const char *name() const override { return "BME280"; }

private:
  Adafruit_BME280 bme_;
};
