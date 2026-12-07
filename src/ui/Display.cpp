#include "Display.h"
#include "config.h"

bool Display::begin() {
  ok_ = oled_.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR);
  if (ok_) {
    oled_.clearDisplay();
    oled_.display();
  }
  return ok_;
}

void Display::showReading(const Reading &r, BoxStatus s) {
  last_ = r;
  lastStatus_ = s;
  hasReading_ = true;
  if (on_) render();
}

void Display::setLidAlert(bool on) {
  if (on == lidAlert_) return;
  lidAlert_ = on;
  if (on_) render();
}

void Display::wake(uint32_t now) {
  if (!ok_) return;
  wokeAtMs_ = now;
  if (!on_) {
    on_ = true;
    oled_.ssd1306_command(SSD1306_DISPLAYON);
  }
  render();
}

void Display::update(uint32_t now) {
  if (!ok_ || !on_ || DISPLAY_TIMEOUT_MS == 0) return;
  if (now - wokeAtMs_ >= DISPLAY_TIMEOUT_MS) {
    on_ = false;
    oled_.ssd1306_command(SSD1306_DISPLAYOFF);
  }
}

void Display::render() {
  oled_.clearDisplay();
  oled_.setTextColor(SSD1306_WHITE);

  // Baslik
  oled_.setTextSize(1);
  oled_.setCursor(0, 0);
  oled_.print("SMART FOOD BOX");
  oled_.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  if (!hasReading_) {
    oled_.setCursor(0, 28);
    oled_.print("Olcum bekleniyor...");
    oled_.display();
    return;
  }

  // Sicaklik (buyuk)
  oled_.setTextSize(2);
  oled_.setCursor(0, 16);
  oled_.printf("%.1f C", last_.temperatureC);

  // Nem ve durum
  oled_.setTextSize(1);
  oled_.setCursor(0, 38);
  oled_.printf("Nem: %.0f %%", last_.humidityPct);
  oled_.setCursor(0, 52);
  if (lidAlert_) {
    oled_.print("KAPAGI KAPATIN!");
  } else {
    oled_.print("Durum: ");
    oled_.print(statusToString(lastStatus_));
  }

  oled_.display();
}
