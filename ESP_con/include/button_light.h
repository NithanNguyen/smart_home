#pragma once
#include <Arduino.h>

class myButton {
    private:
        int pin;
        int state;              // trạng thái ON/OFF logic của nút (kiểu công tắc)

        int stableState;        // trạng thái ổn định sau khi chống dội (HIGH/LOW)
        int lastRawState;       // lần đọc thô gần nhất từ digitalRead

        unsigned long lastDebounceTime;       // thời điểm phát hiện thay đổi gần nhất
        const unsigned long debounceDelay = 50; // thời gian chống dội (ms)

    public:
        myButton(int pin) {
            this->pin = pin;
        }

        void init() {
            pinMode(this->pin, INPUT_PULLUP);

            // Với INPUT_PULLUP: trạng thái nghỉ là HIGH (chưa nhấn)
            this->state          = LOW;   // LED/relay mặc định OFF
            this->stableState    = HIGH;  // nút đang "nhả"
            this->lastRawState   = HIGH;
            this->lastDebounceTime = 0;
        }

        void read() {
            int reading = digitalRead(this->pin);

            // Nếu có thay đổi mức logic vừa đọc được -> reset bộ đếm thời gian chống dội
            if (reading != lastRawState) {
                lastRawState = reading;
                lastDebounceTime = millis();
            }

            // Chỉ khi mức đọc được giữ ổn định đủ lâu mới coi là thay đổi thật sự
            if ((millis() - lastDebounceTime) > debounceDelay) {
                // Đã ổn định và khác với trạng thái ổn định trước đó
                if (reading != stableState) {
                    stableState = reading;

                    // Phát hiện cạnh HIGH -> LOW (nhấn nút với wiring INPUT_PULLUP)
                    if (stableState == LOW) {
                        state = !state;   // toggle đúng 1 lần cho mỗi lần nhấn
                    }
                }
            }
        }

        int getState() {
            return state;
        }
};