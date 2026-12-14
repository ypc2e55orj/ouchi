#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>

namespace ouchi {

// ライトとダークは固定し、同期に戻した時点で最新のWindowsの配色を適用する
TEST_F(DashboardTest, HonorsManualThemeUntilSyncResumes) {
    auto picker = control<controls::ComboBox>(L"ThemePicker");

    picker.SelectedIndex(1);
    dashboard->updateSystemTheme(true);
    EXPECT_EQ(dashboard->root.RequestedTheme(), xaml::ElementTheme::Light);

    picker.SelectedIndex(2);
    dashboard->updateSystemTheme(false);
    EXPECT_EQ(dashboard->root.RequestedTheme(), xaml::ElementTheme::Dark);

    picker.SelectedIndex(0);
    EXPECT_EQ(dashboard->root.RequestedTheme(), xaml::ElementTheme::Light);
}

} // namespace ouchi
