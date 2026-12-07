# SS_RouteCapture — 繁體中文（台服）本地化貢獻

`azur.route-capture`（作者 **Azur**）**0.4.3-test** 的繁體中文（台灣用語）本地化。

> **版本線**：這個插件已被上游 Cabbird（`CarolBcsi/Cabbird`）在 1.5.2 收為**內建插件**（`plugins/RouteCapture`，id `azur.route-capture`，內建基準 version 0.3.11）；作者 Azur 的獨立發佈線（[`LA-Sakuya/Cabbird`](https://github.com/LA-Sakuya/Cabbird) 的 `kibo_jp` 分支）已推進到 **0.4.3-test**。
> 本目錄跟倉庫其餘部分一樣 **只放文本**：這裡不含 `plugin.dll`，只提供繁中 locale 與 dll 字串對照記錄，可直接併進插件的 `locales/`。

## 0.4.x 新增功能（本地化已覆蓋）

- 自動放生本次捕捉到的普通奇波；
- 單次捕捉上限設定（0 為不限，抓滿自動停止）；
- 星結卡不足時自動快速製卡；
- （0.4.2）遮蔽放生時的素材返還彈窗；
- （0.4.3）優化點位判定邏輯（內部邏輯，不涉顯示字串）。

## 內容

| 路徑 | 說明 |
|---|---|
| `locales/zh-TW.json` | 繁體 locale（`locale: zh-TW`，193 鍵）。插件 manifest 已宣告 `cabbird.localization`，放進插件 `locales/` 即可在繁中環境載入 |
| `locales/zh-CN.json` | 同繁體內容、`locale` 欄位為 `zh-CN`，讓沒有 zh-TW 選項的宿主也顯示繁體；官方若已支援 zh-TW 可忽略 |
| `RouteCapture-dll-字串對照.txt` | 0.4.3 `plugin.dll` 內硬編碼简体字串 → 繁體 的對照（1217 個相異字串，多為怪物名庫＋UI／log 狀態文字） |

## 本地化方式

- **locale**：193 鍵，以官方 zh-CN 為來源、做台灣用語修正（插件、刷新、腳本、連線、背包、量詞「隻」等）；既有鍵沿用舊版校正過的譯文，放生／捕捉上限／製卡等新鍵另行翻譯；0 殘留简体、0 U+FFFD、佔位符 `{0}` 對齊。0.4.3 與 0.4.2 的 locale 內容完全相同（0.4.3 優化的是點位判定邏輯、不涉字串，已逐鍵比對 0 增刪改）。
- **dll 內硬編碼简体**（locale 蓋不到、在台服顯示简体）：我方發行的 binary（取自 Azur 0.4.3-test）另做了同長度 UTF-8 patch（解析 PE、只改非執行段、連續 ≥2 CJK run、同長度覆蓋，大小不變，掃 2694 run／改 1217 相異字串／0 跳過）；此處僅附字串對照，**不含 binary**。

## 注意

- 僅在繁體（台灣）語境測試文字；**尚未遊戲內實測**。
- 插件為破壞性操作（捕捉＋擊殺＋放生，放生不可逆），與 Kibo／RarityScan 捕捉、SS_Capture、殺戮光環互斥。

---

> **致上游（Azur，简体）**：源码在 `kibo_jp` 分支 `AzurPlugins/plugins/RouteCapture`（该目录是薄壳：`plugin.cpp` 以 `#define AZUR_ROUTE_CAPTURE` 引入 `plugins/Capture` 的实现，并共用 `AzurPlugins/common/`）。建议从源码端把 dll 内可见字符串移入 `locales/`。本目录按仓库惯例仅保留文本贡献、不附源码 patch，欢迎整合回上游。
