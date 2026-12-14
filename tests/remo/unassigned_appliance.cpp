#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// APIの応答にRemoの情報がない家電を「その他の家電」に分類する
TEST(HomeResponse, GroupsAppliancesWithoutADevice) {
    auto home = sampleHome();

    ASSERT_EQ(home.devices.size(), 3u);
    ASSERT_EQ(home.appliances.size(), 4u);
    EXPECT_EQ(home.devices.back().id, home.appliances.back().deviceId);
    EXPECT_EQ(home.devices.back().name, L"その他の家電");
}

} // namespace ouchi
