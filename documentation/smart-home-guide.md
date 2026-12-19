# Smart Home Guide

This project uses two ESP32 DevKit v1 boards. The Smart Plug switches a relay from its BOOT button or through ESP RainMaker. The Multisensor displays temperature and ambient light on an SSD1306 OLED and reports both readings to RainMaker. Alexa can control the plug after account linking and device discovery.

The book’s Chapter 9 uses an ESP32-C3 DevKitM-1 and an ESP32-S3 Box Lite with a built-in display. This adaptation targets the classic ESP32 with PlatformIO’s `esp32dev` board definition and uses an external I²C OLED. [Packt Chapter 9 source](https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch9)

## System architecture

```mermaid
flowchart LR
    Sensors["BMP280/BME280 and TSL2561"] --> Sensor["ESP32 Multisensor"]
    Sensor --> OLED["SSD1306 OLED"]
    Sensor -->|"Temperature and light"| Cloud["ESP RainMaker"]
    Plug["ESP32 Smart Plug"] <-->|"Power commands and state"| Cloud
    Button["BOOT button"] --> Plug
    Plug --> Relay["Relay and status LED"]
    Cloud <-->|"Monitoring and control"| App["RainMaker mobile app"]
    Alexa["Amazon Alexa"] -->|"Voice commands"| Cloud
```

Both firmware targets register OTA, reboot, Wi-Fi reset, factory reset, schedules, and scenes. The RainMaker cloud evaluates automations between the two nodes. This project's provisioning uses BLE and a QR code on the serial monitor. SoftAP, ESP Insights diagnostics, and Local Control require separate configuration. [RainMaker standard services](https://docs.rainmaker.espressif.com/docs/dev/firmware/firmware-faq/standard-services/supported-standard-services/)

## Hardware and wiring

Use two ESP32 DevKit v1 boards, a relay module with a 3.3 V compatible control input, a BMP280 or BME280 breakout, a TSL2561 breakout, an SSD1306 OLED, a breadboard, and jumper wires.

| Node | Peripheral | Signal | ESP32 connection |
|---|---|---|---|
| Plug | Relay module | IN or IN1 | GPIO19, active LOW |
| Plug | Relay module | VCC and GND | Supply rated for the module and ground |
| Plug | Onboard BOOT button | Button | GPIO0 |
| Plug | Status LED, where fitted | LED | GPIO2 |
| Multisensor | Temperature sensor, TSL2561 and OLED | SDA | GPIO21 |
| Multisensor | Temperature sensor, TSL2561 and OLED | SCL | GPIO22 |
| Multisensor | Temperature sensor, TSL2561 and OLED | VCC and GND | 3V3 and GND |
| Multisensor | BMP280/BME280 | SDO | GND selects `0x76` |

The TSL2561 uses address `0x39` and the OLED uses `0x3C`. The firmware drives one relay input. The prototype photos show a two channel module with 5 V relay coils. Check the actual module’s supply and logic input ratings before applying power. Use a low voltage demonstration load. [Wiring guide](../docs/hardware.md) · [Prototype photos and videos](README.md)

## Firmware layout

| Area | Implementation |
|---|---|
| Shared network setup | [`Network`](../src/common/network.cpp) initializes NVS, recovers from the supported NVS initialization errors, calls `app_wifi_init()`, and starts provisioning with `POP_TYPE_RANDOM`. |
| Shared RainMaker services | [`RainMakerNode`](../src/common/rainmaker_node.cpp) creates the node and enables OTA, the system service, schedules, and scenes. |
| Smart Plug | [`src/plug/`](../src/plug/) implements relay and button handling. The `esp.device.plug` device exposes `power` as its primary parameter. |
| Multisensor | [`src/sensor/`](../src/sensor/) reads both I²C sensors and updates the OLED. The `esp.device.sensor` device exposes `temperature` and `light-intensity`. |
| Dependencies | [`src/idf_component.yml`](../src/idf_component.yml) declares RainMaker and the esp-idf-lib sensor components. [`dependencies.lock`](../dependencies.lock) records the resolved versions. |

The shared network and node implementations serve the same roles as the book’s `AppDriver` and `AppNode`. PlatformIO selects the plug or sensor firmware through CMake. The sensor samples once a second, passes the latest valid reading to the OLED through a one-slot FreeRTOS queue, and reports periodically to RainMaker every ten seconds. Crossing the 20% light threshold triggers an earlier report while connected.

## Build and provision

Run these commands in the repository root. Each PlatformIO command should finish before starting the next.

```powershell
pio test -e native
pio check -e plug -e sensor
pio run -e plug -e sensor
pio device list
```

Follow the upload commands in the [README](../README.md#flash) and select each board’s actual serial port. Open its monitor at 115200 baud and provision one board at a time. In the RainMaker app, scan the serial QR or choose **Bluetooth** and enter the proof of possession if prompted. Join a 2.4 GHz Wi-Fi network. To clear the plug’s saved Wi-Fi settings, hold **BOOT** for five seconds after startup, then release. [RainMaker device setup](https://docs.rainmaker.espressif.com/docs/dev/phone-app/home-app/home-app-device-setup/)

## RainMaker and Alexa demo

| Feature | Example setup | What to observe |
|---|---|---|
| Manual control | Set Plug → Power to ON, then OFF | The relay and status LED follow the app. |
| Sensor readings | Cover the TSL2561, then illuminate it with a phone flashlight | The OLED and app show the light level change. |
| Automation | `Smart Light Control` using Sensor → Light Intensity `> 20`, then Plug → Power OFF | Start with the plug ON and the reading at or below 20%. Raise the reading above 20% and observe the plug switch OFF. |
| Schedule | `Evening Plug` sets Plug → Power ON at 6:00 PM daily | For a quick demo, choose a time a few minutes ahead. |
| Scene | `All Off` sets Plug → Power OFF | Activate the scene and observe the plug switch OFF. |
| Alexa | Link the ESP RainMaker skill with the RainMaker account and discover devices | Ask Alexa to turn the plug ON and OFF using its discovered name. |

Use **Settings → Voice Services → Amazon Alexa** in the RainMaker app, or enable the ESP RainMaker skill from Alexa’s **Skills & Games**. [Voice assistant guide](https://docs.rainmaker.espressif.com/docs/dev/firmware/fw_usage_guides/voice-assistant-usage/) · [RainMaker automation guide](https://docs.rainmaker.espressif.com/docs/dev/phone-app/home-app/home-app-automation/)

See [software verification](verification.md) for build and test results and the [lab report](../LAB_REPORT.md) for the hardware evidence and outstanding demonstration checks.

## References

- [Chapter 9 reference build notes](../docs/Lab_5-documentation.md)
- [ESP RainMaker platform](https://rainmaker.espressif.com/)
- [ESP RainMaker dashboard](https://dashboard.rainmaker.espressif.com/)
- [ESP RainMaker SDK](https://github.com/espressif/esp-rainmaker)
- [RainMaker standard device and parameter types](https://docs.rainmaker.espressif.com/docs/dev/firmware/fw_usage_guides/custom-types-standard-types/)
- [RainMaker Local Control Service](https://docs.rainmaker.espressif.com/docs/dev/firmware/fw_usage_guides/local-control-usage/)
- [esp-idf-lib sensor drivers](https://github.com/UncleRus/esp-idf-lib)
