#include <Arduino.h>

#define LED_BUILTIN 10


void setup() {

  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("Dioda on");
  delay(1000);          
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("Dioda of");
  delay(1000);            

}

