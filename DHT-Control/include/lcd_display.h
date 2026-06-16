#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <Arduino.h>

void setupLCD();
void displayData(float temp, float hum);
void displayMessage(String line1, String line2, int delayMs);
void clearLCD();

#endif