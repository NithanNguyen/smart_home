#pragma once
#include <Arduino.h>
#include <BlynkSimpleEsp32.h>
class relayControl {
    int pin;
    int state;
    int virtualPin;
    public:
        relayControl(int pin, int virtualPin) {
            state = 0;
            this->pin = pin;
            this->virtualPin = virtualPin;
            return;
        }
        void init() {
            pinMode(pin, OUTPUT);
            return;
        }
        void setState(int state, int stateVirtualPin) {
            if(stateVirtualPin == HIGH) {
                this->state = stateVirtualPin;
                digitalWrite(pin, this->state);
            } else {
                if(state == HIGH) {
                    this->state = state;
                    digitalWrite(pin, this->state);
                } else {
                    this->state = LOW;
                    digitalWrite(pin, this->state);
                }
            }
            Blynk.virtualWrite(this->virtualPin, this->state);
            return;
        }
        void setState(int state1, int state2, int stateVirtualPin) {
            if(stateVirtualPin == HIGH) {
                this->state = stateVirtualPin;
                digitalWrite(pin, this->state);
            } else {
                if(state1 == HIGH) {
                    this->state = state1;
                    digitalWrite(pin, this->state);
                } else if(state2 == HIGH) {
                    this->state = state2;
                    digitalWrite(pin, this->state);
                }else {
                    this->state = LOW;
                    digitalWrite(pin, this->state);
                }
                Blynk.virtualWrite(this->virtualPin, this->state);
            }
            return;
        }
        int getState() {
            return state;
        }        
};