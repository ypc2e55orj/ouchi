#include "controls.h"
#include "dashboard.h"

#include <algorithm>

namespace ouchi {
using namespace winrt;
using namespace xaml;
using namespace controls;
using namespace view;

namespace {
constexpr size_t collapsedButtonCount = 6;
constexpr int maxButtonsPerRow = 3;

StackPanel horizontalPanel(double spacing) {
    StackPanel panel;
    panel.Orientation(Orientation::Horizontal);
    panel.Spacing(spacing);
    panel.VerticalAlignment(VerticalAlignment::Center);
    return panel;
}

Button commandButton(Command const& command) {
    auto const& name = command.name;
    bool power = name == L"power" || name == L"off" || name == L"power-off";
    auto color = power ? L"OuchiDanger" : primaryText;
    auto control = button(command.label, power ? L"OuchiDangerFill" : L"OuchiMuted", color);

    auto caption = horizontalPanel(7);
    wchar_t const* glyph = nullptr;
    if (power) {
        glyph = L"\uE7E8";
    } else if (name == L"on") {
        glyph = L"\uE706";
    } else if (name == L"mute") {
        glyph = L"\uE74F";
    }

    if (glyph && command.label.size() < 5) {
        FontIcon symbol;
        symbol.Glyph(glyph);
        symbol.FontSize(16);
        caption.Children().Append(symbol);
    }

    auto title = label(command.label, 14, color);
    title.MaxWidth(glyph ? 64 : 86);
    caption.Children().Append(title);
    control.Content(caption);
    return control;
}

} // namespace

Grid Dashboard::createCard(size_t applianceIndex) {
    auto const& appliance = home.appliances[applianceIndex];

    Grid frame;
    frame.Background(brush(L"OuchiSurface"));
    frame.BorderBrush(brush(L"OuchiBorder"));
    frame.BorderThickness({1, 1, 1, 1});
    frame.CornerRadius({18, 18, 18, 18});
    frame.Padding({22, 20, 22, 20});

    if (appliance.hasAirconControls()) {
        showClimate(frame, applianceIndex, appliance.lastSettings.value_or(AirconSettings{}));
        return frame;
    }

    StackPanel group;
    group.Spacing(17);
    auto header = cardHeader(appliance);
    group.Children().Append(header);

    Grid keys;
    keys.ColumnSpacing(9);
    keys.RowSpacing(9);
    group.Children().Append(keys);

    if (appliance.commands.size() > collapsedButtonCount) {
        auto more = button(L"すべて表示", L"OuchiAccentFill", accent);
        more.Height(32);
        more.Padding({12, 0, 12, 0});
        more.FontSize(12);

        more.Click([this, applianceIndex, keys, expanded = false](auto&& sender, auto&&) mutable {
            expanded = !expanded;
            auto control = sender.template as<Button>();
            auto caption = expanded ? L"折りたたむ" : L"すべて表示";
            setButtonTitle(control, caption);
            showCommands(keys, applianceIndex, expanded);
        });
        place(header, more, 2);
    }

    showCommands(keys, applianceIndex, false);
    frame.Children().Append(group);
    return frame;
}

void Dashboard::showCommands(Grid const& area, size_t applianceIndex, bool expanded) {
    area.Children().Clear();
    area.RowDefinitions().Clear();

    auto const& commands = home.appliances[applianceIndex].commands;
    if (commands.empty()) {
        auto info = label(L"このアプリから操作できるボタンがありません。", 14, secondaryText);
        info.TextWrapping(TextWrapping::Wrap);
        area.Children().Append(info);
        return;
    }

    auto count = expanded ? commands.size() : std::min(collapsedButtonCount, commands.size());
    int perRow = std::min(maxButtonsPerRow, static_cast<int>(count));
    setColumns(area, perRow);

    for (int i = 0; i < static_cast<int>(count); ++i) {
        if (i % perRow == 0) {
            area.RowDefinitions().Append(RowDefinition());
        }

        auto control = commandButton(commands[i]);
        control.Click([this, applianceIndex, i](auto&&, auto&&) {
            auto const& command = home.appliances[applianceIndex].commands[i];
            sendCommand(applianceIndex, command.request, command.label);
        });
        place(area, control, i % perRow, i / perRow);
    }
}

} // namespace ouchi
