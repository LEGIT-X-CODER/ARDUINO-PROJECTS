/*
 * Temperature Controlled Fan with LM35
 * 
 * Automatically controls fan speed based on temperature readings from LM35 sensor.
 * Features:
 * - Automatic fan speed control (0-100%)
 * - Temperature display
 * - Adjustable temperature thresholds
 * - LED indicators
 * 
 * Components:
 * - Arduino Uno
 * - LM35 Temperature Sensor
 * - DC Fan (5V or 12V)
 * - L293D Motor Driver or Transistor
 * - 16x2 LCD Display (optional)
 * - LEDs (Green, Yellow, Red)
 */

// Pin definitions
#define LM35_PIN A0
#define FAN_PIN 9      // PWM pin for fan speed control
#define LED_GREEN 10   // Cool (< 25°C)
#define LED_YELLOW 11  // Warm (25-30°C)
#define LED_RED 12     // Hot (> 30°C)

// Temperature thresholds (in Celsius)
#define TEMP_MIN 25.0    // Fan starts at this temperature
#define TEMP_MAX 40.0    // Fan at 100% speed
#define TEMP_COOL 25.0
#define TEMP_WARM 30.0
#define TEMP_HOT 35.0

// Optional: Include LCD library if using display
// #include <LiquidCrystal.h>
// LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

void setup() {
  Serial.begin(9600);
  
  // Initialize pins
  pinMode(FAN_PIN, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  
  // Initialize LCD (if using)
  // lcd.begin(16, 2);
  // lcd.print("Temp Fan Control");
  // delay(2000);
  // lcd.clear();
  
  Serial.println("Temperature Controlled Fan System");
  Serial.println("LM35 Sensor Initialized");
  
  // Initial state - fan off
  analogWrite(FAN_PIN, 0);
  
  delay(1000);
}

void loop() {
  // Read temperature from LM35
  float temperature = readTemperature();
  
  // Calculate fan speed (0-255)
  int fanSpeed = calculateFanSpeed(temperature);
  
  // Control fan
  analogWrite(FAN_PIN, fanSpeed);
  
  // Update LED indicators
  updateLEDs(temperature);
  
  // Display information
  displayInfo(temperature, fanSpeed);
  
  delay(1000);  // Update every second
}

float readTemperature() {
  // Read analog value from LM35
  int analogValue = analogRead(LM35_PIN);
  
  // Convert to voltage (5V reference, 10-bit ADC)
  float voltage = analogValue * (5.0 / 1023.0);
  
  // Convert voltage to temperature (LM35: 10mV per degree Celsius)
  float temperature = voltage * 100.0;
  
  return temperature;
}

int calculateFanSpeed(float temp) {
  int speed = 0;
  
  if (temp < TEMP_MIN) {
    // Temperature below minimum - fan off
    speed = 0;
  } else if (temp >= TEMP_MAX) {
    // Temperature at or above maximum - fan at 100%
    speed = 255;
  } else {
    // Temperature in range - proportional speed
    float ratio = (temp - TEMP_MIN) / (TEMP_MAX - TEMP_MIN);
    speed = (int)(ratio * 255);
  }
  
  return constrain(speed, 0, 255);
}

void updateLEDs(float temp) {
  // Turn off all LEDs first
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);
  
  // Turn on appropriate LED based on temperature
  if (temp < TEMP_COOL) {
    digitalWrite(LED_GREEN, HIGH);  // Cool
  } else if (temp < TEMP_WARM) {
    digitalWrite(LED_YELLOW, HIGH);  // Warm
  } else {
    digitalWrite(LED_RED, HIGH);  // Hot
  }
}

void displayInfo(float temp, int fanSpeed) {
  // Calculate fan speed percentage
  int speedPercent = map(fanSpeed, 0, 255, 0, 100);
  
  // Serial Monitor output
  Serial.print("Temperature: ");
  Serial.print(temp, 1);
  Serial.print("°C | Fan Speed: ");
  Serial.print(speedPercent);
  Serial.print("% (");
  Serial.print(fanSpeed);
  Serial.println("/255)");
  
  // LCD Display (if using)
  /*
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1);
  lcd.print(" C  ");
  
  lcd.setCursor(0, 1);
  lcd.print("Fan: ");
  lcd.print(speedPercent);
  lcd.print("%    ");
  */
  
  // Status message
  if (temp < TEMP_COOL) {
    Serial.println("Status: Cool - Fan OFF");
  } else if (temp < TEMP_WARM) {
    Serial.println("Status: Comfortable - Fan LOW");
  } else if (temp < TEMP_HOT) {
    Serial.println("Status: Warm - Fan MEDIUM");
  } else {
    Serial.println("Status: Hot - Fan HIGH");
  }
  
  Serial.println("---");
}
