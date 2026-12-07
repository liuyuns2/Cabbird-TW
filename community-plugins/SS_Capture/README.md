# SS_Capture — 繁體中文（台服）本地化貢獻

`azur.capture`（作者 **Azur**）0.3.0 的繁體中文（台灣用語）本地化。

SS_Capture 是 SS_RouteCapture 的姊妹插件：兩者共用 `AzurPlugins/plugins/Capture/plugin.cpp` 母源碼，SS_Capture 是**不帶 `AZUR_ROUTE_CAPTURE`** 的變體（純自動捕捉：附近／指定全圖／補充圖鑑三種模式，無路線規劃）。

> 本目錄跟倉庫其餘部分一樣 **只放文本**，不含 `plugin.dll`。
> 和 SS_RouteCapture 不同的是：作者已在 `kibo_jp` 分支**開源了 Capture 源碼**，所以這裡除了繁中 locale，還附上可直接套用的**源碼 build 補丁**（作者只開源了 `plugin.cpp` 與 `locales/zh-CN.json`，沒有 manifest、CMake 也只接了 RouteCapture，無法直接建成成品）。

## 內容

| 路徑 | 說明 |
|---|---|
| `locales/zh-TW.json` | 繁體 locale（`locale: zh-TW`，181 鍵）。插件走 `cabbird.localization`，放進插件 `locales/` 即可在繁中環境載入 |
| `locales/zh-CN.json` | 同繁體內容、`locale` 欄位為 `zh-CN`，讓沒有 zh-TW 選項的宿主也顯示繁體 |
| `Capture-dll-字串對照.txt` | 建出的 `plugin.dll` 內嵌简体字串 → 繁體 的對照（727 個相異字串，來自內嵌的 `kibo_points.tsv`／`capture.lua` 怪物名庫＋UI 狀態文字） |
| `source/SS_Capture-build.patch` | 對 `kibo_jp`（097f60f）`AzurPlugins/` 的源碼補丁：新增 Capture 的 `manifest.json`、`profile/compatibility.profile.json`，並在 `CMakeLists.txt` 加一個不帶 route define 的 build target |
| `source/manifest.json` | 補丁內 manifest 的可讀副本（`id: azur.capture`，由 RouteCapture 的 manifest 改寫） |
| `source/compatibility.profile.json` | 補丁內 profile 的可讀副本（`contract: azur.capture.v1`） |

## 本地化方式

- **locale**：以 `AzurPlugins/plugins/Capture/locales/zh-CN.json`（181 鍵）為來源，做台灣用語修正（插件、刷新、腳本、連線、背包、量詞「隻」等）；0 殘留简体、0 U+FFFD、佔位符 `{0}` 對齊。
- **源碼 build 補法**（`source/`）：作者的 Capture 只有源碼沒有成品。補丁加三樣東西即可與 RouteCapture 並存建置：
  1. `plugins/Capture/manifest.json`（照 RouteCapture 改 `id`／`name`／描述，無 route）；
  2. `plugins/Capture/profile/compatibility.profile.json`（`contract: azur.capture.v1`，`collisionMask` 沿用 `2101249`）；
  3. `CMakeLists.txt` 末尾加一行 `azur_add_plugin(azur_capture Capture plugins/Capture/plugin.cpp)`（不帶 define）。
- **dll 內嵌简体**：母源碼幾乎所有可見中文都走 locale，但內嵌的 `kibo_points.tsv`／`capture.lua`（怪物名庫、UI 狀態）是简体，locale 蓋不到、在台服顯示简体。我方發行的 binary 另做了同長度 UTF-8 patch（解析 PE、只改非執行段、連續 ≥2 CJK run、同長度覆蓋，大小不變）共 727 個相異字串；此處僅附字串對照，**不含 binary**。

## 注意

- 僅在繁體（台灣）語境測試文字；**尚未遊戲內實測**，功能正確性請作者自行驗證。
- 插件為破壞性操作（捕捉＋擊殺），與 Kibo／RarityScan 捕捉、SS_RouteCapture、殺戮光環互斥；**SS_Capture 與 SS_RouteCapture 不能同時啟用**。

---

> **致上游（Azur，简体）**：`source/` 补丁基于 `kibo_jp`（097f60f）；其中 manifest 为我方按 RouteCapture 重建，官方整合时请以自己的为准。建议把 dll 内嵌的可见字符串移入 `locales/`，或在构建阶段以繁体输出内嵌数据；需与 il2cpp 比对的名称保持原样。欢迎整合回上游。
