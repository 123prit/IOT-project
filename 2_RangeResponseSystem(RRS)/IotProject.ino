#include <Servo.h>

// Ultrasonic Sensor Pins
const int trigPin = D4; // Trigger pin connected to D4
const int echoPin = D5; // Echo pin connected to D5

// LED Pin
const int ledPin = D3; // LED connected to D3

// Buzzer Pin
const int buzzerPin = D6; // Buzzer connected to D6

// Servo Motor
Servo myServo; // Servo motor object

void setup() {
  // Configure pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  myServo.attach(D1); // Servo signal pin connected to D1
}

void loop() {
  // Ultrasonic Sensor Logic
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2; // Convert time to distance in cm

  // Buzzer Logic: 0-20 cm
  if (distance > 0 && distance <= 20) {
    digitalWrite(buzzerPin, HIGH); // Turn on buzzer
    digitalWrite(ledPin, LOW);     // Ensure LED is off
    myServo.write(0);              // Ensure servo is at 0 degrees
  }

  // Servo Logic: 21-40 cm
  else if (distance > 20 && distance <= 40) {
    digitalWrite(buzzerPin, LOW);  // Ensure buzzer is off
    digitalWrite(ledPin, LOW);     // Ensure LED is off
    myServo.write(90);             // Move servo to 90 degrees
  }

  // LED Logic: 41-70 cm
  else if (distance > 40 && distance <= 70) {
    digitalWrite(buzzerPin, LOW);  // Ensure buzzer is off
    digitalWrite(ledPin, HIGH);    // Turn on LED
    myServo.write(0);              // Ensure servo is at 0 degrees
  }

  // Default Logic: Outside range
  else {
    digitalWrite(buzzerPin, LOW);  // Turn off buzzer
    digitalWrite(ledPin, LOW);     // Turn off LED
    myServo.write(0);              // Ensure servo is at 0 degrees
  }

  delay(500); // Delay for half a second
}