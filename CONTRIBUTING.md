# 🤝 Contributing to Nexora

Thank you for your interest in contributing to **Nexora**! We welcome contributions from everyone. Please read this guide before submitting any contributions.

---

## 📋 Table of Contents

- [Code of Conduct](#code-of-conduct)
- [How to Contribute](#how-to-contribute)
- [Development Setup](#development-setup)
- [Submitting Issues](#submitting-issues)
- [Submitting Pull Requests](#submitting-pull-requests)
- [Coding Standards](#coding-standards)
- [Commit Message Guidelines](#commit-message-guidelines)

---

## 📜 Code of Conduct

This project adheres to the [Code of Conduct](CODE_OF_CONDUCT.md). By participating, you are expected to uphold this code. Please report unacceptable behavior to [naveenprakashsk1905@gmail.com].

---

## 🚀 How to Contribute

There are many ways to contribute:

- 🐛 **Report bugs** — Open an [Issue](https://github.com/Naveen-Prakash-SK/Nexora/issues)
- 💡 **Suggest features** — Open an [Issue](https://github.com/Naveen-Prakash-SK/Nexora/issues) with label `enhancement`
- 🔧 **Fix bugs** — Submit a Pull Request
- 📝 **Improve documentation** — Fix typos, improve explanations, add examples
- 🧪 **Add examples** — Contribute usage examples in the `examples/` folder
- 🌍 **Translations** — Help translate documentation

---

## 🛠 Development Setup

### Prerequisites

- [Arduino IDE 2.x](https://www.arduino.cc/en/software) or VS Code with PlatformIO
- ESP32 board package installed
- Git

### Fork and Clone

```bash
# Fork the repository on GitHub first, then:
git clone https://github.com/Naveen-Prakash-SK/Nexora.git
cd Nexora

# Add upstream remote
git remote add upstream https://github.com/Naveen-Prakash-SK/Nexora.git
```

### Keep Your Fork Updated

```bash
git fetch upstream
git checkout main
git merge upstream/main
```

---

## 🐛 Submitting Issues

Before opening an issue, please:

1. **Search existing issues** to avoid duplicates
2. **Use the issue templates** provided on GitHub
3. **Provide detailed information**:
   - Board / hardware version
   - Arduino IDE / VS Code version
   - Firmware version
   - Steps to reproduce
   - Expected vs actual behavior
   - Serial monitor output (if applicable)
   - Relevant code snippets

---

## 🔀 Submitting Pull Requests

### Workflow

1. **Create a branch** from `main`:
   ```bash
   git checkout -b feature/your-feature-name
   # or
   git checkout -b fix/bug-description
   ```

2. **Make your changes**, following the [Coding Standards](#coding-standards)

3. **Test your changes** thoroughly on hardware

4. **Commit your changes**:
   ```bash
   git add .
   git commit -m "feat: add sensor averaging filter"
   ```

5. **Push your branch**:
   ```bash
   git push origin feature/your-feature-name
   ```

6. **Open a Pull Request** on GitHub with:
   - Clear title and description
   - Reference to any related issues (`Closes #123`)
   - Screenshots or serial output if applicable

### PR Requirements

- [ ] Code follows the [Coding Standards](#coding-standards)
- [ ] Changes are tested on actual hardware
- [ ] Documentation updated if needed
- [ ] No secrets or credentials included
- [ ] Commit messages follow the [guidelines](#commit-message-guidelines)

---

## 📐 Coding Standards

### Arduino / C++ Style

```cpp
// ✅ Good: descriptive names, comments
const int SENSOR_PIN = 34;          // GPIO pin for DHT22 sensor
const float TEMP_THRESHOLD = 30.0;  // Celsius — triggers alert above this

void readTemperature() {
    float temp = dht.readTemperature();
    if (isnan(temp)) {
        Serial.println("[ERROR] Sensor read failed");
        return;
    }
    Serial.print("[INFO] Temp: ");
    Serial.println(temp);
}

// ❌ Avoid: cryptic names, no comments
int x = 34;
void rt() { float t = dht.readTemperature(); Serial.println(t); }
```

**Rules:**
- Use `camelCase` for variables and functions
- Use `UPPER_SNAKE_CASE` for constants and `#define` macros
- Use `PascalCase` for classes and structs
- Add comments for non-obvious logic
- Keep functions short and single-purpose
- Use `Serial.print()` with meaningful prefixes: `[INFO]`, `[ERROR]`, `[DEBUG]`

---

## 💬 Commit Message Guidelines

Follow the [Conventional Commits](https://www.conventionalcommits.org/) specification:

```
<type>(<scope>): <short description>

[optional body]

[optional footer]
```

**Types:**

| Type | When to use |
|---|---|
| `feat` | New feature |
| `fix` | Bug fix |
| `docs` | Documentation only |
| `style` | Code formatting (no logic change) |
| `refactor` | Code restructure (no feature/fix) |
| `test` | Adding or updating tests |
| `chore` | Build process, dependencies |
| `hardware` | Hardware/wiring changes |

**Examples:**

```
feat(firmware): add WiFi reconnect logic
fix(sensor): handle NaN values from DHT22
docs(readme): update installation guide for Arduino IDE 2.x
hardware(wiring): update circuit for new relay module
```

---

## 🏷 Labels Reference

| Label | Meaning |
|---|---|
| `bug` | Something isn't working |
| `enhancement` | New feature request |
| `good first issue` | Good for newcomers |
| `help wanted` | Extra attention needed |
| `documentation` | Documentation improvements |
| `hardware` | Hardware-related issue |
| `wontfix` | This will not be worked on |

---

Thank you for contributing to Nexora! 🎉
