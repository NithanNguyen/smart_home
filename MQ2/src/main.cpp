#include "main_smoke.h"

SmokeDetector smoke;

void setup() {
    smoke.begin();
}

void loop() {
    smoke.process();
    delay(1000);
}
