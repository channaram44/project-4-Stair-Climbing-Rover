#include <Servo.h>

/*
   ============================================================
                  STAIR CLIMBING ROVER
   ============================================================

   CONTROLLER:
   Arduino Mega 2560

   MOTORS:
   6 x 25GA370 DC Gear Motors

   MOTOR DRIVERS:
   3 x DRV8833 Dual H-Bridge

   SERVOS:
   6 x TGY-R5180MG

   MOTOR ARRANGEMENT:

        FRONT
     M1       M4
     M2       M5
     M3       M6
        REAR

   M1 = Front Left
   M2 = Middle Left
   M3 = Rear Left

   M4 = Front Right
   M5 = Middle Right
   M6 = Rear Right

   DRV8833 #1 -> M1 + M4
   DRV8833 #2 -> M2 + M5
   DRV8833 #3 -> M3 + M6

   ============================================================
*/


// ============================================================
// MOTOR PINS
// ============================================================

// Motor 1 - Front Left
const int M1_PWM = 2;
const int M1_DIR = 22;

// Motor 4 - Front Right
const int M4_PWM = 3;
const int M4_DIR = 23;

// Motor 2 - Middle Left
const int M2_PWM = 4;
const int M2_DIR = 24;

// Motor 5 - Middle Right
const int M5_PWM = 5;
const int M5_DIR = 25;

// Motor 3 - Rear Left
const int M3_PWM = 6;
const int M3_DIR = 26;

// Motor 6 - Rear Right
const int M6_PWM = 7;
const int M6_DIR = 27;


// ============================================================
// SERVO PINS
// ============================================================

const int SERVO1_PIN = 8;
const int SERVO2_PIN = 9;
const int SERVO3_PIN = 10;
const int SERVO4_PIN = 11;
const int SERVO5_PIN = 12;
const int SERVO6_PIN = 13;


// ============================================================
// SERVO OBJECTS
// ============================================================

Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo servo5;
Servo servo6;


// ============================================================
// SPEED
// ============================================================

int motorSpeed = 150;


// ============================================================
// SERVO POSITIONS
//
// These are STARTING VALUES.
// You MUST calibrate them for your mechanical linkage.
// ============================================================

// Normal driving position
int SERVO_CENTER = 90;

// Arm raised position
int SERVO_RAISED = 70;

// Arm lowered position
int SERVO_LOWERED = 120;


// ============================================================
// FUNCTION: CONTROL ONE MOTOR
// ============================================================

void motorControl(int pwmPin, int dirPin, int speedValue)
{
  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0)
  {
    digitalWrite(dirPin, HIGH);
    analogWrite(pwmPin, speedValue);
  }
  else if (speedValue < 0)
  {
    digitalWrite(dirPin, LOW);
    analogWrite(pwmPin, -speedValue);
  }
  else
  {
    analogWrite(pwmPin, 0);
    digitalWrite(dirPin, LOW);
  }
}


// ============================================================
// STOP ALL MOTORS
// ============================================================

void stopMotors()
{
  motorControl(M1_PWM, M1_DIR, 0);
  motorControl(M2_PWM, M2_DIR, 0);
  motorControl(M3_PWM, M3_DIR, 0);

  motorControl(M4_PWM, M4_DIR, 0);
  motorControl(M5_PWM, M5_DIR, 0);
  motorControl(M6_PWM, M6_DIR, 0);

  Serial.println("MOTORS STOPPED");
}


// ============================================================
// FORWARD
// ============================================================

void moveForward()
{
  motorControl(M1_PWM, M1_DIR, motorSpeed);
  motorControl(M2_PWM, M2_DIR, motorSpeed);
  motorControl(M3_PWM, M3_DIR, motorSpeed);

  motorControl(M4_PWM, M4_DIR, motorSpeed);
  motorControl(M5_PWM, M5_DIR, motorSpeed);
  motorControl(M6_PWM, M6_DIR, motorSpeed);

  Serial.println("FORWARD");
}


// ============================================================
// BACKWARD
// ============================================================

