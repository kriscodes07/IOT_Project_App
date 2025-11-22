// #include "AFMotor_R4.h"
// #include <Servo.h>
// #include "DHT.h"

// // === Motor setup ===
// AF_DCMotor motor1(1);
// AF_DCMotor motor2(2);
// AF_DCMotor motor3(3);
// AF_DCMotor motor4(4);

// // === Servo setup ===
// Servo ultraServo;   // Ultrasonic scanning servo
// Servo solarServo;   // Solar panel servo

// bool ultraActive = false;
// bool ultraSense = false;
// bool dhtActive = false;

// int ultraPin = 9;    // SERVO1
// int solarPin = 10;   // SERVO2
// int ultraPos = 90;
// int solarPos = 0;

// // === Ultrasonic pins ===
// #define TRIG_PIN A0
// #define ECHO_PIN A1

// // === DHT11 setup ===
// #define DHTPIN A3
// #define DHTTYPE DHT11
// DHT dht(DHTPIN, DHTTYPE);

// // === Motor speed ===
// int motorSpeed = 100;

// // === Timers ===
// unsigned long prevServoTime = 0;
// unsigned long prevUltraTime = 0;
// unsigned long prevDHTTime = 0;
// int servoDelay = 15;
// int ultraDelay = 200;
// int dhtDelay = 2000;
// int direction = 1;

// void setup() {
//   Serial.begin(9600);
//   Serial.println("=== Arduino Rover Ready ===");

//   motor1.setSpeed(motorSpeed);
//   motor2.setSpeed(motorSpeed);
//   motor3.setSpeed(motorSpeed);
//   motor4.setSpeed(motorSpeed);
//   stopAll();

//   ultraServo.attach(ultraPin);
//   solarServo.attach(solarPin);
//   ultraServo.write(ultraPos);
//   solarServo.write(solarPos);

//   pinMode(TRIG_PIN, OUTPUT);
//   pinMode(ECHO_PIN, INPUT);

//   dht.begin();
// }

// void loop() {
//   // --- Receive commands from ESP32 ---
//   if (Serial.available()) {
//     String input = Serial.readStringUntil('\n');
//     input.trim();
//     input.toUpperCase();

//     if      (input == "F") moveForward();
//     else if (input == "B") moveBackward();
//     else if (input == "L") turnLeft();
//     else if (input == "R") turnRight();
//     else if (input == "S") stopAll();
//     else if (input == "RS") startUltra();
//     else if (input == "SS") stopUltra();
//     else if (input == "SON") solarOn();
//     else if (input == "SOFF") solarOff();
//     else if (input == "UU") startUltrasonicSense();
//     else if (input == "US") stopUltrasonicSense();
//     else if (input == "TR") startDHT();
//     else if (input == "TS") stopDHT();
//     else Serial.println("Invalid CMD");
//   }

//   unsigned long currentMillis = millis();

//   // --- Ultrasonic servo sweep ---
//   if (ultraActive && currentMillis - prevServoTime >= servoDelay) {
//     prevServoTime = currentMillis;
//     ultraPos += direction;
//     ultraServo.write(ultraPos);
//     if (ultraPos >= 180) direction = -1;
//     else if (ultraPos <= 0) direction = 1;
//   }

//   // --- Ultrasonic sensing ---
//   if (ultraSense && currentMillis - prevUltraTime >= ultraDelay) {
//     prevUltraTime = currentMillis;
//     detectObject();
//   }

//   // --- DHT readings ---
//   if (dhtActive && currentMillis - prevDHTTime >= dhtDelay) {
//     prevDHTTime = currentMillis;
//     readTemperature();
//   }
// }

