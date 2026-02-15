/*
 * R307 Fingerprint Attendance System
 * 
 * Features:
 * - Enroll new fingerprints
 * - Verify fingerprints for attendance
 * - Display on 16x2 I2C LCD
 * - Store attendance records
 * - LED and buzzer feedback
 * 
 * Components:
 * - Arduino Uno
 * - R307 Fingerprint Sensor
 * - 16x2 I2C LCD Display
 * - Buzzer
 * - LED (Green and Red)
 * - Push buttons (Enroll, Delete)
 */

#include <Adafruit_Fingerprint.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Software Serial for R307 (if using hardware serial, use Serial1)
#include <SoftwareSerial.h>
SoftwareSerial mySerial(2, 3);  // RX, TX

Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 columns, 2 rows

// Pin definitions
#define BUZZER_PIN 8
#define LED_GREEN 9
#define LED_RED 10
#define ENROLL_BUTTON 4
#define DELETE_BUTTON 5

// Variables
uint8_t id = 1;  // Fingerprint ID counter
int attendanceCount = 0;

void setup() {
  Serial.begin(9600);
  
  // Initialize pins
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(ENROLL_BUTTON, INPUT_PULLUP);
  pinMode(DELETE_BUTTON, INPUT_PULLUP);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Fingerprint");
  lcd.setCursor(0, 1);
  lcd.print("Attendance");
  delay(2000);
  lcd.clear();
  
  // Initialize fingerprint sensor
  finger.begin(57600);
  if (finger.verifyPassword()) {
    Serial.println("Fingerprint sensor found!");
    lcd.setCursor(0, 0);
    lcd.print("Sensor Ready!");
    delay(1000);
  } else {
    Serial.println("Fingerprint sensor not found!");
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
    while (1) { delay(1); }
  }
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place Finger");
  
  Serial.println("Fingerprint Attendance System");
  Serial.println("Press Enroll button to add new fingerprint");
}

void loop() {
  // Check enroll button
  if (digitalRead(ENROLL_BUTTON) == LOW) {
    delay(50);  // Debounce
    if (digitalRead(ENROLL_BUTTON) == LOW) {
      enrollFingerprint();
      while (digitalRead(ENROLL_BUTTON) == LOW);  // Wait for release
    }
  }
  
  // Check delete button
  if (digitalRead(DELETE_BUTTON) == LOW) {
    delay(50);
    if (digitalRead(DELETE_BUTTON) == LOW) {
      deleteFingerprint();
      while (digitalRead(DELETE_BUTTON) == LOW);
    }
  }
  
  // Check for fingerprint
  getFingerprintID();
  delay(50);
}

void enrollFingerprint() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enroll ID #");
  lcd.print(id);
  Serial.print("Enrolling ID #");
  Serial.println(id);
  
  lcd.setCursor(0, 1);
  lcd.print("Place finger");
  
  int p = -1;
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    if (p == FINGERPRINT_OK) {
      Serial.println("Image taken");
    }
  }
  
  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) {
    lcd.clear();
    lcd.print("Error!");
    errorBeep();
    delay(2000);
    return;
  }
  
  lcd.clear();
  lcd.print("Remove finger");
  delay(2000);
  
  p = 0;
  while (p != FINGERPRINT_NOFINGER) {
    p = finger.getImage();
  }
  
  lcd.clear();
  lcd.print("Place same");
  lcd.setCursor(0, 1);
  lcd.print("finger again");
  
  p = -1;
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
  }
  
  p = finger.image2Tz(2);
  if (p != FINGERPRINT_OK) {
    lcd.clear();
    lcd.print("Error!");
    errorBeep();
    delay(2000);
    return;
  }
  
  p = finger.createModel();
  if (p == FINGERPRINT_OK) {
    Serial.println("Prints matched!");
  } else {
    lcd.clear();
    lcd.print("Prints didn't");
    lcd.setCursor(0, 1);
    lcd.print("match!");
    errorBeep();
    delay(2000);
    return;
  }
  
  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK) {
    lcd.clear();
    lcd.print("Enrolled!");
    lcd.setCursor(0, 1);
    lcd.print("ID #");
    lcd.print(id);
    successBeep();
    id++;
    delay(2000);
  } else {
    lcd.clear();
    lcd.print("Store Error!");
    errorBeep();
    delay(2000);
  }
  
  lcd.clear();
  lcd.print("Place Finger");
}

void getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return;
  
  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return;
  
  p = finger.fingerFastSearch();
  if (p == FINGERPRINT_OK) {
    // Match found!
    Serial.print("Found ID #");
    Serial.print(finger.fingerID);
    Serial.print(" with confidence ");
    Serial.println(finger.confidence);
    
    lcd.clear();
    lcd.print("Welcome!");
    lcd.setCursor(0, 1);
    lcd.print("ID: ");
    lcd.print(finger.fingerID);
    
    digitalWrite(LED_GREEN, HIGH);
    successBeep();
    
    attendanceCount++;
    Serial.print("Attendance count: ");
    Serial.println(attendanceCount);
    
    delay(2000);
    digitalWrite(LED_GREEN, LOW);
    lcd.clear();
    lcd.print("Place Finger");
  } else {
    // No match
    lcd.clear();
    lcd.print("Not Found!");
    digitalWrite(LED_RED, HIGH);
    errorBeep();
    delay(1000);
    digitalWrite(LED_RED, LOW);
    lcd.clear();
    lcd.print("Place Finger");
  }
}

void deleteFingerprint() {
  lcd.clear();
  lcd.print("Delete All?");
  lcd.setCursor(0, 1);
  lcd.print("Press again");
  delay(2000);
  
  if (digitalRead(DELETE_BUTTON) == LOW) {
    finger.emptyDatabase();
    lcd.clear();
    lcd.print("All Deleted!");
    id = 1;
    successBeep();
    delay(2000);
    lcd.clear();
    lcd.print("Place Finger");
  }
}

void successBeep() {
  tone(BUZZER_PIN, 1500, 100);
  delay(150);
  tone(BUZZER_PIN, 2000, 100);
}

void errorBeep() {
  tone(BUZZER_PIN, 500, 200);
  delay(250);
  tone(BUZZER_PIN, 300, 200);
}
