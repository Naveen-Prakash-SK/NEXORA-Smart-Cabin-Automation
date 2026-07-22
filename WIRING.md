# 🔌 Wiring Guide — Nexora Smart Cabin Energy Efficiency System

This document provides complete wiring and connection instructions for all hardware components in the Nexora system.

> ⚠️ **Safety Warning**: Always power off the circuit before modifying connections. The ESP32 operates at **3.3V logic** — do NOT connect 5V signals directly to GPIO pins without a level shifter.

---

## 📸 Circuit Diagram

![Circuit Diagram](hardware/circuit_diagram.png)

---

## 🗺 System Overview

The Nexora system uses **two separate ESP32 boards** connected via a single GPIO signal:

```
┌─────────────────────────────────┐      GPIO Signal      ┌─────────────────────────────────┐
│        ESP32-CAM                │ ──── GPIO13 → GPIO27 ──► │        ESP32 DevKit v1          │
│    (Camera Controller)          │                          │      (Main Controller)          │
│                                 │                          │                                 │
│  OV2640 Camera ──► Pixel Diff  │                          │  BMP280  ──► Temperature        │
│  QQVGA Grayscale               │                          │  HC-SR04 ──► Distance           │
│  Motion Detection              │                          │  LDR     ──► Ambient Light      │
│  Debounce: 300ms confirm       │                          │                                 │
│            2000ms off delay    │                          │  Relay Low  ──► Fan (Low)       │
│                                 │                          │  Relay High ──► Fan (High)      │
│  SIGNAL_PIN: GPIO13            │                          │  Light Pin  ──► LED/Bulb        │
└─────────────────────────────────┘                          └─────────────────────────────────┘
```

---

## 📋 Controller 1: ESP32 DevKit v1 (Main Controller)

### Connections at a Glance

| GPIO | Pin Name | Connected To | Direction |
|---|---|---|---|
| GPIO5 | TRIG_PIN | HC-SR04 Trigger | OUTPUT |
| GPIO18 | ECHO_PIN | HC-SR04 Echo | INPUT |
| GPIO34 | LDR_PIN | LDR divider output | INPUT (ADC) |
| GPIO32 | LIGHT_PIN | LED / light relay IN | OUTPUT |
| GPIO26 | RELAY_LOW | Fan low-speed relay IN | OUTPUT |
| GPIO25 | RELAY_HIGH | Fan high-speed relay IN | OUTPUT |
| GPIO27 | CAM_PIN | ESP32-CAM GPIO13 output | INPUT |
| GPIO21 | SDA | BMP280 SDA | I2C |
| GPIO22 | SCL | BMP280 SCL | I2C |
| 3V3 | Power | BMP280 VCC, LDR top rail | POWER |
| GND | Ground | All component GNDs | GROUND |
| VIN / 5V | Power | HC-SR04 VCC, Relay VCC | POWER (5V) |

---

### BMP280 Temperature + Pressure Sensor (I2C)

> BMP280 I2C address: **0x76** (SDO pin connected to GND)

| BMP280 Pin | ESP32 Pin | GPIO | Wire Color |
|---|---|---|---|
| VCC | 3V3 | — | Red |
| GND | GND | — | Black |
| SDA | GPIO21 | 21 | Blue |
| SCL | GPIO22 | 22 | Yellow |
| SDO | GND | — | Black (sets I2C address to 0x76) |
| CSB | 3V3 | — | Red (selects I2C mode) |

---

### HC-SR04 Ultrasonic Distance Sensor

> Powered at 5V. Echo pin outputs 5V — use a voltage divider (1kΩ + 2kΩ) to protect GPIO18.

| HC-SR04 Pin | ESP32 Pin | GPIO | Notes |
|---|---|---|---|
| VCC | VIN / 5V | — | 5V required |
| GND | GND | — | Common ground |
| TRIG | GPIO5 | 5 | Direct 3.3V signal OK |
| ECHO | GPIO18 | 18 | ⚠️ Use voltage divider: 1kΩ series + 2kΩ to GND |

**Echo Voltage Divider Circuit:**
```
HC-SR04 ECHO ──[1kΩ]──┬── GPIO18 (ESP32)
                       │
                      [2kΩ]
                       │
                      GND
```

---

### LDR (Light Dependent Resistor) — Voltage Divider

```
3.3V ──[LDR]──┬── GPIO34 (ADC reading)
               │
             [10kΩ]
               │
              GND
```

| Connection | Point |
|---|---|
| LDR top terminal | 3.3V |
| LDR bottom terminal + 10kΩ top | GPIO34 |
| 10kΩ bottom | GND |

> Higher LDR value = darker room. Light activates when reading > 750 (threshold in `config.h`).

---

### Relay Module — Fan Speed Control (2-Relay System)

> Relays are **active-LOW** (LOW = relay energized = contact closed).

