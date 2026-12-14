#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>

namespace ouchi {

// 保存したテーマで画面を開くと、Windowsの配色が異なっていても選択欄と画面の配色が一致する
TEST_F(DashboardTest, RestoresSavedThemeOnStartup) {
    using xaml::ElementTheme;
    for (auto theme : {ElementTheme::Light, ElementTheme::Dark}) {
        bool systemDark = theme == ElementTheme::Light;
        auto restored = std::make_shared<Dashboard>(theme, systemDark);
        auto picker = restored->root.FindName(L"ThemePicker").as<controls::ComboBox>();
        auto selected = picker.SelectedItem().as<controls::ComboBoxItem>();
        auto label = winrt::unbox_value<winrt::hstring>(selected.Content());

        EXPECT_STREQ(label.c_str(), theme == ElementTheme::Light ? L"ライト" : L"ダーク");
        EXPECT_EQ(restored->root.RequestedTheme(), theme);
    }
}

} // namespace ouchi
