#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// 冷房の設定上限が24°Cの機種で28°Cを指定するとエラーになる
TEST(AirconRequest, RejectsOutOfRangeTemperature) {
    auto home = sampleHome();
    auto const& aircon = home.appliances.at(0);
    ASSERT_TRUE(aircon.lastSettings.has_value());

    auto settings = *aircon.lastSettings;
    settings.temperature = L"28";

    EXPECT_THROW(airconRequest(aircon, settings), Error);
}

} // namespace ouchi
