#include "controls.h"
#include "dashboard.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace ouchi {
using namespace winrt;
using namespace xaml;
using namespace controls;
using namespace view;

namespace {
Text modeLabel(Text const& mode) {
    if (mode == L"cool") {
        return L"冷房";
    }
    if (mode == L"warm" || mode == L"heat") {
        return L"暖房";
    }
    if (mode == L"dry") {
        return L"除湿";
    }
    if (mode == L"blow" || mode == L"fan") {
        return L"送風";
    }
    if (mode == L"auto") {
        return L"自動";
    }
    return mode;
}

Text unitLabel(Text const& unit) {
    if (unit == L"c" || unit == L"C") {
        return L"°C";
    }
    if (unit == L"f" || unit == L"F") {
        return L"°F";
    }
    return unit;
}

Text optionLabel(Text const& value) {
    if (value.empty() || value == L"auto") {
        return L"自動";
    }
    if (value == L"swing") {
        return L"スイング";
    }
    return value;
}

void drawTemperatureArc(StackPanel const& panel, double fraction, bool heating) {
    // Climate.xamlの円弧は左端から上を通って右端まで時計回りに描く
    constexpr double centerX = 105;
    constexpr double radius = 91;
    constexpr double startX = 18;
    constexpr double startY = 125;

    auto startAngle = std::acos((startX - centerX) / radius);
    auto sweep = (3 * std::numbers::pi - 2 * startAngle) * fraction;
    auto angle = startAngle + sweep;
    auto x = centerX + radius * std::cos(angle);
    auto y = startY + radius * (std::sin(angle) - std::sin(startAngle));

    auto arc = element<Media::ArcSegment>(panel, L"TemperatureArc");
    arc.IsLargeArc(sweep > std::numbers::pi);
    arc.Point({static_cast<float>(x), static_cast<float>(y)});

    auto marker = element<Shapes::Ellipse>(panel, L"TemperatureMarker");
    Canvas::SetLeft(marker, x - marker.Width() / 2);
    Canvas::SetTop(marker, y - marker.Height() / 2);

    if (heating) {
        auto start = brush(L"OuchiHeatStart");
        auto end = brush(L"OuchiHeatEnd");
        element<Media::GradientStop>(panel, L"StartColor").Color(start.Color());
        element<Media::GradientStop>(panel, L"EndColor").Color(end.Color());
        marker.Stroke(end);
    }
}

void displayTemperature(StackPanel const& panel, Choices const& values, AirconSettings const& draft,
                        Text const& unit) {
    auto current = std::find(values.begin(), values.end(), draft.temperature);
    auto position = static_cast<size_t>(current - values.begin());
    bool hasValue = current != values.end() && !current->empty();

    element<Button>(panel, L"Minus").IsEnabled(position > 0 && position < values.size());
    element<Button>(panel, L"Plus").IsEnabled(position + 1 < values.size());

    auto value = element<TextBlock>(panel, L"Value");
    value.Text(hasValue ? draft.temperature : L"—");
    value.FontSize(draft.temperature.size() > 3 ? 38 : 48);
    element<TextBlock>(panel, L"Unit").Text(hasValue ? unitLabel(unit) : L"");

    visible(element<Canvas>(panel, L"TemperatureIndicator"), hasValue);
    if (!hasValue) {
        return;
    }

    double fraction = values.size() == 1 ? 0.5 : static_cast<double>(position) / (values.size() - 1);
    drawTemperatureArc(panel, fraction, draft.mode == L"warm" || draft.mode == L"heat");
}

void initializeTemperature(StackPanel const& panel, Choices const& values, Text const& unit,
                           std::shared_ptr<AirconSettings> const& draft) {
    displayTemperature(panel, values, *draft, unit);

    // 温度の刻み幅は機種によって異なるため、APIが返した候補を順番に選ぶ
    auto change = [owner = make_weak(panel), draft, values, unit](int direction) {
        auto current = std::find(values.begin(), values.end(), draft->temperature);
        if (current == values.end()) {
            return;
        }

        auto next = current - values.begin() + direction;
        if (next < 0 || static_cast<size_t>(next) >= values.size()) {
            return;
        }
        draft->temperature = values[next];
        if (auto control = owner.get()) {
            displayTemperature(control, values, *draft, unit);
        }
    };

    element<Button>(panel, L"Minus").Click([change](auto&&, auto&&) { change(-1); });
    element<Button>(panel, L"Plus").Click([change](auto&&, auto&&) { change(1); });
}

void addAirflowOption(Grid const& options, wchar_t const* title, Choices const& choices,
                      std::shared_ptr<AirconSettings> const& draft, Text AirconSettings::* member) {
    if (choices.empty()) {
        return;
    }

    ComboBox box;
    box.Header(box_value(title));
    box.HorizontalAlignment(HorizontalAlignment::Stretch);
    box.CornerRadius({8, 8, 8, 8});
    box.Height(60);
    Automation::AutomationProperties::SetName(box, title);

    int current = 0;
    for (int i = 0; i < static_cast<int>(choices.size()); ++i) {
        box.Items().Append(box_value(hstring(optionLabel(choices[i]))));
        if (choices[i] == (*draft).*member) {
            current = i;
        }
    }
    box.SelectedIndex(current);

    box.SelectionChanged([draft, choices, member](auto&& sender, auto&&) {
        auto selectedIndex = sender.template as<ComboBox>().SelectedIndex();
        if (selectedIndex >= 0 && static_cast<size_t>(selectedIndex) < choices.size()) {
            (*draft).*member = choices[selectedIndex];
        }
    });

    int column = options.ColumnDefinitions().Size();
    options.ColumnDefinitions().Append(ColumnDefinition());
    place(options, box, column);
}

Button modeButton(Text const& name, bool active) {
    auto title = modeLabel(name);
    auto key = button(title, active ? L"OuchiSelected" : L"OuchiMuted",
                      active ? L"OuchiSelectedText" : secondaryText);
    key.Height(36);

    if (active) {
        key.FontWeight(Microsoft::UI::Text::FontWeights::Bold());
        Automation::AutomationProperties::SetName(key, title + L"を選択中");
    }
    return key;
}

} // namespace

