#include "remo/api.h"

#include <gtest/gtest.h>

namespace ouchi {

// ピリオドとハイフンを含むアクセストークンを受け付ける
TEST(AccessToken, AcceptsPrintableToken) {
    EXPECT_TRUE(isValidToken(L"x.y-z"));
}

} // namespace ouchi
