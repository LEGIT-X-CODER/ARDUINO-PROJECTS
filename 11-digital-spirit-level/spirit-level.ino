/*
 * Digital Spirit Level with MPU6050
 * 
 * An electronic spirit level that uses MPU6050 gyroscope/accelerometer
 * to measure tilt angles and provides visual/audio feedback when level.
 * 
 * Components:
 * - Arduino Uno
 * - MPU6050 Gyroscope/Accelerometer Module
 * - 16x2 I2C LCD Display
 * - Buzzer
 * - LED (Green for level, Red for tilted)
 */

#include <Wire.h>
#include <MPU6050.h>
#include <LiquidCrystal_I2C.h>

MPU6050 mpu;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin definitions
#define BUZZER_PIN 8
#define LED_GREEN 9
#define LED_RED 10

// Calibration values (adjust after calibration)
int16_t ax_offset = 0;
int16_t ay_offset = 0;
int16_t az_offset = 0;

// Tilt thresholds (in degrees)
#define LEVEL_THRESHOLD 2.0  // ±2 degrees considered level
#define WARNING_THRESHOLD 5.0

void setup() {
  Serial.begin(9600);
  Wire.begin();
  
  // Initialize pins
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Digital Spirit");
  lcd.setCursor(0, 1);
  lcd.print("Level");
  delay(2000);
  
  // Initialize MPU6050
  Serial.println("Initializing MPU6050...");
  mpu.initialize();
  
  if (mpu.testConnection()) {
    Serial.println("MPU6050 connection successful");
    lcd.clear();
    lcd.print("MPU6050 Ready!");
    delay(1000);
  } else {
    Serial.println("MPU6050 connection failed");
    lcd.clear();
    lcd.print("MPU6050 Error!");
    while (1);
  }
  
  // Calibration message
  lcd.clear();
  lcd.print("Calibrating...");
  lcd.setCursor(0, 1);
  lcd.print("Keep level!");
  delay(2000);
  
  calibrateSensor();
  
  lcd.clear();
  lcd.print("Ready!");
  delay(1000);
  
  Serial.println("Digital Spirit Level Ready");
}

void loop() {
  // Read accelerometer data
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);
  
  // Apply calibration offsets
  ax -= ax_offset;
  ay -= ay_offset;
  az -= az_offset;
  
  // Calculate tilt angles (in degrees)
  float pitch = atan2(ay, sqrt(ax * ax + az * az)) * 180.0 / PI;
  float roll = atan2(-ax, az) * 180.0 / PI;
  
  // Display angles on LCD
  lcd.setCursor(0, 0);
  lcd.print("P:");
  lcd.print(pitch, 1);
  lcd.print("  ");
  lcd.print("R:");
  lcd.print(roll, 1);
  lcd.print("  ");
  
  // Check if level
  bool isLevel = (abs(pitch) < LEVEL_THRESHOLD && abs(roll) < LEVEL_THRESHOLD);
  bool isWarning = (abs(pitch) > WARNING_THRESHOLD || abs(roll) > WARNING_THRESHOLD);
  
  lcd.setCursor(0, 1);
  if (isLevel) {
    lcd.print("*** LEVEL ***   ");
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
    
    // Continuous beep when level
    tone(BUZZER_PIN, 2000);
  } else {
    lcd.print("Tilt: ");
    if (pitch > LEVEL_THRESHOLD) lcd.print("FWD ");
    else if (pitch < -LEVEL_THRESHOLD) lcd.print("BACK");
    else lcd.print("    ");
    
    lcd.print(" ");
    
    if (roll > LEVEL_THRESHOLD) lcd.print("R");
    else if (roll < -LEVEL_THRESHOLD) lcd.print("L");
    else lcd.print(" ");
    
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
    
    noTone(BUZZER_PIN);
    
    // Warning beeps for large tilt
    if (isWarning) {
      tone(BUZZER_PIN, 1000, 100);
      delay(100);
    }
  }
  
  // Serial output for debugging
  Serial.print("Pitch: ");
  Serial.print(pitch);
  Serial.print(" | Roll: ");
  Serial.print(roll);
  Serial.print(" | Level: ");
  Serial.println(isLevel ? "YES" : "NO");
  
  delay(100);
}

void calibrateSensor() {
  long ax_sum = 0, ay_sum = 0, az_sum = 0;
  int samples = 100;
  
  for (int i = 0; i < samples; i++) {
    int16_t ax, ay, az;
    mpu.getAcceleration(&ax, &ay, &az);
    ax_sum += ax;
    ay_sum += ay;
    az_sum += az;
    delay(10);
  }
  
  ax_offset = ax_sum / samples;
  ay_offset = ay_sum / samples;
  az_offset = (az_sum / samples) - 16384;  // 16384 = 1g for ±2g range
  
  Serial.println("Calibration complete!");
  Serial.print("Offsets: ");
  Serial.print(ax_offset);
  Serial.print(", ");
  Serial.print(ay_offset);
  Serial.print(", ");
  Serial.println(az_offset);
}
