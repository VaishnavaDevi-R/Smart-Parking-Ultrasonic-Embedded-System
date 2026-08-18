# 🚗 Smart Parking System using Ultrasonic Sensors

An ESP32-based embedded smart parking system that detects parking slot occupancy using HC-SR04 ultrasonic sensors and provides real-time parking availability through LED indicators, buzzer alerts, Serial Monitor output, and a web dashboard.

---

## 📌 Overview

The **Smart Parking System** is an Embedded Systems project designed to monitor four parking slots automatically.

Each parking slot uses an **HC-SR04 ultrasonic sensor** to measure the distance between the sensor and a vehicle.

The ESP32 processes the distance measurements and determines whether each parking slot is:

* 🟢 FREE
* 🔴 OCCUPIED

The system calculates the number of available parking spaces and activates a buzzer when all slots are occupied.

A simple web dashboard is also included to visualize the parking status.

---

## 🎯 Objectives

* Detect vehicles using ultrasonic sensors
* Monitor four parking slots
* Calculate available parking spaces
* Provide visual FREE/OCCUPIED indication
* Generate a parking-full alert
* Display sensor and parking status
* Demonstrate ESP32 GPIO programming
* Demonstrate Embedded C programming
* Provide a web-based parking dashboard
* Support virtual circuit simulation

---

## ✨ Features

* ESP32-based embedded system
* Four HC-SR04 ultrasonic sensors
* Four parking slots
* Real-time occupancy detection
* Distance-based slot classification
* Green LED for FREE slot
* Red LED for OCCUPIED slot
* Buzzer alert when parking is full
* Serial Monitor output
* Web-based parking dashboard
* Sample sensor data
* Test cases and documentation
* Wokwi simulation circuit

---

## 🏗️ System Architecture

```text
          PARKING SLOTS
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
        +-------+-------+
        |               |
        v               v
   LED Indicators   Slot Counter
                        |
                        v
                 Available Slots
                        |
                        v
                     Buzzer
                        |
                        v
               Parking Status
```

---

## 🔄 Working Principle

The HC-SR04 ultrasonic sensor sends an ultrasonic pulse and measures the time taken for the reflected signal to return.

The distance is calculated using:

```text
Distance = (Echo Time × Speed of Sound) / 2
```

The system uses a **35 cm occupancy threshold**.

```text
Distance < 35 cm
        ↓
    OCCUPIED

Distance >= 35 cm
        ↓
       FREE
```

### Example

```text
10 cm  → OCCUPIED
20 cm  → OCCUPIED
50 cm  → FREE
100 cm → FREE
```

---

## 🧩 Hardware Components

| Component                 | Quantity | Purpose                    |
| ------------------------- | -------: | -------------------------- |
| ESP32 DevKit              |        1 | Main microcontroller       |
| HC-SR04 Ultrasonic Sensor |        4 | Parking slot detection     |
| Green LED                 |        4 | FREE indication            |
| Red LED                   |        4 | OCCUPIED indication        |
| 220Ω Resistor             |        8 | LED current limiting       |
| Buzzer                    |        1 | Parking-full alert         |
| Computer                  |        1 | Development and simulation |

---

## 💻 Software & Tools

* Arduino / Embedded C
* ESP32
* Wokwi
* Visual Studio Code
* HTML
* CSS
* JavaScript
* Git
* GitHub

---

## 🔌 Pin Configuration

### Ultrasonic Sensors

| Parking Slot |    TRIG |    ECHO |
| ------------ | ------: | ------: |
| Slot 1       |  GPIO 5 | GPIO 17 |
| Slot 2       | GPIO 16 |  GPIO 4 |
| Slot 3       | GPIO 27 | GPIO 26 |
| Slot 4       | GPIO 25 | GPIO 33 |

### LEDs

| Parking Slot | Green LED | Red LED |
| ------------ | --------: | ------: |
| Slot 1       |   GPIO 12 |  GPIO 2 |
| Slot 2       |   GPIO 14 | GPIO 13 |
| Slot 3       |   GPIO 32 | GPIO 23 |
| Slot 4       |   GPIO 15 | GPIO 18 |

