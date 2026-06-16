#define BLYNK_TEMPLATE_ID "TMPL6-6iXxZSY"
#define BLYNK_TEMPLATE_NAME "Smart Home"
#define BLYNK_AUTH_TOKEN "q6whxjipgzr-Xb-KGwklCIV0_v3T2RAo"

// Cấu hình Blynk để giảm delay
#define BLYNK_PRINT Serial
#define BLYNK_HEARTBEAT 10  // Giảm heartbeat để phản hồi nhanh hơn

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#include "main_smoke.h"
#include "dht_sensor.h"
#include "main_light.h"

// WiFi credentials
char ssid[] = "Redmi Note 11S";
char pass[] = "00000000"; 

// Khởi tạo các module
DHTsensor dht;

// ============== QUẢN LÝ TRẠNG THÁI ==============
struct DeviceState {
  int fan;
  int led1;
  int led2;
  int led3;
  
  DeviceState() : fan(-1), led1(-1), led2(-1), led3(-1) {}
};

// Trạng thái từ Blynk
DeviceState blynkState;
// DeviceState lastBlynkState;

// Trạng thái từ Hardware
DeviceState hwState;
DeviceState lastHwState;

// Cờ báo thay đổi
bool blynkChanged[4] = {false, false, false, false}; // fan, led1, led2, led3

// ============== BLYNK CALLBACKS ==============
BLYNK_WRITE(V0) {  // Fan
  blynkState.fan = param.asInt();
  blynkChanged[0] = true;
  Serial.printf("[BLYNK] V0 (Fan) set to: %d\n", blynkState.fan);
}

BLYNK_WRITE(V1) {  // LED 1
  blynkState.led1 = param.asInt();
  blynkChanged[1] = true;
  Serial.printf("[BLYNK] V1 (LED1) set to: %d\n", blynkState.led1);
}

BLYNK_WRITE(V2) {  // LED 2
  blynkState.led2 = param.asInt();
  blynkChanged[2] = true;
  Serial.printf("[BLYNK] V2 (LED2) set to: %d\n", blynkState.led2);
}

BLYNK_WRITE(V3) {  // LED 3
  blynkState.led3 = param.asInt();
  blynkChanged[3] = true;
  Serial.printf("[BLYNK] V3 (LED3) set to: %d\n", blynkState.led3);
}

// Đồng bộ trạng thái khi kết nối Blynk
BLYNK_CONNECTED() {
  Serial.println("[BLYNK] Connected! Syncing states...");
  Blynk.syncAll();
  
  // Cập nhật trạng thái hiện tại lên Blynk
  Blynk.virtualWrite(V0, MainLight_getFanState());
  Blynk.virtualWrite(V1, MainLight_getLed1State());
  Blynk.virtualWrite(V2, MainLight_getLed2State());
  Blynk.virtualWrite(V3, MainLight_getLed3State());
}

// ============== HÀM ĐỒNG BỘ HARDWARE LÊN BLYNK ==============
void syncHardwareToBlynk() {
  // Đọc trạng thái hiện tại từ hardware
  hwState.fan = MainLight_getFanState();
  hwState.led1 = MainLight_getLed1State();
  hwState.led2 = MainLight_getLed2State();
  hwState.led3 = MainLight_getLed3State();
  
  // Kiểm tra và gửi thay đổi lên Blynk
  if (hwState.fan != lastHwState.fan) {
    Blynk.virtualWrite(V0, hwState.fan);
    lastHwState.fan = hwState.fan;
    Serial.printf("[HW->BLYNK] Fan: %d\n", hwState.fan);
  }
  
  if (hwState.led1 != lastHwState.led1) {
    Blynk.virtualWrite(V1, hwState.led1);
    lastHwState.led1 = hwState.led1;
    Serial.printf("[HW->BLYNK] LED1: %d\n", hwState.led1);
  }
  
  if (hwState.led2 != lastHwState.led2) {
    Blynk.virtualWrite(V2, hwState.led2);
    lastHwState.led2 = hwState.led2;
    Serial.printf("[HW->BLYNK] LED2: %d\n", hwState.led2);
  }
  
  if (hwState.led3 != lastHwState.led3) {
    Blynk.virtualWrite(V3, hwState.led3);
    lastHwState.led3 = hwState.led3;
    Serial.printf("[HW->BLYNK] LED3: %d\n", hwState.led3);
  }
}