// // === Motor Functions ===
// void moveForward() {
//   Serial.println("Moving Forward");
//   motor1.run(FORWARD);
//   motor2.run(FORWARD);
//   motor3.run(FORWARD);
//   motor4.run(FORWARD);
// }
// void moveBackward() {
//   Serial.println("Moving Backward");
//   motor1.run(BACKWARD);
//   motor2.run(BACKWARD);
//   motor3.run(BACKWARD);
//   motor4.run(BACKWARD);
// }
// void turnLeft() {
//   Serial.println("Turning Left");
//   motor1.run(BACKWARD);
//   motor2.run(BACKWARD);
//   motor3.run(FORWARD);
//   motor4.run(FORWARD);
// }
// void turnRight() {
//   Serial.println("Turning Right");
//   motor1.run(FORWARD);
//   motor2.run(FORWARD);
//   motor3.run(BACKWARD);
//   motor4.run(BACKWARD);
// }
// void stopAll() {
//   Serial.println("Stop All Motors");
//   motor1.run(RELEASE);
//   motor2.run(RELEASE);
//   motor3.run(RELEASE);
//   motor4.run(RELEASE);
// }

// // === Ultrasonic Servo ===
// void startUltra() {
//   Serial.println("Ultrasonic Servo Sweep Started");
//   ultraActive = true;
// }
// void stopUltra() {
//   Serial.println("Ultrasonic Servo Sweep Stopped");
//   ultraActive = false;
// }

// // === Solar Servo ===
// void solarOn() {
//   Serial.println("Solar Panel Rotating to 180°");
//   for (int pos = solarPos; pos <= 180; pos++) {
//     solarServo.write(pos);
//     delay(10);
//   }
//   solarPos = 180;
//   Serial.println("Solar Panel Rotation Complete");
// }
// void solarOff() {
//   Serial.println("Solar Panel Returning to 0°");
//   for (int pos = solarPos; pos >= 0; pos--) {
//     solarServo.write(pos);
//     delay(10);
//   }
//   solarPos = 0;
//   Serial.println("Solar Panel Returned");
// }

// // === Ultrasonic Detection ===
// void startUltrasonicSense() {
//   Serial.println("Ultrasonic Detection Started");
//   ultraSense = true;
// }
// void stopUltrasonicSense() {
//   Serial.println("Ultrasonic Detection Stopped");
//   ultraSense = false;
// }
// void detectObject() {
//   digitalWrite(TRIG_PIN, LOW);
//   delayMicroseconds(2);
//   digitalWrite(TRIG_PIN, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(TRIG_PIN, LOW);
//   long duration = pulseIn(ECHO_PIN, HIGH, 20000);
//   float distance = duration * 0.0343 / 2;
//   if (distance > 0) {
//     Serial.print("Distance: ");
//     Serial.print(distance);
//     Serial.println(" cm");
//     if (distance <= 30) Serial.println("⚠️ Object Detected!");
//   }
// }

// // === DHT Sensor ===
// void startDHT() {
//   Serial.println("DHT Reading Started");
//   dhtActive = true;
// }
// void stopDHT() {
//   Serial.println("DHT Reading Stopped");
//   dhtActive = false;
// }
// void readTemperature() {
//   float h = dht.readHumidity();
//   float t = dht.readTemperature();
//   if (isnan(h) || isnan(t)) {
//     Serial.println("DHT Error!");
//     return;
//   }
//   Serial.print("Temperature: ");
//   Serial.print(t);
//   Serial.print(" °C, Humidity: ");
//   Serial.print(h);
//   Serial.println(" %");
// }



#include "AFMotor_R4.h"
#include <Servo.h>
#include "DHT.h"

// === Motor setup ===
AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

// === Servo setup ===
Servo ultraServo;   // Ultrasonic scanning servo
Servo solarServo;   // Solar panel servo

bool ultraActive = false;
bool ultraSense = false;
bool dhtActive = false;

int ultraPin = 9;    // SERVO1
int solarPin = 10;   // SERVO2
int ultraPos = 90;
int solarPos = 0;

// Timer variables
unsigned long prevServoTime = 0;
unsigned long prevUltraTime = 0;
unsigned long prevDHTTime = 0;
unsigned long prevSolarTime = 0;

int servoDelay = 15;
int ultraDelay = 800;
int dhtDelay = 2000;
int solarDelay = 10;
int direction = 1;
bool solarMoving = false;
int solarTarget = 0;

