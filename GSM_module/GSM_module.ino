#define RXD2 16
#define TXD2 17

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  delay(5000);

  Serial2.println("AT");
  delay(2000);

  Serial2.println("AT+CMGF=1");
  delay(2000);

  Serial2.print("AT+CMGS=\"+919822497824\"\r");
  delay(3000);  // VERY IMPORTANT

  Serial2.print("Hello from ESP32");
  delay(1000);

  Serial2.write(26); // CTRL+Z
}

void loop() {
  if (Serial2.available()) {
    Serial.write(Serial2.read());
  }
}