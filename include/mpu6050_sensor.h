#ifndef MPU6050_SENSOR_H
#define MPU6050_SENSOR_H

#include <Arduino.h>

// Structure to hold sensor data
struct SensorData {
    // Accelerometer data (m/s²)
    float accel_x;
    float accel_y;
    float accel_z;
    
    // Gyroscope data (rad/s)
    float gyro_x;
    float gyro_y;
    float gyro_z;
    
    // Temperature (°C)
    float temperature;
};

// MPU6050 Sensor Class
class MPU6050Sensor {
public:
    // Constructor
    MPU6050Sensor();
    
    // Initialize the sensor with custom I2C pins
    bool init(int sda_pin = 23, int scl_pin = 21);
    
    // Read all sensor data
    bool readSensorData(SensorData& data);
    
    // Print sensor data to serial in a formatted way
    void printSensorData(const SensorData& data);
    
    // Check if sensor is initialized
    bool isInitialized() const;

private:
    bool initialized;
    void* mpu; // Forward declaration to avoid exposing Adafruit library in header
};

#endif // MPU6050_SENSOR_H