### Buzzer

```text
Buzzer → GPIO 19
```

---

## 🅿️ Parking Slot Logic

The system monitors four parking slots.

### All Slots Free

```text
S1 = FREE
S2 = FREE
S3 = FREE
S4 = FREE

Available Slots = 4
Buzzer = OFF
```

### Partially Occupied

```text
S1 = OCCUPIED
S2 = FREE
S3 = OCCUPIED
S4 = FREE

Occupied Slots = 2
Available Slots = 2
Buzzer = OFF
```

### Parking Full

```text
S1 = OCCUPIED
S2 = OCCUPIED
S3 = OCCUPIED
S4 = OCCUPIED

Available Slots = 0
Status = PARKING FULL
Buzzer = ON
```

---

## 💡 LED Indication

| Slot Status | Green LED | Red LED |
| ----------- | --------- | ------- |
| FREE        | ON        | OFF     |
| OCCUPIED    | OFF       | ON      |

This provides an immediate visual indication of parking availability.

---

## 🚨 Parking Full Alert

The ESP32 continuously calculates the number of available slots.

```text
IF Available Slots == 0

    Parking Status = PARKING FULL
    Buzzer = ON

ELSE

    Parking Status = SPACE AVAILABLE
    Buzzer = OFF
```

---

## 🌐 Web Dashboard

The project includes a responsive web dashboard for parking monitoring.

The dashboard displays:

* Total parking slots
* Available slots
* Occupied slots
* Occupancy percentage
* Individual slot status
* Sensor distance
* System status
* Parking-full alert

### Dashboard Preview

![Dashboard Overview](screenshots/02-dashboard-overview.png)

![Parking Slots Dashboard](screenshots/03-dashboard-parking-slots.png)

---

## 🔧 Circuit Diagram

The virtual circuit contains:

* ESP32 DevKit
* Four HC-SR04 ultrasonic sensors
* Four green LEDs
* Four red LEDs
* Eight 220Ω resistors
* Buzzer

![Circuit Diagram](screenshots/01-circuit-diagram.png)

---

## 📂 Project Structure

```text
Smart-Parking-Ultrasonic-Embedded-System/
│
├── circuit_diagram/
│   └── README.md
│
├── dashboard/
│   └── index.html
│
├── data/
│   └── sample_sensor_data.csv
│
├── docs/
│   ├── architecture.md
│   └── automation_logic.md
│
├── outputs/
│   └── sample_output.txt
│
├── screenshots/
│   ├── 01-circuit-diagram.png
│   ├── 02-dashboard-overview.png
│   └── 03-dashboard-parking-slots.png
│
├── simulation/
│   └── diagram.json
│
├── src/
│   └── main.ino
│
├── test_cases/
│   └── test_cases.md
│
├── .gitignore
├── LICENSE
└── README.md
```

---

## 🧪 Testing

The system includes test cases for:

| Test                 | Expected Result           |
| -------------------- | ------------------------- |
| All slots free       | Available = 4             |
| One slot occupied    | Available = 3             |
| Two slots occupied   | Available = 2             |
| Three slots occupied | Available = 1             |
| All slots occupied   | Parking Full              |
| Vehicle leaves       | Available count increases |
| Distance > 35 cm     | FREE                      |
| Distance < 35 cm     | OCCUPIED                  |

Detailed test cases are available in:

```text
test_cases/test_cases.md
```

---

## 📊 Sample Output

```text
================================
       SMART PARKING SYSTEM
================================

Slot 1 | Distance: 100.0 cm | Status: FREE
Slot 2 | Distance: 100.0 cm | Status: FREE
Slot 3 | Distance: 100.0 cm | Status: FREE
Slot 4 | Distance: 100.0 cm | Status: FREE

--------------------------------
Available Slots: 4 / 4
STATUS: SPACE AVAILABLE
BUZZER: OFF
================================
```

When all slots are occupied:

