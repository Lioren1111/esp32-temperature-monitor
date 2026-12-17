#include "DHTesp.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LED_PIN 4
#define BUTTON_PIN 18
#define DHT_PIN 19
#define TEMP_LIMIT 30.0

enum State { IDLE, MONITORING, ALARM };
State state = IDLE;

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHTesp dht;

volatile bool tapped = false;
bool ledOn = false;
unsigned long lastToggle = 0;
unsigned long lastTap = 0;
unsigned long lastRead = 0;

void IRAM_ATTR onButton() {
  tapped = true;
}

void showScreen(const char *title, const char *value) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println(title);
  display.setCursor(0, 20);
  display.setTextSize(2);
  display.println(value);
  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButton, FALLING);
  dht.setup(DHT_PIN, DHTesp::DHT22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Screen not found");
  }
  display.setTextColor(SSD1306_WHITE);
  showScreen("IDLE", "Tap = go");
}

void loop() {
  unsigned long now = millis();

  // 1. Button: start or stop
  if (tapped) {
    tapped = false;
    if (now - lastTap >= 200) {
      lastTap = now;
      if (state == IDLE) {
        state = MONITORING;
        lastRead = now - 2000;       // take the first reading right away
      } else {
        state = IDLE;
        ledOn = false;
        digitalWrite(LED_PIN, LOW);
        showScreen("IDLE", "Tap = go");
      }
    }
  }

  // 2. Sensor: every 2 seconds, unless idle
  if (state != IDLE && now - lastRead >= 2000) {
    lastRead = now;
    float tempC = dht.getTemperature();

    if (isnan(tempC)) {
      showScreen("SENSOR ERROR", "--");
    } else {
      if (tempC >= TEMP_LIMIT) {
        state = ALARM;
      } else {
        state = MONITORING;
      }

      char text[16];
      snprintf(text, sizeof(text), "%.1f C", tempC);
      if (state == ALARM) {
        showScreen("ALARM! TOO HOT", text);
      } else {
        showScreen("MONITORING", text);
      }
      Serial.println(text);
    }
  }

  // 3. LED: slow when monitoring, fast in alarm
  unsigned long interval = 500;
  if (state == ALARM) {
    interval = 100;
  }
  if (state != IDLE && now - lastToggle >= interval) {
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn);
    lastToggle = now;
  }
}
