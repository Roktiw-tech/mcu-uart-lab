#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

#define LED_BUILTIN_RED 10
#define LED_BUILTIN_GREEN 9
#define SS_PIN 53 
#define RST_PIN 8
#define PRZYCISK 7 

const String MOJA_KARTA = "04 76 39 40";

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 rfid(SS_PIN, RST_PIN);

void Reset(){
  lcd.setCursor(0,0);
  lcd.print("Przyloz karte");
  lcd.setCursor(0,1);
  lcd.print("zeby wlaczyc");

  digitalWrite(LED_BUILTIN_GREEN, LOW);
  digitalWrite(LED_BUILTIN_RED, LOW);


}

void setup() {
  pinMode(LED_BUILTIN_RED, OUTPUT);
  pinMode(LED_BUILTIN_GREEN, OUTPUT);
  pinMode(PRZYCISK, INPUT_PULLUP);
  SPI.begin();
  rfid.PCD_Init();
  lcd.init();
  lcd.backlight();
  Serial.begin(115200);
  lcd.setCursor(0,0);
  lcd.print("Przyloz karte");
  lcd.setCursor(0,1);
  lcd.print("zeby wlaczyc");
}

void loop() {

  if(digitalRead(PRZYCISK) == LOW){
    Reset();
    delay(200); 
    return;

  }
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }
  String odczytaneUID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    odczytaneUID += String(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    odczytaneUID += String(rfid.uid.uidByte[i], HEX);
  }

  odczytaneUID.toUpperCase();
  odczytaneUID.trim();  

  if(odczytaneUID == MOJA_KARTA){
    digitalWrite(LED_BUILTIN_GREEN, HIGH);
    digitalWrite(LED_BUILTIN_RED, LOW);
    lcd.setCursor(0,0);
    lcd.print("MASZYNA ON               ");
    lcd.setCursor(0,1);
    lcd.print("                 ");
  }

  if(odczytaneUID != MOJA_KARTA){
    digitalWrite(LED_BUILTIN_GREEN, LOW);
    digitalWrite(LED_BUILTIN_RED, HIGH);
    lcd.setCursor(0,0);
    lcd.print("MASZYNA OFF               ");
    lcd.setCursor(0,1);
    lcd.print("                 ");
  }
  rfid.PICC_HaltA();
}