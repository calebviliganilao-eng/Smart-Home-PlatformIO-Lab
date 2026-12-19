// Unity native unit tests for sensor conversion logic.

#include <unity.h>
#include "sensor/logic.hpp"

void setUp() {
}

void tearDown() {
}

void testLuxToLightIntensityZero() {
    TEST_ASSERT_EQUAL_UINT8(0, app::sensor::luxToLightIntensity(0, 2048));
}

void testLuxToLightIntensityMidpoint() {
    TEST_ASSERT_EQUAL_UINT8(50, app::sensor::luxToLightIntensity(1024, 2048));
}

void testLuxToLightIntensityFullScale() {
    TEST_ASSERT_EQUAL_UINT8(100, app::sensor::luxToLightIntensity(2048, 2048));
}

void testLuxToLightIntensitySaturation() {
    TEST_ASSERT_EQUAL_UINT8(100, app::sensor::luxToLightIntensity(3000, 2048));
    TEST_ASSERT_EQUAL_UINT8(100, app::sensor::luxToLightIntensity(65535, 2048));
}

void testLuxToLightIntensityQuarterScale() {
    TEST_ASSERT_EQUAL_UINT8(25, app::sensor::luxToLightIntensity(512, 2048));
}

void testLuxToLightIntensityCustomMaxLux() {
    TEST_ASSERT_EQUAL_UINT8(50, app::sensor::luxToLightIntensity(500, 1000));
    TEST_ASSERT_EQUAL_UINT8(100, app::sensor::luxToLightIntensity(1000, 1000));
    TEST_ASSERT_EQUAL_UINT8(100, app::sensor::luxToLightIntensity(1500, 1000));
}

void testLuxToLightIntensityZeroMaxLuxProtection() {
    TEST_ASSERT_EQUAL_UINT8(0, app::sensor::luxToLightIntensity(100, 0));
}

void testAutomationThreshold() {
    TEST_ASSERT_EQUAL_UINT8(20, app::sensor::luxToLightIntensity(430));
    TEST_ASSERT_EQUAL_UINT8(21, app::sensor::luxToLightIntensity(431));
    TEST_ASSERT_FALSE(app::sensor::isLightDetected(20, 20));
    TEST_ASSERT_TRUE(app::sensor::isLightDetected(21, 20));
}

void testLargeLuxDoesNotOverflow() {
    TEST_ASSERT_EQUAL_UINT8(99, app::sensor::luxToLightIntensity(UINT32_MAX - 1, UINT32_MAX));
    TEST_ASSERT_EQUAL_UINT8(100, app::sensor::luxToLightIntensity(UINT32_MAX, UINT32_MAX));
}

int main(int argc, char** argv) {
    UNITY_BEGIN();
    RUN_TEST(testLuxToLightIntensityZero);
    RUN_TEST(testLuxToLightIntensityMidpoint);
    RUN_TEST(testLuxToLightIntensityFullScale);
    RUN_TEST(testLuxToLightIntensitySaturation);
    RUN_TEST(testLuxToLightIntensityQuarterScale);
    RUN_TEST(testLuxToLightIntensityCustomMaxLux);
    RUN_TEST(testLuxToLightIntensityZeroMaxLuxProtection);
    RUN_TEST(testAutomationThreshold);
    RUN_TEST(testLargeLuxDoesNotOverflow);
    return UNITY_END();
}
