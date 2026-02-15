# Automatic Pet Feeder

## Overview
Smart pet feeder that automatically dispenses food when your pet approaches, while checking if food is already present in the bowl.

## Features
- IR sensor detects food presence in bowl
- Ultrasonic sensor detects pet proximity
- Servo-controlled food dispenser
- Timed feeding intervals (8 hours default)
- LED indicators

## Components Required
| Component | Quantity |
|-----------|----------|
| Arduino Uno | 1 |
| IR Sensor Module | 1 |
| HC-SR04 Ultrasonic | 1 |
| SG90 Servo Motor | 1 |
| LED | 1 |
| 220Ω Resistor | 1 |
| Food container | 1 |
| Pet bowl | 1 |

## Circuit Connections
- IR Sensor → Pin 2
- Ultrasonic Trig → Pin 7
- Ultrasonic Echo → Pin 6
- Servo → Pin 9
- LED → Pin 13

## How It Works
1. Ultrasonic sensor detects pet within 30cm
2. IR sensor checks if food already present
3. If no food and pet nearby, servo dispenses food
4. 8-hour interval between feedings
5. LED indicates food status

## Setup
1. Mount IR sensor above bowl to detect food
2. Position ultrasonic sensor to detect pet approach
3. Attach servo to food container lid/gate
4. Adjust `PET_DISTANCE` and `FEED_INTERVAL` as needed

## Customization
- Change `FEED_INTERVAL` for different feeding schedules
- Adjust `DISPENSE_ANGLE` for your container design
- Modify `PET_DISTANCE` for detection range

## License
MIT License
