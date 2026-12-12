# Bluetooth Communication

## Purpose

The project report lists an HC-05 Bluetooth module as part of BAVR. The module provides a serial communication link between a Bluetooth-enabled device and the Arduino-based vehicle.

## Commands used in the reconstructed sketch

| Character | Meaning |
|---|---|
| `F` | Move forward |
| `B` | Move backward |
| `L` | Turn left |
| `R` | Turn right |
| `S` | Stop |
| `A` | Select autonomous mode |
| `M` | Select manual mode |

The project report explicitly describes `F`, `B`, `L`, and `R` as movement commands received through serial input. The HC-05 is included in the report's hardware list. Using these commands over an HC-05 Bluetooth serial link is the communication approach selected for this reconstructed implementation.

## Reconstructed sketch configuration

The current `BAVR.ino` sketch uses Arduino `SoftwareSerial` with proposed pins:

- Arduino pin 2: receive from HC-05 TXD
- Arduino pin 3: transmit to HC-05 RXD
- Baud rate: 9600

The report does not confirm these pin assignments or the Bluetooth application's design.

## Communication flow

1. Pair a compatible Bluetooth device with the HC-05.
2. The device sends a single-character command.
3. The HC-05 forwards the character to the Arduino over serial.
4. The Arduino interprets the command.
5. The Arduino controls the motor driver or changes the operating mode.

## Limitations

The original mobile application name, pairing configuration, exact HC-05 wiring, and original Bluetooth command protocol are not documented in the supplied report. The command mapping and pin configuration above describe the reconstructed sketch, not recovered original source code.
