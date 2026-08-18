# Smart Parking Automation Logic

## 1. Overview

The Smart Parking System uses ultrasonic sensors to automatically determine whether parking slots are FREE or OCCUPIED.

The ESP32 processes the sensor readings and updates the parking status in real time.

---

## 2. Sensor Reading

Each HC-SR04 sensor sends an ultrasonic pulse and measures the time taken for the reflected signal to return.

The distance is calculated using:

```text
Distance = (Echo Time × Speed of Sound) / 2
````

The division by two is required because the ultrasonic signal travels from the sensor to the vehicle and back.

---

## 3. Slot Detection Logic

The system uses a threshold distance of 35 cm.

```text
IF Distance < 35 cm
    Slot = OCCUPIED
ELSE
    Slot = FREE
```

### Example

```text
Distance = 10 cm
Result = OCCUPIED

Distance = 20 cm
Result = OCCUPIED

Distance = 50 cm
Result = FREE

Distance = 100 cm
Result = FREE
```

---

## 4. Available Slot Calculation

The system monitors four parking slots.

```text
Available Slots = Total Slots - Occupied Slots
```

Since the system has four slots:

```text
Available Slots = 4 - Occupied Slots
```

### Example

```text
S1 = OCCUPIED
S2 = FREE
S3 = OCCUPIED
S4 = FREE

Occupied Slots = 2
Available Slots = 2
```

---

## 5. LED Control

Each parking slot has two indicators.

| Slot Status | Green LED | Red LED |
| ----------- | --------- | ------- |
| FREE        | ON        | OFF     |
| OCCUPIED    | OFF       | ON      |

This allows users to identify available parking spaces visually.

---

## 6. Parking Full Logic

The ESP32 continuously checks the number of available slots.

```text
IF Available Slots == 0
    Parking Status = PARKING FULL
    Buzzer = ON
ELSE
    Parking Status = SPACE AVAILABLE
    Buzzer = OFF
```

When a vehicle leaves and at least one slot becomes available, the buzzer is turned OFF.

---

## 7. Complete Automation Flow

```text
START
  |
  v
Initialize ESP32
  |
  v
Read Ultrasonic Sensors
  |
  v
Calculate Distance
  |
  v
Compare With 35 cm Threshold
  |
  +----------------------+
  |                      |
Distance < 35 cm     Distance >= 35 cm
  |                      |
  v                      v
OCCUPIED                 FREE
  |                      |
  +----------+-----------+
             |
             v
       Update LEDs
             |
             v
     Count Available Slots
             |
             v
       Is Available = 0?
          /        \
        YES         NO
         |           |
         v           v
     Buzzer ON    Buzzer OFF
         |           |
         +-----+-----+
               |
               v
        Display Status
               |
               v
          Repeat Loop
```

---

## 8. Example Parking Conditions

### Condition 1 - Empty Parking

```text
S1 = FREE
S2 = FREE
S3 = FREE
S4 = FREE

Available = 4
Buzzer = OFF
```

### Condition 2 - Partially Occupied

```text
S1 = OCCUPIED
S2 = FREE
S3 = OCCUPIED
S4 = FREE

Available = 2
Buzzer = OFF
```

### Condition 3 - Parking Full

```text
S1 = OCCUPIED
S2 = OCCUPIED
S3 = OCCUPIED
S4 = OCCUPIED

Available = 0
Buzzer = ON
Status = PARKING FULL
```

---

## 9. System Update Cycle

The ESP32 continuously performs the following operations:

1. Trigger ultrasonic sensor.
2. Measure echo duration.
3. Calculate distance.
4. Determine slot status.
5. Update LED indicators.
6. Count available slots.
7. Check parking-full condition.
8. Activate or deactivate buzzer.
9. Display current status.
10. Repeat the process.

---

## 10. Future Automation Improvements

The system can be extended with:

* Automatic servo barrier control
* RFID-based vehicle identification
* ESP32 Wi-Fi connectivity
* Cloud parking monitoring
* Mobile application
* Online slot reservation
* Number plate recognition
* Parking payment integration
* IoT-based analytics