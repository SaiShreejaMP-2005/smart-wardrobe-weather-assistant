# Working Methodology

1. Initialize the ESP32, RFID reader, DHT11 sensor and OLED display.
2. Read clothing identification tags using the MFRC522 RFID module.
3. Identify clothing items using their registered RFID UIDs.
4. Record the last-worn date and time.
5. Measure temperature and humidity using DHT11.
6. Process environmental readings and generate outfit suggestions.
7. Display the information on the OLED screen.

   The recreated implementation uses ESP32 Preferences for persistent clothing records and Wi-Fi NTP synchronization for date and time.
