#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// 🔥 CHANGE THIS if scanner shows different (0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo entryGate;
Servo exitGate;

// Slot sensors
int s1Pin = 2;
int s2Pin = 3;
int s3Pin = 4;
int s4Pin = 5;

// Gate sensors
int entrySensor = 6;
int exitSensor = 7;

int totalSlots = 4;

void setup() {
  pinMode(s1Pin, INPUT);
  pinMode(s2Pin, INPUT);
  pinMode(s3Pin, INPUT);
  pinMode(s4Pin, INPUT);

  pinMode(entrySensor, INPUT);
  pinMode(exitSensor, INPUT);

  entryGate.attach(9);
  exitGate.attach(10);

  entryGate.write(0);
  exitGate.write(0);

  lcd.init();
  lcd.backlight();
  delay(100);

  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");
  delay(2000);
  lcd.clear();
}

void loop() {

  int s1 = digitalRead(s1Pin);
  int s2 = digitalRead(s2Pin);
  int s3 = digitalRead(s3Pin);
  int s4 = digitalRead(s4Pin);

  int entryDetect = digitalRead(entrySensor);
  int exitDetect = digitalRead(exitSensor);

  // Slot status (F = Full, E = Empty)
  String st1 = (s1 == LOW) ? "F" : "E";
  String st2 = (s2 == LOW) ? "F" : "E";
  String st3 = (s3 == LOW) ? "F" : "E";
  String st4 = (s4 == LOW) ? "F" : "E";

  int occupied = 0;
  if (s1 == LOW) occupied++;
  if (s2 == LOW) occupied++;
  if (s3 == LOW) occupied++;
  if (s4 == LOW) occupied++;

  int available = totalSlots - occupied;

  // 🔥 CLEAN DISPLAY (NO GARBAGE)
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("S1:");
  lcd.print(st1);
  lcd.print(" S2:");
  lcd.print(st2);

  lcd.setCursor(0, 1);
  lcd.print("Free:");
  lcd.print(available);

  // 🚗 ENTRY LOGIC
  if (entryDetect == LOW && available > 0) {
    entryGate.write(90);
    delay(1500);
    entryGate.write(0);
  }

  // 🚗 EXIT LOGIC
  if (exitDetect == LOW) {
    exitGate.write(90);
    delay(1500);
    exitGate.write(0);
  }

  delay(300); // stable refresh
}