#include "main_smoke.h"

bool isGasDetected = false;
const int THRESHOLD_HIGH = 950;    // Ngưỡng bật (cao hơn)
const int THRESHOLD_LOW = 800;     // Ngưỡng tắt (thấp hơn)
const int SAMPLE_SIZE = 5;         // Lấy trung bình 5 lần đo

void MainSmoke_Init() {
  analogReadResolution(12);
  analogSetPinAttenuation(MQ2_PIN, ADC_11db);

  delay(5000); // Nung nóng cảm biến MQ-2

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
}

void MainSmoke_Update() {
  // Lấy trung bình của 5 lần đo để lọc nhiễu
  int mq2Sum = 0;
  for (int i = 0; i < SAMPLE_SIZE; i++) {
    mq2Sum += analogRead(MQ2_PIN);
    delay(10);  // Delay 10ms giữa các lần đo
  }
  int mq2Value = mq2Sum / SAMPLE_SIZE;
  
  float voltage = mq2Value * (3.3 / 4095.0);

  Serial.print("MQ-2 Value (avg): ");
  Serial.print(mq2Value);
  Serial.print(" | Voltage: ");
  Serial.println(voltage, 2);

  // Hysteresis: vùng chết để tránh dao động
  if (mq2Value > THRESHOLD_HIGH && !isGasDetected) {
    // Chỉ bật khi giá trị > 950 VÀ hiện tại đang OFF
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    isGasDetected = true;
    Serial.println("WARNING: GAS DETECTED!");
  } 
  else if (mq2Value < THRESHOLD_LOW && isGasDetected) {
    // Chỉ tắt khi giá trị < 800 VÀ hiện tại đang ON
    digitalWrite(RELAY_PIN, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    isGasDetected = false;
    Serial.println("Safe environment");
  }
}

bool MainSmoke_GetState() {
    return isGasDetected;
}