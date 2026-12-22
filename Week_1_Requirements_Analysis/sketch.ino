/*
  Smart Indoor Environment Monitoring System Using ESP32
  Simulation target: Wokwi ESP32 DevKit V1

  Features:
  - Reads temperature and relative humidity from DHT22
  - Displays values and status on SSD1306 I2C OLED
  - Green LED = normal; red LED + buzzer = warning
  - Uses configurable demonstration thresholds

  Note: This is an educational simulation, not a calibrated safety device.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define DHT_PIN       4
#define DHT_TYPE      DHT22
#define GREEN_LED     18
#define RED_LED       19
#define BUZZER_PIN    23

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

const float TEMP_MIN_C = 18.0;
const float TEMP_MAX_C = 30.0;
const float HUM_MIN_PCT = 30.0;
const float HUM_MAX_PCT = 70.0;
const unsigned long SAMPLE_INTERVAL_MS = 2000;

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

unsigned long lastSampleTime = 0;

void setNormalState() {
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

void setWarningState() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
}

void setSensorErrorState() {
  // Safe demonstration policy: do not indicate normal or sound a continuous alarm.
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

void showSensorError() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ENVIRONMENT MONITOR");
  display.println("-------------------");
  display.println("SENSOR ERROR");
  display.println("Check DHT22 wiring");
  display.display();
}

void showReadings(float temperature, float humidity, bool warning) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("INDOOR ENV MONITOR");
  display.println("------------------");

  display.print("Temp: ");
  display.print(temperature, 1);
  display.println(" C");

  display.print("Humidity: ");
  display.print(humidity, 1);
  display.println(" %");

  display.println();
  if (warning) {
    display.println("STATUS: WARNING");
  } else {
    display.println("STATUS: NORMAL");
  }
  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  setSensorErrorState();

  Wire.begin(21, 22);  // SDA, SCL
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed.");
    // Continue sensor and LED operation even if the display is unavailable.
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Starting monitor...");
    display.display();
  }

  lastSampleTime = millis() - SAMPLE_INTERVAL_MS;
}

void loop() {
  if (millis() - lastSampleTime < SAMPLE_INTERVAL_MS) {
    delay(10);
    return;
  }
  lastSampleTime = millis();

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Sensor read failed.");
    setSensorErrorState();
    showSensorError();
    return;
  }

  bool temperatureOutOfRange =
      (temperature < TEMP_MIN_C || temperature > TEMP_MAX_C);
  bool humidityOutOfRange =
      (humidity < HUM_MIN_PCT || humidity > HUM_MAX_PCT);
  bool warning = temperatureOutOfRange || humidityOutOfRange;

  if (warning) {
    setWarningState();
  } else {
    setNormalState();
  }

  showReadings(temperature, humidity, warning);

  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity, 1);
  Serial.print(" % | Status: ");
  Serial.println(warning ? "WARNING" : "NORMAL");
}
