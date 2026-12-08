# Cabbird-TW — 繁體中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
![servers](https://img.shields.io/badge/%E4%BC%BA%E6%9C%8D-%E5%9C%8B%E9%9A%9B%2F%E6%97%A5%2F%E9%99%B8%20%E9%80%9A%E7%94%A8-brightgreen)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

**Cabbird 是《藍色星原：旅謠》的遊戲內插件平台**，用一個啟動器掛載多個插件，把各種輔助功能收在同一個中文選單裡。這裡是由 **liuyuns2** 維護的 **繁體中文（台灣用語）整合版**，基於上游 **v1.5.4**，內含 **37 個插件**（33 內建 ＋ 4 社群）。

> 🀄 **介面全繁體**，台灣用語校正過，字型用完整字形（繁體字不缺字）。
> 🌏 **三服通用**：國際服（台港澳）／日服／陸服都能用，啟動器裡選對應客戶端即可；介面語言不受伺服器影響。
> 🧩 可和姊妹作 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時使用（雙注入）。
> ✅ **上游 v1.5.3 起已原生內建繁體中文**（採納了我們早期貢獻的 i18n／字形框架），本整合版因此大幅精簡，見下方〈繁體中文整合做了什麼〉。
> 🌿 **另有「本家線」**：基於 **CabbirdAP 上游 `main`**（38 插件），見下方〈本家線〉。兩條線是**不同 fork、版號不可互比**（本家線基底是 CabbirdAP 的 1.x，不是這條的 1.5.x）。**一般玩家下載上面的 `1.5.4` 即可**；本家線目前為並行／進階線。

---

## 📥 下載與安裝

1. 到 **[Releases](https://github.com/liuyuns2/Cabbird-TW/releases)** 下載最新的 `Cabbird-TC-1.5.4.zip`（完整運行包，已含 37 個插件）。
2. 解壓到任意資料夾（建議全英文路徑）。系統需先裝好 **Visual C++ x64 執行庫**。
3. 執行資料夾裡的 **`CabbirdLauncher.exe`**。
4. 在啟動器裡 **選擇客戶端**（國際／日服／陸服），確認 **啟動器目錄** 與 **遊戲目錄**（要直接含 `AzurPromilia.exe`），關閉遊戲後按 **啟動**。
5. 進遊戲後，選單預設按 **`Insert`** 開／關。本整合預設已走 `zh-TW`（`cabbird.ini [Platform] Language=zh-TW`）。

> 💡 更新運行包前先關遊戲和啟動器。首次執行會自動生成設定檔，發佈包不含個人設定。

## ✨ 插件亮點

完整 37 個插件（33 內建 ＋ 4 社群）全部繁中。常用的幾個：

| 插件 | 做什麼 |
| --- | --- |
| **BuffTools（增益工具）** | 遊戲增益相關設定 |
| **DamageReplay（傷害重放）** | 記錄並回放自己與在場隊友的傷害、事件次數 |
| **RarityScan（稀有度掃描）** | 掃描附近奇波稀有度、分類 |
| **MapMarkers（地圖標記）** | 地圖標記（含採集點、寶箱等） |
| **RouteCapture（路線捕捉，0.4.3）** | 星結自動捕捉，可按族／進化線／系別或整張地圖規劃路線，含自動放生、捕捉上限、自動製卡 |
| **AutoMill（自動石磨，0.1.2）** | 石磨自動把作物加工成麵粉／薯泥／醬等，可按手動目標或黑白名單排隊、做完自動領取 |
| **CharacterScale（角色模型放大）** | 放大／縮小受控角色模型，可相機跟隨 |
| **BackgroundMute（背景靜音）** | 遊戲視窗退到背景時靜音 |
| **AzurTeleport（傳送，社群）** | 座標／傳送點傳送，含雷達掃描 |
| **KiboRelease（放生，社群）** | 批次放生（不可逆，會先確認） |
| **KillAura（殺戮光環，社群）** / **SkinChanger（換膚，社群）** | 殺戮光環 ／ 本地換膚 |

> 功能可用性看遊戲版本與當前場景；選單會顯示目前可用狀態與原因。部分插件為破壞性操作（捕捉＋擊殺＋放生等），彼此可能互斥，選單會提示。**遊戲更新後請用配套版本。**

## 🀄 繁體中文整合做了什麼

上游 **v1.5.3 起已原生內建繁體中文**（`Locale::ZhTw`、遊戲內可選「繁體中文」、完整字形 `GetGlyphRangesChineseFull()`、host `zh-TW.json`，採納自我們早期貢獻），所以這一版整合工作已大幅下降，只剩：

- **兩個上游遺漏的繁中小修正**（也已開 PR 回饋上游，見 `patches/Cabbird-1.5.4-TW-繁中化.patch`，6 個 locale 檔）：
  - `外掛 → 插件`（台灣用語，3 處：BackgroundMute、CharacterScale）。
  - `card.1000009` 卡名由佔位「星結卡 1000009」補成 **「無瑕的星結卡」**（RouteCapture、Capture；此卡名上游跨語言都缺）。
- **4 個上游沒有的社群插件**：AzurTeleport、KiboRelease、KillAura、SkinChanger（locale 繁體；少數 dll 內嵌简体字串另做同長度 binary patch）。
- **打包與台服預設**：`cabbird.ini [Platform] Language=zh-TW`、整合 37 插件、清除執行期暫存與個人設定後出貨。

## 🌿 本家線（CabbirdAP upstream main，`v1.2.1-upstream-tw.3`）

除了上面以 **CarolBcsi／日服線 1.5.4** 為基底的主線，本倉庫另外提供一條 **本家線**：直接以 **CabbirdAP/Cabbird 的上游 `main`**（本版釘 tip commit `6d58104`）為基底的繁體（台服）整合。

> ⚠️ **兩條線是不同 fork，版號不能互比**：本家線基底是 CabbirdAP 的 **1.x**（原始碼內 `CABBIRD_RELEASE_VERSION` 為 `1.0.0`、tag 為 `v1.2.1`），**不是**主線那條 `1.5.x`。所以本家線**刻意不叫 1.6.0**，以免被誤會成「比 1.5.4 新的升級版」。一般玩家用主線 `1.5.4` 即可；本家線給想跟上游 `main`、或想用本家 6 大合併套件的人。

**和主線的關鍵差異：**

- **繁體曾由本線「重新加回去」，現已回歸上游**：早期 CabbirdAP 本家 `main` 原生沒有繁體（`i18n.hpp` 只有 `ZhCn`），本線自行套上完整 TW i18n 框架（9 檔）。**自 `6d58104` 起，CabbirdAP 本家 `main` 已原生內建繁體**（commit `b37d0a9`「feat(i18n): add Taiwan Traditional Chinese support」，且 `NOTICE` 明確致謝採用了我方的 Traditional Chinese contribution package）——`Locale::ZhTw`、繁體偵測、設定頁「繁體中文」、`GetGlyphRangesChineseFull()` 完整字形、`locales/host/zh-TW.json` 均已內建。本版即**建立在本家原生繁體之上**、釘 `main` tip `6d58104` 從源碼重建 Core.dll（約 10 MB，繁體不缺字）；我方原本的 9 檔框架 patch 已冗餘、本版不再附帶。
- **出貨 37 個插件**（`PlayerCoords` 已被上游在 `6d58104` 封存、不隨包出貨），含本家把多個小功能合併成的 **6 大套件**：`AppearanceTools`（含換膚）、`CombatTools`（含殺戮光環、奇波擂台）、`ExplorationTools`（含全圖雷達）、`HomeAutomation`（含石磨）、`LuaConsole`、`WorldTools`；傳送／貼地／地圖游標傳送在 `PlayerTeleport`。主線那幾個獨立社群插件（AzurTeleport／KillAura／SkinChanger／AutoMill／Capture）的功能，在本家線都已被上述套件涵蓋。
- **locale 校正**：殘簡修正（RouteCapture、TrialKibo）、台灣用詞（`外掛→插件`、`重新整理→刷新`、`臺→台`）、`賬→帳`、`card.1000009`「無瑕的星結卡」、擬態繁體名「寶箱怪」。
- **補上缺圖**：本家 `RouteCapture/assets/cards/` 原本缺 `1000009.png`（1000009 在上游一直是佔位卡），選卡介面該卡圖示會空白；本線補上其卡面圖（252×252，與其餘卡圖同格式）。
- **DLL 內嵌的簡體**是遊戲內部名「比對鍵」（非顯示文字），刻意不動，以免破壞台服比對；玩家看得到的介面文字都是繁體。
- **啟動器佈局（`.2` 修正）**：啟動器執行時以「`<exe 所在>/Cabbird/`」為執行根目錄讀 `locales/host/`，所以 `CabbirdLauncher.exe` 必須放在 `Cabbird/` 資料夾的**上一層**。先前 `v1.2.1-upstream-tw`（r4）誤把 exe 打包進 `Cabbird/` 內，啟動器找不到語言檔而整個視窗退回英文、切語言無效；`.2` 重新打包成正確佈局（頂層放 exe、`Cabbird/` 當子夾），啟動器三語（簡／繁／英）恢復正常。
- **啟動器語言連動遊戲內（option 2）**：在啟動器語言選單選好語言後，啟動器會同步把對應語言寫進注入遊戲端的 `cabbird.ini [Platform] Language`（與寫 ToggleKey 同一路徑），於是「在啟動器選好語言、再開遊戲，遊戲內就是那個語言」。此改動只動啟動器、Core.dll 未變。
- **發佈包 `autoCheck=false`**：頂層 `CabbirdLauncher.json` 關閉自動檢查更新，避免啟動器自動抓官方版覆蓋掉繁體；且不含任何個人機器路徑（首次執行自選遊戲目錄）。

**檔案：**

- 源碼：`cabbird-1.2.1-upstream-tw-src/`（CMake preset `windows-vs2026`、目標 `cabbird_core_image`、組態 `RelWithDebInfo`）。
- 本家原生已內建繁體，故**不再附繁中化 patch**（舊 9 檔框架已冗餘、本版移除）。
- 本版唯一 source delta（option 2，啟動器語言連動）：`patches/Cabbird-upstream-6d58104-launcher-language-writeback.patch`（可 `git apply -p1` 到乾淨的 CabbirdAP `main`@`6d58104`）。
- 免編譯：`prebuilt-1.2.1-upstream/Cabbird.Core.dll`（10,264,576 bytes，自本線源碼以 `RelWithDebInfo` 重建、含完整字形）、`prebuilt-1.2.1-upstream/CabbirdLauncher.exe`（5,195,264 bytes，含 option 2，自本線源碼以 `RelWithDebInfo` 重建）。
- 完整運行包見 Releases 的 **`v1.2.1-upstream-tw.3`**（非 Latest；Latest 仍是主線 `1.5.4`）。解壓後執行**頂層**的 `CabbirdLauncher.exe`。

## 🧩 搭配 Kibo 一起用（雙注入）

Cabbird 可和 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時掛載（Cabbird 選單預設 `Insert`、Kibo 預設 `PageUp`，預設不衝突）。從 Kibo 啟動器勾「同時載入 Cabbird」並選 Cabbird 運行包目錄，即可一次雙注入。

## ⚠️ 使用前須知

- 這是**第三方遊戲工具**，請自行評估風險、自負使用責任；本專案與遊戲官方、上游團隊無隸屬關係。
- 部分插件（放生等）操作**不可逆**，執行前選單會確認。
- 遊戲每次更新都可能讓功能暫時失效，請等配套版本再用。

## 🛠️ 從源碼建置

- 繁中化後的 **完整 1.5.4 源碼** 在 `cabbird-1.5.4-tw-src/`，用 CMake preset `windows-vs2026`（VS 2026 BuildTools 內建 CMake）建置、`cabbird_core_image` 目標、組態 `RelWithDebInfo`。源碼相對上游 1.5.4 **無 C++ 差異**（上游已原生吸收全部 i18n／字型改動），僅差 2 個 locale JSON 修正。
- 純繁中化 diff：`patches/Cabbird-1.5.4-TW-繁中化.patch`（6 個 locale 檔，可 `git apply -p1` 到乾淨 1.5.4 源碼樹）。
- 免編譯：`prebuilt/Cabbird.Core.dll`（9,965,056 bytes，**本整合自上述源碼以 `RelWithDebInfo` 重新編譯**，含完整字形 glyph、無內嵌建置路徑；非上游 binary）、`prebuilt/CabbirdLauncher.exe`。放進安裝目錄 `Cabbird/` 覆蓋同名檔即可。
- 社群插件的繁中貢獻（文本）在 `community-plugins/`。

## 📄 授權與歸屬

- 本倉庫依 **AGPL-3.0-only** 授權（見 [`LICENSE`](LICENSE)），上游 `LICENSE`／`NOTICE` 原樣保留。
- **原專案**：Cabbird Team — [Cabbird](https://github.com/CabbirdAP/Cabbird)。
- **現行線基線**：[CarolBcsi/Cabbird](https://github.com/CarolBcsi/Cabbird) 的 **v1.5.4**（＝`2572769996`／Yuhua Yang 維護線，fork 自 CabbirdAP/Cabbird）。
- **繁中整合**：liuyuns2。本倉庫為繁體中文（台服）本地化衍生，不隸屬也不代表上游 Cabbird Team。

---

## 致上游作者 ∣ Notes for upstream（简体）

> 本节用简体，写给**现行线上游**（CarolBcsi／`2572769996`）与**最初始上游**（Cabbird Team／CabbirdAP）。

这是《蓝色星原：旅谣》Cabbird 的**繁体中文（台服）整合版**，仅做本地化与台服适配。

- **感谢采纳**：上游 **v1.5.3 起已原生内建繁体中文**（`Locale::ZhTw`、设定页「繁体中文」、`GetGlyphRangesChineseFull()` 完整字形、host `zh-TW.json` 与各插件 `zh-TW.json`），这正是我们早期贡献的 i18n／字形框架。因此本版**不再需要**旧的 9 文件 i18n patch。
- **本版仅剩两处繁中小修正**（完整 diff 见 `patches/Cabbird-1.5.4-TW-繁中化.patch`，已另开 PR 回馈）：
  1. `外掛 → 插件`（台湾惯用「插件」；3 处：BackgroundMute、CharacterScale 的 `zh-TW`）。
  2. `card.1000009` 卡名补全：`zh-CN`「无瑕的星结卡」／`zh-TW`「無瑕的星結卡」——此卡名在 RouteCapture、Capture 的各语言（含英文 `Card 1000009`）均为占位，建议一并补上。
- **打包阶段产物（不在源码树）**：`cabbird.ini [Platform] Language=zh-TW`、4 个上游没有的社群插件、整合打包。
- 依 **AGPL-3.0-only** 公开完整源码（`cabbird-1.5.4-tw-src/`）。社群插件的繁中文本贡献见 `community-plugins/`（仅文本，不含 binary）。
