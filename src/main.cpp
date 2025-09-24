#include <Arduino.h>
#include "mpu6050_sensor.h"
#include "sd_logger.h"

// Create sensor and logger instances
MPU6050Sensor sensor;
SDLogger logger;
SensorData data;

// Logging control variables
unsigned long last_log_time = 0;
const unsigned long LOG_INTERVAL = 100; // Log every 100ms (10Hz to SD card)
unsigned long log_count = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("MPU6050 + SD Card Data Logger");
  Serial.println("==============================");
  
  // Initialize the MPU6050 sensor with custom pins (SDA=23, SCL=21)
  Serial.println("Initializing MPU6050...");
  if (!sensor.init(23, 21)) {
    Serial.println("MPU6050 initialization failed!");
    while (1) {
      delay(1000);
    }
  }
  
  // Try alternative pins if the first set doesn't work
  // CLK=14, MISO=2, MOSI=15, CS=13 (avoiding shared pins completely)
  // Serial.println("Testing SD Card SPI Communication...");
  // logger.testSPICommunication(14, 2, 15, 13);
  
  Serial.println("Initializing SD Card...");
  if (!logger.init(14, 2, 15, 13)) {
    Serial.println("SD card initialization failed!");
    Serial.println("Continuing without logging...");
  } else {
    // Create a new log file
    if (logger.createLogFile()) {
      Serial.print("Logging to file: ");
      Serial.println(logger.getCurrentFilename());
    }
  }
  
  Serial.println("Setup complete");
  Serial.println("Format: Accel X, Y, Z (m/s²), Gyro X, Y, Z (rad/s), Temp (°C)");
  Serial.println("Data will be logged to SD card every 100ms");
  delay(100);
}

void loop() {
  unsigned long current_time = millis();
  
  // Read sensor data
  if (sensor.readSensorData(data)) {
    // Print the data to serial (every loop - high frequency)
    sensor.printSensorData(data);
    
    // Log to SD card at lower frequency to avoid overwhelming the card
    if (logger.isReady() && (current_time - last_log_time >= LOG_INTERVAL)) {
      if (logger.writeAccelData(data.accel_x, data.accel_y, data.accel_z,
                               data.gyro_x, data.gyro_y, data.gyro_z,
                               data.temperature)) {
        log_count++;
        
        // Flush data every 50 writes to ensure data is saved
        if (log_count % 50 == 0) {
          logger.flush();
          Serial.print("Logged ");
          Serial.print(log_count);
          Serial.println(" records to SD card");
        }
      }
      last_log_time = current_time;
    }
  } else {
    Serial.println("Failed to read sensor data");
  }
  
  delay(10); // Wait 10ms between readings (~100Hz sampling rate for serial)
}