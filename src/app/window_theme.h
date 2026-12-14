#pragma once
#include <windows.h>
#undef GetCurrentTime
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Microsoft.UI.Xaml.h>

namespace ouchi {
winrt::Microsoft::UI::Xaml::ElementTheme readTheme();
bool saveTheme(winrt::Microsoft::UI::Xaml::ElementTheme theme);
bool isSystemDark(winrt::Windows::UI::ViewManagement::UISettings const& settings);
void updateCaption(HWND window, winrt::Microsoft::UI::Xaml::ElementTheme theme);
} // namespace ouchi
