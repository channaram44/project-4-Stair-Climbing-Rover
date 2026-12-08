#include "HUSKYLENS.h"
#include "SoftwareSerial.h"

// --- DRV8833 Motor Driver Pin Configurations ---
#define IN1_PIN 10  // Left Wheel Forward Control
#define IN2_PIN 9   // Left Wheel Backward Control
#define IN3_PIN 6   // Right Wheel Forward Control
#define IN4_PIN 5   // Right Wheel Backward Control

// --- Calibration Variables ---
const int BASE_SPEED = 200;   // Cruising speed for straight lines (0 to 255)
const int MIN_SPEED  = 70;    // Lower limit floor speed for the inner turning wheel
const int CENTER_X   = 160;   // Camera screen center position pixel column 

HUSKYLENS huskylens;
// Software Serial Matrix: Pin 11 -> Rx (Connect to T), Pin 12 -> Tx (Connect to R)
SoftwareSerial mySerial(11, 12); 

void setup() {
  Serial.begin(115200);   
  mySerial.begin(9600);   // Default communication baud rate for HuskyLens firmware

  // Setup DRV8833 output pin channels
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT);
  pinMode(IN4_PIN, OUTPUT);
  
  stopMotors(); 

  // Initialize camera system over UART interface
  while (!huskylens.begin(mySerial)) {
    Serial.println(F("Initialization failed! Double check T/R wiring connections."));
    delay(500);
  }

  huskylens.writeAlgorithm(ALGORITHM_LINE_TRACKING);
  Serial.println(F("HuskyLens Continuous Vector Steering Initialized."));
}

void loop() {
  if (!huskylens.request()) {
    Serial.println(F("Failed data request frame payload."));
    return;
  }

  // Safe stop safety procedure if the arrow tracker loses sight of the line
  if (!huskylens.available()) {
    stopMotors();
    Serial.println(F("Line context tracking vector lost -> Halting motors."));
    return;
  }

  HUSKYLENSResult result = huskylens.read();

  if (result.command == COMMAND_RETURN_ARROW) {
    int targetX = result.xTarget; 
    
    // Calculate the error distance deviation from the center line axis
    // Negative value = Line is on the Left | Positive value = Line is on the Right
    int error = targetX - CENTER_X; 

    // Sensitivity scale value: adjusts how sharply the car reacts to bends.
    // Increase this value (e.g., 1.2 or 1.5) if it doesn't turn sharp enough.
    float steeringSensitivity = 1.0; 
    int speedAdjustment = error * steeringSensitivity;
    

    // Calculate individual wheel drive values based on calculated error direction
    int leftMotorSpeed  = BASE_SPEED + speedAdjustment;
    int rightMotorSpeed = BASE_SPEED - speedAdjustment;

    // Enforce logic boundary parameters to prevent values exceeding 0-255 spectrum
    leftMotorSpeed  = constrain(leftMotorSpeed, MIN_SPEED, 255);
    rightMotorSpeed = constrain(rightMotorSpeed, MIN_SPEED, 255);

    // Apply differential motor control routing values
    driveWheels(leftMotorSpeed, rightMotorSpeed);

    // Debug tracking metrics out to serial stream windows
    Serial.print(F("Target X: ")); Serial.print(targetX);
    Serial.print(F(" | Error: ")); Serial.print(error);
    Serial.print(F(" | L Speed: ")); Serial.print(leftMotorSpeed);
    Serial.print(F(" | R Speed: ")); Serial.println(rightMotorSpeed);
  }
}

// --- Dynamic Motor Control Drivers ---

void driveWheels(int leftSpeed, int rightSpeed) {
  // Drive both wheels forward using varying calculated analog PWM speed values
  analogWrite(IN1_PIN, leftSpeed);
  analogWrite(IN2_PIN, 0);
  analogWrite(IN3_PIN, rightSpeed);
  analogWrite(IN4_PIN, 0);
}

void stopMotors() {
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  digitalWrite(IN3_PIN, LOW);
  digitalWrite(IN4_PIN, LOW);
}
