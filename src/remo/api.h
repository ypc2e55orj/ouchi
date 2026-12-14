#pragma once
#include <optional>
#include <string>
#include <vector>

namespace ouchi {
using Text = std::wstring;
using Choices = std::vector<Text>;

struct Device {
    Text id;
    Text name;
    std::optional<double> temperature;
    std::optional<double> humidity;
    std::optional<double> light;
    std::optional<bool> online;
};

struct AirconMode {
    Text name;
    Choices temperatures;
    Choices volumes;
    Choices vertical;
    Choices horizontal;
};

struct AirconSettings {
    Text mode;
    Text temperature;
    Text volume;
    Text vertical;
    Text horizontal;
    bool powerOff = false;

    bool operator==(AirconSettings const&) const = default;
};

struct Request {
    Text path;
    // 本文が空のPOSTとGETを区別するため、GETだけをstd::nulloptで表す
    std::optional<std::string> body;

    wchar_t const* method() const {
        return body.has_value() ? L"POST" : L"GET";
    }
};

struct Command {
    Text label;
    Text name;
    Request request;
};

struct Appliance {
    Text deviceId;
    Text id;
    Text name;
    Text type;
    Text temperatureUnit;
    std::vector<AirconMode> modes;
    std::optional<AirconSettings> lastSettings;
    std::vector<Command> commands;

    bool hasAirconControls() const {
        return !modes.empty();
    }
};

struct Home {
    std::vector<Device> devices;
    std::vector<Appliance> appliances;
};

struct Error {
    Text message;
};

Home parseHome(Text const& devicesJson, Text const& appliancesJson);
AirconSettings parseAirconSettings(Text const& json);

AirconSettings settingsForMode(AirconMode const& mode, AirconSettings const& previous);
Request airconRequest(Appliance const& appliance, AirconSettings const& settings);
Request buttonRequest(Text const& applianceId, Text const& action, Text const& button);
Request signalRequest(Text const& signalId);

bool isValidToken(Text const& token);
Text sendRequest(Text const& token, Request const& request);
Home fetchHome(Text const& token);
} // namespace ouchi
