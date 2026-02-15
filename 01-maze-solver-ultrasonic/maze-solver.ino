/*
 * Maze Solver Robot with 3 Ultrasonic Sensors
 * 
 * This robot navigates through a maze using three HC-SR04 ultrasonic sensors
 * mounted on the front, left, and right sides. It uses a wall-following algorithm
 * to find the exit.
 * 
 * Components:
 * - Arduino Uno
 * - 3x HC-SR04 Ultrasonic Sensors
 * - L298N Motor Driver
 * - 2x DC Motors
 * - 9V Battery
 * - Chassis with wheels
 */

// Motor Driver Pins
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11
#define ENA 5  // PWM pin for left motor speed
#define ENB 6  // PWM pin for right motor speed

// Ultrasonic Sensor Pins
#define TRIG_FRONT 7
#define ECHO_FRONT 6
#define TRIG_LEFT 5
#define ECHO_LEFT 4
#define TRIG_RIGHT 3
#define ECHO_RIGHT 2

// Distance thresholds (in cm)
#define WALL_DISTANCE 15
#define SAFE_DISTANCE 20
#define TURN_DISTANCE 10

// Motor speed
#define MOTOR_SPEED 150
#define TURN_SPEED 120

void setup() {
  Serial.begin(9600);
  
  // Motor pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  
  // Ultrasonic sensor pins
  pinMode(TRIG_FRONT, OUTPUT);
  pinMode(ECHO_FRONT, INPUT);
  pinMode(TRIG_LEFT, OUTPUT);
  pinMode(ECHO_LEFT, INPUT);
  pinMode(TRIG_RIGHT, OUTPUT);
  pinMode(ECHO_RIGHT, INPUT);
  
  Serial.println("Maze Solver Robot Initialized");
  delay(2000);
}

void loop() {
  // Read distances from all sensors
  float frontDist = getDistance(TRIG_FRONT, ECHO_FRONT);
  float leftDist = getDistance(TRIG_LEFT, ECHO_LEFT);
  float rightDist = getDistance(TRIG_RIGHT, ECHO_RIGHT);
  
  // Debug output
  Serial.print("Front: "); Serial.print(frontDist);
  Serial.print(" | Left: "); Serial.print(leftDist);
  Serial.print(" | Right: "); Serial.println(rightDist);
  
  // Maze solving logic (right-hand rule)
  if (frontDist > SAFE_DISTANCE && rightDist > SAFE_DISTANCE) {
    // Can go forward and right is open - turn right
    turnRight();
    delay(300);
  } 
  else if (frontDist > SAFE_DISTANCE) {
    // Path ahead is clear - move forward
    moveForward();
  } 
  else if (rightDist > SAFE_DISTANCE) {
    // Right is open - turn right
    turnRight();
    delay(300);
  } 
  else if (leftDist > SAFE_DISTANCE) {
    // Left is open - turn left
    turnLeft();
    delay(300);
  } 
  else {
    // Dead end - turn around
    turnAround();
  }
  
  delay(100);
}

// Function to measure distance using ultrasonic sensor
float getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  if (duration == 0) return 999; // No echo received
  
  float distance = duration * 0.034 / 2;
  return distance;
}

// Motor control functions
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void turnAround() {
  turnRight();
  delay(1000); // Adjust timing for 180-degree turn
  stopMotors();
  delay(200);
}
