#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Windows.UI.h>

namespace ouchi {

// 初期状態ではWindowsの配色変更に追従し、画面を作り直さずに背景色を切り替える
TEST_F(DashboardTest, FollowsWindowsThemeByDefault) {
    auto picker = control<controls::ComboBox>(L"ThemePicker");
    EXPECT_EQ(picker.Items().Size(), 3u);
    EXPECT_EQ(picker.SelectedIndex(), 0);

    auto background = dashboard->root.Background().as<xaml::Media::SolidColorBrush>();
    auto light = background.Color();

    dashboard->updateSystemTheme(true);
    EXPECT_EQ(dashboard->root.RequestedTheme(), xaml::ElementTheme::Dark);
    EXPECT_LT(background.Color().R, light.R);

    dashboard->updateSystemTheme(false);
    EXPECT_EQ(dashboard->root.RequestedTheme(), xaml::ElementTheme::Light);
    EXPECT_EQ(background.Color().R, light.R);
}

} // namespace ouchi
