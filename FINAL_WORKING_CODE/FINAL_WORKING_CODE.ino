#include <Wire.h>
#include <MPU6050.h>
#include <TinyGPSPlus.h>
#include <LiquidCrystal_I2C.h>

// ---------------- OBJECTS ----------------
MPU6050 mpu;
TinyGPSPlus gps;

HardwareSerial gpsSerial(2);
HardwareSerial gsmSerial(1);

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- PINS ----------------
#define LED 2
#define BUTTON 15

// ---------------- VARIABLES ----------------
int16_t ax, ay, az;
int16_t prev_ax = 0, prev_ay = 0, prev_az = 0;

bool accidentDetected = false;
bool cancelled = false;

String phoneNumber = "+919762342647";  // CHANGE THIS

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
  gsmSerial.begin(9600, SERIAL_8N1, 26, 27);

  pinMode(LED, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  mpu.initialize();

  lcd.print("System Ready");
  delay(3000);
  lcd.clear();

  // GSM stabilization
  delay(3000);
  sendAT("AT");
  sendAT("AT+CMGF=1");

  Serial.println("System Ready");
}

// ---------------- LOOP ----------------
void loop() {

  // GPS update
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // MPU read
  mpu.getAcceleration(&ax, &ay, &az);

  int diff = abs(ax - prev_ax) + abs(ay - prev_ay) + abs(az - prev_az);

  if (diff > 4000 && !accidentDetected) {
    accidentDetected = true;
    cancelled = false;

    lcd.clear();
    lcd.print("ACCIDENT!");
    Serial.println("ACCIDENT DETECTED");

    // 10 sec cancel window
    for (int i = 0; i < 10; i++) {
      if (digitalRead(BUTTON) == LOW) {
        cancelled = true;
        accidentDetected = false;

        lcd.clear();
        lcd.print("Cancelled");
        Serial.println("Cancelled");

        delay(2000);
        lcd.clear();
        return;
      }
      delay(1000);
    }

    if (!cancelled) {
      triggerAlert();
    }
  }

  prev_ax = ax;
  prev_ay = ay;
  prev_az = az;

  // GSM debug
  while (gsmSerial.available()) {
    Serial.write(gsmSerial.read());
  }
}

// ---------------- ALERT ----------------
void triggerAlert() {

  // LED blink
  for (int i = 0; i < 10; i++) {
    digitalWrite(LED, HIGH);
    delay(300);
    digitalWrite(LED, LOW);
    delay(300);
  }

  lcd.clear();
  lcd.print("Sending Alert");

  // ---------------- GPS MESSAGE ----------------
  String message = "Accident! ";

  if (gps.location.isValid()) {
    message += "https://maps.google.com/?q=";
    message += String(gps.location.lat(), 6);
    message += ",";
    message += String(gps.location.lng(), 6);
  } else {
    message += "Location not found";
  }

  // ---------------- SMS ----------------
  sendSMS(message);

  // IMPORTANT GAP (prevents crash)
  delay(10000);

  // ---------------- CALL ----------------
  makeCall();

  lcd.clear();
  lcd.print("Alert Sent");

  Serial.println("Alert Completed");
}

// ---------------- SMS FUNCTION ----------------
void sendSMS(String msg) {

  sendAT("AT");
  delay(2000);

  sendAT("AT+CMGF=1");
  delay(2000);

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(phoneNumber);
  gsmSerial.println("\"");

  delay(3000);

  gsmSerial.print(msg);
  delay(2000);

  gsmSerial.write(26); // CTRL+Z

  delay(10000);

  Serial.println("SMS Sent");
}

// ---------------- CALL FUNCTION ----------------
void makeCall() {

  gsmSerial.print("ATD");
  gsmSerial.print(phoneNumber);
  gsmSerial.println(";");

  delay(20000);

  gsmSerial.println("ATH");

  Serial.println("Call Done");
}

// ---------------- AT HELPER ----------------
void sendAT(String cmd) {
  gsmSerial.println(cmd);
  delay(1500);

  while (gsmSerial.available()) {
    Serial.write(gsmSerial.read());
  }
}