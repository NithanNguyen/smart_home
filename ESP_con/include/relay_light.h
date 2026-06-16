#pragma once
#include <Arduino.h>
class relayControl {
    int pin;
    int state;
    public:
        relayControl(int pin) {
            state = 0;
            this->pin = pin;
            return;
        }
        void init() {
            pinMode(pin, OUTPUT);
            return;
        }
        void setState(int state1, int state2) {
                if(state1 == HIGH) {
                    this->state = state1;
                    digitalWrite(pin, this->state);
                } else {
                    if(state2 == HIGH) {
                        this->state = state2;
                        digitalWrite(pin, this->state);
                    } else {
                        this->state = LOW;
                        digitalWrite(pin, this->state);
                    }
                }
            return;
        }
        void setState(int state1, int state2, int state3) {
            if(state3 == HIGH) {
                this->state = state3;
                digitalWrite(pin, this->state);
            } else {
                if(state2 == HIGH) {
                    this->state = state2;
                    digitalWrite(pin, this->state);
                } else if(state1 == HIGH) {
                    this->state = state1;
                    digitalWrite(pin, this->state);
                } else {
                    this->state = LOW;
                    digitalWrite(pin, this->state);
                }
            }
        }
        void toggle() {
            this->state = (this->state == HIGH) ? LOW : HIGH;
            digitalWrite(pin, this->state);
        }
        int getState() {
            return state;
        }        
};