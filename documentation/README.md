# Project documentation

See the [Smart Home guide](smart-home-guide.md) for architecture, wiring, PlatformIO commands, and RainMaker setup.

## Hardware photos

![Two boards and OLED](screenshots/assembly-overview.jpg)

Two USB powered ESP32 boards share a breadboard with the sensor modules and OLED.

![OLED reading](screenshots/oled-reading.jpg)

The OLED displays time, temperature and light intensity. This photo shows approximately 29.6 °C and 3% light.

![Relay and boards](screenshots/relay-and-boards.jpg)

The prototype includes a two-channel relay module with 5 V relay coils. The photo alone does not establish input compatibility or pin connections.

![Assembly wiring](screenshots/assembly-wiring.jpg)

Another view of the breadboard wiring, sensor modules and display. See the [pin mapping](../docs/hardware.md) for intended connections.

## Videos

- [Board overview](videos/board-overview.mp4) shows the two boards and a hand operating the plug board near its indicator.
- [Smart Home demo](videos/smart-home-demo.mp4) shows the relay module, OLED and a phone near the prototype. The phone briefly displays an Alexa listening screen. Later views show the phone near the sensor and the OLED. The clip alone does not verify a successful cloud command or OTA update.

[Lab report](../LAB_REPORT.md) · [Software verification](verification.md)
