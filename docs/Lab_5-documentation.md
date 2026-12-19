# Documentation — Smart Home (ESP32, ESP RainMaker & Alexa)

> These notes describe the book’s ESP32-C3 and ESP32-S3 reference build. Use the [Smart Home guide](../documentation/smart-home-guide.md) for this repository’s two ESP32 DevKit v1 boards, SSD1306 OLED, and PlatformIO commands.

## 1. Project Overview

This project builds a complete cloud-connected **Smart Home** solution using **ESP RainMaker** as the backend platform, mobile app interface, and voice-assistant bridge. It consists of two distinct ESP32 devices:

1. **Smart Plug (`ESP32-C3 DevKitM-1`):** Drives a 3.3V optocoupler-isolated 1-channel relay module, supports local button control and LED feedback, and exposes a standard RainMaker `esp.device.plug` power parameter.
2. **Multisensor (`ESP32-S3-Box Lite`):** Reads ambient light (`TSL2561`) and temperature (`BME280`) over a shared I2C bus every 10 seconds, renders live values/time/MQTT state via **LVGL**, and reports them to ESP RainMaker.

### Reference Resources

* Project repository: `https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch9`
* ESP RainMaker platform: `https://rainmaker.espressif.com/`
* ESP RainMaker GitHub: `https://github.com/espressif/esp-rainmaker`
* ESP RainMaker standard device types: `https://rainmaker.espressif.com/docs/standard-types.html`
* RainMaker Insights Dashboard: `https://dashboard.rainmaker.espressif.com/`
* SquareLine Studio: `https://squareline.io/`

---

## 2. System Architecture

```text
+------------------+          +---------------------+          +-------------------+
|   Smart Plug     |<-------->|                     |<-------->| ESP RainMaker App |
| ESP32-C3 + Relay |   MQTT   |   ESP RainMaker     |   HTTPS  |  (iOS / Android)  |
+------------------+          |   Cloud Platform    |          +-------------------+
                              | (OTA, Insights,     |
+------------------+          |  Schedules, Scenes, |          +-------------------+
|   Multisensor    |<-------->|  Automations)       |<-------->|   Amazon Alexa    |
| S3-Box Lite+I2C  |   MQTT   +---------------------+   Voice  |  (Voice Control)  |
+------------------+                                           +-------------------+
```

### Class Architecture & Hierarchy

* **`AppDriver` (`ch9_common/include/AppDriver.hpp`):** Initializes NVS flash (erasing and re-initializing if needed) and starts Wi-Fi via `app_wifi_init()` / `app_wifi_start(POP_TYPE_RANDOM)`.
* **`AppNode` (`ch9_common/include/AppNode.hpp`):** Base class for RainMaker nodes. Registers `RMAKER_COMMON_EVENT` and `RMAKER_OTA_EVENT` handlers, tracks MQTT connection state (`m_connected`), enables OTA, system services (reboot & Wi-Fi reset), Insights, Schedules, and Scenes, and forwards events to registered client callbacks.
* **`AppPlug` (`plug/main/AppPlug.hpp`):** Inherits publicly from `AppNode` and privately from `AppEsp32C3Bsp`. Configures `GPIO19` for the relay, registers the physical button handler, and defines the `power` parameter (`esp.device.plug`).
* **`AppSensorNode` (`sensor/main/AppSensorNode.hpp`):** Inherits from `AppNode`. Initializes `TSL2561` and `BME280` on `I2C_NUM_1` (`SDA = GPIO41`, `SCL = GPIO40`), maps raw 16-bit lux values to `0–100` via `LIGHT_INTENSITY(x)`, and polls both sensors every 10 seconds in a FreeRTOS task.
* **`AppUi` (`sensor/main/AppUi.hpp`):** Initializes `bsp_board_init()`, `lv_port_init()`, and SquareLine-generated `ui_init()`, spawns `lvglTask` (guarded by `m_ui_access` mutex), displays sensor readings from a 1-slot FreeRTOS queue, updates the MQTT connection checkbox, and refreshes the GMT date/time label every second via a software timer.

---

## 3. Hardware Wiring

### Smart Plug (`ESP32-C3 DevKitM-1`)

| Component | Pin | ESP32-C3 Pin |
| :--- | :--- | :--- |
| 1-Channel Relay Module (3.3V, optocoupler isolated) | `IN1` | `GPIO19` |

### Multisensor (`ESP32-S3-Box Lite` / `PMOD1`)

Both sensors share the same I2C bus (`I2C_NUM_1`):

| Signal | Sensor Pin | ESP32-S3-Box Lite Pin |
| :--- | :--- | :--- |
| I2C Clock (`I2C_CLK`) | `SCL` (`BME280` & `TSL2561`) | `IO40` |
| I2C Data (`I2C_DAT`) | `SDA` (`BME280` & `TSL2561`) | `IO41` |
| Address Select | `BME280` `SDO` | `GND` |

---

## 4. Software Modules & Key APIs

### 4.1 Shared Component (`ch9_common/`)

* **`CMakeLists.txt`:** `idf_component_register(INCLUDE_DIRS "include")`
* **`AppDriver`**
  * `init()`: Initializes NVS flash and calls `app_wifi_init()`.
  * `start()`: Calls `app_wifi_start(POP_TYPE_RANDOM)` (triggers BLE provisioning if no Wi-Fi credentials are stored).