| Relay Pin | ESP32 Pin | GPIO | Fan State |
|---|---|---|---|
| IN1 (Low Speed) | GPIO26 | 26 | LOW → Fan at resistor-limited speed |
| IN2 (High Speed) | GPIO25 | 25 | LOW → Fan at full speed |
| VCC | VIN / 5V | — | 5V power for relay coil |
| GND | GND | — | Common ground |

**Fan Speed Truth Table:**

| RELAY_LOW (GPIO26) | RELAY_HIGH (GPIO25) | Fan State |
|---|---|---|
| HIGH (not energized) | HIGH (not energized) | ❌ Fan OFF |
| LOW (energized) | HIGH (not energized) | 🔵 Fan LOW (resistor path) |
| HIGH (not energized) | LOW (energized) | 🔴 Fan HIGH (direct path) |

---

### LED / Light Load

| Connection | Point |
|---|---|
| GPIO32 | LED anode (through 220Ω resistor) |
| GND | LED cathode |

---

### Camera Signal Input

| ESP32-CAM | ESP32 Main | Notes |
|---|---|---|
| GPIO13 (SIGNAL_PIN) | GPIO27 (CAM_PIN) | HIGH = person detected |
| GND | GND | **Must share common ground** |

---

## 📋 Controller 2: ESP32-CAM AI Thinker (Camera Controller)

### Pin Mapping

| GPIO | Connected To | Direction | Notes |
|---|---|---|---|
| GPIO13 | → ESP32 Main GPIO27 | OUTPUT | HIGH when person detected |
| GPIO0 | FTDI TX (for flashing) | INPUT | Must be GND during upload |
| GPIO32 | PWDN (camera) | OUTPUT | Built-in to AI Thinker module |
| GPIO0, 5, 18–27, 34–36, 39 | OV2640 camera | I2S/I2C | Internal camera interface |
| 5V | USB / external 5V | POWER | Requires 5V input (internal LDO → 3.3V) |
| GND | Common GND | GROUND | Share with main ESP32 |

### Flashing ESP32-CAM (Requires FTDI)

| FTDI Pin | ESP32-CAM Pin | Notes |
|---|---|---|
| 5V | 5V | Power during flash |
| GND | GND | Common ground |
| TX | GPIO3 (RX0) | FTDI TX → CAM RX |
| RX | GPIO1 (TX0) | FTDI RX → CAM TX |
| GND | GPIO0 | **Short GPIO0 to GND only during upload** |

---

## ⚡ Power Distribution

| Rail | Source | Supplies |
|---|---|---|
| 3.3V | ESP32 onboard regulator | BMP280, LDR circuit |
| 5V (USB) | USB port / adapter | HC-SR04 VCC, Relay VCC |
| 5V (ESP32-CAM) | Separate USB or FTDI | ESP32-CAM module |
| GND | Common (linked) | All components — **common ground is critical** |

> 🔋 **Power Tip**: During demo/operation, use a dedicated 5V 2A USB adapter for each ESP32 board. Sharing power through a USB hub may cause brownout resets.

---

## 🛠 Assembly Tips

1. **Wire power first** — always connect VCC and GND before signal wires
2. **Use color codes**: Red=VCC, Black=GND, Blue=SDA, Yellow=SCL, Orange=signal
3. **Share a common GND** between both ESP32 boards — required for GPIO signal to work correctly
4. **Test each sensor independently** before assembling full circuit
5. **Run I2C scanner** to verify BMP280 is detected at address `0x76`
6. **Verify relay polarity** — relay IN pins are active-LOW on most 5V relay modules

---

## 🔍 Troubleshooting

| Problem | Likely Cause | Fix |
|---|---|---|
| `BMP280 not detected!` | Wrong I2C address or wiring | Check SDO → GND; verify SDA/SCL; run I2C scanner |
| Distance always 0 | ECHO not reaching GPIO or timeout | Check voltage divider; increase `ULTRASONIC_TIMEOUT_US` |
| Fan won't turn off | Relay wired backwards (NC vs NO) | Swap NO/NC terminals on relay |
| Camera signal always HIGH | `SIGNAL_PIN` floating | Add 10kΩ pull-down on GPIO27 of main ESP32 |
| ESP32-CAM won't upload | GPIO0 not grounded during flash | Connect GPIO0 to GND before clicking upload |
| Main ESP32 resets randomly | Power brownout | Use dedicated 5V 2A supply; add 100µF capacitor on VIN |
| LDR reads stuck at 0 | No pull-down resistor | Add 10kΩ resistor from GPIO34 to GND |

---

> 🧩 Full component list: [COMPONENTS.md](COMPONENTS.md)
> 📁 Repository layout: [PROJECT_STRUCTURE.md](PROJECT_STRUCTURE.md)

*Last updated: 2026 | Nexora — Smart Cabin Energy Efficiency System*
