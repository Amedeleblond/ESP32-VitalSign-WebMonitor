# Real-Time Multi-Parameter Patient Vital Sign Monitor & Live Web Dashboard

**Interdisciplinary Design Project (1400411003) — Istanbul Atlas University (Fall 2026) — Team 14**

An embedded IoT health telemetry prototype built around an **ESP32-WROOM-32** microcontroller hosting a self-contained local HTTP web server (port 80). The system acquires physiological vital signs (**Heart Rate**, **SpO2**, **Body Temperature**) and room ambient parameters (**Room Temperature**, **Room Humidity**) at 1 Hz and displays them on a responsive, zero-installation web dashboard accessible from any smartphone or PC browser over local Wi-Fi.

---

## Team 14 Members & Disciplines

| Member | Discipline | Role |
| :--- | :--- | :--- |
| **Amede Leblond Djoubi** | Software Engineering (SE) | Embedded HTTP Web Server, Responsive Dashboard UI & Data Formatting |
| **Khadija Sabir** | Software Engineering (SE) | ESP32 Embedded Firmware Architecture & Sensor Drivers |
| **Mohammad Hamid Patyalai** | Biomedical Engineering (BME) | Hardware Sensor Integration, Pinout & Physiological Calibration |
| **Hajar Amzil** | Industrial Engineering (IE) | Human Factors UI Evaluation, Workflow & Systems Validation |

---

## Hardware Components & Wiring Pinout

All sensors operate on a regulated **3.3 V DC** rail supplied by the ESP32 development board.

| Component | Model / Reference | ESP32 GPIO Pin | Protocol / Notes | Preview |
| :--- | :--- | :--- | :--- | :---: |
| **Microcontroller** | ESP32-WROOM-32 (DevKit V1) | `3V3`, `GND` | Dual-core 240 MHz, Wi-Fi 2.4 GHz (STA Mode) | ![ESP32](images/esp32_board.jpg) |
| **Pulse Oximeter & HR** | MAX30100 / MAX30102 | `SDA`: GPIO 21<br>`SCL`: GPIO 22<br>`INT`: GPIO 19 | I2C Bus (`0x57`), IR LED set to `7.6 mA` | ![MAX30100](images/max30100_sensor.jpg) |
| **Body Temp. Probe** | DS18B20 (Waterproof) | `DATA`: GPIO 5 | Dallas 1-Wire Bus + **4.7 kΩ pull-up** to `3V3` | ![DS18B20](images/Sensor_DS18B20_probe.jpg) |
| **Room Temp. & Humidity** | DHT11 Digital Module | `DATA`: GPIO 18 | Single-wire digital bus | ![DHT11](images/dht11_sensor.jpg) |
| **Pull-up Resistor** | 4.7 kΩ (1/4 W) | Between GPIO 5 & `3V3` | Required for 1-Wire open-drain bus stability | ![4.7k Resistor](images/resistor_4k7.jpg) |

---

## Hardware Prototype & Live Web Dashboard

| Annotated Breadboard Prototype |
| :---: |
| ![Prototype](images/ESP32-VitalSign-WebMonitor.jpg) |
| :---: |
|Live Web Dashboard (ESP32 Local Server) | 
![Dashboard](images/dashboard_preview.jpg) |

---

## Software & Web Dashboard Features

* **Zero-Cloud Local HTTP Server:** Runs directly on the ESP32 (`WebServer server(80)`) over a 2.4 GHz Wi-Fi network without external cloud brokers or mobile app installation.
* **Responsive Card UI:** Organizes readings into *Vital Signs* (Heart Rate in BPM, SpO2 in %, Body Temperature in °C) and *Room Environment* (Room Temperature in °C, Room Humidity in %).
* **Light / Dark Mode Toggle:** Persistent theme switcher stored in browser `localStorage`.
* **Standalone Animated SVG Icons:** Zero-internet vector animations (beating anatomical heart, breathing lungs, rising mercury thermometers, and floating water droplet).
* **Interactive Reference Ranges:** Desktop hover and mobile tap reveal normal clinical reference ranges for each parameter.
* **On-Demand Refresh:** One-tap `Refresh Readings` button (`location.reload()`) for instant HTTP GET telemetry updates.

---

## Required Arduino Libraries

Compiled using **Arduino IDE v2.3.11** and **ESP32 Arduino Core v3.3.2** (`1,036,201 bytes` Flash / `79%`, `51,968 bytes` RAM / `15%`):

1. `WiFi.h` & `WebServer.h` & `Wire.h` *(included in ESP32 Core)*
2. `MAX30100lib` by OXullo Intersecans (`MAX30100_PulseOximeter.h`)
3. `OneWire` by Paul Stoffregen (`OneWire.h`)
4. `DallasTemperature` by Miles Burton (`DallasTemperature.h`)
5. `DHTlib` by Rob Tillaart (`dht.h` — with `PIR` pointer updated to `volatile uint32_t *` for 32-bit ESP32 compatibility)

---

## Quick Start

1. Open `firmware/ESP32_Patient_Health_Monitor/ESP32_Patient_Health_Monitor.ino` in **Arduino IDE**.
2. Set your 2.4 GHz Wi-Fi credentials:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```

3. Select DOIT ESP32 DEVKIT V1 (or ESP32 Dev Module) and upload at 115200 baud.

4. Open the Serial Monitor (115200 baud), copy the printed IP address (e.g., http://192.168.1.45), and open it in any browser connected to the same Wi-Fi network.