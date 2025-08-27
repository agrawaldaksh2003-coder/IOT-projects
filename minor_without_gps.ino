#define BLYNK_TEMPLATE_ID "TMPL3HB_2yxBX"
#define BLYNK_TEMPLATE_NAME "Accident Detection"
#define BLYNK_AUTH_TOKEN "sGmj8jlMW9HQ05i-WW9kkwxOaBb5ZMI5"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi credentials
char ssid[] = "Airtel_Daksh Fiber";
char pass[] = "asdfghjkl";

// Impact sensor pin (D7)
const int impactPin = 13;  // GPIO13
int prevSensorState = LOW;

bool notificationSent = false;
unsigned long lastTriggerTime = 0;
const unsigned long cooldown = 60000; // 60 seconds cooldown (Blynk safe limit)

void setup() {
  Serial.begin(115200);
  pinMode(impactPin, INPUT);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("System ready. Waiting for impact...");
}

void loop() {
  Blynk.run();

  int sensorValue = digitalRead(impactPin);

  // Trigger notification only on LOW to HIGH transition
  if (sensorValue == HIGH && prevSensorState == LOW && !notificationSent) {
    Serial.println("Impact Detected!");
    Blynk.logEvent("accident_test", "Impact Detected!");
    Serial.println("Blynk logEvent called");
    notificationSent = true;
    lastTriggerTime = millis();
  }

  // Reset notification flag after cooldown
  if (notificationSent && (millis() - lastTriggerTime >= cooldown)) {
    notificationSent = false;
    Serial.println("Cooldown complete, ready for next impact.");
  }

  // Update previous sensor state
  prevSensorState = sensorValue;
}
