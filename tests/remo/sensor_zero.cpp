#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// 室温が0°Cで明るさが0のとき、どちらも測定値として保持する
TEST(HomeResponse, PreservesZeroSensorValues) {
    auto home = sampleHome();
    auto const& device = home.devices.at(0);

    ASSERT_TRUE(device.temperature.has_value());
    ASSERT_TRUE(device.light.has_value());
    EXPECT_EQ(*device.temperature, 0.0);
    EXPECT_EQ(*device.light, 0.0);
}

} // namespace ouchi
