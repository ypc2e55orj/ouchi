#include "support/sample_home.h"

#include <algorithm>
#include <gtest/gtest.h>

namespace ouchi {

// 冷房の設定温度が暖房でも使える場合は、切り替え後も同じ温度を保つ
TEST(AirconModeChange, KeepsSupportedHeatingTemperature) {
    auto home = sampleHome();
    auto const& modes = home.appliances.at(0).modes;
    auto warm = std::ranges::find(modes, L"warm", &AirconMode::name);
    ASSERT_NE(warm, modes.end());

    AirconSettings previous;
    previous.mode = L"cool";
    previous.temperature = L"24";
    auto settings = settingsForMode(*warm, previous);

    EXPECT_EQ(settings.temperature, previous.temperature);
}

} // namespace ouchi
