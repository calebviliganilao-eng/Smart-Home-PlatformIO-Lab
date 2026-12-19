# ESP RainMaker Smart Home — Plug & Multisensor (2× ESP32 DevKit v1)

A smart home IoT solution built with **two ESP32 DevKit v1 boards**, **ESP-IDF**, and **ESP RainMaker**. Control a relay-powered smart plug remotely, monitor ambient light (`TSL2561`) and temperature (`BME280`) in the **ESP RainMaker** mobile app, create schedules/scenes/automations, and use **Amazon Alexa** voice commands.

> **Hardware Adaptation Note:** This build adapts the original *Developing IoT Projects with ESP32 (2nd ed.)* Chapter 9 lab (`ESP32-C3 DevKitM-1` + `ESP32-S3-Box Lite`) to use **2× ESP32 DevKit v1** boards.

> For detailed architecture, shared `ch9_common` component APIs, RainMaker services, troubleshooting, and enhancement ideas, see [Documentation](docs/DOCUMENTATION.md).

---

## Features

- **Smart Plug (`ESP32 DevKit v1`):** Controls a 3.3V optocoupler-isolated 1-channel relay module via a physical button or the mobile app, with LED feedback and remote OTA updates.
- **Multisensor (`ESP32 DevKit v1`):** Measures ambient light (`TSL2561`) and temperature (`BME280`) over I2C every 10 seconds and reports live readings to the ESP RainMaker app. *(No onboard LCD on DevKit v1 — readings are viewed via the mobile app and serial monitor.)*
- **Cloud Platform (`ESP RainMaker`):** Provides BLE/SoftAP provisioning, remote monitoring & control, OTA firmware upgrades, system reboot/Wi-Fi reset, and ESP Insights diagnostics.
- **Smart Home Automation:** Supports **Schedules** (time-based actions), **Scenes** (grouped actions), and **Automations** (e.g., *if light intensity > 20, turn off plug*).
- **Voice Control:** Links directly with **Amazon Alexa** (and supports Google Assistant) via the RainMaker app.

---

## Hardware & Software Requirements

### Hardware
- **Plug Node:** `ESP32 DevKit v1` + 3.3V 1-channel relay module (with optocoupler isolation)
- **Multisensor Node:** `ESP32 DevKit v1` + `BME280` breakout + `TSL2561` ambient light sensor breakout
- Breadboard & jumper wires

### Software & Mobile Apps
- **ESP-IDF** command-line tools (`idf.py`)
- **ESP RainMaker** mobile app (iOS / Android)
- **Amazon Alexa** mobile app (iOS / Android)
- Reference repository: `https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch9`

### Pin Wiring

| Node | Peripheral | ESP32 DevKit v1 Pin |
| :--- | :--- | :--- |
| **Plug (`ESP32 DevKit v1`)** | Relay `IN1` | `GPIO19` *(or chosen output GPIO)* |
| **Plug (`ESP32 DevKit v1`)** | Relay `VCC` / `GND` | `3V3` / `GND` |
| **Multisensor (`ESP32 DevKit v1`)** | I2C `SDA` (`BME280` & `TSL2561`) | `GPIO21` *(standard DevKit v1 I2C SDA)* |
| **Multisensor (`ESP32 DevKit v1`)** | I2C `SCL` (`BME280` & `TSL2561`) | `GPIO22` *(standard DevKit v1 I2C SCL)* |
| **Multisensor (`ESP32 DevKit v1`)** | `BME280` `SDO` | `GND` |

*(Original reference lab used `IO41`/`IO40` on `ESP32-S3-Box Lite` `PMOD1`. Update `tsl2561_init_desc` and `bmp280_init_desc` in `AppSensorNode.hpp` to match your DevKit v1 I2C pins.)*

---

## Repository Structure

```text
.
├── README.md
├── docs/
│   └── DOCUMENTATION.md
├── ch9_common/               # Shared ESP-IDF component
│   ├── CMakeLists.txt
│   └── include/
│       ├── AppDriver.hpp     # NVS & Wi-Fi provisioning helper
│       └── AppNode.hpp       # Base RainMaker node (OTA, schedules, scenes, insights)
├── plug/                     # ESP32 DevKit v1 Smart Plug project
│   ├── CMakeLists.txt
│   ├── partitions.csv
│   ├── sdkconfig.defaults
│   └── main/
│       ├── CMakeLists.txt
│       ├── AppPlug.hpp
│       └── plug.cpp
└── sensor/                   # ESP32 DevKit v1 Multisensor project
    ├── CMakeLists.txt
    ├── partitions.csv
    ├── sdkconfig.defaults
    └── main/
        ├── CMakeLists.txt
        ├── AppCommon.hpp
        ├── AppSensorNode.hpp
        └── sensor.cpp
```

---

## Quick Start

1. **Activate ESP-IDF & Set Target:**
   
```bash
   source ~/esp/esp-idf/export.sh
   idf.py set-target esp32
   
```
2. **Flash the Smart Plug (`ESP32 DevKit v1`):**
   
```bash
   cd plug
   idf.py set-target esp32
   idf.py erase-flash flash monitor
   
```
   Scan the QR code printed in the serial monitor using the **ESP RainMaker** app to provision the device.
3. **Flash the Multisensor (`ESP32 DevKit v1`):**
   
```bash
   cd sensor
   idf.py set-target esp32
   idf.py erase-flash flash monitor -p <PORT>
   
```
   *(Pass `-p <PORT>` when both DevKit v1 boards are connected simultaneously.)* Scan the QR code in the **ESP RainMaker** app using the **`+`** icon.
4. **Configure Automations & Voice:**
   - **Schedules / Scenes / Automations:** Use the bottom tabs in the ESP RainMaker app.
   - **Amazon Alexa:** Go to **Settings → Voice Services → Amazon Alexa**, complete account linking, then control devices from the Alexa app or say *"Turn off plug"*.
