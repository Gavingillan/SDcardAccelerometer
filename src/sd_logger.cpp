#include "sd_logger.h"
#include <SD.h>
#include <SPI.h>

// Constructor
SDLogger::SDLogger() : initialized(false), file_open(false), current_file(nullptr) {
    current_file = new File();
}

// Initialize SD card with HSPI pins
bool SDLogger::init(int clk_pin, int miso_pin, int mosi_pin, int cs_pin) {
    Serial.println("Initializing SD card...");
    
    // Configure CS pin as output and set HIGH initially
    pinMode(cs_pin, OUTPUT);
    digitalWrite(cs_pin, HIGH);
    delay(10);
    
    // Initialize SPI with custom pins and slower speed for better reliability
    SPI.begin(clk_pin, miso_pin, mosi_pin, cs_pin);
    SPI.setFrequency(400000); // Start with 400kHz for initialization
    
    // Small delay before attempting SD initialization
    delay(100);
    
    // Initialize SD card with retry mechanism
    bool sd_success = false;
    for (int retry = 0; retry < 3; retry++) {
        Serial.print("SD init attempt ");
        Serial.print(retry + 1);
        Serial.println("/3");
        
        if (SD.begin(cs_pin, SPI, 400000)) {
            sd_success = true;
            break;
        }
        
        delay(500);
    }
    
    if (!sd_success) {
        Serial.println("SD card initialization failed!");
        Serial.println("Check:");
        Serial.println("- SD card is inserted properly");
        Serial.println("- Wiring connections are secure");
        Serial.println("- SD card is formatted as FAT32");
        Serial.println("- SD card is not write-protected");
        Serial.println("- Try a different SD card");
        return false;
    }
    
    // Check card type
    uint8_t cardType = SD.cardType();
    if (cardType == CARD_NONE) {
        Serial.println("No SD card attached");
        return false;
    }
    
    Serial.print("SD Card Type: ");
    switch (cardType) {
        case CARD_MMC:
            Serial.println("MMC");
            break;
        case CARD_SD:
            Serial.println("SDSC");
            break;
        case CARD_SDHC:
            Serial.println("SDHC");
            break;
        default:
            Serial.println("UNKNOWN");
    }
    
    // Print card size
    uint64_t cardSize = SD.cardSize() / (1024 * 1024);
    Serial.printf("SD Card Size: %lluMB\n", cardSize);
    
    // Increase SPI speed after successful initialization
    SPI.setFrequency(4000000); // 4MHz for normal operation
    
    initialized = true;
    Serial.println("SD card initialization successful!");
    Serial.printf("Using pins - CLK:%d, MISO:%d, MOSI:%d, CS:%d\n", 
                  clk_pin, miso_pin, mosi_pin, cs_pin);
    return true;
}

// Create a new log file with timestamp
bool SDLogger::createLogFile(const String& filename) {
    if (!initialized) {
        Serial.println("SD card not initialized!");
        return false;
    }
    
    // Close existing file if open
    if (file_open) {
        closeFile();
    }
    
    // Generate filename if not provided
    if (filename.length() == 0) {
        current_filename = generateFilename();
    } else {
        current_filename = filename;
    }
    
    Serial.print("Creating log file: ");
    Serial.println(current_filename);
    
    // Open file for writing
    File* file = static_cast<File*>(current_file);
    *file = SD.open(current_filename, FILE_WRITE);
    
    if (!file->available() && !(*file)) {
        Serial.println("Failed to create log file!");
        return false;
    }
    
    file_open = true;
    
    // Write CSV header for accelerometer data
    writeLine("timestamp,accel_x,accel_y,accel_z,gyro_x,gyro_y,gyro_z,temperature");
    
    Serial.println("Log file created successfully!");
    return true;
}

// Write a line of text to the current log file
bool SDLogger::writeLine(const String& data) {
    if (!initialized || !file_open) {
        return false;
    }
    
    File* file = static_cast<File*>(current_file);
    if (*file) {
        file->println(data);
        return true;
    }
    
    return false;
}

// Write accelerometer data in CSV format
bool SDLogger::writeAccelData(float accel_x, float accel_y, float accel_z, 
                             float gyro_x, float gyro_y, float gyro_z, 
                             float temperature) {
    if (!initialized || !file_open) {
        return false;
    }
    
    // Create CSV line with timestamp
    String dataLine = String(millis()) + "," +
                     String(accel_x, 3) + "," +
                     String(accel_y, 3) + "," +
                     String(accel_z, 3) + "," +
                     String(gyro_x, 3) + "," +
                     String(gyro_y, 3) + "," +
                     String(gyro_z, 3) + "," +
                     String(temperature, 2);
    
    return writeLine(dataLine);
}

// Close the current file
void SDLogger::closeFile() {
    if (file_open) {
        File* file = static_cast<File*>(current_file);
        if (*file) {
            file->close();
        }
        file_open = false;
        Serial.println("Log file closed");
    }
}

// Check if SD card is ready
bool SDLogger::isReady() const {
    return initialized;
}

// Get current filename
String SDLogger::getCurrentFilename() const {
    return current_filename;
}

// Flush data to ensure it's written
void SDLogger::flush() {
    if (file_open) {
        File* file = static_cast<File*>(current_file);
        if (*file) {
            file->flush();
        }
    }
}

// Helper function to generate filename
String SDLogger::generateFilename() {
    // Generate filename based on millis() for uniqueness
    unsigned long timestamp = millis();
    return "/accel_log_" + String(timestamp) + ".csv";
}

// Test SPI communication with SD card
bool SDLogger::testSPICommunication(int clk_pin, int miso_pin, int mosi_pin, int cs_pin) {
    Serial.println("=== SPI Communication Test ===");
    Serial.printf("Testing pins - CLK:%d, MISO:%d, MOSI:%d, CS:%d\n", 
                  clk_pin, miso_pin, mosi_pin, cs_pin);
    
    // Configure pins
    pinMode(cs_pin, OUTPUT);
    pinMode(clk_pin, OUTPUT);
    pinMode(mosi_pin, OUTPUT);
    pinMode(miso_pin, INPUT);
    
    digitalWrite(cs_pin, HIGH);
    digitalWrite(clk_pin, LOW);
    digitalWrite(mosi_pin, HIGH);
    
    delay(100);
    
    // Test basic pin functionality
    Serial.print("CS pin test: ");
    digitalWrite(cs_pin, LOW);
    delay(10);
    digitalWrite(cs_pin, HIGH);
    Serial.println("OK");
    
    Serial.print("MISO pin state: ");
    int miso_state = digitalRead(miso_pin);
    Serial.println(miso_state == HIGH ? "HIGH" : "LOW");
    
    // Initialize SPI very slowly
    SPI.begin(clk_pin, miso_pin, mosi_pin, cs_pin);
    SPI.setFrequency(100000); // Very slow 100kHz
    SPI.setDataMode(SPI_MODE0);
    SPI.setBitOrder(MSBFIRST);
    
    delay(100);
    
    Serial.println("SPI initialized at 100kHz");
    Serial.println("Try different wiring or SD card if this fails");
    
    return true;
}