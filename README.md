# Smart Wardrobe Weather Assistant with Last-Worn Tracking Using ESP32

## Project Overview

The Smart Wardrobe Weather Assistant is an ESP32-based IoT project designed to simplify wardrobe management by tracking clothing usage and providing outfit suggestions based on temperature and humidity.

The system uses RFID technology to identify clothing items, a DHT11 sensor to monitor environmental conditions, and an OLED display to show relevant information.

## Objectives

- Track clothing usage using RFID tags.
- Record the last-worn date and time.
- Monitor temperature and humidity.
- Generate outfit suggestions based on environmental conditions.
- Simplify wardrobe management and reduce repeated clothing usage.

## Hardware Requirements

- ESP32 Development Board
- MFRC522 RFID Reader
- RFID Cards/Tags
- DHT11 Temperature and Humidity Sensor
- 0.96-inch OLED Display (SSD1306)
- Jumper Wires
- USB Cable

## Software Requirements

- Arduino IDE
- ESP32 Board Package
- MFRC522 Library
- DHT Sensor Library
- Adafruit GFX Library
- Adafruit SSD1306 Library

## Working Principle

1. The RFID reader detects clothing tags.
2. ESP32 identifies the clothing item using its RFID UID.
3. The system records the last-worn date and time.
4. DHT11 measures temperature and humidity.
5. ESP32 generates clothing suggestions based on temperature.
6. The OLED displays environmental information, clothing usage and suggestions.

## Applications

- Smart wardrobe management.
- Smart home automation.
- Weather-based clothing recommendations.
- Personal clothing usage tracking.

## Future Scope

- Mobile application integration.
- Cloud-based wardrobe history.
- Personalized outfit recommendations.
- Automatic clothing detection.

## Project Team

- Sai Shreeja MP – 1SJ23EC142
- Shreya S – 1SJ23EC152
- Rakshita H Kanti – 1SJ23EC130

**Project Guide:** Vishala I L

**Department:** Electronics and Communication Engineering  
**Institution:** SJC Institute of Technology, Chikkaballapur

## Project Status

Arduino source code is a recreated implementation based on the original project documentation. Hardware testing of this recreated version is pending.
## Project Output

### OLED Display Output

![Smart Wardrobe OLED Output](Images/oled-output.webp.jpg)
