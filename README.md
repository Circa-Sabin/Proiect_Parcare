# Smart Parking System - Arduino

An automated parking management system prototype designed to monitor occupancy and control access using an Arduino microcontroller.

## ✨ Features
- **Real-time Monitoring:** Tracks available and occupied parking spots.
- **Priority Access:** Dedicated logic for disabled parking spaces.
- **Automated Barriers:** Servo-controlled entry and exit gates based on sensor input.
- **User Interface:** I2C LCD display for live status updates and a 2-stage LED traffic light system.

## 🛠️ Components
- **Microcontroller:** Arduino Uno
- **Sensors:** 4 x IR Sensors (for vehicle detection)
- **Actuators:** 2 x Servo Motors (for barriers)
- **Display:** 16x2 LCD with I2C Module
- **Signaling:** Red/Green LEDs (Traffic light system)

## 💻 Software & Libraries
The code is written in **C++ (Arduino)** and utilizes the following libraries:
- `Servo.h` - For controlling the gate mechanisms.
- `LiquidCrystal_I2C.h` - For the visual interface communication.
- `Wire.h` - For I2C protocol management.