void moveBackward()
{
  motorControl(M1_PWM, M1_DIR, -motorSpeed);
  motorControl(M2_PWM, M2_DIR, -motorSpeed);
  motorControl(M3_PWM, M3_DIR, -motorSpeed);

  motorControl(M4_PWM, M4_DIR, -motorSpeed);
  motorControl(M5_PWM, M5_DIR, -motorSpeed);
  motorControl(M6_PWM, M6_DIR, -motorSpeed);

  Serial.println("BACKWARD");
}


// ============================================================
// TURN LEFT
// ============================================================

void turnLeft()
{
  // Left side backward
  motorControl(M1_PWM, M1_DIR, -motorSpeed);
  motorControl(M2_PWM, M2_DIR, -motorSpeed);
  motorControl(M3_PWM, M3_DIR, -motorSpeed);

  // Right side forward
  motorControl(M4_PWM, M4_DIR, motorSpeed);
  motorControl(M5_PWM, M5_DIR, motorSpeed);
  motorControl(M6_PWM, M6_DIR, motorSpeed);

  Serial.println("LEFT");
}


// ============================================================
// TURN RIGHT
// ============================================================

void turnRight()
{
  // Left side forward
  motorControl(M1_PWM, M1_DIR, motorSpeed);
  motorControl(M2_PWM, M2_DIR, motorSpeed);
  motorControl(M3_PWM, M3_DIR, motorSpeed);

  // Right side backward
  motorControl(M4_PWM, M4_DIR, -motorSpeed);
  motorControl(M5_PWM, M5_DIR, -motorSpeed);
  motorControl(M6_PWM, M6_DIR, -motorSpeed);

  Serial.println("RIGHT");
}


// ============================================================
// SET ALL SERVOS
// ============================================================

void setAllServos(int angle)
{
  angle = constrain(angle, 0, 180);

  servo1.write(angle);
  servo2.write(angle);
  servo3.write(angle);
  servo4.write(angle);
  servo5.write(angle);
  servo6.write(angle);
}


// ============================================================
// SERVO CENTER POSITION
// ============================================================

void centerServos()
{
  setAllServos(SERVO_CENTER);

  Serial.println("SERVOS CENTER");
}


// ============================================================
// RAISE ALL ARMS
// ============================================================

void raiseArms()
{
  setAllServos(SERVO_RAISED);

  Serial.println("ARMS RAISED");
}


// ============================================================
// LOWER ALL ARMS
// ============================================================

void lowerArms()
{
  setAllServos(SERVO_LOWERED);

  Serial.println("ARMS LOWERED");
}


// ============================================================
// SMOOTH SERVO MOVEMENT
// ============================================================

void smoothServos(int targetAngle)
{
  targetAngle = constrain(targetAngle, 0, 180);

  int currentAngle = SERVO_CENTER;

  if (targetAngle > currentAngle)
  {
    for (int angle = currentAngle; angle <= targetAngle; angle++)
    {
      servo1.write(angle);
      servo2.write(angle);
      servo3.write(angle);
      servo4.write(angle);
      servo5.write(angle);
      servo6.write(angle);

      delay(15);
    }
  }
  else
  {
    for (int angle = currentAngle; angle >= targetAngle; angle--)
    {
      servo1.write(angle);
      servo2.write(angle);
      servo3.write(angle);
      servo4.write(angle);
      servo5.write(angle);
      servo6.write(angle);

      delay(15);
    }
  }
}


// ============================================================
// STAIR CLIMBING SEQUENCE
//
// This is a basic mechanical sequence.
// The exact angles/timing MUST be calibrated on your rover.
// ============================================================

