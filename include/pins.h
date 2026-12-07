#pragma once
// ESP32 (ESP32-WROOM-32U) pin haritasi.
// Breadboard'daki gercek baglantilara gore (EE ile birlikte, 06.12.2026).
//
// Ortak hatlar (breadboard):
//   25. satir: GND  -> BME280, OLED, buzzer, KY-021 (-)
//   26. satir: SCL  -> BME280, OLED
//   27. satir: SDA  -> BME280, OLED
//   28. satir: 3V3  -> BME280, OLED, buzzer, KY-021 (+)

// I2C hatti (BME280 + SSD1306 OLED ortak)
#define PIN_I2C_SDA    26
#define PIN_I2C_SCL    27

// Buzzer modulu (I/O pini)
#define PIN_BUZZER     25

// KY-021 reed anahtar modulu (S pini): kapak acik/kapali algilama.
// GPIO 33 bir RTC pini; kapak acilinca cihazi uykudan uyandirabilir.
#define PIN_LID_SENSOR 33

// --- Henuz bagli degil (oneri, EE ile kesinlesecek) ---
#define PIN_BUTTON     32   // RTC pini, uykudan uyandirma icin uygun
#define PIN_LED_RED    18   // 220 ohm direncle
#define PIN_LED_GREEN  19   // 220 ohm direncle

// Kullanilmamasi gereken pinler: 0, 2, 12, 15 (acilisi etkiler), 6-11 (flash),
// 34-39 (sadece giris, dahili pull-up yok).
