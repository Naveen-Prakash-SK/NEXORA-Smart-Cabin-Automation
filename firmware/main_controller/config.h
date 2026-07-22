// ============================================================
//  Nexora — Main Controller Configuration
//  File: firmware/main_controller/config.h
//
//  Project: Smart Cabin Energy Efficiency System
//  Board:   ESP32 DevKit v1
//  Author:  Naveen Prakash SK
//  License: MIT
// ============================================================

#pragma once

// ─── Ultrasonic Sensor (HC-SR04) ────────────────────────────
#define TRIG_PIN        5     // GPIO5  — HC-SR04 Trigger
#define ECHO_PIN        18    // GPIO18 — HC-SR04 Echo

// ─── Light Sensor (LDR) ─────────────────────────────────────
#define LDR_PIN         34    // GPIO34 — LDR voltage divider (ADC1_CH6, input only)

// ─── Output: LED / Light Load ───────────────────────────────
#define LIGHT_PIN       32    // GPIO32 — Light relay or LED

// ─── Output: Fan Speed Relays (2-relay system) ──────────────
#define RELAY_LOW       26    // GPIO26 — LOW speed relay (resistor path)
#define RELAY_HIGH      25    // GPIO25 — HIGH speed relay (direct path)

// ─── Input: Camera Controller Signal ────────────────────────
#define CAM_PIN         27    // GPIO27 — HIGH = person detected by ESP32-CAM

// ─── I2C Bus (BMP280) ───────────────────────────────────────
#define I2C_SDA         21    // GPIO21 — I2C Data (default ESP32)
#define I2C_SCL         22    // GPIO22 — I2C Clock (default ESP32)
#define BMP280_ADDR   0x76    // BMP280 I2C address (SDO → GND)

// ─── Detection Thresholds ───────────────────────────────────
#define DISTANCE_THRESHOLD_CM   45.0f   // Person confirmed if dist < this
#define LDR_DARK_THRESHOLD      750     // Light ON if LDR > this (darker room)
#define TEMP_FAN_LOW_C         26.0f    // Fan OFF below this temperature
#define TEMP_FAN_HIGH_C        36.0f    // Fan HIGH above this temperature

// ─── Timing ─────────────────────────────────────────────────
#define HOLD_TIME_MS           2000     // Person detection hold time (ms)
#define LOOP_DELAY_MS           300     // Main loop delay (ms)
#define ULTRASONIC_TIMEOUT_US 30000     // pulseIn timeout (microseconds)

// ─── Serial ─────────────────────────────────────────────────
#define SERIAL_BAUD_RATE      115200
