#pragma once

// Non-secret device/app configuration. WiFi and MQTT credentials live in secrets.h
// (copy secrets_example.h to secrets.h and fill in your own values).

// Device identity
#define DEVICE_NAME         "Air Quality Sensor"
#define DEVICE_MODEL         "ESP32-C3 ENS160+AHT21"
#define DEVICE_MANUFACTURER  "DIY"

// I2C pins (ESP32-C3-DevKitM-1 defaults)
#define I2C_SDA_PIN 8
#define I2C_SCL_PIN 9

// ENS160 I2C address: 0x53 if SDO pin is tied to VCC, 0x52 if tied to GND.
// sensors_begin() tries this address first, then falls back to the other one.
#define ENS160_I2C_ADDR 0x53

// Timing
#define SENSOR_READ_INTERVAL_MS    2000
#define MQTT_PUBLISH_INTERVAL_MS   15000
#define WIFI_RECONNECT_INTERVAL_MS 10000
#define MQTT_RECONNECT_INTERVAL_MS 5000

// In-RAM history for the dashboard charts (lost on reboot - not written to
// flash, to avoid wear). HISTORY_SIZE * HISTORY_INTERVAL_MS = window covered.
// Defaults: 5 min * 288 points = 24 hours. Tune freely, e.g. 60000/720 for
// 1 min resolution over 12 hours.
#define HISTORY_INTERVAL_MS 300000
#define HISTORY_SIZE        288

// In-RAM event log (WiFi/MQTT/sensor status changes) shown on the dashboard.
#define EVENT_LOG_SIZE 50

// mDNS hostname - device reachable at http://<MDNS_HOSTNAME>.local
#define MDNS_HOSTNAME "airsensor"

// Epoch time below this is treated as "NTP hasn't synced yet" (2023-11-14).
// Used to avoid recording history/log timestamps before the clock is real.
#define NTP_SANE_EPOCH 1700000000UL

// MQTT topics
#define MQTT_TOPIC_PREFIX   "air_sensors"
#define HA_DISCOVERY_PREFIX "homeassistant"

// Web server
#define WEB_SERVER_PORT 80
