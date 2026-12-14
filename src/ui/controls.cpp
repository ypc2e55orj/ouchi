#include "controls.h"

#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <format>

namespace ouchi::view {
using namespace winrt;
using namespace xaml;
using namespace controls;

namespace {
Windows::Foundation::IInspectable readXaml(int id) {
    auto file = FindResourceW(nullptr, MAKEINTRESOURCEW(id), RT_RCDATA);
    check_bool(file != nullptr);
    auto bytes = static_cast<char const*>(LockResource(LoadResource(nullptr, file)));
    check_bool(bytes != nullptr);

    auto xml = to_hstring(std::string_view(bytes, SizeofResource(nullptr, file)));
    try {
        return Markup::XamlReader::Load(xml);
    } catch (hresult_error const& e) {
        throw hresult_error(e.code(), std::format(L"XAML {}  {}", id, e.message().c_str()));
    }
}

constexpr wchar_t buttonTemplate[] = L"OuchiButtonTemplate";
} // namespace

UIElement loadXaml(int id) {
    return readXaml(id).as<UIElement>();
}

void initializeButtonTemplate() {
    auto resources = Application::Current().Resources();
    auto key = box_value(buttonTemplate);
    if (!resources.HasKey(key)) {
        resources.Insert(key, readXaml(IDR_BUTTON));
    }
}

void visible(UIElement const& view, bool show) {
    view.Visibility(show ? Visibility::Visible : Visibility::Collapsed);
}

void place(Grid const& grid, FrameworkElement const& control, int column, int row) {
    Grid::SetColumn(control, column);
    Grid::SetRow(control, row);
    grid.Children().Append(control);
}

void setColumns(Grid const& grid, int count) {
    grid.ColumnDefinitions().Clear();
    for (int i = 0; i < count; i++) {
        grid.ColumnDefinitions().Append(ColumnDefinition());
    }
}

TextBlock label(Text const& text, double size, wchar_t const* color) {
    TextBlock block;
    block.Text(text);
    block.FontSize(size);
    block.Foreground(brush(color));
    block.VerticalAlignment(VerticalAlignment::Center);
    block.TextTrimming(TextTrimming::CharacterEllipsis);
    return block;
}

void setButtonTitle(Button const& button, Text const& title) {
    button.Content(box_value(hstring(title)));
    Automation::AutomationProperties::SetName(button, title);
    ToolTipService::SetToolTip(button, box_value(hstring(title)));
}

Button button(Text const& title, wchar_t const* background, wchar_t const* color) {
    Button key;
    auto resources = Application::Current().Resources();
    key.Template(resources.Lookup(box_value(buttonTemplate)).as<ControlTemplate>());
    setButtonTitle(key, title);
    key.HorizontalAlignment(HorizontalAlignment::Stretch);
    key.Height(42);
    key.FontSize(14);
    key.Padding({6, 0, 6, 0});
    key.CornerRadius({10, 10, 10, 10});
    key.BorderThickness({});

    key.Background(brush(background));
    key.Foreground(brush(color));
    return key;
}

Grid cardHeader(Appliance const& appliance) {
    auto header = loadXaml(IDR_CARD_HEADER).as<Grid>();
    auto title = element<TextBlock>(header, L"ApplianceName");
    title.Text(appliance.name);
    ToolTipService::SetToolTip(title, box_value(hstring(appliance.name)));

    auto icon = L"Remote";
    if (appliance.hasAirconControls()) {
        icon = L"Aircon";
    } else if (appliance.type == L"LIGHT" || appliance.type == L"LIGHT_PROJECTOR") {
        icon = L"Lamp";
    } else if (appliance.type == L"TV") {
        icon = L"Television";
    }

    visible(element<Border>(header, icon), true);
    return header;
}

} // namespace ouchi::view
