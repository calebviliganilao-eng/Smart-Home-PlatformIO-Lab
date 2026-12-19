// Implementation of thread-safe I2C bus driver using FreeRTOS mutex.

#include "sensor/i2c_bus.hpp"
#include "sensor/config.hpp"

#include "esp_log.h"
#include "i2cdev.h"

namespace app::sensor {

namespace {
constexpr const char* kTag = "i2c_bus";
} // namespace

I2cBus::I2cBus()
    : m_mutex(nullptr),
      m_port(kI2cPort),
      m_initialized(false) {
}

I2cBus::~I2cBus() {
    if (m_mutex != nullptr) {
        vSemaphoreDelete(m_mutex);
    }
}

esp_err_t I2cBus::init() {
    if (m_initialized) {
        return ESP_OK;
    }

    m_mutex = xSemaphoreCreateMutex();
    if (m_mutex == nullptr) {
        ESP_LOGE(kTag, "Failed to create I2C bus mutex");
        return ESP_ERR_NO_MEM;
    }

    // NOTE: the I2C driver itself is installed lazily by the i2cdev library
    // (used by the BMP280/TSL2561/OLED drivers). Installing it here as well
    // makes i2cdev fail with "i2c driver install error".
    esp_err_t err = i2cdev_init();
    if (err != ESP_OK) {
        ESP_LOGE(kTag, "Failed to initialize i2cdev library: %s", esp_err_to_name(err));
        return err;
    }

    i2c_dev_t device{};
    device.port = m_port;
    device.cfg.sda_io_num = kI2cSdaGpio;
    device.cfg.scl_io_num = kI2cSclGpio;
    device.cfg.master.clk_speed = kI2cClockSpeedHz;
    device.cfg.sda_pullup_en = GPIO_PULLUP_ENABLE;
    device.cfg.scl_pullup_en = GPIO_PULLUP_ENABLE;
    constexpr uint8_t addresses[] = {0x3C, 0x3D, 0x76, 0x77, 0x29, 0x39, 0x49};
    uint8_t found = 0;
    for (uint8_t address : addresses) {
        device.addr = address;
        if (i2c_dev_probe(&device, I2C_DEV_WRITE) == ESP_OK) {
            ESP_LOGI(kTag, "I2C device found at 0x%02X", address);
            ++found;
        }
    }
    ESP_LOGI(kTag, "I2C scan: %u devices, SDA=%d SCL=%d (line levels %d/%d)",
             found, kI2cSdaGpio, kI2cSclGpio,
             gpio_get_level(kI2cSdaGpio), gpio_get_level(kI2cSclGpio));

    m_initialized = true;
    ESP_LOGI(kTag, "I2C bus initialized successfully on SDA=%d, SCL=%d", kI2cSdaGpio, kI2cSclGpio);
    return ESP_OK;
}

bool I2cBus::lock(TickType_t timeoutTicks) {
    if (m_mutex == nullptr) {
        return false;
    }
    return (xSemaphoreTake(m_mutex, timeoutTicks) == pdTRUE);
}

void I2cBus::unlock() {
    if (m_mutex != nullptr) {
        xSemaphoreGive(m_mutex);
    }
}

SemaphoreHandle_t I2cBus::getMutex() const {
    return m_mutex;
}

i2c_port_t I2cBus::getPort() const {
    return m_port;
}

} // namespace app::sensor
