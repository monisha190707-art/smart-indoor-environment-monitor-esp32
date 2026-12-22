
# Smart Indoor Environment Monitoring System Using ESP32

## 📌 Project Description

The **Smart Indoor Environment Monitoring System Using ESP32** is a simulation-based embedded system project designed to monitor indoor temperature and humidity levels. It uses an ESP32 microcontroller and a DHT22 sensor to collect environmental data.

The measured values are displayed on an OLED screen. A green LED indicates normal conditions, while a red LED and buzzer provide alerts when the readings exceed predefined limits.

This project is developed using Arduino C/C++ and the Wokwi online simulator. It helps beginners understand sensor interfacing, microcontroller programming, and embedded system design.

## 🎯 Objectives

- Monitor indoor temperature and humidity.
- Collect environmental data using the DHT22 sensor.
- Process sensor readings using the ESP32.
- Display readings on an OLED screen.
- Indicate normal conditions using a green LED.
- Provide warning alerts using a red LED and buzzer.
- Develop and test the system using Wokwi simulation.

## 🛠️ Components Required

| S.No | Component | Purpose |
|------|-----------|---------|
| 1 | ESP32 DevKit V1 | Main controller |
| 2 | DHT22 Sensor | Measures temperature and humidity |
| 3 | OLED Display | Displays sensor readings |
| 4 | Green LED | Indicates normal condition |
| 5 | Red LED | Indicates warning condition |
| 6 | Buzzer | Provides audio alerts |
| 7 | Resistors | Limits LED current |

## 🔌 Pin Configuration

| Component | ESP32 GPIO Pin |
|-----------|----------------|
| DHT22 Data | GPIO 4 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Green LED | GPIO 18 |
| Red LED | GPIO 19 |
| Buzzer | GPIO 23 |

**Note:** Connect all components to a common GND. Use suitable current-limiting resistors for LEDs.

## ⚙️ Working Principle

1. The DHT22 sensor measures indoor temperature and humidity.
2. The sensor sends the readings to the ESP32.
3. The ESP32 processes the received information.
4. The OLED display shows the temperature and humidity values.
5. The ESP32 compares the readings with predefined threshold values.
6. If the readings are within the configured limits, the green LED turns ON.
7. If the readings exceed the limits, the red LED and buzzer turn ON.
8. The monitoring process repeats continuously.

## 📊 Threshold Values

| Parameter | Minimum Value | Maximum Value |
|-----------|---------------|---------------|
| Temperature | 18°C | 30°C |
| Humidity | 30% | 70% |

*These are example demonstration thresholds and can be modified according to project requirements.*

## 💻 Software Requirements

- Arduino IDE
- Wokwi Online Simulator
- ESP32 Board Support Package
- DHT Sensor Library by Adafruit
- Adafruit GFX Library
- Adafruit SSD1306 Library

## 🚀 Simulation Procedure

1. Open the Wokwi website.
2. Create a new ESP32 project.
3. Add the ESP32 board and required components.
4. Connect the components according to the pin configuration.
5. Add the Arduino source code.
6. Include the required libraries.
7. Start the simulation.
8. Observe the temperature and humidity readings.
9. Change sensor values to test different conditions.
10. Verify the LED and buzzer responses.

## 📈 Expected Output

| Temperature | Humidity | Expected Status |
|-------------|----------|-----------------|
| 25°C | 50% | Normal |
| 32°C | 55% | Temperature Warning |
| 27°C | 75% | Humidity Warning |
| 20°C | 40% | Normal |

## 🌍 Applications

- Smart homes
- Offices and workplaces
- Computer laboratories
- Classrooms
- Indoor storage rooms
- Environmental monitoring systems

## 🔮 Future Enhancements

- Wi-Fi connectivity
- Mobile application integration
- Cloud-based data storage
- Remote monitoring
- Automatic ventilation control
- Historical data analysis

## 📂 Project Structure

```text
smart-indoor-environment-monitor-esp32/
│
├── sketch.ino
├── diagram.json
├── libraries.txt
├── README.md
├── .gitignore
│
└── docs/
    └── Week_1_ESP32_Environment_Monitoring_Report.pdf
```

## 🧪 Project Status

**Current Stage:** Simulation-based project design and testing.

Physical hardware implementation has not been performed. Actual simulation screenshots and test results should be added after running the project in Wokwi.

## 🔗 Project Links

- **GitHub Repository:** Add your GitHub repository URL here.
- **Wokwi Simulation:** Add your Wokwi simulation URL here.

## 👩‍💻 Author Details

**Name:** MONISHA A  
**Organization:** YUVAI INTERN  
**Department:** CSE (AI & ML)  
**Date:** 22-12-2026

## 📝 Conclusion

The Smart Indoor Environment Monitoring System using ESP32 demonstrates how sensors and microcontrollers can be combined to monitor indoor environmental conditions. The project provides temperature and humidity measurements with visual and audio alerts. It also provides a foundation for developing future IoT-based environmental monitoring applications.

---

**Developed as part of the YUVAI INTERN project.**

