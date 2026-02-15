/*
 * Automatic Pet Feeder with IR and Ultrasonic Sensors
 * 
 * This smart pet feeder dispenses food automatically and detects:
 * - If food is already present in the bowl (IR sensor)
 * - If pet is nearby (Ultrasonic sensor)
 * 
 * Components:
 * - Arduino Uno
 * - IR Sensor (for food detection)
 * - HC-SR04 Ultrasonic Sensor (for pet detection)
 * - SG90 Servo Motor (for food dispensing)
 * - Food container and bowl
 */

#include <Servo.h>

// Pin definitions
#define IR_SENSOR_PIN 2
#define TRIG_PIN 7
#define ECHO_PIN 6
#define SERVO_PIN 9
#define LED_PIN 13

// Constants
#define PET_DISTANCE 30  // Distance in cm to detect pet
#define DISPENSE_ANGLE 90  // Servo angle to dispense food
#define CLOSE_ANGLE 0      // Servo angle to close
#define FEED_INTERVAL 28800000  // 8 hours in milliseconds

Servo foodServo;
unsigned long lastFeedTime = 0;
bool foodPresent = false;
bool petNearby = false;

void setup() {
  Serial.begin(9600);
  
  // Pin modes
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  
  // Initialize servo
  foodServo.attach(SERVO_PIN);
  foodServo.write(CLOSE_ANGLE);
  
  Serial.println("Automatic Pet Feeder Initialized");
  Serial.println("System ready!");
  
  delay(1000);
}

void loop() {
  // Check if food is present in bowl
  foodPresent = digitalRead(IR_SENSOR_PIN);
  
  // Check if pet is nearby
  float distance = getDistance();
  petNearby = (distance > 0 && distance < PET_DISTANCE);
  
  // Get current time
  unsigned long currentTime = millis();
  
  // Debug output
  Serial.print("Food Present: "); Serial.print(foodPresent ? "Yes" : "No");
  Serial.print(" | Pet Nearby: "); Serial.print(petNearby ? "Yes" : "No");
  Serial.print(" | Distance: "); Serial.print(distance); Serial.println(" cm");
  
  // Feeding logic
  if (!foodPresent && petNearby) {
    // No food in bowl and pet is nearby
    if (currentTime - lastFeedTime >= FEED_INTERVAL || lastFeedTime == 0) {
      dispenseFeed();
      lastFeedTime = currentTime;
    } else {
      Serial.println("Waiting for next feeding time...");
    }
  } else if (foodPresent) {
    Serial.println("Food already present in bowl");
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
  
  delay(1000);
}

// Function to measure distance using ultrasonic sensor
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  
  float distance = duration * 0.034 / 2;
  return distance;
}

// Function to dispense food
void dispenseFeed() {
  Serial.println("Dispensing food...");
  
  // Blink LED to indicate feeding
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
  
  // Open servo to dispense food
  foodServo.write(DISPENSE_ANGLE);
  delay(2000);  // Keep open for 2 seconds
  
  // Close servo
  foodServo.write(CLOSE_ANGLE);
  delay(500);
  
  Serial.println("Food dispensed successfully!");
  digitalWrite(LED_PIN, HIGH);
}
