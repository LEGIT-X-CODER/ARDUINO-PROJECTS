# ESP32-CAM Smart Camera System

## Overview
A WiFi-enabled smart camera with 3-axis servo control for pan, tilt, and focus adjustments. Control via web browser interface.

## Features
- Live camera streaming
- Pan/Tilt/Focus servo control
- Web-based interface
- WiFi connectivity
- Responsive controls

## Components Required
| Component | Quantity |
|-----------|----------|
| ESP32-CAM Module | 1 |
| SG90 Servo Motor | 3 |
| 5V 2A Power Supply | 1 |
| FTDI Programmer | 1 |
| Jumper Wires | 15 |

## Circuit Connections

### Servos
- **Pan Servo:** GPIO 12
- **Tilt Servo:** GPIO 13
- **Focus Servo:** GPIO 14
- All servos: VCC → 5V, GND → GND

### Programming (FTDI)
- TX → RX
- RX → TX
- GND → GND
- 5V → 5V
- GPIO 0 → GND (for upload mode)

## Setup Instructions

1. **Install ESP32 Board Support**
   - Arduino IDE → File → Preferences
   - Add: `https://dl.espressif.com/dl/package_esp32_index.json`
   - Tools → Board → Boards Manager → Install "ESP32"

2. **Configure WiFi**
   - Edit code: Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD`

3. **Upload Code**
   - Connect GPIO 0 to GND
   - Select "AI Thinker ESP32-CAM" board
   - Upload code
   - Disconnect GPIO 0 after upload

4. **Access Camera**
   - Open Serial Monitor (115200 baud)
   - Note the IP address
   - Open browser: `http://IP_ADDRESS`

## Usage
- Use web interface buttons to control camera position
- Pan: Left/Center/Right
- Tilt: Up/Center/Down
- Focus: Near/Mid/Far

## Troubleshooting
- **Camera not found:** Check power supply (needs 2A minimum)
- **WiFi not connecting:** Verify credentials
- **Servos jittery:** Use external 5V power supply
- **Upload fails:** Ensure GPIO 0 is grounded during upload

## License
MIT License
