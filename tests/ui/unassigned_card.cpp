#include "support/dashboard_test.h"

namespace ouchi {

// 「その他の家電」を選ぶと、Remoに関連付けられていない家電が表示される
TEST_F(DashboardTest, DisplaysUnassignedAppliance) {
    showRemotes();
    selectDevice(2);

    EXPECT_EQ(control<controls::StackPanel>(L"Left").Children().Size(), 1u);
    EXPECT_EQ(control<controls::StackPanel>(L"Right").Children().Size(), 0u);
}

} // namespace ouchi
