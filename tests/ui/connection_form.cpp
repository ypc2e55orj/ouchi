#include "support/dashboard_test.h"

namespace ouchi {

// 起動時に設定画面が表示され、トークン入力欄の幅が200有効ピクセルを超える
TEST_F(DashboardTest, ShowsConnectionFormAtStartup) {
    arrange(1040, 790);

    auto setup = control<controls::Grid>(L"Setup");
    EXPECT_EQ(control<controls::StackPanel>(L"Settings").Visibility(), xaml::Visibility::Visible);

    auto form = setup.Children().GetAt(0).as<controls::Grid>();
    auto field = form.FindName(L"TokenField").as<controls::Grid>();
    auto input = field.Children().GetAt(0).as<controls::PasswordBox>();
    EXPECT_GT(input.ActualWidth(), 200.0);
}

} // namespace ouchi
