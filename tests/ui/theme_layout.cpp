#include "support/dashboard_test.h"

namespace ouchi {

// 幅の狭い設定画面でも、テーマのアイコンと選択欄が別々の列に収まる
TEST_F(DashboardTest, KeepsThemePickerInsideSettings) {
    showRemotes();
    showSettings();
    auto row = control<controls::Grid>(L"ThemeRow");
    auto icon = control<controls::FontIcon>(L"ThemeIcon");
    auto picker = control<controls::ComboBox>(L"ThemePicker");

    for (float width : {470.f, 1040.f}) {
        arrange(width, 790);
        EXPECT_GT(icon.ActualWidth(), 0);
        EXPECT_GE(picker.ActualWidth(), 184);
        EXPECT_GE(picker.ActualOffset().x, 110);
        EXPECT_LE(picker.ActualOffset().x + picker.ActualWidth(), row.ActualWidth() + 1);
    }
}

} // namespace ouchi
