#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>

#define LED_BUILTIN_RED 10
#define LED_BUILTIN_GREEN 9
const byte WIERSZE = 4;
const byte KOLUMNY = 4;

const String haslo = "123C";
const int PROBY = 4;
String podane_haslo = "";
int zliczanie = 1; // Zmienna globalna, żeby pamiętała numer próby

char przyciski[WIERSZE][KOLUMNY] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte pinyWierszy[WIERSZE] = {22, 23, 24, 25};
byte pinyKolumn[KOLUMNY]  = {26, 27, 28, 29};

LiquidCrystal_I2C lcd(0x27, 16, 2);
Keypad klawiatura = Keypad(makeKeymap(przyciski), pinyWierszy, pinyKolumn, WIERSZE, KOLUMNY);

void setup() {
  pinMode(LED_BUILTIN_RED, OUTPUT);
  pinMode(LED_BUILTIN_GREEN, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Podaj kod wstepu");
  lcd.setCursor(0, 1);
  lcd.print("4 znaki");
}

void loop() {
  if (zliczanie > PROBY) {
    return;
  }

  char klawisz = klawiatura.getKey();

  if (klawisz) {
    if (podane_haslo.length() == 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Proba ");
      lcd.print(zliczanie);
    }

    podane_haslo += klawisz;
    lcd.setCursor(podane_haslo.length() - 1, 1);
    lcd.print(klawisz);

    if (podane_haslo.length() == 4) {
      delay(300);

      if (podane_haslo == haslo) {
        digitalWrite(LED_BUILTIN_GREEN, HIGH);
        digitalWrite(LED_BUILTIN_RED, LOW);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Dostep przyznany");
        zliczanie = PROBY + 1; 
      } else {
        digitalWrite(LED_BUILTIN_GREEN, LOW);
        digitalWrite(LED_BUILTIN_RED, HIGH);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Zle haslo!");
        delay(1000);
        podane_haslo = "";
        zliczanie++;

        if (zliczanie <= PROBY) {
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Proba ");
          lcd.print(zliczanie);
        } else {
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Zablokowane!");
        }
      }
    }
  }
}