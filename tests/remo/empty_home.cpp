#include "remo/api.h"

#include <gtest/gtest.h>

namespace ouchi {

// Remoと家電がどちらも未登録なら、両方の一覧が空になる
TEST(HomeResponse, AcceptsEmptyLists) {
    auto home = parseHome(L"[]", L"[]");

    EXPECT_TRUE(home.devices.empty());
    EXPECT_TRUE(home.appliances.empty());
}

} // namespace ouchi
