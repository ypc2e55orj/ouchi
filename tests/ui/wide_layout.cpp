#include "support/dashboard_test.h"

namespace ouchi {

// ウィンドウが広いときは、家電のカードが左右に1枚ずつ並ぶ
TEST_F(DashboardTest, ArrangesCardsInTwoColumns) {
    showRemotes();
    arrange(1040, 790);

    auto left = control<controls::StackPanel>(L"Left");
    auto right = control<controls::StackPanel>(L"Right");
    EXPECT_EQ(left.Children().Size(), 1u);
    EXPECT_EQ(right.Children().Size(), 1u);
    EXPECT_GT(left.ActualWidth(), 360.0);
    EXPECT_GT(right.ActualWidth(), 360.0);
}

} // namespace ouchi
