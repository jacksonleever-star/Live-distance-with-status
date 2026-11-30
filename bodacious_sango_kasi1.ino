#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int trigPin = 9;
const int echoPin = 10;

void setup() {
  lcd.begin(16, 2);
 
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
 
  Serial.begin(9600);

  lcd.print("Session 9");
  lcd.setCursor(0, 1);
  lcd.print("Sensor + LCD");
  delay(2000);
  lcd.clear();
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  float distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  float distance = getDistance();

  // ----- Line 1: Distance -----
  lcd.setCursor(0, 0);
  lcd.print("Dist: ");
  lcd.print(distance, 1);    // 1 decimal place
  lcd.print(" cm   ");       // spaces to clear old numbers

  // ----- Line 2: Status -----
  lcd.setCursor(0, 1);
 
  if (distance > 30) {
    lcd.print("Status: SAFE    ");
  }
  else if (distance > 15) {
    lcd.print("Status: CAUTION ");
  }
  else {
    lcd.print("Status: DANGER  ");
  }

  // Also show in Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(200);
}