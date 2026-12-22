/*
  Project: Smart Indoor Environment Monitoring System Using ESP32
  Internship: YUVAI INTERN - Week 2 Firmware Development and Implementation
  Author: MONISHA A
  Department: CSE (AI & ML)
  Date: 22-12-2026

  README / QUICK START
  --------------------
  Purpose:
    Read temperature and relative humidity from a DHT22 sensor, show the
    readings and status on an SSD1306 I2C OLED, and control status LEDs and
    a buzzer.

  Default pin map:
    DHT22 DATA  -> GPIO 4
    OLED SDA    -> GPIO 21
    OLED SCL    -> GPIO 22
    Green LED   -> GPIO 18 (through a 220-330 ohm resistor)
    Red LED     -> GPIO 19 (through a 220-330 ohm resistor)
    Buzzer      -> GPIO 23

  Libraries:
    - DHT sensor library by Adafruit
    - Adafruit GFX Library
    - Adafruit SSD1306
    - ESP32 board support package (Arduino IDE)

  Simulation:
    1. Create an ESP32 project in Wokwi.
    2. Add a DHT22, SSD1306 I2C OLED, two LEDs, resistors and a buzzer.
    3. Wire the parts using the pin map above and common GND.
    4. Paste this file into sketch.ino and add the listed libraries.
    5. Start the simulation. Change DHT22 values in the simulator to test
       normal, high-temperature, high-humidity and sensor-error behaviour.

  Firmware design:
    - Uses millis()-based scheduling; there is no delay() in the main loop.
    - Samples the DHT22 every 2,000 ms.
    - Prints timestamped readings and status to Serial at 115200 baud.
    - Handles invalid sensor readings without treating them as normal.
    - Alarm is active when temperature OR humidity is outside the configured
      demonstration limits.

  Thresholds are examples for demonstration, not medical or safety standards.
  Simulation evidence and test outcomes must be recorded only after actually
  running the circuit. Do not mark tests as passed without checking them.
*/

#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ------------------------- Hardware configuration -------------------------

constexpr uint8_t DHT_PIN = 4;
constexpr uint8_t GREEN_LED_PIN = 18;
constexpr uint8_t RED_LED_PIN = 19;
constexpr uint8_t BUZZER_PIN = 23;

constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 64;
constexpr uint8_t OLED_RESET = -1;
constexpr uint8_t OLED_I2C_ADDRESS = 0x3C;

#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);

// --------------------------- Application settings -------------------------

constexpr unsigned long SAMPLE_INTERVAL_MS = 2000UL;

// Example demonstration limits. Change these for the required environment.
constexpr float MIN_TEMPERATURE_C = 18.0F;
constexpr float MAX_TEMPERATURE_C = 30.0F;
constexpr float MIN_HUMIDITY_PERCENT = 30.0F;
constexpr float MAX_HUMIDITY_PERCENT = 70.0F;

enum class EnvironmentState : uint8_t {
  SENSOR_ERROR,
  NORMAL,
  WARNING
};

struct SensorData {
  float temperatureC;
  float humidityPercent;
  bool valid;
};

SensorData latestReading = {NAN, NAN, false};
EnvironmentState currentState = EnvironmentState::SENSOR_ERROR;
unsigned long lastSampleTime = 0;

// ------------------------------ Function list -----------------------------
// initialiseOutputs()   : configures LED and buzzer GPIO pins.
// readEnvironment()    : reads DHT22 and validates sensor values.
// evaluateEnvironment(): decides NORMAL, WARNING or SENSOR_ERROR.
// updateIndicators()   : controls LEDs and buzzer from the current state.
// updateDisplay()      : displays readings and current system state.
// logToSerial()        : prints a readable diagnostic message.
// sampleAndUpdate()    : performs one complete monitoring cycle.

void initialiseOutputs();
SensorData readEnvironment();
EnvironmentState evaluateEnvironment(const SensorData &reading);
void updateIndicators(EnvironmentState state);
void updateDisplay(const SensorData &reading, EnvironmentState state);
void logToSerial(const SensorData &reading, EnvironmentState state);
void sampleAndUpdate();

// ------------------------------- Setup ------------------------------------

