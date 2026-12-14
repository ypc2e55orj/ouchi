#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// 前回の停止操作を読み取り、温度や風向を保ったまま停止用の送信内容を組み立てる
TEST(AirconRequest, SendsPreviousPowerOffSettings) {
    auto home = sampleHome();
    auto const& aircon = home.appliances.at(0);
    ASSERT_TRUE(aircon.lastSettings.has_value());
    ASSERT_TRUE(aircon.lastSettings->powerOff);

    auto request = airconRequest(aircon, *aircon.lastSettings);

    EXPECT_EQ(request.path, L"/1/appliances/1/aircon_settings");
    ASSERT_TRUE(request.body.has_value());
    EXPECT_EQ(*request.body, "operation_mode=cool&temperature=23.5&temperature_unit=c&air_volume=1"
                             "&air_direction=swing&air_direction_h=2&button=power-off");
}

} // namespace ouchi
