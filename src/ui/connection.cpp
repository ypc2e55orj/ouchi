#include "controls.h"
#include "dashboard.h"
#include "app/credentials.h"

namespace ouchi {
using namespace winrt;
using namespace xaml;
using namespace controls;
using namespace view;

namespace {
Text trimToken(std::wstring_view input) {
    constexpr auto whitespace = L" \t\r\n";
    auto first = input.find_first_not_of(whitespace);
    if (first == std::wstring_view::npos) {
        return {};
    }

    auto last = input.find_last_not_of(whitespace);
    return Text(input.substr(first, last - first + 1));
}

} // namespace

void Dashboard::start() {
    try {
        token = readStoredToken();
        tokenSaved = !token.empty();
        if (tokenSaved) {
            resetForm();
            loadHome(token, true);
        }
    } catch (Error const& error) {
        showNotice(error.message, true);
    }
}

void Dashboard::initializeForm() {
    tokenInput.Header(box_value(L"アクセストークン"));
    tokenInput.PasswordRevealMode(PasswordRevealMode::Hidden);
    tokenInput.CornerRadius({8, 8, 8, 8});
    tokenInput.Height(72);
    element<Grid>(form, L"TokenField").Children().Append(tokenInput);

    tokenInput.PasswordChanged([this](auto&&, auto&&) { validateForm(); });
    element<CheckBox>(form, L"Remember").Click([this](auto&&, auto&&) { validateForm(); });

    element<Button>(form, L"Submit").Click([this](auto&&, auto&&) {
        auto input = trimToken(tokenInput.Password());
        bool remember = element<CheckBox>(form, L"Remember").IsChecked().Value();
        loadHome(input.empty() ? token : input, remember);
    });
    element<Button>(form, L"Disconnect").Click([this](auto&&, auto&&) { disconnect(); });
}

void Dashboard::resetForm() {
    auto button = element<Button>(form, L"Disconnect");
    visible(button, !token.empty());
    button.Content(box_value(tokenSaved ? L"切断してトークンを削除" : L"切断する"));

    tokenInput.Password(L"");
    tokenInput.PlaceholderText(token.empty() ? L"トークンを貼り付けてください"
                                             : L"空欄のままなら現在のトークンを使います");
    element<CheckBox>(form, L"Remember").IsChecked(tokenSaved);
    validateForm();
}

void Dashboard::validateForm() {
    auto input = trimToken(tokenInput.Password());
    bool remember = element<CheckBox>(form, L"Remember").IsChecked().Value();
    bool valid = isValidToken(input.empty() ? token : input);
    element<Button>(form, L"Submit").IsEnabled(!busy && valid);

    auto hint = element<TextBlock>(form, L"Hint");
    if (!input.empty() && !valid) {
        hint.Text(L"空白を含めずに、トークンだけを貼り付けてください。");
    } else if (!remember && tokenSaved) {
        hint.Text(L"接続に成功すると、このPCに保存したトークンを削除します。");
    } else if (remember) {
        hint.Text(L"次回からは起動時に自動で接続します。");
    } else {
        hint.Text(L"次回の起動時にトークンをもう一度入力してください。");
    }
}

void Dashboard::updateConnectionStatus() {
    auto status = element<TextBlock>(root, L"Status");
    status.Text(connected ? L"接続済み" : L"未接続");
    status.Foreground(brush(connected ? L"OuchiConnected" : secondaryText));
    element<Shapes::Ellipse>(root, L"Dot").Fill(brush(connected ? L"OuchiConnected" : secondaryText));
    element<Border>(root, L"Badge").Background(brush(connected ? L"OuchiConnectedFill" : L"OuchiMuted"));
}

void Dashboard::disconnect() {
    if (tokenSaved && !deleteStoredToken()) {
        showNotice(L"このPCに保存したトークンを削除できませんでした。", true);
        return;
    }

    home = {};
    selectedDevice = 0;
    token.clear();
    connected = false;
    tokenSaved = false;

    element<StackPanel>(root, L"Left").Children().Clear();
    element<StackPanel>(root, L"Right").Children().Clear();
    element<Button>(root, L"Rooms").Flyout(nullptr);

    showPage(Page::Settings);
    showNotice(L"切断しました。");
}

} // namespace ouchi
