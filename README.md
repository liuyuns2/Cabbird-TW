# Cabbird-TW — 繁體中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
![servers](https://img.shields.io/badge/%E4%BC%BA%E6%9C%8D-%E5%9C%8B%E9%9A%9B%2F%E6%97%A5%2F%E9%99%B8%20%E9%80%9A%E7%94%A8-brightgreen)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

**Cabbird 是《藍色星原：旅謠》的遊戲內插件平台**，用一個啟動器掛載多個插件，把各種輔助功能收在同一個中文選單裡。這裡是由 **liuyuns2** 維護的 **繁體中文（台灣用語）整合版**。**正式版（Latest）為本家線**，直接跟進上游 **CabbirdAP**（本版等同上游 release **`v1.4.0`**＝`9d79cb0`，再加本倉庫的修改），內含 **41 個插件**（40 個來自上游，另加本倉庫的「抓工作奇波」）；另保留一條以上游 **v1.5.4**（CarolBcsi fork）為基底的**替代／舊線**，功能相近、可繼續使用。

> **本倉庫正式版（Latest）＝ 本家線 `v1.4.0-upstream-tw.12`**（等同上游 CabbirdAP release `v1.4.0`＝`9d79cb0`，再加本倉庫的 8 個 patch；版號自 `tw.11` 起跟著上游改為 1.4.0）。前一版 `v1.4.0-upstream-tw.11`、`v1.3.1-upstream-tw.10`、`v1.3.1-upstream-tw.9`、`v1.3.1-upstream-tw.8`、`v1.3.1-upstream-tw.7`、`v1.3.1-upstream-tw.6`、`v1.3.1-upstream-tw.5`、`v1.3.1-upstream-tw.4`、`v1.3.1-upstream-tw.3`、`v1.3.1-upstream-tw.2`、`v1.3.1-upstream-tw`、`v1.2.1-upstream-tw.3` 保留為舊版。`v1.5.4-tw`（CarolBcsi fork 線）保留為**替代／舊線**。兩條是**不同 fork、版號不可互比**（本家線基底是 CabbirdAP 的 1.x，不是這條的 1.5.x）。

> 🀄 **介面全繁體**，台灣用語校正過，字型用完整字形（繁體字不缺字）。
> 🌏 **三服通用**：國際服（台港澳）／日服／陸服都能用，啟動器裡選對應客戶端即可；介面語言不受伺服器影響。
> 🧩 可和姊妹作 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時使用（雙注入）。
> ✅ **上游 `main` 已原生內建繁體中文**（採納了我們早期貢獻的 i18n／字形框架），我方的繁中 overlay 大部分也已併回上游（#47／#48／#49），台灣用語 overlay（#72）、星結卡卡面（#91）、家園自動化的台服名稱（#94）、探索工具台服修正（#71）與路線捕捉挖礦修正（#93）也已合併，本整合版只剩啟動器改版、幾個插件的修正與加強（地圖標記、路線捕捉、奇波放生）、新插件「抓工作奇波」，以及少數台灣用語，見下方〈繁體中文整合做了什麼〉。

---

## 📥 下載與安裝

> ⬇️ **下載哪個？** 第一次安裝或手動更新 → 下載 **`Cabbird-TC-upstream-v1.4.0-tw.12.zip`**；已經在用 `CabbirdLauncher-TW.exe` → 什麼都不用下載，打開啟動器會自動更新。`…-runtime.zip`（給啟動器自動更新用）和「Source code」（原始碼）都**不用下載**。

1. 到 **[Releases](https://github.com/liuyuns2/Cabbird-TW/releases)** 下載最新的正式版 **`Cabbird-TC-upstream-v1.4.0-tw.12.zip`**（本家線完整運行包，已含 41 個插件）。
2. 解壓到任意資料夾（建議全英文路徑）。系統需先裝好 **Visual C++ x64 執行庫**。
3. 解壓後執行**頂層**的 **`CabbirdLauncher-TW.exe`**（在 `Cabbird/` 的上一層，不是 `Cabbird/` 裡面）。
4. 在啟動器裡 **選擇客戶端**（國際／日服／陸服），確認 **啟動器目錄** 與 **遊戲目錄**（要直接含 `AzurPromilia.exe`），關閉遊戲後按 **啟動**。
5. 進遊戲後，選單預設按 **`Insert`** 開／關。本整合預設已走 `zh-TW`（`cabbird.ini [Platform] Language=zh-TW`）。

> 💡 更新運行包前先關遊戲和啟動器。首次執行會自動生成設定檔，發佈包不含個人設定。

> 🔄 **自動更新跟隨本倉庫**（自 `v1.3.1-upstream-tw.2` 起）：啟動器會檢查 **本倉庫** 的最新正式版，不會再抓上游 CabbirdAP 的官方包來覆蓋。怎麼分辨：啟動器檔名與標題列是 **`CabbirdLauncher-TW`**、「目前版本」顯示 **`1.4.0-upstream-tw.12`** 這類帶 `upstream-tw` 的版號、「關於」的 GitHub 指向本倉庫；本家官方版則是 `CabbirdLauncher`、版號 `1.4.0`。從舊版（`CabbirdLauncher.exe`）升上來需要**手動下載一次**，建議解壓到新資料夾，或刪掉舊的 `CabbirdLauncher.exe`，避免兩個啟動器並存。

## ✨ 插件亮點

本家線完整 **41 個插件**（40 個來自上游，另加本倉庫的「抓工作奇波」）皆為繁體中文介面。常用的幾個（版本以本版運行包為準）：

| 插件 | 做什麼 |
| --- | --- |
| **BuffTools（增益工具）** | 依名稱選取遊戲原生增益，切換角色後保留 |
| **DamageReplay（傷害重放）** | 透過遊戲自身執行回放傷害、記錄事件次數 |
| **CombatTools（戰鬥工具）** | 能量、潛行、捕捉冷卻、怪物行為、無限等戰鬥設定 |
| **RarityScan（稀有度掃描）** | 掃描整張地圖的野生奇波並顯示稀有度／分類 |
| **MapMarkers（地圖標記）** | 列出大地圖標記並可逐一傳送，其他地圖的標記也能跨圖傳送；只列還能拿的寶箱與奇波蛋，可在目前地圖一鍵開寶箱、撿蛋（1.4.1，上游 PR #78，已合併；另加本倉庫的跨圖傳送等修正） |
| **RouteCapture（路線捕捉）** | 奇波自動捕捉，可按鄰近／整張地圖／未收錄圖鑑規劃路線。本版加強：新芽山谷與弗利斯城邦**雙圖輪替**、等待重生時**換圖挖礦**（挖完自動換另一張圖）、傳送失敗自動重試、挖礦日誌與**錯誤日誌**；新功能預設關閉 |
| **WorkKibo（抓工作奇波）** | 本倉庫新增。勾選想要的工種與奇波（標示 T0～T3 分級），自動規劃路線去抓，抓到後列出工種評分；有「一鍵配置」可一次勾好所有工種；可選擇放生未達標的（**無法復原**，預設關閉）。由路線捕捉改作，插件本身預設不啟用 |
| **PlayerTeleport（玩家傳送）** | 傳送受控玩家、追蹤目標、游標所指地圖座標 |
| **CharacterScale（角色模型縮放）** | 放大／縮小受控角色模型，可相機跟隨 |
| **HomeAutomation（家園自動化）** | 澆水、收穫、補種、牧場、石磨；1.2.0 新增「工坊」頁：自動孵蛋、烹飪、製作商品（上游 PR #84，已合併；工坊設定即時生效、佇列滿時自動停止，上游 PR #94，已合併） |
| **NoSkillCD（技能無冷卻）** | 清除角色、奇波合擊、坐騎技能與衝刺的冷卻；1.0.1 修正長時間使用後失效，並加強執行期安全檢查（上游 PR #79，已合併） |
| **HomeInventory（家園倉庫）** | 把倉庫、家園與奇波匯出成 JSON 並檢視 |
| **HomeKiboPlanner（家園奇波排班）** | 依奇波天性推薦家園派駐，可一鍵套用推薦或清空在崗奇波；套用時會撤下不在推薦名單的在崗奇波（1.1.1，上游 PR #92，已合併） |
| **KeepOneHp（保留一滴血）** | 用遊戲自帶的血量鎖把怪物壓在最後一點血，BOSS（保留約 5% 血量）、稀有變體、普通奇波可分別開關；被鎖的怪不會死，擊殺任務、掉落與擊殺統計不會推進（上游 PR #76，已合併） |
| **DormOutfit（宿舍外觀外穿）** | 勾選的角色在宿舍以外（大世界、家園）也顯示宿舍形象，只改本機顯示（0.1.5，上游 PR #89，已合併） |
| **KiboRelease（放生）** | 依安全規則批次放生倉庫奇波（不可逆，會先確認）；本版修正開著「每個物種至少保留一隻」時全部被拒絕放生 |
| **BackgroundMute（背景靜音）** | 遊戲視窗退到背景時靜音 |

> 功能可用性看遊戲版本與當前場景；選單會顯示目前可用狀態與原因。部分插件為破壞性操作（捕捉、放生等），彼此可能互斥，選單會提示。**遊戲更新後請用配套版本。**

## 🀄 繁體中文整合做了什麼

上游 `main` 自 **`b37d0a9`** 起已**原生內建繁體中文**（`Locale::ZhTw`、遊戲內可選「繁體中文」、完整字形 `GetGlyphRangesChineseFull()`、host 與各插件 `zh-TW.json`，`NOTICE` 致謝採用我方 TC contribution package）。我方早期貢獻的 i18n／字形框架，以及後續大部分的繁中 overlay 都已併回上游，所以本家線的整合工作已大幅下降，目前只剩：

- **上游已採納的部分**（隨 **#47 / #48 / #49 / #71 / #72 / #91 / #93 / #94 合併**進 CabbirdAP 本家）：外掛→插件、`card.1000009` 卡名補成「無瑕的星結卡」、TrialKibo 等殘簡清理、補 `KiboRelease` 的 `zh-TW` locale、option-2 啟動器語言連動（上游版本寫入啟動器旁的 `Cabbird/cabbird.ini`）；台灣用語（重新整理→刷新、臺→台）與 RouteCapture 殘簡（#72）；路線捕捉的無瑕的星結卡卡面（#91）；家園自動化 `assets/names.json` 的 57 處台服名稱（#94，作者採用我們在 #84 整理的對照表）；探索工具的台服相容修正、多關鍵字與撿書修正（#71）；路線捕捉的挖礦修正（#93）。
- **上游已合併、本版直接沿用上游的插件**：家園自動化 1.2.0 工坊（[#84](https://github.com/CabbirdAP/Cabbird/pull/84)、[#94](https://github.com/CabbirdAP/Cabbird/pull/94)）、宿舍外觀外穿 0.1.5（[#89](https://github.com/CabbirdAP/Cabbird/pull/89)）、探索工具（[#71](https://github.com/CabbirdAP/Cabbird/pull/71)）、保留一滴血 1.0.0（[#76](https://github.com/CabbirdAP/Cabbird/pull/76)）、技能無冷卻 1.0.1（[#79](https://github.com/CabbirdAP/Cabbird/pull/79)）。
- **本倉庫保留的 patch（8 個，依序套在乾淨上游 `v1.4.0`＝`9d79cb0`）**：
  - `patches/Cabbird-upstream-v1.4.0-launcher-tw-update.patch`：啟動器改為本倉庫版——自動更新查詢 `liuyuns2/Cabbird-TW`、更新包名 `Cabbird-TW-<版本>-runtime.zip`、執行檔改名 `CabbirdLauncher-TW.exe`、標題列／檔案資訊／「關於」連結標示 TW、不預設上游網盤連結。只屬於本整合版，不送上游。
  - `patches/Cabbird-upstream-v1.4.0-MapMarkers-fixes.patch`：地圖標記 1.4.1（上游 [#78](https://github.com/CabbirdAP/Cabbird/pull/78)，作者 ruoshii，已合併）加上本倉庫的修正：**跨圖傳送**（原版對其他地圖的標記傳送會失敗，改為可正常到達；也不再自動按下花費確認）、**開單顆寶箱**不會連帶開啟整張地圖的寶箱、**換圖後**以目前所在地圖為準，不會用舊地圖的座標傳送。以上修正都在國際（台）服實測過，並已送上游 [#103](https://github.com/CabbirdAP/Cabbird/pull/103)，待審；本版另含 #103 審查意見的修正（連續點標記不會傳錯、跨圖傳送能完整取消），還沒實測。另調整少數繁中用語。
  - `patches/Cabbird-upstream-v1.4.0-HomeKiboPlanner-zh-TW.patch`：家園奇波排班（1.1.1，上游 [#92](https://github.com/CabbirdAP/Cabbird/pull/92)）的繁中 `zh-TW.json` 換成本倉庫的台灣用語版，程式碼與上游相同。
  - `patches/Cabbird-upstream-v1.4.0-RouteCapture-WorkKibo.patch`：路線捕捉 0.4.4（上游 [#83](https://github.com/CabbirdAP/Cabbird/pull/83)、[#93](https://github.com/CabbirdAP/Cabbird/pull/93)）加上雙圖輪替、換圖挖礦、傳送重試、錯誤日誌等，以及由它改作的新插件 **抓工作奇波（WorkKibo）**。兩者共用原始碼，但各自編成獨立的插件，視窗與設定互不影響。原作者 Sakuya。已送上游 [#106](https://github.com/CabbirdAP/Cabbird/pull/106)、[#107](https://github.com/CabbirdAP/Cabbird/pull/107)，待審；本版另含 #106、#107 審查意見的修正（雙圖輪替時，同一張圖重新規劃會換掉舊的奇波名單；挖礦不會把讀取失敗的礦點記成不是礦；抓工作奇波用熱鍵開始也會規劃路線等）。
  - `patches/Cabbird-upstream-v1.4.0-KiboRelease-keep-one.patch`：奇波放生，修正開著「每個物種至少保留一隻」時全部被拒絕放生；送出前改用整個倉庫計算，會歸零的物種留下最好的一隻。
  - `patches/Cabbird-upstream-v1.4.0-HomeInventory-zh-TW.patch`：家園倉庫繁中錯字（喂→餵）。
  - `patches/Cabbird-upstream-v1.4.0-HomeKiboPlanner-chinese-path.patch`：家園奇波排班，修正 Cabbird 放在有中文的資料夾、Windows 又是預設的 Big5 編碼時，啟動就失敗（`on_start failed: code=5`）。
  - `patches/Cabbird-upstream-v1.4.0-RouteCapture-PR112-clear-error.patch`：路線捕捉與抓工作奇波，遊戲載入完成後清掉殘留的「捕捉暫不可用」。採用上游 [#112](https://github.com/CabbirdAP/Cabbird/pull/112)（作者 doughnutbean，待審）。
- **打包與台服預設**：`cabbird.ini [Platform] Language=zh-TW`；整合上游的 40 個插件（上游已封存的 `PlayerCoords`（含 `ARCHIVED.md`）本版不收，上游 41 − 1），另加本倉庫的 `WorkKibo`，共 41 個，全部從源碼建置。家園奇波排班沿用舊版的資料夾名 `plugins/cabbird.home-kibo-planner/`，讓自動更新直接覆蓋舊版。清除執行期暫存與個人設定後出貨。

> 本家線**原則上不加入第三方社群插件**；出貨插件來自上游 `main`，另加本倉庫自己改作的「抓工作奇波」。**例外**：已向上游送 PR、源碼公開、待審中的插件可以破例收錄，並從該 PR 的源碼自行建置（目前沒有）。上游合併或修改後以上游版本為準。社群插件的源碼貢獻（供上游採納）另放在 `community-plugins/`。

## 🌿 本家線（CabbirdAP upstream，`v1.4.0-upstream-tw`）

本倉庫的**正式版（Latest）**即這條 **本家線**：直接以 **CabbirdAP/Cabbird 上游**（本版等同 release `v1.4.0`＝`9d79cb0`）為基底的繁體（台服）整合。版號跟著上游，`tw.11` 起為 `1.4.0-upstream-tw.N`，N 接續前面的版本。

- 源碼樹：`cabbird-1.4.0-upstream-tw-src/`（上游 `v1.4.0` ＋ 上方 8 個 patch）。
- 免編譯 prebuilt：`prebuilt-1.4.0-upstream/`（`Cabbird.Core.dll`、`CabbirdLauncher-TW.exe`）。
- patch：`patches/Cabbird-upstream-v1.4.0-*.patch`，共 8 個，套用順序見上方〈繁體中文整合做了什麼〉。
- 依 **AGPL-3.0-only** 公開完整源碼。

## 🧩 搭配 Kibo 一起用（雙注入）

Cabbird 可和 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時掛載（Cabbird 選單預設 `Insert`、Kibo 預設 `PageUp`，預設不衝突）。從 Kibo 啟動器勾「同時載入 Cabbird」並選 Cabbird 運行包目錄，即可一次雙注入。

## ⚠️ 使用前須知

- 這是**第三方遊戲工具**，請自行評估風險、自負使用責任；本專案與遊戲官方、上游團隊無隸屬關係。
- 部分插件（放生等）操作**不可逆**，執行前選單會確認。
- 遊戲每次更新都可能讓功能暫時失效，請等配套版本再用。
- **保留一滴血（KeepOneHp）**：被鎖血的怪不會死，擊殺任務、掉落與擊殺統計都不會推進；要打死請先關掉鎖血。
- **地圖標記 1.4.1（MapMarkers）**：一鍵開寶箱／撿蛋請自行評估風險。
- **路線捕捉、抓工作奇波**：不要同時開，也不要和其他捕捉、擊殺插件一起開。抓工作奇波的「放生未達標的」**無法復原**，預設關閉。開了「等待重生時挖礦」，一張圖挖完會自動換到另一張圖。
- **家園奇波排班（HomeKiboPlanner）**：執行推薦派駐時，不在推薦名單的在崗奇波會被撤下，家園名額沒滿也一樣；不想動到的話請先不要執行。

## 🛠️ 從源碼建置

**本家線（正式版）**

- 繁中化後的完整源碼在 `cabbird-1.4.0-upstream-tw-src/`（上游 `v1.4.0`＝`9d79cb0` ＋ 本倉庫的 patch），用 CMake preset `windows-vs2026`（VS 2026 BuildTools 內建 CMake）建置、組態 `RelWithDebInfo`，版號帶 `-DCABBIRD_RELEASE_VERSION=1.4.0-upstream-tw.12`（要與 release tag 去掉 `v` 後一致，啟動器才會判斷版本）。相對上游 `v1.4.0` 的差異只有 8 個 patch（`patches/Cabbird-upstream-v1.4.0-*.patch`），依〈繁體中文整合做了什麼〉列出的順序以 `git apply --binary -p1` 套到乾淨的 `v1.4.0`（`9d79cb0`）；套完的結果與 `cabbird-1.4.0-upstream-tw-src/` 完全相同。
- 免編譯：`prebuilt-1.4.0-upstream/Cabbird.Core.dll`、`prebuilt-1.4.0-upstream/CabbirdLauncher-TW.exe`（**自上述源碼以 `RelWithDebInfo` 重新編譯**，含完整字形 glyph、無內嵌建置路徑；非上游 binary）。`Cabbird.Core.dll` 放進安裝目錄的 `Cabbird/`、`CabbirdLauncher-TW.exe` 放在 `Cabbird/` 的上一層。

**替代／舊線（v1.5.4，CarolBcsi fork）**

- 完整源碼在 `cabbird-1.5.4-tw-src/`，建置方式同上。純繁中化 diff：`patches/Cabbird-1.5.4-TW-繁中化.patch`（可 `git apply -p1` 到乾淨 1.5.4 源碼樹）。免編譯 binary 在 `prebuilt/`。
- 社群插件的繁中貢獻（文本／源碼）在 `community-plugins/`（`SS_RouteCapture`、`SS_Capture`、`SS_AutoMill`）。
- `test-builds-tw/` 原本收錄上游尚無源碼的插件文字檔；家園奇波排班已由上游合併（PR #92），目前沒有收錄任何插件。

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
- **后续繁中 overlay 已并回上游**（随 **#47 / #48 / #49 / #71 / #72 / #91 / #93 / #94** 合并）：外掛→插件、`card.1000009`「无瑕的星结卡」（`zh-CN`／`zh-TW`，此卡名各语言原为占位）、`TrialKibo` 等残留简体清理、补 `KiboRelease` 的 `zh-TW`、启动器切语言时连动写入 `cabbird.ini`（option-2）、台湾用语（重新整理→刷新、臺→台）与 RouteCapture 残留简体（#72）、路线捕捉「无瑕的星结卡」卡面（#91）、家园自动化 `assets/names.json` 的 57 处台服名称（#94）、探索工具台服兼容修正（#71）、路线捕捉挖矿修正（#93）。
- **本版保留八个 patch**（依序套用到干净的 `v1.4.0`＝`9d79cb0`，文件名 `patches/Cabbird-upstream-v1.4.0-*.patch`）：launcher-tw-update（启动器改为本仓库版：自动更新查询 `liuyuns2/Cabbird-TW`、执行档改名 `CabbirdLauncher-TW.exe`；仅属本整合版，不送上游）；MapMarkers-fixes（[#78](https://github.com/CabbirdAP/Cabbird/pull/78) 之上的跨图传送、单颗宝箱、换图后坐标三处修正，问题与修法已回报在该 PR）；HomeKiboPlanner-zh-TW（只把繁中 `zh-TW.json` 换成台湾用语版）；RouteCapture-WorkKibo（路线捕捉加双图轮替、换图挖矿、传送重试、报错日志，以及由其改作的新插件 WorkKibo）；KiboRelease-keep-one（修正「每个物种至少保留一只」时全部拒绝放生）；HomeInventory-zh-TW（错字）；HomeKiboPlanner-chinese-path（修正 Cabbird 放在含中文的路径、系统为 Big5 编码时启动失败）；RouteCapture-PR112-clear-error（采用上游 [#112](https://github.com/CabbirdAP/Cabbird/pull/112)，作者 doughnutbean：绑定恢复后清除残留的错误提示）。本线原则上不收第三方插件，已送上游 PR、源码公开的破例收录。
- **打包阶段产物（不在源码树）**：`cabbird.ini [Platform] Language=zh-TW`、整合打包、上游已封存的 `PlayerCoords` 不随包出货。
- 依 **AGPL-3.0-only** 公开完整源码（本家线 `cabbird-1.4.0-upstream-tw-src/`；替代线 `cabbird-1.5.4-tw-src/`）。社群插件的繁中贡献见 `community-plugins/`（仅文本／源码，不含 binary）。家园奇波排班已由上游合并（PR #92），`test-builds-tw/` 目前不收录插件。
