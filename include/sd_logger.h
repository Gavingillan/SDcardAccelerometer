#ifndef SD_LOGGER_H
#define SD_LOGGER_H

#include <Arduino.h>

// SD Card Logger Class
class SDLogger {
public:
    // Constructor
    SDLogger();
    
    // Initialize SD card with safe pins (avoiding strapping pins)
    bool init(int clk_pin = 18, int miso_pin = 19, int mosi_pin = 23, int cs_pin = 5);
    
    // Create a new log file with timestamp
    bool createLogFile(const String& filename = "");
    
    // Write a line of text to the current log file
    bool writeLine(const String& data);
    
    // Write accelerometer data in CSV format
    bool writeAccelData(float accel_x, float accel_y, float accel_z, 
                       float gyro_x, float gyro_y, float gyro_z, 
                       float temperature);
    
    // Close the current file
    void closeFile();
    
    // Check if SD card is ready
    bool isReady() const;
    
    // Get current filename
    String getCurrentFilename() const;
    
    // Flush data to ensure it's written
    void flush();
    
    // Test SPI communication with SD card
    bool testSPICommunication(int clk_pin, int miso_pin, int mosi_pin, int cs_pin);

private:
    bool initialized;
    String current_filename;
    bool file_open;
    void* current_file; // Forward declaration to avoid exposing SD library in header
    
    // Helper function to generate filename
    String generateFilename();
};

#endif // SD_LOGGER_H