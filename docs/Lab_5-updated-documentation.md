# Documentation — Smart Home (2× ESP32 DevKit v1, ESP RainMaker & Alexa)

## 1. Project Overview

This project implements a smart home IoT solution with two devices—a **Smart Plug** and a **Multisensor**—integrated with **ESP RainMaker** as the cloud backend and **Amazon Alexa** for voice control.

> **Hardware Adaptation Note:** The original reference chapter (*Developing IoT Projects with ESP32, 2nd ed.*, Chapter 9) used an `ESP32-C3 DevKitM-1` for the plug and an `ESP32-S3-Box Lite` (with built-in LCD) for the multisensor. This documentation adapts the build for **2× ESP32 DevKit v1** boards.

### Reference Resources

* Project repository: `https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch9`
* ESP RainMaker platform: `https://rainmaker.espressif.com/`
* RainMaker dashboard (Insights): `https://dashboard.rainmaker.espressif.com/`
* RainMaker standard device types: `https://rainmaker.espressif.com/docs/standard-types.html`
* Local Control Service: `https://rainmaker.espressif.com/docs/local-control-service.html`

---

## 2. System Architecture

```text
+-----------------------+
|      Smart Plug       |
|   (ESP32 DevKit v1)   |<--+
|  + 1-Channel Relay    |   |    +-------------------+    +-----------------------+
+-----------------------+   +--->|                   |<-->|  ESP RainMaker App    |
                                 |   ESP RainMaker   |    |  (Provision/Control/  |
+-----------------------+   +--->|   Cloud Platform  |    |   Schedules/Scenes/   |
|      Multisensor      |   |    |                   |    |   Automations)        |
|   (ESP32 DevKit v1)   |<--+    +-------------------+    +-----------------------+
|  + BME280 + TSL2561   |                  ^
+-----------------------+                  |
                                           v
                                  +-----------------+
                                  |  Amazon Alexa   |
                                  | (Voice Control) |
                                  +-----------------+
```

### ESP RainMaker Capabilities

* BLE/SoftAP device provisioning via QR code
* Remote monitoring and control from the mobile app
* Over-the-Air (OTA) firmware upgrades
* System services (remote reboot & Wi-Fi reset)
* Schedules, Scenes, and Automations
* ESP Insights diagnostics (errors, crashes, Wi-Fi signal metrics)
* Amazon Alexa & Google Assistant voice integration

---

## 3. Hardware & Wiring (2× ESP32 DevKit v1)

### Components

* **Plug Node:** 1× `ESP32 DevKit v1` + 1× 3.3V 1-channel relay module (optocoupler-isolated)
* **Multisensor Node:** 1× `ESP32 DevKit v1` + 1× `BME280` breakout + 1× `TSL2561` ambient light sensor breakout
* Breadboard and jumper wires

### Pinout Summary

| Node | Peripheral | Signal | ESP32 DevKit v1 GPIO | Notes |
| :--- | :--- | :--- | :--- | :--- |
| Plug | Relay Module | `IN1` | `GPIO19` | Digital output |
| Plug | Relay Module | `VCC` / `GND` | `3V3` / `GND` | Power |
| Multisensor | `TSL2561` & `BME280` | `SDA` | `GPIO21` | Shared I2C data *(original S3 Box Lite: `IO41`)* |
| Multisensor | `TSL2561` & `BME280` | `SCL` | `GPIO22` | Shared I2C clock *(original S3 Box Lite: `IO40`)* |
| Multisensor | `BME280` | `SDO` | `GND` | Selects I2C address `BMP280_I2C_ADDRESS_0` |

### Adaptation Notes for ESP32 DevKit v1

* **IDF Target:** Run `idf.py set-target esp32` in both `plug/` and `sensor/` projects (instead of `esp32c3` / `esp32s3`).
* **Plug Node:** Replace or adapt `AppEsp32C3Bsp` (which drove the C3 DevKitM-1 button/LED) to use standard DevKit v1 GPIOs (e.g., `BOOT` button on `GPIO0` and onboard LED on `GPIO2`).
* **Multisensor Node:**
  * Update the I2C pins in `AppSensorNode.hpp` (`tsl2561_init_desc` and `bmp280_init_desc`) from `GPIO_NUM_41`/`GPIO_NUM_40` to `GPIO_NUM_21`/`GPIO_NUM_22` (or whichever GPIOs you wired).
  * Because `ESP32 DevKit v1` does not include a built-in LCD, `AppUi` / LVGL / SquareLine Studio files (`ui.c`, `ui.h`, `ui_helpers.c`, `ui_helpers.h`) are optional and can be omitted—readings are monitored through the **ESP RainMaker** app and serial console.

---

## 4. Software Architecture & Shared Component

### External Libraries

* **ESP RainMaker:** `https://github.com/espressif/esp-rainmaker`
* **Modified `esp-idf-lib` (`TSL2561` / `BME280`):** `components/esp-idf-lib` in book repo
* **BSP / LVGL (optional on DevKit v1):** `components/bsp`, `components/lvgl`

### Shared Component (`ch9_common/`)

```text
ch9_common/
├── CMakeLists.txt    # idf_component_register(INCLUDE_DIRS "include")
└── include/
    ├── AppDriver.hpp
    └── AppNode.hpp
```

#### `AppDriver` (`ch9_common/include/AppDriver.hpp`)

* `init()`: Initializes NVS flash (erasing and re-initializing on `ESP_ERR_NVS_NO_FREE_PAGES` / `ESP_ERR_NVS_NEW_VERSION_FOUND`) and calls `app_wifi_init()`.
* `start()`: Calls `app_wifi_start(POP_TYPE_RANDOM)` to connect using stored credentials or start RainMaker provisioning.

