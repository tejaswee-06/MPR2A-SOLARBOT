#include <Arduino.h>
#include <ESP32Servo.h>

// --- Pin definitions ---
#define LDR_PIN 34       // LDR analog input
#define TRIG_PIN 5       // Ultrasonic Trigger
#define ECHO_PIN 18      // Ultrasonic Echo
#define LED_PIN 15      // Street light LED
#define SERVO_PIN 19     // Servo signal pin (choose 

// --- Thresholds ---
const int LDR_THRESHOLD = 1000;   // adjust based on your LDR
const long DIST_THRESHOLD = 50;    // cm for vehicle detection

Servo myServo;

// --- Function to measure distance ---
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  long distance = duration * 0.034 / 2;           // Convert to cm
  return distance;
}

void setup() {
  Serial.begin(115200);

  // Pin setup
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  // Setup analogWrite on LED pin (PWM freq 5000 Hz)
  analogWriteFrequency(LED_PIN, 5000);
analogWriteResolution(LED_PIN, 8);   // 8-bit resolution

myServo.attach(SERVO_PIN);
  myServo.write(0);  // Start at 0°

  Serial.println("Smart Street Light Started!");
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);   // 0-4095
  long distance = getDistance();        // cm

  Serial.print("LDR: ");
  Serial.print(ldrValue);
  Serial.print(" | Distance: ");
  Serial.println(distance);

  // Street light logic
  if (ldrValue > LDR_THRESHOLD) {  // Night time
    int brightness = 50;            // Default dim
    if (distance > 0 && distance < DIST_THRESHOLD) {
      brightness = 255;             // Max brightness if vehicle/object detected
    }
    analogWrite(LED_PIN, brightness);
  } else {
    analogWrite(LED_PIN, 0);       // Daytime: LED off
  }

  for (int angle = 0; angle <= 180; angle += 5) {
    myServo.write(angle);
    delay(30);   // Adjust speed of sweep
  }
  for (int angle = 180; angle >= 0; angle -= 5) {
    myServo.write(angle);
    delay(30);
  }
  delay(200);
}