* **`AppNode`**
  * `virtual void init()`: Registers RainMaker common/OTA event handlers, sets timezone (`CONFIG_ESP_RMAKER_DEF_TIMEZONE`) with SNTP sync, creates node & device, runs derived `init_device` callback, and enables:
    * `esp_rmaker_ota_enable(&ota_config, OTA_USING_PARAMS)`
    * `esp_rmaker_system_service_enable(&system_serv_config)` (reboot & Wi-Fi reset, 2s delays)
    * `app_insights_enable()`
    * `esp_rmaker_schedule_enable()`
    * `esp_rmaker_scenes_enable()`
  * `virtual void start()`: Calls `esp_rmaker_start()`.
  * `addRmakerEventHandler(fn, arg)`: Subscribes external callbacks to RainMaker events.
  * `isConnected()`: Returns current MQTT connection state.

### 4.2 Smart Plug (`plug/`)

* **`AppPlug` (`main/AppPlug.hpp`)**
  * Node: `"Plug Node"` (`"esp.node.plug"`), Device: `"Plug"` (`"esp.device.plug"`).
  * Primary parameter: `"power"` (`esp_rmaker_power_param_create("power", false)`).
  * `update(bool val)`: Sets `GPIO_NUM_19`, reports state via `esp_rmaker_param_update_and_report()`, and updates the onboard RGB LED (`setLed({val, 360, 50, 50})`).
  * `buttonHandler()`: Toggles `!m_state`.
  * `requestHandler()`: Applies incoming RainMaker cloud write requests (`val.val.b`).
* **`main/plug.cpp`:** Initializes `app_driver` and `app_plug`, then calls `app_plug.start()` and `app_driver.start()`.

### 4.3 Multisensor (`sensor/`)

* **`AppCommon.hpp`:** Defines `SensorReading_t` (`uint8_t light_intensity; float temperature;`).
* **`AppSensorNode` (`main/AppSensorNode.hpp`)**
  * Node: `"Sensor Node"` (`"esp.node.sensor"`), Device: `"Sensor"` (`"esp.device.sensor"`).
  * Parameters: `"light-intensity"` (primary parameter, mapped `0–100`) and `"temperature"`.
  * `LIGHT_INTENSITY(x)`: `(uint8_t)((x) > 2048 ? 100 : (int)((x) * 100 / 2048))`
  * `readSensor` task (stack `4096`, priority `5`): Reads `bmp280_read_float()` and `tsl2561_read_lux()` every `10000 ms`, reports to RainMaker when `m_connected`, and invokes `m_reading_cb`.
* **`AppUi` (`main/AppUi.hpp`)**
  * `lvglTask` (stack `6 * 1024`, priority `3`, core `0`): Polls the 1-slot `m_sensor_reading_queue`, updates `ui_txtLight` and `ui_txtTemp`, and calls `lv_task_handler()` every `10 ms`.
  * `updateMqttState(bool connected)`: Updates `ui_chkConnected` (`"Connected"` / `"Disconnected"`).
  * `updateDatetime()`: Software timer (`1000 ms`) updating `ui_txtTime` with GMT time.
* **`main/sensor.cpp`:** Links `app_sensor_node` readings to `app_ui.updateSensorReading()` and RainMaker MQTT events to `app_ui.updateMqttState()` via lambda callbacks.

---

## 5. Build, Provisioning & Verification

### Flashing Commands

* **Plug:** `cd plug && idf.py erase-flash flash monitor`
* **Multisensor:** `cd sensor && idf.py erase-flash flash monitor -p /dev/ttyACM0`

### Test Scenarios

1. **Plug Remote & Local Control:** Provision via QR code in the ESP RainMaker app. Toggle power from the app (confirm relay + LED change) and press the devkit button (confirm app state updates).
2. **Multisensor Live Telemetry:** Provision via **`+`** in the app. Shine a phone torch on the `TSL2561` and confirm both the LCD and the app card update.
3. **Schedules:** Open **Schedules → Add Schedule**, set time +2 minutes, action `Plug → power ON`, and verify automatic activation.
4. **Scenes:** Open **Scenes → Add Scene** to group and trigger device states with one tap.
5. **Automations:** Open **Automations → Add Automation** with trigger *Sensor light intensity > threshold* and action *Plug OFF*. Verify using a phone torch.
6. **Amazon Alexa Integration:** Open **Settings → Voice Services → Amazon Alexa**, link accounts, open the Alexa app to confirm `Plug` and `Sensor` appear, toggle `Plug`, and test the voice command *"Turn off plug"*.

---

## 6. Troubleshooting

* **CMake Path Errors:** Verify relative component paths in the root `CMakeLists.txt` match your local directory structure.
* **Multiple Connected Boards:** Pass `-p <port>` to `idf.py` when both devkits are connected simultaneously.
* **Provisioning Transport:** Default is **BLE** (ensure phone Bluetooth is ON). To switch to **SoftAP**, run `idf.py menuconfig` → **`(Top) → ESP RainMaker App → Wi-Fi Provisioning → Provisioning Transport method`**.
* **MQTT Budget Exceeded:** If you see `E esp_rmaker_mqtt: Out of MQTT Budget. Dropping publish message.`, adjust limits under **`(Top) → ESP RainMaker Config`** in `menuconfig`.
* **Failed Provisioning / Duplicate Device:** Reboot the devkit and retry; remove previously registered devkits from the RainMaker app before re-adding them.

---

## 7. Suggested Enhancements

* **Connection Status LED (Plug):** Use the `ESP32-C3` LED to indicate MQTT connected/disconnected events.
* **Local Control REST API:** Expose `PUT /state?value=ON|OFF|TOGGLE` on the plug's local HTTP server (`_esp_local_ctrl._tcp` via mDNS) and discover/call it from the multisensor's physical buttons.
* **Alternative Local Mesh Protocols:** Explore **ESP-NOW**, **ESP-WIFI-MESH**, **ESP-BLE-MESH**, or **OpenThread** for direct device-to-device networking.
