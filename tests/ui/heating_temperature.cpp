#include "support/dashboard_test.h"

namespace ouchi {

// 冷房の23.5°Cを暖房に引き継げない場合は、暖房の候補の中央にある25°Cを表示する
TEST_F(DashboardTest, DisplaysDefaultHeatingTemperature) {
    showRemotes();
    auto panel = showMode(L"warm");

    auto value = panel.FindName(L"Value").as<controls::TextBlock>();
    EXPECT_STREQ(value.Text().c_str(), L"25");
}

} // namespace ouchi
