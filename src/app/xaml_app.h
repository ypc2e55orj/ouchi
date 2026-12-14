#pragma once
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.XamlTypeInfo.h>

namespace ouchi {
namespace ui = winrt::Microsoft::UI::Xaml;

// XamlReaderがProgressBarなどの型を特定できるようにする
struct XamlApp : ui::ApplicationT<XamlApp, ui::Markup::IXamlMetadataProvider> {
    ui::Markup::IXamlType GetXamlType(winrt::Windows::UI::Xaml::Interop::TypeName const& type) {
        return provider.GetXamlType(type);
    }

    ui::Markup::IXamlType GetXamlType(winrt::hstring const& name) {
        return provider.GetXamlType(name);
    }

    auto GetXmlnsDefinitions() {
        return provider.GetXmlnsDefinitions();
    }

private:
    ui::XamlTypeInfo::XamlControlsXamlMetaDataProvider provider;
};
} // namespace ouchi
