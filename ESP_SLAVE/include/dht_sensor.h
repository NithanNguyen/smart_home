#pragma once
#ifndef SENSOR_DISPLAY_H
#define SENSOR_DISPLAY_H

#include <Arduino.h>
#include <DHT.h> 
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#define DHT_PIN 26
#define DHT_TYPE DHT11

const int LCD_ADDRESS = 0x27;
const int LCD_COLS = 16;
const int LCD_ROWS = 2;
const int SDA_PIN = 21;
const int SCL_PIN = 22;

class DHTsensor {
private:
    DHT dht;
    LiquidCrystal_I2C lcd;
    float temperature;
    float humidity;

public:
    DHTsensor() : 
        dht(DHT_PIN, DHT_TYPE), 
        lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS) {
        temperature = -999.0;
        humidity = -999.0;
    }

    void init() {
        Wire.begin(SDA_PIN, SCL_PIN); 

        // Init LCD
        lcd.init();      
        lcd.backlight(); 

        lcd.setCursor(0, 0);
        lcd.print("Smarthome");
        lcd.setCursor(0, 1);
        lcd.print("SensorDHT Display");
        delay(1500);
        lcd.clear();
        dht.begin(); 
    }
    bool readSensorData() {
        float h = dht.readHumidity();
        float t = dht.readTemperature();
        if (isnan(h) || isnan(t)) {
            Serial.println("Failed to read from DHT sensor! Retaining old value.");
            return false; 
        } else {
            humidity = h;
            temperature = t;
            return true;
        }
    }

    void updateDisplay() {
        // --- Dòng 1: Hiển thị Nhiệt độ ---
        lcd.setCursor(0, 0);
        lcd.print("Temp: ");
        lcd.print(temperature, 1);
        lcd.print(" ");
        lcd.print((char)223); // Ký tự độ (°)
        lcd.print("C   "); 
        
        // --- Dòng 2: Hiển thị Độ ẩm ---
        lcd.setCursor(0, 1);
        lcd.print("Humidity: ");
        lcd.print(humidity, 1);
        lcd.print(" %  "); 
    }

    void displayMessage(String line1, String line2, int delayMs = 0) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(line1);
        lcd.setCursor(0, 1);
        lcd.print(line2);
        if (delayMs > 0) {
            delay(delayMs);
        }
    }
    float getTemperature() const { return temperature; }
    float getHumidity() const { return humidity; }
};

#endif
