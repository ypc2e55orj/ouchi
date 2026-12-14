#include "window_theme.h"

#include <dwmapi.h>
#include <winrt/Windows.UI.h>

namespace ouchi {
using winrt::Microsoft::UI::Xaml::ElementTheme;
using namespace winrt::Windows::UI::ViewManagement;

namespace {
constexpr wchar_t preferences[] = L"Software\\Ouchi";
}

ElementTheme readTheme() {
    DWORD value{};
    DWORD size = sizeof(value);
    auto status =
        RegGetValueW(HKEY_CURRENT_USER, preferences, L"Theme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    if (status != ERROR_SUCCESS || value > static_cast<DWORD>(ElementTheme::Dark)) {
        return ElementTheme::Default;
    }
    return static_cast<ElementTheme>(value);
}

bool saveTheme(ElementTheme theme) {
    auto value = static_cast<DWORD>(theme);
    return RegSetKeyValueW(HKEY_CURRENT_USER, preferences, L"Theme", REG_DWORD, &value, sizeof(value)) ==
           ERROR_SUCCESS;
}

bool isSystemDark(UISettings const& settings) {
    // Windowsのアプリ用の文字色が明るいときはダークテーマを使う
    auto color = settings.GetColorValue(UIColorType::Foreground);
    return 5 * color.G + 2 * color.R + color.B > 8 * 128;
}

void updateCaption(HWND window, ElementTheme theme) {
    BOOL dark = theme == ElementTheme::Dark;
    COLORREF background = dark ? RGB(32, 41, 45) : RGB(255, 255, 255);
    COLORREF text = dark ? RGB(236, 242, 240) : RGB(34, 52, 56);

    DwmSetWindowAttribute(window, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    DwmSetWindowAttribute(window, DWMWA_CAPTION_COLOR, &background, sizeof(background));
    DwmSetWindowAttribute(window, DWMWA_TEXT_COLOR, &text, sizeof(text));
}

} // namespace ouchi
