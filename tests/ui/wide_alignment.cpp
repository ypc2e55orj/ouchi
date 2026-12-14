#include "support/dashboard_test.h"
#include <winrt/Microsoft.UI.Xaml.Media.h>

namespace ouchi {

// ウィンドウの幅を変えても、センサー欄と家電カードの左右の端がヘッダーの内容と揃う
TEST_F(DashboardTest, KeepsDashboardAlignedWithHeaderWhenResizing) {
    showRemotes();
    auto icon = control<controls::Grid>(L"AppIcon");
    auto settings = control<controls::Button>(L"SettingsButton");
    auto scroll = control<controls::ScrollViewer>(L"Scroll");
    auto content = scroll.Content().as<xaml::FrameworkElement>();
    auto left = [this](xaml::FrameworkElement const& element) {
        return element.TransformToVisual(dashboard->root).TransformPoint({0, 0}).X;
    };

    for (float width : {1040.f, 1808.f, 2935.f, 1426.f, 1192.f, 1040.f}) {
        SCOPED_TRACE(width);
        arrange(width, 790);

        // スクロール領域には左右の余白も含め、本文だけを中央に配置する
        EXPECT_NEAR(scroll.ActualWidth(), width, 1.0);
        EXPECT_NEAR(content.ActualWidth(), scroll.ActualWidth(), 1.0);

        auto start = left(icon);
        auto end = left(settings) + settings.ActualWidth();
        EXPECT_NEAR(start, width - end, 1.0);

        for (auto name : {L"Hero", L"Cards"}) {
            auto section = control<controls::Grid>(name);
            EXPECT_NEAR(left(section), start, 1.0);
            EXPECT_NEAR(left(section) + section.ActualWidth(), end, 1.0);
        }

        auto right = control<controls::StackPanel>(L"Right");
        EXPECT_NEAR(left(right) + right.ActualWidth(), end, 1.0);
    }
}

} // namespace ouchi
