#pragma once
#include <windows.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>

#include "sample_home.h"
#include "ui/dashboard.h"
#include <gtest/gtest.h>

namespace ouchi {
class DashboardTest : public testing::Test {
protected:
    void SetUp() override;
    void TearDown() override;

    template <typename T> T control(wchar_t const* name) const {
        return dashboard->root.FindName(name).as<T>();
    }

    void arrange(float width, float height);
    void showRemotes(Home home = sampleHome());
    void showSettings();
    void returnToRemotes();
    void selectDevice(size_t index);
    void setBusy(bool busy);
    bool canSend(size_t applianceIndex) const;
    controls::StackPanel showMode(Text const& mode);

    std::shared_ptr<Dashboard> dashboard;

private:
    HWND window = nullptr;
    xaml::Hosting::DesktopWindowXamlSource source{nullptr};
};

} // namespace ouchi
