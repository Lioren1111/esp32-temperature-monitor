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
