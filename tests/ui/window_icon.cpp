#include <windows.h>
#include "app/resources.h"
#include <gtest/gtest.h>

namespace ouchi {

// 実行ファイルに埋め込んだウィンドウ用アイコンを読み込める
TEST(WindowIcon, LoadsEmbeddedResource) {
    auto icon = LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDI_OUCHI));

    EXPECT_NE(icon, nullptr);
}

} // namespace ouchi
