#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int r1 = 13, r2 = 12, l1 = 11, l2 = 10;
char t;
unsigned long lcdUpdateTime = 0;
unsigned long lcdUpdateInterval = 1000; 

void setup() {
  Serial.begin(9600);
  pinMode(r1, OUTPUT);   // right motors forward
  pinMode(r2, OUTPUT);   // right motors reverse
  pinMode(l1, OUTPUT);   // left motors forward
  pinMode(l2, OUTPUT);   // left motors reverse
  
  lcd.init();
  lcd.backlight();
}

void loop() {
  if (Serial.available()) {
    t = Serial.read();

    if (t == 'F') {
      digitalWrite(r1, LOW);
      digitalWrite(r2, HIGH);
      digitalWrite(l1, HIGH);
      digitalWrite(l2, LOW);
    } else if (t == 'B') {
      digitalWrite(r1, HIGH);
      digitalWrite(r2, LOW);
      digitalWrite(l1, LOW);
      digitalWrite(l2, HIGH);
    } else if (t == 'L') {
      digitalWrite(r1, HIGH);
      digitalWrite(r2, LOW);
      digitalWrite(l1, HIGH);
      digitalWrite(l2, LOW);
    } else if (t == 'R') {
      digitalWrite(r1, LOW);
      digitalWrite(r2, HIGH);
      digitalWrite(l1, LOW);
      digitalWrite(l2, HIGH);
    } else if (t == 'S') {
      digitalWrite(r1, LOW);
      digitalWrite(r2, LOW);
      digitalWrite(l1, LOW);
      digitalWrite(l2, LOW);
    }
  }

  unsigned long currentMillis = millis();

  // Update the LCD based on time interval
  if (currentMillis - lcdUpdateTime >= lcdUpdateInterval) {
    lcdUpdateTime = currentMillis;
    updateLCD();
  }
}

void updateLCD() {
  static int lcdState = 0;

  lcd.clear();
  switch (lcdState) {
    case 0:
      lcd.print("RESONANCE TECH");
      break;
    case 1: 
      lcd.print("WIRELESS");
      lcd.setCursor(0, 1);
      lcd.print("CHARGING");
      break;
    case 2:
      lcd.print("RECHARGE");
      break;
    case 3:
      lcd.print("CAR BALANCE:1560");
      break;
  }
  lcdState = (lcdState + 1) % 4;
}
