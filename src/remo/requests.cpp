#include "api.h"

#include <winrt/Windows.Foundation.h>
#include <algorithm>
#include <cctype>

namespace ouchi {
namespace {
std::string urlEncode(Text const& value) {
    std::string out;
    constexpr char digits[] = "0123456789ABCDEF";
    for (unsigned char ch : winrt::to_string(value)) {
        if (std::isalnum(ch) || ch == '-' || ch == '_' || ch == '.' || ch == '~') {
            out += ch;
        } else {
            out += '%';
            out += digits[ch >> 4];
            out += digits[ch & 15];
        }
    }
    return out;
}

Text encodedId(Text const& id) {
    if (id.empty() || id == L"." || id == L"..") {
        throw Error{L"家電または信号のIDが正しくありません。"};
    }

    auto value = urlEncode(id);
    return Text(value.begin(), value.end());
}

Text appliancePath(Text const& id, Text const& action) {
    return L"/1/appliances/" + encodedId(id) + L"/" + action;
}

Text selectValue(Choices const& values, Text const& previous, size_t fallbackIndex = 0) {
    if (values.empty()) {
        return {};
    }
    if (std::find(values.begin(), values.end(), previous) != values.end()) {
        return previous;
    }
    return values[fallbackIndex];
}

} // namespace

AirconSettings settingsForMode(AirconMode const& mode, AirconSettings const& previous) {
    // 運転モードの変更後も指定できる値は引き継ぐ
    // 以前の値を指定できない場合は、温度には候補の中央の値を、ほかの項目には先頭の値を使う
    return {
        .mode = mode.name,
        .temperature = selectValue(mode.temperatures, previous.temperature, mode.temperatures.size() / 2),
        .volume = selectValue(mode.volumes, previous.volume),
        .vertical = selectValue(mode.vertical, previous.vertical),
        .horizontal = selectValue(mode.horizontal, previous.horizontal),
        .powerOff = previous.powerOff,
    };
}

Request airconRequest(Appliance const& appliance, AirconSettings const& settings) {
    auto const& modes = appliance.modes;
    auto mode = std::find_if(modes.begin(), modes.end(),
                             [&](auto const& candidate) { return candidate.name == settings.mode; });
    if (mode == modes.end()) {
        throw Error{L"このエアコンは指定した運転モードに対応していません。"};
    }

    if (settingsForMode(*mode, settings) != settings) {
        throw Error{L"選んだ運転モードでは、この設定を使えません。"};
    }

    std::string body = "operation_mode=" + urlEncode(settings.mode);
    body += "&temperature=" + urlEncode(settings.temperature);
    body += "&temperature_unit=" + urlEncode(appliance.temperatureUnit);
    body += "&air_volume=" + urlEncode(settings.volume);
    body += "&air_direction=" + urlEncode(settings.vertical);
    body += "&air_direction_h=" + urlEncode(settings.horizontal);
    body += settings.powerOff ? "&button=power-off" : "&button=";

    return {appliancePath(appliance.id, L"aircon_settings"), std::move(body)};
}

Request buttonRequest(Text const& applianceId, Text const& action, Text const& button) {
    return {appliancePath(applianceId, action), "button=" + urlEncode(button)};
}

Request signalRequest(Text const& signalId) {
    return {L"/1/signals/" + encodedId(signalId) + L"/send", ""};
}

} // namespace ouchi
