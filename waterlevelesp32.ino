#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG_PIN 5
#define ECHO_PIN 18

LiquidCrystal_I2C lcd(0x27, 16, 2);

// CHANGE THESE VALUES FOR YOUR TANK
const float tankHeight = 30.0;    // Tank height in cm
const float fullLevel = 5.0;      // Distance when tank is full
const float emptyLevel = 30.0;    // Distance when tank is empty

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Water Level");
  delay(2000);
}

void loop() {

  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);

  float distance = duration * 0.0343 / 2;

  // Calculate percentage
  float levelPercent =
      ((emptyLevel - distance) /
      (emptyLevel - fullLevel)) * 100.0;

  // Limit between 0 and 100
  if (levelPercent > 100) levelPercent = 100;
  if (levelPercent < 0) levelPercent = 0;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm  Level: ");
  Serial.print(levelPercent);
  Serial.println("%");

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Water Level");

  lcd.setCursor(0, 1);
  lcd.print((int)levelPercent);
  lcd.print("%");

  delay(1000);
}