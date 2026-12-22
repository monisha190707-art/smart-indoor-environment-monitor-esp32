# Smart Indoor Environment Monitoring System Using ESP32
## Week 2 – Firmware Development and Implementation

**Author:** MONISHA A  
**Organization:** YUVAI INTERN  
**Department:** CSE (AI & ML)  
**Date:** 22-12-2026  
**Implementation:** Simulation-based firmware

## 1. Project summary
This firmware reads temperature and relative humidity from a DHT22 sensor connected to an ESP32. It displays readings and status on an SSD1306 I2C OLED, controls a green LED for normal conditions, and activates a red LED and buzzer when either measurement is outside the configured demonstration limits.

## 2. Files
- `sketch.ino` – complete, commented Arduino firmware.
- `libraries.txt` – required Arduino libraries.
- `diagram.json` – Wokwi circuit definition (starter layout; verify wiring in Wokwi).
- `docs/Week_2_Firmware_Development_Report.pdf` – project report and test plan.

## 3. Pin connections
| Device signal | ESP32 |
|---|---:|
| DHT22 DATA | GPIO 4 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Green LED | GPIO 18 |
| Red LED | GPIO 19 |
| Buzzer signal | GPIO 23 |
| Sensor/display supply | 3V3 (check module requirements) |
| Ground | Common GND |

Use a 220–330 ohm series resistor for each LED. Confirm the buzzer module's electrical requirements; use a transistor driver if the buzzer draws more current than a GPIO can safely supply. ESP32 GPIO is 3.3 V logic and is not 5 V tolerant.

## 4. Threshold configuration
- Temperature: 18°C to 30°C
- Relative humidity: 30% to 70%

These are configurable demonstration thresholds, not universal comfort or safety limits. Edit the constants near the top of `sketch.ino` to change them.

## 5. Firmware behaviour
1. Initialises serial output, GPIO, DHT22 and I2C OLED.
2. Takes an initial sensor reading.
3. Samples the sensor every 2,000 ms using `millis()` scheduling (no blocking `delay()` in the main loop).
4. Validates the sensor result.
5. Displays values and status on the OLED.
6. Prints timestamped diagnostic information to Serial at 115200 baud.
7. Turns on the green LED for NORMAL, or red LED and buzzer for WARNING.
8. On invalid readings, displays a sensor error and switches indicators off.

## 6. Required libraries
Install through Arduino IDE Library Manager:
- DHT sensor library by Adafruit
- Adafruit GFX Library
- Adafruit SSD1306

Select an ESP32 Dev Module board and the correct serial port when using Arduino IDE.

## 7. Run in Wokwi
1. Create a new ESP32 project at https://wokwi.com/.
2. Add ESP32 DevKit V1, DHT22, SSD1306 I2C OLED, two LEDs, two resistors and a buzzer.
3. Wire the components using the table in Section 3. Connect all grounds together.
4. Paste `sketch.ino` into the Wokwi code editor.
5. Add the required libraries if Wokwi does not detect them automatically.
6. Start the simulation and open the Serial Monitor.
7. Change the DHT22 temperature and humidity values in the simulator to exercise the test cases below.
8. Save the actual Wokwi project URL and add it to this README.

## 8. Test plan
| Test | Input | Expected behaviour | Actual result |
|---|---|---|---|
| Normal | 25°C, 50% RH | Green LED ON; red LED and buzzer OFF | Record after running |
| High temperature | 32°C, 55% RH | Red LED and buzzer ON | Record after running |
| High humidity | 27°C, 75% RH | Red LED and buzzer ON | Record after running |
| Low temperature | 15°C, 45% RH | Red LED and buzzer ON | Record after running |
| Low humidity | 25°C, 20% RH | Red LED and buzzer ON | Record after running |
| Sensor error | Disconnect/invalid sensor | Error shown; LEDs and buzzer OFF | Record after running |

**Evidence:** Add screenshots of the running Wokwi circuit, OLED output and Serial Monitor here after performing the tests. Do not mark a test as passed until it has been executed and observed.

## 9. Limitations and future work
This is a simulation-first firmware implementation. No physical hardware test is claimed. Future improvements may include Wi-Fi telemetry, cloud logging, mobile alerts, alarm hysteresis, configuration through serial commands, and a watchdog/recovery strategy.

## 10. Project links
- GitHub: https://github.com/monisha190707-art/smart-indoor-environment-monitor-esp32
- Wokwi simulation: **Add your actual Wokwi project URL after creating and testing it.**

## Author
**MONISHA A** – CSE (AI & ML), YUVAI INTERN
