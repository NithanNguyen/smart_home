#ifndef MAIN_SMOKE_H
#define MAIN_SMOKE_H

#include <Arduino.h>

class SmokeDetector {
private:
    int mq2Pin;
    int relayPin;
    int buzzerPin;
    int ledPin;

    int threshold;

public:
    SmokeDetector();          
    void begin();
    int readMQ2();
    void process();
    void alarmOn();
    void alarmOff();
};

#endif
