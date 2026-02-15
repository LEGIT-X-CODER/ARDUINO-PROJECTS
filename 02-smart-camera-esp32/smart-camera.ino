/*
 * ESP32-CAM Smart Camera with 3 Servo Control
 * 
 * This project creates a smart camera system with pan, tilt, and focus control
 * using ESP32-CAM and three servo motors. Camera can be controlled via web interface.
 * 
 * Components:
 * - ESP32-CAM module
 * - 3x SG90 Servo Motors (Pan, Tilt, Focus)
 * - 5V 2A Power Supply
 * - FTDI Programmer (for uploading code)
 */

#include "esp_camera.h"
#include <WiFi.h>
#include <ESP32Servo.h>

// WiFi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Servo objects
Servo panServo;
Servo tiltServo;
Servo focusServo;

// Servo pins
#define PAN_SERVO_PIN 12
#define TILT_SERVO_PIN 13
#define FOCUS_SERVO_PIN 14

// Servo positions
int panPos = 90;
int tiltPos = 90;
int focusPos = 90;

// Camera pins for AI-Thinker ESP32-CAM
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32-CAM Smart Camera Starting...");
  
  // Initialize servos
  panServo.attach(PAN_SERVO_PIN);
  tiltServo.attach(TILT_SERVO_PIN);
  focusServo.attach(FOCUS_SERVO_PIN);
  
  // Set initial positions
  panServo.write(panPos);
  tiltServo.write(tiltPos);
  focusServo.write(focusPos);
  
  // Camera configuration
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  
  // Frame size and quality
  if(psramFound()){
    config.frame_size = FRAMESIZE_UXGA;
    config.jpeg_quality = 10;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }
  
  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Camera Ready! Use 'http://");
  Serial.print(WiFi.localIP());
  Serial.println("' to connect");
  
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  
  if (client) {
    Serial.println("New Client Connected");
    String currentLine = "";
    
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        
        if (c == '\n') {
          if (currentLine.length() == 0) {
            // Send HTTP response
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();
            
            // HTML page
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<style>body{font-family:Arial;text-align:center;margin:20px;}");
            client.println("button{padding:15px 30px;font-size:18px;margin:10px;}</style></head>");
            client.println("<body><h1>ESP32-CAM Smart Camera</h1>");
            client.println("<img src=\"http://" + WiFi.localIP().toString() + ":81/stream\" style=\"width:100%;max-width:600px;\">");
            
            // Pan controls
            client.println("<h2>Pan Control</h2>");
            client.println("<button onclick=\"location.href='/pan/left'\">← Left</button>");
            client.println("<button onclick=\"location.href='/pan/center'\">Center</button>");
            client.println("<button onclick=\"location.href='/pan/right'\">Right →</button>");
            
            // Tilt controls
            client.println("<h2>Tilt Control</h2>");
            client.println("<button onclick=\"location.href='/tilt/up'\">↑ Up</button>");
            client.println("<button onclick=\"location.href='/tilt/center'\">Center</button>");
            client.println("<button onclick=\"location.href='/tilt/down'\">↓ Down</button>");
            
            // Focus controls
            client.println("<h2>Focus Control</h2>");
            client.println("<button onclick=\"location.href='/focus/near'\">Near</button>");
            client.println("<button onclick=\"location.href='/focus/mid'\">Mid</button>");
            client.println("<button onclick=\"location.href='/focus/far'\">Far</button>");
            
            client.println("</body></html>");
            client.println();
            break;
          } else {
            // Process commands
            if (currentLine.indexOf("GET /pan/left") >= 0) {
              panPos = max(0, panPos - 15);
              panServo.write(panPos);
            } else if (currentLine.indexOf("GET /pan/right") >= 0) {
              panPos = min(180, panPos + 15);
              panServo.write(panPos);
            } else if (currentLine.indexOf("GET /pan/center") >= 0) {
              panPos = 90;
              panServo.write(panPos);
            } else if (currentLine.indexOf("GET /tilt/up") >= 0) {
              tiltPos = max(0, tiltPos - 15);
              tiltServo.write(tiltPos);
            } else if (currentLine.indexOf("GET /tilt/down") >= 0) {
              tiltPos = min(180, tiltPos + 15);
              tiltServo.write(tiltPos);
            } else if (currentLine.indexOf("GET /tilt/center") >= 0) {
              tiltPos = 90;
              tiltServo.write(tiltPos);
            } else if (currentLine.indexOf("GET /focus/near") >= 0) {
              focusPos = 45;
              focusServo.write(focusPos);
            } else if (currentLine.indexOf("GET /focus/mid") >= 0) {
              focusPos = 90;
              focusServo.write(focusPos);
            } else if (currentLine.indexOf("GET /focus/far") >= 0) {
              focusPos = 135;
              focusServo.write(focusPos);
            }
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    client.stop();
    Serial.println("Client Disconnected");
  }
}
