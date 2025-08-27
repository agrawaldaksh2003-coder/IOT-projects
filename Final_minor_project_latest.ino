 #define BLYNK_TEMPLATE_ID "TMPL3HB_2yxBX"
#define BLYNK_TEMPLATE_NAME "Accident Detection"
#define BLYNK_AUTH_TOKEN "sGmj8jlMW9HQ05i-WW9kkwxOaBb5ZMI5"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// WiFi credentials
char ssid[] = "S22";
char pass[] = "22334455";

// GPS (D5 = RX, D6 = TX)
SoftwareSerial gpsSerial(D5, D6);
TinyGPSPlus gps;

// LCD I2C on D2 (SDA), D1 (SCL)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Impact sensor
const int impactPin = 13;

int prevSensorState = LOW;
bool notificationSent = false;
unsigned long lastTriggerTime = 0;
const unsigned long cooldown = 60000; // 60 sec

void setup() {
  Serial.begin(115200);
  pinMode(impactPin, INPUT);

  gpsSerial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Waiting...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  int sensorValue = digitalRead(impactPin);

  if (sensorValue == HIGH && prevSensorState == LOW && !notificationSent) {
    Serial.println("Impact Detected!");

    String message = "Impact Detected!\n";
    String mapsLink = "Location not available";

    if (gps.location.isValid()) {
      float lat = gps.location.lat();
      float lon = gps.location.lng();

      mapsLink = "https://www.google.com/maps?q=" + String(lat, 6) + "," + String(lon, 6);
      message += mapsLink;
    } else {
      message += "Waiting for GPS";
    }

    // Send notification with maps link
    Blynk.logEvent("accident_test", message);

    // LCD Display
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Impact Detected");
    lcd.setCursor(0, 1);
    lcd.print("Map Sent");

    notificationSent = true;
    lastTriggerTime = millis();
  }

  if (notificationSent && millis() - lastTriggerTime > cooldown) {
    notificationSent = false;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("System Ready");
    lcd.setCursor(0, 1);
    lcd.print("Waiting...");
  }

  prevSensorState = sensorValue;
}
