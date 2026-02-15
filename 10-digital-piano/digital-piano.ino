/*
 * Digital Piano using TTP223 Touch Sensors
 * 
 * Create a simple piano with 8 keys using capacitive touch sensors.
 * Each key plays a different musical note.
 * 
 * Components:
 * - Arduino Uno
 * - 8x TTP223 Capacitive Touch Sensors
 * - Buzzer (Piezo speaker)
 * - LEDs (optional for visual feedback)
 */

// Pin definitions
#define BUZZER_PIN 13

// Touch sensor pins (8 keys)
#define KEY_C 2
#define KEY_D 3
#define KEY_E 4
#define KEY_F 5
#define KEY_G 6
#define KEY_A 7
#define KEY_B 8
#define KEY_C2 9  // High C

// LED pins (optional)
#define LED_1 10
#define LED_2 11
#define LED_3 12

// Musical note frequencies (in Hz)
#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523

// Note duration
#define NOTE_DURATION 200

void setup() {
  Serial.begin(9600);
  
  // Initialize touch sensor pins
  pinMode(KEY_C, INPUT);
  pinMode(KEY_D, INPUT);
  pinMode(KEY_E, INPUT);
  pinMode(KEY_F, INPUT);
  pinMode(KEY_G, INPUT);
  pinMode(KEY_A, INPUT);
  pinMode(KEY_B, INPUT);
  pinMode(KEY_C2, INPUT);
  
  // Initialize buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Initialize LEDs (optional)
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(LED_3, OUTPUT);
  
  Serial.println("Digital Piano Ready!");
  Serial.println("Touch the sensors to play notes");
  
  // Play startup melody
  playStartupMelody();
  
  delay(1000);
}

void loop() {
  // Read all touch sensors
  bool keyC = digitalRead(KEY_C);
  bool keyD = digitalRead(KEY_D);
  bool keyE = digitalRead(KEY_E);
  bool keyF = digitalRead(KEY_F);
  bool keyG = digitalRead(KEY_G);
  bool keyA = digitalRead(KEY_A);
  bool keyB = digitalRead(KEY_B);
  bool keyC2 = digitalRead(KEY_C2);
  
  // Play corresponding note when key is touched
  if (keyC) {
    playNote(NOTE_C4, "C4");
    flashLED(LED_1);
  } else if (keyD) {
    playNote(NOTE_D4, "D4");
    flashLED(LED_1);
  } else if (keyE) {
    playNote(NOTE_E4, "E4");
    flashLED(LED_2);
  } else if (keyF) {
    playNote(NOTE_F4, "F4");
    flashLED(LED_2);
  } else if (keyG) {
    playNote(NOTE_G4, "G4");
    flashLED(LED_2);
  } else if (keyA) {
    playNote(NOTE_A4, "A4");
    flashLED(LED_3);
  } else if (keyB) {
    playNote(NOTE_B4, "B4");
    flashLED(LED_3);
  } else if (keyC2) {
    playNote(NOTE_C5, "C5");
    flashLED(LED_3);
  } else {
    noTone(BUZZER_PIN);
    digitalWrite(LED_1, LOW);
    digitalWrite(LED_2, LOW);
    digitalWrite(LED_3, LOW);
  }
  
  delay(10);
}

void playNote(int frequency, const char* noteName) {
  tone(BUZZER_PIN, frequency);
  Serial.print("Playing: ");
  Serial.println(noteName);
}

void flashLED(int ledPin) {
  digitalWrite(ledPin, HIGH);
}

void playStartupMelody() {
  // Play a simple startup melody (C-E-G-C)
  tone(BUZZER_PIN, NOTE_C4, 200);
  delay(250);
  tone(BUZZER_PIN, NOTE_E4, 200);
  delay(250);
  tone(BUZZER_PIN, NOTE_G4, 200);
  delay(250);
  tone(BUZZER_PIN, NOTE_C5, 400);
  delay(500);
  noTone(BUZZER_PIN);
}

// Bonus: Function to play a demo song
void playDemoSong() {
  // Twinkle Twinkle Little Star
  int melody[] = {
    NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
    NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4
  };
  
  int noteDurations[] = {
    4, 4, 4, 4, 4, 4, 2,
    4, 4, 4, 4, 4, 4, 2
  };
  
  for (int i = 0; i < 14; i++) {
    int duration = 1000 / noteDurations[i];
    tone(BUZZER_PIN, melody[i], duration);
    delay(duration * 1.3);
    noTone(BUZZER_PIN);
  }
}
