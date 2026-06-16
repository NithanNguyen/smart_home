#ifndef MAIN_SMOKE_H
#define MAIN_SMOKE_H

#include <Arduino.h>

// Cấu hình chân kết nối
#define MQ2_PIN       34
#define RELAY_PIN     4
#define BUZZER_PIN    5
#define LED_PIN       13

// Khai báo hàm giao tiếp giữa module và main
void MainSmoke_Init();     // Hàm khởi tạo hệ thống
void MainSmoke_Update();   // Hàm đọc cảm biến và điều khiển cảnh báo
bool MainSmoke_GetState(); // Hàm lấy trạng thái phát hiện khói/gas

#endif
