# Working Explanation

## Introduction

The Bluetooth Autonomous Vehicle Rover (BAVR) combines manual wireless control with autonomous obstacle avoidance. The Arduino Uno acts as the main controller.

## 1. Startup

When powered, the Arduino initializes serial communication, the ultrasonic sensor pins, the servo, and the motor-control objects. The reconstructed sketch begins in autonomous mode.

## 2. Manual operation

In manual mode, the controller receives movement characters through the HC-05 serial link. The reconstructed command mapping is:

- `F`: forward
- `B`: backward
- `L`: left
- `R`: right
- `S`: stop

The Arduino sends the corresponding direction commands to the L293D motor driver shield, which controls the four DC motors.

## 3. Autonomous operation

In autonomous mode, the HC-SR04 measures the distance in front of the rover.

- If the measured distance is greater than 20 cm, the rover moves forward.
- If an obstacle is detected within 20 cm, the rover stops and scans to the left and right using the servo-mounted sensor.
- The Arduino compares the side distances and turns toward the side with more available space.
- If neither side is clear, the reconstructed sketch reverses briefly and stops before checking again.

## 4. Switching modes

In the reconstructed sketch, `A` selects autonomous mode and `M` selects manual mode. The report describes manual serial commands and autonomous operation, but does not specify these two mode-switch characters. They are additions in the reconstructed implementation.

## Source and implementation note

This repository contains a reconstructed Arduino implementation based on the supplied BAVR project report. The original source-code files were not available. The code has not been independently hardware-tested. Pin assignments not explicitly stated in the report, command extensions, scan angles, and timing values are proposed implementation details.
