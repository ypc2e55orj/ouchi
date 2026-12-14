#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Windows.UI.h>

namespace ouchi {

// テーマの変更後も同じ家電カードに未送信の暖房設定が表示される
TEST_F(DashboardTest, RecolorsExistingCardsWithoutDiscardingEdits) {
    showRemotes();
    auto climate = showMode(L"warm");
    auto left = control<controls::StackPanel>(L"Left");
    auto card = left.Children().GetAt(0).as<controls::Grid>();
    auto background = card.Background().as<xaml::Media::SolidColorBrush>();
    auto light = background.Color();

    showSettings();
    control<controls::ComboBox>(L"ThemePicker").SelectedIndex(2);
    returnToRemotes();

    EXPECT_LT(background.Color().R, light.R);
    EXPECT_EQ(left.Children().GetAt(0), card);
    EXPECT_EQ(card.Children().GetAt(0), climate);
    EXPECT_STREQ(climate.FindName(L"Value").as<controls::TextBlock>().Text().c_str(), L"25");
}

} // namespace ouchi
