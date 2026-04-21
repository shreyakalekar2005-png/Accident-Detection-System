#define BUTTON 15

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON, INPUT_PULLUP);
}

void loop() {
  Serial.println(digitalRead(BUTTON));
  delay(500);
}