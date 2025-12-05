#include <Servo.h>
 
// === Servo objects ===
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
 
// === Pin assignments ===
const int servoPin1 = 11;
const int servoPin2 = 10;
const int servoPin3 = 9;
const int servoPin4 = 8; // manual control or joystick 2 Y
 
const int joy1X = A0;
const int joy1Y = A1;
const int joy2X = A2;
const int joy2Y = A3;
 
// === Calibration data ===
int joy1Xmin = 1023, joy1Xmax = 0;
int joy1Ymin = 1023, joy1Ymax = 0;
int joy2Xmin = 1023, joy2Xmax = 0;
int joy2Ymin = 1023, joy2Ymax = 0;
 
unsigned long calibrationTime = 5000; // ms
unsigned long startTime;
bool calibrated = false;
 
// === For manual servo input ===
int manualAngle = -1; // -1 means joystick control mode
 
void setup() {
  Serial.begin(9600);
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);
  servo3.attach(servoPin3);
  servo4.attach(servoPin4);
 
  Serial.println("=== Joystick + Servo Calibration ===");
  Serial.println("Move both joysticks in all directions for 5 seconds...");
  Serial.println("Type a number (0-180) in the Serial Monitor to control servo on pin 8.");
  startTime = millis();
}
 
void loop() {
  // === Handle serial input ===
  if (Serial.available() > 0) {
    int val = Serial.parseInt(); // read integer
    if (val >= 0 && val <= 180) {
      manualAngle = val; // set manual control
      Serial.print("Manual command received → Servo4 angle: ");
      Serial.println(manualAngle);
      servo4.write(manualAngle);
    }
    while (Serial.available() > 0) Serial.read(); // clear buffer
  }
 
  // === Skip joystick control if not calibrated yet ===
  int j1x = analogRead(joy1X);
  int j1y = analogRead(joy1Y);
  int j2x = analogRead(joy2X);
  int j2y = analogRead(joy2Y);
 
  if (!calibrated) {
    // Track min/max for calibration
    if (j1x < joy1Xmin) joy1Xmin = j1x;
    if (j1x > joy1Xmax) joy1Xmax = j1x;
    if (j1y < joy1Ymin) joy1Ymin = j1y;
    if (j1y > joy1Ymax) joy1Ymax = j1y;
    if (j2x < joy2Xmin) joy2Xmin = j2x;
    if (j2x > joy2Xmax) joy2Xmax = j2x;
    if (j2y < joy2Ymin) joy2Ymin = j2y;
    if (j2y > joy2Ymax) joy2Ymax = j2y;
 
    if (millis() - startTime > calibrationTime) {
      calibrated = true;
      Serial.println("\n=== Calibration complete ===");
      Serial.print("joy1X: "); Serial.print(joy1Xmin); Serial.print(" - "); Serial.println(joy1Xmax);
      Serial.print("joy1Y: "); Serial.print(joy1Ymin); Serial.print(" - "); Serial.println(joy1Ymax);
      Serial.print("joy2X: "); Serial.print(joy2Xmin); Serial.print(" - "); Serial.println(joy2Xmax);
      Serial.print("joy2Y: "); Serial.print(joy2Ymin); Serial.print(" - "); Serial.println(joy2Ymax);
      Serial.println("====================================\n");
      delay(1000);
    }
    delay(50);
    return;
  }
 
  // === Map joystick values to servo angles ===
  int angle1 = map(j1y, joy1Ymin, joy1Ymax, 0, 180);
  int angle2 = map(j1x, joy1Xmin, joy1Xmax, 0, 180);
  int angle3 = map(j2x, joy2Xmin, joy2Xmax, 0, 180);
  int angle4 = map(j2y, joy2Ymin, joy2Ymax, 0, 180);
 
  // Constrain to safe range
  angle1 = constrain(angle1, 0, 180);
  angle2 = constrain(angle2, 0, 180);
  angle3 = constrain(angle3, 0, 180);
  angle4 = constrain(angle4, 0, 180);
 
  // Write to servos
  servo1.write(angle1);
  servo2.write(angle2);
  servo3.write(angle3);
 
  // Servo4 — joystick or manual override
  if (manualAngle >= 0) {
    servo4.write(manualAngle);
  } else {
    servo4.write(angle4);
  }
 
  // === Serial output ===
  Serial.print("J1X: "); Serial.print(j1x);
  Serial.print(" | J1Y: "); Serial.print(j1y);
  Serial.print(" | J2X: "); Serial.print(j2x);
  Serial.print(" | J2Y: "); Serial.print(j2y);
  Serial.print(" || S1: "); Serial.print(angle1);
  Serial.print(" | S2: "); Serial.print(angle2);
  Serial.print(" | S3: "); Serial.print(angle3);
  Serial.print(" | S4: ");
  if (manualAngle >= 0) Serial.print(manualAngle);
  else Serial.print(angle4);
  Serial.println();
 
  delay(100); // Adjust for smooth response
}
 
 
