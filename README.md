# Arduino Projects Collection

A comprehensive collection of 12 Arduino/ESP32 projects ranging from robotics to IoT applications. Each project includes complete code, circuit diagrams, and detailed documentation.

## 🚀 Projects

### 1. [Maze Solver Robot](./01-maze-solver-ultrasonic/)
**Difficulty:** Medium | **Components:** 3x HC-SR04, L298N, 2x DC Motors

Autonomous robot that navigates through mazes using three ultrasonic sensors and a right-hand wall-following algorithm.

---

### 2. [Smart Camera System](./02-smart-camera-esp32/)
**Difficulty:** Advanced | **Components:** ESP32-CAM, 3x SG90 Servos

WiFi-controlled camera with pan, tilt, and focus control via web interface.

---

### 3. [Automatic Pet Feeder](./03-automatic-pet-feeder/)
**Difficulty:** Easy | **Components:** IR Sensor, HC-SR04, Servo Motor

Smart pet feeder that detects food presence and pet proximity, dispensing food automatically.

---

### 4. [Pick and Place Robot](./04-pick-and-place-bot/)
**Difficulty:** Advanced | **Components:** FlySky CT6B, L293D, 4x Servos

RC-controlled robot with 4-DOF robotic arm for pick and place operations.

---

### 5. [Handwash Timer](./05-handwash-timer/)
**Difficulty:** Easy | **Components:** HC-SR04, Pump, Buzzer

Automatic handwash system with 20-second timer and soap/water dispenser.

---

### 6. [Smart Medicine Reminder](./06-smart-medicine-reminder/)
**Difficulty:** Medium | **Components:** TM1637 Display, 4x4 Keypad, RTC DS1307

Medicine reminder system with programmable alarms and time display.

---

### 7. [360° Solar Tracker](./07-solar-tracker-360/)
**Difficulty:** Medium | **Components:** 4x LDR, 2x Servos

Dual-axis solar tracker that automatically follows the sun for maximum panel efficiency.

---

### 8. [Smart Helmet for Riders](./08-smart-helmet-rider/)
**Difficulty:** Advanced | **Components:** MQ-2, MQ-3, IR Sensor, 433MHz RF

Safety system with smoke/alcohol detection and helmet-wearing verification. Engine won't start without helmet.

---

### 9. [Fingerprint Attendance System](./09-fingerprint-attendance/)
**Difficulty:** Medium | **Components:** R307 Sensor, I2C LCD 16x2

Biometric attendance system with fingerprint enrollment and verification.

---

### 10. [Digital Piano](./10-digital-piano/)
**Difficulty:** Easy | **Components:** 8x TTP223 Touch Sensors, Buzzer

8-key capacitive touch piano with musical note playback.

---

### 11. [Digital Spirit Level](./11-digital-spirit-level/)
**Difficulty:** Medium | **Components:** MPU6050, I2C LCD, Buzzer

Electronic spirit level with precise tilt angle measurement and audio feedback.

---

### 12. [Temperature Controlled Fan](./12-temperature-controlled-fan/)
**Difficulty:** Easy | **Components:** LM35, DC Fan, L293D

Automatic fan speed controller based on ambient temperature.

---

## 📋 Prerequisites

### Software Requirements
- Arduino IDE (1.8.x or later) or Arduino IDE 2.x
- Required Libraries (install via Library Manager):
  - Servo
  - Wire
  - LiquidCrystal_I2C
  - Adafruit_Fingerprint
  - MPU6050
  - TM1637Display
  - Keypad
  - RTClib
  - RadioHead (for RF projects)
  - ESP32 Board Support (for ESP32-CAM project)

### Hardware Requirements
- Arduino Uno / Nano (most projects)
- ESP32-CAM (for Smart Camera project)
- Various sensors and modules (see individual project folders)
- Jumper wires
- Breadboard
- Power supply (5V/12V as needed)

## 🔧 Getting Started

1. **Clone or download this repository**
   ```bash
   git clone https://github.com/yourusername/arduino-projects.git
   ```

2. **Install Arduino IDE**
   - Download from [arduino.cc](https://www.arduino.cc/en/software)

3. **Install Required Libraries**
   - Open Arduino IDE
   - Go to Sketch → Include Library → Manage Libraries
   - Search and install libraries listed above

4. **Choose a Project**
   - Navigate to the project folder
   - Open the `.ino` file in Arduino IDE
   - Read the README.md for specific instructions

5. **Upload Code**
   - Connect your Arduino board
   - Select correct board and port from Tools menu
   - Click Upload button

## 📁 Project Structure

Each project folder contains:
```
project-name/
├── project-name.ino          # Arduino code
├── README.md                 # Project documentation
├── circuit-diagram.txt       # Circuit connections
├── architecture.md           # Technical details
└── components.txt            # Bill of materials
```

## 🎯 Difficulty Levels

- **Easy:** Beginner-friendly, basic components
- **Medium:** Intermediate skills, multiple sensors
- **Advanced:** Complex systems, wireless communication

## 🛠️ Common Components

Most projects use these common components:
- Arduino Uno/Nano
- Jumper wires (Male-Male, Male-Female)
- Breadboard
- 5V Power supply
- LEDs and resistors
- Buzzers

## 📚 Learning Resources

- [Arduino Official Documentation](https://www.arduino.cc/reference/en/)
- [Arduino Project Hub](https://create.arduino.cc/projecthub)
- [Fritzing](https://fritzing.org/) - For circuit diagrams
- [Tinkercad Circuits](https://www.tinkercad.com/circuits) - Online simulator

## ⚠️ Safety Notes

- Always disconnect power before making circuit changes
- Check voltage ratings of components
- Use appropriate resistors for LEDs
- Be careful with high-current components (motors, relays)
- For battery-powered projects, use correct voltage/polarity

## 🤝 Contributing

Feel free to:
- Report bugs or issues
- Suggest improvements
- Add new projects
- Improve documentation

## 📄 License

This project collection is open source and available under the MIT License.

## 👨‍💻 Author

Created for educational purposes and Arduino enthusiasts.

## 🌟 Acknowledgments

- Arduino Community
- Open source library developers
- All contributors and testers

---

**Happy Making! 🔧⚡**

For questions or support, please open an issue in the repository.
