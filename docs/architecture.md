# System Architecture

## Smart Parking System

The system monitors four parking slots using ultrasonic sensors connected to an ESP32.

## Architecture

```text
Parking Slots
      |
      v
HC-SR04 Ultrasonic Sensors
      |
      v
Distance Measurement
      |
      v
ESP32 Microcontroller
      |
      v
Occupancy Detection
      |
      +----------------+
      |                |
      v                v
   LED Status     Slot Counter
                       |
                       v
                Available Slots
                       |
                       v
                    Buzzer
````

## Inputs

* Four HC-SR04 ultrasonic sensors
* Distance measurements from each parking slot

## Processing

The ESP32:

1. Triggers each ultrasonic sensor.
2. Measures the echo time.
3. Calculates the distance.
4. Compares the distance with the threshold.
5. Determines whether the slot is FREE or OCCUPIED.
6. Calculates the number of available slots.

## Outputs

* Green LED = Slot FREE
* Red LED = Slot OCCUPIED
* Buzzer = Parking FULL
* Serial Monitor = Live parking status
* Web Dashboard = Parking information

## Occupancy Threshold

```text
Distance < 35 cm
       |
       v
   OCCUPIED

Distance >= 35 cm
       |
       v
      FREE
```

## Pin Configuration

| Component        | ESP32 GPIO |
| ---------------- | ---------: |
| Slot 1 Trigger   |          5 |
| Slot 1 Echo      |         17 |
| Slot 2 Trigger   |         16 |
| Slot 2 Echo      |          4 |
| Slot 3 Trigger   |         27 |
| Slot 3 Echo      |         26 |
| Slot 4 Trigger   |         25 |
| Slot 4 Echo      |         33 |
| Slot 1 Green LED |         12 |
| Slot 2 Green LED |         14 |
| Slot 3 Green LED |         32 |
| Slot 4 Green LED |         15 |
| Slot 1 Red LED   |          2 |
| Slot 2 Red LED   |         13 |
| Slot 3 Red LED   |         23 |
| Slot 4 Red LED   |         18 |
| Buzzer           |         19 |

````