// ============== HÀM GỬI DỮ LIỆU CẢM BIẾN ==============
void sendSensorData() {
  static unsigned long lastSensorTime = 0;
  
  if (millis() - lastSensorTime >= 2000) { // Gửi mỗi 2 giây
    float temp = dht.getTemperature();
    float hum = dht.getHumidity();
    int smoke = MainSmoke_GetState();
    
    Blynk.virtualWrite(V5, temp);
    Blynk.virtualWrite(V6, hum);
    Blynk.virtualWrite(V7, smoke);
    
    Serial.printf("[SENSOR] Temp: %.1f°C | Hum: %.1f%% | Smoke: %d\n", 
                  temp, hum, smoke);
    
    lastSensorTime = millis();
  }
}

// ============== SETUP ==============
void setup() {
  Serial.begin(115200);
  Serial.println("\n\n=================================");
  Serial.println("  SMART HOME SYSTEM STARTING");
  Serial.println("=================================");
  
  // Khởi tạo WiFi và Blynk
  Serial.print("Connecting to WiFi");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println(" OK!");
  
  // Khởi tạo các module
  Serial.print("Initializing Smoke Sensor...");
  MainSmoke_Init();
  Serial.println(" OK!");
  
  Serial.print("Initializing DHT Sensor...");
  dht.init();
  Serial.println(" OK!");
  
  Serial.print("Initializing Light Control...");
  MainLight_Init();
  Serial.println(" OK!");
  
  // Khởi tạo trạng thái ban đầu
  lastHwState.fan = MainLight_getFanState();
  lastHwState.led1 = MainLight_getLed1State();
  lastHwState.led2 = MainLight_getLed2State();
  lastHwState.led3 = MainLight_getLed3State();
  
  Serial.println("=================================");
  Serial.println("  SYSTEM READY!");
  Serial.println("=================================\n");
}

// ============== MAIN LOOP ==============
void loop() {
  // CRITICAL: Blynk.run() phải được gọi thường xuyên để đồng bộ nhanh
  Blynk.run();
  
  // ========== BƯỚC 1: CẬP NHẬT CẢM BIẾN ==========
  MainSmoke_Update();
  
  if (dht.readSensorData()) {
    dht.updateDisplay();
  }
  
  // ========== BƯỚC 2: XỬ LÝ LỆNH TỪ BLYNK VÀ BUTTON ==========
  // Truyền lệnh từ Blynk (nếu có) xuống MainLight_Update
  MainLight_Update(
    blynkChanged[0] ? blynkState.fan : -1,
    blynkChanged[1] ? blynkState.led1 : -1,
    blynkChanged[2] ? blynkState.led2 : -1,
    blynkChanged[3] ? blynkState.led3 : -1
  );
  
  // Reset cờ thay đổi
  for (int i = 0; i < 4; i++) {
    blynkChanged[i] = false;
  }
  
  // ========== BƯỚC 3: ĐỒNG BỘ HARDWARE LÊN BLYNK ==========
  // Kiểm tra và đồng bộ thay đổi từ nút nhấn vật lý NGAY LẬP TỨC
  syncHardwareToBlynk();
  
  // Gọi Blynk.run() thêm lần nữa để gửi dữ liệu ngay
  Blynk.run();
  
  // ========== BƯỚC 4: GỬI DỮ LIỆU CẢM BIẾN ==========
  sendSensorData();
  
  // Delay tối thiểu để đảm bộ đồng bộ nhanh (<0.5s)
  // 50ms = kiểm tra button mỗi 50ms, phát hiện và sync ngay lập tức
  delay(50);
}

// ============== HÀM BỔ TRỢ (NẾU CẦN) ==============

// Hàm reset toàn bộ hệ thống (có thể gọi từ Blynk terminal)
BLYNK_WRITE(V10) {  // Virtual pin V10 để reset
  if (param.asInt() == 1) {
    Serial.println("[SYSTEM] Resetting...");
    ESP.restart();
  }
}

// Hàm lấy thông tin trạng thái (debug)
void printSystemStatus() {
  Serial.println("\n========== SYSTEM STATUS ==========");
  Serial.printf("Fan: %d | LED1: %d | LED2: %d | LED3: %d\n", 
                hwState.fan, hwState.led1, hwState.led2, hwState.led3);
  Serial.printf("Temp: %.1f°C | Hum: %.1f%% | Smoke: %d\n",
                dht.getTemperature(), dht.getHumidity(), MainSmoke_GetState());
  Serial.println("===================================\n");
}