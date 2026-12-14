#include "support/dashboard_test.h"

namespace ouchi {

// ヘッダーのアイコンを配置すると、幅と高さがともに0を超える
TEST_F(DashboardTest, DisplaysHeaderIcon) {
    arrange(1040, 790);

    auto icon = control<controls::Grid>(L"AppIcon").Children().GetAt(0).as<controls::Viewbox>();
    EXPECT_GT(icon.ActualWidth(), 0.0);
    EXPECT_GT(icon.ActualHeight(), 0.0);
}

} // namespace ouchi
