
#include <Wire.h>          // For I2C communication
#include <SPS30.h>         // Library for Sensirion SPS30 dust sensor

// Pin Definitions
const int motorMode1Pin = 12;  // Motor for coarse water particles (Mode 1)
const int motorMode2Pin = 11;  // Motor for fine water particles (Mode 2)
const int ledMode1Pin   = 8;   // LED for Mode 1 indication
const int ledMode2Pin   = 9;   // LED for Mode 2 indication

// Threshold values for dust concentration
const float pm10Threshold = 75.0;   // µg/m³
const float pm25Threshold = 35.0;   // µg/m³

// Create SPS30 sensor object
SPS30 sps30;

void setup() {
  // Set up pins as output
  pinMode(motorMode1Pin, OUTPUT);
  pinMode(motorMode2Pin, OUTPUT);
  pinMode(ledMode1Pin, OUTPUT);
  pinMode(ledMode2Pin, OUTPUT);

  // Start serial communication for debugging
  Serial.begin(9600);

  // Initialize SPS30 sensor
  if (!sps30.begin()) {
    Serial.println("SPS30 not found. Check connections!");
    while (1);  // Stop here if the sensor is not detected
  }

  Serial.println("Dust Sensor Ready");
}

void loop() {
  float pm10 = 0.0;
  float pm25 = 0.0;

  // Read dust concentration values
  if (sps30.readMeasurement()) {
    pm10 = sps30.getPM10();
    pm25 = sps30.getPM2_5();
  } else {
    Serial.println("Failed to read data from SPS30");
    delay(2000);
    return;  // Skip this cycle
  }

  // Decide which mode to activate
  if (pm10 > pm10Threshold) {
    // High PM10: use coarse water spray
    digitalWrite(motorMode1Pin, HIGH);
    digitalWrite(motorMode2Pin, LOW);
    digitalWrite(ledMode1Pin, HIGH);
    digitalWrite(ledMode2Pin, LOW);
    Serial.println("Mode: Coarse Water Particles");
  } else if (pm25 > pm25Threshold) {
    // High PM2.5: use fine water spray
    digitalWrite(motorMode1Pin, LOW);
    digitalWrite(motorMode2Pin, HIGH);
    digitalWrite(ledMode1Pin, LOW);
    digitalWrite(ledMode2Pin, HIGH);
    Serial.println("Mode: Fine Water Particles");
  } else {
    // Safe air: turn everything off
    digitalWrite(motorMode1Pin, LOW);
    digitalWrite(motorMode2Pin, LOW);
    digitalWrite(ledMode1Pin, LOW);
    digitalWrite(ledMode2Pin, LOW);
    Serial.println("Air Quality: Safe Levels");
  }

  // Print current PM readings
  Serial.print("PM10: ");
  Serial.print(pm10, 1);
  Serial.print(" µg/m³, PM2.5: ");
  Serial.print(pm25, 1);
  Serial.println(" µg/m³");

  delay(2000);  // Wait 2 seconds before the next reading
}
