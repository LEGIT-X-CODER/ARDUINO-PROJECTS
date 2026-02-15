/*
 * 360° Solar Tracker with 4 LDR Sensors
 * 
 * Automatically tracks the sun's position using 4 LDR (Light Dependent Resistor) sensors
 * and adjusts solar panel orientation for maximum efficiency.
 * 
 * Components:
 * - Arduino Uno
 * - 4x LDR Sensors (Top-Left, Top-Right, Bottom-Left, Bottom-Right)
 * - 2x SG90 Servo Motors (Horizontal and Vertical axis)
 * - Solar Panel
 * - 10kΩ Resistors (4x for LDR voltage divider)
 */

#include <Servo.h>

// LDR Sensor Pins (Analog)
#define LDR_TOP_LEFT A0
#define LDR_TOP_RIGHT A1
#define LDR_BOTTOM_LEFT A2
#define LDR_BOTTOM_RIGHT A3

// Servo Pins
#define SERVO_HORIZONTAL 9  // Left-Right movement
#define SERVO_VERTICAL 10   // Up-Down movement

// Servo objects
Servo horizontalServo;
Servo verticalServo;

// Servo positions
int horizontalPos = 90;
int verticalPos = 90;

// Sensitivity threshold
#define THRESHOLD 10  // Minimum difference to trigger movement
#define SERVO_DELAY 15  // Delay for smooth servo movement

void setup() {
  Serial.begin(9600);
  
  // Attach servos
  horizontalServo.attach(SERVO_HORIZONTAL);
  verticalServo.attach(SERVO_VERTICAL);
  
  // Set initial position (facing forward)
  horizontalServo.write(horizontalPos);
  verticalServo.write(verticalPos);
  
  Serial.println("360° Solar Tracker Initialized");
  Serial.println("Tracking sun position...");
  
  delay(2000);
}

void loop() {
  // Read LDR values
  int topLeft = analogRead(LDR_TOP_LEFT);
  int topRight = analogRead(LDR_TOP_RIGHT);
  int bottomLeft = analogRead(LDR_BOTTOM_LEFT);
  int bottomRight = analogRead(LDR_BOTTOM_RIGHT);
  
  // Calculate average values for each axis
  int topAvg = (topLeft + topRight) / 2;
  int bottomAvg = (bottomLeft + bottomRight) / 2;
  int leftAvg = (topLeft + bottomLeft) / 2;
  int rightAvg = (topRight + bottomRight) / 2;
  
  // Debug output
  Serial.print("TL:"); Serial.print(topLeft);
  Serial.print(" TR:"); Serial.print(topRight);
  Serial.print(" BL:"); Serial.print(bottomLeft);
  Serial.print(" BR:"); Serial.print(bottomRight);
  Serial.print(" | H:"); Serial.print(horizontalPos);
  Serial.print(" V:"); Serial.println(verticalPos);
  
  // Horizontal tracking (Left-Right)
  int horizontalDiff = leftAvg - rightAvg;
  if (abs(horizontalDiff) > THRESHOLD) {
    if (horizontalDiff > 0) {
      // More light on left, move left
      horizontalPos = constrain(horizontalPos - 1, 0, 180);
    } else {
      // More light on right, move right
      horizontalPos = constrain(horizontalPos + 1, 0, 180);
    }
    horizontalServo.write(horizontalPos);
  }
  
  // Vertical tracking (Up-Down)
  int verticalDiff = topAvg - bottomAvg;
  if (abs(verticalDiff) > THRESHOLD) {
    if (verticalDiff > 0) {
      // More light on top, move up
      verticalPos = constrain(verticalPos - 1, 0, 180);
    } else {
      // More light on bottom, move down
      verticalPos = constrain(verticalPos + 1, 0, 180);
    }
    verticalServo.write(verticalPos);
  }
  
  delay(SERVO_DELAY);
}
