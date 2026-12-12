# System Architecture

## Project
**Bluetooth Autonomous Vehicle Rover (BAVR)**

BAVR is an Arduino Uno-based robotic vehicle described in the project report. Its functions combine Bluetooth-based manual control with autonomous obstacle detection and avoidance.

## Main Components

| Component | Role |
|---|---|
| Arduino Uno | Central controller |
| L293D motor driver shield | Drives the four DC gear motors |
| HC-05 Bluetooth module | Wireless serial communication |
| HC-SR04 ultrasonic sensor | Measures distance to obstacles |
| SG90 servo motor | Rotates the ultrasonic sensor for left/right scanning |
| Four TT DC gear motors | Drive the vehicle |
| Li-ion batteries | Power source |

## Functional Blocks

1. **Command input:** The HC-05 receives movement commands from a paired Bluetooth device.
2. **Controller:** The Arduino Uno interprets commands and reads distance measurements.
3. **Motor control:** The L293D motor driver shield controls the four DC motors.
4. **Obstacle sensing:** The HC-SR04 measures the distance in front of the vehicle.
5. **Scanning:** The SG90 servo changes the sensor direction so the controller can compare left and right distances.

## Operating Modes

### Manual mode
The controller receives movement characters and commands the motor driver.

### Autonomous mode
The controller checks the front distance. The project report describes a 20 cm threshold. When an obstacle is detected within this threshold, the vehicle stops, scans left and right, and chooses the side with more available space.

## Information Status

The component list and core behavior above are based on the project report. Exact HC-05 wiring and some implementation details are not specified in the report. Any additional pin assignments in the reconstructed sketch are proposals, not verified original connections.
