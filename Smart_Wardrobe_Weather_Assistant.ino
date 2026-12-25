/*
  Project: Smart Wardrobe Weather Assistant with Last-Worn Tracking
  Board: ESP32 Dev Module
  Components: MFRC522 RFID, DHT11, 0.96" SSD1306 I2C OLED

  Libraries to install (Arduino IDE -> Library Manager):
    - MFRC522 by GithubCommunity
    - DHT sensor library by Adafruit
    - Adafruit Unified Sensor
    - Adafruit GFX Library
    - Adafruit SSD1306

  Built-in ESP32 libraries:
    - WiFi.h, SPI.h, Wire.h, Preferences.h, time.h

  IMPORTANT:
    1. Enter your Wi-Fi name and password below.
    2. Scan each RFID card once. Open Serial Monitor at 115200 baud
       and note its UID. Replace the sample UIDs in getClothingName().
    3. Pin assignments are proposed defaults; confirm them before wiring.
*/

#include <WiFi.h>
#include <SPI.h>
#include <Wire.h>
#include <time.h>
#include <Preferences.h>
#include <MFRC522.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- USER SETTINGS ----------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// India Standard Time (UTC +5:30)
const long GMT_OFFSET_SEC = 19800;
const int DAYLIGHT_OFFSET_SEC = 0;

// ---------- PIN CONFIGURATION ----------
#define DHT_PIN       4
#define DHT_TYPE      DHT11

#define RFID_SS_PIN   5
#define RFID_RST_PIN  27
// ESP32 VSPI defaults: SCK=18, MISO=19, MOSI=23

#define OLED_SDA      21
#define OLED_SCL      22
#define OLED_ADDRESS  0x3C

// ---------- DISPLAY / SENSOR OBJECTS ----------
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
DHT dht(DHT_PIN, DHT_TYPE);
Preferences wardrobeData;

bool oledReady = false;
bool wifiConnected = false;

float temperatureC = NAN;
float humidity = NAN;

unsigned long lastSensorRead = 0;
unsigned long lastDisplayUpdate = 0;
const unsigned long SENSOR_INTERVAL_MS = 2500;
const unsigned long DISPLAY_INTERVAL_MS = 1000;

String lastWornName = "No item scanned";
String lastWornDate = "Not available";
String lastWornUID = "";

// Convert RFID UID bytes to uppercase hexadecimal text.
String readCardUID() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

// Replace these sample UIDs with the UIDs printed in Serial Monitor.
// Example UID format: "A1B2C3D4"
String getClothingName(String uid) {
  if (uid == "A1B2C3D4") return "Blue Shirt";
  if (uid == "11223344") return "Black T-Shirt";
  if (uid == "55667788") return "Jeans";
  if (uid == "DEADBEEF") return "Jacket";

  // Unknown cards are still recorded using their UID.
  return "Unassigned item";
}

String makeStorageKey(String uid) {
  // Preferences keys are short; UID is at most 20 hex characters.
  return "u" + uid.substring(0, min((int)uid.length(), 14));
}

String currentDateTime() {
  struct tm timeInfo;
  if (!getLocalTime(&timeInfo, 1000)) {
    return "Time unavailable";
  }

  char buffer[24];
  strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M", &timeInfo);
  return String(buffer);
}

void connectWiFiAndTime() {
  if (String(WIFI_SSID) == "YOUR_WIFI_NAME") {
    Serial.println("Set Wi-Fi credentials in the sketch to enable date/time.");
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi");
  unsigned long startAttempt = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 15000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println("\nWi-Fi connected.");
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC,
               "pool.ntp.org", "time.google.com");

    struct tm timeInfo;
    if (getLocalTime(&timeInfo, 10000)) {
      Serial.println("Internet time synchronized.");
    } else {
      Serial.println("Could not synchronize time.");
    }
  } else {
    Serial.println("\nWi-Fi connection failed. RFID logging still works, but date/time may be unavailable.");
  }
}

