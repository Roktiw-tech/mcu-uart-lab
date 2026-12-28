#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define LED_BUILTIN_RED 10
#define LED_BUILTIN_GREEN 9
#define PRZYCISK 8

bool stanMaszyny = false;         
int ostatniStanPrzycisku = HIGH;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void aktualizujStan() {
  lcd.setCursor(0, 0);
  if (stanMaszyny) {
    digitalWrite(LED_BUILTIN_RED, LOW);
    digitalWrite(LED_BUILTIN_GREEN, HIGH);
    lcd.print("Maszyna on ");
  } else {
    digitalWrite(LED_BUILTIN_RED, HIGH);
    digitalWrite(LED_BUILTIN_GREEN, LOW);
    lcd.print("Maszyna off");
  }
}

void setup() {
  pinMode(LED_BUILTIN_RED, OUTPUT);
  pinMode(LED_BUILTIN_GREEN, OUTPUT);
  pinMode(PRZYCISK, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  Serial.begin(115200);

  aktualizujStan();
}

void loop() {
  int aktualnyStanPrzycisku = digitalRead(PRZYCISK);

  if (aktualnyStanPrzycisku == LOW && ostatniStanPrzycisku == HIGH) {
    stanMaszyny = !stanMaszyny;
    aktualizujStan();
    delay(50);                  
  }

  ostatniStanPrzycisku = aktualnyStanPrzycisku;
}