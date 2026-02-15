# Maze Solver Robot

## Overview
An autonomous robot that navigates through mazes using three ultrasonic sensors and a right-hand wall-following algorithm.

## Features
- 3 HC-SR04 ultrasonic sensors for obstacle detection
- Right-hand rule maze solving algorithm
- L298N motor driver for precise motor control
- Real-time distance monitoring via Serial

## Components Required
| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Uno | 1 | Main controller |
| HC-SR04 Ultrasonic Sensor | 3 | Distance measurement (Front, Left, Right) |
| L298N Motor Driver | 1 | Motor control |
| DC Motors (with wheels) | 2 | Movement |
| 9V Battery | 1 | Power supply |
| Robot Chassis | 1 | Structure |
| Jumper Wires | - | Connections |

## Circuit Connections

### Ultrasonic Sensors
**Front Sensor:**
- VCC → 5V
- GND → GND
- Trig → Pin 7
- Echo → Pin 6

**Left Sensor:**
- VCC → 5V
- GND → GND
- Trig → Pin 5
- Echo → Pin 4

**Right Sensor:**
- VCC → 5V
- GND → GND
- Trig → Pin 3
- Echo → Pin 2

### L298N Motor Driver
- IN1 → Pin 8
- IN2 → Pin 9
- IN3 → Pin 10
- IN4 → Pin 11
- ENA → Pin 5 (PWM)
- ENB → Pin 6 (PWM)
- 12V → 9V Battery +
- GND → Battery - and Arduino GND
- OUT1, OUT2 → Left Motor
- OUT3, OUT4 → Right Motor

## How It Works
1. Robot reads distances from all three sensors
2. Uses right-hand rule algorithm:
   - If right side is open → Turn right
   - Else if front is clear → Move forward
   - Else if left is open → Turn left
   - Else (dead end) → Turn around
3. Continuously adjusts path until maze exit is found

## Setup Instructions
1. Assemble the robot chassis with motors and wheels
2. Mount Arduino and motor driver on chassis
3. Position ultrasonic sensors: front, left (90°), right (90°)
4. Connect all components as per circuit diagram
5. Upload the code to Arduino
6. Power on and place robot at maze entrance

## Tuning Parameters
Adjust these values in code for your maze:
- `WALL_DISTANCE`: Minimum distance to maintain from walls (default: 15cm)
- `SAFE_DISTANCE`: Distance considered safe to move forward (default: 20cm)
- `MOTOR_SPEED`: Forward movement speed (default: 150)
- `TURN_SPEED`: Turning speed (default: 120)

## Serial Monitor
Open Serial Monitor (9600 baud) to see real-time sensor readings:
```
Front: 25.4 | Left: 12.3 | Right: 18.7
```

## License
MIT License
