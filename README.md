# Smart Wardrobe Weather Assistant with Last-Worn Tracking Using ESP32

## Project Overview

The Smart Wardrobe Weather Assistant is an ESP32-based IoT project that simplifies wardrobe management by tracking clothing usage and suggesting outfits based on the surrounding temperature and humidity.

It uses RFID to identify clothing items, a DHT11 sensor to monitor environmental conditions, and an OLED display to show the information.

## Objectives

- Track clothing usage using RFID tags.
- Record the last-worn date and time.
- Monitor temperature and humidity.
- Generate outfit suggestions based on environmental conditions.
- Reduce repeated use of the same clothes.

## Hardware Requirements

- ESP32 Development Board
- MFRC522 RFID Reader
- RFID Cards/Tags
- DHT11 Temperature and Humidity Sensor
- 0.96-inch SSD1306 OLED Display (I2C)
- Jumper Wires
- USB Cable

## Software Requirements

- Arduino IDE
- ESP32 Board Package
- MFRC522 Library
- DHT Sensor Library
- Adafruit GFX Library
- Adafruit SSD1306 Library

## Proposed Circuit Connections

| Module | Module Pin | ESP32 Pin |
|---|---|---|
| MFRC522 | SDA (SS) | GPIO 5 |
| MFRC522 | SCK | GPIO 18 |
| MFRC522 | MOSI | GPIO 23 |
| MFRC522 | MISO | GPIO 19 |
| MFRC522 | RST | GPIO 27 |
| MFRC522 | 3.3V | 3V3 |
| DHT11 | DATA | GPIO 4 |
| DHT11 | VCC | 3V3 |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| OLED | VCC | 3V3 |
| All modules | GND | GND |

> Power the MFRC522 from 3.3V, not 5V.

## Working Principle

1. The RFID reader detects a clothing tag.
2. The ESP32 identifies the item using its RFID UID.
3. The system records the last-worn date and time.
4. The DHT11 measures temperature and humidity.
5. The ESP32 generates a clothing suggestion from these readings.
6. The OLED displays the readings, clothing usage and suggestion.

## Getting Started

1. Install the Arduino IDE and the ESP32 board package.
2. Install the libraries listed above using the Library Manager.
3. Connect the components as shown in the table.
4. Open the project's `.ino` file in the Arduino IDE.
5. Select your ESP32 board and COM port, then click **Upload**.
6. Scan each RFID tag and note its UID, then add the UIDs and clothing names to the code.

## Applications

- Smart wardrobe management
- Smart home automation
- Weather-based clothing recommendations
- Personal clothing usage tracking

## Future Scope

- Mobile application integration
- Cloud-based wardrobe history
- Personalized outfit recommendations
- Automatic clothing detection

## Project Output

### OLED Display Output

![Smart Wardrobe OLED Output](Images/oled-output.webp.jpg)

## Project Status

Prototype built and tested in 2025. The code here is a rebuilt version that compiles successfully; hardware retesting is pending.

## Project Team

- **Sai Shreeja MP** (1SJ23EC142), Team Leader
- Shreya S (1SJ23EC152)
- Rakshita H Kanti (1SJ23EC130)

**Project Guide:** Vishala I L  
**Department:** Electronics and Communication Engineering  
**Institution:** SJC Institute of Technology, Chikkaballapur
