#include "support/dashboard_test.h"

namespace ouchi {

// 通信中は進捗率を指定せずにProgressBarを表示し、通信が終わると非表示にする
TEST_F(DashboardTest, ShowsProgressBarWhileBusy) {
    auto bar = control<controls::ProgressBar>(L"Busy");

    setBusy(true);
    arrange(1040, 790);

    EXPECT_TRUE(bar.IsIndeterminate());
    EXPECT_EQ(bar.Visibility(), xaml::Visibility::Visible);
    EXPECT_GT(bar.ActualWidth(), 0.0);
    EXPECT_GT(bar.ActualHeight(), 0.0);

    setBusy(false);

    EXPECT_FALSE(bar.IsIndeterminate());
    EXPECT_EQ(bar.Visibility(), xaml::Visibility::Collapsed);
}

} // namespace ouchi