#### `AppNode` (`ch9_common/include/AppNode.hpp`)

Base class for RainMaker nodes (`AppPlug` and `AppSensorNode`).

* Registers `RMAKER_COMMON_EVENT` and `RMAKER_OTA_EVENT` handlers to track `m_connected` (`RMAKER_MQTT_EVENT_CONNECTED` / `DISCONNECTED`) and forward events to registered client callbacks.
* `init()`: Sets timezone (`CONFIG_ESP_RMAKER_DEF_TIMEZONE`), enables SNTP sync, initializes node & device, attaches standard `name` parameter, invokes derived `init_device` callback, and enables:
  * **OTA:** `esp_rmaker_ota_enable(&ota_config, OTA_USING_PARAMS)`
  * **System Service:** `RMAKER_EVENT_REBOOT | RMAKER_EVENT_WIFI_RESET`
  * **Diagnostics:** `app_insights_enable()`
  * **Schedules:** `esp_rmaker_schedule_enable()`
  * **Scenes:** `esp_rmaker_scenes_enable()`
* `start()`: Calls `esp_rmaker_start()`.
* `addRmakerEventHandler(fn, arg)` / `isConnected()`

---

## 5. Node Applications

### 5.1 Smart Plug (`plug/`)

* **`AppPlug` (`main/AppPlug.hpp`):** Derives from `AppNode` (`"Plug Node"`, `"esp.node.plug"`, `"Plug"`, `"esp.device.plug"`).
  * Configures `GPIO19` as output to drive the relay.
  * Creates primary RainMaker parameter `"power"` (`esp_rmaker_power_param_create("power", false)`).
  * `update(bool val)`: Updates `m_state`, sets relay GPIO level, calls `esp_rmaker_param_update_and_report()`, and updates status LED.
  * `buttonHandler()`: Toggles relay state on physical button release.
  * `requestHandler()`: Handles incoming RainMaker write requests (`val.val.b`).
* **`main/plug.cpp`:** Calls `app_driver.init()`, `app_plug.init()`, `app_plug.start()`, `app_driver.start()`.

### 5.2 Multisensor (`sensor/`)

* **`AppCommon.hpp`:** Defines `SensorReading_t { uint8_t light_intensity; float temperature; }`.
* **`AppSensorNode` (`main/AppSensorNode.hpp`):** Derives from `AppNode` (`"Sensor Node"`, `"esp.node.sensor"`, `"Sensor"`, `"esp.device.sensor"`).
  * Maps 16-bit `TSL2561` lux readings to `0–100` using: `#define LIGHT_INTENSITY(x) (uint8_t)((x) > 2048 ? 100 : (int)((x)*100 / 2048))`
  * Initializes I2C bus (`i2cdev_init()`), `TSL2561` (`TSL2561_I2C_ADDR_FLOAT`), and `BME280` (`BMP280_I2C_ADDRESS_0`).
  * Creates RainMaker parameters `"light-intensity"` (primary) and `"temperature"`.
  * FreeRTOS task `readSensor` polls both sensors every **10 seconds** (`10000 ms`), reports values when `m_connected`, and invokes `m_reading_cb`.
* **`main/sensor.cpp`:** Initializes `app_driver` and `app_sensor_node`, logs/forwards readings, and calls `start()`.

---

## 6. Testing & Verification

### Provisioning & Device Control

1. **Plug:** Flash with `idf.py set-target esp32 && idf.py erase-flash flash monitor`, scan QR code in ESP RainMaker app, and toggle **Plug** ON/OFF from both the app and the devkit button.
2. **Multisensor:** Flash with `idf.py set-target esp32 && idf.py erase-flash flash monitor -p <PORT>`, scan QR code, and shine a phone flashlight on the `TSL2561` sensor to verify `light-intensity` updates in the app.

### Smart Home Features

* **Schedules:** *Schedules → Add Schedule* → set time +2 min, action **Plug ON**.
* **Scenes:** *Scenes → Add Scene* → group device actions for single-tap activation.
* **Automations:** *Automations → Add Automation* → event: **Sensor** light intensity above threshold (e.g., `> 20`), action: **Plug OFF**. Test with phone flashlight.
* **Amazon Alexa:** *Settings → Voice Services → Amazon Alexa* → complete account linking, then test toggling in the Alexa app or say *"Turn off plug"*.

---

## 7. Troubleshooting

* **CMake Paths:** Verify relative paths in each project's root `CMakeLists.txt` match your local directory structure.
* **Multiple DevKits Connected:** Always specify `-p <PORT>` (e.g., `COM3` / `/dev/ttyUSB0`) when flashing or monitoring the second board.
* **Provisioning Transport:** Default is **BLE** (ensure phone Bluetooth is ON), or switch to **SoftAP** in `menuconfig` under **`ESP RainMaker App → Wi-Fi Provisioning → Provisioning Transport method`**.
* **MQTT Budget Errors:** If you see `Out of MQTT Budget. Dropping publish message.`, adjust limits under **`(Top) → ESP RainMaker Config`** in `menuconfig`.
* **Re-provisioning:** Remove previously registered devices from the RainMaker app before adding them again with the same node identifiers.

---

## 8. Suggested Enhancements

* Add **LED connection status feedback** on the plug DevKit v1 (connected vs. disconnected).
* Extend the **Local Control Service** web server with REST endpoints (`PUT /state?value=ON|OFF|TOGGLE`) and discover it via mDNS from the multisensor.
* Experiment with local mesh/P2P protocols: **ESP-NOW**, **ESP-WI-FI-MESH**, **ESP-BLE-MESH**, or **OpenThread**.