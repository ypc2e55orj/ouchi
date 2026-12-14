#include "support/dashboard_test.h"

namespace ouchi {

// 選択中のRemoに登録された家電だけに操作を送れる
TEST_F(DashboardTest, AllowsCommandsOnlyForSelectedDevice) {
    auto home = sampleHome();
    home.devices.at(1).online = true;
    showRemotes(std::move(home));

    EXPECT_TRUE(canSend(0));
    EXPECT_FALSE(canSend(2));

    selectDevice(1);

    EXPECT_FALSE(canSend(0));
    EXPECT_TRUE(canSend(2));
}

} // namespace ouchi
