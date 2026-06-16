#include <Arduino.h>
#include "dht_sensor.h"
#include "lcd_display.h"

void setup() {
    Serial.begin(115200); 
    delay(1000);

    setupDHT();
    setupLCD();
}

void loop() {
    float temperature = getTemperature();
    float humidity = getHumidity();

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.print(" %\t");
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" *C");

    if (temperature > -999.0 && humidity > -999.0) {
        displayData(temperature, humidity);
    } else {
        displayMessage("Loi Cam Bien!", "Kiem tra DHT22", 0);
    }
    
    delay(2000); 
}