void Dashboard::addModeButtons(Grid const& container, Grid const& buttons, size_t applianceIndex,
                               std::shared_ptr<AirconSettings> const& draft) {
    auto const& modes = home.appliances.at(applianceIndex).modes;
    int columns = std::min(5, static_cast<int>(modes.size()));
    setColumns(buttons, columns);

    for (int i = 0; i < static_cast<int>(modes.size()); ++i) {
        if (i % columns == 0) {
            buttons.RowDefinitions().Append(RowDefinition());
        }

        auto const& name = modes[i].name;
        bool active = name == draft->mode;
        auto key = modeButton(name, active);

        if (!active) {
            key.Click([this, owner = make_weak(container), draft, applianceIndex, name](auto&&, auto&&) {
                if (busy) {
                    return;
                }
                if (auto panel = owner.get()) {
                    auto next = *draft;
                    next.mode = name;
                    showClimate(panel, applianceIndex, next);
                }
            });
        }
        place(buttons, key, i % columns, i / columns);
    }
}

void Dashboard::sendAirconSettings(size_t applianceIndex, AirconSettings settings) {
    try {
        auto request = airconRequest(home.appliances.at(applianceIndex), settings);
        auto action = settings.powerOff ? L"停止" : modeLabel(settings.mode) + L"の設定";
        sendCommand(applianceIndex, std::move(request), action, Response::AirconSettings);
    } catch (Error const& error) {
        showNotice(error.message, true);
    }
}

void Dashboard::showClimate(Grid const& container, size_t applianceIndex, AirconSettings previous) {
    auto const& appliance = home.appliances.at(applianceIndex);
    auto const& modes = appliance.modes;
    auto mode = std::find_if(modes.begin(), modes.end(),
                             [&](auto const& candidate) { return candidate.name == previous.mode; });
    if (mode == modes.end()) {
        mode = modes.begin();
    }

    // 送信が成功するまで、編集中の設定と前回の設定を分けておく
    auto draft = std::make_shared<AirconSettings>(settingsForMode(*mode, previous));

    auto panel = loadXaml(IDR_CLIMATE).as<StackPanel>();
    element<Grid>(panel, L"Heading").Children().Append(cardHeader(appliance));

    initializeTemperature(panel, mode->temperatures, appliance.temperatureUnit, draft);
    addModeButtons(container, element<Grid>(panel, L"Modes"), applianceIndex, draft);

    auto options = element<Grid>(panel, L"Options");
    addAirflowOption(options, L"風量", mode->volumes, draft, &AirconSettings::volume);
    addAirflowOption(options, L"風向", mode->vertical, draft, &AirconSettings::vertical);
    addAirflowOption(options, L"左右風向", mode->horizontal, draft, &AirconSettings::horizontal);
    visible(options, options.Children().Size() > 0);

    if (!appliance.lastSettings || appliance.lastSettings->powerOff) {
        element<TextBlock>(panel, L"ApplyLabel").Text(L"運転を開始");
    }

    auto send = [this, applianceIndex, draft](bool powerOff) {
        auto settings = *draft;
        settings.powerOff = powerOff;
        sendAirconSettings(applianceIndex, settings);
    };
    element<Button>(panel, L"Apply").Click([send](auto&&, auto&&) { send(false); });
    element<Button>(panel, L"Stop").Click([send](auto&&, auto&&) { send(true); });

    if (!appliance.commands.empty()) {
        auto extra = element<Grid>(panel, L"Extra");
        visible(extra, true);
        showCommands(extra, applianceIndex, true);
    }

    container.Children().Clear();
    container.Children().Append(panel);
}

} // namespace ouchi
