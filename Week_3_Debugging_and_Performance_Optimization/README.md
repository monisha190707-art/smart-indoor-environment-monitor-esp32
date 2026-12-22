# Week 3 – Debugging and Performance Optimization

**Project:** Smart Indoor Environment Monitoring System Using ESP32  
**Student:** Monisha A | **Organization:** YUVAI INTERN | **Department:** CSE (AI & ML)

## What changed
- Explicitly detects invalid DHT22 values and enters SENSOR_ERROR.
- Adds 1-unit hysteresis so a warning is cleared only after readings return safely inside the limits.
- Uses `millis()` for 2-second sensor sampling; no `delay()` in the recurring loop.
- Refreshes the OLED only when content is dirty and the display interval permits.
- Separates sensor reading, state evaluation, output control and display rendering.

## Connections
DHT22 DATA GPIO 4; OLED SDA GPIO 21/SCL GPIO 22; green LED GPIO 18; red LED GPIO 19; buzzer GPIO 23. Use common GND and suitable LED series resistors.

## Libraries
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Adafruit GFX Library
- Adafruit SSD1306

## Wokwi validation
Create an ESP32 project, add the DHT22, SSD1306, LEDs and buzzer, wire them using the pin map, add the libraries, paste `sketch.ino`, and run Serial Monitor at 115200 baud. Test 24°C/50% RH (normal), 32°C/50% RH (warning), 24°C/25% RH (warning), recovery to 24°C/50% RH, and an invalid/disconnected sensor.

**Evidence note:** This package includes a validation plan, not fabricated test results. Run the simulation and add your actual Wokwi URL, screenshots and observed logs before claiming tests passed.
