# Circuit Diagram

This folder contains the circuit design and wiring documentation for the Smart Parking System.

## Main Connections

### Ultrasonic Sensors

| Sensor | TRIG | ECHO |
|---|---:|---:|
| Slot 1 | GPIO 5 | GPIO 17 |
| Slot 2 | GPIO 16 | GPIO 4 |
| Slot 3 | GPIO 27 | GPIO 26 |
| Slot 4 | GPIO 25 | GPIO 33 |

### LEDs

| Slot | Green LED | Red LED |
|---|---:|---:|
| Slot 1 | GPIO 12 | GPIO 2 |
| Slot 2 | GPIO 14 | GPIO 13 |
| Slot 3 | GPIO 32 | GPIO 23 |
| Slot 4 | GPIO 15 | GPIO 18 |

### Buzzer

Buzzer signal → GPIO 19

Each LED uses a 220Ω current-limiting resistor.

## Sensor Logic

Distance < 35 cm → OCCUPIED

Distance >= 35 cm → FREE