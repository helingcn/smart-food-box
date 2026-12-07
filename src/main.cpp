// Smart Food Box - ESP32 firmware
// Adim 3: Sensor + durum + OLED + LED/buzzer + buton + kapak sensoru + Wi-Fi/MQTT.
// Sonraki adim: deep sleep (pil tasarrufu).

#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "pins.h"
#include "sensor/ISensor.h"
#include "status/Status.h"
#include "ui/Display.h"
#include "ui/Indicators.h"
#include "ui/Button.h"
#include "sensor/LidSensor.h"
#include "net/Telemetry.h"

#if USE_FAKE_SENSOR
  #include "sensor/FakeSensor.h"
  static FakeSensor sensor(static_cast<FakeScenario>(FAKE_SCENARIO));
#else
  #include "sensor/Bme280Sensor.h"
  static Bme280Sensor sensor;
#endif

static Display display;
static Indicators indicators;
static Button button(PIN_BUTTON);
static LidSensor lid(PIN_LID_SENSOR);
static Telemetry telemetry;

static uint32_t lastMeasureMs = 0;
static BoxStatus lastStatus = BoxStatus::Normal;
static uint32_t lidOpenedAtMs = 0;
static bool lidAlertActive = false;

static void measure(uint32_t now) {
  Reading r;
  if (!sensor.read(r)) {
    Serial.println("Olcum basarisiz.");
    return;
  }

  BoxStatus status = evaluateStatus(r);
  Serial.printf("[%6lus] Sicaklik: %5.2f C | Nem: %5.1f %% | Durum: %s\n",
                (unsigned long)(r.timestampMs / 1000),
                r.temperatureC, r.humidityPct, statusToString(status));

  // Durum kotulesirse ekran kendiliginden acilir
  if (status != BoxStatus::Normal && status != lastStatus) {
    display.wake(now);
  }

  display.showReading(r, status);
  indicators.setStatus(status, now);
  lastStatus = status;

  // Olcumu backend'e gonder (her olcum hemen gonderilir; backend zamani alis aninda kaydeder)
  telemetry.publish(r);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("=== Smart Food Box firmware ===");
  Serial.printf("Cihaz kodu: %s\n", DEVICE_CODE);

  // I2C hatti bir kez baslatilir; sensor ve ekran ortak kullanir
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

  if (sensor.begin()) {
    Serial.printf("Sensor hazir: %s\n", sensor.name());
  } else {
    Serial.printf("HATA: %s baslatilamadi. Baglantilari kontrol edin.\n", sensor.name());
  }

  if (display.begin()) {
    Serial.println("Ekran hazir.");
    display.wake(millis());
  } else {
    Serial.println("HATA: OLED ekran bulunamadi.");
  }

  indicators.begin();
  button.begin();
  lid.begin();
  lidOpenedAtMs = millis();
  telemetry.begin();
  Serial.printf("Kapak: %s\n", lid.isOpen() ? "ACIK" : "KAPALI");
}

void loop() {
  uint32_t now = millis();

  telemetry.loop(now);

  // Buton: ekrani acar ve calan buzzer'i susturur
  if (button.pressed(now)) {
    Serial.println("Butona basildi.");
    display.wake(now);
    indicators.mute();
  }

  // Kapak acilinca ekran acilir
  switch (lid.update(now)) {
    case LidSensor::Event::Opened:
      Serial.printf("Kapak ACILDI (toplam %lu kez)\n", (unsigned long)lid.openCount());
      lidOpenedAtMs = now;
      display.wake(now);
      break;
    case LidSensor::Event::Closed:
      Serial.println("Kapak KAPANDI");
      break;
    default:
      break;
  }

  // Kapak LID_OPEN_ALERT_MS'den uzun acik kalirsa uyari
  bool lidAlert = lid.isOpen() && (now - lidOpenedAtMs >= LID_OPEN_ALERT_MS);
  if (lidAlert != lidAlertActive) {
    lidAlertActive = lidAlert;
    if (lidAlert) {
      Serial.printf("UYARI: Kapak %lu sn'den uzun suredir acik!\n", (unsigned long)(LID_OPEN_ALERT_MS / 1000));
      display.wake(now);
    } else {
      Serial.println("Kapak uyarisi sona erdi.");
    }
    indicators.setLidAlert(lidAlert);
    display.setLidAlert(lidAlert);
  }

  if (now - lastMeasureMs >= MEASURE_INTERVAL_MS) {
    lastMeasureMs = now;
    measure(now);
  }

  indicators.update(now);
  display.update(now);
}
