#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Windows.UI.h>

namespace ouchi {

// ホバー時と押下時は運転モードの文字や背景を変えず、枠線のないボタンに薄い色を重ねる
TEST_F(DashboardTest, KeepsModeButtonsBorderlessOnHover) {
    using namespace xaml::Media;
    showRemotes();
    auto panel = showMode(L"warm");
    auto modes = panel.FindName(L"Modes").as<controls::Grid>();
    arrange(1040, 790);

    for (bool dark : {false, true}) {
        dashboard->updateSystemTheme(dark);
        for (auto const& child : modes.Children()) {
            auto key = child.as<controls::Button>();
            auto frame = VisualTreeHelper::GetChild(key, 0).as<controls::Grid>();
            auto feedback = frame.FindName(L"Feedback").as<controls::Border>();
            auto content = frame.Children().GetAt(1).as<controls::ContentPresenter>();
            auto text = content.Foreground();
            auto background = frame.Background();

            EXPECT_EQ(frame.BorderThickness(), xaml::Thickness{});
            ASSERT_TRUE(xaml::VisualStateManager::GoToState(key, L"PointerOver", false));
            EXPECT_EQ(content.Foreground(), text);
            EXPECT_EQ(frame.Background(), background);
            EXPECT_NEAR(feedback.Opacity(), 0.05, 0.001);
            EXPECT_EQ(feedback.Background().as<SolidColorBrush>().Color().R, dark ? 255 : 0);

            ASSERT_TRUE(xaml::VisualStateManager::GoToState(key, L"Pressed", false));
            EXPECT_NEAR(feedback.Opacity(), 0.10, 0.001);
            ASSERT_TRUE(xaml::VisualStateManager::GoToState(key, L"Normal", false));
            EXPECT_EQ(feedback.Opacity(), 0.0);
        }
    }
}

} // namespace ouchi
