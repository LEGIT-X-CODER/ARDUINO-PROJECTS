/*
 * Smart Helmet for Rider Safety
 * 
 * This system has TWO units:
 * 1. HELMET UNIT (Transmitter): Detects smoke, alcohol, and helmet wearing
 * 2. BIKE UNIT (Receiver): Controls engine start based on safety conditions
 * 
 * Safety Features:
 * - MQ-2 Smoke Sensor
 * - MQ-3 Alcohol Sensor
 * - IR Sensor (helmet wearing detection)
 * - 433MHz RF Communication
 * - Engine control relay
 * 
 * Components (Helmet Unit):
 * - Arduino Nano
 * - MQ-2 Smoke Sensor
 * - MQ-3 Alcohol Sensor
 * - IR Sensor
 * - 433MHz RF Transmitter
 * - LED indicators
 * - 9V Battery
 * 
 * Components (Bike Unit):
 * - Arduino Nano
 * - 433MHz RF Receiver
 * - Relay Module (for engine control)
 * - Buzzer
 * - LED
 */

// ==================== HELMET UNIT (TRANSMITTER) ====================
// Upload this code to the helmet Arduino

#include <RH_ASK.h>
#include <SPI.h>

// Pin definitions
#define MQ2_PIN A0        // Smoke sensor
#define MQ3_PIN A1        // Alcohol sensor
#define IR_SENSOR_PIN 2   // Helmet wearing detection
#define LED_GREEN 3
#define LED_RED 4
#define RF_TX_PIN 12      // 433MHz transmitter data pin

// Thresholds
#define SMOKE_THRESHOLD 300
#define ALCOHOL_THRESHOLD 400

// RF Driver
RH_ASK rf_driver(2000, 11, RF_TX_PIN, 0);  // 2000 bps, RX=11, TX=12

void setup() {
  Serial.begin(9600);
  
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  
  if (!rf_driver.init()) {
    Serial.println("RF init failed");
  }
  
  Serial.println("Smart Helmet - Transmitter Unit");
  delay(1000);
}

void loop() {
  // Read sensors
  int smokeLevel = analogRead(MQ2_PIN);
  int alcoholLevel = analogRead(MQ3_PIN);
  bool helmetWorn = digitalRead(IR_SENSOR_PIN);  // HIGH = helmet worn
  
  // Debug output
  Serial.print("Smoke:"); Serial.print(smokeLevel);
  Serial.print(" Alcohol:"); Serial.print(alcoholLevel);
  Serial.print(" Helmet:"); Serial.println(helmetWorn ? "ON" : "OFF");
  
  // Check safety conditions
  bool isSafe = true;
  
  if (!helmetWorn) {
    Serial.println("WARNING: Helmet not worn!");
    isSafe = false;
  }
  
  if (smokeLevel > SMOKE_THRESHOLD) {
    Serial.println("WARNING: Smoke detected!");
    isSafe = false;
  }
  
  if (alcoholLevel > ALCOHOL_THRESHOLD) {
    Serial.println("WARNING: Alcohol detected!");
    isSafe = false;
  }
  
  // LED indicators
  if (isSafe) {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
  } else {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
  }
  
  // Transmit status via RF
  char msg[2];
  msg[0] = isSafe ? '1' : '0';
  msg[1] = '\0';
  
  rf_driver.send((uint8_t *)msg, strlen(msg));
  rf_driver.waitPacketSent();
  
  delay(500);
}

// ==================== BIKE UNIT (RECEIVER) ====================
// Upload this code to the bike Arduino
/*
#include <RH_ASK.h>
#include <SPI.h>

// Pin definitions
#define RF_RX_PIN 11      // 433MHz receiver data pin
#define RELAY_PIN 8       // Engine control relay
#define BUZZER_PIN 9
#define LED_GREEN 3
#define LED_RED 4

// RF Driver
RH_ASK rf_driver(2000, RF_RX_PIN, 12, 0);  // 2000 bps, RX=11, TX=12

bool engineEnabled = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  
  digitalWrite(RELAY_PIN, LOW);  // Engine OFF initially
  
  if (!rf_driver.init()) {
    Serial.println("RF init failed");
  }
  
  Serial.println("Smart Helmet - Receiver Unit (Bike)");
  delay(1000);
}

void loop() {
  uint8_t buf[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t buflen = sizeof(buf);
  
  // Check for RF message
  if (rf_driver.recv(buf, &buflen)) {
    buf[buflen] = '\0';
    char status = (char)buf[0];
    
    Serial.print("Received: ");
    Serial.println(status);
    
    if (status == '1') {
      // All safety checks passed - enable engine
      digitalWrite(RELAY_PIN, HIGH);
      digitalWrite(LED_GREEN, HIGH);
      digitalWrite(LED_RED, LOW);
      digitalWrite(BUZZER_PIN, LOW);
      
      if (!engineEnabled) {
        Serial.println("ENGINE ENABLED - Safe to ride!");
        engineEnabled = true;
      }
    } else {
      // Safety check failed - disable engine
      digitalWrite(RELAY_PIN, LOW);
      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_RED, HIGH);
      
      // Alert buzzer
      tone(BUZZER_PIN, 2000, 200);
      delay(300);
      
      if (engineEnabled) {
        Serial.println("ENGINE DISABLED - Safety issue detected!");
        engineEnabled = false;
      }
    }
  }
  
  delay(100);
}
*/
