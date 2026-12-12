# Hardware Connections

This document records the connections explicitly stated in the BAVR project report and separates them from proposed connections used by the reconstructed sketch.

## Connections stated in the report

| Component | Arduino / Driver connection | Evidence in report |
|---|---|---|
| HC-SR04 TRIG | A5 | Page 24 |
| HC-SR04 ECHO | A4 | Page 24 |
| SG90 servo signal | Digital pin 10 | Pages 24 and 29 |
| Four DC motors | L293D motor driver shield | Pages 12–14 and 25 |

The motor driver shield is used to control the four TT DC motors. The report does not provide a complete pin-by-pin shield-to-Arduino wiring table because the shield plugs into the Arduino.

## Proposed HC-05 connection for the reconstructed sketch

The report lists the HC-05 module but does not specify its Arduino pin connections. The reconstructed sketch proposes:

| HC-05 pin | Arduino connection |
|---|---|
| TXD | Digital pin 2 (SoftwareSerial RX) |
| RXD | Digital pin 3 (SoftwareSerial TX), through a suitable voltage divider |
| VCC | Module supply as specified by its breakout-board documentation |
| GND | Arduino GND |

These are proposed connections, not confirmed original wiring.

## Power and electrical cautions

- Use a suitable motor power supply for the four DC motors; do not power the motors directly from Arduino I/O pins.
- Ensure the Arduino and motor supply grounds are common when required by the shield's power arrangement.
- Check the exact L293D shield revision and its motor supply requirements.
- Check the HC-05 breakout-board voltage requirements. Its RX logic input may require level shifting.
- Confirm servo power requirements and avoid drawing excessive servo current from the Arduino 5 V pin.

## Important

The report contains a general circuit diagram and selected pin details, but not a complete verified wiring schedule. Confirm the actual hardware wiring before using this document as an assembly guide.
