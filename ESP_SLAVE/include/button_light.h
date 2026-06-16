#pragma once
#include <Arduino.h>
class myButton {
    private:
        int pin;
        int state;
        int stateReg;
    public:
        myButton(int pin) {
            this->pin = pin;
        }
        void init() {
            pinMode(this->pin, INPUT_PULLUP);
            this->state = LOW;
        }
        void read() {
            stateReg = digitalRead(this->pin);
            if(stateReg == LOW) {
                state = !state;
            }
        }
        int getState() {
            return state;
        }
};