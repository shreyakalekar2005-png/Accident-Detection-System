#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

int16_t prev_ax = 0, prev_ay = 0, prev_az = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  mpu.initialize();

  if (mpu.testConnection()) {
    Serial.println("MPU6050 Ready!");
  } else {
    Serial.println("Connection Failed!");
  }
}

void loop() {
  int16_t ax, ay, az;

  mpu.getAcceleration(&ax, &ay, &az);

  // Calculate CHANGE in acceleration
  int diff = abs(ax - prev_ax) + 
             abs(ay - prev_ay) + 
             abs(az - prev_az);

  Serial.print("Change: ");
  Serial.println(diff);

  // Detect actual movement
  if (diff > 2000) {   // adjust threshold
    Serial.println("⚠️ Movement Detected!");
  }

  // Store previous values
  prev_ax = ax;
  prev_ay = ay;
  prev_az = az;

  delay(200);
}