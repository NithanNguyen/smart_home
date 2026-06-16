#pragma once
#include <WiFi.h>
#include <WiFiClient.h>

class wifiSetup {
    private:
        char ssid[20];
        char pass[20];
    public:
        wifiSetup(const char*ssid, const char*pass) {
            strcpy(this->ssid, ssid);
            strcpy(this->pass, pass);
        }
        void connect() {
            int count = 0;
            Serial.print("Bat dau ket noi wifi");
            WiFi.begin(ssid, pass);
            while (WiFi.status() != WL_CONNECTED) {
                delay(500);
                Serial.print(".");
                count++;
                if (count > 20) {
                    Serial.println("\nKết nối thất bại!");
                    Serial.print("Trạng thái WiFi: ");
                    Serial.println(WiFi.status());
                    return;
                }
            }
            Serial.println("\n WiFi connected!");
            Serial.print("Địa chỉ IP: ");
            Serial.println(WiFi.localIP()); 
            return;
        }
};