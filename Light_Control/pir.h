#pragma once
#include <Arduino.h>
class pir {
    private:
        int state;
        int pin;
    public:
        pir(int pin) {
            this->pin = pin;
        }
        void init() {
            pinMode(pin, INPUT);
            this->state = LOW;
        }
        void updatePir() {
            this->state = digitalRead(pin);
        }
        int getState() {
            return this->state;
        }
};