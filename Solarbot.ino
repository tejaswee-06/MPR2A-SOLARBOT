#include <Arduino.h>
#include <ESP32Servo.h>

// --- PIN DEFINITIONS ---
#define SERVO_PIN 15  // D15 (Servo signal)
#define TRIG_PIN 5    // D5 (Ultrasonic Trigger)
#define ECHO_PIN 18   // D18 (Ultrasonic Echo)
#define UART_TX_PIN 1 // Standard ESP32 TX pin (GPIO1) for communication to STM32 RX

// --- CONFIGURATION ---
#define ULTRASONIC_TIMEOUT_US 25000   // Max reliable distance for HC-SR04
#define EFFECTIVE_MAX_DISTANCE_CM 40  // Max distance we care about (e.g. road length)

// Create Servo object
Servo myServo;

void setup() {
  Serial.begin(115200);

  myServo.attach(SERVO_PIN);
  myServo.write(90); // Start centered

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("--- ESP32 Light Radar Setup Complete ---");
}

/**
 * Measure distance with timeout.
 */
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, ULTRASONIC_TIMEOUT_US);

  if (duration == 0) {
    return -1; // Timeout
  }

  long distance = (duration * 0.0343) / 2; 
  return distance;
}

/**
 * Map distance → light intensity (0-255).
 */
int calculateIntensity(long distance) {
  if (distance == -1 || distance >= EFFECTIVE_MAX_DISTANCE_CM) {
    return 0;
  }

  float normalizedDistance = (float)distance / EFFECTIVE_MAX_DISTANCE_CM; 
  float invertedNormalized = 1.0 - normalizedDistance;
  int intensity = (int)(invertedNormalized * 255);

  return constrain(intensity, 0, 255);
}

void loop() {
  long currentDistance;
  long minDistance = EFFECTIVE_MAX_DISTANCE_CM; 

  // --- VEHICLE COMING IN: 0° → 90° ---
  for (int pos = 0; pos <= 90; pos += 5) {
    myServo.write(pos);
    delay(30); 
    currentDistance = getDistance();
    if (currentDistance != -1 && currentDistance < minDistance) {
      minDistance = currentDistance;
    }
  }

  // --- VEHICLE GOING OUT: 90° → 180° ---
  for (int pos = 90; pos <= 180; pos += 5) {
    myServo.write(pos);
    delay(30); 
    currentDistance = getDistance();
    if (currentDistance != -1 && currentDistance < minDistance) {
      minDistance = currentDistance;
    }
  }

  // --- RETURN: 180° → 90° ---
  for (int pos = 180; pos >= 90; pos -= 5) {
    myServo.write(pos);
    delay(30);
    currentDistance = getDistance();
    if (currentDistance != -1 && currentDistance < minDistance) {
      minDistance = currentDistance;
    }
  }

  // --- RETURN: 90° → 0° ---
  for (int pos = 90; pos >= 0; pos -= 5) {
    myServo.write(pos);
    delay(30);
    currentDistance = getDistance();
    if (currentDistance != -1 && currentDistance < minDistance) {
      minDistance = currentDistance;
    }
  }

  // --- CALCULATE & TRANSMIT INTENSITY ---
  int finalIntensity = calculateIntensity(minDistance);

  Serial.print("Min Dist (cm): ");
  Serial.print(minDistance);
  Serial.print(" | Intensity (0-255): ");
  Serial.println(finalIntensity);

  // Send intensity to STM32
  Serial.println(finalIntensity); 

  delay(100);
}
