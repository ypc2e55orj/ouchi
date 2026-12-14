#include "support/dashboard_test.h"

namespace ouchi {

// 温度を指定できない除湿では、温度を上げるボタンと下げるボタンが両方とも無効になる
TEST_F(DashboardTest, DisablesTemperatureButtonsInDryMode) {
    showRemotes();
    auto panel = showMode(L"dry");

    EXPECT_FALSE(panel.FindName(L"Plus").as<controls::Button>().IsEnabled());
    EXPECT_FALSE(panel.FindName(L"Minus").as<controls::Button>().IsEnabled());
}

} // namespace ouchi
