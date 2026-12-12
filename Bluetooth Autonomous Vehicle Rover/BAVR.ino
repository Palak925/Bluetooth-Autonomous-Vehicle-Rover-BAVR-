/*
  BAVR - Bluetooth Autonomous Vehicle Robot
  Reconstructed Arduino implementation based on the project report.

  Hardware:
  - Arduino Uno
  - L293D / Adafruit Motor Shield V1 compatible with AFMotor library
  - Four TT DC motors on M1, M2, M3, M4
  - HC-05 Bluetooth module
  - HC-SR04: TRIG=A5, ECHO=A4
  - SG90 servo signal: pin 10

  Bluetooth commands:
  F=Forward, B=Backward, L=Left, R=Right, S=Stop
  A=Autonomous mode, M=Manual mode

  HC-05 pins 2 and 3 are proposed because the report does not specify
  its Arduino pin connections. Connect HC-05 TXD to Arduino pin 2 (RX).
  Connect Arduino pin 3 (TX) to HC-05 RXD through a voltage divider.

  Reconstructed source; not hardware-tested.
*/

#include <AFMotor.h>
#include <Servo.h>
#include <SoftwareSerial.h>

SoftwareSerial bluetooth(2, 3);  // RX, TX (proposed HC-05 pins)

AF_DCMotor motor1(1, MOTOR12_64KHZ);
AF_DCMotor motor2(2, MOTOR12_64KHZ);
AF_DCMotor motor3(3, MOTOR34_64KHZ);
AF_DCMotor motor4(4, MOTOR34_64KHZ);

Servo scanServo;

const byte TRIG_PIN = A5;
const byte ECHO_PIN = A4;
const byte SERVO_PIN = 10;

const byte MOTOR_SPEED = 180;
const int OBSTACLE_DISTANCE_CM = 20;

const byte CENTER_ANGLE = 90;
const byte LEFT_ANGLE = 150;   // Proposed scan angle
const byte RIGHT_ANGLE = 30;   // Proposed scan angle

enum ControlMode { MANUAL_MODE, AUTONOMOUS_MODE };
ControlMode controlMode = AUTONOMOUS_MODE;

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  scanServo.attach(SERVO_PIN);
  scanServo.write(CENTER_ANGLE);

  setMotorSpeeds(MOTOR_SPEED);
  stopMotors();

  Serial.println(F("BAVR robot ready."));
  Serial.println(F("Commands: F/B/L/R, S=Stop, A=Auto, M=Manual"));
  bluetooth.println(F("BAVR ready. Send F/B/L/R, S, A or M."));
}

void loop() {
  readCommands();

  if (controlMode == AUTONOMOUS_MODE) {
    autonomousNavigation();
  }
}

void readCommands() {
  if (bluetooth.available()) {
    processCommand(bluetooth.read());
  }

  // USB Serial input is also supported for debugging.
  if (Serial.available()) {
    processCommand(Serial.read());
  }
}

void processCommand(char command) {
  command = toupper(command);

  switch (command) {
    case 'F':
      controlMode = MANUAL_MODE;
      moveForward();
      sendStatus(F("Manual: Forward"));
      break;
    case 'B':
      controlMode = MANUAL_MODE;
      moveBackward();
      sendStatus(F("Manual: Backward"));
      break;
    case 'L':
      controlMode = MANUAL_MODE;
      turnLeft();
      sendStatus(F("Manual: Left"));
      break;
    case 'R':
      controlMode = MANUAL_MODE;
      turnRight();
      sendStatus(F("Manual: Right"));
      break;
    case 'S':
      controlMode = MANUAL_MODE;
      stopMotors();
      sendStatus(F("Manual: Stop"));
      break;
    case 'A':
      stopMotors();
      controlMode = AUTONOMOUS_MODE;
      sendStatus(F("Autonomous mode enabled"));
      break;
    case 'M':
      stopMotors();
      controlMode = MANUAL_MODE;
      sendStatus(F("Manual mode enabled"));
      break;
    default:
      // Ignore unsupported characters and line endings.
      break;
  }
}

void setMotorSpeeds(byte speedValue) {
  motor1.setSpeed(speedValue);
  motor2.setSpeed(speedValue);
  motor3.setSpeed(speedValue);
  motor4.setSpeed(speedValue);
}

void moveForward() {
  setMotorSpeeds(MOTOR_SPEED);
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void moveBackward() {
  setMotorSpeeds(MOTOR_SPEED);
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turnLeft() {
  setMotorSpeeds(MOTOR_SPEED);
  motor1.run(BACKWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(FORWARD);
}

void turnRight() {
  setMotorSpeeds(MOTOR_SPEED);
  motor1.run(FORWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(BACKWARD);
}

void stopMotors() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

long measureDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) {
    return 400;  // No echo: treat as no nearby obstacle.
  }

  return (long)(duration * 0.0343 / 2.0);
}

long scanAtAngle(byte angle) {
  scanServo.write(angle);
  delay(450);
  return measureDistanceCm();
}

void autonomousNavigation() {
  long frontDistance = measureDistanceCm();

  if (frontDistance > OBSTACLE_DISTANCE_CM) {
    moveForward();
    return;
  }

  stopMotors();
  delay(150);

  long leftDistance = scanAtAngle(LEFT_ANGLE);
  long rightDistance = scanAtAngle(RIGHT_ANGLE);

  scanServo.write(CENTER_ANGLE);
  delay(250);

  if (leftDistance > rightDistance &&
      leftDistance > OBSTACLE_DISTANCE_CM) {
    turnLeft();
    delay(450);
  } else if (rightDistance > OBSTACLE_DISTANCE_CM) {
    turnRight();
    delay(450);
  } else {
    moveBackward();
    delay(400);
  }

  stopMotors();
}

void sendStatus(const __FlashStringHelper *message) {
  Serial.println(message);
  bluetooth.println(message);
}
