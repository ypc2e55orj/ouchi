#include "remo/api.h"

#include <gtest/gtest.h>

namespace ouchi {

// 途中に改行を含むアクセストークンを受け付けない
TEST(AccessToken, RejectsLineBreaks) {
    EXPECT_FALSE(isValidToken(L"abc\r\nxyz"));
}

} // namespace ouchi
