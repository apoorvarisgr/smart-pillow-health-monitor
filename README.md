# 🛌 Remote Health Monitoring System – Smart Pillow

> **A Mini-Project Report submitted in partial fulfillment of the requirements for the First Semester Degree of Bachelor of Engineering in Electronics and Communication Engineering.**

**Institution:** CMR Institute of Technology, Bangalore  
**University:** Visvesvaraya Technological University (VTU), Belgaum  
**Department:** Basic Science and Humanities / Electronics and Communication Engineering  

---

## 👥 Project Team
| Name | USN/Roll No. |
| :--- | :--- |
| **Aadishree Biswas** | M-05 |
| **Aakhya Tripathi** | M-06 |
| **Abhay Rao** | M-07 |
| **Apoorva R I** | M-08 |

### 🎓 Guidance
*   **Project Guide:** Dr. Shivkumar B N, Professor, Dept. of Basic Science and Humanities
*   **Head of Department:** Dr. Fazlur Rahaman

---

## 📖 Abstract
Continuous, non-invasive physiological monitoring during sleep is essential for preventive healthcare and geriatric support. Traditional wearable devices often cause discomfort, reducing patient compliance. This project presents the **Remote Health Monitoring Pillow**, a prototype built around an **ESP32 microcontroller** that integrates a **MAX30102 optical sensor**, **Force Sensitive Resistor (FSR)**, and temperature sensor. 

The system acquires heart rate, SpO₂, cranial pressure variations, and micro-climate temperature in real-time. Data is displayed locally on an **OLED screen** and streamed via **Web Serial UART** to a live interactive browser dashboard for trend visualization and movement analysis.

## 🎯 Objectives
1.  Acquire heart-rate and estimated blood-oxygen (SpO₂) readings using optical sensing.
2.  Detect pillow contact and pressure changes using Force Sensitive Resistors (FSR).
3.  Monitor the pillow-area temperature.
4.  Process sensor data using an ESP32 microcontroller.
5.  Display real-time readings on a local 0.96-inch OLED display.
6.  Stream data to a browser-based dashboard for remote monitoring.

## 🛠️ Hardware Components
| Component | Role |
| :--- | :--- |
| **ESP32 Dev Module** | Central controller and serial interface |
| **MAX30102** | Optical sensor for Heart Rate & SpO₂ estimation |
| **FSR (Force Sensitive Resistor)** | Analog pressure/contact sensor (GPIO 34) |
| **Temperature Sensor** | *Note: Firmware uses DS18B20 (GPIO 4); Report lists DHT11.* |
| **SSD1306 OLED** | 128×64 local display module (I²C) |

## 💻 Software & Technologies
*   **Embedded Firmware:** C++ (Arduino IDE)
*   **Web Interface:** HTML5, CSS3, JavaScript
*   **Communication Protocol:** Web Serial API (UART)
*   **Key Libraries:**
    *   `MAX30105` (Compatible with MAX30102)
    *   `Adafruit_SSD1306` & `Adafruit_GFX`
    *   `OneWire` & `DallasTemperature` (For DS18B20)

## 📂 Project Structure
```text
Remote-Health-Monitoring-Pillow/
│
├── src/                 # Source Code
│   ├── dashboard.html   # Full Mini-Project Technical Report
│   └── firmware.cpp     # ESP32 Embedded C++ Code
│
├── docs/                # Documentation
│   ├── Remote_Health_Monitoring_Pillow_Report.pdf       # Full Mini-Project Technical Report
│   └── Smart_Pillow_Mini_Project_Presentation.pptx      # Project Presentation Slides
│
├── assets/              # Media Files
│   └── smart-pillow-system-architecture.jpg
│
└── README.md            # Project Overview
```

## 🚀 How It Works

*   Sensing: The MAX30102 reads pulse data, while the FSR detects head contact/pressure. Temperature is monitored via the thermal sensor.
*   Processing: The ESP32 processes raw data, calculates Heart Rate (BPM) and SpO₂ (%), and checks for pressure threshold changes.
*   Local Display: Real-time data is shown on the 0.96" OLED screen attached to the prototype.
*   Remote Monitoring: Data is sent via USB Serial to a computer. The browser dashboard connects via the Web Serial API, parses the JSON data, and visualizes trends in real-time.

## ⚙️ Installation & Usage
Prerequisites

*   Arduino IDE installed with ESP32 board support.
*   A modern browser supporting the Web Serial API (e.g., Chrome, Edge).
*   USB Cable to connect ESP32 to PC.

## Running the Firmware

*   Open src/firmware.cpp in Arduino IDE.
*   Select Board: ESP32 Dev Module.
*   Upload the code to your ESP32.
*   Open the Serial Monitor to verify data output.

## Running the Dashboard

*   Open src/dashboard.html in your browser.
*   Click "Connect ESP32".
*   Select the COM port associated with your ESP32.
*   View live Heart Rate, SpO₂, Pressure, and Temperature graphs.

(Note: The dashboard also includes a "Start Demo" mode for simulation without hardware.)
📊 Results & Discussion
The prototype successfully demonstrates:

*   Synchronized readings on OLED and Browser Dashboard.
*   Example readings observed: Heart Rate: 72 BPM, SpO₂: 98%, Temp: 26°C.
*   Pressure-change detection indicating movement or repositioning.

    ⚠️ Disclaimer: This system is an educational prototype and not a medical diagnostic device. Readings are for demonstration purposes only and have not been clinically validated.

## 🔮 Future Work

*   Implementing a true multi-sensor pressure array for spatial mapping.
*   Resolving sensor inconsistencies (DHT11 vs DS18B20) for final production.
*   Adding cloud synchronization for remote access.
*   Moving from breadboard wiring to a compact PCB design.

## 📄 References

*   Remote Health Monitoring Pillow, Mini Project Technical Report, CMRIT.
*   MAX30102/MAX30105 sensor library documentation.
*   ESP32 Web Serial API documentation.

## 📝 License
This project is submitted for academic purposes at CMR Institute of Technology.

