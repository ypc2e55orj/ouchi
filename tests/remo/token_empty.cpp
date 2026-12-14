#include "remo/api.h"

#include <gtest/gtest.h>

namespace ouchi {

// 空のアクセストークンを受け付けない
TEST(AccessToken, RejectsEmptyToken) {
    EXPECT_FALSE(isValidToken(L""));
}

} // namespace ouchi
