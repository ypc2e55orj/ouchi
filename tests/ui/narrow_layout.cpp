#include "support/dashboard_test.h"

namespace ouchi {

// ウィンドウの幅を縮めると、右列の家電が左列の下に配置される
TEST_F(DashboardTest, StacksCardsWhenWindowNarrows) {
    showRemotes();
    arrange(1040, 790);
    arrange(480, 600);

    auto right = control<controls::StackPanel>(L"Right");
    EXPECT_EQ(controls::Grid::GetRow(right), 1);
    EXPECT_EQ(controls::Grid::GetColumn(right), 0);
}

} // namespace ouchi
