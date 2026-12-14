#include <windows.h>
#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Microsoft.UI.Interop.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>

#include <algorithm>
#include <format>

#include "ui/dashboard.h"
#include "resources.h"
#include "window_theme.h"
#include "xaml_app.h"

using namespace winrt;
using namespace Microsoft::UI;
using namespace Microsoft::UI::Xaml;

namespace {
Hosting::DesktopWindowXamlSource island{nullptr};

void resizeIsland(HWND window) {
    RECT bounds{};
    GetClientRect(window, &bounds);
    if (island && bounds.right && bounds.bottom) {
        island.SiteBridge().MoveAndResize({0, 0, bounds.right, bounds.bottom});
    }
}

LRESULT CALLBACK windowProcedure(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_GETMINMAXINFO: {
        auto dpi = GetDpiForWindow(window);
        reinterpret_cast<MINMAXINFO*>(lp)->ptMinTrackSize = {MulDiv(490, dpi, 96), MulDiv(470, dpi, 96)};
        return 0;
    }

    case WM_DPICHANGED: {
        auto bounds = reinterpret_cast<RECT*>(lp);
        SetWindowPos(window, nullptr, bounds->left, bounds->top, bounds->right - bounds->left,
                     bounds->bottom - bounds->top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }

    case WM_SIZE:
        resizeIsland(window);
        return 0;

    case WM_CLOSE:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

HWND createWindow(HINSTANCE instance) {
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.hInstance = instance;
    windowClass.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_OUCHI));
    check_bool(windowClass.hIcon != nullptr);
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpfnWndProc = windowProcedure;
    windowClass.lpszClassName = L"OuchiDesktop";
    check_bool(RegisterClassExW(&windowClass));

    RECT workArea{};
    check_bool(SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0));
    auto dpi = GetDpiForSystem();
    int width = std::min<int>(workArea.right - workArea.left, MulDiv(1060, dpi, 96));
    int height = std::min<int>(workArea.bottom - workArea.top, MulDiv(850, dpi, 96));
    int x = (workArea.right + workArea.left - width) / 2;
    int y = (workArea.bottom + workArea.top - height) / 2;

    HWND window =
        CreateWindowExW(0, windowClass.lpszClassName, L"Ouchi", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, x, y,
                        width, height, nullptr, nullptr, instance, nullptr);
    check_bool(window != nullptr);

    return window;
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) try {
    init_apartment(apartment_type::single_threaded);
    auto queue = Dispatching::DispatcherQueueController::CreateOnCurrentThread();

    // XAMLの型情報を登録してから、コントロールのリソースを読み込む
    auto app = make_self<ouchi::XamlApp>();
    auto manager = Hosting::WindowsXamlManager::InitializeForCurrentThread();
    app->Resources().MergedDictionaries().Append(Controls::XamlControlsResources());

    auto window = createWindow(instance);
    island = Hosting::DesktopWindowXamlSource();
    island.Initialize(GetWindowIdFromWindow(window));

    Windows::UI::ViewManagement::UISettings settings;
    auto dashboard = std::make_shared<ouchi::Dashboard>(ouchi::readTheme(), ouchi::isSystemDark(settings));
    dashboard->saveTheme = ouchi::saveTheme;
    dashboard->root.ActualThemeChanged(
        [window](auto&& sender, auto&&) { ouchi::updateCaption(window, sender.ActualTheme()); });

    // Windowsの配色変更はUIスレッドで反映する
    auto dispatcher = queue.DispatcherQueue();
    auto changed =
        settings.ColorValuesChanged([dispatcher, owner = std::weak_ptr(dashboard)](auto&& sender, auto&&) {
            dispatcher.TryEnqueue([owner, dark = ouchi::isSystemDark(sender)] {
                if (auto screen = owner.lock()) {
                    screen->updateSystemTheme(dark);
                }
            });
        });

    island.Content(dashboard->root);
    ouchi::updateCaption(window, dashboard->root.RequestedTheme());
    resizeIsland(window);
    island.SiteBridge().Show();
    ShowWindow(window, show);

    dashboard->start();
    queue.DispatcherQueue().RunEventLoop();

    settings.ColorValuesChanged(changed);
    island.Content(nullptr);
    island.Close();
    island = nullptr;
    dashboard.reset();
    DestroyWindow(window);

    manager.Close();
    queue.ShutdownQueue();
    return 0;
} catch (hresult_error const& e) {
    auto text =
        std::format(L"画面を開けませんでした。\n0x{:08X}  {}", unsigned(e.code()), e.message().c_str());
    MessageBoxW(nullptr, text.c_str(), L"Ouchi", MB_ICONERROR);
    return 1;
}