void climbStairs()
{
  Serial.println();
  Serial.println("================================");
  Serial.println("STARTING STAIR CLIMB");
  Serial.println("================================");

  // ----------------------------------------------------------
  // STEP 1
  // Stop rover
  // ----------------------------------------------------------

  stopMotors();
  delay(500);


  // ----------------------------------------------------------
  // STEP 2
  // Raise climbing mechanism
  // ----------------------------------------------------------

  Serial.println("STEP 1: RAISING ARMS");

  setAllServos(SERVO_RAISED);

  delay(1000);


  // ----------------------------------------------------------
  // STEP 3
  // Move slowly forward
  // ----------------------------------------------------------

  Serial.println("STEP 2: MOVING FORWARD");

  motorSpeed = 100;

  moveForward();

  delay(1500);

  stopMotors();

  delay(500);


  // ----------------------------------------------------------
  // STEP 4
  // Lower arms
  // ----------------------------------------------------------

  Serial.println("STEP 3: LOWERING ARMS");

  setAllServos(SERVO_LOWERED);

  delay(1000);


  // ----------------------------------------------------------
  // STEP 5
  // Move forward again
  // ----------------------------------------------------------

  Serial.println("STEP 4: MOVING OVER STEP");

  moveForward();

  delay(1500);

  stopMotors();

  delay(500);


  // ----------------------------------------------------------
  // STEP 6
  // Raise arms again
  // ----------------------------------------------------------

  Serial.println("STEP 5: RAISING ARMS");

  setAllServos(SERVO_RAISED);

  delay(1000);


  // ----------------------------------------------------------
  // STEP 7
  // Continue forward
  // ----------------------------------------------------------

  Serial.println("STEP 6: CONTINUING FORWARD");

  motorSpeed = 100;

  moveForward();

  delay(2000);

  stopMotors();


  // ----------------------------------------------------------
  // STEP 8
  // Return servos to center
  // ----------------------------------------------------------

  Serial.println("STEP 7: CENTERING SERVOS");

  centerServos();

  delay(1000);


  Serial.println("================================");
  Serial.println("STAIR SEQUENCE FINISHED");
  Serial.println("================================");

  // Restore normal speed
  motorSpeed = 150;
}


// ============================================================
// MOTOR TEST
// ============================================================

void motorTest()
{
  Serial.println();
  Serial.println("MOTOR TEST START");

  // M1
  Serial.println("Testing M1");
  motorControl(M1_PWM, M1_DIR, 120);
  delay(1000);
  motorControl(M1_PWM, M1_DIR, 0);
  delay(300);

  // M2
  Serial.println("Testing M2");
  motorControl(M2_PWM, M2_DIR, 120);
  delay(1000);
  motorControl(M2_PWM, M2_DIR, 0);
  delay(300);

  // M3
  Serial.println("Testing M3");
  motorControl(M3_PWM, M3_DIR, 120);
  delay(1000);
  motorControl(M3_PWM, M3_DIR, 0);
  delay(300);

  // M4
  Serial.println("Testing M4");
  motorControl(M4_PWM, M4_DIR, 120);
  delay(1000);
  motorControl(M4_PWM, M4_DIR, 0);
  delay(300);

  // M5
  Serial.println("Testing M5");
  motorControl(M5_PWM, M5_DIR, 120);
  delay(1000);
  motorControl(M5_PWM, M5_DIR, 0);
  delay(300);

  // M6
  Serial.println("Testing M6");
  motorControl(M6_PWM, M6_DIR, 120);
  delay(1000);
  motorControl(M6_PWM, M6_DIR, 0);

  Serial.println("MOTOR TEST FINISHED");
}


// ============================================================
// SERVO TEST
// ============================================================

void servoTest()
{
  Serial.println();
  Serial.println("SERVO TEST START");

  Serial.println("Moving to 90 degrees");

  setAllServos(90);

  delay(1000);

  Serial.println("Moving to 70 degrees");

  setAllServos(70);

  delay(1000);

  Serial.println("Moving to 120 degrees");

  setAllServos(120);

  delay(1000);

  Serial.println("Returning to 90 degrees");

  setAllServos(90);

  Serial.println("SERVO TEST FINISHED");
}


// ============================================================
// PRINT COMMANDS
// ============================================================

