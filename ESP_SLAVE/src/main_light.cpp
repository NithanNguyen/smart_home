#include "main_light.h"
#include "pir_light.h"
#include "relay_light.h"
#include "button_light.h"

#define RELAY_IN1 2
#define RELAY_IN2 27
#define RELAY_IN3 16
#define RELAY_IN4 17
#define BUTTON_LED1 19
#define BUTTON_LED2 18
#define BUTTON_LED3 25
#define BUTTON_FAN 23
#define PIR_SENSOR 35

// Khởi tạo đối tượng module
myButton buttonLed1(BUTTON_LED1);
myButton buttonFan(BUTTON_FAN);
myButton buttonLed2(BUTTON_LED2);
myButton buttonLed3(BUTTON_LED3);
relayControl led1(RELAY_IN2);
relayControl led2(RELAY_IN3);
relayControl led3(RELAY_IN4);
relayControl fan(RELAY_IN1);
pir pirSen(PIR_SENSOR);

void MainLight_Init() {
  led1.init();
  led2.init();
  led3.init();
  fan.init();
  buttonLed1.init();
  buttonFan.init();
  buttonLed2.init();
  buttonLed3.init();
  pirSen.init();
}

void MainLight_Update(int fan_blynk, int led1_blynk, int led2_blynk, int led3_blynk) {
  buttonLed1.read();
  buttonLed2.read();
  buttonLed3.read();
  buttonFan.read();
  //Serial.println(buttonLed2.getState());
  //Serial.println(buttonLed3.getState());
  pirSen.updatePir();
  fan.setState(fan_blynk, buttonFan.getState());
  led1.setState(led1_blynk, buttonLed1.getState());
  led2.setState(led2_blynk, buttonLed2.getState());
  led3.setState(pirSen.getState(), buttonLed3.getState(), led3_blynk);
  delay(200);
}

int MainLight_getLed1State() {
  return led1.getState();
}
int MainLight_getLed2State() {
  return led2.getState();
}
int MainLight_getLed3State() {
  return led3.getState();
}
int MainLight_getFanState() {
  return fan.getState();
}
