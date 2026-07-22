// ============================================================
//  Nexora — Example: Sensor Test
//  File: examples/sensor_test/sensor_test.ino
//
//  Purpose: Verify that your sensor is correctly wired and
//           reading data. Prints readings to Serial Monitor.
//
//  Board:  ESP32 DevKit v1
//  Baud:   115200
// ============================================================

// #include <[YourSensorLib].h>

// SensorClass sensor(SENSOR_PIN);

void setup() {
  Serial.begin(115200);
  Serial.println("=== Sensor Test ===");
  
  // sensor.begin();
  // if (!sensor.init()) {
  //   Serial.println("[ERROR] Sensor not found! Check wiring.");
  //   while (1);
  // }
  
  Serial.println("[INFO] Sensor initialized OK");
}

void loop() {
  // float value = sensor.read();
  // Serial.print("[DATA] Reading: ");
  // Serial.println(value);
  
  Serial.println("[INFO] Replace this with your sensor read code");
  delay(2000);
}
