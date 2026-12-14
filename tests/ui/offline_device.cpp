#include "support/dashboard_test.h"

namespace ouchi {

// オフラインのRemoを選ぶと、登録済みの家電は表示されるが操作は送れない
TEST_F(DashboardTest, ShowsOfflineDeviceWithoutAllowingCommands) {
    showRemotes();
    selectDevice(1);

    EXPECT_EQ(control<controls::StackPanel>(L"Left").Children().Size(), 1u);
    EXPECT_EQ(control<controls::StackPanel>(L"Right").Children().Size(), 0u);
    EXPECT_EQ(control<controls::TextBlock>(L"Offline").Visibility(), xaml::Visibility::Visible);
    EXPECT_FALSE(canSend(2));
}

} // namespace ouchi
