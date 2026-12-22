/*
 Week 3: Debugging and Performance Optimization
 Smart Indoor Environment Monitoring System Using ESP32
 Pins: DHT22=GPIO4; OLED SDA=21, SCL=22; Green=18; Red=19; Buzzer=23
 Libraries: DHT sensor library by Adafruit, Adafruit Unified Sensor,
            Adafruit GFX Library, Adafruit SSD1306
*/
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define DHT_PIN 4
#define DHT_TYPE DHT22
#define GREEN_LED 18
#define RED_LED 19
#define BUZZER_PIN 23
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

const unsigned long SAMPLE_MS = 2000UL;
const unsigned long DISPLAY_MS = 1000UL;
const float TEMP_LOW = 18.0, TEMP_HIGH = 30.0;
const float HUM_LOW = 30.0, HUM_HIGH = 70.0;
const float HYSTERESIS = 1.0;

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

enum State { NORMAL, WARNING, SENSOR_ERROR };
State state = SENSOR_ERROR;
float tempC = NAN, humidity = NAN;
unsigned long lastSample = 0, lastDisplay = 0;
bool oledReady = false, displayDirty = true;

void setState(State next) {
  if (next != state) {
    state = next;
    displayDirty = true;
    Serial.print(F("STATE CHANGE: "));
    if (state == NORMAL) Serial.println(F("NORMAL"));
    else if (state == WARNING) Serial.println(F("WARNING"));
    else Serial.println(F("SENSOR ERROR"));
  }
}

bool outsideLimits() {
  return tempC < TEMP_LOW || tempC > TEMP_HIGH ||
         humidity < HUM_LOW || humidity > HUM_HIGH;
}

bool safelyInsideLimits() {
  return tempC >= TEMP_LOW + HYSTERESIS &&
         tempC <= TEMP_HIGH - HYSTERESIS &&
         humidity >= HUM_LOW + HYSTERESIS &&
         humidity <= HUM_HIGH - HYSTERESIS;
}

void evaluateState() {
  if (isnan(tempC) || isnan(humidity)) {
    setState(SENSOR_ERROR);
  } else if (state == WARNING) {
    // Hysteresis prevents rapid switching near a boundary.
    if (safelyInsideLimits()) setState(NORMAL);
  } else {
    setState(outsideLimits() ? WARNING : NORMAL);
  }
}

void updateOutputs() {
  digitalWrite(GREEN_LED, state == NORMAL ? HIGH : LOW);
  digitalWrite(RED_LED, state == WARNING ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, state == WARNING ? HIGH : LOW);
}

void readSensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    tempC = NAN;
    humidity = NAN;
    Serial.println(F("ERROR: DHT22 read failed; check sensor and wiring."));
  } else {
    humidity = h;
    tempC = t;
    Serial.print(F("T=")); Serial.print(tempC, 1);
    Serial.print(F(" C, RH=")); Serial.print(humidity, 1);
    Serial.println(F(" %"));
  }
  evaluateState();
  updateOutputs();
  displayDirty = true;
}

void drawDisplay() {
  if (!oledReady) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Indoor Environment"));
  display.setCursor(0, 18);
  if (state == SENSOR_ERROR) {
    display.println(F("Sensor read error"));
    display.println(F("Check DHT22 wiring"));
  } else {
    display.print(F("Temp: ")); display.print(tempC, 1); display.println(F(" C"));
    display.print(F("Humidity: ")); display.print(humidity, 1); display.println(F(" %"));
    display.setCursor(0, 52);
    display.print(F("Status: "));
    display.println(state == NORMAL ? F("NORMAL") : F("WARNING"));
  }
  display.display();
  displayDirty = false;
}

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  updateOutputs();
  Serial.begin(115200);
  dht.begin();
  Wire.begin(21, 22);
  oledReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  if (!oledReady) Serial.println(F("WARNING: OLED unavailable; Serial remains active."));
  lastSample = millis() - SAMPLE_MS; // immediate first sample
  Serial.println(F("ESP32 monitor - Week 3 revised firmware"));
}

void loop() {
  unsigned long now = millis();
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    readSensor();
  }
  if (displayDirty && now - lastDisplay >= DISPLAY_MS) {
    drawDisplay();
    lastDisplay = now;
  }
}
