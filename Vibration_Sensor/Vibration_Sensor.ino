#define VIB_PIN 4

void setup() {
  Serial.begin(115200);
  pinMode(VIB_PIN, INPUT);
}

void loop() {

  int count = 0;

  // Check multiple times for stability
  for (int i = 0; i < 10; i++) {
    if (digitalRead(VIB_PIN) == HIGH) {
      count++;
    }
    delay(10);
  }

  if (count > 5) {
    Serial.println("⚠️ Strong Vibration Detected!");
  } else {
    Serial.println("No significant vibration");
  }

  delay(500);
}