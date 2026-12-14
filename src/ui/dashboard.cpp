#include "controls.h"
#include "dashboard.h"

#include <algorithm>
#include <chrono>
#include <format>

namespace ouchi {
using namespace winrt;
using namespace xaml;
using namespace controls;
using namespace view;

namespace {
using namespace std::chrono_literals;
constexpr auto noticeDuration = 3500ms;

void arrangeColumns(Grid const& grid, FrameworkElement const& second, bool stacked) {
    Grid::SetRow(second, stacked ? 1 : 0);
    Grid::SetColumn(second, stacked ? 0 : 1);
    grid.ColumnDefinitions().GetAt(1).Width({stacked ? 0. : 1., GridUnitType::Star});
    grid.ColumnSpacing(stacked ? 0 : 18);
}

} // namespace

Dashboard::Dashboard(ElementTheme preference, bool dark) : themePreference(preference), systemDark(dark) {
    setPalette(useDarkColors());
    initializeButtonTemplate();
    root = loadXaml(IDR_DASHBOARD).as<Grid>();
    initializeTheme();
    form = loadXaml(IDR_CONNECTION).as<Grid>();
    element<Grid>(root, L"Setup").Children().Append(form);
    element<Grid>(root, L"Art").Children().Append(loadXaml(IDR_ROOM));
    element<Grid>(root, L"AppIcon").Children().Append(loadXaml(IDR_APP_ICON));

    noticeTimer.Interval(noticeDuration);
    noticeTimer.Tick([this](auto&&, auto&&) { hideNotice(); });
    element<Button>(root, L"Dismiss").Click([this](auto&&, auto&&) { hideNotice(); });

    element<Button>(root, L"SettingsButton").Click([this](auto&&, auto&&) {
        showPage(page == Page::Settings ? Page::Remotes : Page::Settings);
    });
    element<Button>(root, L"Refresh").Click([this](auto&&, auto&&) { loadHome(token, tokenSaved); });

    root.SizeChanged(
        [this](auto&&, SizeChangedEventArgs const& args) { updateLayout(args.NewSize().Width); });

    initializeForm();
    showPage(Page::Settings);
}

Dashboard::~Dashboard() {
    noticeTimer.Stop();
}

void Dashboard::showPage(Page nextPage) {
    page = nextPage;
    bool configuring = page == Page::Settings;

    visible(element<StackPanel>(root, L"Settings"), configuring);
    visible(element<TextBlock>(root, L"SettingsTitle"), connected);
    auto hero = element<Grid>(root, L"Hero");
    visible(hero, !configuring || !connected);
    hero.Margin({0, 0, 0, configuring ? 18.0 : 0.0});
    visible(element<StackPanel>(root, L"Welcome"), configuring);
    visible(element<StackPanel>(root, L"Sensors"), !configuring);
    visible(element<Grid>(root, L"Section"), !configuring);
    visible(element<Grid>(root, L"Cards"), !configuring);

    auto empty = element<TextBlock>(root, L"Empty");
    visible(empty, !configuring && !empty.Text().empty());

    auto button = element<Button>(root, L"SettingsButton");
    auto label = configuring ? L"戻る" : L"設定";
    visible(button, connected);
    element<TextBlock>(root, L"SettingsLabel").Text(label);
    element<FontIcon>(root, L"SettingsIcon").Glyph(configuring ? L"\uE72B" : L"\uE713");
    Automation::AutomationProperties::SetName(button, label);

    resetForm();
    updateConnectionStatus();

    element<ScrollViewer>(root, L"Scroll").ChangeView(nullptr, 0., nullptr, true);
    hideNotice();
}

void Dashboard::updateLayout(double width) {
    bool compact = width < 848;
    bool showArt = width >= 800;

    auto header = element<Grid>(root, L"Header");
    header.Padding(width < 560 ? Thickness{14, 10, 14, 14} : Thickness{30, 10, 30, 16});

    auto left = element<StackPanel>(root, L"Left");
    auto right = element<StackPanel>(root, L"Right");
    bool singleColumn = compact || !left.Children().Size() || !right.Children().Size();
    arrangeColumns(element<Grid>(root, L"Cards"), right, singleColumn);
    arrangeColumns(form, element<Border>(form, L"Help"), compact);

    visible(element<Grid>(root, L"Art"), showArt);
    Grid::SetColumnSpan(element<StackPanel>(root, L"Welcome"), showArt ? 1 : 2);
    element<TextBlock>(root, L"RoomName").MaxWidth(width < 600 ? 205 : 300);
}

void Dashboard::showNotice(Text const& message, bool error) {
    noticeTimer.Stop();
    auto notice = element<Border>(root, L"Notice");
    element<TextBlock>(root, L"Message").Text(message);
    notice.Background(brush(error ? L"OuchiErrorNotice" : L"OuchiNotice"));
    visible(notice, true);

    if (!error) {
        noticeTimer.Start();
    }
}

void Dashboard::hideNotice() {
    noticeTimer.Stop();
    visible(element<Border>(root, L"Notice"), false);
}

void Dashboard::selectDevice(size_t index) {
    if (busy) {
        return;
    }

    selectedDevice = index;
    populateDeviceMenu();

    element<StackPanel>(root, L"Left").Children().Clear();
    element<StackPanel>(root, L"Right").Children().Clear();

    if (home.devices.empty()) {
        Device missing;
        missing.name = L"Nature Remo";
        displaySensors(missing);

        auto empty = element<TextBlock>(root, L"Empty");
        empty.Text(L"Remoが登録されていません。Nature Homeで登録してから更新してください。");
        visible(empty, true);
        return;
    }

    auto const& device = home.devices.at(index);
    displaySensors(device);
    displayAppliances(device);
    updateLayout(root.ActualWidth());
}

void Dashboard::populateDeviceMenu() {
    auto rooms = element<Button>(root, L"Rooms");
    bool canSwitch = home.devices.size() > 1;
    rooms.IsEnabled(canSwitch);
    rooms.Flyout(nullptr);
    visible(element<FontIcon>(root, L"Expand"), canSwitch);

    if (!canSwitch) {
        return;
    }

    MenuFlyout menu;
    for (size_t index = 0; index < home.devices.size(); ++index) {
        MenuFlyoutItem option;
        option.Text(home.devices[index].name);
        option.Click([this, index](auto&&, auto&&) { selectDevice(index); });
        menu.Items().Append(option);
    }
    rooms.Flyout(menu);
}

void Dashboard::displaySensors(Device const& device) {
    element<TextBlock>(root, L"RoomName").Text(device.name);
    ToolTipService::SetToolTip(element<Button>(root, L"Rooms"), box_value(hstring(device.name)));
    visible(element<TextBlock>(root, L"Offline"), device.online == false);

    auto temp = element<TextBlock>(root, L"Temp");
    auto humidity = element<TextBlock>(root, L"Humidity");
    temp.Text(device.temperature ? std::format(L"{:.1f}°C", *device.temperature) : L"—");
    humidity.Text(device.humidity ? std::format(L"{:g} %", *device.humidity) : L"—");

    visible(element<StackPanel>(root, L"LightValue"), device.light.has_value());
    visible(element<Shapes::Rectangle>(root, L"Separator"), device.light.has_value());
    if (device.light) {
        auto light = element<TextBlock>(root, L"Light");
        light.Text(std::format(L"{:g}", *device.light));
        ToolTipService::SetToolTip(light, box_value(L"明るさのセンサー値"));
    }
}

void Dashboard::displayAppliances(Device const& device) {
    std::vector<size_t> indices;
    for (size_t index = 0; index < home.appliances.size(); ++index) {
        if (home.appliances[index].deviceId == device.id) {
            indices.push_back(index);
        }
    }

    auto empty = element<TextBlock>(root, L"Empty");
    empty.Text(indices.empty() ? L"このRemoには家電が登録されていません。" : L"");
    visible(empty, indices.empty());

    // エアコンのカードを先に並べ、ほかの家電は元の順序を保つ
    std::stable_partition(indices.begin(), indices.end(),
                          [&](size_t index) { return home.appliances[index].hasAirconControls(); });

    auto left = element<StackPanel>(root, L"Left").Children();
    auto right = element<StackPanel>(root, L"Right").Children();
    int leftHeight = 0;
    int rightHeight = 0;

    for (auto index : indices) {
        auto card = createCard(index);
        if (device.online == false) {
            card.Opacity(0.6);
            card.IsHitTestVisible(false);
            card.IsTabStop(false);
        }

        // 列を選ぶときはエアコンの高さを通常のカード2枚分と見積もる
        int height = home.appliances[index].hasAirconControls() ? 2 : 1;
        if (leftHeight <= rightHeight) {
            left.Append(card);
            leftHeight += height;
        } else {
            right.Append(card);
            rightHeight += height;
        }
    }
}

} // namespace ouchi
