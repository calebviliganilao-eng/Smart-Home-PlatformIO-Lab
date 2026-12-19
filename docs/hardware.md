# Hardware and wiring

The default configuration targets two generic ESP32 Dev Module boards with 4 MB flash. Disconnect power while wiring. GPIO assignments below apply to the classic ESP32, not the ESP32-S3 or C3.

See the [wiring diagram](../full-wiring.svg) for the WROOM-32 layout. Confirm the relay supply rating on the actual module before connecting VCC.

## Plug

| ESP32 | Connection |
|---|---|
| GPIO19 | Relay IN |
| GPIO2 | Status LED, if fitted |
| GPIO0 | Onboard BOOT button |
| GND | Relay GND |
| Supply | Relay VCC, as rated by the module |

The firmware assumes an active LOW relay input. Verify the module accepts 3.3 V logic. Never apply 5 V to a GPIO. For an initial test, leave the relay contacts disconnected. Use only a low voltage demonstration load. Mains wiring requires a suitably rated enclosed assembly and qualified supervision.

## Sensor

| ESP32 | Temperature sensor | TSL2561 | SSD1306 |
|---|---|---|---|
| GPIO21 | SDA | SDA | SDA |
| GPIO22 | SCL | SCL | SCL |
| 3V3 | VCC | VCC | VCC |
| GND | GND | GND | GND |

The configured I2C addresses are 0x76 for BMP280/BME280, 0x39 for TSL2561, and 0x3C for SSD1306. Ground the temperature sensor SDO for 0x76. Set CS/CSB high for I2C where required. Check the breakout labels and pull-ups before powering the bus.
