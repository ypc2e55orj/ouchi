#include "support/sample_home.h"

#include <gtest/gtest.h>

namespace ouchi {

// 運転を開始するときは、送信するbuttonの値を空にする
TEST(AirconRequest, StartsWithEmptyButtonValue) {
    auto home = sampleHome();
    auto settings = parseAirconSettings(
        LR"({"mode":"cool","temp":"24","vol":"auto","dir":"swing","dirh":"2","button":""})");

    auto request = airconRequest(home.appliances.at(0), settings);

    EXPECT_FALSE(settings.powerOff);
    ASSERT_TRUE(request.body.has_value());
    EXPECT_TRUE(request.body->ends_with("&button="));
}

} // namespace ouchi
