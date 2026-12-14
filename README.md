# Ouchi

![Ouchiでエアコンと照明を操作する画面](docs/images/dashboard.png)

Nature Remoに登録したエアコンや照明、テレビなどをWindowsから操作できる。

## 起動と接続

1. Windows x64で`bin\Release\Ouchi.exe`を起動する。
2. 「Natureの発行ページを開く」を押し、[Natureの公式ページ](https://home.nature.global/)でアクセストークンを発行する。
3. 「アクセストークン」欄にトークンだけを貼り付け、「接続する」を押す。接続すると家電の一覧が表示される。

「Windows資格情報マネージャーに保存」を選ぶと、接続に成功した時点でトークンが保存され、次回から自動で接続する。

「切断してトークンを削除」を押すと、このPCに保存したトークンが削除される。

## テーマ

「設定」の「テーマ」で「システムと同期」「ライト」「ダーク」から選ぶ。初期設定は「システムと同期」で、Windowsの配色に合わせて切り替わる。選んだテーマは次回の起動時にも適用される。

## 家電の操作

- エアコンは運転モードや温度、風量を選び、「運転を開始」または「設定を送信」を押す。
- エアコンの「停止」、照明やテレビの操作、学習済み信号は、ボタンを押すとすぐに送信される。
- 画面上部の名前を押すとRemoを切り替えられる。「家電とセンサーを更新」を押すと家電一覧とセンサー値を再取得する。どちらの操作でも、エアコンの設定に加えた未送信の変更は破棄される。

送信完了の通知は、APIが操作を受け付けたことを示す。アプリでは家電が信号を受信したかどうかを判定できないため、再送信する前に家電の状態を確認する。

## ビルドとデバッグ

Visual Studio 2026 18.11以降の「C++によるデスクトップ開発」で、C++ツールセットv145とWindows SDK 10.0.26100.0をインストールする。

VS CodeにMicrosoftのC/C++拡張機能`ms-vscode.cpptools`をインストールし、`Ouchi.vcxproj`があるフォルダーを開く。

| 操作 | VS Code | PowerShell |
| --- | --- | --- |
| デバッグ用にビルドする | `Ctrl+Shift+B`で`Debug`を選ぶ | `.\Tools\build.ps1` |
| リリース用にビルドする | `Ctrl+Shift+B`で`Release`を選ぶ | `.\Tools\build.ps1 -Configuration Release` |
| ビルド生成物を削除する | `Ctrl+Shift+B`で`Clean`を選ぶ | `.\Tools\build.ps1 -Clean` |
| 自動テストを実行する | 「タスクの実行」で`Test`を選ぶ | `.\Tools\build.ps1 -RunTests` |

VS Codeの「実行とデバッグ」で起動構成を選び、`F5`を押す。`Debug`はアプリを、`Debug (Test)`は[自動テスト](tests)をビルドして起動する。

GoogleTestで[APIの処理](tests/remo)と[画面の動作](tests/ui)を検証する。テストは保存済みのトークンを使わず、外部と通信しない。

## コード構成

[src/app](src/app)でWin32のウィンドウを作成し、XAML Islandsで[WinUI 3の画面](src/ui)を組み込む。[src/remo](src/remo)ではWinHTTPで[Nature Remo Cloud API](https://swagger.nature.global/)と通信する。
