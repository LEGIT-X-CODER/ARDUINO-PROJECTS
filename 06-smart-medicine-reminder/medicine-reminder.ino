/*
 * Smart Medicine Reminder System
 * 
 * Features:
 * - Set multiple medicine alarms using 4x4 keypad
 * - Display time on 4-digit 7-segment display
 * - Buzzer alerts for medicine time
 * - Store up to 5 medicine schedules
 * 
 * Components:
 * - Arduino Uno
 * - TM1637 4-Digit 7-Segment Display
 * - 4x4 Matrix Keypad
 * - Buzzer
 * - RTC DS1307 Module (for accurate timekeeping)
 */

#include <Wire.h>
#include <RTClib.h>
#include <TM1637Display.h>
#include <Keypad.h>

// TM1637 Display pins
#define CLK_PIN 2
#define DIO_PIN 3

// Buzzer pin
#define BUZZER_PIN 13

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
TM1637Display display(CLK_PIN, DIO_PIN);
RTC_DS1307 rtc;

// Medicine schedule structure
struct MedicineTime {
  int hour;
  int minute;
  bool active;
};

MedicineTime schedule[5];
int scheduleCount = 0;
bool alarmTriggered = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  
  // Initialize display
  display.setBrightness(0x0f);
  
  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("RTC not found!");
    display.showNumberDec(8888);
    while (1);
  }
  
  if (!rtc.isrunning()) {
    Serial.println("RTC not running, setting time...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  
  // Initialize schedule
  for (int i = 0; i < 5; i++) {
    schedule[i].active = false;
  }
  
  Serial.println("Smart Medicine Reminder");
  Serial.println("Press A to add medicine time");
  Serial.println("Press B to view schedule");
  Serial.println("Press C to clear all alarms");
  
  delay(1000);
}

void loop() {
  DateTime now = rtc.now();
  
  // Display current time (HHMM format)
  int displayTime = now.hour() * 100 + now.minute();
  display.showNumberDecEx(displayTime, 0b11100000, true);
  
  // Check for keypad input
  char key = keypad.getKey();
  if (key) {
    handleKeypress(key, now);
  }
  
  // Check medicine schedule
  checkMedicineTime(now);
  
  delay(100);
}

void handleKeypress(char key, DateTime now) {
  if (key == 'A') {
    // Add new medicine time
    addMedicineTime();
  } else if (key == 'B') {
    // View schedule
    viewSchedule();
  } else if (key == 'C') {
    // Clear all alarms
    clearSchedule();
  } else if (key == '#') {
    // Stop alarm
    stopAlarm();
  }
}

void addMedicineTime() {
  if (scheduleCount >= 5) {
    Serial.println("Schedule full! Clear some alarms first.");
    errorBeep();
    return;
  }
  
  Serial.println("Enter medicine time (HHMM):");
  display.showNumberDec(0, true);
  
  String timeInput = "";
  unsigned long startTime = millis();
  
  while (timeInput.length() < 4 && millis() - startTime < 30000) {
    char key = keypad.getKey();
    if (key && key >= '0' && key <= '9') {
      timeInput += key;
      display.showNumberDec(timeInput.toInt(), true);
      tone(BUZZER_PIN, 1000, 50);
    }
    delay(10);
  }
  
  if (timeInput.length() == 4) {
    int hour = timeInput.substring(0, 2).toInt();
    int minute = timeInput.substring(2, 4).toInt();
    
    if (hour >= 0 && hour < 24 && minute >= 0 && minute < 60) {
      schedule[scheduleCount].hour = hour;
      schedule[scheduleCount].minute = minute;
      schedule[scheduleCount].active = true;
      scheduleCount++;
      
      Serial.print("Medicine time added: ");
      Serial.print(hour);
      Serial.print(":");
      Serial.println(minute);
      
      successBeep();
    } else {
      Serial.println("Invalid time!");
      errorBeep();
    }
  }
}

void viewSchedule() {
  Serial.println("=== Medicine Schedule ===");
  for (int i = 0; i < scheduleCount; i++) {
    if (schedule[i].active) {
      Serial.print(i + 1);
      Serial.print(". ");
      if (schedule[i].hour < 10) Serial.print("0");
      Serial.print(schedule[i].hour);
      Serial.print(":");
      if (schedule[i].minute < 10) Serial.print("0");
      Serial.println(schedule[i].minute);
    }
  }
  Serial.println("========================");
}

void clearSchedule() {
  for (int i = 0; i < 5; i++) {
    schedule[i].active = false;
  }
  scheduleCount = 0;
  Serial.println("All alarms cleared!");
  successBeep();
}

void checkMedicineTime(DateTime now) {
  for (int i = 0; i < scheduleCount; i++) {
    if (schedule[i].active) {
      if (now.hour() == schedule[i].hour && now.minute() == schedule[i].minute && !alarmTriggered) {
        triggerAlarm();
        alarmTriggered = true;
      }
    }
  }
  
  // Reset alarm trigger after minute changes
  static int lastMinute = -1;
  if (now.minute() != lastMinute) {
    alarmTriggered = false;
    lastMinute = now.minute();
  }
}

void triggerAlarm() {
  Serial.println("!!! MEDICINE TIME !!!");
  Serial.println("Press # to stop alarm");
  
  // Flash display and beep
  for (int i = 0; i < 30; i++) {
    display.showNumberDec(8888);
    tone(BUZZER_PIN, 2000, 200);
    delay(300);
    display.clear();
    delay(200);
    
    // Check if user pressed # to stop
    if (keypad.getKey() == '#') {
      stopAlarm();
      break;
    }
  }
}

void stopAlarm() {
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Alarm stopped");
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
