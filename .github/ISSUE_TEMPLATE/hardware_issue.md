---
name: 🔌 Hardware Issue
about: Report a wiring, component, or hardware compatibility issue
title: "[HARDWARE] "
labels: ["hardware"]
assignees: ""
---

## 🔌 Hardware Issue Description

<!-- Describe the hardware problem you're experiencing -->

## 🛠 Your Hardware Setup

| Component | Model | Connected To |
|---|---|---|
| Main MCU | ESP32 DevKit v1 | — |
| Camera MCU | ESP32-CAM (AI Thinker) | — |
| Temperature Sensor | BMP280 | I2C (SDA=21, SCL=22) |
| Ultrasonic | HC-SR04 | TRIG=5, ECHO=18 |
| Light Sensor | LDR | GPIO34 |
| Fan Relay Low | 5V Relay | GPIO26 |
| Fan Relay High | 5V Relay | GPIO25 |

*Edit the table to reflect your actual setup.*

## 📸 Wiring Photo or Diagram

<!-- Attach a photo of your wiring if possible -->

## 🔍 What You've Already Tried

<!-- List any troubleshooting steps you've already attempted -->
- [ ] Verified power connections (VCC and GND)
- [ ] Ran I2C scanner to verify BMP280 address
- [ ] Confirmed sensor with standalone test sketch
- [ ] Checked pull-up resistors on I2C lines

## 📎 Serial Output

```
Paste any relevant Serial Monitor output here
```
