#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // try 0x3F if no text appears

const byte IR_IN  = 2;                // outer sensor
const byte IR_OUT = 3;                // inner sensor
const unsigned long TIMEOUT  = 2000;  // ms allowed to reach the second sensor
const unsigned long CLEAR_MS = 100;   // both sensors must stay clear this long

enum State { IDLE, FROM_IN, FROM_OUT, WAIT_CLEAR };
State state = IDLE;

long inCount = 0, outCount = 0, inside = 0;
unsigned long startTime = 0, clearSince = 0;

void showCount() {
  lcd.clear();
  lcd.print("IN:");
  lcd.print(inCount);
  lcd.setCursor(8, 0);
  lcd.print("OUT:");
  lcd.print(outCount);
  lcd.setCursor(0, 1);
  lcd.print("Inside: ");
  lcd.print(inside);

  Serial.print("IN=");      Serial.print(inCount);
  Serial.print(" OUT=");    Serial.print(outCount);
  Serial.print(" Inside="); Serial.println(inside);
}

void setup() {
  pinMode(IR_IN, INPUT);
  pinMode(IR_OUT, INPUT);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  showCount();
}

void loop() {
  bool a = digitalRead(IR_IN) == LOW;   // LOW = object detected
  bool b = digitalRead(IR_OUT) == LOW;
  unsigned long now = millis();

  switch (state) {
    case IDLE:
      if (a && b)  state = WAIT_CLEAR;   // direction unknown
      else if (a) { state = FROM_IN;  startTime = now; }
      else if (b) { state = FROM_OUT; startTime = now; }
      break;

    case FROM_IN:
      if (b) {
        inCount++;
        inside++;
        showCount();
        state = WAIT_CLEAR;
      } else if (now - startTime > TIMEOUT) {
        state = WAIT_CLEAR;
      }
      break;

    case FROM_OUT:
      if (a) {
        outCount++;
        if (inside > 0) inside--;
        showCount();
        state = WAIT_CLEAR;
      } else if (now - startTime > TIMEOUT) {
        state = WAIT_CLEAR;
      }
      break;

    case WAIT_CLEAR:
      if (a || b) {
        clearSince = 0;
      } else if (clearSince == 0) {
        clearSince = now;
      } else if (now - clearSince >= CLEAR_MS) {
        clearSince = 0;
        state = IDLE;
      }
      break;
  }
}
