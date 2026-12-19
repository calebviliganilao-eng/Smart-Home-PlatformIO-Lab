# Smart Home Lab Report

## 1. Objective

Build two ESP32 devices that exchange state through ESP RainMaker. The plug controls a low voltage demonstration load. The sensor displays temperature and light intensity locally and reports them to RainMaker.

See the [Smart Home guide](documentation/smart-home-guide.md) for the system diagram, DevKit v1 pinout, firmware layout, and RainMaker and Alexa setup.

## 2. Requirements and implementation

| Chapter 9 feature | Implementation | Evidence |
|---|---|---|
| Plug control | Relay, button, RainMaker power parameter | Assembly and button handling shown in demo |
| Sensor display | Temperature and TSL2561 light data on SSD1306 | OLED photo shows readings |
| Remote monitoring | RainMaker sensor parameters | App screenshot pending |
| OTA | RainMaker OTA service and dual application slots | End to end update pending |
| Automation | Light intensity event controls plug power | Demo shows phone near sensor; rule execution needs app evidence |
| Alexa | RainMaker skill account linking | Alexa listening screen visible; successful command needs confirmation |

The chapter uses an ESP32-C3 and an ESP32-S3 Box Lite. This adaptation uses two generic ESP32 boards and an SSD1306. It does not reproduce the Box Lite graphical interface.

If the assessment is BCA152 Project 3, this chapter adaptation does not meet its four-node requirement. That brief also requires DHT22, PIR and LDR sensors per room, a living-room servo, InfluxDB, Grafana, MQTT command handling, and a five-minute integrated demonstration. Confirm the applicable brief before submission.

## 3. Hardware and wiring

See [wiring](docs/hardware.md). Keep the demonstration load at low voltage. Confirm the relay input polarity and supply rating before connecting it.

The [hardware evidence](documentation/README.md) shows two ESP32 boards, a two-channel relay module, sensor breakouts and an OLED. The photographed relay coils are marked 5 V. Confirm the module's input requirements before connecting it to 3.3 V GPIO.

## 4. Firmware design

The plug serializes button and cloud commands through a FreeRTOS queue. The sensor samples the I2C devices once per second, updates the display through a one-slot queue, and reports readings periodically. Light threshold transitions are reported promptly. Shared I2C access is protected by a mutex.

## 5. Verification

Run from the project root.

~~~powershell
pio test -e native
pio check -e plug -e sensor
pio run -e plug -e sensor
~~~

Native tests cover light conversion, saturation, threshold behavior, and overflow. Static analysis checks the project source. Firmware builds verify compilation and flash size. Record the actual results in [verification](documentation/verification.md).

The native tests passed 9 of 9, both Cppcheck targets passed, and both firmware targets built successfully. These results cover software verification.

### Hardware evidence

![OLED showing time, temperature and light](documentation/screenshots/oled-reading.jpg)

The display shows about 29.6 °C and 3% light. The [overview photo](documentation/screenshots/assembly-overview.jpg) and [relay photo](documentation/screenshots/relay-and-boards.jpg) show the assembled prototype. The [demo video](documentation/videos/smart-home-demo.mp4) includes the phone near the sensor and an Alexa listening screen. Capture RainMaker rule and device state screenshots to establish the cloud result.

## 6. Demonstration procedure

1. Provision each board separately and verify both appear online.
2. Toggle the plug from RainMaker and the physical button.
3. Cover and illuminate the light sensor. Check the OLED and app readings.
4. Enable the light automation and observe the relay change.
5. Test a schedule, a scene, and Alexa voice control.
6. Capture screenshots and video in the documentation folder. Record any OTA test separately.

## 7. Limitations

Hardware, cloud automation, Alexa, and a live OTA update require manual validation. A cloud rule depends on network availability. The light percentage uses a fixed scale and may need calibration for the room.

## 8. Conclusion

The firmware implements the two node design and exposes the required RainMaker services. Final acceptance depends on the hardware and cloud evidence in the demonstration.

## 9. References

- Developing IoT Projects with ESP32, 2nd Edition, Chapter 9.
- [Original reference repository](https://github.com/michelouieacompanado-prog/esp32-smart-home)
- [ESP-IDF documentation](https://docs.espressif.com/projects/esp-idf/)
- [ESP RainMaker documentation](https://docs.rainmaker.espressif.com/)
