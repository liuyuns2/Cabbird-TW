# Cabbird-TW — 繁體中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
![servers](https://img.shields.io/badge/%E4%BC%BA%E6%9C%8D-%E5%9C%8B%E9%9A%9B%2F%E6%97%A5%2F%E9%99%B8%20%E9%80%9A%E7%94%A8-brightgreen)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

**Cabbird 是《藍色星原：旅謠》的遊戲內插件平台**，用一個啟動器掛載多個插件，把各種輔助功能收在同一個中文選單裡。這裡是由 **liuyuns2** 維護的 **繁體中文（台灣用語）整合版**。**正式版（Latest）為本家線**，直接跟進上游 **CabbirdAP**（本版基於上游 release **`v1.3.1`**），內含 **40 個插件**（37 個來自上游 `main`，另加上游作者另行發佈的「家園奇波排班」，以及上游 PR 待審的「保留一滴血」「宿舍外觀外穿」）；另保留一條以上游 **v1.5.4**（CarolBcsi fork）為基底的**替代／舊線**，功能相近、可繼續使用。

> **本倉庫正式版（Latest）＝ 本家線 `v1.3.1-upstream-tw.7`**（跟進上游 CabbirdAP，本版基於上游 release `v1.3.1`＝`main` `b2c3a74`）。前一版 `v1.3.1-upstream-tw.6`、`v1.3.1-upstream-tw.5`、`v1.3.1-upstream-tw.4`、`v1.3.1-upstream-tw.3`、`v1.3.1-upstream-tw.2`、`v1.3.1-upstream-tw`、`v1.2.1-upstream-tw.3` 保留為舊版。`v1.5.4-tw`（CarolBcsi fork 線）保留為**替代／舊線**。兩條是**不同 fork、版號不可互比**（本家線基底是 CabbirdAP 的 1.x，不是這條的 1.5.x）。

> 🀄 **介面全繁體**，台灣用語校正過，字型用完整字形（繁體字不缺字）。
> 🌏 **三服通用**：國際服（台港澳）／日服／陸服都能用，啟動器裡選對應客戶端即可；介面語言不受伺服器影響。
> 🧩 可和姊妹作 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時使用（雙注入）。
> ✅ **上游 `main` 已原生內建繁體中文**（採納了我們早期貢獻的 i18n／字形框架），我方的繁中 overlay 大部分也已併回上游（#47／#48／#49），本整合版只剩少量用語 overlay 與探索工具修正，見下方〈繁體中文整合做了什麼〉。

---

## 📥 下載與安裝

> ⬇️ **下載哪個？** 第一次安裝或手動更新 → 下載 **`Cabbird-TC-upstream-v1.3.1-tw.7.zip`**；已經在用 `CabbirdLauncher-TW.exe` → 什麼都不用下載，打開啟動器會自動更新。`…-runtime.zip`（給啟動器自動更新用）和「Source code」（原始碼）都**不用下載**。

1. 到 **[Releases](https://github.com/liuyuns2/Cabbird-TW/releases)** 下載最新的正式版 **`Cabbird-TC-upstream-v1.3.1-tw.7.zip`**（本家線完整運行包，已含 40 個插件）。
2. 解壓到任意資料夾（建議全英文路徑）。系統需先裝好 **Visual C++ x64 執行庫**。
3. 解壓後執行**頂層**的 **`CabbirdLauncher-TW.exe`**（在 `Cabbird/` 的上一層，不是 `Cabbird/` 裡面）。
4. 在啟動器裡 **選擇客戶端**（國際／日服／陸服），確認 **啟動器目錄** 與 **遊戲目錄**（要直接含 `AzurPromilia.exe`），關閉遊戲後按 **啟動**。
5. 進遊戲後，選單預設按 **`Insert`** 開／關。本整合預設已走 `zh-TW`（`cabbird.ini [Platform] Language=zh-TW`）。

> 💡 更新運行包前先關遊戲和啟動器。首次執行會自動生成設定檔，發佈包不含個人設定。

> 🔄 **自動更新跟隨本倉庫**（自 `v1.3.1-upstream-tw.2` 起）：啟動器會檢查 **本倉庫** 的最新正式版，不會再抓上游 CabbirdAP 的官方包來覆蓋。怎麼分辨：啟動器檔名與標題列是 **`CabbirdLauncher-TW`**、「目前版本」顯示 **`1.3.1-upstream-tw.6`** 這類帶 `upstream-tw` 的版號、「關於」的 GitHub 指向本倉庫；本家官方版則是 `CabbirdLauncher`、版號 `1.3.1`。從舊版（`CabbirdLauncher.exe`）升上來需要**手動下載一次**，建議解壓到新資料夾，或刪掉舊的 `CabbirdLauncher.exe`，避免兩個啟動器並存。

## ✨ 插件亮點

本家線完整 **40 個插件**（37 個來自上游 `main`，加上上游作者另行發佈的家園奇波排班，以及上游 PR 待審的保留一滴血、宿舍外觀外穿）皆為繁體中文介面。常用的幾個（版本以本版運行包為準）：

| 插件 | 做什麼 |
| --- | --- |
| **BuffTools（增益工具）** | 依名稱選取遊戲原生增益，切換角色後保留 |
| **DamageReplay（傷害重放）** | 透過遊戲自身執行回放傷害、記錄事件次數 |
| **CombatTools（戰鬥工具）** | 能量、潛行、捕捉冷卻、怪物行為、無限等戰鬥設定 |
| **RarityScan（稀有度掃描）** | 掃描整張地圖的野生奇波並顯示稀有度／分類 |
| **MapMarkers（地圖標記）** | 列出大地圖標記並可逐一傳送；只列還能拿的寶箱與奇波蛋，可在目前地圖一鍵開寶箱、撿蛋（1.4.0，上游 PR #78 待審） |
| **RouteCapture（路線捕捉）** | 奇波自動捕捉，可按鄰近／整張地圖／未收錄圖鑑規劃路線；0.4.4 修正記錄點模式漏點、首次傳送偏移、傳送逾時整個停止，並加擊殺統計（上游 PR #83 待審） |
| **PlayerTeleport（玩家傳送）** | 傳送受控玩家、追蹤目標、游標所指地圖座標 |
| **CharacterScale（角色模型縮放）** | 放大／縮小受控角色模型，可相機跟隨 |
| **HomeAutomation（家園自動化）** | 澆水、收穫、補種、牧場、石磨；1.2.0 新增「工坊」頁：自動孵蛋、烹飪、製作商品（上游 PR #84 待審） |
| **NoSkillCD（技能無冷卻）** | 清除角色、奇波合擊、坐騎技能與衝刺的冷卻；1.0.1 修正長時間使用後失效（上游 PR #79 待審） |
| **HomeInventory（家園倉庫）** | 把倉庫、家園與奇波匯出成 JSON 並檢視 |
| **HomeKiboPlanner（家園奇波排班）** | 依奇波天性推薦家園派駐，可一鍵套用推薦或清空在崗奇波 |
| **KeepOneHp（保留一滴血）** | 用遊戲自帶的血量鎖把怪物壓在最後一點血，BOSS（保留約 5% 血量）、稀有變體、普通奇波可分別開關；被鎖的怪不會死，擊殺任務、掉落與擊殺統計不會推進（第三方，上游 PR #76 待審） |
| **DormOutfit（宿舍外觀外穿）** | 勾選的角色在宿舍以外（大世界、家園）也顯示宿舍形象，只改本機顯示（0.1.4，上游 PR #89 待審） |
| **KiboRelease（放生）** | 依安全規則批次放生倉庫奇波（不可逆，會先確認） |
| **BackgroundMute（背景靜音）** | 遊戲視窗退到背景時靜音 |

> 功能可用性看遊戲版本與當前場景；選單會顯示目前可用狀態與原因。部分插件為破壞性操作（捕捉、放生等），彼此可能互斥，選單會提示。**遊戲更新後請用配套版本。**

## 🀄 繁體中文整合做了什麼

上游 `main` 自 **`b37d0a9`** 起已**原生內建繁體中文**（`Locale::ZhTw`、遊戲內可選「繁體中文」、完整字形 `GetGlyphRangesChineseFull()`、host 與各插件 `zh-TW.json`，`NOTICE` 致謝採用我方 TC contribution package）。我方早期貢獻的 i18n／字形框架，以及後續大部分的繁中 overlay 都已併回上游，所以本家線的整合工作已大幅下降，目前只剩：

- **上游已採納的部分**（隨 **#47 / #48 / #49 合併**進 CabbirdAP 本家）：外掛→插件、`card.1000009` 卡名補成「無瑕的星結卡」、TrialKibo 等殘簡清理、補 `KiboRelease` 的 `zh-TW` locale、option-2 啟動器語言連動（上游版本寫入啟動器旁的 `Cabbird/cabbird.ini`）。
- **本倉庫保留的 patch（10 個，依序套在乾淨上游 `v1.3.1`）**：
  - `patches/Cabbird-upstream-v1.3.1-zh-TW-overlay.patch`：上游未收下的台灣用語（重新整理→刷新、臺→台）與 RouteCapture 殘簡（制作→製作、日志→日誌），共 12 個 zh-TW 檔、32 條（已另提上游 PR [#72](https://github.com/CabbirdAP/Cabbird/pull/72)）。
  - `patches/Cabbird-upstream-v1.3.1-ExplorationTools-tw-compat.patch`：探索工具台服相容修正（自動採集不再停住、掃描實際奇波蛋來撿、自動關撿蛋彈窗），國際（台）／日／陸三服實測可用；另加**多關鍵字**：「採集名稱或 ID」可用空格、逗號、頓號等分隔填多個關鍵字（例：`礦 花`），符合任一個就採，國際（台）服實測可用。兩項都已提上游 PR [#71](https://github.com/CabbirdAP/Cabbird/pull/71)。
  - `patches/Cabbird-upstream-v1.3.1-launcher-tw-update.patch`：啟動器改為本倉庫版——自動更新查詢 `liuyuns2/Cabbird-TW`、更新包名 `Cabbird-TW-<版本>-runtime.zip`、執行檔改名 `CabbirdLauncher-TW.exe`、標題列／檔案資訊／「關於」連結標示 TW、不預設上游網盤連結。只屬於本整合版，不送上游。
  - `patches/Cabbird-upstream-v1.3.1-KeepOneHp-pr76.patch`：第三方插件 **KeepOneHp（保留一滴血）**，即上游 PR [#76](https://github.com/CabbirdAP/Cabbird/pull/76)（作者 laoyb114514，目前版本 `9a6a6fc`；`v1.3.1-upstream-tw.6` 起跟進，之前出貨的是作者改版前的內容）的內容原樣套用，另補繁中 `zh-TW.json`。上游合併或修改後以上游版本為準。
  - `patches/Cabbird-upstream-v1.3.1-MapMarkers-pr78.patch`：**地圖標記 1.4.0**，即上游 PR [#78](https://github.com/CabbirdAP/Cabbird/pull/78)（作者 ruoshii）的內容原樣套用，另補繁中 `zh-TW.json`（PR 刪掉了舊的繁中檔；本檔沿用舊譯法，並把「地圖示記」更正為「地圖標記」）。因為會改到 overlay 動過的 `zh-TW.json`，要在 overlay 之後套用。上游合併或修改後以上游版本為準。
  - `patches/Cabbird-upstream-v1.3.1-NoSkillCD-pr79.patch`：**技能無冷卻 1.0.1**，即上游 PR [#79](https://github.com/CabbirdAP/Cabbird/pull/79)（作者 ruoshii）的內容原樣套用：改讀遊戲自己的實體列表，修正長時間使用後失效。
  - `patches/Cabbird-upstream-v1.3.1-RouteCapture-pr83.patch`：**路線捕捉 0.4.4**，即上游 PR [#83](https://github.com/CabbirdAP/Cabbird/pull/83)（作者 Sakuya）的內容原樣套用，繁中檔另修殘簡（制作→製作、日志→日誌）。要在 overlay 之後套用。
  - `patches/Cabbird-upstream-v1.3.1-HomeAutomation-pr84.patch`：**家園自動化 1.2.0（工坊：孵蛋／烹飪／商品）**，即上游 PR [#84](https://github.com/CabbirdAP/Cabbird/pull/84)（作者 Sakuya）的內容原樣套用；`assets/names.json` 的繁中名稱另依台服客戶端字串改為官方用字（57 處），介面用語「重新整理」→「刷新」。要在 overlay 之後套用。
  - 後三個是上游插件的待審 PR，之前出貨的是作者發的測試版成品，本版起改為從 PR 源碼建置；上游合併或修改後以上游版本為準。
  - `patches/Cabbird-upstream-v1.3.1-DormOutfit-pr89.patch`：**宿舍外觀外穿 0.1.4（DormOutfit）**，即上游 PR [#89](https://github.com/CabbirdAP/Cabbird/pull/89)（作者 Sakuya）的內容原樣套用，PR 已附繁中（`v1.3.1-upstream-tw.6` 起收錄）。上游合併或修改後以上游版本為準。
  - `patches/Cabbird-upstream-v1.3.1-RouteCapture-card-1000009.patch`：補上路線捕捉選卡畫面缺的**無瑕的星結卡**卡面 `assets/cards/1000009.png`（上游只附了另外 9 張；卡面與 Kibo 的星結卡圖示相同），已另開上游 PR [#91](https://github.com/CabbirdAP/Cabbird/pull/91)（`v1.3.1-upstream-tw.7` 起收錄）。
- **打包與台服預設**：`cabbird.ini [Platform] Language=zh-TW`、整合上游 `v1.3.1` 的 37 個插件並出貨；上游已封存的 `PlayerCoords`（含 `ARCHIVED.md`）本版不收，故上游部分為 37（上游 38 − 1），另加上游作者另行發佈、`main` 尚未收錄的家園奇波排班 1.1.1，以及上游 PR #76 待審的保留一滴血 KeepOneHp、上游 PR #89 待審的宿舍外觀外穿 DormOutfit（都自 PR 源碼建置），共 40；地圖標記換成上游 PR #78 待審的 1.4.0；技能無冷卻、路線捕捉、家園自動化分別換成上游 PR #79／#83／#84 待審的 1.0.1／0.4.4／1.2.0（都自 PR 源碼建置）；清除執行期暫存與個人設定後出貨。

> 本家線**原則上不加入第三方社群插件**；出貨插件都來自上游作者（37 個來自上游 `main`，加上上游作者另行發佈、`main` 尚未收錄的家園奇波排班）。**例外**：已向上游送 PR、源碼公開、待審中的第三方插件可以破例收錄，並從該 PR 的源碼自行建置（目前有保留一滴血 KeepOneHp，上游 PR [#76](https://github.com/CabbirdAP/Cabbird/pull/76)；地圖標記 1.4.0，上游 PR [#78](https://github.com/CabbirdAP/Cabbird/pull/78)）；上游插件的待審 PR（技能無冷卻 [#79](https://github.com/CabbirdAP/Cabbird/pull/79)、路線捕捉 [#83](https://github.com/CabbirdAP/Cabbird/pull/83)、家園自動化 [#84](https://github.com/CabbirdAP/Cabbird/pull/84)）與新插件宿舍外觀外穿 [#89](https://github.com/CabbirdAP/Cabbird/pull/89) 同樣從 PR 源碼建置。上游合併或修改後以上游版本為準。社群插件的源碼貢獻（供上游採納）另放在 `community-plugins/`。

## 🌿 本家線（CabbirdAP upstream，`v1.3.1-upstream-tw`）

本倉庫的**正式版（Latest）**即這條 **本家線**：直接以 **CabbirdAP/Cabbird 上游**（本版基於上游 release `v1.3.1`，commit `b2c3a74`）為基底的繁體（台服）整合。

- 源碼樹：`cabbird-1.3.1-upstream-tw-src/`（上游 `v1.3.1` ＋ 下列 10 個 patch）。
- 免編譯 prebuilt：`prebuilt-1.3.1-upstream/`（`Cabbird.Core.dll`、`CabbirdLauncher-TW.exe`）。
- patch：`patches/Cabbird-upstream-v1.3.1-zh-TW-overlay.patch`（台灣用語 overlay）、`patches/Cabbird-upstream-v1.3.1-ExplorationTools-tw-compat.patch`（探索工具台服相容修正＋多關鍵字）、`patches/Cabbird-upstream-v1.3.1-launcher-tw-update.patch`（啟動器自動更新跟隨本倉庫、改名 TW）、`patches/Cabbird-upstream-v1.3.1-KeepOneHp-pr76.patch`（保留一滴血，上游 PR #76＋繁中）、`patches/Cabbird-upstream-v1.3.1-MapMarkers-pr78.patch`（地圖標記 1.4.0，上游 PR #78＋繁中）、`patches/Cabbird-upstream-v1.3.1-NoSkillCD-pr79.patch`（技能無冷卻 1.0.1，上游 PR #79）、`patches/Cabbird-upstream-v1.3.1-RouteCapture-pr83.patch`（路線捕捉 0.4.4，上游 PR #83＋繁中修正）、`patches/Cabbird-upstream-v1.3.1-HomeAutomation-pr84.patch`（家園自動化 1.2.0，上游 PR #84＋台服名稱）、`patches/Cabbird-upstream-v1.3.1-DormOutfit-pr89.patch`（宿舍外觀外穿 0.1.4，上游 PR #89）、`patches/Cabbird-upstream-v1.3.1-RouteCapture-card-1000009.patch`（路線捕捉補無瑕的星結卡卡面，上游 PR #91）。
- 依 **AGPL-3.0-only** 公開完整源碼。

## 🧩 搭配 Kibo 一起用（雙注入）

Cabbird 可和 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時掛載（Cabbird 選單預設 `Insert`、Kibo 預設 `PageUp`，預設不衝突）。從 Kibo 啟動器勾「同時載入 Cabbird」並選 Cabbird 運行包目錄，即可一次雙注入。

## ⚠️ 使用前須知

- 這是**第三方遊戲工具**，請自行評估風險、自負使用責任；本專案與遊戲官方、上游團隊無隸屬關係。
- 部分插件（放生等）操作**不可逆**，執行前選單會確認。
- 遊戲每次更新都可能讓功能暫時失效，請等配套版本再用。

## 🛠️ 從源碼建置

**本家線（正式版）**

- 繁中化後的完整源碼在 `cabbird-1.3.1-upstream-tw-src/`（上游 release `v1.3.1`＝`b2c3a74`），用 CMake preset `windows-vs2026`（VS 2026 BuildTools 內建 CMake）建置、組態 `RelWithDebInfo`，版號帶 `-DCABBIRD_RELEASE_VERSION=1.3.1-upstream-tw.7`（要與 release tag 去掉 `v` 後一致，啟動器才會判斷版本）。相對上游 `v1.3.1` 的差異只有十個 patch：**台灣用語 overlay**（`patches/Cabbird-upstream-v1.3.1-zh-TW-overlay.patch`，只動 zh-TW locale）與**探索工具台服相容修正＋多關鍵字**（`patches/Cabbird-upstream-v1.3.1-ExplorationTools-tw-compat.patch`）與**啟動器跟隨本倉庫**（`patches/Cabbird-upstream-v1.3.1-launcher-tw-update.patch`）與**保留一滴血**（`patches/Cabbird-upstream-v1.3.1-KeepOneHp-pr76.patch`）與**地圖標記 1.4.0**（`patches/Cabbird-upstream-v1.3.1-MapMarkers-pr78.patch`）與**技能無冷卻 1.0.1**（`patches/Cabbird-upstream-v1.3.1-NoSkillCD-pr79.patch`）與**路線捕捉 0.4.4**（`patches/Cabbird-upstream-v1.3.1-RouteCapture-pr83.patch`）與**家園自動化 1.2.0**（`patches/Cabbird-upstream-v1.3.1-HomeAutomation-pr84.patch`）與**宿舍外觀外穿 0.1.4**（`patches/Cabbird-upstream-v1.3.1-DormOutfit-pr89.patch`）與**路線捕捉無瑕的星結卡卡面**（`patches/Cabbird-upstream-v1.3.1-RouteCapture-card-1000009.patch`，二進位 patch，請用 `git apply --binary`），依上列順序 `git apply -p1` 到乾淨 `v1.3.1`；其餘 i18n／字型與啟動器語言連動，上游已原生吸收。
- 免編譯：`prebuilt-1.3.1-upstream/Cabbird.Core.dll`、`prebuilt-1.3.1-upstream/CabbirdLauncher-TW.exe`（**自上述源碼以 `RelWithDebInfo` 重新編譯**，含完整字形 glyph、無內嵌建置路徑；非上游 binary）。`Cabbird.Core.dll` 放進安裝目錄的 `Cabbird/`、`CabbirdLauncher-TW.exe` 放在 `Cabbird/` 的上一層。

**替代／舊線（v1.5.4，CarolBcsi fork）**

- 完整源碼在 `cabbird-1.5.4-tw-src/`，建置方式同上。純繁中化 diff：`patches/Cabbird-1.5.4-TW-繁中化.patch`（可 `git apply -p1` 到乾淨 1.5.4 源碼樹）。免編譯 binary 在 `prebuilt/`。
- 社群插件的繁中貢獻（文本／源碼）在 `community-plugins/`（`SS_RouteCapture`、`SS_Capture`、`SS_AutoMill`）。
- 家園奇波排班 1.1.1（上游作者另行發佈、上游尚無源碼）的繁中文字檔另收在 `test-builds-tw/`。家園自動化 1.2.0、路線捕捉 0.4.4 已有上游 PR 源碼，自本版起併入上方源碼樹。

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
- **后续繁中 overlay 大部分已并回上游**（随 **#47 / #48 / #49** 合并）：外掛→插件、`card.1000009`「无瑕的星结卡」（`zh-CN`／`zh-TW`，此卡名各语言原为占位）、`TrialKibo` 等残留简体清理、补 `KiboRelease` 的 `zh-TW`、启动器切语言时连动写入 `cabbird.ini`（option-2）。
- **本版保留十个 patch**（依序套用到干净 `v1.3.1`）：`patches/Cabbird-upstream-v1.3.1-zh-TW-overlay.patch`（上游未收的台湾用语：重新整理→刷新、臺→台，以及 RouteCapture 残留简体 制作／日志，共 12 个 zh-TW 文件、32 条；已另开 PR [#72](https://github.com/CabbirdAP/Cabbird/pull/72)）；`patches/Cabbird-upstream-v1.3.1-ExplorationTools-tw-compat.patch`（探索工具台服兼容修正：自动采集不再卡住、扫描实际奇波蛋拾取、自动关闭拾蛋弹窗；另加多关键字：「采集名称或 ID」可用空格、逗号等分隔填多个关键字；两项都已另开 PR [#71](https://github.com/CabbirdAP/Cabbird/pull/71)）；`patches/Cabbird-upstream-v1.3.1-launcher-tw-update.patch`（启动器改为本仓库版：自动更新查询 `liuyuns2/Cabbird-TW`、更新包 `Cabbird-TW-<版本>-runtime.zip`、执行档改名 `CabbirdLauncher-TW.exe` 以便和官方版区分；仅属本整合版，不送上游）；`patches/Cabbird-upstream-v1.3.1-KeepOneHp-pr76.patch`（第三方插件 KeepOneHp，即上游 PR [#76](https://github.com/CabbirdAP/Cabbird/pull/76)（目前版本 `9a6a6fc`）原样套用并补繁中 `zh-TW.json`；本线原则上不收第三方插件，已送上游 PR、源码公开的破例收录，上游合并或修改后以上游为准）；`patches/Cabbird-upstream-v1.3.1-MapMarkers-pr78.patch`（地图标记 1.4.0，即上游 PR [#78](https://github.com/CabbirdAP/Cabbird/pull/78) 原样套用并补繁中 `zh-TW.json`——该 PR 删除了原有的繁中文件；同属破例收录，需在 overlay 之后套用）；`patches/Cabbird-upstream-v1.3.1-NoSkillCD-pr79.patch`（技能无冷却 1.0.1，即上游 PR [#79](https://github.com/CabbirdAP/Cabbird/pull/79) 原样套用）；`patches/Cabbird-upstream-v1.3.1-RouteCapture-pr83.patch`（路线捕捉 0.4.4，即上游 PR [#83](https://github.com/CabbirdAP/Cabbird/pull/83) 原样套用，繁中文件另修残留简体 制作／日志；需在 overlay 之后套用）；`patches/Cabbird-upstream-v1.3.1-HomeAutomation-pr84.patch`（家园自动化 1.2.0，即上游 PR [#84](https://github.com/CabbirdAP/Cabbird/pull/84) 原样套用，`assets/names.json` 的繁体名称另依台服客户端字串改为官方用字 57 处、「重新整理」→「刷新」；需在 overlay 之后套用）。后三个是上游插件的待审 PR，此前出货的是作者发布的测试版成品，本版起改为从 PR 源码建置，上游合并或修改后以上游为准；`patches/Cabbird-upstream-v1.3.1-DormOutfit-pr89.patch`（宿舍外观外穿 0.1.4，即上游 PR [#89](https://github.com/CabbirdAP/Cabbird/pull/89) 原样套用，PR 已附繁中；自 `v1.3.1-upstream-tw.6` 起收录）；`patches/Cabbird-upstream-v1.3.1-RouteCapture-card-1000009.patch`（补上路线捕捉选卡画面缺的「无瑕的星结卡」卡面 `assets/cards/1000009.png`，已另开上游 PR [#91](https://github.com/CabbirdAP/Cabbird/pull/91)；自 `v1.3.1-upstream-tw.7` 起收录）。
- **打包阶段产物（不在源码树）**：`cabbird.ini [Platform] Language=zh-TW`、整合打包、上游已封存的 `PlayerCoords` 不随包出货。
- 依 **AGPL-3.0-only** 公开完整源码（本家线 `cabbird-1.3.1-upstream-tw-src/`；替代线 `cabbird-1.5.4-tw-src/`）。社群插件的繁中贡献见 `community-plugins/`（仅文本／源码，不含 binary）。家园奇波排班 1.1.1（上游作者另行发布、上游尚无源码）的繁中文本另收在 `test-builds-tw/`；家园自动化 1.2.0、路线捕捉 0.4.4 已有上游 PR 源码，本版起并入源码树。
