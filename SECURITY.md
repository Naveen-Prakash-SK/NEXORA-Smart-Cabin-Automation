# 🔒 Security Policy

## Supported Versions

The following versions of Nexora are currently supported with security updates:

| Version | Supported |
|---|---|
| 1.x.x (latest) | ✅ Supported |
| < 1.0 | ❌ Not supported |

---

## 🚨 Reporting a Vulnerability

If you discover a security vulnerability in this project, **please do NOT open a public GitHub issue**. Instead, report it privately to protect other users.

### How to Report

1. **Email**: Send a detailed report to **[naveenprakashsk1905@gmail.com]**
2. **Subject line**: `[SECURITY] Nexora — [Brief Description]`
3. **Include**:
   - Description of the vulnerability
   - Steps to reproduce
   - Potential impact
   - Suggested fix (optional)

### What to Expect

- **Acknowledgement**: Within **48 hours** of your report
- **Status Update**: Within **7 days** with assessment
- **Resolution**: We aim to resolve valid vulnerabilities within **30 days**
- **Credit**: If desired, we will credit you in the release notes

---

## 🛡 Security Best Practices for Users

When using this project, follow these security guidelines:

### ⚠️ Never Commit Secrets

Never hardcode or commit the following to your repository:

```cpp
// ❌ NEVER do this
#define WIFI_SSID     "MyHomeNetwork"
#define WIFI_PASSWORD "MySecret123"
#define API_KEY       "sk-abc123..."
```

✅ Instead, use a separate `secrets.h` file (already excluded in `.gitignore`):

```cpp
// secrets.h — NEVER commit this file
#define WIFI_SSID     "YOUR_SSID_HERE"
#define WIFI_PASSWORD "YOUR_PASSWORD_HERE"
```

And include it safely:
```cpp
#include "secrets.h"  // This file is in .gitignore
```

### 🔐 WiFi and Network Security

- Use WPA2 or WPA3 secured networks
- Never transmit sensitive data over unencrypted HTTP — use HTTPS or MQTT with TLS
- Use certificate verification for cloud connections
- Rotate credentials regularly

### 📡 Firmware Security

- Always verify the source of third-party libraries before including them
- Keep Arduino IDE, ESP32 board packages, and libraries up to date
- Disable unnecessary serial debug output in production firmware

### 🔋 Physical Security

- Restrict physical access to the device in production deployments
- Document and control who has access to programming interfaces (USB/JTAG)

---

## 📋 Known Security Considerations

| ID | Area | Description | Status |
|---|---|---|---|
| SEC-001 | Credentials | WiFi credentials must be externalized | ⚠️ User responsibility |
| SEC-002 | OTA Updates | OTA updates should use authentication | 🔧 Planned |
| SEC-003 | Serial Debug | Debug prints disabled in production | 📝 Document required |

---

## 📚 Security Resources

- [ESP32 Security Features — Espressif](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/security/index.html)
- [Arduino Security Best Practices](https://www.arduino.cc/en/Guide/security)
- [OWASP IoT Security](https://owasp.org/www-project-internet-of-things/)

---

*Last updated: 2026 | Maintained by Naveen Prakash SK*
