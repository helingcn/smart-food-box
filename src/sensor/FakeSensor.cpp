#include "FakeSensor.h"

bool FakeSensor::begin() {
  randomSeed(esp_random());
  step_ = 0;
  return true;
}

float FakeSensor::noise(float amount) {
  // -amount ile +amount arasinda rastgele deger
  return (random(-1000, 1001) / 1000.0f) * amount;
}

bool FakeSensor::read(Reading &out) {
  float temp = 4.0f;
  float hum = 65.0f;

  switch (scenario_) {
    case FakeScenario::Normal:
      break;

    case FakeScenario::DoorOpen:
      // Ilk 5 olcum normal, sonra her olcumde +0.8 C (en fazla 14 C)
      if (step_ > 5) {
        temp += min((step_ - 5) * 0.8f, 10.0f);
        hum += min((step_ - 5) * 1.0f, 15.0f);
      }
      break;

    case FakeScenario::HighHumidity:
      // Ilk 5 olcum normal, sonra her olcumde +2 % (en fazla 95 %)
      if (step_ > 5) {
        hum += min((step_ - 5) * 2.0f, 30.0f);
      }
      break;
  }

  out.temperatureC = temp + noise(0.2f);
  out.humidityPct = hum + noise(1.0f);
  out.timestampMs = millis();
  step_++;
  return true;
}
