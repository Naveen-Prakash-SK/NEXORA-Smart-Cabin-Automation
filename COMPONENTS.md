# 🧩 Components — Bill of Materials (BOM)

Complete hardware component list for the **Nexora Smart Cabin Energy Efficiency System**.

---

## 📋 Bill of Materials

| # | Component | Model / Part | Spec | Qty | Est. Cost (₹) | Purpose |
|---|---|---|---|---|---|---|
| 1 | Main Microcontroller | ESP32 DevKit v1 | Dual-core 240MHz, WiFi+BT, 30 GPIO, 4MB Flash | 1 | ₹350 | Sensor reading, decision logic, relay/light control |
| 2 | Camera Microcontroller | ESP32-CAM (AI Thinker) | OV2640 2MP camera, 4MB Flash, 4MB PSRAM | 1 | ₹450 | Motion/occupancy detection via pixel-difference |
| 3 | Temperature & Pressure | BMP280 | ±1°C accuracy, I2C/SPI, 3.3V, addr 0x76 | 1 | ₹80 | Cabin temperature sensing for fan control |
| 4 | Ultrasonic Distance | HC-SR04 | 2–400 cm range, 5V, ±3mm accuracy | 1 | ₹60 | Proximity detection (threshold: 45 cm) |
| 5 | Light Sensor | LDR (GL5528) + 10kΩ resistor | Resistance: 10–20kΩ @ dark, 1kΩ @ light | 1 | ₹15 | Ambient light level for auto-lighting |
| 6 | Relay Module (Low Speed) | 5V 1-Channel Relay | 5V coil, 10A 250VAC / 10A 30VDC NO/NC/COM | 1 | ₹50 | Fan low-speed control (resistor path) |
| 7 | Relay Module (High Speed) | 5V 1-Channel Relay | Same as above | 1 | ₹50 | Fan high-speed control (direct path) |
| 8 | LED / Light Load | 5mm LED + 220Ω resistor | Any color, 3.3V compatible | 1 | ₹10 | Cabin light simulation output |
| 9 | FTDI Programmer | FT232RL / CH340 | USB to UART, 5V/3.3V | 1 | ₹120 | Upload firmware to ESP32-CAM |
| 10 | Breadboard | Full-size | 830 tie points | 1 | ₹60 | Prototyping |
| 11 | Jumper Wires | Male-Male, M-F | 20cm, assorted | 1 pack | ₹50 | Connections |
| 12 | USB Cables | Micro-USB | Data + power rated | 2 | ₹60 | Programming and power for both boards |
| 13 | Resistors | 1kΩ, 2kΩ, 10kΩ, 220Ω | 1/4W, 5% | 1 pack | ₹20 | Voltage divider (HC-SR04), LDR divider, LED |
| | | | | **Total** | **~₹1,325** | |

---

## 🔌 Communication Interfaces

| Interface | GPIO Pins (Main ESP32) | Connected Devices |
|---|---|---|
| **I2C** | SDA=GPIO21, SCL=GPIO22 | BMP280 (addr 0x76) |
| **GPIO Digital IN** | GPIO18 (ECHO), GPIO27 (CAM signal) | HC-SR04 echo, ESP32-CAM presence signal |
| **GPIO Digital OUT** | GPIO5 (TRIG), GPIO32 (light), GPIO26 (relay low), GPIO25 (relay high) | HC-SR04, LED, fans |
| **GPIO Analog (ADC1)** | GPIO34 | LDR voltage divider |
| **UART (Serial)** | GPIO1/GPIO3 | Serial Monitor (115200 baud) |

| Interface | GPIO Pins (ESP32-CAM) | Connected Devices |
|---|---|---|
| **GPIO Digital OUT** | GPIO13 | Signal → Main ESP32 GPIO27 |
| **Camera I2S/I2C** | GPIO0, 5, 18–27, 34–36, 39 | OV2640 camera (internal) |
| **UART** | GPIO1/GPIO3 + FTDI | Programming & Serial Monitor |

---

## 📚 Arduino Libraries Required

| Library | Version | Install Method | Used In |
|---|---|---|---|
| **Adafruit BMP280 Library** | ≥ 2.6.0 | Arduino Library Manager | main_controller |
| **Adafruit Unified Sensor** | ≥ 1.1.0 | Arduino Library Manager | main_controller |
| **esp_camera** | Built-in (ESP32 pkg) | ESP32 Board Package | camera_controller, camera_webserver |
| **WiFi** | Built-in | ESP32 Board Package | camera_webserver |
| **Wire** | Built-in | Arduino Core | main_controller (I2C) |

### Install via Arduino Library Manager

1. Open Arduino IDE → **Sketch → Include Library → Manage Libraries**
2. Search for and install:
   - `Adafruit BMP280 Library` (install dependencies when prompted)
   - `Adafruit Unified Sensor`

---

## 📊 Power Budget

| Component | Supply | Current Draw | Notes |
|---|---|---|---|
| ESP32 DevKit v1 | 3.3V (internal reg) | 80–240 mA | Peak during WiFi TX |
| ESP32-CAM | 5V → internal LDO | 200–350 mA | Peak during camera capture |
| BMP280 | 3.3V | < 1 mA | Negligible |
| HC-SR04 | 5V | 15 mA | During measurement burst |
| LDR circuit | 3.3V | < 1 mA | Negligible |
| 5V Relay × 2 | 5V | 70–80 mA each | During activation |
| LED | 3.3V | ~10 mA | Through 220Ω |
| **Total (peak)** | — | **~750 mA** | Use ≥ 2A supply per board |

> 🔋 **Recommendation**: Use a dedicated 5V 2A USB adapter for each ESP32 board during operation.

---

## 📐 Voltage Reference

| Logic Level | Used For |
|---|---|
| 3.3V | ESP32 GPIO signals, BMP280, LDR divider |
| 5V | HC-SR04, Relay coils, ESP32-CAM input |

> ⚠️ HC-SR04 ECHO outputs 5V — use a 1kΩ/2kΩ voltage divider before connecting to GPIO18 (3.3V max).

---

## 🛒 Where to Buy (India)

| Vendor | Website | Best For |
|---|---|---|
| Robu.in | [robu.in](https://robu.in) | ESP32, sensors, relays |
| Evelta Electronics | [evelta.com](https://evelta.com) | Quality components, fast delivery |
| Amazon India | [amazon.in](https://amazon.in) | Breadboards, wires, USB cables |
| Electronicscomp | [electronicscomp.com](https://electronicscomp.com) | Bulk purchases |

---

## 📎 Datasheets

| Component | Datasheet |
|---|---|
| ESP32 | [esp32_datasheet_en.pdf](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf) |
| BMP280 | [BST-BMP280-DS001.pdf](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmp280-ds001.pdf) |
| HC-SR04 | [HCSR04.pdf](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf) |
| OV2640 (ESP32-CAM) | [OV2640 Datasheet](https://www.ovt.com/download/sensorpdf/80/OmniVision_OV2640.pdf) |

---

> 🔌 Wiring details: [WIRING.md](WIRING.md)
> 📁 Repository layout: [PROJECT_STRUCTURE.md](PROJECT_STRUCTURE.md)

*Last updated: 2026 | Nexora — Smart Cabin Energy Efficiency System*
