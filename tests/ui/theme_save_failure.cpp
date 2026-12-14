#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>

namespace ouchi {

// テーマを保存できない場合も選んだ配色を維持し、保存に失敗したことを通知する
TEST_F(DashboardTest, ReportsThemeSaveFailureWithoutRevertingSelection) {
    dashboard->saveTheme = [](xaml::ElementTheme) { return false; };
    auto picker = control<controls::ComboBox>(L"ThemePicker");
    picker.SelectedIndex(2);

    EXPECT_EQ(picker.SelectedIndex(), 2);
    EXPECT_EQ(dashboard->root.RequestedTheme(), xaml::ElementTheme::Dark);
    EXPECT_EQ(control<controls::Border>(L"Notice").Visibility(), xaml::Visibility::Visible);
    auto message = control<controls::TextBlock>(L"Message").Text();
    EXPECT_NE(std::wstring_view(message).find(L"テーマを保存できませんでした"), std::wstring_view::npos);
}

} // namespace ouchi
