#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

hd44780_I2Cexp lcd;   // auto-detects address

void setup() {
  Wire.begin(21, 22);   // SDA, SCL for ESP32

  lcd.begin(16, 2);     // 16 columns, 2 rows

  lcd.setCursor(0, 0);
  lcd.print("Hello ESP32");

  lcd.setCursor(0, 1);
  lcd.print("LCD Working!");
}

void loop() {
}