#include "controls.h"
#include "dashboard.h"

namespace ouchi::view {
using namespace winrt;
using namespace xaml;

namespace {
struct ThemeColor {
    wchar_t const* name;
    unsigned light;
    unsigned dark;
};

constexpr ThemeColor palette[] = {
    {L"OuchiPage", 0xF3F5F4, 0x161D20},         {L"OuchiSurface", 0xFFFFFF, 0x20292D},
    {L"OuchiBorder", 0xDFE6E4, 0x39464B},       {L"OuchiText", 0x223438, 0xECF2F0},
    {L"OuchiSecondary", 0x52666A, 0xB1C0C1},    {L"OuchiMuted", 0xEFF3F2, 0x2C383D},
    {L"OuchiBanner", 0xDCEBE6, 0x273D40},       {L"OuchiSeparator", 0xBACFC9, 0x486162},

    {L"OuchiAccent", 0x2B6662, 0xA3D7CB},       {L"OuchiAccentFill", 0xE2F0EB, 0x304B49},
    {L"OuchiConnected", 0x256950, 0xA2D9BD},    {L"OuchiConnectedFill", 0xE4F1E9, 0x263F36},
    {L"OuchiDanger", 0x983D42, 0xF6B3AF},       {L"OuchiDangerFill", 0xFBEDEC, 0x493135},
    {L"OuchiNotice", 0x273B40, 0x3A5156},       {L"OuchiErrorNotice", 0x873E42, 0x854247},

    {L"OuchiFeedback", 0x000000, 0xFFFFFF},     {L"OuchiSelected", 0x356F68, 0x9DCCC1},
    {L"OuchiSelectedText", 0xFFFFFF, 0x153936},

    {L"OuchiBlue", 0x3C6686, 0xA7CBE3},         {L"OuchiBlueFill", 0xE7EFF5, 0x2F424F},
    {L"OuchiGold", 0x886125, 0xEAC98F},         {L"OuchiGoldFill", 0xF7EEDC, 0x493D2B},
    {L"OuchiPurple", 0x675881, 0xCEBEDF},       {L"OuchiPurpleFill", 0xF1ECF5, 0x40394D},
    {L"OuchiHeatStart", 0xDFB077, 0xDFB077},    {L"OuchiHeatEnd", 0xC47252, 0xC47252},

    {L"OuchiRug", 0xF8F2E9, 0x536063},          {L"OuchiWindow", 0xFCFBF6, 0x798A89},
    {L"OuchiCurtain", 0xB5C7C3, 0x566E70},      {L"OuchiCurtainFold", 0x99AFAB, 0x465C60},
    {L"OuchiPot", 0xFEFAF2, 0xBAC4BF},
};
} // namespace

Media::SolidColorBrush brush(wchar_t const* name) {
    return Application::Current().Resources().Lookup(box_value(hstring(name))).as<Media::SolidColorBrush>();
}

void setPalette(bool dark) {
    // XAMLとC++でブラシを共有し、入力中の値や家電の選択状態を保ったまま色を変更する
    auto resources = Application::Current().Resources();
    for (auto const& entry : palette) {
        auto rgb = dark ? entry.dark : entry.light;
        Windows::UI::Color color{255, BYTE(rgb >> 16), BYTE(rgb >> 8), BYTE(rgb)};
        auto key = box_value(hstring(entry.name));

        if (resources.HasKey(key)) {
            resources.Lookup(key).as<Media::SolidColorBrush>().Color(color);
        } else {
            resources.Insert(key, Media::SolidColorBrush(color));
        }
    }
}

} // namespace ouchi::view

namespace ouchi {
using namespace xaml;

bool Dashboard::useDarkColors() const {
    return themePreference == ElementTheme::Dark || (themePreference == ElementTheme::Default && systemDark);
}

void Dashboard::initializeTheme() {
    auto picker = view::element<controls::ComboBox>(root, L"ThemePicker");
    picker.SelectedIndex(static_cast<int>(themePreference));
    applyTheme();

    picker.SelectionChanged([this](auto&& sender, auto&&) {
        auto index = sender.template as<controls::ComboBox>().SelectedIndex();
        if (index < 0 || index > 2) {
            return;
        }

        themePreference = static_cast<ElementTheme>(index);
        applyTheme();
        if (saveTheme && !saveTheme(themePreference)) {
            showNotice(L"テーマを保存できませんでした。次回の起動時には以前の設定が適用されます。", true);
        }
    });
}

void Dashboard::updateSystemTheme(bool dark) {
    if (systemDark == dark) {
        return;
    }
    systemDark = dark;
    if (themePreference == ElementTheme::Default) {
        applyTheme();
    }
}

void Dashboard::applyTheme() {
    bool dark = useDarkColors();
    auto theme = dark ? ElementTheme::Dark : ElementTheme::Light;
    if (root.RequestedTheme() != ElementTheme::Default && root.RequestedTheme() != theme) {
        view::setPalette(dark);
    }
    root.RequestedTheme(theme);

    auto icon = view::element<controls::FontIcon>(root, L"ThemeIcon");
    if (themePreference == ElementTheme::Default) {
        icon.Glyph(L"\uE7F4");
    } else {
        icon.Glyph(dark ? L"\uE708" : L"\uE706");
    }
}

} // namespace ouchi
