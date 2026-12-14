#include "support/dashboard_test.h"

namespace ouchi {

// 設定画面では家電のカードが非表示になり、操作画面に戻るボタンが表示される
TEST_F(DashboardTest, HidesCardsOnSettingsPage) {
    showRemotes();
    EXPECT_EQ(control<controls::StackPanel>(L"Settings").Visibility(), xaml::Visibility::Collapsed);
    EXPECT_STREQ(control<controls::TextBlock>(L"SettingsLabel").Text().c_str(), L"設定");

    showSettings();
    EXPECT_EQ(control<controls::StackPanel>(L"Settings").Visibility(), xaml::Visibility::Visible);
    EXPECT_STREQ(control<controls::TextBlock>(L"SettingsLabel").Text().c_str(), L"戻る");
    EXPECT_EQ(control<controls::Grid>(L"Cards").Visibility(), xaml::Visibility::Collapsed);
}

} // namespace ouchi
