#include "dashboard_test.h"

#include <winrt/Microsoft.UI.Interop.h>

namespace ouchi {
using namespace controls;

void DashboardTest::SetUp() try {
    window = CreateWindowExW(0, L"STATIC", L"", WS_OVERLAPPEDWINDOW, 0, 0, 1040, 790, nullptr, nullptr,
                             GetModuleHandleW(nullptr), nullptr);
    ASSERT_NE(window, nullptr) << GetLastError();

    source = xaml::Hosting::DesktopWindowXamlSource();
    source.Initialize(winrt::Microsoft::UI::GetWindowIdFromWindow(window));

    // 保存済みのトークンで自動接続しないよう、テストではDashboard::startを呼ばない
    dashboard = std::make_shared<Dashboard>();
    source.Content(dashboard->root);
} catch (winrt::hresult_error const& error) {
    FAIL() << winrt::to_string(error.message());
}

void DashboardTest::TearDown() {
    if (source) {
        source.Content(nullptr);
        source.Close();
    }
    dashboard.reset();

    if (window) {
        DestroyWindow(window);
    }
}

void DashboardTest::arrange(float width, float height) {
    dashboard->updateLayout(width);
    dashboard->root.Measure({width, height});
    dashboard->root.Arrange({0, 0, width, height});
}

void DashboardTest::showRemotes(Home home) {
    dashboard->home = std::move(home);
    dashboard->connected = true;
    dashboard->selectDevice(0);
    dashboard->showPage(Dashboard::Page::Remotes);
}

void DashboardTest::showSettings() {
    dashboard->showPage(Dashboard::Page::Settings);
}

void DashboardTest::returnToRemotes() {
    dashboard->showPage(Dashboard::Page::Remotes);
}

void DashboardTest::selectDevice(size_t index) {
    dashboard->selectDevice(index);
}

void DashboardTest::setBusy(bool busy) {
    dashboard->setBusy(busy);
}

bool DashboardTest::canSend(size_t applianceIndex) const {
    return dashboard->canSend(applianceIndex);
}

StackPanel DashboardTest::showMode(Text const& mode) {
    auto frame = control<StackPanel>(L"Left").Children().GetAt(0).as<Grid>();
    auto settings = dashboard->home.appliances.at(0).lastSettings.value();
    settings.mode = mode;

    dashboard->showClimate(frame, 0, settings);
    return frame.Children().GetAt(0).as<StackPanel>();
}

} // namespace ouchi
