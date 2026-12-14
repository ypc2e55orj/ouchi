#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>

namespace ouchi {

// テーマを変更しても、設定画面に入力したトークンは保持される
TEST_F(DashboardTest, PreservesTokenInputAcrossThemes) {
    arrange(1040, 790);
    auto form = control<controls::Grid>(L"Setup").Children().GetAt(0).as<controls::Grid>();
    auto field = form.FindName(L"TokenField").as<controls::Grid>();
    auto input = field.Children().GetAt(0).as<controls::PasswordBox>();
    input.Password(L"test-input");

    control<controls::ComboBox>(L"ThemePicker").SelectedIndex(2);
    arrange(1040, 790);

    EXPECT_STREQ(input.Password().c_str(), L"test-input");
    EXPECT_EQ(dashboard->root.ActualTheme(), xaml::ElementTheme::Dark);
    EXPECT_EQ(input.ActualTheme(), xaml::ElementTheme::Dark);
}

} // namespace ouchi
