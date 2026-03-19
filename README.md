# TrackGuard

**An ESP32-CAM Based Intelligent Robot Car with Line Tracking and Obstacle Avoidance**

> ITC106 L — Application Development & Emerging Technologies  
> Divine Word College of Calapan | School of Information and Technology  
> Academic Year 2025–2026

---

## Overview

TrackGuard is an autonomous robot car system built around the **ESP32-CAM** microcontroller module. It is designed to:

- Follow a predefined line path on the ground using infrared sensors
- Detect and avoid obstacles in real time using an ultrasonic sensor
- Stream live video over a local Wi-Fi network for remote monitoring
- Support manual override through an infrared remote control

---

## Objectives

- Autonomously follow a line using three infrared line tracking sensors
- Perform real-time obstacle detection and avoidance via an ultrasonic sensor (HC-SR04)
- Stream live video using the ESP32-CAM's OV2640 camera module over Wi-Fi
- Support both autonomous and manual operation modes via IR remote control
- Demonstrate seamless hardware-software integration across sensors, actuators, and communication modules

---

## Hardware Components

| Component | Type | Description |
|-----------|------|-------------|
| ESP32-CAM | Microcontroller + Camera | Main controller with built-in Wi-Fi and OV2640 camera for live video streaming |
| Arduino R3-compatible Board | Microcontroller Board | Base development board for motor and sensor interfacing |
| HC-SR04 Ultrasonic Sensor | Distance Sensor | Measures distance to obstacles ahead for collision avoidance |
| Line Tracking Modules (×3) | Infrared Sensor | Detects contrasting lines on the ground for line-following behavior |
| SG90 Servo Motor | Actuator | Rotates the ultrasonic sensor to extend its detection range |
| DC Motors (×4) | Actuator | Drives the four wheels for movement in all directions |
| Expanding Board | I/O Module | Extends GPIO pins for multiple sensor and motor connections |
| IR Remote Receiver | Input Module | Receives commands from an IR remote for manual operation |
| Battery Holder | Power Module | Supplies DC power to motors and electronic components |

---

## System Features

### Autonomous Line Tracking
Three infrared sensors read the ground surface and determine the robot's position relative to the line:

| Sensor State | Robot Action |
|--------------|--------------|
| All three detect line | Move forward |
| Only left sensor detects line | Turn left |
| Only right sensor detects line | Turn right |
| No sensor detects line | Slow down / stop |

### Obstacle Avoidance
The ultrasonic sensor continuously measures distance to objects ahead:

- If distance < **20 cm** → robot halts
- Servo rotates sensor left and right to scan for a clear path
- Robot steers toward the direction with greater measured distance
- Once obstacle is cleared → resumes line tracking

### Manual Control Mode
- IR receiver listens for remote control signals
- Received commands override autonomous logic
- Supports: **Forward**, **Backward**, **Left**, **Right**, **Stop**
- Autonomous mode resumes after a defined timeout with no IR input

### Live Camera Streaming
- ESP32-CAM connects to local Wi-Fi on startup
- Camera stream runs on a separate thread independent of the main control loop
- Access the live feed via web browser at the device's assigned local IP address

---

## Application Flow

```
START
  │
  ├─ Initialize ESP32-CAM, Wi-Fi, Camera Stream
  ├─ Initialize Sensors and Motor Drivers
  │
  └─ MAIN LOOP
        │
        ├─ [IR Signal Received?]
        │       YES → Execute Manual Control Command
        │       NO  → Continue Autonomous Mode
        │
        ├─ Read Line Tracking Sensors
        │       → Adjust motor direction to follow line
        │
        └─ Read Ultrasonic Sensor
                → Distance < 20cm?
                      YES → Stop → Scan Left/Right → Steer to clear path
                      NO  → Continue line tracking
```

---

## Hardware–Software Interaction

```
┌─────────────────────────────────────────────────────┐
│                    ESP32-CAM                        │
│  ┌──────────────┐      ┌────────────────────────┐  │
│  │  Main Loop   │      │  Wi-Fi / Camera Server │  │
│  │  (Sensors +  │      │  (Background Task)     │  │
│  │   Motors)    │      └────────────────────────┘  │
│  └──────┬───────┘                │                  │
└─────────│───────────────────────│──────────────────┘
          │                       │
    ┌─────┴──────┐          ┌─────┴──────┐
    │  Sensors   │          │  Web       │
    │ • HC-SR04  │          │  Browser   │
    │ • IR (×3)  │          │  (User)    │
    │ • IR Recv  │          └────────────┘
    └─────┬──────┘
          │
    ┌─────┴──────┐
    │  Actuators │
    │ • DC Motors│
    │ • SG90     │
    └────────────┘
```

---

## Getting Started

### Prerequisites
- Arduino IDE with ESP32 board support installed
- Required libraries:
  - `ESP32 Camera` library
  - `Servo` library
  - `IRremote` library

### Setup
1. Clone this repository:
   ```bash
   git clone https://github.com/alren/trackguard.git
   cd trackguard
   ```
2. Open the project in Arduino IDE.
3. Configure your Wi-Fi credentials in the source file:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
4. Select the correct board: **AI Thinker ESP32-CAM**
5. Upload the sketch to the ESP32-CAM module.
6. Open Serial Monitor to get the assigned IP address.
7. Navigate to the IP address in a web browser to view the live camera stream.

---

## 📁 Project Structure

```
trackguard/
├── src/
│   └── trackguard.ino       # Main Arduino sketch
├── docs/
│   └── TrackGuard_System_Documentation.docx
├── diagrams/
│   ├── application_flow.png
│   └── hardware_software_diagram.png
├── photos/
│   ├── assembled_robot.jpg
│   ├── component_layout.jpg
│   ├── line_tracking.jpg
│   ├── obstacle_avoidance.jpg
│   ├── camera_stream.png
│   └── ir_remote.jpg
└── README.md
```

## Project Team
Angel Delgado
Alren Grampon
Ezekiel Tolentino

**ITC106 L Project Group**  
Divine Word College of Calapan  
School of Information and Technology  
Academic Year 2025–2026

---

## 📄 License

This project was developed for academic purposes under ITC106 L — Application Development and Emerging Technologies.
