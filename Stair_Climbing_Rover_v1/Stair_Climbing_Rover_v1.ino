#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// ======================================================
// PCA9685
// ======================================================

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// PCA9685 servo channels
#define SERVO1 0
#define SERVO2 1
#define SERVO3 2
#define SERVO4 3
#define SERVO5 4
#define SERVO6 5

// Servo pulse limits
#define SERVO_MIN 150
#define SERVO_MAX 600

// ======================================================
// DRV8833 #1
// Motors 1 and 2
// ======================================================

#define M1_IN1 22
#define M1_IN2 23

#define M2_IN1 24
#define M2_IN2 25

// ======================================================
// DRV8833 #2
// Motors 3 and 4
// ======================================================

#define M3_IN1 26
#define M3_IN2 27

#define M4_IN1 28
#define M4_IN2 29

// ======================================================
// HW-310 L293D
// Motors 5 and 6
// ======================================================

#define M5_IN1 30
#define M5_IN2 31

#define M6_IN1 32
#define M6_IN2 33

// ======================================================
// MOTOR FUNCTIONS
// ======================================================

void motorForward(int in1, int in2)
{
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
}

void motorBackward(int in1, int in2)
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
}

void motorStop(int in1, int in2)
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
}

// ======================================================
// ALL MOTORS
// ======================================================

void allForward()
{
  motorForward(M1_IN1, M1_IN2);
  motorForward(M2_IN1, M2_IN2);
  motorForward(M3_IN1, M3_IN2);
  motorForward(M4_IN1, M4_IN2);
  motorForward(M5_IN1, M5_IN2);
  motorForward(M6_IN1, M6_IN2);
}

void allBackward()
{
  motorBackward(M1_IN1, M1_IN2);
  motorBackward(M2_IN1, M2_IN2);
  motorBackward(M3_IN1, M3_IN2);
  motorBackward(M4_IN1, M4_IN2);
  motorBackward(M5_IN1, M5_IN2);
  motorBackward(M6_IN1, M6_IN2);
}

void allStop()
{
  motorStop(M1_IN1, M1_IN2);
  motorStop(M2_IN1, M2_IN2);
  motorStop(M3_IN1, M3_IN2);
  motorStop(M4_IN1, M4_IN2);
  motorStop(M5_IN1, M5_IN2);
  motorStop(M6_IN1, M6_IN2);
}

// ======================================================
// LEFT / RIGHT
// ======================================================

// Change these motor groups if your physical motor
// arrangement is different.

void turnLeft()
{
  // Left side backward
  motorBackward(M1_IN1, M1_IN2);
  motorBackward(M2_IN1, M2_IN2);
  motorBackward(M3_IN1, M3_IN2);

  // Right side forward
  motorForward(M4_IN1, M4_IN2);
  motorForward(M5_IN1, M5_IN2);
  motorForward(M6_IN1, M6_IN2);
}

void turnRight()
{
  // Left side forward
  motorForward(M1_IN1, M1_IN2);
  motorForward(M2_IN1, M2_IN2);
  motorForward(M3_IN1, M3_IN2);

  // Right side backward
  motorBackward(M4_IN1, M4_IN2);
  motorBackward(M5_IN1, M5_IN2);
  motorBackward(M6_IN1, M6_IN2);
}

// ======================================================
// SERVO FUNCTION
// ======================================================

void setServoAngle(uint8_t channel, int angle)
{
  angle = constrain(angle, 0, 180);

  int pulse = map(angle, 0, 180, SERVO_MIN, SERVO_MAX);

  pwm.setPWM(channel, 0, pulse);
}

// ======================================================
// CENTER ALL SERVOS
// ======================================================

void centerServos()
{
  setServoAngle(SERVO1, 90);
  setServoAngle(SERVO2, 90);
  setServoAngle(SERVO3, 90);
  setServoAngle(SERVO4, 90);
  setServoAngle(SERVO5, 90);
  setServoAngle(SERVO6, 90);
}

// ======================================================
// STAIR SERVO POSITIONS
// ======================================================

void stairPosition1()
{
  setServoAngle(SERVO1, 60);
  setServoAngle(SERVO2, 120);

  setServoAngle(SERVO3, 60);
  setServoAngle(SERVO4, 120);

  setServoAngle(SERVO5, 60);
  setServoAngle(SERVO6, 120);
}

void stairPosition2()
{
  setServoAngle(SERVO1, 120);
  setServoAngle(SERVO2, 60);

  setServoAngle(SERVO3, 120);
  setServoAngle(SERVO4, 60);

  setServoAngle(SERVO5, 120);
  setServoAngle(SERVO6, 60);
}

// ======================================================
// BASIC STAIR-CLIMBING SEQUENCE
// ======================================================

void stairClimb()
{
  Serial.println("Starting stair climbing sequence");

  // Step 1 - position mechanism
  allStop();
  stairPosition1();
  delay(1000);

  // Step 2 - move forward
  allForward();
  delay(1200);

  // Step 3 - change servo position
  allStop();
  stairPosition2();
  delay(1000);

  // Step 4 - move forward again
  allForward();
  delay(1200);

  // Step 5 - center mechanism
  allStop();
  centerServos();
  delay(1000);

  Serial.println("Stair sequence completed");
}

// ======================================================
// SETUP
// ======================================================

void setup()
{
  Serial.begin(115200);

  // Motor pins
  pinMode(M1_IN1, OUTPUT);
  pinMode(M1_IN2, OUTPUT);

  pinMode(M2_IN1, OUTPUT);
  pinMode(M2_IN2, OUTPUT);

  pinMode(M3_IN1, OUTPUT);
  pinMode(M3_IN2, OUTPUT);

  pinMode(M4_IN1, OUTPUT);
  pinMode(M4_IN2, OUTPUT);

  pinMode(M5_IN1, OUTPUT);
  pinMode(M5_IN2, OUTPUT);

  pinMode(M6_IN1, OUTPUT);
  pinMode(M6_IN2, OUTPUT);

  // Stop motors at startup
  allStop();

  // Start PCA9685
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(50);

  delay(500);

  // Center servos
  centerServos();

  Serial.println();
  Serial.println("==============================");
  Serial.println("STAir CLIMBING ROVER");
  Serial.println("==============================");
  Serial.println("F = Forward");
  Serial.println("B = Backward");
  Serial.println("L = Left");
  Serial.println("R = Right");
  Serial.println("S = Stop");
  Serial.println("C = Center Servos");
  Serial.println("T = Stair Climb");
  Serial.println("==============================");
}

// ======================================================
// LOOP
// ======================================================

void loop()
{
  if (Serial.available())
  {
    char command = Serial.read();

    switch (command)
    {
      case 'F':
      case 'f':
        Serial.println("FORWARD");
        allForward();
        break;

      case 'B':
      case 'b':
        Serial.println("BACKWARD");
        allBackward();
        break;

      case 'L':
      case 'l':
        Serial.println("LEFT");
        turnLeft();
        break;

      case 'R':
      case 'r':
        Serial.println("RIGHT");
        turnRight();
        break;

      case 'S':
      case 's':
        Serial.println("STOP");
        allStop();
        break;

      case 'C':
      case 'c':
        Serial.println("CENTER SERVOS");
        allStop();
        centerServos();
        break;

      case 'T':
      case 't':
        stairClimb();
        break;

      default:
        Serial.println("Unknown command");
        break;
    }
  }
}