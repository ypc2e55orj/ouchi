#include "support/sample_home.h"

#include <algorithm>
#include <gtest/gtest.h>

namespace ouchi {

// APIの応答から冷房、暖房、除湿の3種類の運転モードを読み取る
TEST(HomeResponse, ReadsAllAirconModes) {
    auto home = sampleHome();
    auto const& modes = home.appliances.at(0).modes;

    EXPECT_EQ(modes.size(), 3u);
    EXPECT_NE(std::ranges::find(modes, L"cool", &AirconMode::name), modes.end());
    EXPECT_NE(std::ranges::find(modes, L"warm", &AirconMode::name), modes.end());
    EXPECT_NE(std::ranges::find(modes, L"dry", &AirconMode::name), modes.end());
}

} // namespace ouchi
