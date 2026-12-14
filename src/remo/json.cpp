#include "api.h"

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Data.Json.h>
#include <algorithm>

namespace ouchi {
namespace {
using namespace winrt::Windows::Data::Json;

// APIの応答では、項目自体がない場合と値がnullの場合がある
bool hasType(JsonObject const& object, wchar_t const* key, JsonValueType type) {
    return object && object.HasKey(key) && object.Lookup(key).ValueType() == type;
}

Text textField(JsonObject const& object, wchar_t const* key, Text const& fallback = {}) {
    if (!hasType(object, key, JsonValueType::String)) {
        return fallback;
    }

    auto value = object.GetNamedString(key);
    return value.empty() ? fallback : Text(value);
}

JsonObject objectField(JsonObject const& object, wchar_t const* key) {
    if (!hasType(object, key, JsonValueType::Object)) {
        return nullptr;
    }
    return object.GetNamedObject(key);
}

JsonArray arrayField(JsonObject const& object, wchar_t const* key) {
    if (!hasType(object, key, JsonValueType::Array)) {
        return nullptr;
    }
    return object.GetNamedArray(key);
}

std::optional<double> sensorValue(JsonObject const& events, wchar_t const* key) {
    auto reading = objectField(events, key);
    if (!hasType(reading, L"val", JsonValueType::Number)) {
        return std::nullopt;
    }
    return reading.GetNamedNumber(L"val");
}

Device readDevice(JsonObject const& object) {
    auto events = objectField(object, L"newest_events");
    Device device;
    device.id = object.GetNamedString(L"id");
    device.name = textField(object, L"name", L"Nature Remo");

    device.temperature = sensorValue(events, L"te");
    device.humidity = sensorValue(events, L"hu");
    device.light = sensorValue(events, L"il");

    if (hasType(object, L"online", JsonValueType::Boolean)) {
        device.online = object.GetNamedBoolean(L"online");
    }
    return device;
}

AirconSettings readSettings(JsonObject const& object) {
    return {
        .mode = textField(object, L"mode"),
        .temperature = textField(object, L"temp"),
        .volume = textField(object, L"vol"),
        .vertical = textField(object, L"dir"),
        .horizontal = textField(object, L"dirh"),
        .powerOff = textField(object, L"button") == L"power-off",
    };
}

Choices readChoices(JsonObject const& mode, wchar_t const* key) {
    Choices choices;
    auto values = arrayField(mode, key);
    if (!values) {
        return choices;
    }

    for (auto const& value : values) {
        if (value.ValueType() == JsonValueType::String) {
            choices.emplace_back(value.GetString());
        }
    }
    return choices;
}

void readAircon(Appliance& appliance, JsonObject const& object) {
    if (auto previous = objectField(object, L"settings")) {
        appliance.lastSettings = readSettings(previous);
        appliance.temperatureUnit = textField(previous, L"temp_unit");
    }

    auto aircon = objectField(object, L"aircon");
    appliance.temperatureUnit = textField(aircon, L"tempUnit", appliance.temperatureUnit);

    auto modes = objectField(objectField(aircon, L"range"), L"modes");
    if (!modes) {
        return;
    }

    for (auto const& entry : modes) {
        if (entry.Value().ValueType() != JsonValueType::Object) {
            continue;
        }

        auto range = entry.Value().GetObject();
        appliance.modes.push_back({
            .name = Text(entry.Key()),
            .temperatures = readChoices(range, L"temp"),
            .volumes = readChoices(range, L"vol"),
            .vertical = readChoices(range, L"dir"),
            .horizontal = readChoices(range, L"dirh"),
        });
    }
}

void readButtons(Appliance& appliance, JsonObject const& object, wchar_t const* action) {
    auto buttons = arrayField(objectField(object, action), L"buttons");
    if (!buttons || appliance.id.empty()) {
        return;
    }

    for (auto const& item : buttons) {
        auto button = item.GetObject();
        auto name = textField(button, L"name");
        if (name.empty()) {
            continue;
        }

        auto label = textField(button, L"label", name);
        appliance.commands.push_back({label, name, buttonRequest(appliance.id, action, name)});
    }
}

void readSignals(Appliance& appliance, JsonObject const& object) {
    auto signals = arrayField(object, L"signals");
    if (!signals) {
        return;
    }

    for (auto const& item : signals) {
        auto signal = item.GetObject();
        auto name = textField(signal, L"name");
        auto id = textField(signal, L"id");
        if (name.empty() || id.empty()) {
            continue;
        }

        appliance.commands.push_back({name, name, signalRequest(id)});
    }
}

Appliance readAppliance(JsonObject const& object) {
    Appliance appliance;
    appliance.id = object.GetNamedString(L"id");
    appliance.name = textField(object, L"nickname", L"名前のない家電");
    appliance.type = textField(object, L"type");
    appliance.deviceId = textField(objectField(object, L"device"), L"id");

    readAircon(appliance, object);
    for (auto action : {L"light", L"tv", L"light_projector"}) {
        readButtons(appliance, object, action);
    }
    readSignals(appliance, object);
    return appliance;
}

} // namespace

Home parseHome(Text const& devicesJson, Text const& appliancesJson) try {
    Home home;
    for (auto const& item : JsonArray::Parse(devicesJson)) {
        home.devices.push_back(readDevice(item.GetObject()));
    }

    for (auto const& item : JsonArray::Parse(appliancesJson)) {
        auto object = item.GetObject();
        auto appliance = readAppliance(object);
        auto matches = [&](Device const& device) { return device.id == appliance.deviceId; };

        // デバイス一覧に対応するRemoがなくても、家電を画面から選べるようにする
        if (std::none_of(home.devices.begin(), home.devices.end(), matches)) {
            Device device;
            device.id = appliance.deviceId;
            device.name = textField(objectField(object, L"device"), L"name", L"その他の家電");
            home.devices.push_back(std::move(device));
        }

        home.appliances.push_back(std::move(appliance));
    }
    return home;
} catch (winrt::hresult_error const&) {
    throw Error{L"家電またはセンサーのデータを読み取れませんでした。"};
}

AirconSettings parseAirconSettings(Text const& json) try {
    auto object = JsonObject::Parse(json);
    if (!object.HasKey(L"button") || !object.HasKey(L"mode")) {
        throw Error{L"APIの応答にエアコンの電源状態または運転モードが含まれていません。"};
    }
    return readSettings(object);
} catch (winrt::hresult_error const&) {
    throw Error{L"APIの応答からエアコンの設定を読み取れませんでした。"};
}

} // namespace ouchi