void readSensor() {
  float newHumidity = dht.readHumidity();
  float newTemperature = dht.readTemperature();

  if (!isnan(newHumidity) && !isnan(newTemperature)) {
    humidity = newHumidity;
    temperatureC = newTemperature;
  } else {
    Serial.println("DHT11 read failed. Check sensor wiring.");
  }
}

String outfitSuggestion() {
  if (isnan(temperatureC) || isnan(humidity)) {
    return "Check DHT11";
  }

  if (temperatureC >= 30.0) {
    return "Light cotton wear";
  } else if (temperatureC >= 24.0) {
    return "Light casual wear";
  } else if (temperatureC >= 18.0) {
    return "Full sleeves";
  } else {
    return "Wear a jacket";
  }
}

void loadLastWorn(String uid, String clothingName) {
  String key = makeStorageKey(uid);
  String savedDate = wardrobeData.getString(key.c_str(), "Not recorded");

  lastWornUID = uid;
  lastWornName = clothingName;
  lastWornDate = savedDate;
}

void recordClothingUse(String uid, String clothingName) {
  String timestamp = currentDateTime();
  String key = makeStorageKey(uid);

  wardrobeData.putString(key.c_str(), timestamp.c_str());

  lastWornUID = uid;
  lastWornName = clothingName;
  lastWornDate = timestamp;

  Serial.println("\nClothing item detected");
  Serial.println("RFID UID: " + uid);
  Serial.println("Clothing: " + clothingName);
  Serial.println("Last worn: " + timestamp);
}

void checkRFID() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  String uid = readCardUID();
  String clothingName = getClothingName(uid);

  Serial.println("\nCard detected. UID: " + uid);
  if (clothingName == "Unassigned item") {
    Serial.println("Add this UID to getClothingName() to assign a clothing name.");
  }

  recordClothingUse(uid, clothingName);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

void showOnOLED() {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.println("SMART WARDROBE");
  display.println("---------------------");

  display.print("Temp: ");
  if (isnan(temperatureC)) display.println("-- C");
  else {
    display.print(temperatureC, 1);
    display.println(" C");
  }

  display.print("Humidity: ");
  if (isnan(humidity)) display.println("-- %");
  else {
    display.print(humidity, 0);
    display.println(" %");
  }

  display.println("---------------------");
  display.print("Last worn: ");
  display.println(lastWornName);

  display.print("Date: ");
  display.println(lastWornDate);

  display.println("---------------------");
  display.print("Suggestion: ");
  display.println(outfitSuggestion());

  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("\nSmart Wardrobe Weather Assistant");
  Serial.println("Starting system...");

  Wire.begin(OLED_SDA, OLED_SCL);
  oledReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);

  if (oledReady) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Smart Wardrobe");
    display.println("Starting...");
    display.display();
  } else {
    Serial.println("OLED not detected. Check I2C address and wiring.");
  }

  dht.begin();

  SPI.begin(18, 19, 23, RFID_SS_PIN);
  rfid.PCD_Init();
  Serial.println("RFID reader initialized.");

  wardrobeData.begin("wardrobe", false);

  connectWiFiAndTime();
  readSensor();
  showOnOLED();

  Serial.println("\nReady. Scan an RFID clothing tag.");
  Serial.println("Use Serial Monitor at 115200 baud to read card UIDs.");
}

void loop() {
  checkRFID();

  unsigned long now = millis();

  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;
    readSensor();
  }

  if (now - lastDisplayUpdate >= DISPLAY_INTERVAL_MS) {
    lastDisplayUpdate = now;
    showOnOLED();
  }

  // Reconnect if Wi-Fi drops, so time synchronization can be retried.
  if (!wifiConnected && String(WIFI_SSID) != "YOUR_WIFI_NAME" &&
      WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC,
               "pool.ntp.org", "time.google.com");
  }

  delay(10);
}
