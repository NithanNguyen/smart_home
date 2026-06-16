#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

#define LED_PIN 2  

// Cấu trúc dữ liệu PHẢI GIỐNG HỆT SLAVE
typedef struct struct_message {
  float temp;       
  float hum;        
  bool gasWarning;  
  int led1Status;   
  int led2Status;   
  int led3Status;   
  int fanStatus;    
} struct_message;

struct_message incomingData;

// Callback khi nhận dữ liệu
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingDataBytes, int len) {
  memcpy(&incomingData, incomingDataBytes, sizeof(incomingData));
  
  Serial.println("\n--- DU LIEU TU SLAVE ---");
  Serial.print("Nhiet do: "); Serial.print(incomingData.temp); Serial.println(" C");
  Serial.print("Do am: "); Serial.print(incomingData.hum); Serial.println(" %");
  
  if (incomingData.gasWarning) {
    Serial.println("CANH BAO: PHAT HIEN KHOI/GAS !!!");
    // Tại đây bạn có thể code thêm: Kích hoạt Servo mở cửa, hú còi trên Master, v.v.
  } else {
    Serial.println("Khong khi: An toan");
  }

  Serial.print("Led 1: "); Serial.println(incomingData.led1Status);
  Serial.print("Led 2: "); Serial.println(incomingData.led2Status);
  Serial.print("Led 3 (PIR): "); Serial.println(incomingData.led3Status);
  Serial.print("Fan: "); Serial.println(incomingData.fanStatus);
}
 
void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Đăng ký hàm nhận
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
  Serial.println("Master San Sang Nhan Du Lieu...");

  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // Master rảnh rang để xử lý Keypad, Blynk, Servo trong vòng lặp này
  delay(100); 
  digitalWrite(LED_PIN, HIGH); 
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);
}