```text
================================
       SMART PARKING SYSTEM
================================

Slot 1 | Distance: 10.0 cm | Status: OCCUPIED
Slot 2 | Distance: 15.0 cm | Status: OCCUPIED
Slot 3 | Distance: 20.0 cm | Status: OCCUPIED
Slot 4 | Distance: 12.0 cm | Status: OCCUPIED

--------------------------------
Available Slots: 0 / 4
STATUS: PARKING FULL
BUZZER: ON
================================
```

---

## ▶️ How to Run

### Embedded System

1. Open the project in VS Code or Arduino IDE.
2. Connect/select the ESP32 board.
3. Open `src/main.ino`.
4. Upload the program to the ESP32.
5. Open Serial Monitor.
6. Set baud rate to `115200`.
7. Place objects at different distances from the ultrasonic sensors.
8. Observe the FREE/OCCUPIED status.

### Virtual Simulation

1. Open the project circuit in Wokwi.
2. Load the ESP32 circuit.
3. Add or use the four HC-SR04 sensors.
4. Start the simulation.
5. Change sensor distances.
6. Observe the slot status.
7. Verify the available slot count.
8. Test the parking-full condition.

### Dashboard

Open:

```text
dashboard/index.html
```

in a web browser.

---

## 📈 Sample Sensor Data

Sample sensor readings are available in:

```text
data/sample_sensor_data.csv
```

The data demonstrates:

* Free parking
* Partial occupancy
* Multiple occupied slots
* Parking-full condition
* Vehicle departure

---

## 📚 Embedded Systems Concepts

This project demonstrates:

* Microcontroller programming
* GPIO
* Digital input/output
* Ultrasonic sensor interfacing
* Trigger and Echo signals
* Pulse measurement
* Distance calculation
* Threshold-based decision making
* State detection
* LED control
* Buzzer control
* Serial communication
* Real-time monitoring

---

## 🌍 Applications

Smart parking systems can be applied in:

* Shopping malls
* Hospitals
* Universities
* Corporate offices
* Airports
* Railway stations
* Residential communities
* Smart cities
* Commercial parking facilities

---

## 💼 Industry Relevance

Smart parking systems combine sensing, embedded processing, automation, and user-facing monitoring.

The core architecture demonstrated in this project can be extended into larger parking-management solutions involving IoT connectivity, cloud monitoring, automated barriers, and intelligent vehicle identification.

---

## 🚀 Future Improvements

* ESP32 Wi-Fi integration
* Real-time cloud dashboard
* MQTT communication
* Servo-based automatic parking barrier
* RFID vehicle identification
* Mobile application
* Online parking reservation
* Number plate recognition
* Automated parking guidance
* Cloud-based analytics
* Parking payment integration

---

## 🎓 Learning Outcomes

Through this project, the following skills were developed:

* ESP32 programming
* Embedded C programming
* Sensor interfacing
* Ultrasonic distance measurement
* GPIO control
* Real-time decision making
* Hardware simulation
* Web dashboard development
* Test-case design
* Git and GitHub project management
* Embedded-system documentation

---

## ⚠️ Limitations

* The current prototype monitors four parking slots.
* The occupancy threshold requires calibration based on sensor placement.
* Ultrasonic readings can be affected by reflections and environmental conditions.
* The dashboard is currently a demonstration interface rather than a cloud-connected live system.
* The current implementation does not include payment, RFID, or license-plate recognition.

---

## 🔮 Future Scope

The project can be expanded into a complete IoT-based parking platform by adding:

```text
ESP32
  ↓
Wi-Fi
  ↓
Cloud / MQTT
  ↓
Real-Time Database
  ↓
Web / Mobile Application
```

Additional features could include automated entry barriers, vehicle identification, reservations, notifications, analytics, and smart parking guidance.

---

## 📜 License

This project is licensed under the **MIT License**.

See the [LICENSE](LICENSE) file for details.

---

## 👩‍💻 Author

**Vaishnava Devi R**

B.Sc. Digital & Cyber Forensic Science

GitHub: [VaishnavaDevi-R](https://github.com/VaishnavaDevi-R)

---

## ⭐ Project Status

**Completed — Embedded prototype, virtual circuit design, testing documentation, and web dashboard.**
