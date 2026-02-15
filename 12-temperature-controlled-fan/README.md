# Temperature Controlled Fan

## Overview
Automatic fan speed controller that adjusts based on ambient temperature using LM35 sensor.

## Features
- Automatic PWM fan speed control (0-100%)
- Temperature monitoring with LM35
- LED indicators (Green/Yellow/Red)
- Proportional speed control
- Serial temperature display

## Components Required
| Component | Quantity |
|-----------|----------|
| Arduino Uno | 1 |
| LM35 Temperature Sensor | 1 |
| DC Fan (5V or 12V) | 1 |
| L293D Motor Driver or NPN Transistor | 1 |
| LED Green | 1 |
| LED Yellow | 1 |
| LED Red | 1 |
| 220Ω Resistors | 3 |

## Circuit Connections
- LM35 → A0 (analog)
- Fan PWM → Pin 9
- Green LED → Pin 10 (Cool < 25°C)
- Yellow LED → Pin 11 (Warm 25-30°C)
- Red LED → Pin 12 (Hot > 30°C)

## Temperature Ranges
- **< 25°C:** Fan OFF, Green LED
- **25-40°C:** Fan speed increases proportionally
- **> 40°C:** Fan at 100%, Red LED

## How It Works
1. LM35 reads temperature (10mV per °C)
2. Arduino calculates fan speed based on temp
3. PWM signal controls fan speed
4. LEDs indicate temperature status
5. Serial Monitor shows real-time data

## Customization
Adjust these constants in code:
- `TEMP_MIN`: Temperature to start fan (default 25°C)
- `TEMP_MAX`: Temperature for 100% speed (default 40°C)
- `TEMP_COOL`, `TEMP_WARM`, `TEMP_HOT`: LED thresholds

## Optional LCD Display
Uncomment LCD code sections to add 16x2 display showing temperature and fan speed.

## License
MIT License
