#ifndef MAIN_LIGHT_H
#define MAIN_LIGHT_H

#include <Arduino.h>

// Khai báo hàm khởi tạo và vòng lặp chính cho module light
void MainLight_Init();
void MainLight_Update(int fan_blynk, int led1_blynk, int led2_blynk, int led3_blynk);

// --- THÊM CÁC DÒNG NÀY ĐỂ SỬA LỖI ---
int MainLight_getLed1State();
int MainLight_getLed2State();
int MainLight_getLed3State();
int MainLight_getFanState();

#endif