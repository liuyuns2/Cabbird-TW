# Cabbird-TW — 繁體中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
![servers](https://img.shields.io/badge/%E4%BC%BA%E6%9C%8D-%E5%9C%8B%E9%9A%9B%2F%E6%97%A5%2F%E9%99%B8%20%E9%80%9A%E7%94%A8-brightgreen)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

**Cabbird 是《藍色星原：旅謠》的遊戲內插件平台**，用一個啟動器掛載多個插件，把各種輔助功能收在同一個中文選單裡。這裡是由 **liuyuns2** 維護的 **繁體中文（台灣用語）整合版**。**正式版（Latest）為本家線**，直接跟進上游 **CabbirdAP**（本版基於上游 `main` **`d1d390f`**，即 release `v1.3.1` 之後的最新 `main`），內含 **40 個插件**（37 個來自上游 `main`，另加「家園奇波排班」「保留一滴血」（上游 PR 待審）與「宿舍外觀外穿」（上游 PR #89，已合併））；另保留一條以上游 **v1.5.4**（CarolBcsi fork）為基底的**替代／舊線**，功能相近、可繼續使用。

> **本倉庫正式版（Latest）＝ 本家線 `v1.3.1-upstream-tw.8`**（跟進上游 CabbirdAP，本版基於上游 `main` `d1d390f`，即 release `v1.3.1`＝`b2c3a74` 之後再合併 #65／#72／#91 的版本）。前一版 `v1.3.1-upstream-tw.7`、`v1.3.1-upstream-tw.6`、`v1.3.1-upstream-tw.5`、`v1.3.1-upstream-tw.4`、`v1.3.1-upstream-tw.3`、`v1.3.1-upstream-tw.2`、`v1.3.1-upstream-tw`、`v1.2.1-upstream-tw.3` 保留為舊版。`v1.5.4-tw`（CarolBcsi fork 線）保留為**替代／舊線**。兩條是**不同 fork、版號不可互比**（本家線基底是 CabbirdAP 的 1.x，不是這條的 1.5.x）。

> 🀄 **介面全繁體**，台灣用語校正過，字型用完整字形（繁體字不缺字）。
> 🌏 **三服通用**：國際服（台港澳）／日服／陸服都能用，啟動器裡選對應客戶端即可；介面語言不受伺服器影響。
> 🧩 可和姊妹作 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時使用（雙注入）。
> ✅ **上游 `main` 已原生內建繁體中文**（採納了我們早期貢獻的 i18n／字形框架），我方的繁中 overlay 大部分也已併回上游（#47／#48／#49），台灣用語 overlay（#72）與星結卡卡面（#91）也已合併，本整合版只剩探索工具與路線捕捉的修正、啟動器改版，以及上游 PR 的插件（部分仍待審），見下方〈繁體中文整合做了什麼〉。

---

## 📥 下載與安裝

> ⬇️ **下載哪個？** 第一次安裝或手動更新 → 下載 **`Cabbird-TC-upstream-v1.3.1-tw.8.zip`**；已經在用 `CabbirdLauncher-TW.exe` → 什麼都不用下載，打開啟動器會自動更新。`…-runtime.zip`（給啟動器自動更新用）和「Source code」（原始碼）都**不用下載**。

1. 到 **[Releases](https://github.com/liuyuns2/Cabbird-TW/releases)** 下載最新的正式版 **`Cabbird-TC-upstream-v1.3.1-tw.8.zip`**（本家線完整運行包，已含 40 個插件）。
2. 解壓到任意資料夾（建議全英文路徑）。系統需先裝好 **Visual C++ x64 執行庫**。
3. 解壓後執行**頂層**的 **`CabbirdLauncher-TW.exe`**（在 `Cabbird/` 的上一層，不是 `Cabbird/` 裡面）。
4. 在啟動器裡 **選擇客戶端**（國際／日服／陸服），確認 **啟動器目錄** 與 **遊戲目錄**（要直接含 `AzurPromilia.exe`），關閉遊戲後按 **啟動**。
5. 進遊戲後，選單預設按 **`Insert`** 開／關。本整合預設已走 `zh-TW`（`cabbird.ini [Platform] Language=zh-TW`）。

> 💡 更新運行包前先關遊戲和啟動器。首次執行會自動生成設定檔，發佈包不含個人設定。

> 🔄 **自動更新跟隨本倉庫**（自 `v1.3.1-upstream-tw.2` 起）：啟動器會檢查 **本倉庫** 的最新正式版，不會再抓上游 CabbirdAP 的官方包來覆蓋。怎麼分辨：啟動器檔名與標題列是 **`CabbirdLauncher-TW`**、「目前版本」顯示 **`1.3.1-upstream-tw.8`** 這類帶 `upstream-tw` 的版號、「關於」的 GitHub 指向本倉庫；本家官方版則是 `CabbirdLauncher`、版號 `1.3.1`。從舊版（`CabbirdLauncher.exe`）升上來需要**手動下載一次**，建議解壓到新資料夾，或刪掉舊的 `CabbirdLauncher.exe`，避免兩個啟動器並存。

## ✨ 插件亮點

本家線完整 **40 個插件**（37 個來自上游 `main`，加上上游 PR 待審的家園奇波排班、保留一滴血，以及已合併進上游的宿舍外觀外穿）皆為繁體中文介面。常用的幾個（版本以本版運行包為準）：

| 插件 | 做什麼 |
| --- | --- |
| **BuffTools（增益工具）** | 依名稱選取遊戲原生增益，切換角色後保留 |
| **DamageReplay（傷害重放）** | 透過遊戲自身執行回放傷害、記錄事件次數 |
| **CombatTools（戰鬥工具）** | 能量、潛行、捕捉冷卻、怪物行為、無限等戰鬥設定 |
| **RarityScan（稀有度掃描）** | 掃描整張地圖的野生奇波並顯示稀有度／分類 |
| **MapMarkers（地圖標記）** | 列出大地圖標記並可逐一傳送；只列還能拿的寶箱與奇波蛋，可在目前地圖一鍵開寶箱、撿蛋（1.4.0，上游 PR #78 待審） |
| **RouteCapture（路線捕捉）** | 奇波自動捕捉，可按鄰近／整張地圖／未收錄圖鑑規劃路線；0.4.4 修正記錄點模式漏點、首次傳送偏移、傳送逾時整個停止，並加擊殺統計（上游 PR #83，已合併）；另修正台服等待下一輪時挖礦失敗（本倉庫修正） |
| **PlayerTeleport（玩家傳送）** | 傳送受控玩家、追蹤目標、游標所指地圖座標 |
| **CharacterScale（角色模型縮放）** | 放大／縮小受控角色模型，可相機跟隨 |
| **HomeAutomation（家園自動化）** | 澆水、收穫、補種、牧場、石磨；1.2.0 新增「工坊」頁：自動孵蛋、烹飪、製作商品（上游 PR #84，已合併） |
| **NoSkillCD（技能無冷卻）** | 清除角色、奇波合擊、坐騎技能與衝刺的冷卻；1.0.1 修正長時間使用後失效（上游 PR #79 待審） |
| **HomeInventory（家園倉庫）** | 把倉庫、家園與奇波匯出成 JSON 並檢視 |
| **HomeKiboPlanner（家園奇波排班）** | 依奇波天性推薦家園派駐，可一鍵套用推薦或清空在崗奇波（1.1.1，上游 PR #92 待審） |
| **KeepOneHp（保留一滴血）** | 用遊戲自帶的血量鎖把怪物壓在最後一點血，BOSS（保留約 5% 血量）、稀有變體、普通奇波可分別開關；被鎖的怪不會死，擊殺任務、掉落與擊殺統計不會推進（第三方，上游 PR #76 待審） |
| **DormOutfit（宿舍外觀外穿）** | 勾選的角色在宿舍以外（大世界、家園）也顯示宿舍形象，只改本機顯示（0.1.5，上游 PR #89，已合併） |
| **KiboRelease（放生）** | 依安全規則批次放生倉庫奇波（不可逆，會先確認） |
| **BackgroundMute（背景靜音）** | 遊戲視窗退到背景時靜音 |

> 功能可用性看遊戲版本與當前場景；選單會顯示目前可用狀態與原因。部分插件為破壞性操作（捕捉、放生等），彼此可能互斥，選單會提示。**遊戲更新後請用配套版本。**

## 🀄 繁體中文整合做了什麼

上游 `main` 自 **`b37d0a9`** 起已**原生內建繁體中文**（`Locale::ZhTw`、遊戲內可選「繁體中文」、完整字形 `GetGlyphRangesChineseFull()`、host 與各插件 `zh-TW.json`，`NOTICE` 致謝採用我方 TC contribution package）。我方早期貢獻的 i18n／字形框架，以及後續大部分的繁中 overlay 都已併回上游，所以本家線的整合工作已大幅下降，目前只剩：

- **上游已採納的部分**（隨 **#47 / #48 / #49 / #72 / #91 合併**進 CabbirdAP 本家）：外掛→插件、`card.1000009` 卡名補成「無瑕的星結卡」、TrialKibo 等殘簡清理、補 `KiboRelease` 的 `zh-TW` locale、option-2 啟動器語言連動（上游版本寫入啟動器旁的 `Cabbird/cabbird.ini`）；台灣用語（重新整理→刷新、臺→台）與 RouteCapture 殘簡（#72）；路線捕捉的無瑕的星結卡卡面（#91）。
- **本倉庫保留的 patch（10 個，依序套在乾淨上游 `main` `d1d390f`）**：
  - `patches/Cabbird-upstream-d1d390f-ExplorationTools-tw-compat.patch`：探索工具台服相容修正（自動採集不再停住、掃描實際奇波蛋來撿、自動關撿蛋彈窗），國際（台）／日／陸三服實測可用；**多關鍵字**：「採集名稱或 ID」可用空格、逗號、頓號等分隔填多個關鍵字（例：`礦 花`）；**撿書修正**：自動探索撿書時傳給遊戲 `GetAllWorldInteracts` 的清單原本是空值，遊戲內丟出例外、撿書失敗；**審查修正**：場景暫時不可用時按收集面板的「停止」也會停、被遊戲拒絕的物件重試冷卻不再被覆蓋。全部在國際（台）服實測可用，都已提上游 PR [#71](https://github.com/CabbirdAP/Cabbird/pull/71)。
  - `patches/Cabbird-upstream-d1d390f-launcher-tw-update.patch`：啟動器改為本倉庫版——自動更新查詢 `liuyuns2/Cabbird-TW`、更新包名 `Cabbird-TW-<版本>-runtime.zip`、執行檔改名 `CabbirdLauncher-TW.exe`、標題列／檔案資訊／「關於」連結標示 TW、不預設上游網盤連結。只屬於本整合版，不送上游。
  - `patches/Cabbird-upstream-d1d390f-KeepOneHp-pr76.patch`：第三方插件 **KeepOneHp（保留一滴血）**，即上游 PR [#76](https://github.com/CabbirdAP/Cabbird/pull/76)（作者 laoyb114514，目前版本 `9a6a6fc`）的內容原樣套用，另補繁中 `zh-TW.json`。維護者審查提出了需要修正的問題，作者尚未更新，見下方〈使用前須知〉。
  - `patches/Cabbird-upstream-d1d390f-MapMarkers-pr78.patch`：**地圖標記 1.4.0**，即上游 PR [#78](https://github.com/CabbirdAP/Cabbird/pull/78)（作者 ruoshii）的內容原樣套用，另補繁中 `zh-TW.json`（PR 刪掉了舊的繁中檔；本檔沿用舊譯法，並把「地圖示記」更正為「地圖標記」）。
  - `patches/Cabbird-upstream-d1d390f-NoSkillCD-pr79.patch`：**技能無冷卻 1.0.1**，即上游 PR [#79](https://github.com/CabbirdAP/Cabbird/pull/79)（作者 ruoshii）的內容原樣套用：改讀遊戲自己的實體列表，修正長時間使用後失效。
  - `patches/Cabbird-upstream-d1d390f-RouteCapture-pr83.patch`：**路線捕捉 0.4.4**，即上游 PR [#83](https://github.com/CabbirdAP/Cabbird/pull/83)（作者 Sakuya，`08f43f7`，含審查修正）的內容原樣套用；已合併進上游 `main`（`2d8f9b1`）。
  - `patches/Cabbird-upstream-d1d390f-HomeAutomation-pr84.patch`：**家園自動化 1.2.0（工坊：孵蛋／烹飪／商品）**，即上游 PR [#84](https://github.com/CabbirdAP/Cabbird/pull/84)（作者 Sakuya，`ac3dc11`，含審查修正）的內容原樣套用，已合併進上游 `main`（`8892842`）；`assets/names.json` 的繁中名稱另依台服客戶端字串改為官方用字（57 處）。
  - `patches/Cabbird-upstream-d1d390f-DormOutfit-pr89.patch`：**宿舍外觀外穿 0.1.5（DormOutfit）**，即上游 PR [#89](https://github.com/CabbirdAP/Cabbird/pull/89)（作者 Sakuya，`5bdaa25`，含審查修正）的內容原樣套用，PR 已附繁中；已合併進上游 `main`（`cc39502`）。
  - `patches/Cabbird-upstream-d1d390f-RouteCapture-mining-fix.patch`：**路線捕捉挖礦修正**：等待下一輪時挖礦，傳給遊戲 `GetAllWorldInteracts` 的清單原本是空值，遊戲內丟出例外、出現「挖礦不可用」。改為先建立清單再傳入（與 AutoLoot 的做法相同），國際（台）服實測可用。要在 PR #83 之後套用；#83 合併時沒有包含這項修正，已另開上游 PR [#93](https://github.com/CabbirdAP/Cabbird/pull/93)，上游收下後以上游版本為準。
  - `patches/Cabbird-upstream-d1d390f-HomeKiboPlanner-pr92.patch`：**家園奇波排班 1.1.1**，即上游 PR [#92](https://github.com/CabbirdAP/Cabbird/pull/92)（作者 doughnutbean，目前版本 `02e909d`）的內容，另補繁中 `zh-TW.json`，並把源碼裡用來比對遊戲天性／設施／產物名稱的 23 處簡體字串改成台服用字（先锋→先鋒、熔炼铺→熔煉鋪、牧场产出效率→牧場生產效率等，都對照過台服客戶端字串）。台服是繁體，不改就比對不到。`tw.7` 以前出貨的是作者發的成品 dll（改 dll 內字串），本版起改為從 PR 源碼建置。
  - PR 版本上游合併或修改後，以上游版本為準。PR #83／#84／#89 已於 12-09 合併進上游 `main`（`cc39502`），內容與本版所用的 PR 版本相同；本版源碼樹以 `d1d390f` 為基底，所以仍以 patch 收錄，下一版改用合併後的上游 `main` 為基底時移除。
- **打包與台服預設**：`cabbird.ini [Platform] Language=zh-TW`；整合上游 `main` 的 37 個插件（上游已封存的 `PlayerCoords`（含 `ARCHIVED.md`）本版不收，上游 38 − 1），其中地圖標記、技能無冷卻、路線捕捉、家園自動化換成上游 PR #78／#79／#83／#84 的版本，另加家園奇波排班（#92，待審）、保留一滴血（#76，待審）、宿舍外觀外穿（#89，已合併），共 40 個，全部從源碼建置。家園奇波排班沿用舊版的資料夾名 `plugins/cabbird.home-kibo-planner/`，讓自動更新直接覆蓋舊版。清除執行期暫存與個人設定後出貨。

> 本家線**原則上不加入第三方社群插件**；出貨插件都來自上游（37 個來自上游 `main`，另加上游作者送出的 PR）。**例外**：已向上游送 PR、源碼公開、待審中的第三方插件可以破例收錄，並從該 PR 的源碼自行建置（目前有保留一滴血 KeepOneHp [#76](https://github.com/CabbirdAP/Cabbird/pull/76)、地圖標記 1.4.0 [#78](https://github.com/CabbirdAP/Cabbird/pull/78)、家園奇波排班 [#92](https://github.com/CabbirdAP/Cabbird/pull/92)）；上游插件的 PR（技能無冷卻 [#79](https://github.com/CabbirdAP/Cabbird/pull/79) 待審；路線捕捉 [#83](https://github.com/CabbirdAP/Cabbird/pull/83)、家園自動化 [#84](https://github.com/CabbirdAP/Cabbird/pull/84) 與新插件宿舍外觀外穿 [#89](https://github.com/CabbirdAP/Cabbird/pull/89) 已合併）同樣從 PR 源碼建置。上游合併或修改後以上游版本為準。社群插件的源碼貢獻（供上游採納）另放在 `community-plugins/`。

## 🌿 本家線（CabbirdAP upstream，`v1.3.1-upstream-tw`）

本倉庫的**正式版（Latest）**即這條 **本家線**：直接以 **CabbirdAP/Cabbird 上游**（本版基於上游 `main` `d1d390f`；release `v1.3.1`＝`b2c3a74` 之後再合併 #65／#72／#91）為基底的繁體（台服）整合。版號仍以 `1.3.1-upstream-tw.N` 標示。

- 源碼樹：`cabbird-1.3.1-upstream-tw-src/`（上游 `main` `d1d390f` ＋ 上方 10 個 patch）。
- 免編譯 prebuilt：`prebuilt-1.3.1-upstream/`（`Cabbird.Core.dll`、`CabbirdLauncher-TW.exe`）。
- patch：`patches/Cabbird-upstream-d1d390f-*.patch`，共 10 個，套用順序見上方〈繁體中文整合做了什麼〉。
- 依 **AGPL-3.0-only** 公開完整源碼。

## 🧩 搭配 Kibo 一起用（雙注入）

Cabbird 可和 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時掛載（Cabbird 選單預設 `Insert`、Kibo 預設 `PageUp`，預設不衝突）。從 Kibo 啟動器勾「同時載入 Cabbird」並選 Cabbird 運行包目錄，即可一次雙注入。

## ⚠️ 使用前須知

- 這是**第三方遊戲工具**，請自行評估風險、自負使用責任；本專案與遊戲官方、上游團隊無隸屬關係。
- 部分插件（放生等）操作**不可逆**，執行前選單會確認。
- 遊戲每次更新都可能讓功能暫時失效，請等配套版本再用。
- **保留一滴血（KeepOneHp）**：上游維護者審查 PR #76 時指出幾個需要修正的問題（例如停止插件時可能無法解除已鎖血的怪物，以及可能造成崩潰的寫法），作者尚未更新。本版照原樣收錄，介意的話請先不要開啟。

## 🛠️ 從源碼建置

**本家線（正式版）**

- 繁中化後的完整源碼在 `cabbird-1.3.1-upstream-tw-src/`（上游 `main` `d1d390f`），用 CMake preset `windows-vs2026`（VS 2026 BuildTools 內建 CMake）建置、組態 `RelWithDebInfo`，版號帶 `-DCABBIRD_RELEASE_VERSION=1.3.1-upstream-tw.8`（要與 release tag 去掉 `v` 後一致，啟動器才會判斷版本）。相對上游 `d1d390f` 的差異只有 10 個 patch（`patches/Cabbird-upstream-d1d390f-*.patch`），依〈繁體中文整合做了什麼〉列出的順序以 `git apply --binary -p1` 套到乾淨的 `d1d390f`；套完的結果與 `cabbird-1.3.1-upstream-tw-src/` 完全相同。
- 免編譯：`prebuilt-1.3.1-upstream/Cabbird.Core.dll`、`prebuilt-1.3.1-upstream/CabbirdLauncher-TW.exe`（**自上述源碼以 `RelWithDebInfo` 重新編譯**，含完整字形 glyph、無內嵌建置路徑；非上游 binary）。`Cabbird.Core.dll` 放進安裝目錄的 `Cabbird/`、`CabbirdLauncher-TW.exe` 放在 `Cabbird/` 的上一層。

**替代／舊線（v1.5.4，CarolBcsi fork）**

- 完整源碼在 `cabbird-1.5.4-tw-src/`，建置方式同上。純繁中化 diff：`patches/Cabbird-1.5.4-TW-繁中化.patch`（可 `git apply -p1` 到乾淨 1.5.4 源碼樹）。免編譯 binary 在 `prebuilt/`。
- 社群插件的繁中貢獻（文本／源碼）在 `community-plugins/`（`SS_RouteCapture`、`SS_Capture`、`SS_AutoMill`）。
- `test-builds-tw/` 原本收錄上游尚無源碼的插件文字檔；家園奇波排班已有上游 PR #92 源碼，自 `v1.3.1-upstream-tw.8` 起併入上方源碼樹，目前沒有收錄任何插件。

## 📄 授權與歸屬

- 本倉庫依 **AGPL-3.0-only** 授權（見 [`LICENSE`](LICENSE)），上游 `LICENSE`／`NOTICE` 原樣保留。
- **原專案（本家線基底）**：Cabbird Team — [CabbirdAP/Cabbird](https://github.com/CabbirdAP/Cabbird)。
- **替代／舊線基底**：[CarolBcsi/Cabbird](https://github.com/CarolBcsi/Cabbird) 的 **v1.5.4**（＝`2572769996`／Yuhua Yang 維護線，fork 自 CabbirdAP/Cabbird）。
- **繁中整合**：liuyuns2。本倉庫為繁體中文（台服）本地化衍生，不隸屬也不代表上游 Cabbird Team。

---

## 致上游作者 ∣ Notes for upstream（简体）

> 本节用简体，写给**最初始上游**（Cabbird Team／CabbirdAP）与**日服／台服线上游**（CarolBcsi／`2572769996`）。

这是《蓝色星原：旅谣》Cabbird 的**繁体中文（台服）整合版**，仅做本地化与台服适配。

- **感谢采纳**：上游 `main` 自 `b37d0a9` 起已**原生内建繁体中文**（`Locale::ZhTw`、设定页「繁体中文」、`GetGlyphRangesChineseFull()` 完整字形、host 与各插件 `zh-TW.json`），这正是我们早期贡献的 i18n／字形框架。因此本版**不再需要**旧的 9 文件 i18n patch。
- **后续繁中 overlay 已并回上游**（随 **#47 / #48 / #49 / #72 / #91** 合并）：外掛→插件、`card.1000009`「无瑕的星结卡」（`zh-CN`／`zh-TW`，此卡名各语言原为占位）、`TrialKibo` 等残留简体清理、补 `KiboRelease` 的 `zh-TW`、启动器切语言时连动写入 `cabbird.ini`（option-2）、台湾用语（重新整理→刷新、臺→台）与 RouteCapture 残留简体（#72）、路线捕捉「无瑕的星结卡」卡面（#91）。
- **本版保留十个 patch**（依序套用到干净的 `main` `d1d390f`，文件名 `patches/Cabbird-upstream-d1d390f-*.patch`）：ExplorationTools-tw-compat（探索工具台服兼容修正、多关键字、拾书时传给 `GetAllWorldInteracts` 的列表为空值的修正，以及 #71 审查意见的两处修正；都已提交 PR [#71](https://github.com/CabbirdAP/Cabbird/pull/71)）；launcher-tw-update（启动器改为本仓库版：自动更新查询 `liuyuns2/Cabbird-TW`、执行档改名 `CabbirdLauncher-TW.exe`；仅属本整合版，不送上游）；KeepOneHp-pr76（[#76](https://github.com/CabbirdAP/Cabbird/pull/76) `9a6a6fc` 原样套用并补繁中）；MapMarkers-pr78（[#78](https://github.com/CabbirdAP/Cabbird/pull/78) 原样套用并补繁中 `zh-TW.json`——该 PR 删除了原有的繁中文件）；NoSkillCD-pr79（[#79](https://github.com/CabbirdAP/Cabbird/pull/79)）；RouteCapture-pr83（[#83](https://github.com/CabbirdAP/Cabbird/pull/83) `08f43f7`，已合并为 `2d8f9b1`）；HomeAutomation-pr84（[#84](https://github.com/CabbirdAP/Cabbird/pull/84) `ac3dc11`，已合并为 `8892842`；`assets/names.json` 的繁体名称另依台服客户端字串改为官方用字 57 处）；DormOutfit-pr89（[#89](https://github.com/CabbirdAP/Cabbird/pull/89) `5bdaa25`，已合并为 `cc39502`）；RouteCapture-mining-fix（路线捕捉等待下一轮时挖矿，传给 `GetAllWorldInteracts` 的列表为空值导致游戏内抛出异常；改为先创建列表，与 AutoLoot 做法相同；#83 合并时未包含，已另开 PR [#93](https://github.com/CabbirdAP/Cabbird/pull/93)）；HomeKiboPlanner-pr92（[#92](https://github.com/CabbirdAP/Cabbird/pull/92) `02e909d`，补繁中 `zh-TW.json`，并把源码中用于比对游戏天性／设施／产物名称的 23 处简体字串改为台服用字，台服是繁体，不改就比对不到）。PR 版本在上游合并或修改后以上游为准；本线原则上不收第三方插件，已送上游 PR、源码公开的破例收录。
- **打包阶段产物（不在源码树）**：`cabbird.ini [Platform] Language=zh-TW`、整合打包、上游已封存的 `PlayerCoords` 不随包出货。
- 依 **AGPL-3.0-only** 公开完整源码（本家线 `cabbird-1.3.1-upstream-tw-src/`；替代线 `cabbird-1.5.4-tw-src/`）。社群插件的繁中贡献见 `community-plugins/`（仅文本／源码，不含 binary）。家园奇波排班已有上游 PR #92 源码，自 `v1.3.1-upstream-tw.8` 起并入源码树，`test-builds-tw/` 目前不收录插件。
