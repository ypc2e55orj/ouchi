#include "api.h"

#include <windows.h>
#include <winhttp.h>
#include <winrt/Windows.Foundation.h>
#include <algorithm>
#include <format>
#include <memory>

namespace ouchi {
namespace {
using HttpHandle = std::unique_ptr<void, decltype(&WinHttpCloseHandle)>;
constexpr int connectTimeoutMs = 8000;
constexpr int transferTimeoutMs = 12000;
constexpr size_t maxResponseBytes = 16 * 1024 * 1024;

void checkHttp(bool success) {
    if (success) {
        return;
    }
    if (GetLastError() == ERROR_WINHTTP_TIMEOUT) {
        throw Error{L"通信がタイムアウトしました。"};
    }
    throw Error{L"Nature Remo Cloud APIに接続できません。ネットワーク接続を確認してください。"};
}

void checkResponseStatus(HINTERNET request) {
    DWORD code{};
    DWORD length = sizeof(code);
    checkHttp(WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr,
                                  &code, &length, nullptr));

    if (code == 401 || code == 403) {
        throw Error{L"認証できません。トークンと操作権限を確認してください。"};
    }
    if (code == 429) {
        throw Error{L"APIの利用上限に達しました。しばらく待ってからもう一度お試しください。"};
    }
    if (code < 200 || code >= 300) {
        throw Error{std::format(L"APIの呼び出しに失敗しました。HTTP {}", code)};
    }
}

Text readResponseBody(HINTERNET request) {
    std::string json;
    char buffer[8192];
    for (;;) {
        DWORD count{};
        checkHttp(WinHttpReadData(request, buffer, sizeof(buffer), &count));
        if (!count) {
            break;
        }
        if (json.size() + count > maxResponseBytes) {
            throw Error{L"APIの応答が16 MiBを超えました。"};
        }

        json.append(buffer, count);
    }
    return Text(winrt::to_hstring(json));
}

} // namespace

bool isValidToken(Text const& token) {
    return !token.empty() &&
           std::all_of(token.begin(), token.end(), [](wchar_t c) { return c >= 33 && c <= 126; });
}

Text sendRequest(Text const& token, Request const& request) {
    if (!isValidToken(token)) {
        throw Error{L"アクセストークンを確認してください。"};
    }

    HttpHandle session(WinHttpOpen(L"Ouchi/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0),
                       WinHttpCloseHandle);
    checkHttp(session && WinHttpSetTimeouts(session.get(), connectTimeoutMs, connectTimeoutMs,
                                            transferTimeoutMs, transferTimeoutMs));

    HttpHandle server(WinHttpConnect(session.get(), L"api.nature.global", INTERNET_DEFAULT_HTTPS_PORT, 0),
                      WinHttpCloseHandle);
    checkHttp(server != nullptr);

    HttpHandle handle(WinHttpOpenRequest(server.get(), request.method(), request.path.c_str(), nullptr,
                                         nullptr, nullptr, WINHTTP_FLAG_SECURE),
                      WinHttpCloseHandle);

    // 転送先のサーバーにトークンを送らないよう、自動転送を無効にする
    DWORD policy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    checkHttp(handle &&
              WinHttpSetOption(handle.get(), WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof(policy)));

    Text headers = L"Authorization: Bearer " + token + L"\r\nAccept: application/json\r\n";
    if (request.body) {
        headers += L"Content-Type: application/x-www-form-urlencoded\r\n";
    }

    auto body = request.body.value_or("");
    auto size = static_cast<DWORD>(body.size());
    checkHttp(WinHttpSendRequest(handle.get(), headers.c_str(), DWORD(-1), size ? body.data() : nullptr, size,
                                 size, 0));
    checkHttp(WinHttpReceiveResponse(handle.get(), nullptr));

    checkResponseStatus(handle.get());
    return readResponseBody(handle.get());
}

Home fetchHome(Text const& token) {
    auto devices = sendRequest(token, {L"/1/devices", std::nullopt});
    auto appliances = sendRequest(token, {L"/1/appliances", std::nullopt});
    return parseHome(devices, appliances);
}

} // namespace ouchi
