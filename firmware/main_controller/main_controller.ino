#include <Wire.h>
#include <Adafruit_BMP280.h>

// -------- PINS --------
#define TRIG_PIN 5
#define ECHO_PIN 18
#define LDR_PIN 34

#define LIGHT_PIN 32

#define RELAY_LOW 26     // LOW speed relay (resistor path)
#define RELAY_HIGH 25    // HIGH speed relay (direct path)

#define CAM_PIN 27

// -------- SENSOR --------
Adafruit_BMP280 bmp;

// -------- VARIABLES --------
long duration;
float distance;
int ldrValue;

// -------- TIMING --------
unsigned long lastDetectedTime = 0;
const unsigned long HOLD_TIME = 2000;  // FIXED (was too small)

// -------- FAN CONTROL FUNCTIONS --------
void fanOff() {
  digitalWrite(RELAY_LOW, HIGH);
  digitalWrite(RELAY_HIGH, HIGH);
}

void fanLow() {
  digitalWrite(RELAY_LOW, LOW);
  digitalWrite(RELAY_HIGH, HIGH);
}

void fanHigh() {
  digitalWrite(RELAY_LOW, HIGH);
  digitalWrite(RELAY_HIGH, LOW);
}

void setup() {

  Serial.begin(115200);
  Wire.begin(21, 22);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LIGHT_PIN, OUTPUT);

  pinMode(RELAY_LOW, OUTPUT);
  pinMode(RELAY_HIGH, OUTPUT);

  pinMode(CAM_PIN, INPUT);

  // Safe startup
  fanOff();

  if (!bmp.begin(0x76)) {
    Serial.println("BMP280 not detected!");
    while (1);
  }

  Serial.println("SYSTEM READY (2-RELAY MODE)");
}

void loop() {

  float temperature = bmp.readTemperature();

  // -------- ULTRASONIC --------
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);
  distance = duration * 0.034 / 2;

  // -------- LDR --------
  ldrValue = analogRead(LDR_PIN);

  // -------- CAMERA --------
  bool camDetected = digitalRead(CAM_PIN);

  // -------- DETECTION --------
  if ((distance > 0 && distance < 45) && camDetected == HIGH) {
    lastDetectedTime = millis();
  }

  bool personPresent = (millis() - lastDetectedTime < HOLD_TIME);

  // -------- OUTPUT --------
  if (personPresent) {

    Serial.println("HUMAN CONFIRMED");

    // -------- LIGHT --------
    if (ldrValue > 750) {
      digitalWrite(LIGHT_PIN, HIGH);
    } else {
      digitalWrite(LIGHT_PIN, LOW);
    }

    // -------- FAN CONTROL --------
    if (temperature < 26) {
      fanOff();
      Serial.println("Fan OFF");
    }
    else if (temperature < 36) {
      fanHigh();
      Serial.println("Fan LOW");
    }
    else {
      fanLow();
      Serial.println("Fan HIGH");
    }

  } else {

    Serial.println("NO HUMAN");

    digitalWrite(LIGHT_PIN, LOW);
    fanOff();
  }

  // -------- DEBUG --------
  Serial.print("Dist: ");
  Serial.print(distance);
  Serial.print(" | Cam: ");
  Serial.print(camDetected);
  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.print(" | LDR: ");
  Serial.println(ldrValue);

  Serial.println("-------------------");

  delay(300);
}