#include "controls.h"
#include "dashboard.h"
#include "app/credentials.h"

#include <winrt/Microsoft.UI.Dispatching.h>
#include <format>
#include <functional>

namespace ouchi {
using namespace winrt;
using namespace xaml;
using namespace controls;
using namespace view;

namespace {
struct Result {
    Home home;
    std::optional<AirconSettings> settings;
    Text error;
};

using BackgroundWork = std::function<void(Result&)>;
using Completion = std::function<void(Dashboard&, Result)>;

fire_and_forget runInBackground(std::weak_ptr<Dashboard> dashboard, BackgroundWork work, Completion finish) {
    auto dispatcher = Microsoft::UI::Dispatching::DispatcherQueue::GetForCurrentThread();
    co_await resume_background();

    Result result;
    try {
        work(result);
    } catch (Error const& error) {
        result.error = error.message;
    } catch (...) {
        result.error = L"APIの応答を処理できませんでした。";
    }

    // 通信中にウィンドウを閉じた場合は、画面を更新しない
    try {
        dispatcher.TryEnqueue([dashboard, finish = std::move(finish), result = std::move(result)]() mutable {
            if (auto owner = dashboard.lock()) {
                finish(*owner, std::move(result));
            }
        });
    } catch (hresult_error const&) {
        // UIスレッドが終了すると処理を登録できない
    }
}

size_t restoredDeviceIndex(Home const& updated, Text const& previousId) {
    for (size_t index = 0; index < updated.devices.size(); ++index) {
        if (updated.devices[index].id == previousId) {
            return index;
        }
    }
    return 0;
}

Text updateTime() {
    SYSTEMTIME now{};
    GetLocalTime(&now);
    return std::format(L"{:02}:{:02}に更新", now.wHour, now.wMinute);
}

} // namespace

void Dashboard::setBusy(bool inProgress) {
    busy = inProgress;
    element<Button>(root, L"SettingsButton").IsEnabled(!busy);
    element<Button>(root, L"Rooms").IsEnabled(!busy && home.devices.size() > 1);
    element<Button>(root, L"Refresh").IsEnabled(!busy);
    element<Grid>(root, L"Cards").IsHitTestVisible(!busy);

    tokenInput.IsEnabled(!busy);
    element<CheckBox>(form, L"Remember").IsEnabled(!busy);
    element<Button>(form, L"Disconnect").IsEnabled(!busy);
    validateForm();

    auto progress = element<ProgressBar>(root, L"Busy");
    progress.IsIndeterminate(busy);
    visible(progress, busy);
    hideNotice();
}

void Dashboard::loadHome(Text newToken, bool remember) {
    if (busy || !isValidToken(newToken)) {
        return;
    }

    setBusy(true);

    auto fetch = [newToken](Result& result) { result.home = fetchHome(newToken); };

    auto finish = [newToken, remember](Dashboard& dashboard, Result result) {
        dashboard.setBusy(false);
        if (!result.error.empty()) {
            dashboard.showNotice(result.error, true);
            return;
        }
        dashboard.applyHome(std::move(result.home), newToken, remember);
    };

    runInBackground(weak_from_this(), std::move(fetch), std::move(finish));
}

void Dashboard::applyHome(Home updated, Text const& newToken, bool remember) {
    // 新しいトークンで家電一覧を取得してから、保存済みのトークンを更新または削除する
    bool tokenChanged = token != newToken;
    if (tokenSaved != remember || (remember && tokenChanged)) {
        bool success = remember ? storeToken(newToken) : deleteStoredToken();
        if (!success) {
            showNotice(L"このPCのトークンを更新できませんでした。保存設定を確認してください。", true);
            return;
        }
    }

    // 更新後に一覧の順序が変わっても、同じRemoを表示する
    size_t index = 0;
    if (!tokenChanged && selectedDevice < home.devices.size()) {
        index = restoredDeviceIndex(updated, home.devices[selectedDevice].id);
    }

    home = std::move(updated);
    token = newToken;
    connected = true;
    tokenSaved = remember;

    selectDevice(index);
    showPage(Page::Remotes);
    element<TextBlock>(root, L"Updated").Text(updateTime());
}

bool Dashboard::canSend(size_t applianceIndex) const {
    if (!connected || busy || page != Page::Remotes) {
        return false;
    }
    if (selectedDevice >= home.devices.size() || applianceIndex >= home.appliances.size()) {
        return false;
    }

    auto const& device = home.devices[selectedDevice];
    return device.online != false && home.appliances[applianceIndex].deviceId == device.id;
}

void Dashboard::sendCommand(size_t applianceIndex, Request request, Text action, Response response) {
    if (!canSend(applianceIndex)) {
        return;
    }

    setBusy(true);

    auto send = [key = token, request = std::move(request), response](Result& result) {
        auto json = sendRequest(key, request);
        if (response == Response::AirconSettings) {
            result.settings = parseAirconSettings(json);
        }
    };

    auto finish = [applianceIndex, action](Dashboard& dashboard, Result result) {
        dashboard.setBusy(false);
        if (!result.error.empty()) {
            dashboard.showNotice(result.error + L"再送信する前に家電の状態を確認してください。", true);
            return;
        }

        auto& appliance = dashboard.home.appliances.at(applianceIndex);
        if (result.settings) {
            appliance.lastSettings = result.settings;
            dashboard.selectDevice(dashboard.selectedDevice);
        }

        dashboard.showNotice(appliance.name + L"に「" + action + L"」を送信しました。");
    };

    runInBackground(weak_from_this(), std::move(send), std::move(finish));
}

} // namespace ouchi
