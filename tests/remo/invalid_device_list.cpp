#include "remo/api.h"

#include <gtest/gtest.h>

namespace ouchi {

// APIがRemoの一覧をオブジェクト形式で返すと、読み取り時にエラーになる
TEST(HomeResponse, RejectsObjectInsteadOfDeviceList) {
    EXPECT_THROW(parseHome(L"{}", L"[]"), Error);
}

} // namespace ouchi
