#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// 学習済み信号の送信先に信号IDを使い、本文が空のPOSTリクエストを作る
TEST(CommandRequest, PostsLearnedSignalWithEmptyBody) {
    auto home = sampleHome();
    auto const& request = home.appliances.at(2).commands.at(1).request;

    EXPECT_EQ(request.path, L"/1/signals/11/send");
    EXPECT_STREQ(request.method(), L"POST");
    ASSERT_TRUE(request.body.has_value());
    EXPECT_TRUE(request.body->empty());
}

} // namespace ouchi