void printCommands()
{
  Serial.println();
  Serial.println("================================");
  Serial.println(" STAIR CLIMBING ROVER CONTROL");
  Serial.println("================================");

  Serial.println("F = Forward");
  Serial.println("B = Backward");
  Serial.println("L = Left");
  Serial.println("R = Right");
  Serial.println("S = Stop");

  Serial.println("U = Raise arms");
  Serial.println("D = Lower arms");
  Serial.println("C = Center servos");

  Serial.println("T = Motor test");
  Serial.println("V = Servo test");

  Serial.println("X = Stair climbing sequence");

  Serial.println("1 = Speed 80");
  Serial.println("2 = Speed 120");
  Serial.println("3 = Speed 160");
  Serial.println("4 = Speed 200");

  Serial.println("H = Show commands");

  Serial.println("================================");
}


// ============================================================
// SETUP
// ============================================================

void setup()
{
  Serial.begin(115200);

  // Motor pins
  pinMode(M1_PWM, OUTPUT);
  pinMode(M1_DIR, OUTPUT);

  pinMode(M2_PWM, OUTPUT);
  pinMode(M2_DIR, OUTPUT);

  pinMode(M3_PWM, OUTPUT);
  pinMode(M3_DIR, OUTPUT);

  pinMode(M4_PWM, OUTPUT);
  pinMode(M4_DIR, OUTPUT);

  pinMode(M5_PWM, OUTPUT);
  pinMode(M5_DIR, OUTPUT);

  pinMode(M6_PWM, OUTPUT);
  pinMode(M6_DIR, OUTPUT);


  // Attach servos
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo3.attach(SERVO3_PIN);
  servo4.attach(SERVO4_PIN);
  servo5.attach(SERVO5_PIN);
  servo6.attach(SERVO6_PIN);


  // Initial condition
  stopMotors();

  setAllServos(SERVO_CENTER);

  delay(1000);


  Serial.println();
  Serial.println("================================");
  Serial.println("ROVER SYSTEM READY");
  Serial.println("Arduino Mega 2560");
  Serial.println("6 Motors + 6 Servos");
  Serial.println("================================");

  printCommands();
}


// ============================================================
// LOOP
// ============================================================

void loop()
{
  if (Serial.available() > 0)
  {
    char command = Serial.read();

    // Convert lowercase to uppercase
    if (command >= 'a' && command <= 'z')
    {
      command = command - 32;
    }


    // --------------------------------------------------------
    // MOVEMENT
    // --------------------------------------------------------

    if (command == 'F')
    {
      moveForward();
    }

    else if (command == 'B')
    {
      moveBackward();
    }

    else if (command == 'L')
    {
      turnLeft();
    }

    else if (command == 'R')
    {
      turnRight();
    }

    else if (command == 'S')
    {
      stopMotors();
    }


    // --------------------------------------------------------
    // SERVOS
    // --------------------------------------------------------

    else if (command == 'U')
    {
      raiseArms();
    }

    else if (command == 'D')
    {
      lowerArms();
    }

    else if (command == 'C')
    {
      centerServos();
    }


    // --------------------------------------------------------
    // TESTS
    // --------------------------------------------------------

    else if (command == 'T')
    {
      stopMotors();
      motorTest();
    }

    else if (command == 'V')
    {
      stopMotors();
      servoTest();
    }


    // --------------------------------------------------------
    // STAIR CLIMB
    // --------------------------------------------------------

    else if (command == 'X')
    {
      climbStairs();
    }


    // --------------------------------------------------------
    // SPEED
    // --------------------------------------------------------

    else if (command == '1')
    {
      motorSpeed = 80;
      Serial.println("Speed = 80");
    }

    else if (command == '2')
    {
      motorSpeed = 120;
      Serial.println("Speed = 120");
    }

    else if (command == '3')
    {
      motorSpeed = 160;
      Serial.println("Speed = 160");
    }

    else if (command == '4')
    {
      motorSpeed = 200;
      Serial.println("Speed = 200");
    }


    // --------------------------------------------------------
    // HELP
    // --------------------------------------------------------

    else if (command == 'H')
    {
      printCommands();
    }
  }
}