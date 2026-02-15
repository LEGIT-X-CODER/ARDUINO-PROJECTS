/*
 * Pick and Place Robot with FlySky CT6B Controller
 * 
 * This robot uses a FlySky CT6B RC transmitter for wireless control
 * and features a servo-based robotic arm for pick and place operations.
 * 
 * Components:
 * - Arduino Uno
 * - FlySky FS-iA6B Receiver (6 channel)
 * - L293D Motor Driver
 * - 2x DC Motors (for movement)
 * - 4x SG90 Servo Motors (for robotic arm)
 * - 7.4V LiPo Battery
 */

#include <Servo.h>

// RC Receiver Pins (PWM signals from FlySky receiver)
#define CH1_PIN 2  // Right stick left/right (steering)
#define CH2_PIN 3  // Right stick up/down (throttle)
#define CH3_PIN 4  // Left stick up/down (arm base)
#define CH4_PIN 5  // Left stick left/right (arm shoulder)
#define CH5_PIN 6  // Switch A (gripper)
#define CH6_PIN 7  // Switch B (wrist)

// L293D Motor Driver Pins
#define MOTOR_IN1 8
#define MOTOR_IN2 9
#define MOTOR_IN3 10
#define MOTOR_IN4 11
#define MOTOR_ENA 5  // PWM
#define MOTOR_ENB 6  // PWM

// Servo objects for robotic arm
Servo baseServo;      // Base rotation
Servo shoulderServo;  // Shoulder joint
Servo elbowServo;     // Elbow joint
Servo gripperServo;   // Gripper

// Servo pins
#define BASE_SERVO_PIN 12
#define SHOULDER_SERVO_PIN 13
#define ELBOW_SERVO_PIN A0
#define GRIPPER_SERVO_PIN A1

// Servo positions
int basePos = 90;
int shoulderPos = 90;
int elbowPos = 90;
int gripperPos = 90;

void setup() {
  Serial.begin(9600);
  
  // RC receiver pins as inputs
  pinMode(CH1_PIN, INPUT);
  pinMode(CH2_PIN, INPUT);
  pinMode(CH3_PIN, INPUT);
  pinMode(CH4_PIN, INPUT);
  pinMode(CH5_PIN, INPUT);
  pinMode(CH6_PIN, INPUT);
  
  // Motor driver pins
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(MOTOR_IN3, OUTPUT);
  pinMode(MOTOR_IN4, OUTPUT);
  pinMode(MOTOR_ENA, OUTPUT);
  pinMode(MOTOR_ENB, OUTPUT);
  
  // Attach servos
  baseServo.attach(BASE_SERVO_PIN);
  shoulderServo.attach(SHOULDER_SERVO_PIN);
  elbowServo.attach(ELBOW_SERVO_PIN);
  gripperServo.attach(GRIPPER_SERVO_PIN);
  
  // Set initial positions
  baseServo.write(basePos);
  shoulderServo.write(shoulderPos);
  elbowServo.write(elbowPos);
  gripperServo.write(gripperPos);
  
  Serial.println("Pick and Place Robot Initialized");
  Serial.println("Waiting for RC signal...");
  
  delay(2000);
}

void loop() {
  // Read PWM signals from RC receiver
  int ch1 = pulseIn(CH1_PIN, HIGH, 25000);  // Steering
  int ch2 = pulseIn(CH2_PIN, HIGH, 25000);  // Throttle
  int ch3 = pulseIn(CH3_PIN, HIGH, 25000);  // Base rotation
  int ch4 = pulseIn(CH4_PIN, HIGH, 25000);  // Shoulder
  int ch5 = pulseIn(CH5_PIN, HIGH, 25000);  // Gripper
  int ch6 = pulseIn(CH6_PIN, HIGH, 25000);  // Elbow
  
  // Debug output
  Serial.print("CH1:"); Serial.print(ch1);
  Serial.print(" CH2:"); Serial.print(ch2);
  Serial.print(" CH3:"); Serial.print(ch3);
  Serial.print(" CH4:"); Serial.print(ch4);
  Serial.print(" CH5:"); Serial.print(ch5);
  Serial.print(" CH6:"); Serial.println(ch6);
  
  // Control motors (CH1 = steering, CH2 = throttle)
  if (ch1 > 0 && ch2 > 0) {
    controlMotors(ch1, ch2);
  }
  
  // Control robotic arm servos
  if (ch3 > 0) {
    basePos = map(ch3, 1000, 2000, 0, 180);
    baseServo.write(basePos);
  }
  
  if (ch4 > 0) {
    shoulderPos = map(ch4, 1000, 2000, 0, 180);
    shoulderServo.write(shoulderPos);
  }
  
  if (ch5 > 0) {
    gripperPos = map(ch5, 1000, 2000, 30, 90);  // 30=open, 90=closed
    gripperServo.write(gripperPos);
  }
  
  if (ch6 > 0) {
    elbowPos = map(ch6, 1000, 2000, 0, 180);
    elbowServo.write(elbowPos);
  }
  
  delay(20);
}

void controlMotors(int steering, int throttle) {
  // Map RC values to motor speed (-255 to 255)
  int speed = map(throttle, 1000, 2000, -255, 255);
  int turn = map(steering, 1000, 2000, -255, 255);
  
  // Calculate left and right motor speeds
  int leftSpeed = constrain(speed + turn, -255, 255);
  int rightSpeed = constrain(speed - turn, -255, 255);
  
  // Left motor
  if (leftSpeed > 0) {
    digitalWrite(MOTOR_IN1, HIGH);
    digitalWrite(MOTOR_IN2, LOW);
    analogWrite(MOTOR_ENA, abs(leftSpeed));
  } else {
    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, HIGH);
    analogWrite(MOTOR_ENA, abs(leftSpeed));
  }
  
  // Right motor
  if (rightSpeed > 0) {
    digitalWrite(MOTOR_IN3, HIGH);
    digitalWrite(MOTOR_IN4, LOW);
    analogWrite(MOTOR_ENB, abs(rightSpeed));
  } else {
    digitalWrite(MOTOR_IN3, LOW);
    digitalWrite(MOTOR_IN4, HIGH);
    analogWrite(MOTOR_ENB, abs(rightSpeed));
  }
}
