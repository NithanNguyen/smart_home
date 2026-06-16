#ifndef DHT_SENSOR_H
#define DHT_SENSOR_H

#include <Arduino.h>
#define DHT_PIN 4 
#define DHT_TYPE DHT11

void setupDHT();

// Hàm này để đọc nhiệt độ
float getTemperature();

// Hàm này để đọc độ ẩm
float getHumidity();

#endif