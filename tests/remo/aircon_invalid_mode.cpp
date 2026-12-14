#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// エアコンが対応していない運転モードを指定すると、送信内容の作成時にエラーになる
TEST(AirconRequest, RejectsUnsupportedMode) {
    auto home = sampleHome();
    auto const& aircon = home.appliances.at(0);
    ASSERT_TRUE(aircon.lastSettings.has_value());

    auto settings = *aircon.lastSettings;
    settings.mode = L"unknown";

    EXPECT_THROW(airconRequest(aircon, settings), Error);
}

} // namespace ouchi
