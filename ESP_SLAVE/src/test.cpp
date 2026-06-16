/*
#include <Arduino.h>
#include "main_smoke.h"
#include "dht_sensor.h"
#include "main_light.h"

DHTsensor dht;
void MainDHT_Update();

void setup() {
  Serial.begin(115200);
  // Smoke module
  MainSmoke_Init();    
  Serial.println("Smoke Warning System Initialized");
  // DHT module
  dht.init();
  Serial.println("DHT & LCD System Initialized");
  // Light module
  MainLight_Init();
  Serial.println("Light Control System Initialized");
}

void loop() {
  // Smoke module
  MainSmoke_Update();  
  // DHT module
  MainDHT_Update();
  // Light module
  MainLight_Update(0,0,0,0);
  Serial.println("\n");
  delay(2000);

}


void MainDHT_Update() {
  bool success = dht.readSensorData();
  if (success) {
        dht.updateDisplay();
        Serial.print("Current Temp: ");
        Serial.print(dht.getTemperature());
        Serial.print("C | Hum: ");
        Serial.print(dht.getHumidity());
        Serial.println("%");

    } else {
        Serial.println("ERROR: Failed to read from sensor!");
        dht.displayMessage("DHT read fail", "Check sensor!", 50); 
    }
}



#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

#include "main_smoke.h"
#include "dht_sensor.h"
#include "main_light.h"

// --- CẤU HÌNH ESP-NOW ---
// MAC Address của ESP MASTER (Người nhận)
uint8_t broadcastAddress[] = {0x40, 0xF5, 0x20, 0x94, 0x95, 0xD8};

// Cấu trúc dữ liệu gửi đi (Phải giống hệt bên Master)
typedef struct struct_message {
  float temp;       // Nhiệt độ
  float hum;        // Độ ẩm
  bool gasWarning;  // Cảnh báo cháy
  int led1Status;   // Trạng thái đèn 1
  int led2Status;   // Trạng thái đèn 2
  int led3Status;   // Trạng thái đèn 3 (PIR)
  int fanStatus;    // Trạng thái quạt
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

// Hàm callback khi gửi xong
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nStatus gui goi tin: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Thanh cong" : "That bai");
}

// Khởi tạo các module
DHTsensor dht;

void setup() {
  Serial.begin(115200);

  // 1. Khởi tạo WiFi Station cho ESP-NOW
  WiFi.mode(WIFI_STA);

  // 2. Khởi tạo ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Loi khoi tao ESP-NOW");
    return;
  }
  esp_now_register_send_cb(OnDataSent);

  // 3. Đăng ký Peer (Master)
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Loi ket noi voi Master");
    return;
  }

  // 4. Khởi tạo các module Smart Home
  MainSmoke_Init();    
  dht.init();
  MainLight_Init();
  
  Serial.println("--- HE THONG SLAVE KHOI DONG HOAN TAT ---");
}

void loop() {
  // --- PHẦN 1: CẬP NHẬT CẢM BIẾN & MODULE ---
  MainSmoke_Update();  
  
  // Update DHT và hiển thị LCD
  if (dht.readSensorData()) {
      dht.updateDisplay();
  }

  // Update Light (Tạm thời để 0,0,0,0 vì chưa nhận lệnh điều khiển từ Master)
  MainLight_Update(0, 0, 0, 0); 

  // --- PHẦN 2: ĐÓNG GÓI DỮ LIỆU ---
  myData.temp = dht.getTemperature();
  myData.hum = dht.getHumidity();
  myData.gasWarning = MainSmoke_GetState(); // Hàm mới thêm ở bước 1
  myData.led1Status = MainLight_getLed1State();
  myData.led2Status = MainLight_getLed2State();
  myData.led3Status = MainLight_getLed3State();
  myData.fanStatus = MainLight_getFanState();

  // --- PHẦN 3: GỬI DỮ LIỆU SANG MASTER ---
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  if (result == ESP_OK) {
    Serial.println("Da gui du lieu sang Master");
  } else {
    Serial.println("Gui loi");
  }

  // Delay hợp lý để không spam đường truyền (2 giây là ổn cho nhiệt độ/khói)
  delay(2000); 
}

*/