#include "support/dashboard_test.h"

namespace ouchi {

// 前回の設定がある場合も、エアコンの見出しの右端には何も表示しない
TEST_F(DashboardTest, OmitsPreviousSettingsFromClimateHeading) {
    showRemotes();
    auto panel = showMode(L"warm");
    auto heading = panel.FindName(L"Heading").as<controls::Grid>();
    auto header = heading.Children().GetAt(0).as<controls::Grid>();

    for (auto const& child : header.Children()) {
        EXPECT_NE(controls::Grid::GetColumn(child.as<xaml::FrameworkElement>()), 2);
    }
}

} // namespace ouchi
