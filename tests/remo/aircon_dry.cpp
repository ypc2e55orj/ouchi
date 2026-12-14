#include "support/sample_home.h"

#include <algorithm>
#include <gtest/gtest.h>

namespace ouchi {

// 冷房から除湿に切り替えると、除湿で指定できない温度、風量、風向の設定値が空文字列になる
TEST(AirconModeChange, ClearsUnsupportedDrySettings) {
    auto home = sampleHome();
    auto const& aircon = home.appliances.at(0);
    auto dry = std::ranges::find(aircon.modes, L"dry", &AirconMode::name);
    ASSERT_NE(dry, aircon.modes.end());
    ASSERT_TRUE(aircon.lastSettings.has_value());

    auto settings = settingsForMode(*dry, *aircon.lastSettings);

    EXPECT_TRUE(settings.temperature.empty());
    EXPECT_TRUE(settings.volume.empty());
    EXPECT_TRUE(settings.vertical.empty());
    EXPECT_TRUE(settings.horizontal.empty());
}

} // namespace ouchi
