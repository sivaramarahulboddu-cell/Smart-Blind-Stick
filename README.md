
# Smart Blind Stick Using ESP32

## Project Overview
The Smart Blind Stick is an IoT-based assistive device designed to help visually impaired people navigate safely. It uses sensors to detect obstacles and environmental conditions and provides alerts to the user.

## Objectives
- Detect obstacles in front of the user.
- Detect potholes or downward obstacles.
- Identify rain conditions.
- Provide audio and vibration alerts.
- Send emergency notifications through Telegram.
- Share GPS location during emergencies.

## Hardware Components
- ESP32 Development Board
- HC-SR04 Ultrasonic Sensors (2)
- Rain Detection Sensor
- Buzzer
- Vibration Motor
- Emergency Push Button
- GPS Module
- Battery and Connecting Wires

## Software Requirements
- Arduino IDE
- ESP32 Board Package
- UniversalTelegramBot Library
- ArduinoJson Library

## Working Principle
1. Ultrasonic sensors measure distances to detect obstacles.
2. The ESP32 processes sensor readings.
3. The buzzer and vibration motor alert the user.
4. The rain sensor detects water droplets.
5. When the emergency button is pressed, the ESP32 sends a Telegram notification.
6. GPS provides the user's location for emergency assistance.

## Features
- Obstacle Detection
- Pothole Detection
- Rain Detection
- Buzzer Alerts
- Vibration Alerts
- Emergency Button
- GPS Location Tracking
- Telegram Notifications

## Applications
- Assistance for visually impaired people.
- Safer navigation in public places.
- Obstacle detection in daily walking environments.

## Future Improvements
- Rechargeable battery monitoring.
- Voice-based navigation.
- Improved sensor accuracy.
- Mobile application integration.
- AI-based obstacle recognition.

## Project Team
Developed as an IoT-based academic project.

## Note
This project is a prototype. It should not replace a traditional mobility cane or other established mobility aids without proper safety testing.
