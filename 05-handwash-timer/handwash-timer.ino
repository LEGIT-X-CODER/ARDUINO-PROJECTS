/*
 * Handwash Timer with Pump and Ultrasonic Sensor
 * 
 * Automatic handwash system that:
 * - Detects hands using ultrasonic sensor
 * - Dispenses soap/water using pump
 * - Times 20 seconds for proper handwashing
 * - Provides visual/audio feedback
 * 
 * Components:
 * - Arduino Uno
 * - HC-SR04 Ultrasonic Sensor
 * - 5V Water Pump / Soap Dispenser
 * - Relay Module
 * - Buzzer
 * - LED
 */

// Pin definitions
#define TRIG_PIN 7
#define ECHO_PIN 6
#define PUMP_PIN 8      // Connected to relay
#define BUZZER_PIN 9
#define LED_PIN 13

// Constants
#define HAND_DISTANCE 15    // Distance in cm to detect hands
#define WASH_TIME 20000     // 20 seconds in milliseconds
#define DISPENSE_TIME 1000  // 1 second pump activation

unsigned long washStartTime = 0;
bool isWashing = false;
bool pumpActivated = false;

void setup() {
  Serial.begin(9600);
  
  // Pin modes
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  
  // Initial states
  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  
  Serial.println("Handwash Timer Initialized");
  Serial.println("Place hands under sensor to start");
  
  delay(1000);
}

void loop() {
  float distance = getDistance();
  unsigned long currentTime = millis();
  
  // Debug output
  Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
  
  // Detect hands
  if (distance > 0 && distance < HAND_DISTANCE && !isWashing) {
    // Hands detected - start washing cycle
    startWashing();
  }
  
  // Manage washing cycle
  if (isWashing) {
    unsigned long elapsedTime = currentTime - washStartTime;
    unsigned long remainingTime = WASH_TIME - elapsedTime;
    
    // Activate pump for first second
    if (elapsedTime < DISPENSE_TIME && !pumpActivated) {
      digitalWrite(PUMP_PIN, HIGH);
      pumpActivated = true;
      Serial.println("Dispensing soap/water...");
    } else if (elapsedTime >= DISPENSE_TIME && pumpActivated) {
      digitalWrite(PUMP_PIN, LOW);
    }
    
    // LED blink during washing
    if (elapsedTime % 1000 < 500) {
      digitalWrite(LED_PIN, HIGH);
    } else {
      digitalWrite(LED_PIN, LOW);
    }
    
    // Beep every 5 seconds
    if (elapsedTime % 5000 < 100) {
      tone(BUZZER_PIN, 1000, 100);
    }
    
    // Display remaining time
    if (elapsedTime % 1000 < 50) {
      Serial.print("Wash time remaining: ");
      Serial.print(remainingTime / 1000);
      Serial.println(" seconds");
    }
    
    // Check if washing time is complete
    if (elapsedTime >= WASH_TIME) {
      finishWashing();
    }
  }
  
  delay(100);
}

// Function to measure distance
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

// Start washing cycle
void startWashing() {
  Serial.println("=== HANDWASHING STARTED ===");
  Serial.println("Wash for 20 seconds!");
  
  isWashing = true;
  pumpActivated = false;
  washStartTime = millis();
  
  // Welcome beep
  tone(BUZZER_PIN, 1500, 200);
  delay(250);
  tone(BUZZER_PIN, 2000, 200);
}

// Finish washing cycle
void finishWashing() {
  Serial.println("=== HANDWASHING COMPLETE ===");
  Serial.println("Great job! Hands are clean!");
  
  isWashing = false;
  pumpActivated = false;
  
  // Turn off pump (safety)
  digitalWrite(PUMP_PIN, LOW);
  
  // Success melody
  tone(BUZZER_PIN, 1000, 200);
  delay(250);
  tone(BUZZER_PIN, 1500, 200);
  delay(250);
  tone(BUZZER_PIN, 2000, 300);
  
  // Flash LED
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
  }
  
  delay(3000);  // Wait before next cycle
}
