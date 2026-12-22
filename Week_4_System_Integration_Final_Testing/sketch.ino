/*
  Smart Indoor Environment Monitoring System Using ESP32
  Week 4 - Integrated firmware example

  Hardware:
  DHT22 DATA -> GPIO 4
  OLED SDA -> GPIO 21, SCL -> GPIO 22
  Green LED -> GPIO 18 (series resistor)
  Red LED -> GPIO 19 (series resistor)
  Buzzer -> GPIO 23 (use a suitable driver if required)

  Libraries:
  DHT sensor library by Adafruit
  Adafruit GFX Library
  Adafruit SSD1306
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define DHT_PIN 4
#define DHT_TYPE DHT22
#define GREEN_LED 18
#define RED_LED 19
#define BUZZER 23

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

const float TEMP_MIN = 18.0;
const float TEMP_MAX = 30.0;
const float HUM_MIN  = 30.0;
const float HUM_MAX  = 70.0;

// Hysteresis avoids rapid alarm switching near a threshold.
const float TEMP_HYST = 0.5;
const float HUM_HYST  = 2.0;

const unsigned long SAMPLE_INTERVAL_MS = 2000;
const unsigned long DISPLAY_INTERVAL_MS = 1000;

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

unsigned long lastSample = 0;
unsigned long lastDisplay = 0;

float temperatureC = NAN;
float humidityPct = NAN;
bool sensorValid = false;
bool alarmActive = false;
bool oledReady = false;

void setOutputs(bool warning) {
  digitalWrite(GREEN_LED, warning ? LOW : HIGH);
  digitalWrite(RED_LED, warning ? HIGH : LOW);
  digitalWrite(BUZZER, warning ? HIGH : LOW);
}

bool readSensor() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    sensorValid = false;
    return false;
  }

  temperatureC = t;
  humidityPct = h;
  sensorValid = true;
  return true;
}

bool outsideLimitsWithHysteresis(float t, float h, bool previousAlarm) {
  if (!previousAlarm) {
    return (t < TEMP_MIN || t > TEMP_MAX ||
            h < HUM_MIN || h > HUM_MAX);
  }

  // Once warning is active, require values to return inside
  // a slightly narrower recovery boundary before clearing it.
  return (t < (TEMP_MIN + TEMP_HYST) ||
          t > (TEMP_MAX - TEMP_HYST) ||
          h < (HUM_MIN + HUM_HYST) ||
          h > (HUM_MAX - HUM_HYST));
}

void updateAlarmState() {
  if (!sensorValid) {
    alarmActive = false;
    setOutputs(false);
    return;
  }

  alarmActive = outsideLimitsWithHysteresis(
      temperatureC, humidityPct, alarmActive);
  setOutputs(alarmActive);
}

void updateDisplay() {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Indoor Environment");

  if (!sensorValid) {
    display.println("Sensor read error");
    display.println("Check DHT22 wiring");
  } else {
    display.print("Temp: ");
    display.print(temperatureC, 1);
    display.println(" C");
    display.print("Humidity: ");
    display.print(humidityPct, 1);
    display.println(" %");
    display.print("Status: ");
    display.println(alarmActive ? "WARNING" : "NORMAL");
  }

  display.display();
}

void logStatus() {
  Serial.print("Sensor: ");
  Serial.print(sensorValid ? "OK" : "ERROR");

  if (sensorValid) {
    Serial.print(" | Temp=");
    Serial.print(temperatureC, 1);
    Serial.print(" C | Humidity=");
    Serial.print(humidityPct, 1);
    Serial.print(" % | Alarm=");
    Serial.print(alarmActive ? "ON" : "OFF");
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  setOutputs(false);

  dht.begin();
  Wire.begin(21, 22);

  oledReady = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!oledReady) {
    Serial.println("OLED initialization failed; serial logging remains available.");
  }

  Serial.println("Integrated environment monitor started.");
}

void loop() {
  unsigned long now = millis();

  if (now - lastSample >= SAMPLE_INTERVAL_MS) {
    lastSample = now;
    readSensor();
    updateAlarmState();
    logStatus();
  }

  if (now - lastDisplay >= DISPLAY_INTERVAL_MS) {
    lastDisplay = now;
    updateDisplay();
  }
}
