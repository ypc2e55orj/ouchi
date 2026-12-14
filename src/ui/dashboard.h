#pragma once
#include "remo/api.h"

#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <functional>
#include <memory>

namespace ouchi {
namespace xaml = winrt::Microsoft::UI::Xaml;
namespace controls = xaml::Controls;

class Dashboard : public std::enable_shared_from_this<Dashboard> {
public:
    explicit Dashboard(xaml::ElementTheme preference = xaml::ElementTheme::Default, bool systemDark = false);
    ~Dashboard();
    void start();
    void updateSystemTheme(bool dark);

    controls::Grid root{nullptr};
    std::function<bool(xaml::ElementTheme)> saveTheme;

private:
    enum class Page { Settings, Remotes };
    enum class Response { Acknowledgement, AirconSettings };

    controls::Grid form{nullptr};
    controls::PasswordBox tokenInput;
    xaml::DispatcherTimer noticeTimer;

    xaml::ElementTheme themePreference;
    bool systemDark;
    bool useDarkColors() const;
    void initializeTheme();
    void applyTheme();

    Page page = Page::Settings;
    Home home;
    size_t selectedDevice = 0;

    Text token;
    bool tokenSaved = false;

    bool connected = false;
    bool busy = false;

    void showPage(Page nextPage);
    void updateLayout(double width);
    void showNotice(Text const& message, bool error = false);
    void hideNotice();

    void initializeForm();
    void resetForm();
    void validateForm();
    void updateConnectionStatus();
    void disconnect();

    void setBusy(bool inProgress);
    void loadHome(Text newToken, bool remember);
    void applyHome(Home updated, Text const& newToken, bool remember);
    bool canSend(size_t applianceIndex) const;
    void sendCommand(size_t applianceIndex, Request request, Text action,
                     Response response = Response::Acknowledgement);

    void selectDevice(size_t index);
    void populateDeviceMenu();
    void displaySensors(Device const& device);
    void displayAppliances(Device const& device);
    controls::Grid createCard(size_t applianceIndex);
    void showCommands(controls::Grid const& area, size_t applianceIndex, bool expanded);

    void showClimate(controls::Grid const& container, size_t applianceIndex, AirconSettings previous);
    void addModeButtons(controls::Grid const& container, controls::Grid const& buttons, size_t applianceIndex,
                        std::shared_ptr<AirconSettings> const& draft);
    void sendAirconSettings(size_t applianceIndex, AirconSettings settings);

#ifdef OUCHI_TEST
    friend class DashboardTest;
#endif
};
} // namespace ouchi
