#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// テレビの電源を切る操作では、テレビ用の送信先とボタン名offを使う
TEST(CommandRequest, TurnsOffTelevision) {
    auto home = sampleHome();
    auto const& request = home.appliances.at(2).commands.at(0).request;

    EXPECT_EQ(request.path, L"/1/appliances/3/tv");
    ASSERT_TRUE(request.body.has_value());
    EXPECT_EQ(*request.body, "button=off");
}

} // namespace ouchi
