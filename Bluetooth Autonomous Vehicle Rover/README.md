# 🚗 Bluetooth Autonomous Vehicle Rover (BAVR)

An Arduino Uno-based robotic vehicle that combines Bluetooth communication with autonomous navigation and ultrasonic obstacle avoidance.

## 📌 Project Overview

The **Bluetooth Autonomous Vehicle Rover (BAVR)** is a robotics project designed to demonstrate wireless manual control and autonomous obstacle avoidance.

The robot can receive movement commands through an HC-05 Bluetooth module. In autonomous mode, it uses an HC-SR04 ultrasonic sensor mounted on an SG90 servo motor to detect obstacles and scan the surrounding area.

Based on the measured distances, the robot selects a clearer direction and adjusts its movement.

## ✨ Features

- Bluetooth-based wireless manual control.
- Autonomous navigation.
- Ultrasonic obstacle detection.
- Automatic obstacle avoidance.
- Servo-based left and right scanning.
- Four-wheel drive mechanism.
- Manual and autonomous operating modes.

## 🔧 Hardware Components

| Component | Purpose |
|---|---|
| Arduino Uno | Main microcontroller |
| L293D Motor Driver Shield | DC motor control |
| HC-05 Bluetooth Module | Wireless communication |
| HC-SR04 Ultrasonic Sensor | Distance measurement |
| SG90 Servo Motor | Sensor scanning |
| TT DC Gear Motors (4) | Vehicle movement |
| Li-ion Batteries (2) | Power supply |
| Robot Chassis and Wheels | Mechanical structure |

## 💻 Software and Technologies

- Arduino IDE
- Embedded C/C++
- Bluetooth Serial Communication
- Ultrasonic Distance Measurement
- Obstacle Avoidance Algorithm

### Arduino Libraries

- `AFMotor.h`
- `Servo.h`
- `SoftwareSerial.h`

## 🏗️ System Architecture

The Arduino Uno acts as the central controller and manages the motor driver, Bluetooth module, ultrasonic sensor, and servo motor.

The system has two operating modes:

**1. Manual Mode**

The HC-05 Bluetooth module receives commands from a Bluetooth-enabled device.

| Command | Action |
|---|---|
| F | Forward |
| B | Backward |
| L | Left |
| R | Right |
| S | Stop |
| A | Autonomous Mode |
| M | Manual Mode |

**2. Autonomous Mode**

1. The ultrasonic sensor measures the front distance.
2. If the distance is greater than 20 cm, the robot moves forward.
3. If an obstacle is detected within 20 cm, the robot stops.
4. The servo motor rotates the ultrasonic sensor left and right.
5. The Arduino compares the measured distances.
6. The robot turns towards the direction with more available space.

## 📂 Project Structure

```text
BAVR/
│
├── Code/
│   └── BAVR.ino
│
├── documentation/
│   ├── System_Architecture.md
│   ├── Hardware_Connections.md
│   ├── Bluetooth_Communication.md
│   ├── Obstacle_Avoidance.md
│   └── Working_Explanation.md
│
├── Media/
│   ├── Images/
│   └── Videos/
│
└── README.md
```

## 📊 Obstacle Detection

The project uses an ultrasonic distance threshold of **20 cm** for obstacle detection, as described in the project report.

The servo-mounted sensor scans both sides to help the robot select a direction.

## 📷 Project Media

Project photographs and demonstration videos will be added to the `Media/` directory.

## 📖 Documentation

Detailed explanations of the system architecture, hardware connections, Bluetooth communication, and obstacle avoidance will be maintained in the `documentation/` directory.

## ⚠️ Development Note

The Arduino source code in this repository is a reconstructed implementation based on the original project report and available hardware information. It is not the recovered original source code and has not been independently hardware-tested.

Some implementation details, including HC-05 pin connections and servo scan angles, are proposed and may require adjustment.

## 🎯 Project Objective

To demonstrate the integration of embedded systems, Bluetooth communication, motor control, and autonomous obstacle avoidance in a small robotic vehicle.

---

**Project:** Bluetooth Autonomous Vehicle Rover (BAVR)  
**Controller:** Arduino Uno  
**Development Environment:** Arduino IDE  
**Domain:** Embedded Systems | Robotics | Wireless Communication

**Developed by:** Palak Thakkar