# Software design

## Targets

PlatformIO selects the plug or sensor source through the DEVICE CMake setting. Shared network and RainMaker code lives in src/common and include/common.

## Plug

The button interrupt starts a debounce timer. A short press queues a toggle. A five second hold followed by release queues a Wi-Fi reset. The plug task processes button and RainMaker commands through one queue and updates the relay and LED.

## Sensor

The sampling task reads the temperature and light sensors on the shared I2C bus. A mutex protects bus access. The latest valid reading overwrites a one-slot queue for the display task. The display refreshes once per second. The cloud report interval is 10 seconds, with light threshold changes reported sooner.

## Cloud

Both targets initialize RainMaker and enable OTA, system service, schedules, and scenes. The RainMaker cloud runs cross-device automation. Provisioning and voice linking require the phone apps.
