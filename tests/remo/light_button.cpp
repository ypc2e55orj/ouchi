#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// 照明のボタン名に含まれる「+」、空白、「&」をURLエンコードする
TEST(CommandRequest, EncodesLightButtonName) {
    auto home = sampleHome();
    auto const& request = home.appliances.at(1).commands.at(0).request;

    EXPECT_EQ(request.path, L"/1/appliances/2/light");
    ASSERT_TRUE(request.body.has_value());
    EXPECT_EQ(*request.body, "button=a%2Bb%20%26%20c");
}

} // namespace ouchi
