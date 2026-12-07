#include "Telemetry.h"
#include <ArduinoJson.h>
#include "config.h"
#include "secrets.h"

void Telemetry::begin() {
  snprintf(topic_, sizeof(topic_), MQTT_TOPIC_FORMAT, DEVICE_CODE);
  // Istemci kimligi her cihaz icin benzersiz olmali (MAC adresinin son kismi)
  uint64_t mac = ESP.getEfuseMac();
  snprintf(clientId_, sizeof(clientId_), "smartbox-%s-%04X", DEVICE_CODE, (uint16_t)(mac >> 32));

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  mqtt_.setServer(MQTT_HOST, MQTT_PORT);
  Serial.printf("Wi-Fi'ye baglaniliyor: %s\n", WIFI_SSID);
}

void Telemetry::loop(uint32_t now) {
  if (WiFi.status() != WL_CONNECTED) {
    if (wifiReported_) Serial.println("Wi-Fi baglantisi koptu.");
    wifiReported_ = false;
    return;
  }
  if (!wifiReported_) {
    Serial.printf("Wi-Fi baglandi. IP: %s\n", WiFi.localIP().toString().c_str());
    wifiReported_ = true;
  }

  if (mqtt_.connected()) {
    mqtt_.loop();
    return;
  }

  if (firstAttempt_ || now - lastAttemptMs_ >= MQTT_RETRY_MS) {
    firstAttempt_ = false;
    lastAttemptMs_ = now;
    Serial.printf("MQTT broker'a baglaniliyor: %s:%d ...\n", MQTT_HOST, MQTT_PORT);
    if (mqtt_.connect(clientId_)) {
      Serial.printf("MQTT baglandi. Konu: %s\n", topic_);
    } else {
      Serial.printf("MQTT baglanamadi (hata kodu %d), tekrar denenecek.\n", mqtt_.state());
    }
  }
}

bool Telemetry::publish(const Reading &r) {
  if (!mqtt_.connected()) {
    Serial.println("MQTT bagli degil, olcum gonderilemedi.");
    return false;
  }

  // Backend'in TelemetryPayloadDto formatiyla ayni alanlar
  JsonDocument doc;
  doc["temperature"] = roundf(r.temperatureC * 100) / 100.0;
  doc["humidity"] = roundf(r.humidityPct * 10) / 10.0;

  char payload[128];
  serializeJson(doc, payload, sizeof(payload));

  bool ok = mqtt_.publish(topic_, payload);
  Serial.printf("MQTT %s -> %s  %s\n", ok ? "gonderildi" : "HATA", topic_, payload);
  return ok;
}
