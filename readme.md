# Traffic Signal Management System

An Arduino-based traffic signal management simulation designed to control a two-road intersection with vehicle detection simulation, pedestrian requests, emergency handling, and database event logging.

## Overview

The Traffic Signal Management System simulates traffic control for two intersecting roads:

- North-South (NS)
- East-West (EW)

The system uses an Arduino Uno to control traffic lights and a 16×2 LCD to display signal states and countdown timers.

Python handles serial communication between the Arduino simulation and a MySQL database, where traffic events and system alerts are stored.

## Features

- Two-road traffic signal control
- Automatic signal state transitions
- Simulated vehicle detection
- Extended green time based on vehicle demand
- Pedestrian crossing requests
- Emergency stop functionality
- Camera fault simulation
- Safe mode with both roads set to RED
- Manual fault reset
- LCD signal status and countdown
- Python-based serial communication
- MySQL event logging and history management

## Technologies Used

| Technology | Purpose |
|---|---|
| Arduino Uno | Traffic signal controller |
| Arduino C++ | Embedded programming |
| Wokwi | Circuit simulation |
| Python | Serial communication |
| PySerial | Serial interface |
| MySQL | Database management |
| MySQL Connector/Python | Database connectivity |
| LiquidCrystal_I2C | LCD interface |

## Hardware Components

- Arduino Uno
- Six LEDs (red, yellow and green for each road)
- Six push buttons
- 16×2 I2C LCD
- Breadboard
- Jumper wires
- 220Ω resistors

## System Architecture

1. Arduino controls traffic signal states.
2. Push buttons simulate vehicle detection, pedestrian requests and fault inputs.
3. The LCD displays the current signal status.
4. Arduino sends event messages through the serial interface.
5. Python receives and processes supported messages.
6. MySQL stores the recorded events.

## Database

Database name: `traffic_management`

Tables:

- `event_log`
- `vehicle_detections`
- `pedestrian_requests`
- `signal_history`
- `system_alerts`
- `reset_history`

## Simulation and Important Notes

The project uses Wokwi to simulate the Arduino circuit.

Vehicle detection and camera fault inputs are represented using push buttons. Actual camera hardware and computer vision are not currently implemented.

The project is a simulation/prototype and is not intended for direct deployment at a real traffic intersection.

## Future Improvements

- Real camera integration
- Computer vision-based vehicle detection
- Adaptive traffic signal timing
- Emergency vehicle prioritization
- Web-based monitoring dashboard
- Improved event synchronization and fault reporting

## Author

Developed as a personal embedded systems and database integration project.

## License

This project is licensed under the MIT License.
See the LICENSE file for details.