#include "lcd_display.h"
#include <LiquidCrystal_I2C.h>

const int LCD_ADDRESS = 0x27;

const int LCD_COLS = 16;
const int LCD_ROWS = 2;

// GPIO 21 (SDA)
// GPIO 22 (SCL)
// Bạn không cần định nghĩa pin, chỉ cần nối dây vào đúng 2 chân này.

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);

void setupLCD() {
    Wire.begin(21, 22);
    lcd.init();      // Khởi động LCD
    lcd.backlight(); // Bật đèn nền
    
    lcd.setCursor(0, 0);
    lcd.print("Smarthome");
    lcd.setCursor(0, 1);
    lcd.print("Starting...");
    delay(1500);
    clearLCD();
}

void displayData(float temp, float hum) {
    lcd.setCursor(0, 0);
    lcd.print("Nhiet: ");
    lcd.print(temp, 1);
    lcd.print(" ");
    lcd.print((char)223); // In ký tự độ (°)
    lcd.print("C");
    
    // ---- Dòng 2: Hiển thị Độ ẩm ----
    lcd.setCursor(0, 1); // Về đầu dòng 1
    lcd.print("Do am: ");
    lcd.print(hum, 1); // In độ ẩm, với 1 số sau dấu phẩy
    lcd.print(" %");
    lcd.print(" "); // In khoảng trắng để xóa ký tự cũ
}

void displayMessage(String line1, String line2, int delayMs) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(line1);
    lcd.setCursor(0, 1);
    lcd.print(line2);
    if (delayMs > 0) {
        delay(delayMs);
    }
}

void clearLCD() {
    lcd.clear();
}