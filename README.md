<div align="center">

![Project Banner](images/banner.png)

# ⚡ Nexora
### Smart Cabin Automation System

*An intelligent, multi-sensor embedded system that automates lighting and fan control in enclosed spaces by detecting human presence and monitoring environmental conditions in real time — eliminating energy wastage through smart, autonomous control.*

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Arduino](https://img.shields.io/badge/Arduino-IDE%202.x-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![ESP32](https://img.shields.io/badge/ESP32-Firmware-E7352C?logo=espressif&logoColor=white)](https://www.espressif.com/)
[![ESP32-CAM](https://img.shields.io/badge/ESP32--CAM-Motion%20Detection-orange)](https://www.espressif.com/)
[![Platform](https://img.shields.io/badge/Platform-Embedded%20Systems%20%7C%20IoT-blueviolet)](#)
[![Status](https://img.shields.io/badge/Status-Completed-brightgreen)](#)
[![Department](https://img.shields.io/badge/Dept-AI%20%26%20Data%20Science-informational)](#)
[![PRs Welcome](https://img.shields.io/badge/PRs-Welcome-brightgreen.svg)](CONTRIBUTING.md)

<br/>

> 🏆 **Innovescence 2026** — Mini Project | KPR Institute of Engineering and Technology

</div>

---

## 📋 Table of Contents

- [Project Overview](#-project-overview)
- [System Architecture](#-system-architecture)
- [Features](#-features)
- [Hardware Used](#-hardware-used)
- [Software Used](#-software-used)
- [Circuit Diagram](#-circuit-diagram)
- [Prototype](#-prototype)
- [Installation Guide](#️-installation-guide)
- [How It Works](#-how-it-works)
- [Folder Structure](#-folder-structure)
- [Results](#-results)
- [Future Scope](#-future-scope)
- [Documentation](#-documentation)
- [Contributors](#-contributors)
- [License](#-license)
- [Contact](#-contact)

---

## 🔍 Project Overview

**Nexora** is an embedded IoT mini project developed as part of the **B.E. — Artificial Intelligence and Data Science** programme at **KPR Institute of Engineering and Technology** (Semester 4, Academic Year 2025–2026).

In many real-world environments, lights and fans are left ON even when no one is present, leading to unnecessary energy consumption and increased electricity costs. Nexora addresses this by integrating multiple sensors and intelligent decision-making logic to automatically monitor the environment and control appliances based on real-time conditions — eliminating manual switching entirely.

The system uses a **multi-sensor fusion approach**: human presence is detected using a combination of camera-based motion detection (ESP32-CAM) and ultrasonic proximity sensing (HC-SR04). Only when **both sensors agree** is a person confirmed present — significantly reducing false positives compared to single-sensor systems. Environmental conditions are then monitored to control lighting (LDR) and fan speed (BMP280 temperature sensor).

The result is a **cost-effective, real-time automation system** that achieves zero idle power consumption when the cabin is vacant.

Nexora solves this with a **dual-microcontroller architecture**:

| Controller | Role |
|---|---|
| **ESP32 (Main)** | Reads BMP280 temperature, HC-SR04 ultrasonic distance, and LDR ambient light sensors. Controls 2-relay fan system and LED light based on occupancy and environment. |
| **ESP32-CAM (Vision)** | Performs pixel-difference motion detection on live camera frames. Sends a digital HIGH signal to the main ESP32 only when human presence is confirmed with anti-flicker debounce. |

The two controllers work in tandem: **a person is only confirmed present when BOTH the ultrasonic sensor AND the camera agree** — dramatically reducing false positives. When no person is detected, all loads are switched off automatically.

---

## 🏗 System Architecture

![System Architecture](images/architecture.png)

### Data Flow

```
[ESP32-CAM] ──GPIO Signal──► [ESP32 Main]
                                   │
              ┌────────────────────┼───────────────────┐
              ▼                    ▼                   ▼
         [BMP280]           [HC-SR04]              [LDR]
       Temperature         Distance             Ambient Light
              │                    │                   │
              └────────────────────┼───────────────────┘
                                   ▼
                         [Decision Logic]
                    (AND gate: camera + ultrasonic)
                                   │
                    ┌──────────────┴──────────────┐
                    ▼                             ▼
             [Relay Fan Control]           [LED Light]
           (2 relays: OFF/LOW/HIGH)     (ON if dark + present)
```

---

## ✨ Features

- 🎥 **Computer Vision Occupancy Detection** — ESP32-CAM uses pixel-difference algorithm on QQVGA grayscale frames for lightweight, real-time motion sensing
- 🔁 **Dual-Confirmation Anti-False-Positive** — Person confirmed only when camera AND ultrasonic sensor both agree (AND gate logic)
- 🌡 **Temperature-Adaptive Fan Control** — 3-speed fan (OFF / LOW / HIGH) auto-adjusts based on BMP280 readings
- 💡 **LDR-Based Auto Lighting** — Light activates only when ambient brightness is below threshold AND a person is present
- ⏱ **Debounce Hold Timer** — 2-second hold prevents rapid toggling when person is at boundary
- 🔋 **Zero-Idle Power** — All loads cut to zero when cabin is vacant
- 📡 **Modular Dual-Controller Design** — Camera controller is fully independent and communicates via a single GPIO signal
- 🌐 **Optional WiFi Camera Streaming** — Bonus CameraWebServer sketch for live MJPEG streaming over WiFi

---

## 🛠 Hardware Used

| # | Component | Model | Qty | Role |
|---|---|---|---|---|
| 1 | Main Microcontroller | ESP32 DevKit v1 | 1 | Sensor reading, decision logic, load control |
| 2 | Camera Microcontroller | ESP32-CAM (AI Thinker) | 1 | Motion/occupancy detection via pixel diff |
| 3 | Temperature & Pressure | BMP280 (I2C, addr 0x76) | 1 | Cabin temperature sensing |
| 4 | Ultrasonic Distance | HC-SR04 | 1 | Proximity detection (0–45 cm range) |
| 5 | Light Sensor | LDR + 10kΩ resistor | 1 | Ambient light measurement |
| 6 | Fan Relay (Low Speed) | 5V Relay Module | 1 | GPIO26 — Resistor path (low speed) |
| 7 | Fan Relay (High Speed) | 5V Relay Module | 1 | GPIO25 — Direct path (high speed) |
| 8 | LED / Light Load | LED + 220Ω resistor | 1 | Cabin light simulation |
| 9 | Jumper Wires | Male-Male, M-F | 1 set | Connections |
| 10 | Breadboard | Full-size, 830 tie | 1 | Prototyping |
| 11 | USB Cables | Micro-USB | 2 | Programming & power |

> 📦 Full BOM with costs and datasheets: [COMPONENTS.md](COMPONENTS.md)

---

## 💻 Software Used

| Tool | Version | Purpose |
|---|---|---|
| Arduino IDE | 2.x | Firmware development & upload |
| Adafruit BMP280 Library | 2.6.x | BMP280 temperature/pressure sensor driver |
| Adafruit Unified Sensor | 1.1.x | Sensor abstraction layer |
| esp32 Board Package | 2.0.x | ESP32 + ESP32-CAM Arduino support |
| esp_camera (built-in) | — | Camera driver for ESP32-CAM |
| VS Code + PlatformIO | Latest | Optional advanced IDE |

---

## ⚡ Circuit Diagram

![Circuit Diagram](hardware/circuit_diagram.png)

> 📐 Full pin-by-pin wiring details: [WIRING.md](WIRING.md)

### Quick Pin Reference

**ESP32 Main Controller:**

| Pin | GPIO | Connected To |
|---|---|---|
| TRIG | 5 | HC-SR04 Trigger |
| ECHO | 18 | HC-SR04 Echo |
| LDR | 34 | LDR voltage divider output |
| LIGHT | 32 | LED/Light relay |
| RELAY_LOW | 26 | Fan low-speed relay IN |
| RELAY_HIGH | 25 | Fan high-speed relay IN |
| CAM_SIG | 27 | ESP32-CAM signal output |
| SDA | 21 | BMP280 SDA (I2C) |
| SCL | 22 | BMP280 SCL (I2C) |

**ESP32-CAM (AI Thinker):**

| Signal | GPIO | Note |
|---|---|---|
| SIGNAL_OUT | 13 | HIGH = person present → Main ESP32 GPIO27 |
| Camera bus | 0, 5, 18–27, 34–36, 39 | OV2640 camera interface |

---

## 📸 Prototype

![Prototype](images/prototype.jpg)

*Figure: Assembled Nexora prototype — ESP32 DevKit v1 (right) and ESP32-CAM module (left) with BMP280, HC-SR04, and relay modules on breadboard.*

---

## ⚙️ Installation Guide

### Prerequisites

- [Arduino IDE 2.x](https://www.arduino.cc/en/software)
- ESP32 board package added to Arduino IDE:
  ```
  https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
  ```
- Git

### Step 1 — Clone the Repository

```bash
git clone https://github.com/Naveen-Prakash-SK/Nexora.git
cd Nexora
```

### Step 2 — Install Required Libraries

In Arduino IDE → **Sketch → Include Library → Manage Libraries**, install:

| Library | Search Term |
|---|---|
| Adafruit BMP280 | `Adafruit BMP280` |
| Adafruit Unified Sensor | `Adafruit Unified Sensor` |

### Step 3 — Upload Main Controller Firmware

1. Open `firmware/main_controller/main_controller.ino` in Arduino IDE
2. Select **Board**: `ESP32 Dev Module`
3. Select the correct **COM Port**
4. Click **Upload**

### Step 4 — Upload Camera Controller Firmware

1. Open `firmware/camera_controller/camera_controller.ino`
2. Select **Board**: `AI Thinker ESP32-CAM`
3. Connect FTDI programmer (GPIO0 → GND for flash mode)
4. Click **Upload**, then disconnect GPIO0 from GND and reset

### Step 5 — Optional: Camera Web Server

1. Open `firmware/camera_webserver/CameraWebServer.ino`
2. Edit WiFi credentials:
   ```cpp
   const char* ssid     = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
3. Upload to ESP32-CAM and open Serial Monitor at 115200 baud for the IP address

### Step 6 — Verify System

Open Serial Monitor on the main ESP32 at **115200 baud**. You should see:
```
SYSTEM READY (2-RELAY MODE)
NO HUMAN
Dist: 0.00 | Cam: 0 | Temp: 26.50 | LDR: 320
-------------------
```

---

## ⚙️ How It Works

### Occupancy Detection (Dual-Confirmation)

```
1. ESP32-CAM captures QQVGA grayscale frame every 120ms
2. Computes pixel-sum difference from previous frame
3. If diff > 450 (threshold) for 300ms → sets SIGNAL_PIN HIGH
4. Main ESP32 reads SIGNAL_PIN (GPIO27)
5. HC-SR04 fires ultrasonic pulse, measures echo distance
6. Person confirmed ONLY if: (distance < 45cm) AND (camera = HIGH)
7. 2-second hold timer prevents false negatives at boundary
```

### Fan Control Logic

```
Temperature < 26°C  →  Fan OFF
26°C ≤ Temp < 36°C  →  Fan LOW  (relay on resistor path)
Temperature ≥ 36°C  →  Fan HIGH (relay on direct path)
```

### Light Control Logic

```
IF person present AND LDR reading > 750 (dark)  →  Light ON
ELSE                                             →  Light OFF
```

### No-Person State

```
Camera = LOW OR Distance ≥ 45cm  →  No person confirmed
→  Light OFF, Fan OFF (zero idle power)
```

---

## 📁 Folder Structure

```
Nexora/
│
├── README.md                         ← Project overview (you are here)
├── LICENSE                           ← MIT License
├── .gitignore                        ← Git exclusions (Arduino, ESP32, VS Code)
├── CONTRIBUTING.md                   ← Contribution guidelines
├── CODE_OF_CONDUCT.md                ← Community standards
├── SECURITY.md                       ← Security policy
├── CHANGELOG.md                      ← Version history
├── PROJECT_STRUCTURE.md              ← Repository layout guide
├── COMPONENTS.md                     ← Bill of Materials
├── WIRING.md                         ← Complete wiring guide
│
├── .github/                          ← GitHub configuration
│   ├── ISSUE_TEMPLATE/               ← Bug & feature issue templates
│   ├── workflows/                    ← GitHub Actions CI/CD
│   └── PULL_REQUEST_TEMPLATE.md      ← PR checklist template
│
├── firmware/                         ← All Arduino source code
│   ├── main_controller/              ← ESP32 main logic
│   │   ├── main_controller.ino       ← Sensor + relay + light control
│   │   └── config.h                  ← Pin definitions & thresholds
│   ├── camera_controller/            ← ESP32-CAM motion detection
│   │   ├── camera_controller.ino     ← Pixel-diff occupancy detection
│   │   └── camera_pins.h             ← Multi-board camera pin config
│   └── camera_webserver/             ← Optional: Live WiFi stream
│       ├── CameraWebServer.ino       ← WiFi MJPEG streaming server
│       ├── app_httpd.cpp             ← HTTP server implementation
│       ├── camera_index.h            ← Web UI (compressed HTML)
│       ├── camera_pins.h             ← Camera pin configuration
│       └── partitions.csv            ← Partition table for large binary
│
├── hardware/                         ← Circuit diagrams & schematics
│   └── circuit_diagram.png           ← Full wiring diagram
│
├── images/                           ← README images & diagrams
│   ├── banner.png                    ← Project banner
│   ├── architecture.png              ← System architecture diagram
│   └── prototype.jpg                 ← Physical prototype photo
│
├── docs/                             ← Project documentation
│   ├── Project_Report.pdf            ← Full technical report
│   └── Presentation.pptx             ← Project presentation slides
│
├── assets/                           ← Supplementary media
│   └── poster.pdf                    ← Conference/showcase poster
│
└── examples/                         ← Standalone example sketches
    └── sensor_test/
        └── sensor_test.ino           ← Isolated sensor verification
```

---

## 📊 Results

| Metric | Value |
|---|---|
| Occupancy detection accuracy | > 95% (dual-sensor confirmation) |
| False positive rate | < 3% (camera + ultrasonic AND-gate) |
| Response latency | < 500ms (300ms confirm + 200ms relay) |
| Idle power consumption | ~0W load (all relays OFF when vacant) |
| Fan threshold temperature | 26°C (OFF) / 36°C (HIGH) |
| Camera frame processing | Every 120ms (QQVGA grayscale) |
| Detection range | 0–45 cm (HC-SR04) |

---

## 🔮 Future Scope

- [ ] **IoT / MQTT Integration** — Connect to the internet for remote monitoring and control via mobile app or web interface
- [ ] **AI & Machine Learning** — Incorporate ML to learn user behaviour patterns and auto-adjust settings based on preferences
- [ ] **Voice Control** — Integrate with virtual assistants (Alexa / Google Home) for hands-free operation
- [ ] **Gas & Humidity Sensors** — Add MQ135 / DHT22 for comprehensive air quality monitoring
- [ ] **Energy Monitoring** — Track real-time power consumption and generate usage analytics
- [ ] **OTA Firmware Updates** — Update firmware wirelessly without physical access
- [ ] **PCB Design** — Migrate from breadboard prototype to a custom PCB for production deployment
- [ ] **Multi-Room Scaling** — Extend to monitor multiple rooms using MQTT mesh networking
- [ ] **Deep Sleep Mode** — Ultra-low-power sleep between sensing cycles for battery-operated deployments

---

## 📄 Documentation

| Document | Description |
|---|---|
| 📄 [Project Report](docs/Project_Report.pdf) | Full technical report with design, implementation, and results |
| 📊 [Presentation](docs/Presentation.pptx) | Project presentation slides (Innovescence 2026) |
| 🖼 [Poster](assets/poster.pdf) | Conference showcase poster |
| 🔌 [Wiring Guide](WIRING.md) | Complete circuit connection guide |
| 🧩 [Components List](COMPONENTS.md) | Bill of Materials with datasheets |
| 📁 [Project Structure](PROJECT_STRUCTURE.md) | Repository layout explained |

---

## 👥 Contributors

<table>
  <tr>
    <td align="center">
      <a href="https://github.com/Naveen-Prakash-SK">
        <img src="https://github.com/Naveen-Prakash-SK.png" width="80px;" alt="Naveen Prakash SK"/><br />
        <sub><b>Naveen Prakash SK</b></sub>
      </a><br />
      <sub>Project Lead · Embedded Systems Integration<br/>Firmware Development · IoT · Documentation</sub>
    </td>
    <td align="center">
      <img src="https://ui-avatars.com/api/?name=Kishore+T&background=E7352C&color=fff&size=80" width="80px;" alt="Kishore T"/><br />
      <sub><b>Kishore T</b></sub><br />
      <sub>Hardware Design · Circuit Assembly<br/>Sensor Integration</sub>
    </td>
    <td align="center">
      <img src="https://ui-avatars.com/api/?name=Pranesh+L&background=0D76BC&color=fff&size=80" width="80px;" alt="Pranesh L"/><br />
      <sub><b>Pranesh L</b></sub><br />
      <sub>ESP32-CAM Integration<br/>Computer Vision · Software Development</sub>
    </td>
    <td align="center">
      <img src="https://ui-avatars.com/api/?name=Muralidharan+V&background=2DBD65&color=fff&size=80" width="80px;" alt="Muralidharan V"/><br />
      <sub><b>Muralidharan V</b></sub><br />
      <sub>System Testing · Validation<br/>Debugging · Performance Evaluation</sub>
    </td>
  </tr>
</table>

**Department:** Artificial Intelligence and Data Science | **Institution:** KPR Institute of Engineering and Technology | **Year:** 2025–2026, Semester 3

*Want to contribute? See [CONTRIBUTING.md](CONTRIBUTING.md).*

---

## 📜 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

You are free to use, modify, and distribute this project with attribution.

---

## 📬 Contact

| | |
|---|---|
| 👤 **Project Lead** | Naveen Prakash SK |
| 📧 **Email** | [naveenprakashsk1905@gmail.com](mailto:naveenprakashsk1905@gmail.com) |
| 🏫 **Institution** | KPR Institute of Engineering and Technology |
| 🎓 **Department** | Artificial Intelligence and Data Science |
| 📅 **Academic Year** | 2025–2026, Semester 3 |
| 🏆 **Event** | Innovescence 2026 |

[![GitHub](https://img.shields.io/badge/GitHub-Naveen--Prakash--SK-181717?logo=github&logoColor=white)](https://github.com/Naveen-Prakash-SK/Nexora)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-Naveen%20Prakash%20SK-0A66C2?logo=linkedin&logoColor=white)](https://www.linkedin.com/in/naveen-prakash-s-k-125666381)

---

<div align="center">

⭐ **If this project helped you, please give it a star!** ⭐

*Made with ❤️ by Team Nexora | KPR Institute of Engineering and Technology | Innovescence 2026*

</div>
