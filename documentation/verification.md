# Software verification

PlatformIO Core 6.2.0 and ESP-IDF 5.2.1 were used on Windows for the following checks.

| Command | Result |
|---|---|
| `pio test -e native` | 9 of 9 tests passed |
| `pio check -e plug -e sensor` | Both targets passed, no defects reported |
| `pio run -e plug -e sensor` | Both firmware targets built successfully |

The final build used approximately 76.8% of the plug application slot and 78.1% of the sensor slot. The RainMaker dependency warned that HTTP OTA resumption requires ESP-IDF 5.5 or newer. OTA resumption was not tested.

Cppcheck suppresses the preprocessor warning from the third party `esp_idf_lib_helpers.h` version guard. Native tests cover conversion and threshold logic. Physical relay behavior, cloud control, Alexa and OTA require separate demonstrations.

Run the commands again from the project root. Run checks and builds sequentially because they share PlatformIO build files.