// === Ultrasonic pins ===
#define TRIG_PIN A0
#define ECHO_PIN A1

// === DHT11 setup ===
#define DHTPIN A3
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// === Motor speed ===
int motorSpeed = 80;

void setup() {
  Serial.begin(9600);

  motor1.setSpeed(motorSpeed);
  motor2.setSpeed(motorSpeed);
  motor3.setSpeed(motorSpeed);
  motor4.setSpeed(motorSpeed);
  stopAll();

  ultraServo.attach(ultraPin);
  solarServo.attach(solarPin);
  ultraServo.write(ultraPos);
  solarServo.write(solarPos);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  dht.begin();
}

// === Loop ===
void loop() {
  // --- Receive commands from ESP32 ---
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    input.toUpperCase();

    if      (input == "F") moveForward();
    else if (input == "B") moveBackward();
    else if (input == "L") turnLeft();
    else if (input == "R") turnRight();
    else if (input == "S") stopAll();
    else if (input == "RS") startUltra();
    else if (input == "SS") stopUltra();
    else if (input == "SON") solarOn();
    else if (input == "SOFF") solarOff();
    else if (input == "UU") startUltrasonicSense();
    else if (input == "US") stopUltrasonicSense();
    else if (input == "TR") startDHT();
    else if (input == "TS") stopDHT();
    else Serial.println("ERR:CMD");
  }

  unsigned long currentMillis = millis();

  // --- Ultrasonic Servo Sweep ---
  if (ultraActive && currentMillis - prevServoTime >= servoDelay) {
    prevServoTime = currentMillis;
    ultraPos += direction;
    ultraServo.write(ultraPos);
    if (ultraPos >= 180) direction = -1;
    else if (ultraPos <= 0) direction = 1;
  }

  // --- Ultrasonic sensing ---
  if (ultraSense && currentMillis - prevUltraTime >= 200) {
    prevUltraTime = currentMillis;
    detectObject();
  }

  // --- DHT readings ---
  if (dhtActive && currentMillis - prevDHTTime >= dhtDelay) {
    prevDHTTime = currentMillis;
    readTemperature();
  }

  // --- Solar Servo non-blocking movement ---
  if (solarMoving && currentMillis - prevSolarTime >= solarDelay) {
    prevSolarTime = currentMillis;
    if (solarPos < solarTarget) solarPos++;
    else if (solarPos > solarTarget) solarPos--;
    solarServo.write(solarPos);
    if (solarPos == solarTarget) solarMoving = false;
  }
}

// === Motor Functions ===
void moveForward() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
  Serial.println("ACK:F");
}
void moveBackward() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
  Serial.println("ACK:B");
}
void turnLeft() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
  Serial.println("ACK:L");
}
void turnRight() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
  Serial.println("ACK:R");
}
void stopAll() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
  Serial.println("ACK:S");
}

// === Ultrasonic Servo ===
void startUltra() { ultraActive = true; Serial.println("ACK:RS"); }
void stopUltra()  { ultraActive = false; Serial.println("ACK:SS"); }

// === Solar Servo ===
void solarOn()  { solarTarget = 180; solarMoving = true; Serial.println("ACK:SON"); }
void solarOff() { solarTarget = 0;   solarMoving = true; Serial.println("ACK:SOFF"); }

// === Ultrasonic Detection ===
void startUltrasonicSense() { ultraSense = true; Serial.println("ACK:UU"); }
void stopUltrasonicSense()  { ultraSense = false; Serial.println("ACK:US"); }

void detectObject() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 20000);
  float distance = duration * 0.0343 / 2;
  if (distance > 0) {
    Serial.println("DIST:" + String(distance,1));
    if (distance <= 30) Serial.println("OBJ:Detected");
  }
}

// === DHT Sensor ===
void startDHT() { dhtActive = true; Serial.println("ACK:TR"); }
void stopDHT()  { dhtActive = false; Serial.println("ACK:TS"); }

void readTemperature() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (!isnan(h) && !isnan(t)) {
    Serial.println("TEMP:" + String(t,1) + ",HUM:" + String(h,0));
  }
}


