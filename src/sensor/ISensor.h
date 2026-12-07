#pragma once
#include "Reading.h"

// Tum sensorlerin ortak arayuzu.
// main.cpp gercek mi sahte mi sensor kullanildigini bilmez;
// FakeSensor ile Bme280Sensor birbirinin yerine takilabilir.
class ISensor {
public:
  virtual ~ISensor() {}
  virtual bool begin() = 0;               // Baslatma, basariliysa true
  virtual bool read(Reading &out) = 0;    // Olcum, basariliysa true
  virtual const char *name() const = 0;   // Log icin sensor adi
};
