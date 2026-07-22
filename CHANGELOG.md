# 📋 Changelog

All notable changes to **Nexora — Smart Cabin Energy Efficiency System** will be documented in this file.

This project adheres to [Semantic Versioning](https://semver.org/) and [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

---

## [Unreleased]

### Planned
- MQTT cloud integration for remote monitoring
- Mobile dashboard (Flutter)
- PCB design migration
- OTA firmware updates
- TinyML-based occupancy detection
- CO₂ / air quality sensor (MQ135) integration

---

## [1.0.0] — 2026-07-22

### 🎉 Initial Release — Innovescence 2026

#### Added

**Firmware — Main Controller (`firmware/main_controller/`)**
- Complete ESP32 DevKit v1 main controller firmware (`main_controller.ino`)
- `config.h` with all GPIO pin definitions and configurable thresholds
- BMP280 temperature + pressure sensing via I2C (addr 0x76)
- HC-SR04 ultrasonic distance sensing (0–45 cm range, 30ms timeout)
- LDR ambient light sensing (analog read on GPIO34)
- 2-relay fan speed control: OFF / LOW (resistor path GPIO26) / HIGH (direct GPIO25)
- LED/light control on GPIO32
- Dual-confirmation occupancy: camera AND ultrasonic must both confirm presence
- 2-second hold timer to prevent false negatives at detection boundary
- Serial Monitor debug output at 115200 baud

**Firmware — Camera Controller (`firmware/camera_controller/`)**
- ESP32-CAM (AI Thinker) motion detection firmware (`camera_controller.ino`)
- Pixel-difference algorithm on QQVGA grayscale frames (processed every 120ms)
- Noise filter: ignores differences < 200 to reduce environment noise
- Configurable motion threshold: `LOW_THRESH = 450`
- 300ms confirmation delay before signaling presence (anti-flicker)
- 2000ms off-delay before signaling absence
- Single digital output on GPIO13 (HIGH = person present)
- `camera_pins.h` supporting AI Thinker, WROVER Kit, M5Stack, TTGO, ESP Eye

**Firmware — Camera Web Server (`firmware/camera_webserver/`)**
- Full ESP32-CAM WiFi streaming server (`CameraWebServer.ino`)
- MJPEG live video stream via HTTP
- Web UI with camera settings (brightness, contrast, saturation, flip, etc.)
- Face detection + recognition capability (requires PSRAM)
- `partitions.csv` for 3MB APP partition (required for full feature set)
- `app_httpd.cpp` HTTP server handler
- `camera_index.h` embedded web interface

**Documentation**
- `README.md` — Complete project overview with system architecture, features, installation guide, results, and future scope
- `WIRING.md` — Full pin-by-pin wiring guide with voltage divider circuits, relay truth table, and troubleshooting
- `COMPONENTS.md` — Bill of Materials with costs, datasheets, power budget, and library list
- `PROJECT_STRUCTURE.md` — Repository layout guide
- `CONTRIBUTING.md` — Contribution workflow with Conventional Commits guide
- `CODE_OF_CONDUCT.md` — Contributor Covenant v2.1
- `SECURITY.md` — Vulnerability reporting + ESP32/IoT security best practices
- `CHANGELOG.md` — This file
- `CITATION.cff` — Academic citation file

**GitHub Configuration (`.github/`)**
- Issue templates: Bug Report, Feature Request, Hardware Issue
- Pull Request template with hardware testing checklist
- GitHub Actions: Arduino compile CI (`arduino-compile.yml`)
- GitHub Actions: Release CHANGELOG check (`release-check.yml`)
- `CODEOWNERS` — Auto-review assignment
- Issue template config with contact links

**Repository Structure**
- `firmware/` — Organized by controller with `main_controller/`, `camera_controller/`, `camera_webserver/`
- `hardware/` — Circuit diagrams
- `images/` — Project photos and diagrams
- `docs/` — Project report and presentation
- `assets/` — Poster and supplementary media
- `examples/` — Standalone sensor test sketch
- `.gitignore` — Arduino IDE, ESP32, PlatformIO, VS Code, secrets

---

## Version History

| Version | Date | Milestone |
|---|---|---|
| 1.0.0 | 2026-07-22 | Initial release — Innovescence 2026 |

---

[Unreleased]: https://github.com/Naveen-Prakash-SK/Nexora/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/Naveen-Prakash-SK/Nexora/releases/tag/v1.0.0
