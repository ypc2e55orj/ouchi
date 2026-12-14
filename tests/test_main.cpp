#include <windows.h>
#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include "app/xaml_app.h"

#include <gtest/gtest.h>
#include <iostream>

int main(int argc, char** argv) try {
    testing::InitGoogleTest(&argc, argv);
    winrt::init_apartment(winrt::apartment_type::single_threaded);

    // WinUIの初期化と終了はテスト全体で一度ずつ行う
    using namespace winrt::Microsoft::UI;
    auto queue = Dispatching::DispatcherQueueController::CreateOnCurrentThread();
    auto app = winrt::make_self<ouchi::XamlApp>();
    auto manager = Xaml::Hosting::WindowsXamlManager::InitializeForCurrentThread();
    app->Resources().MergedDictionaries().Append(Xaml::Controls::XamlControlsResources());

    int result = RUN_ALL_TESTS();

    manager.Close();
    queue.ShutdownQueue();
    return result;
} catch (winrt::hresult_error const& error) {
    std::cerr << std::hex << unsigned(error.code()) << " " << winrt::to_string(error.message()) << std::endl;
    return 1;
}