void setup() {
  Serial.begin(115200);
  initialiseOutputs();

  dht.begin();
  Wire.begin(21, 22);  // ESP32 I2C: SDA = GPIO 21, SCL = GPIO 22

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS)) {
    Serial.println(F("ERROR: OLED initialisation failed."));
    // Continue sensor and indicator operation even if OLED is unavailable.
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("Indoor Monitor"));
    display.println(F("ESP32 firmware"));
    display.println(F("Starting..."));
    display.display();
  }

  Serial.println();
  Serial.println(F("Smart Indoor Environment Monitor"));
  Serial.println(F("Serial baud rate: 115200"));
  Serial.println(F("Sampling interval: 2000 ms"));

  // Take the first reading immediately after initialisation.
  sampleAndUpdate();
  lastSampleTime = millis();
}

// -------------------------------- Loop ------------------------------------

void loop() {
  const unsigned long now = millis();

  // Unsigned subtraction remains safe across millis() rollover.
  if (now - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = now;
    sampleAndUpdate();
  }

  // Other non-blocking tasks can be added here in future versions.
}

// --------------------------- Function definitions -------------------------

void initialiseOutputs() {
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

SensorData readEnvironment() {
  SensorData result;
  result.temperatureC = dht.readTemperature();
  result.humidityPercent = dht.readHumidity();

  result.valid = !isnan(result.temperatureC) &&
                 !isnan(result.humidityPercent) &&
                 result.humidityPercent >= 0.0F &&
                 result.humidityPercent <= 100.0F;

  return result;
}

EnvironmentState evaluateEnvironment(const SensorData &reading) {
  if (!reading.valid) {
    return EnvironmentState::SENSOR_ERROR;
  }

  const bool temperatureOutOfRange =
      reading.temperatureC < MIN_TEMPERATURE_C ||
      reading.temperatureC > MAX_TEMPERATURE_C;

  const bool humidityOutOfRange =
      reading.humidityPercent < MIN_HUMIDITY_PERCENT ||
      reading.humidityPercent > MAX_HUMIDITY_PERCENT;

  return (temperatureOutOfRange || humidityOutOfRange)
             ? EnvironmentState::WARNING
             : EnvironmentState::NORMAL;
}

void updateIndicators(EnvironmentState state) {
  // Fail-safe behaviour: sensor error turns both LEDs and buzzer off.
  digitalWrite(GREEN_LED_PIN, state == EnvironmentState::NORMAL ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, state == EnvironmentState::WARNING ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, state == EnvironmentState::WARNING ? HIGH : LOW);
}

void updateDisplay(const SensorData &reading, EnvironmentState state) {
  // If the OLED did not initialise, skip display writes but keep monitoring.
  // Adafruit_SSD1306 does not expose a simple universal ready flag, so this
  // function is called only after setup's begin attempt; writes are harmless
  // if the device is absent.
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("INDOOR ENV MONITOR"));
  display.println(F("------------------"));

  if (!reading.valid) {
    display.println(F("Sensor read error"));
    display.println(F("Check DHT22 wiring"));
  } else {
    display.print(F("Temp: "));
    display.print(reading.temperatureC, 1);
    display.println(F(" C"));

    display.print(F("Humidity: "));
    display.print(reading.humidityPercent, 1);
    display.println(F(" %"));

    display.print(F("Status: "));
    if (state == EnvironmentState::NORMAL) {
      display.println(F("NORMAL"));
    } else {
      display.println(F("WARNING"));
    }
  }

  display.display();
}

void logToSerial(const SensorData &reading, EnvironmentState state) {
  Serial.print(F("["));
  Serial.print(millis());
  Serial.print(F(" ms] "));

  if (!reading.valid) {
    Serial.println(F("SENSOR_ERROR: invalid DHT22 reading"));
    return;
  }

  Serial.print(F("Temperature="));
  Serial.print(reading.temperatureC, 1);
  Serial.print(F(" C, Humidity="));
  Serial.print(reading.humidityPercent, 1);
  Serial.print(F(" %, Status="));

  if (state == EnvironmentState::NORMAL) {
    Serial.println(F("NORMAL"));
  } else {
    Serial.println(F("WARNING"));
  }
}

void sampleAndUpdate() {
  latestReading = readEnvironment();
  currentState = evaluateEnvironment(latestReading);

  updateIndicators(currentState);
  updateDisplay(latestReading, currentState);
  logToSerial(latestReading, currentState);
}
