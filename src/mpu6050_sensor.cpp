#include "mpu6050_sensor.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Constructor
MPU6050Sensor::MPU6050Sensor() : initialized(false), mpu(nullptr) {
    mpu = new Adafruit_MPU6050();
}

// Initialize the sensor with custom I2C pins
bool MPU6050Sensor::init(int sda_pin, int scl_pin) {
    // Initialize I2C communication with custom pins
    Wire.begin(sda_pin, scl_pin);
    
    Adafruit_MPU6050* sensor = static_cast<Adafruit_MPU6050*>(mpu);
    
    // Try to initialize the MPU6050
    if (!sensor->begin()) {
        Serial.println("Failed to find MPU6050 chip");
        return false;
    }
    
    Serial.println("MPU6050 Found!");
    
    // Configure sensor settings
    sensor->setAccelerometerRange(MPU6050_RANGE_2_G);
    sensor->setGyroRange(MPU6050_RANGE_250_DEG);
    sensor->setFilterBandwidth(MPU6050_BAND_184_HZ);
    
    initialized = true;
    Serial.println("MPU6050 initialization complete");
    return true;
}

// Read all sensor data
bool MPU6050Sensor::readSensorData(SensorData& data) {
    if (!initialized) {
        return false;
    }
    
    Adafruit_MPU6050* sensor = static_cast<Adafruit_MPU6050*>(mpu);
    sensors_event_t accel, gyro, temp;
    
    // Get sensor readings
    sensor->getEvent(&accel, &gyro, &temp);
    
    // Store data in our structure
    data.accel_x = accel.acceleration.x;
    data.accel_y = accel.acceleration.y;
    data.accel_z = accel.acceleration.z;
    
    data.gyro_x = gyro.gyro.x;
    data.gyro_y = gyro.gyro.y;
    data.gyro_z = gyro.gyro.z;
    
    data.temperature = temp.temperature;
    
    return true;
}

// Print sensor data to serial in a formatted way
void MPU6050Sensor::printSensorData(const SensorData& data) {
    // Print accelerometer data
    Serial.print("Accel: ");
    Serial.print(data.accel_x, 2);
    Serial.print(", ");
    Serial.print(data.accel_y, 2);
    Serial.print(", ");
    Serial.print(data.accel_z, 2);
    
    // Print gyroscope data
    Serial.print(" | Gyro: ");
    Serial.print(data.gyro_x, 2);
    Serial.print(", ");
    Serial.print(data.gyro_y, 2);
    Serial.print(", ");
    Serial.print(data.gyro_z, 2);
    
    // Print temperature
    Serial.print(" | Temp: ");
    Serial.print(data.temperature, 1);
    Serial.println(" °C");
}

// Check if sensor is initialized
bool MPU6050Sensor::isInitialized() const {
    return initialized;
}