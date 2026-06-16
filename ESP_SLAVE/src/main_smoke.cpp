#include "main_smoke.h"

bool isGasDetected = false; // Biến lưu trạng thái phát hiện khói hoặc khí gas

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
  int mq2Value = analogRead(MQ2_PIN);
  float voltage = mq2Value * (3.3 / 4095.0);


  Serial.print("MQ-2 Value: ");
  Serial.print(mq2Value);
  Serial.print(" | Voltage: ");
  Serial.println(voltage, 2);

  if (mq2Value > 900) {
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    isGasDetected = true;
    Serial.println("WARNING: GAS DETECTED!");
  } else {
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