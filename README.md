# ESP32 Smart Home

Two ESP32 DevKit v1 boards run ESP-IDF firmware for a smart plug and a multisensor. The project adapts Chapter 9 for PlatformIO and an external SSD1306 OLED, with ESP RainMaker for remote monitoring and control and Amazon Alexa for voice control.

## Features

- Plug: relay and status LED, physical button, RainMaker power control, and a five second button hold to reset Wi-Fi.
- Sensor: temperature and light readings, an OLED dashboard, and RainMaker reporting.
- RainMaker: OTA support, system service, schedules, scenes, and cloud automation support.

## Hardware

The checked configuration targets ESP32 Dev Module boards with 4 MB flash. See [wiring](docs/hardware.md). ESP32-S3 and ESP32-C3 boards require different targets and pin assignments.

## Build and verify

Install PlatformIO Core and a host C++ compiler for native tests. Run from this directory.

~~~powershell
pio test -e native
pio check -e plug -e sensor
pio run -e plug -e sensor
~~~

## Flash

Identify the port for each board first. Replace COM8 and COM9 with the actual ports.

~~~powershell
pio device list
pio run -e plug -t upload --upload-port COM8
pio device monitor -p COM8 -b 115200
~~~

Exit the monitor with Ctrl+C before uploading the sensor.

~~~powershell
pio run -e sensor -t upload --upload-port COM9
pio device monitor -p COM9 -b 115200
~~~

Provision each board separately in the ESP RainMaker app. The QR appears in the serial monitor when provisioning starts. Use the app's Bluetooth option if needed.

## RainMaker setup

Create an automation with Sensor > light-intensity > 20 as the event and Plug > Power OFF as the action. Add a second rule for Power ON at a lower threshold if desired. Configure schedules and scenes in RainMaker. Link the ESP RainMaker skill in the Alexa app and discover devices.

## Documentation

- [Smart Home guide](documentation/smart-home-guide.md)
- [Lab report and requirement mapping](LAB_REPORT.md)
- [Software design](docs/design.md)
- [Wiring and safety](docs/hardware.md)
- [Demo video and screenshots](documentation/README.md)

Software tests do not verify physical wiring, cloud account linking, or an OTA update. Record those results during the hardware demonstration.

## Attribution

Adapted from [michelouieacompanado-prog/esp32-smart-home](https://github.com/michelouieacompanado-prog/esp32-smart-home) and the Chapter 9 project in [Developing IoT Projects with ESP32, 2nd Edition](https://github.com/PacktPublishing/Developing-IoT-Projects-with-ESP32-2nd-edition/tree/main/ch9). The source repository credits the original authors. This repository contains an attributed snapshot and subsequent changes. ESP-IDF components are fetched by the component manager and retain their respective licenses.

The source repository credits Miche Louie B. Acompañado, Shyane Novelle R. Canayan, and Emmery Mendoza.
