#pragma once
#include <Adafruit_SSD1306.h>
#include "../sensor/Reading.h"
#include "../status/Status.h"

// 0.96" SSD1306 OLED ekran (128x64, I2C).
// Pil tasarrufu icin bir sure sonra kendiliginden kapanir; butonla uyanir.
class Display {
public:
  bool begin();
  void showReading(const Reading &r, BoxStatus s);  // son olcumu kaydeder, ekran aciksa cizer
  void wake(uint32_t now);                           // ekrani acar
  void setLidAlert(bool on);                         // "kapagi kapatin" uyarisi
  void update(uint32_t now);                         // zaman asimini kontrol eder
  bool isOn() const { return on_; }

private:
  Adafruit_SSD1306 oled_{128, 64, &Wire, -1};
  bool ok_ = false;
  bool on_ = false;
  uint32_t wokeAtMs_ = 0;
  bool hasReading_ = false;
  Reading last_{};
  BoxStatus lastStatus_ = BoxStatus::Normal;
  bool lidAlert_ = false;
  void render();
};
