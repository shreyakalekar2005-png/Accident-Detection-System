HardwareSerial gsm(1);

void setup() {
  Serial.begin(115200);

  gsm.begin(9600, SERIAL_8N1, 26, 27);

  delay(5000);
  Serial.println("START TEST");
}

void loop() {
  gsm.println("AT");

  delay(2000);

  while (gsm.available()) {
    Serial.write(gsm.read());
  }

  Serial.println("----");

  delay(3000);
}