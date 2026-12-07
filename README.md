# Cabbird-TW — 繁體中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
![servers](https://img.shields.io/badge/%E4%BC%BA%E6%9C%8D-%E5%9C%8B%E9%9A%9B%2F%E6%97%A5%2F%E9%99%B8%20%E9%80%9A%E7%94%A8-brightgreen)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

**Cabbird 是《藍色星原：旅謠》的遊戲內插件平台**，用一個啟動器掛載多個插件，把各種輔助功能收在同一個中文選單裡。這裡是由 **liuyuns2** 維護的 **繁體中文（台灣用語）整合版**，內含 **35 個插件**（29 內建 ＋ 6 社群）。

> 🀄 **介面全繁體**，台灣用語校正過，字型用完整字形（繁體字不缺字）。
> 🌏 **三服通用**：國際服（台港澳）／日服／陸服都能用，啟動器裡選對應客戶端即可；介面語言不受伺服器影響。
> 🧩 可和姊妹作 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時使用（雙注入）。

---

## 📥 下載與安裝

1. 到 **[Releases](https://github.com/liuyuns2/Cabbird-TW/releases)** 下載最新的 `Cabbird-TC-1.5.2.zip`（完整運行包，已含 35 個插件）。
2. 解壓到任意資料夾（建議全英文路徑）。系統需先裝好 **Visual C++ x64 執行庫**。
3. 執行資料夾裡的 **`CabbirdLauncher.exe`**。
4. 在啟動器裡 **選擇客戶端**（國際／日服／陸服），確認 **啟動器目錄** 與 **遊戲目錄**（要直接含 `AzurPromilia.exe`），關閉遊戲後按 **啟動**。
5. 進遊戲後，選單預設按 **`Insert`** 開／關。若介面仍是简体，到遊戲內 **設定 → 介面語言 → 繁體中文** 切換（本整合預設已走 `zh-TW`）。

> 💡 更新運行包前先關遊戲和啟動器。首次執行會自動生成設定檔，發佈包不含個人設定。

## ✨ 插件亮點

完整 35 個插件（29 內建 ＋ 6 社群）全部繁中。常用的幾個：

| 插件 | 做什麼 |
| --- | --- |
| **BuffTools（增益工具）** | 遊戲增益相關設定 |
| **DamageReplay（傷害重放）** | 記錄並回放自己與在場隊友的傷害、事件次數 |
| **RarityScan（稀有度掃描）** | 掃描附近奇波稀有度、分類 |
| **MapMarkers（地圖標記）** | 地圖標記（含採集點、寶箱等） |
| **RouteCapture（路線捕捉，內建 0.4.3）** | 星結自動捕捉，可按族／進化線／系別或整張地圖規劃路線，含自動放生、捕捉上限、自動製卡 |
| **AutoMill（自動石磨，社群 0.1.2）** | 石磨自動把作物加工成麵粉／薯泥／醬等，可按手動目標或黑白名單排隊、做完自動領取 |
| **HomeInventory（家園倉庫）** | 家園倉庫匯出 |
| **AzurTeleport（傳送）** | 座標／傳送點傳送，含雷達掃描 |
| **KiboRelease（放生）** | 批次放生（不可逆，會先確認） |
| **KillAura（殺戮光環）** / **SkinChanger（換膚）** | 殺戮光環 ／ 本地換膚 |

> 功能可用性看遊戲版本與當前場景；選單會顯示目前可用狀態與原因。部分插件為破壞性操作（捕捉＋擊殺＋放生等），彼此可能互斥，選單會提示。**遊戲更新後請用配套版本。**

## 🀄 繁體中文整合做了什麼

- **真正的 `zh-TW` 語言管線**：i18n 新增 `Locale::ZhTw`，`auto` 時偵測 `zh-TW`/`zh-HK`/`zh-MO`/`zh-Hant` 都走繁體。
- **遊戲內可選「繁體中文」**：設定頁的「介面語言」下拉多一項繁體中文。
- **完整字形**：字形範圍改 `GetGlyphRangesChineseFull()`，繁體字不缺字。
- **35 插件繁中**：29 內建 ＋ 6 社群插件的 locale 全部繁體；少數插件 dll 內嵌的简体字串另做同長度 binary patch。
- **三服 profile**：國際／日／陸三服相容資料都在。

## 🧩 搭配 Kibo 一起用（雙注入）

Cabbird 可和 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時掛載（Cabbird 選單預設 `Insert`、Kibo 預設 `PageUp`，預設不衝突）。從 Kibo 啟動器勾「同時載入 Cabbird」並選 Cabbird 運行包目錄，即可一次雙注入。

## ⚠️ 使用前須知

- 這是**第三方遊戲工具**，請自行評估風險、自負使用責任；本專案與遊戲官方、上游團隊無隸屬關係。
- 部分插件（放生等）操作**不可逆**，執行前選單會確認。
- 遊戲每次更新都可能讓功能暫時失效，請等配套版本再用。

## 🛠️ 從源碼建置

- 繁中化後的 **完整 1.5.2 源碼** 在 `cabbird-1.5.2-tw-src/`，可照上游方式用 CMake preset `windows-vs2026` 建置。
- 純繁中化 diff：`patches/Cabbird-1.5.2-TW-i18n-繁中化.patch`（9 個檔，可 `git apply` 到乾淨 1.5.2 源碼樹）。
- 免編譯：`prebuilt/Cabbird.Core.dll`（已啟用完整字形，約 9.9 MB）、`prebuilt/CabbirdLauncher.exe`。
- 社群插件的繁中貢獻（文本）在 `community-plugins/`。

## 📄 授權與歸屬

- 本倉庫依 **AGPL-3.0-only** 授權（見 [`LICENSE`](LICENSE)），上游 `LICENSE`／`NOTICE` 原樣保留。
- **原專案**：Cabbird Team — [Cabbird](https://github.com/CabbirdAP/Cabbird)。
- **現行線基線**：[CarolBcsi/Cabbird](https://github.com/CarolBcsi/Cabbird) 的 **v1.5.2**（＝`2572769996`／Yuhua Yang 維護線，fork 自 CabbirdAP/Cabbird）。
- **繁中整合**：liuyuns2。本倉庫為繁體中文（台服）本地化衍生，不隸屬也不代表上游 Cabbird Team。

---

## 致上游作者 ∣ Notes for upstream（简体）

> 本节用简体，写给**现行线上游**（CarolBcsi／`2572769996`）与**最初始上游**（Cabbird Team／CabbirdAP）。

这是《蓝色星原：旅谣》Cabbird 的**繁体中文（台服）整合版**，仅做本地化与台服适配，欢迎整合回上游。

- **i18n/字形改动（相对干净 1.5.2 源码，共 9 个文件，完整 diff 见 `patches/Cabbird-1.5.2-TW-i18n-繁中化.patch`）**：核心是在 i18n 管线里新增一条真正的 `zh-TW`／`Locale::ZhTw` 路径，并把字形范围改为完整字形以渲染繁体：
  1. `include/cabbird/i18n.hpp` — `LanguagePreference` 与 `Locale` 枚举加入 `ZhTw`；
  2. `src/i18n/i18n.cpp` — 解析 `"zh-TW"`→`ZhTw`，`auto` 时侦测 `zh-TW`/`zh-HK`/`zh-MO`/`zh-Hant`；
  3. `src/ui/platform_settings.cpp` — 设定读写 `zh-TW`、校验讯息补 `zh-TW`；
  4. `apps/launcher/main.cpp` — 启动器语言切换加「繁体中文」，忙碌态 `disabled_mask` `0x7`→`0xF`；
  5. `src/ui/platform_host.cpp` — 游戏内「界面语言」下拉 3→4 项，加入 `zh-TW`；
  6. `include/cabbird/i18n_messages.inc` — 新增讯息 `SettingsTraditionalChinese`；
  7. `locales/host/en-US.json`、`zh-CN.json` — 新增 `settings.option.traditional_chinese` 标签；
  8. `src/ui/cabbird_ui_theme.cpp` — 字形范围 `GetGlyphRangesChineseSimplifiedCommon()`→`GetGlyphRangesChineseFull()`。
- **打包阶段产物（不在源码树）**：host `zh-TW.json`（由 `zh-CN.json` OpenCC `s2twp` 转繁）、`cabbird.ini [Platform] Language=zh-TW`、35 插件的繁体 locale 与少数 dll 的同长度 binary patch、整合打包。
- 依 **AGPL-3.0-only** 公开完整源码（`cabbird-1.5.2-tw-src/`）。社群插件的繁中文本贡献见 `community-plugins/`（仅文本，不含 binary）。
