# 📁 Project Structure — Nexora

Complete repository layout for the **Nexora Smart Cabin Energy Efficiency System**.

---

## Repository Tree

```
Nexora/
│
├── README.md                              ← Project overview (start here)
├── LICENSE                                ← MIT License
├── .gitignore                             ← Git exclusions (Arduino/ESP32/VS Code)
├── CONTRIBUTING.md                        ← How to contribute
├── CODE_OF_CONDUCT.md                     ← Community standards
├── SECURITY.md                            ← Vulnerability reporting policy
├── CHANGELOG.md                           ← Version history
├── PROJECT_STRUCTURE.md                   ← This file
├── COMPONENTS.md                          ← Bill of Materials
├── WIRING.md                              ← Complete wiring guide
├── CITATION.cff                           ← Academic citation metadata
│
├── .github/                               ← GitHub platform configuration
│   ├── CODEOWNERS                         ← Auto-review assignment rules
│   ├── PULL_REQUEST_TEMPLATE.md           ← PR checklist for contributors
│   ├── ISSUE_TEMPLATE/                    ← Structured issue forms
│   │   ├── config.yml                     ← Template selector configuration
│   │   ├── bug_report.md                  ← Bug report form
│   │   ├── feature_request.md             ← Feature request form
│   │   └── hardware_issue.md              ← Hardware/wiring issue form
│   └── workflows/                         ← GitHub Actions CI/CD
│       ├── arduino-compile.yml            ← Compile check + secret scan
│       └── release-check.yml             ← CHANGELOG verification on release
│
├── firmware/                              ← All Arduino source code
│   ├── README.md                          ← Firmware upload instructions
│   │
│   ├── main_controller/                   ← ESP32 DevKit v1
│   │   ├── main_controller.ino            ← Main loop: sensors + decision + relay
│   │   └── config.h                       ← GPIO pins, thresholds, timing constants
│   │
│   ├── camera_controller/                 ← ESP32-CAM (AI Thinker)
│   │   ├── camera_controller.ino          ← Pixel-diff motion detection
│   │   └── camera_pins.h                  ← Pin config for multiple CAM models
│   │
│   └── camera_webserver/                  ← ESP32-CAM (optional WiFi stream)
│       ├── CameraWebServer.ino            ← WiFi MJPEG streaming entry point
│       ├── app_httpd.cpp                  ← HTTP server + face detection handler
│       ├── camera_index.h                 ← Embedded web UI (gzip HTML ~150KB)
│       ├── camera_pins.h                  ← Camera pin configuration
│       └── partitions.csv                 ← 3MB APP partition table
│
├── hardware/                              ← Circuit & schematic files
│   ├── README.md                          ← Hardware folder guide
│   └── circuit_diagram.png                ← Full wiring diagram
│
├── images/                                ← README images & project visuals
│   ├── README.md                          ← Images folder guide
│   ├── banner.png                         ← Project banner (header of README)
│   ├── architecture.png                   ← System block diagram
│   ├── prototype.jpg                      ← Physical prototype photo
│   ├── demo1.png                          ← Demo / result image 1
│   ├── demo2.png                          ← Demo / result image 2
│   ├── demo3.png                          ← Demo / result image 3
│   └── demo4.png                          ← Demo / result image 4
│
├── docs/                                  ← Project documentation files
│   ├── README.md                          ← Docs folder guide
│   └── Presentation.pptx                  ← Project presentation slides
│
├── assets/                                ← Supplementary media
│   ├── README.md                          ← Assets folder guide
│   └── poster.pdf                         ← Conference/showcase poster
│
└── examples/                              ← Standalone example sketches
    ├── README.md                          ← Examples folder guide
    └── sensor_test/
        └── sensor_test.ino                ← Isolated sensor verification sketch
```

---

## Firmware Module Responsibilities

| Module | Board | Key Responsibility |
|---|---|---|
| `main_controller` | ESP32 DevKit v1 | Reads BMP280, HC-SR04, LDR; dual-confirm occupancy; drives 2 relays + LED |
| `camera_controller` | ESP32-CAM AI Thinker | Pixel-diff motion on QQVGA frames; digital signal output on GPIO13 |
| `camera_webserver` | ESP32-CAM AI Thinker | Optional MJPEG WiFi stream + face detection (independent from main system) |

---

## File Naming Conventions

| Type | Convention | Example |
|---|---|---|
| Folders | `lowercase_snake_case` | `main_controller/`, `camera_webserver/` |
| Arduino sketches | `module_name.ino` (matches folder) | `main_controller.ino` |
| Header files | `lowercase.h` | `config.h`, `camera_pins.h` |
| Images | `descriptive_name.ext` | `architecture.png`, `prototype.jpg` |
| Documents | `Title_Case.ext` | `Presentation.pptx` |
| GitHub configs | `UPPER_CASE.md` or `.yml` | `PULL_REQUEST_TEMPLATE.md` |

---

## Key Design Decisions

| Decision | Rationale |
|---|---|
| Separate ESP32 + ESP32-CAM | Prevents camera I2S bus conflict with other peripherals |
| Single GPIO signal (GPIO13 → GPIO27) | Simple, reliable, noise-immune inter-board communication |
| AND-gate occupancy logic | Reduces false positives: both sensors must agree |
| QQVGA grayscale pixel-diff | Lightweight enough to run on ESP32-CAM without PSRAM pressure |
| Active-LOW relays | Standard for most 5V relay modules; safer default-off behavior |
| `config.h` separate from sketch | Centralizes all tunable parameters for easy adjustment |

---

*Last updated: 2026 | Nexora — Smart Cabin Energy Efficiency System*
