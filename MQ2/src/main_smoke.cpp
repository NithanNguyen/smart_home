#include "main_smoke.h"

// Constructor
SmokeDetector::SmokeDetector() {
    // Pin configuration
    mq2Pin    = 34;
    relayPin  = 4;
    buzzerPin = 5;
    ledPin    = 13;

    threshold = 1500;
}

// Khởi tạo hệ thống
void SmokeDetector::begin() {
    Serial.begin(115200);

    analogReadResolution(12);
    analogSetPinAttenuation(mq2Pin, ADC_11db);

    delay(15000); // Nung MQ-2 để khởi động chính xác

    pinMode(relayPin, OUTPUT);
    pinMode(buzzerPin, OUTPUT);
    pinMode(ledPin, OUTPUT);

    digitalWrite(relayPin, LOW);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledPin, LOW);

    Serial.println("System ready.");
}

// Đọc cảm biến MQ-2 
int SmokeDetector::readMQ2() {
    int mq2Value = analogRead(mq2Pin);

    Serial.print("MQ-2 Value: ");
    Serial.print(mq2Value);

    return mq2Value;
}

// Điều khiển 
void SmokeDetector::alarmOn() {
    digitalWrite(relayPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);
}

void SmokeDetector::alarmOff() {
    digitalWrite(relayPin, LOW);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledPin, LOW);
}

// Xử lý logic 
void SmokeDetector::process() {
    int mq2Value = readMQ2();

    if (mq2Value > threshold) {
        alarmOn();
        Serial.println("  WARNING: GAS DETECTED!");
    } else {
        alarmOff();
        Serial.println("  Safe environment");
    }
}

