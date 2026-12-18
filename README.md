# Air Sensors: ENS160 + AHT21 (ESP32-C3)

Firmware for an ESP32-C3 reading a **ENS160** (eCO2, TVOC, air quality index) and
**AHT21** (temperature, humidity) over I2C. It serves a live web dashboard with
history charts, and publishes readings to MQTT with **Home Assistant MQTT
Discovery**, so the sensors show up automatically as one device in Home
Assistant — no YAML required.

![Air Quality Sensor dashboard: temperature, humidity, AQI gauge, eCO2 and TVOC with history chart and event log](docs/dashboard.png)

## Features

- **Web dashboard** at `http://<device-ip>/` (or `http://airsensor.local/`)
  - Live temperature, humidity, eCO2, TVOC, AQI, and computed dew point
  - Trend arrows (▲▼) comparing each reading to ~1 hour ago
  - Daily min/max per metric
  - History charts (24h rolling window, in-RAM, no external chart library)
  - "ENS160 warming up" badge during the sensor's ~3 minute warm-up period
  - Event log panel: WiFi/MQTT connect/disconnect, sensor found/not found
- **MQTT + Home Assistant auto-discovery** — publishes discovery configs for
  Temperature, Humidity, Dew Point, eCO2, TVOC, and Air Quality Index, grouped
  under one HA device, with availability (LWT) so HA shows the device offline
  if it loses power or WiFi
- **mDNS** — reachable at `airsensor.local` without knowing its IP
- AHT21 temperature/humidity is fed into the ENS160 as compensation input for
  more accurate gas readings

## Hardware

- ESP32-C3 (tested on `esp32-c3-devkitm-1`)
- ENS160 + AHT21 breakout, connected over I2C
  - SDA → GPIO 8
  - SCL → GPIO 9
  - (change `I2C_SDA_PIN` / `I2C_SCL_PIN` in [include/config.h](include/config.h) if wired differently)
- The ENS160 I2C address (`0x53` or `0x52`, depending on the SDO pin strap) is
  auto-detected at boot — no configuration needed

## Setup

1. Install [PlatformIO](https://platformio.org/) (VS Code extension or CLI).
2. Copy the secrets template and fill in your own values:
   ```
   cp include/secrets_example.h include/secrets.h
   ```
   Edit `include/secrets.h`:
   ```cpp
   #define WIFI_SSID     "your-wifi-ssid"
   #define WIFI_PASSWORD "your-wifi-password"

   #define MQTT_HOST     "192.168.1.10"
   #define MQTT_PORT     1883
   #define MQTT_USERNAME ""  // leave empty if your broker allows anonymous access
   #define MQTT_PASSWORD ""
   ```
   `include/secrets.h` is gitignored and will never be committed.
3. Build and flash:
   ```
   pio run -t upload
   ```
4. Watch the boot log (WiFi IP, sensor detection) over serial:
   ```
   pio device monitor
   ```

Once connected, open `http://airsensor.local/` (or the IP printed on serial)
for the dashboard. Sensors will appear automatically in Home Assistant under
**Settings → Devices & Services → MQTT** as soon as the device publishes its
first MQTT discovery messages.

## Configuration

Non-secret settings live in [include/config.h](include/config.h): I2C pins,
sensor read interval, MQTT topic prefix, history buffer size/interval,
mDNS hostname, web server port, etc.

## Notes on data persistence

History (charts) and the event log are stored **in RAM only** — they persist
for as long as the device stays powered, and reset on reboot/power loss. This
is deliberate, to avoid wearing out flash with constant writes. The default
history window is 24 hours (one point every 5 minutes); tune
`HISTORY_INTERVAL_MS` / `HISTORY_SIZE` in `config.h` if you want a different
resolution or window.

## License

[MIT](LICENSE) © 2026 lagerbeer
