# Smart Food Storage Box – ESP32 Firmware

Firmware for **P11 – Smart Food Storage Box** (CENG497, Istanbul Okan University).

The device measures temperature and humidity inside the box, shows the status on an OLED display, warns with LEDs and a buzzer, detects when the lid is opened, and sends every measurement to the team's backend over **Wi-Fi + MQTT**.

## Hardware

| Part | ESP32 pin |
| --- | --- |
| BME280 (temperature, humidity) – I2C | SDA 26, SCL 27 |
| SSD1306 0.96" OLED – I2C (0x3C) | SDA 26, SCL 27 |
| Passive buzzer module (I/O, square wave via tone()) | 25 |
| KY-021 reed switch (lid sensor, S) | 33 |
| Push button *(planned)* | 32 |
| Red LED *(planned, 220 Ω)* | 18 |
| Green LED *(planned, 220 Ω)* | 19 |

Board: ESP32-WROOM-32U (external antenna must be connected). All pins are defined in [`include/pins.h`](include/pins.h).

## Behaviour

| Status | Condition (same as backend box thresholds) | LEDs / buzzer |
| --- | --- | --- |
| NORMAL | 4.5 °C or below, humidity 50–92 % | Green LED |
| WARNING | above 4.5 °C, or humidity outside 50–92 % | Red LED |
| CRITICAL | above 8 °C | Red LED blinking + buzzer (button mutes it) |
| LID OPEN | lid open for more than 30 s | Red LED fast blinking + short beeps, "KAPAGI KAPATIN!" on OLED |

Food-specific evaluation (Fresh / Risk / Spoiled, remaining shelf life) is done by the backend using the biological threshold table.

## Data sent to the backend

- MQTT topic: `smartbox/box-01/telemetry`
- Payload (matches the backend's `TelemetryPayloadDto`):

```json
{"temperature": 4.23, "humidity": 65.1}
```

Each measurement is sent immediately, because the backend timestamps a message when it receives it.

## Project structure

```
include/   pins.h, config.h (thresholds, intervals), secrets.example.h
src/
  main.cpp         main loop
  sensor/          ISensor, Bme280Sensor, FakeSensor, LidSensor
  status/          NORMAL / WARNING / CRITICAL evaluation
  ui/              OLED display, LEDs + buzzer, button
  net/             Wi-Fi + MQTT telemetry
diagram.json, wokwi.toml   Wokwi simulator circuit
```

## Getting started

1. Install **VS Code** and the **PlatformIO IDE** extension.
2. Copy `include/secrets.example.h` to `include/secrets.h` and fill in Wi-Fi and MQTT broker settings (`secrets.h` is not committed).
3. Build with PlatformIO (`pio run`).

### Without hardware

`platformio.ini` has `-D USE_FAKE_SENSOR=1`, which uses a simulated sensor with test scenarios (normal, door left open, high humidity – set in `config.h`). With the **Wokwi Simulator** VS Code extension, open `diagram.json` and run *Wokwi: Start Simulator*. In the simulator, use `Wokwi-GUEST` as Wi-Fi and a public test broker (for example `broker.hivemq.com`).

### With hardware

Set `-D USE_FAKE_SENSOR=0`, connect the board over USB, then upload and open the serial monitor (115200 baud).
