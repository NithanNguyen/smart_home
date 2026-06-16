#include "dht_sensor.h"
#include "DHT.h"

// Khởi tạo đối tượng DHT
DHT dht(DHT_PIN, DHT_TYPE);

// --- Triển khai (viết code) cho các hàm ---

void setupDHT() {
    dht.begin(); // Khởi động cảm biến
    Serial.println("DHT22 sensor initialized!");
}

float getTemperature() {
    // Đọc nhiệt độ (mất 250ms)
    float t = dht.readTemperature();

    // Kiểm tra xem đọc có lỗi không (ví dụ: rút dây cảm biến)
    if (isnan(t)) {
        Serial.println("Failed to read temperature from DHT sensor!");
        return -999.0; // Trả về một giá trị lỗi
    } else {
        return t;
    }
}

float getHumidity() {
    float h = dht.readHumidity();

    if (isnan(h)) {
        Serial.println("Failed to read humidity from DHT sensor!");
        return -999.0; // Trả về một giá trị lỗi
    } else {
        return h;
    }
}