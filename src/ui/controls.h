#pragma once
#include <windows.h>
#undef GetCurrentTime
#include "app/resources.h"
#include "remo/api.h"

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Microsoft.UI.Text.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>

namespace ouchi::view {
namespace xaml = winrt::Microsoft::UI::Xaml;
namespace controls = xaml::Controls;

inline constexpr auto primaryText = L"OuchiText";
inline constexpr auto accent = L"OuchiAccent";
inline constexpr auto secondaryText = L"OuchiSecondary";

template <typename T> T element(xaml::FrameworkElement const& parent, wchar_t const* name) {
    auto control = parent.FindName(name).try_as<T>();
    if (!control) {
        throw winrt::hresult_error(E_UNEXPECTED, name);
    }
    return control;
}

void initializeButtonTemplate();
xaml::UIElement loadXaml(int resourceId);
void setPalette(bool dark);
xaml::Media::SolidColorBrush brush(wchar_t const* name);
void visible(xaml::UIElement const& control, bool show);
void place(controls::Grid const& grid, xaml::FrameworkElement const& child, int column, int row = 0);
void setColumns(controls::Grid const& grid, int count);
controls::TextBlock label(Text const& text, double size, wchar_t const* color = primaryText);
controls::Button button(Text const& title, wchar_t const* background, wchar_t const* color);
void setButtonTitle(controls::Button const& button, Text const& title);
controls::Grid cardHeader(Appliance const& appliance);
} // namespace ouchi::view
