# Smart Indoor Environment Monitoring System Using ESP32

A beginner-friendly, simulation-only embedded systems project for Wokwi.

## Project summary

The ESP32 reads temperature and relative humidity from a DHT22 sensor, displays the values on an SSD1306 I2C OLED, and indicates whether the readings are within configured demonstration limits.

- Green LED: readings are within limits
- Red LED + buzzer: one or more readings are outside limits
- OLED: temperature, humidity and system status
- Sampling interval: approximately 2 seconds

## Demonstration thresholds

| Measurement | Lower limit | Upper limit |
|---|---:|---:|
| Temperature | 18 °C | 30 °C |
| Relative humidity | 30 % | 70 % |

These are configurable example values for this project. They are not universal health, comfort or safety limits.

## Components in the simulation

- ESP32 DevKit V1
- DHT22 temperature and humidity sensor
- SSD1306 128x64 I2C OLED (address 0x3C)
- Green LED and 220 ohm resistor
- Red LED and 220 ohm resistor
- Buzzer

## Pin connections

| Component signal | ESP32 GPIO / pin |
|---|---|
| DHT22 DATA | GPIO 4 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Green LED | GPIO 18 |
| Red LED | GPIO 19 |
| Buzzer signal | GPIO 23 |

Power and ground connections are shown in `diagram.json`.

## Run in Wokwi

1. Open https://wokwi.com/
2. Create a new ESP32 project.
3. Replace the starter `sketch.ino` with this repository's `sketch.ino`.
4. Replace `diagram.json` with this repository's `diagram.json`.
5. Add these Arduino libraries in the Wokwi Library Manager:
   - DHT sensor library (Adafruit)
   - Adafruit GFX Library
   - Adafruit SSD1306
6. Start the simulation.
7. Use the DHT22 sensor's interactive controls to vary temperature and humidity.
8. Observe the OLED, LEDs and buzzer for normal and warning conditions.

Wokwi may resolve library dependencies through its Library Manager. If compilation reports a missing library, add the named library and run again.

## Test cases

| Test | Example input | Expected result |
|---|---|---|
| Normal | 25 °C, 50 % RH | Green LED on; red LED and buzzer off |
| High temperature | 33 °C, 50 % RH | Red LED and buzzer on |
| High humidity | 24 °C, 78 % RH | Red LED and buzzer on |
| Low values | 15 °C, 25 % RH | Red LED and buzzer on |
| Sensor error | Invalid / unavailable reading | OLED shows sensor error; LEDs and buzzer off |

Record the actual result of each test after running the simulation. Do not mark a test as passed until you have observed it.

## Repository structure

```text
smart-indoor-environment-monitor-esp32/
├── README.md
├── sketch.ino
├── diagram.json
├── libraries.txt
└── .gitignore
```

## Scope and limitations

This repository contains a virtual simulation design. It does not claim a physical prototype was assembled or calibrated. The optional Wi-Fi/cloud upload is described in the report as a possible extension and is not included in this base simulation.

## Future improvements

- Add Wi-Fi upload to a dashboard such as ThingSpeak.
- Add a data logging feature.
- Add an air-quality sensor in a later version.
- Build and validate a physical prototype with suitable electrical protection.
