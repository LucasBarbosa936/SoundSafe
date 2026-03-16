#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int potPin = A0;
const int S0 = 2;
const int S1 = 3;

int noiseLevel = 0;

void setup() {
  pinMode(potPin, INPUT);
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  lcd.begin(16, 2);
  lcd.print("SoundSafe Ready");
  delay(1500);
  lcd.clear();
}

void loop() {
  int sensorValue = analogRead(potPin);
  noiseLevel = map(sensorValue, 0, 1023, 30, 100);
  lcd.setCursor(0, 0);
  lcd.print("Nivel: ");
  lcd.print(noiseLevel);
  lcd.print(" dB   ");

  if (noiseLevel <= 50) {
    digitalWrite(S1, LOW);
    digitalWrite(S0, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Status: Seguro   ");
  } 
  else if (noiseLevel <= 65) {
    digitalWrite(S1, LOW);
    digitalWrite(S0, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Status: Atencao  ");
  } 
  else if (noiseLevel <= 75) {
    digitalWrite(S1, HIGH);
    digitalWrite(S0, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Status: Risco    ");
  } 
  else {
    digitalWrite(S1, HIGH);
    digitalWrite(S0, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Nivel critico!   ");
  }

  delay(300);
}
