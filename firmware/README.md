# 📁 firmware/

This folder contains all Arduino firmware for the **Nexora Smart Cabin Energy Efficiency System**.

## Firmware Modules

```
firmware/
├── main_controller/          ← ESP32 DevKit v1 — Main logic
│   ├── main_controller.ino   ← Entry point: sensors, decision, relay control
│   └── config.h              ← GPIO pin definitions & thresholds
│
├── camera_controller/        ← ESP32-CAM (AI Thinker) — Motion detection
│   ├── camera_controller.ino ← Pixel-difference occupancy detection
│   └── camera_pins.h         ← Multi-board camera pin configuration
│
└── camera_webserver/         ← ESP32-CAM — Optional live WiFi streaming
    ├── CameraWebServer.ino   ← WiFi MJPEG camera streaming server
    ├── app_httpd.cpp         ← HTTP server with face detection support
    ├── camera_index.h        ← Web UI (gzip-compressed HTML, 150KB)
    ├── camera_pins.h         ← Camera pin configuration
    └── partitions.csv        ← Custom partition table (3MB APP space)
```

## Upload Instructions

### Main Controller (ESP32 DevKit v1)

1. Open `main_controller/main_controller.ino` in Arduino IDE
2. **Board**: `ESP32 Dev Module`
3. **Partition Scheme**: `Default 4MB with spiffs`
4. **Upload Speed**: `921600`
5. Install libraries: `Adafruit BMP280`, `Adafruit Unified Sensor`
6. Click **Upload**

### Camera Controller (ESP32-CAM)

1. Open `camera_controller/camera_controller.ino` in Arduino IDE
2. **Board**: `AI Thinker ESP32-CAM`
3. Connect FTDI programmer: `GPIO0 → GND` (flash mode)
4. Click **Upload**
5. After upload: disconnect GPIO0 from GND, press RESET

### Camera Web Server (Optional)

1. Open `camera_webserver/CameraWebServer.ino`
2. Edit WiFi credentials in the sketch:
   ```cpp
   const char* ssid     = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
3. **Partition Scheme**: `Huge APP (3MB No OTA/1MB SPIFFS)` ← Required
4. **Board**: `AI Thinker ESP32-CAM`
5. Upload, open Serial Monitor at 115200 baud to get IP address

## Required Libraries

| Library | Version | Install Via |
|---|---|---|
| Adafruit BMP280 | ≥ 2.6.0 | Arduino Library Manager |
| Adafruit Unified Sensor | ≥ 1.1.0 | Arduino Library Manager |
| esp_camera | Built-in | ESP32 Board Package |

## Serial Monitor Output (Main Controller)

```
SYSTEM READY (2-RELAY MODE)
HUMAN CONFIRMED
Fan LOW
Dist: 32.40 | Cam: 1 | Temp: 28.50 | LDR: 812
-------------------
NO HUMAN
Dist: 0.00 | Cam: 0 | Temp: 26.50 | LDR: 320
-------------------
```

## Pin Summary

| Controller | Key Pins |
|---|---|
| Main ESP32 | TRIG=5, ECHO=18, LDR=34, LIGHT=32, RELAY_LOW=26, RELAY_HIGH=25, CAM_SIG=27 |
| ESP32-CAM | SIGNAL_OUT=13, Camera bus: 0,5,18–27,34–36,39 |
