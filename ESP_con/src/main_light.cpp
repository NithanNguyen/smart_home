#include "main_light.h"
#include "pir_light.h"
#include "relay_light.h"
#include "button_light.h"

#define RELAY_IN1 2
#define RELAY_IN2 27
#define RELAY_IN3 16
#define RELAY_IN4 17

#define BUTTON_LED1 19
#define BUTTON_LED2 18
#define BUTTON_LED3 25
#define BUTTON_FAN 23

#define PIR_SENSOR 35

// Khởi tạo đối tượng module
myButton buttonLed1(BUTTON_LED1);
myButton buttonFan(BUTTON_FAN);
myButton buttonLed2(BUTTON_LED2);
myButton buttonLed3(BUTTON_LED3);

relayControl led1(RELAY_IN2);
relayControl led2(RELAY_IN3);
relayControl led3(RELAY_IN4);
relayControl fan(RELAY_IN1);

pir pirSen(PIR_SENSOR);

// Biến lưu trạng thái hiện tại của relay (source of truth)
static int currentFanState = 0;
static int currentLed1State = 0;
static int currentLed2State = 0;
static int currentLed3State = 0;

// Biến lưu trạng thái button trước đó (để phát hiện toggle)
static int lastButtonFan = 0;
static int lastButtonLed1 = 0;
static int lastButtonLed2 = 0;
static int lastButtonLed3 = 0;

void MainLight_Init() {
  led1.init();
  led2.init();
  led3.init();
  fan.init();
  
  buttonLed1.init();
  buttonFan.init();
  buttonLed2.init();
  buttonLed3.init();
  
  pirSen.init();
  
  // Đọc trạng thái ban đầu
  delay(50);
  currentFanState = fan.getState();
  currentLed1State = led1.getState();
  currentLed2State = led2.getState();
  currentLed3State = led3.getState();
  
  // Đồng bộ với button class
  lastButtonFan = buttonFan.getState();
  lastButtonLed1 = buttonLed1.getState();
  lastButtonLed2 = buttonLed2.getState();
  lastButtonLed3 = buttonLed3.getState();
  
  Serial.println("[LIGHT] Module initialized");
  Serial.printf("[LIGHT] Initial states - Fan:%d LED1:%d LED2:%d LED3:%d\n", 
                currentFanState, currentLed1State, currentLed2State, currentLed3State);
}

void MainLight_Update(int fan_blynk, int led1_blynk, int led2_blynk, int led3_blynk) {
  // ========== ĐỌC TRẠNG THÁI BUTTON ==========
  buttonLed1.read();
  buttonLed2.read();
  buttonLed3.read();
  buttonFan.read();
  pirSen.updatePir();
  
  int currentButtonFan = buttonFan.getState();
  int currentButtonLed1 = buttonLed1.getState();
  int currentButtonLed2 = buttonLed2.getState();
  int currentButtonLed3 = buttonLed3.getState();
  
  // ========== XỬ LÝ FAN ==========
  if (fan_blynk != -1) {
    // Lệnh từ Blynk - set trực tiếp
    currentFanState = fan_blynk;
    fan.setState(currentFanState ? HIGH : LOW, currentFanState ? HIGH : LOW);
    Serial.printf("[LIGHT] Fan set by BLYNK to: %d\n", currentFanState);
  } else if (currentButtonFan != lastButtonFan) {
    // Button toggle - chỉ xử lý khi button state đổi
    currentFanState = currentButtonFan;
    fan.setState(currentFanState ? HIGH : LOW, currentFanState ? HIGH : LOW);
    Serial.printf("[LIGHT] Fan toggled by BUTTON to: %d\n", currentFanState);
  }
  lastButtonFan = currentButtonFan;
  
  // ========== XỬ LÝ LED1 ==========
  if (led1_blynk != -1) {
    currentLed1State = led1_blynk;
    led1.setState(currentLed1State ? HIGH : LOW, currentLed1State ? HIGH : LOW);
    Serial.printf("[LIGHT] LED1 set by BLYNK to: %d\n", currentLed1State);
  } else if (currentButtonLed1 != lastButtonLed1) {
    currentLed1State = currentButtonLed1;
    led1.setState(currentLed1State ? HIGH : LOW, currentLed1State ? HIGH : LOW);
    Serial.printf("[LIGHT] LED1 toggled by BUTTON to: %d\n", currentLed1State);
  }
  lastButtonLed1 = currentButtonLed1;
  
  // ========== XỬ LÝ LED2 ==========
  if (led2_blynk != -1) {
    currentLed2State = led2_blynk;
    led2.setState(currentLed2State ? HIGH : LOW, currentLed2State ? HIGH : LOW);
    Serial.printf("[LIGHT] LED2 set by BLYNK to: %d\n", currentLed2State);
  } else if (currentButtonLed2 != lastButtonLed2) {
    currentLed2State = currentButtonLed2;
    led2.setState(currentLed2State ? HIGH : LOW, currentLed2State ? HIGH : LOW);
    Serial.printf("[LIGHT] LED2 toggled by BUTTON to: %d\n", currentLed2State);
  }
  lastButtonLed2 = currentButtonLed2;
  
  // ========== XỬ LÝ LED3 (CÓ PIR) ==========
  if (pirSen.getState()) {
    // PIR ưu tiên cao nhất
    currentLed3State = 1;
    led3.setState(HIGH, HIGH, HIGH);
    Serial.println("[LIGHT] LED3 turned ON by PIR");
  } else if (led3_blynk != -1) {
    // Blynk override PIR
    currentLed3State = led3_blynk;
    led3.setState(currentLed3State ? HIGH : LOW, currentLed3State ? HIGH : LOW, LOW);
    Serial.printf("[LIGHT] LED3 set by BLYNK to: %d\n", currentLed3State);
  } else if (currentButtonLed3 != lastButtonLed3) {
    // Button toggle khi PIR off và không có lệnh Blynk
    currentLed3State = currentButtonLed3;
    led3.setState(currentLed3State ? HIGH : LOW, currentLed3State ? HIGH : LOW, LOW);
    Serial.printf("[LIGHT] LED3 toggled by BUTTON to: %d\n", currentLed3State);
  }
  lastButtonLed3 = currentButtonLed3;
}

// ========== HÀM LẤY TRẠNG THÁI ==========
int MainLight_getLed1State() {
  return currentLed1State;
}

int MainLight_getLed2State() {
  return currentLed2State;
}

int MainLight_getLed3State() {
  return currentLed3State;
}

int MainLight_getFanState() {
  return currentFanState;
}