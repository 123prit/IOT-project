#define BLYNK_TEMPLATE_ID "TMPL3PdDrLx1M"
#define BLYNK_TEMPLATE_NAME "Smart KeyChain IOT"
#define BLYNK_AUTH_TOKEN "7qyWOKPw6eQqkYCcTzw2blxl9nfQExv_"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Servo.h>  // Include library for servo motor

char auth[] = BLYNK_AUTH_TOKEN;  // Auth Token for Blynk App
char ssid[] = "POCO M2";         // Your WiFi SSID
char pass[] = "preetshah";       // Your WiFi Password

Servo servoMotor;  // Create a Servo object for controlling the servo motor

BLYNK_WRITE(V1) // Virtual Pin V1: Control Buzzer
{
  int buzzerState = param.asInt();  // Get the value from the Blynk app
  if (buzzerState == 1) {
    digitalWrite(D5, HIGH);  // Turn buzzer ON
  } else {
    digitalWrite(D5, LOW);   // Turn buzzer OFF
  }
}

BLYNK_WRITE(V3) // Virtual Pin V3: Control Servo Motor
{
  int servoState = param.asInt();  // Get the value from the Blynk app
  if (servoState == 1) {
    servoMotor.write(180);  // Move servo to 180 degrees
  } else {
    servoMotor.write(0);    // Move servo back to 0 degrees
  }
}

void setup()
{
  // Start Serial Communication for debugging (optional)
  Serial.begin(9600);
  Serial.println("Initializing...");

  // Connect to Blynk
  Blynk.begin(auth, ssid, pass);

  // Set up hardware
  pinMode(D5, OUTPUT);      // Set D5 as OUTPUT for buzzer
  servoMotor.attach(D4);    // Attach servo motor to pin D4
  servoMotor.write(0);      // Initialize servo position to 0 degrees

  Serial.println("Setup complete.");
}

void loop()
{
  Blynk.run();  // Keep Blynk connected and responsive
}