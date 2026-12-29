/*
  PROJECT: AUTONOMOUS OBSTACLE-AVOIDANCE ROVER
  MICROCONTROLLER: ARDUINO UNO

  HARDWARE:
  - Arduino Uno
  - L298N Motor Driver
  - HC-SR04 Ultrasonic Sensor
  - SG90 Servo Motor
  - 2 DC Motors

  NAVIGATION:
  1. Move forward when powered on.
  2. Detect obstacles in front.
  3. Stop and reverse slightly.
  4. Scan the left direction first.
  5. If left is blocked, scan the right.
  6. If both directions are blocked,
     reverse and turn around.
  7. Continue autonomous navigation.
*/

#include <Servo.h>

// =================================
// PIN CONFIGURATION
// =================================

// Ultrasonic sensor
#define TRIG_PIN 9
#define ECHO_PIN 10

// Servo motor
#define SERVO_PIN 6

// L298N Motor Driver
#define ENA 3
#define IN1 8
#define IN2 7

#define ENB 11
#define IN3 4
#define IN4 5

// =================================
// OBJECTS
// =================================

Servo scanServo;

// =================================
// PARAMETERS
// =================================

// Obstacle detection distance
const int SAFE_DISTANCE = 25;

// Servo scanning angles
const int CENTER_ANGLE = 90;
const int LEFT_ANGLE = 150;
const int RIGHT_ANGLE = 30;

// Motor speeds
const int LEFT_SPEED = 145;
const int RIGHT_SPEED = 145;
const int TURN_SPEED = 150;
const int REVERSE_SPEED = 140;

// Movement timing
const int REVERSE_TIME = 250;
const int TURN_TIME = 400;
const int TURN_AROUND_TIME = 800;

// =================================
// ULTRASONIC DISTANCE MEASUREMENT
// =================================

int getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 25000UL);

  // No echo received
  if (duration == 0) {
    return 0;
  }

  int distance = duration * 0.0343 / 2;

  return distance;
}


// =================================
// MOTOR CONTROL
// =================================

void setLeftMotor(int speedValue) {

  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0) {

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

  }

  else if (speedValue < 0) {

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);

  }

  else {

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);

  }

  analogWrite(ENA, abs(speedValue));
}


void setRightMotor(int speedValue) {

  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0) {

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

  }

  else if (speedValue < 0) {

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

  }

  else {

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

  }

  analogWrite(ENB, abs(speedValue));
}


// =================================
// MOVEMENT FUNCTIONS
// =================================

void moveForward() {

  setLeftMotor(LEFT_SPEED);
  setRightMotor(RIGHT_SPEED);

}


void moveBackward() {

  setLeftMotor(-REVERSE_SPEED);
  setRightMotor(-REVERSE_SPEED);

}


void stopRobot() {

  setLeftMotor(0);
  setRightMotor(0);

}


void turnLeft() {

  // Left wheel backward
  // Right wheel forward

  setLeftMotor(-TURN_SPEED);
  setRightMotor(TURN_SPEED);

  delay(TURN_TIME);

  stopRobot();

}


void turnRight() {

  // Left wheel forward
  // Right wheel backward

  setLeftMotor(TURN_SPEED);
  setRightMotor(-TURN_SPEED);

  delay(TURN_TIME);

  stopRobot();

}


void turnAround() {

  // Rotate to find an alternative direction

  setLeftMotor(TURN_SPEED);
  setRightMotor(-TURN_SPEED);

  delay(TURN_AROUND_TIME);

  stopRobot();

}


// =================================
// SERVO SCANNING FUNCTIONS
// =================================

int scanLeft() {

  scanServo.write(LEFT_ANGLE);

  delay(450);

  int distance = getDistance();

  return distance;

}


int scanRight() {

  scanServo.write(RIGHT_ANGLE);

  delay(450);

  int distance = getDistance();

  return distance;

}


void centerSensor() {

  scanServo.write(CENTER_ANGLE);

  delay(250);

}


// =================================
// SETUP
// =================================

void setup() {

  // Motor pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Ultrasonic pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Servo initialization
  scanServo.attach(SERVO_PIN);

  centerSensor();

  stopRobot();

  delay(500);

}


// =================================
// MAIN NAVIGATION LOOP
// =================================

void loop() {

  // STEP 1: Check front distance

  centerSensor();

  int frontDistance = getDistance();


  // STEP 2: Move forward if path is clear

  if (frontDistance > SAFE_DISTANCE) {

    moveForward();

    return;

  }


  // STEP 3: Obstacle detected

  stopRobot();

  delay(200);


  // STEP 4: Reverse slightly

  moveBackward();

  delay(REVERSE_TIME);

  stopRobot();

  delay(200);


  // STEP 5: Scan LEFT first

  int leftDistance = scanLeft();


  if (leftDistance > SAFE_DISTANCE) {

    centerSensor();

    turnLeft();

    return;

  }


  // STEP 6: If LEFT is blocked, scan RIGHT

  int rightDistance = scanRight();


  if (rightDistance > SAFE_DISTANCE) {

    centerSensor();

    turnRight();

    return;

  }


  // STEP 7: FRONT, LEFT AND RIGHT ARE BLOCKED

  centerSensor();

  stopRobot();

  delay(200);

  moveBackward();

  delay(300);

  stopRobot();

  delay(150);


  // Turn around and search for another path

  turnAround();

}
