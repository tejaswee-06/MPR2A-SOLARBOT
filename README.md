
Welcome to SolarPath 🌞🚦

### Smart Solar Monitoring and Adaptive Street Lighting System

SolarPath is an **IoT-based smart infrastructure system** that integrates **solar energy monitoring with an intelligent street lighting system**. The project monitors solar panel performance while dynamically controlling street lights based on **environmental light conditions and vehicle proximity** to optimize energy usage.

The system uses a **dual microcontroller architecture (STM32 + ESP32)** where STM32 handles sensor data acquisition and ESP32 manages cloud connectivity using **MQTT protocol**.

---

# 📌 Project Overview

SolarPath aims to improve **energy efficiency and infrastructure automation** by combining:

* Solar panel performance monitoring
* Intelligent street lighting
* Vehicle-based adaptive brightness
* Cloud-based real-time monitoring

The collected data is transmitted to an **MQTT server**, where it can be visualized on a **web dashboard** for monitoring, analytics, and control.

---

# ⚙️ System Architecture

```
Solar Panel Sensors
      │
      ▼
 STM32 Microcontroller
 (Reads voltage, current, temperature)
      │
      │ UART Communication
      ▼
 ESP32 WiFi Module
 (Publishes data to MQTT server)
      │
      ▼
   MQTT Broker
      │
      ▼
 Web Dashboard
```

Street Light Control System:

```
LDR Sensor → Detects Day/Night

Radar System
(Servo + Ultrasonic Sensor)
        │
Vehicle Detection
        │
Adaptive Brightness Control
        │
Smart Street Lights
```

---

# 🔧 Hardware Components

| Component             | Purpose                                  |
| --------------------- | ---------------------------------------- |
| STM32 Microcontroller | Reads solar panel parameters             |
| ESP32                 | WiFi connectivity and MQTT communication |
| Solar Panel           | Energy generation                        |
| Current Sensor        | Measures solar current                   |
| Voltage Sensor        | Measures solar voltage                   |
| Temperature Sensor    | Monitors panel temperature               |
| LDR Sensor            | Detects day/night conditions             |
| Ultrasonic Sensor     | Detects vehicle proximity                |
| Servo Motor           | Rotates sensor for radar-like scanning   |
| LED Street Light      | Adaptive lighting system                 |

---

# 🚀 Features

### ☀ Solar Panel Monitoring

* Real-time **voltage monitoring**
* Real-time **current monitoring**
* Solar **panel temperature tracking**
* Data transmitted to cloud via **MQTT**

### 🚦 Smart Street Lighting

* Automatic **day/night detection using LDR**
* Lights turn **ON at night and OFF during daytime**

### 🚗 Adaptive Brightness Control

* Vehicle detection using **ultrasonic sensor**
* Radar scanning using **servo motor**
* Lights **increase brightness when vehicles are nearby**
* Lights **dim when vehicles move away**

### ☁ Cloud Connectivity

* ESP32 sends sensor data to **MQTT server**
* Enables remote monitoring and logging

---

# 🌐 Website Dashboard (Planned Features)

The web interface will allow administrators to monitor and control the system remotely.

### 📊 Live Monitoring Dashboard

* Real-time display of:

  * Solar Voltage
  * Solar Current
  * Solar Panel Temperature

### 🚦 Street Light Monitoring

* Current light status (ON/OFF)
* Brightness level
* Day/Night detection logs

### 🚗 Vehicle Detection Visualization

* Event logs for vehicle detection
* Correlation between vehicle presence and brightness changes

### 📈 Historical Data Analysis

* Solar panel performance trends
* Street light activity logs
* Energy efficiency metrics

### 🎛 Control Panel

* Manual override of street lights
* Turn lights ON/OFF remotely
* Adjust brightness manually

### 📱 Responsive UI

* Mobile-friendly dashboard
* Easy navigation for admins and technical users

---

# 📡 Communication Protocol

SolarPath uses **MQTT (Message Queuing Telemetry Transport)** for lightweight and efficient communication between devices and the cloud.

Example topics:

```
solar/voltage
solar/current
solar/temperature
streetlight/status
streetlight/brightness
vehicle/detection
```

---

# 🛠 Software Stack

### Embedded

* C / Embedded C
* STM32 HAL Libraries
* ESP32 Arduino Framework

### IoT Communication

* MQTT Protocol
* WiFi (ESP32)

### Web Dashboard (Future Work)

Possible stack:

* React / Next.js
* Node.js backend
* MQTT WebSockets
* Chart.js / Recharts
* MongoDB / Firebase

---

# 📷 System Workflow

1️⃣ STM32 reads solar panel data
2️⃣ Sensor data sent to ESP32 using UART
3️⃣ ESP32 publishes data to MQTT broker
4️⃣ LDR detects environmental light level
5️⃣ Radar system scans for vehicles
6️⃣ Street lights adjust brightness dynamically
7️⃣ Data is visualized on the web dashboard

---

# 🔮 Future Improvements

* AI-based traffic prediction for better brightness control
* Solar efficiency prediction using ML
* Fault detection for solar panels
* Energy consumption analytics
* Mobile application for monitoring
* Integration with smart city infrastructure

---

# 📂 Project Structure (Example)

```
SolarPath
│
├── stm32_firmware
│   ├── solar_sensor_readings
│   └── uart_transmission
│
├── esp32_mqtt
│   ├── wifi_connection
│   └── mqtt_publisher
│
├── hardware_design
│   ├── circuit_diagrams
│   └── block_diagram
│
├── dashboard (future)
│   ├── frontend
│   └── backend
│
└── README.md
```

---

# 🤝 Contributors

* Tejaswee Rajput
* Rahul Sharma
* Sohana Pilli

---

# 📜 License

This project is licensed under the **MIT License**.

