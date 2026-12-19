# ESP RainMaker Smart Home — Plug & Multisensor

A full-fledged smart home IoT solution built with **ESP32-C3 DevKitM-1**, **ESP32-S3-Box Lite**, **ESP-IDF**, and **ESP RainMaker**. Control a relay-powered smart plug remotely, monitor live temperature and ambient light readings on an LCD display and mobile app, create schedules/scenes/automations, and use **Amazon Alexa** voice commands.

> For detailed architecture, shared `ch9_common` component APIs, RainMaker services, troubleshooting, and enhancement ideas, see [Documentation](docs/DOCUMENTATION.md).

---

## Features

- **Smart Plug (`ESP32-C3 DevKitM-1`):** Controls a 3.3V optocoupler-isolated relay module via a physical button or the mobile app, with LED feedback and remote OTA updates.
- **Multisensor (`ESP32-S3-Box Lite`):** Measures ambient light (`TSL2561`) and temperature (`BME280`) every 10 seconds, displaying live values, date/time, and MQTT status on the LCD via **LVGL**.
- **Cloud Platform (`ESP RainMaker`):** Provides BLE/SoftAP provisioning, remote monitoring & control, OTA firmware upgrades, system reboot/Wi-Fi reset, and ESP Insights diagnostics.
- **Smart Home Automation:** Supports **Schedules** (time-based actions), **Scenes** (grouped actions), and **Automations** (e.g., *if light intensity > 20, turn off plug*).
- **Voice Control:** Links directly with **Amazon Alexa** (and supports Google Assistant) via the RainMaker app.

---

## Hardware & Software Requirements

### Hardware
- **Plug Node:** `ESP32-C3 DevKitM-1` + 3.3V 1-channel relay module (with optocoupler isolation)
- **Multisensor Node:** `ESP32-S3-Box Lite` + `BME280` breakout + `TSL2561` ambient light sensor breakout
- Jumper wires

### Software & Mobile Apps
- **ESP-IDF** command-line tools (`idf.py`)
- **ESP RainMaker** mobile app (iOS / Android)
- **Amazon Alexa** mobile app (iOS / Android)
- **SquareLine Studio** (optional — generated UI files are included)
- Reference repository: `https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch9`

### Pin Wiring

| Node | Peripheral | ESP32 Pin / Interface |
| :--- | :--- | :--- |
| **Plug (`ESP32-C3`)** | Relay `IN1` | `GPIO19` |
| **Multisensor (`ESP32-S3-Box Lite`)** | I2C `CLK` (`BME280` & `TSL2561`) | `IO40` (`PMOD1`) |
| **Multisensor (`ESP32-S3-Box Lite`)** | I2C `DAT` (`BME280` & `TSL2561`) | `IO41` (`PMOD1`) |
| **Multisensor (`ESP32-S3-Box Lite`)** | `BME280` `SDO` | `GND` |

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
├── plug/                     # ESP32-C3 Smart Plug project
│   ├── CMakeLists.txt
│   ├── partitions.csv
│   ├── sdkconfig.defaults
│   └── main/
│       ├── CMakeLists.txt
│       ├── AppPlug.hpp
│       └── plug.cpp
└── sensor/                   # ESP32-S3-Box Lite Multisensor project
    ├── CMakeLists.txt
    ├── partitions.csv
    ├── sdkconfig.defaults
    └── main/
        ├── CMakeLists.txt
        ├── AppCommon.hpp
        ├── AppSensorNode.hpp
        ├── AppUi.hpp
        ├── sensor.cpp
        └── ui.c / ui.h / ui_helpers.c / ui_helpers.h
```

---

## Quick Start

1. **Activate ESP-IDF:**
   
```bash
   source ~/esp/esp-idf/export.sh
   
```
2. **Flash the Smart Plug (`ESP32-C3`):**
   
```bash
   cd plug
   idf.py erase-flash flash monitor
   
```
   Scan the QR code printed in the serial monitor using the **ESP RainMaker** app to provision the device.
3. **Flash the Multisensor (`ESP32-S3-Box Lite`):**
   
```bash
   cd sensor
   idf.py erase-flash flash monitor -p /dev/ttyACM0
   
```
   *(Pass `-p <port>` when both devkits are plugged in simultaneously.)* Scan the QR code in the **ESP RainMaker** app using the **`+`** icon.
4. **Configure Automations & Voice:**
   - **Schedules / Scenes / Automations:** Use the bottom tabs in the ESP RainMaker app.
   - **Amazon Alexa:** Go to **Settings → Voice Services → Amazon Alexa**, complete account linking, then control devices from the Alexa app or say *"Turn off plug"*.
