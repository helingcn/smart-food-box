#pragma once
// Cihaz ayarlari. Pinler icin pins.h, Wi-Fi sifreleri icin secrets.h.

// Backend'deki kutu kodu (MQTT konusu: smartbox/<DEVICE_CODE>/telemetry)
#define DEVICE_CODE            "box-01"

// Olcum araligi (gelistirme sirasinda kisa tutulur, sonra dakikalara cikarilir)
#define MEASURE_INTERVAL_MS    5000UL

// Yerel uyari esikleri (kutudaki LED ve buzzer icin).
// Backend'in kutu geneli esikleriyle ayni (TelemetryService.cs).
// Gidaya ozel degerlendirmeyi (Fresh/Risk/Spoiled) backend yapar;
// kategori esikleri "Biological Input Table" ile ayni ve veritabaninda.
#define TEMP_WARNING_C         4.5f    // bunun ustu  -> uyari
#define TEMP_CRITICAL_C        8.0f    // bunun ustu  -> kritik
#define TEMP_MIN_C             -2.0f   // bunun alti  -> uyari (donma riski)
#define HUMIDITY_MIN_PCT       50.0f   // bunun alti  -> uyari
#define HUMIDITY_MAX_PCT       92.0f   // bunun ustu  -> uyari

// OLED ekran
#define OLED_I2C_ADDR          0x3C
#define DISPLAY_TIMEOUT_MS     30000UL  // ekran bu kadar sure sonra kapanir (0 = hic kapanma)

// Buzzer (pasif buzzer: kare dalga ile calisir, tone() kullanilir)
#define BUZZER_FREQ_HZ         2700     // pasif buzzerlarin en yuksek ses verdigi frekans araligi
#define BUZZER_REPEAT_MS       30000UL  // kritik durumda uyari bu aralikla tekrarlanir

// Buton
#define BUTTON_DEBOUNCE_MS     30

// Kapak sensoru (KY-021)
// Miknatis yakinken (kapak kapali) S pininin seviyesi. Ilk testte seri monitorden
// kontrol edilip gerekirse LOW <-> HIGH degistirilir.
#define LID_CLOSED_LEVEL       LOW
#define LID_DEBOUNCE_MS        50
#define LID_OPEN_ALERT_MS      30000UL  // kapak bu sureden uzun acik kalirsa uyari verilir

// MQTT (adres ve Wi-Fi bilgileri secrets.h icinde)
#define MQTT_TOPIC_FORMAT      "smartbox/%s/telemetry"   // backend bu konuyu dinliyor
#define MQTT_RETRY_MS          5000UL                    // baglanti kopunca yeniden deneme araligi

// FakeSensor senaryosu: 0 = normal, 1 = kapi acik kaldi, 2 = yuksek nem
#define FAKE_SCENARIO          1
