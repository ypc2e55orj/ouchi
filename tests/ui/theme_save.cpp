#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>

namespace ouchi {

// Windows側で配色が変わっても、保存するのはユーザーが選んだテーマだけにする
TEST_F(DashboardTest, SavesOnlyExplicitThemeChoices) {
    std::vector<xaml::ElementTheme> saved;
    dashboard->saveTheme = [&saved](auto theme) {
        saved.push_back(theme);
        return true;
    };

    auto picker = control<controls::ComboBox>(L"ThemePicker");
    dashboard->updateSystemTheme(true);
    picker.SelectedIndex(1);
    dashboard->updateSystemTheme(false);
    picker.SelectedIndex(0);
    dashboard->saveTheme = {};

    ASSERT_EQ(saved.size(), 2u);
    EXPECT_EQ(saved.front(), xaml::ElementTheme::Light);
    EXPECT_EQ(saved.back(), xaml::ElementTheme::Default);
}

} // namespace ouchi
