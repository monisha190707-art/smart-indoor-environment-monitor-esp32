# Week 4 – System Integration and Final Testing

**Project:** Smart Indoor Environment Monitoring System Using ESP32  
**Intern:** MONISHA A  
**Organization:** YUVAI INTERN  
**Department:** CSE (AI & ML)

## Integration summary
This folder contains an integrated ESP32 firmware example combining DHT22 sensing, SSD1306 OLED output, status LEDs, buzzer alerting, serial diagnostics, and non-blocking periodic scheduling.

## Files
- `sketch.ino` – integrated Arduino C++ firmware
- `diagram.json` – Wokwi starter project layout; complete wiring in the simulator before running
- `libraries.txt` – required Arduino libraries
- `docs/Week_4_System_Integration_Final_Testing_Report.pdf` – detailed report

## Pin mapping
| Module | ESP32 pin |
|---|---:|
| DHT22 data | GPIO 4 |
| OLED SDA / SCL | GPIO 21 / 22 |
| Green LED | GPIO 18 |
| Red LED | GPIO 19 |
| Buzzer | GPIO 23 |

Use a series resistor with each LED. Confirm buzzer current requirements and use a transistor driver if needed. ESP32 GPIO is 3.3 V logic.

## Thresholds
Temperature: 18–30 °C. Relative humidity: 30–70%. These are configurable demonstration thresholds, not universal safety limits.

## Run and validate
1. Create/open an ESP32 project in Wokwi.
2. Add the required components and wire them according to the pin map.
3. Add the libraries listed in `libraries.txt`.
4. Paste `sketch.ino` into the project and run the simulation.
5. Record actual serial logs and screenshots for each test case.
6. Replace the report's pending validation fields with observed results and add your Wokwi project URL.

**Validation honesty:** This package is a prepared submission template and integrated firmware example. The Wokwi circuit has not been run or verified in this environment. Do not report tests as passed until you execute them and capture evidence.
