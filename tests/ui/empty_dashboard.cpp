#include "support/dashboard_test.h"

namespace ouchi {

// Remoが1台も登録されていないときは、家電の一覧に登録を促す案内を表示する
TEST_F(DashboardTest, PromptsForRegistrationWhenNoDevicesExist) {
    showRemotes({});

    auto message = control<controls::TextBlock>(L"Empty");
    EXPECT_EQ(message.Visibility(), xaml::Visibility::Visible);
    EXPECT_FALSE(message.Text().empty());
    EXPECT_FALSE(canSend(0));
}

} // namespace ouchi
