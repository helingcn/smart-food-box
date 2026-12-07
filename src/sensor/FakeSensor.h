#pragma once
#include "ISensor.h"

// Donanim olmadan gelistirme ve test icin sahte sensor.
// Gercekci senaryolar uretir.
enum class FakeScenario : uint8_t {
  Normal = 0,        // Buzdolabi duzgun calisiyor (~4 C, ~65 %)
  DoorOpen = 1,      // Kapi acik kaldi: sicaklik yavasca yukselir
  HighHumidity = 2   // Nem yavasca artar
};

class FakeSensor : public ISensor {
public:
  explicit FakeSensor(FakeScenario scenario) : scenario_(scenario) {}
  bool begin() override;
  bool read(Reading &out) override;
  const char *name() const override { return "FakeSensor"; }

private:
  FakeScenario scenario_;
  uint32_t step_ = 0;               // Kacinci olcum
  static float noise(float amount); // Kucuk rastgele sapma
};
