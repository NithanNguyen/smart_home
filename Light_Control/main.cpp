#define BLYNK_TEMPLATE_ID "TMPL60X_tv03s"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "3ybIZ2RLQ-vNibN9iyTBSrChsJC78nqh"
#include "pir.h"
#include "relayControl.h"
#include "wifiSetup.h"
#include "myButton.h"
#define RELAY_IN1 2
#define RELAY_IN2 4 
#define BUTTON_LED 5
#define BUTTON_FAN 18
#define PIR_SENSOR 34
char ssid[] = "DANGGIABAO";
char pass[] = "abc123456";

wifiSetup myWifi(ssid, pass);
myButton buttonLed1(BUTTON_LED);
myButton buttonFan(BUTTON_FAN);
relayControl led(RELAY_IN1, V0);
relayControl fan(RELAY_IN2, V1);
pir pirSen(PIR_SENSOR);
int pirState;
int value;
int value1;
BLYNK_WRITE(V0) {
   value = param.asInt(); // 1 = bật, 0 = tắt
}
BLYNK_WRITE(V1) {
   value1 = param.asInt(); // 1 = bật, 0 = tắt
}
void setup() {
  Serial.begin(9600);
  myWifi.connect();
  led.init();
  fan.init();
  buttonLed1.init();
  buttonFan.init();
  pirSen.init();
  Blynk.config(BLYNK_AUTH_TOKEN);
  delay(2000);
}

void loop() {
  Blynk.run();
  buttonLed1.read();
  buttonFan.read();
  pirSen.updatePir();
  led.setState(pirSen.getState(), buttonLed1.getState(), value);
  fan.setState(buttonFan.getState(), value1);
}
