#include "credentials.h"

#include <windows.h>
#include <wincred.h>
#include <memory>

namespace ouchi {
namespace {
// 旧版で保存したトークンを引き続き読み込めるよう、資格情報の識別子は変更しない
constexpr wchar_t target[] = L"NatureRemoWindowsUI/CloudAPI";
} // namespace

Text readStoredToken() {
    PCREDENTIALW data{};
    if (!CredReadW(target, CRED_TYPE_GENERIC, 0, &data)) {
        if (GetLastError() == ERROR_NOT_FOUND) {
            return {};
        }
        throw Error{L"保存したトークンを読み込めません。設定画面で入力し直してください。"};
    }

    std::unique_ptr<void, decltype(&CredFree)> holder(data, CredFree);
    if (!data->CredentialBlob || data->CredentialBlobSize % sizeof(wchar_t)) {
        throw Error{L"保存したトークンの形式が正しくありません。"};
    }
    return Text(reinterpret_cast<wchar_t*>(data->CredentialBlob), data->CredentialBlobSize / sizeof(wchar_t));
}

bool deleteStoredToken() {
    return CredDeleteW(target, CRED_TYPE_GENERIC, 0) || GetLastError() == ERROR_NOT_FOUND;
}

bool storeToken(Text const& token) {
    if (token.size() > CRED_MAX_CREDENTIAL_BLOB_SIZE / sizeof(wchar_t)) {
        return false;
    }

    CREDENTIALW data{};
    data.Type = CRED_TYPE_GENERIC;
    data.TargetName = const_cast<wchar_t*>(target);
    data.Persist = CRED_PERSIST_LOCAL_MACHINE;
    data.CredentialBlobSize = static_cast<DWORD>(token.size() * sizeof(wchar_t));
    data.CredentialBlob = reinterpret_cast<BYTE*>(const_cast<wchar_t*>(token.data()));

    return CredWriteW(&data, 0);
}

} // namespace ouchi
