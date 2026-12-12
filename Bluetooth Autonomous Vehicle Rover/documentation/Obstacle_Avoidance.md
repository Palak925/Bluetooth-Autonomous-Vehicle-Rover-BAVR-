# Obstacle Avoidance

## Sensor and mechanism

BAVR uses an HC-SR04 ultrasonic sensor to measure the distance to objects. An SG90 servo motor rotates the sensor so that it can inspect directions to the left and right.

The project report describes the ultrasonic sensor mounted at the front of the vehicle and connected to Arduino pins A5 (Trigger) and A4 (Echo). It describes the servo signal on pin 10.

## Decision process described in the report

1. Measure the distance in front of the vehicle.
2. If the front distance is greater than 20 cm, continue moving forward.
3. If the distance is 20 cm or less, stop the motors.
4. Rotate the servo and measure the left-side distance.
5. Rotate the servo and measure the right-side distance.
6. Compare the two measurements.
7. Turn toward the side with more available space.
8. If both sides are unsuitable or similar, reverse and evaluate again.

## Threshold

The project report specifies a 20 cm obstacle-detection threshold.

## Reconstructed implementation details

The current `BAVR.ino` uses proposed servo scan angles of 150 degrees (left), 30 degrees (right), and 90 degrees (centre). These angles and the movement delays are implementation choices; the report does not specify exact scan angles or timing.

## Limitations

The described algorithm is a simple reactive obstacle-avoidance method. It does not establish a mapped route or guarantee collision-free navigation in every environment. Sensor readings can be affected by object shape, surface, angle, and measurement conditions.
