#pragma once
#include <WiFi.h>
#include <PubSubClient.h>
#include "../sensor/Reading.h"

// Wi-Fi + MQTT ile olcumleri backend'e gonderir.
// Konu:  smartbox/<DEVICE_CODE>/telemetry
// Mesaj: {"temperature": 4.23, "humidity": 65.1}
// Baglanti koparsa arka planda yeniden dener; program akisini durdurmaz.
class Telemetry {
public:
  void begin();
  void loop(uint32_t now);           // loop() icinde surekli cagrilir
  bool publish(const Reading &r);    // gonderildiyse true
  bool isConnected() { return mqtt_.connected(); }

private:
  WiFiClient wifi_;
  PubSubClient mqtt_{wifi_};
  char topic_[64] = {0};
  char clientId_[40] = {0};
  uint32_t lastAttemptMs_ = 0;
  bool wifiReported_ = false;
  bool firstAttempt_ = true;
};
