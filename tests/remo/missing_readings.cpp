#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// オフラインのRemoで室温を取得できない場合も、接続状態は読み取れる
TEST(HomeResponse, DistinguishesMissingReadingsFromOfflineStatus) {
    auto home = sampleHome();
    auto const& device = home.devices.at(1);

    EXPECT_FALSE(device.temperature.has_value());
    ASSERT_TRUE(device.online.has_value());
    EXPECT_FALSE(*device.online);
}

} // namespace ouchi
