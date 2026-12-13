# Cabbird-TW — 繁體中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
![servers](https://img.shields.io/badge/%E4%BC%BA%E6%9C%8D-%E5%9C%8B%E9%9A%9B%2F%E6%97%A5%2F%E9%99%B8%20%E9%80%9A%E7%94%A8-brightgreen)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

**Cabbird 是《藍色星原：旅謠》的遊戲內插件平台**，用一個啟動器掛載多個插件，把各種輔助功能收在同一個中文選單裡。這裡是由 **liuyuns2** 維護的 **繁體中文（台灣用語）整合版**。**正式版（Latest）為本家線**，直接跟進上游 **CabbirdAP**（本版以上游 release **`v1.5.0`**（`0592cbb`）為基底，再加本倉庫的修改），內含 **48 個插件**（45 個來自上游，另收錄送審中的「效能調整」「簡化輸出循環」，以及社群插件「定點捕捉／擊殺」）；另保留一條以上游 **v1.5.4**（CarolBcsi fork）為基底的**替代／舊線**，功能相近、可繼續使用。

> **本倉庫正式版（Latest）＝ 本家線 `v1.5.0-upstream-tw.2`**（上游 CabbirdAP release `v1.5.0`（`0592cbb`），再加本倉庫的 31 個 patch；版號跟著上游：`tw.11`～`tw.21` 是 1.4.0，`1.5.0-upstream-tw.1` 起改為 1.5.0，`tw` 序號從 1 重新算）。前一版 `v1.5.0-upstream-tw.1`、`v1.4.0-upstream-tw.21`、`v1.4.0-upstream-tw.20`、`v1.4.0-upstream-tw.19`、`v1.4.0-upstream-tw.18`、`v1.4.0-upstream-tw.17`、`v1.4.0-upstream-tw.16`、`v1.4.0-upstream-tw.15`、`v1.4.0-upstream-tw.14`、`v1.4.0-upstream-tw.13`、`v1.4.0-upstream-tw.12`、`v1.4.0-upstream-tw.11`、`v1.3.1-upstream-tw.10`、`v1.3.1-upstream-tw.9`、`v1.3.1-upstream-tw.8`、`v1.3.1-upstream-tw.7`、`v1.3.1-upstream-tw.6`、`v1.3.1-upstream-tw.5`、`v1.3.1-upstream-tw.4`、`v1.3.1-upstream-tw.3`、`v1.3.1-upstream-tw.2`、`v1.3.1-upstream-tw`、`v1.2.1-upstream-tw.3` 保留為舊版。`v1.5.4-tw`（CarolBcsi fork 線）保留為**替代／舊線**。兩條是**不同 fork、版號不可互比**（本家線基底是 CabbirdAP 的 1.x，不是這條的 1.5.x）。

> 🀄 **介面全繁體**，台灣用語校正過，字型用完整字形（繁體字不缺字）。
> 🌏 **三服通用**：國際服（台港澳）／日服／陸服都能用，啟動器裡選對應客戶端即可；介面語言不受伺服器影響。
> 🧩 可和姊妹作 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時使用（雙注入）。
> ✅ **上游 `main` 已原生內建繁體中文**（採納了我們早期貢獻的 i18n／字形框架），我方的繁中 overlay 大部分也已併回上游（#47／#48／#49），台灣用語 overlay（#72）、星結卡卡面（#91）、家園自動化的台服名稱（#94）、探索工具台服修正（#71）、路線捕捉挖礦修正（#93）、地圖標記（#103）、台灣用語（#104）、奇波放生（#105）、路線捕捉加強（#106）、新插件「抓工作奇波」（#107）、家園奇波排班中文路徑修正（#113）、OptiScaler 補幀相容（#127）、家園自動化「領獎時不跳彈窗」（#142）與日服獨立視窗的插件圖片（#151）也已合併。本整合版只剩啟動器改版、家園奇波排班的飽食度管理與自動掃描、稀有度掃描的換日時間、奇波的繁中名字、主程式輸入加鎖、對上游插件的補修，以及先收進來、還在待審的上游 PR（#126、#139、#149），見下方〈繁體中文整合做了什麼〉。

---

## 📥 下載與安裝

> ⬇️ **下載哪個？** 第一次安裝或手動更新 → 下載 **`Cabbird-TC-upstream-v1.5.0-tw.2.zip`**；已經在用 `CabbirdLauncher-TW.exe` → 什麼都不用下載，打開啟動器會自動更新。`…-runtime.zip`（給啟動器自動更新用）和「Source code」（原始碼）都**不用下載**。

1. 到 **[Releases](https://github.com/liuyuns2/Cabbird-TW/releases)** 下載最新的正式版 **`Cabbird-TC-upstream-v1.5.0-tw.2.zip`**（本家線完整運行包，已含 48 個插件）。
2. 解壓到任意資料夾（建議全英文路徑）。系統需先裝好 **Visual C++ x64 執行庫**。
3. 解壓後執行**頂層**的 **`CabbirdLauncher-TW.exe`**（在 `Cabbird/` 的上一層，不是 `Cabbird/` 裡面）。
4. 在啟動器裡 **選擇客戶端**（國際／日服／陸服），確認 **啟動器目錄** 與 **遊戲目錄**（要直接含 `AzurPromilia.exe`），關閉遊戲後按 **啟動**。
5. 進遊戲後，選單預設按 **`Insert`** 開／關。本整合預設已走 `zh-TW`（`cabbird.ini [Platform] Language=zh-TW`）。

> 💡 更新運行包前先關遊戲和啟動器。首次執行會自動生成設定檔，發佈包不含個人設定。

> 🔄 **自動更新跟隨本倉庫**（自 `v1.3.1-upstream-tw.2` 起）：啟動器會檢查 **本倉庫** 的最新正式版，不會再抓上游 CabbirdAP 的官方包來覆蓋。怎麼分辨：啟動器檔名與標題列是 **`CabbirdLauncher-TW`**、「目前版本」顯示 **`1.5.0-upstream-tw.2`** 這類帶 `upstream-tw` 的版號、「關於」的 GitHub 指向本倉庫；本家官方版則是 `CabbirdLauncher`、版號 `1.5.0`。從舊版（`CabbirdLauncher.exe`）升上來需要**手動下載一次**，建議解壓到新資料夾，或刪掉舊的 `CabbirdLauncher.exe`，避免兩個啟動器並存。

## ✨ 插件亮點

本家線完整 **48 個插件**（45 個來自上游，另收錄送審中的「效能調整」「簡化輸出循環」，以及社群插件「定點捕捉／擊殺」）皆為繁體中文介面。常用的幾個（版本以本版運行包為準）：

| 插件 | 做什麼 |
| --- | --- |
| **BuffTools（增益工具）** | 依名稱選取遊戲原生增益，切換角色後保留 |
| **DamageReplay（傷害重放）** | 透過遊戲自身執行回放傷害、記錄事件次數 |
| **CombatTools（戰鬥工具）** | 能量、潛行、捕捉冷卻、怪物行為、無限等戰鬥設定 |
| **RarityScan（稀有度掃描）** | 掃描整張地圖的野生奇波並顯示稀有度／分類；本版把「今天」改成從凌晨 4 點（電腦時間）算起 |
| **MapMarkers（地圖標記）** | 列出大地圖標記並可逐一傳送，其他地圖的標記也能跨圖傳送；只列還能拿的寶箱與奇波蛋，可在目前地圖一鍵開寶箱、撿蛋（1.4.1，上游 PR #78、#103，已合併） |
| **RouteCapture（路線捕捉）** | 奇波自動捕捉，可按鄰近／整張地圖／未收錄圖鑑規劃路線；新芽山谷與弗利斯城邦**雙圖輪替**、等待重生時**換圖挖礦**（挖完自動換另一張圖）、傳送失敗自動重試、挖礦日誌與**錯誤日誌**，這些功能預設關閉（上游 PR #106，已合併）；捕捉時自動關掉凌晨 4 點跳出的月卡領獎頁，獎勵照樣到帳（上游 PR #148，已合併） |
| **WorkKibo（抓工作奇波）** | 勾選想要的工種與奇波（標示 T0～T3 分級），自動規劃路線去抓，抓到後列出工種評分；有「一鍵配置」可一次勾好所有工種；可選擇放生未達標的（**無法復原**，預設關閉）。由路線捕捉改作，插件本身預設不啟用（上游 PR #107，已合併） |
| **KiboOriginal（定點捕捉／擊殺）** | 按記錄點捕捉、擊殺或兩者混合，跨圖自動返回；另有每日探索（雙地圖寶箱、奇波蛋、特殊奇波、種子購買）、六大任務自由排序循環、家園管理（磨坊、孵蛋、做菜、商品製作）、巡迴空檔自動挖礦、按職業／評分／天賦抓工作奇波，以及多重條件的放生保護。作者夜雨的社群插件（0.3.2，成品，作者在國服、日服測過，台服由本倉庫實測過），插件本身預設不啟用 |
| **BossKibo（首領巡迴）** | 依序傳送到兩張大地圖的首領點，捕捉勾選的特殊個體首領、擊殺其餘首領，跑完設定的輪數就停。不要和路線捕捉、抓工作奇波一起開（上游 PR #120，作者 Sakuya，已合併；本版另把追擊範圍改從首領點算起） |
| **ExplorationTools（探索工具）** | 自動探索；修正小遊戲和解謎卡住、領不到獎勵（上游 PR #119，已合併）；探索進度可以一次選好幾個類別（上游 PR #140，已合併） |
| **Collectibles（收集物）** | 掃描目前地圖的收集物並依序傳送採集；補齊名稱與分類，可用名稱、距離篩選和排序（2.0.0，上游 PR #139，待審；本版另修正上游複審列出的問題，舊版存的分類選擇與排序欄會自動換算一次） |
| **StoryTools（劇情工具）** | 自動跳過劇情等；自動跳過和連續跳過會等劇情真的開始播放才跳，減少跳完黑屏，原本的「安全跳過防護」拿掉（上游 PR #156，待審）；本版的「任務物件救援」只叫回任務物件，不替玩家送出任務完成 |
| **AutoShop（自動購買）** | 自動購買家園商店與尤尼商店裡勾選的商品，可設定貨幣保留下限；要自己勾商品、按「開始」才會買（上游 PR #133，已合併；本版另加三項保護） |
| **PerformanceTuning（效能調整）** | 陰影與細節、遊戲日誌、記憶體清理、卡頓處理與統計，各自獨立開關，預設全部關閉（上游 PR #126，待審，本版大幅修改過） |
| **FirstPerson（第一人稱視角）** | 用角色眼睛的視角玩，會自動對準眼睛的位置；可調前後、視角大小，也能自己設快捷鍵。插件打開就會直接切成第一人稱，不要和相機工具的視角功能一起開（上游 PR #116，已合併） |
| **PlayerTeleport（玩家傳送）** | 傳送受控玩家、追蹤目標、游標所指地圖座標 |
| **CharacterScale（角色模型縮放）** | 放大／縮小受控角色模型，可相機跟隨 |
| **HomeAutomation（家園自動化）** | 澆水、收穫、補種、牧場、石磨；1.2.0 新增「工坊」頁：自動孵蛋、烹飪、製作商品（上游 PR #84，已合併；工坊設定即時生效、佇列滿時自動停止，上游 PR #94，已合併）；1.3.0 新增重新上線後接著做上次的石磨與工坊任務（上游 PR #115，已合併，本版另修了幾個問題）；可選「領獎時不跳彈窗」（上游 PR #142，已合併）；孵蛋時星結卡不足的蛋直接跳過，不再一直跳彈窗（上游 PR #149，已合併）；手動撤回的蛋，這一輪不會再被自動放回孵化樁（上游 PR #157，待審） |
| **NoSkillCD（技能無冷卻）** | 清除角色、奇波合擊、坐騎技能與衝刺的冷卻；1.0.1 修正長時間使用後失效，並加強執行期安全檢查（上游 PR #79，已合併） |
| **HomeInventory（家園倉庫）** | 把倉庫、家園與奇波匯出成 JSON 並檢視 |
| **HomeKiboPlanner（家園奇波排班）** | 依奇波天性推薦家園派駐，可一鍵套用推薦或清空在崗奇波；套用時會撤下不在推薦名單的在崗奇波；「保留現有放牧奇波」可以不動正在放牧的；本版另加**飽食度管理**（實驗功能，預設關閉）（1.1.1，上游 PR #92、#117，已合併） |
| **KeepOneHp（保留一滴血）** | 用遊戲自帶的血量鎖把怪物壓在最後一點血，BOSS（保留約 5% 血量）、稀有變體、普通奇波可分別開關；被鎖的怪不會死，擊殺任務、掉落與擊殺統計不會推進（上游 PR #76，已合併） |
| **DormOutfit（宿舍外觀外穿）** | 勾選的角色在宿舍以外（大世界、家園）也顯示宿舍形象，只改本機顯示（0.1.5，上游 PR #89，已合併） |
| **SpecialDormOutfit（特殊宿舍服裝）** | 塗山小玉、米砂的專屬宿舍造型，可調衣物慣性和各部位的不透明度，只改本機顯示（1.0.0，上游 PR #144，作者 Lazarites，已合併） |
| **AppearanceTools（外觀工具）** | 本機換裝、角色與奇波皮膚、宿舍背景、試用角色；1.1.0 換裝後不再重置動作和 buff、從宿舍外進入時背景與出生點正確，新增「角色滿臨階」（同時補滿星賜槽位），「角色滿定弦」改為只改畫面（上游 PR #152，作者 DayDreamerDD，待審） |
| **EasyRotation（簡化輸出循環）** | 目前只有一項：法蘭塔的普通攻擊必定接上追擊（1.0.0，上游 PR #155，作者 Compeador，待審） |
| **KiboRelease（放生）** | 依安全規則批次放生倉庫奇波（不可逆，會先確認） |
| **BackgroundMute（背景靜音）** | 遊戲視窗退到背景時靜音 |

> 功能可用性看遊戲版本與當前場景；選單會顯示目前可用狀態與原因。部分插件為破壞性操作（捕捉、放生等），彼此可能互斥，選單會提示。**遊戲更新後請用配套版本。**

## 🀄 繁體中文整合做了什麼

上游 `main` 自 **`b37d0a9`** 起已**原生內建繁體中文**（`Locale::ZhTw`、遊戲內可選「繁體中文」、完整字形 `GetGlyphRangesChineseFull()`、host 與各插件 `zh-TW.json`，`NOTICE` 致謝採用我方 TC contribution package）。我方早期貢獻的 i18n／字形框架，以及後續大部分的繁中 overlay 都已併回上游，所以本家線的整合工作已大幅下降，目前只剩：

- **上游已採納的部分**（隨 **#47 / #48 / #49 / #71 / #72 / #91 / #93 / #94 / #103～#107 / #113 / #127 / #142 / #151 合併**進 CabbirdAP 本家）：外掛→插件、`card.1000009` 卡名補成「無瑕的星結卡」、TrialKibo 等殘簡清理、補 `KiboRelease` 的 `zh-TW` locale、option-2 啟動器語言連動（上游版本寫入啟動器旁的 `Cabbird/cabbird.ini`）；台灣用語（重新整理→刷新、臺→台）與 RouteCapture 殘簡（#72）；路線捕捉的無瑕的星結卡卡面（#91）；家園自動化 `assets/names.json` 的 57 處台服名稱（#94，作者採用我們在 #84 整理的對照表）；探索工具的台服相容修正、多關鍵字與撿書修正（#71）；路線捕捉的挖礦修正（#93）；地圖標記的跨圖傳送、單顆寶箱、換圖座標修正（#103）；台灣用語（#104）；奇波放生的「每個物種至少保留一隻」修正（#105）；路線捕捉的雙圖輪替、換圖挖礦、錯誤日誌（#106）；新插件抓工作奇波（#107）；家園奇波排班的中文路徑修正（#113）；OptiScaler 補幀相容（#127）；家園自動化「領獎時不跳彈窗」（#142）；Cabbird 選單開在獨立視窗時（日服客戶端一律如此）也能顯示插件圖片，例如路線捕捉的星結卡卡圖（#151）。
- **上游已合併、本版直接沿用上游的插件**：家園自動化 1.2.0 工坊（[#84](https://github.com/CabbirdAP/Cabbird/pull/84)、[#94](https://github.com/CabbirdAP/Cabbird/pull/94)）、宿舍外觀外穿 0.1.5（[#89](https://github.com/CabbirdAP/Cabbird/pull/89)）、探索工具（[#71](https://github.com/CabbirdAP/Cabbird/pull/71)）、保留一滴血 1.0.0（[#76](https://github.com/CabbirdAP/Cabbird/pull/76)）、技能無冷卻 1.0.1（[#79](https://github.com/CabbirdAP/Cabbird/pull/79)）；上游 v1.5.0 合併、本倉庫先前以 patch 先收的：家園自動化重新上線後繼續（[#115](https://github.com/CabbirdAP/Cabbird/pull/115)）、探索工具 1.1.0（[#119](https://github.com/CabbirdAP/Cabbird/pull/119)）、首領巡迴（[#120](https://github.com/CabbirdAP/Cabbird/pull/120)）、降低輸入輪詢與介面刷新負擔（[#128](https://github.com/CabbirdAP/Cabbird/pull/128)）、稀有度掃描減負（[#130](https://github.com/CabbirdAP/Cabbird/pull/130)）、自動購買（[#133](https://github.com/CabbirdAP/Cabbird/pull/133)）、探索進度多類別（[#140](https://github.com/CabbirdAP/Cabbird/pull/140)）、劇情工具安全跳過防護（[#141](https://github.com/CabbirdAP/Cabbird/pull/141)）、捕捉時關掉月卡領獎頁（[#148](https://github.com/CabbirdAP/Cabbird/pull/148)）。這些改用上游合併後的正式版，本倉庫當初替它們做的審查修正，上游已自行修好的就不再帶。上游 v1.5.0 之後才合併、本版改用合併版的：家園自動化孵蛋缺卡跳過（[#149](https://github.com/CabbirdAP/Cabbird/pull/149)）、特殊宿舍服裝（[#144](https://github.com/CabbirdAP/Cabbird/pull/144)）。
- **本倉庫保留的 patch（31 個，依序套在乾淨上游 release `v1.5.0`（`0592cbb`））**：
  - `patches/Cabbird-upstream-v1.5.0-launcher-tw-update.patch`：啟動器改為本倉庫版——自動更新查詢 `liuyuns2/Cabbird-TW`、更新包名 `Cabbird-TW-<版本>-runtime.zip`、執行檔改名 `CabbirdLauncher-TW.exe`、標題列／檔案資訊／「關於」連結標示 TW、不預設上游網盤連結。只屬於本整合版，不送上游。
  - `patches/Cabbird-upstream-v1.5.0-RarityScan-reset-0400.patch`：稀有度掃描，「今天」從半夜 12 點改成凌晨 4 點（電腦時間）開始算，跟遊戲換日一致。
  - `patches/Cabbird-upstream-v1.5.0-WorkKibo-zh-TW.patch`：抓工作奇波的幾句繁中說明，只改文字。
  - `patches/Cabbird-upstream-v1.5.0-HomeAutomation-PR115-fixes.patch`：家園自動化「重新上線後繼續」的補修（上游 #115 正式版之外）——登入後要等讀得到遊戲資料才接續、舊存檔沒記模式時不亂接、手動目標都下完單仍會接著領取、「今日漲價」同一天不重複製作（換日以 24 小時為限）、等待家園載入時不洗版。
  - `patches/Cabbird-upstream-v1.5.0-HomeKiboPlanner-feeding.patch`：家園奇波排班的飽食度管理（實驗功能，預設關閉）。
  - `patches/Cabbird-upstream-v1.5.0-zh-TW-wording.patch`：首領巡迴等插件的台灣用語，只改文字。
  - `patches/Cabbird-upstream-v1.5.0-BossKibo-PR120-fixes.patch`：首領巡迴說明裡的地圖名稱改用遊戲名稱（新芽山谷、弗利斯城邦），跑完設定輪數後保留「已完成」的狀態。
  - `patches/Cabbird-upstream-v1.5.0-HomeKiboPlanner-autoscan.patch`：家園奇波排班等角色進入遊戲世界後才自動掃描，不再一開遊戲就報錯。
  - `patches/Cabbird-upstream-v1.5.0-HomeAutomation-account.patch`：家園自動化的「重新上線後繼續」只接續同一個帳號的任務，換帳號不會拿新帳號的素材接著做。
  - `patches/Cabbird-upstream-v1.5.0-BossKibo-range.patch`：首領巡迴的追擊範圍改從首領點算起，不再越追越遠；卡片範圍內的特殊個體照樣捕捉。
  - `patches/Cabbird-upstream-v1.5.0-CardPictures-retry.patch`：路線捕捉、抓工作奇波、首領巡迴的星結卡圖片讀取失敗時自動重試，並寫進錯誤日誌。
  - `patches/Cabbird-upstream-v1.5.0-RouteCapture-skip-log.patch`：路線捕捉的日誌寫明為什麼跳過附近的奇波（已處理過、編號對不上、不算敵人等）。
  - `patches/Cabbird-upstream-v1.5.0-Collectibles-PR139.patch`：收集物補齊名稱與分類，加上篩選和排序。採用上游 [#139](https://github.com/CabbirdAP/Cabbird/pull/139)（作者 qi525，待審）。
  - `patches/Cabbird-upstream-v1.5.0-PerformanceTuning-PR126.patch`：新插件效能調整。採用上游 [#126](https://github.com/CabbirdAP/Cabbird/pull/126)（作者 laoyb114514，待審；不含它的說明文件）。
  - `patches/Cabbird-upstream-v1.5.0-KiboNames-zh-TW.patch`：路線捕捉、抓工作奇波、首領巡迴、試用奇波的奇波名字改成台服繁中，原本這些名單只有簡中名字。
  - `patches/Cabbird-upstream-v1.5.0-upstream-PRs-fixes.patch`：修正 #126、#139 審查發現的問題並補上效能調整的繁中介面；主程式取不到插件的輸入需求時改為全部輪詢。
  - `patches/Cabbird-upstream-v1.5.0-HomeAutomation-PR149.patch`：家園自動化孵蛋時，星結卡不足的蛋改為跳過，不再每顆跳一次「物品不足」彈窗。採用上游 [#149](https://github.com/CabbirdAP/Cabbird/pull/149)（作者 ken1882，當時待審）。
  - `patches/Cabbird-upstream-v1.5.0-Collectibles-PR139-categories.patch`：收集物採用 #139 新增的分類——紅果、桃荔子、汁石歸到「漿果(果樹)」，月麻、雲棉歸到「建材(紡織)」（原「建材(其他)」，編號不變）。新分類用新的編號，已存的勾選不會錯位；原本勾了「漿果」的會自動一併勾上「漿果(果樹)」。
  - `patches/Cabbird-upstream-v1.5.0-AutoShop-guards.patch`：自動購買（上游 #133 正式版）加上本倉庫的三項保護：角色離開遊戲世界或切換角色時這一輪立即結束、插件啟動後先等一次回應時間才買、遊戲更新出錯時先等 5 秒再讀餘額。
  - `patches/Cabbird-upstream-v1.5.0-StoryTools-rescue.patch`：劇情工具（上游 #141 正式版）的「任務物件救援」只叫回任務物件，不再替玩家送出任務完成的請求，避免主線卡住；已完成的機關不會被叫回；用「連續跳過」快捷鍵時安全跳過防護照樣有效。
  - `patches/Cabbird-upstream-v1.5.0-InputQueue-lock.patch`：主程式的滑鼠鍵盤輸入加鎖，避免開關選單時視窗執行緒和繪圖執行緒同時改同一塊資料而閃退（配合上游 v1.5.0 新的輸入輪詢）。
  - `patches/Cabbird-upstream-v1.5.0-zh-TW-wording-2.patch`：探索工具小遊戲視窗訊息、家園自動化領獎彈窗訊息的台灣用語（視窗、回呼、錯誤日誌），只改文字。
  - `patches/Cabbird-upstream-v1.5.0-HomeAutomation-PR149-merged.patch`：孵蛋缺卡跳過改用上游 [#149](https://github.com/CabbirdAP/Cabbird/pull/149) 合併後的正式版（作者 ken1882，已合併）；保留本倉庫「重新上線後繼續」的寫法。
  - `patches/Cabbird-upstream-v1.5.0-SpecialDormOutfit-PR144.patch`：新插件特殊宿舍服裝。採用上游 [#144](https://github.com/CabbirdAP/Cabbird/pull/144)（作者 Lazarites，已合併）。
  - `patches/Cabbird-upstream-v1.5.0-SpecialDormOutfit-zh-TW-wording.patch`：特殊宿舍服裝的台灣用語（全域設定、套用、本機膚色、宿舍造型、模型、聯絡），只改文字。
  - `patches/Cabbird-upstream-v1.5.0-EasyRotation-PR155.patch`：新插件簡化輸出循環（法蘭塔普通攻擊必定追擊）。採用上游 [#155](https://github.com/CabbirdAP/Cabbird/pull/155)（作者 Compeador，待審）。
  - `patches/Cabbird-upstream-v1.5.0-AppearanceTools-PR152.patch`：外觀工具 1.1.0。採用上游 [#152](https://github.com/CabbirdAP/Cabbird/pull/152)（作者 DayDreamerDD，待審）：換裝不再重置動作與 buff、從宿舍外進入時背景與出生點正確、新增角色滿臨階並補滿星賜槽位、角色滿定弦改為只改畫面。取代前幾版收錄的作者臨時版成品。
  - `patches/Cabbird-upstream-v1.5.0-HomeAutomation-PR157.patch`：玩家手動撤回的蛋，這一輪不會再被自動放回孵化樁。採用上游 [#157](https://github.com/CabbirdAP/Cabbird/pull/157)（作者 doughnutbean，待審），配合本倉庫的續跑寫法合併。
  - `patches/Cabbird-upstream-v1.5.0-StoryTools-PR156.patch`：劇情工具拿掉「安全跳過防護」，自動跳過改成等劇情準備好才跳。採用上游 [#156](https://github.com/CabbirdAP/Cabbird/pull/156)（作者 mowuwuwu，待審）；保留本倉庫的任務物件救援修正。
  - `patches/Cabbird-upstream-v1.5.0-EasyRotation-zh-TW-wording.patch`：簡化輸出循環的台灣用語（錯誤日誌），只改文字。
  - `patches/Cabbird-upstream-v1.5.0-Collectibles-PR139-update.patch`：收集物改用 [#139](https://github.com/CabbirdAP/Cabbird/pull/139) 作者的新版（2.0.0），並修正上游複審列出的問題：排序欄每次載入都會位移、沒建好路線就開始時被當成接續、採集中距離欄沒用鎖定的起點等。物品名稱表改放在 `plugins/shared/assets/names.json`，與家園自動化共用；本倉庫舊版存的分類選擇與排序欄會換算一次，對不到的分類直接清掉、不猜。
- **打包與台服預設**：`cabbird.ini [Platform] Language=zh-TW`；整合上游的 45 個插件、送審中的「效能調整」「簡化輸出循環」與社群插件「定點捕捉／擊殺」，共 48 個（上游已封存的 `PlayerCoords`（含 `ARCHIVED.md`）本版不收）。除了定點捕捉／擊殺，其餘 47 個都從源碼建置；定點捕捉／擊殺（KiboOriginal 0.3.2，作者夜雨）是作者在社群釋出的成品，作者沒有公開 C++ 源碼、也沒有送上游，本倉庫只做繁中化：新增 `zh-TW.json`、捕捉腳本 `capture.lua` 轉成繁體（它用遊戲顯示的「閃光」「異色」「星彩」判斷特殊個體，台服要繁體才比對得到）、`plugin.dll` 內寫死的中文同長度改成繁體，內建奇波名稱表換成台服官方名稱，介面文字另改成台灣用語（帳號、偵測、逾時、重設、關鍵字、辨識等），程式碼區段不動；新版附帶的地圖資料、卡圖與設定檔沒有中文，原樣收錄。外觀工具改從上游 #152 的源碼建置，不再用作者的臨時版成品。家園奇波排班沿用舊版的資料夾名 `plugins/cabbird.home-kibo-planner/`，讓自動更新直接覆蓋舊版。清除執行期暫存與個人設定後出貨。

> 本家線的插件主要來自上游 `main`。已向上游送 PR、源碼公開的插件，從該 PR 的源碼自行建置（目前是效能調整 #126、收集物 #139、外觀工具 #152、簡化輸出循環 #155、劇情工具 #156、家園自動化撤回的蛋 #157）；上游合併或修改後以上游版本為準。**也會收錄社群釋出的成品插件**（目前是定點捕捉／擊殺），這些沒有對應源碼，會在本頁與更新說明標明。社群插件的源碼貢獻（供上游採納）另放在 `community-plugins/`。

## 🌿 本家線（CabbirdAP upstream，`v1.5.0-upstream-tw`）

本倉庫的**正式版（Latest）**即這條 **本家線**：直接以 **CabbirdAP/Cabbird 上游**（本版為 release `v1.5.0`，`0592cbb`）為基底的繁體（台服）整合。版號跟著上游：`tw.11`～`tw.21` 為 `1.4.0-upstream-tw.N`，`1.5.0-upstream-tw.1` 起為 `1.5.0-upstream-tw.N`，N 從 1 重新算。

- 源碼樹：`cabbird-1.5.0-upstream-tw-src/`（上游 `v1.5.0` ＋ 上方 31 個 patch）。
- 免編譯 prebuilt：`prebuilt-1.5.0-upstream/`（`Cabbird.Core.dll`、`CabbirdLauncher-TW.exe`）。
- patch：`patches/Cabbird-upstream-v1.5.0-*.patch`，共 31 個，套用順序見上方〈繁體中文整合做了什麼〉。
- 依 **AGPL-3.0-only** 公開完整源碼。

## 🧩 搭配 Kibo 一起用（雙注入）

Cabbird 可和 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時掛載（Cabbird 選單預設 `Insert`、Kibo 預設 `PageUp`，預設不衝突）。從 Kibo 啟動器勾「同時載入 Cabbird」並選 Cabbird 運行包目錄，即可一次雙注入。

## ⚠️ 使用前須知

- 這是**第三方遊戲工具**，請自行評估風險、自負使用責任；本專案與遊戲官方、上游團隊無隸屬關係。
- 部分插件（放生等）操作**不可逆**，執行前選單會確認。
- 遊戲每次更新都可能讓功能暫時失效，請等配套版本再用。
- **保留一滴血（KeepOneHp）**：被鎖血的怪不會死，擊殺任務、掉落與擊殺統計都不會推進；要打死請先關掉鎖血。
- **地圖標記 1.4.1（MapMarkers）**：一鍵開寶箱／撿蛋請自行評估風險。
- **路線捕捉、抓工作奇波、首領巡迴、定點捕捉／擊殺**：不要同時開，也不要和其他捕捉、擊殺插件一起開。抓工作奇波的「放生未達標的」**無法復原**，預設關閉。開了「等待重生時挖礦」，一張圖挖完會自動換到另一張圖。
- **效能調整（PerformanceTuning）**：「限制卡頓後的追趕」會影響遊戲時間，連線遊戲建議不要開。
- **外觀工具（AppearanceTools）**：「角色滿級」會改本機的角色屬性，作者標明不保證安全，請自行斟酌。
- **家園奇波排班（HomeKiboPlanner）**：執行推薦派駐時，不在推薦名單的在崗奇波會被撤下，家園名額沒滿也一樣；不想動到的話請先不要執行。

## 🛠️ 從源碼建置

**本家線（正式版）**

- 繁中化後的完整源碼在 `cabbird-1.5.0-upstream-tw-src/`（上游 `v1.5.0` ＋ 本倉庫的 patch），用 CMake preset `windows-vs2026`（VS 2026 BuildTools 內建 CMake）建置、組態 `RelWithDebInfo`，版號帶 `-DCABBIRD_RELEASE_VERSION=1.5.0-upstream-tw.2`（要與 release tag 去掉 `v` 後一致，啟動器才會判斷版本）。相對上游 `v1.5.0` 的差異只有 31 個 patch（`patches/Cabbird-upstream-v1.5.0-*.patch`），依〈繁體中文整合做了什麼〉列出的順序以 `git apply --binary -p1` 套到乾淨的 `v1.5.0`；套完的結果與 `cabbird-1.5.0-upstream-tw-src/` 完全相同。
- 免編譯：`prebuilt-1.5.0-upstream/Cabbird.Core.dll`、`prebuilt-1.5.0-upstream/CabbirdLauncher-TW.exe`（**自上述源碼以 `RelWithDebInfo` 重新編譯**，含完整字形 glyph、無內嵌建置路徑；非上游 binary）。`Cabbird.Core.dll` 放進安裝目錄的 `Cabbird/`、`CabbirdLauncher-TW.exe` 放在 `Cabbird/` 的上一層。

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
- **后续繁中 overlay 与修正已并回上游**（随 **#47 / #48 / #49 / #71 / #72 / #91 / #93 / #94 / #103～#107 / #113 / #127 / #142 / #151** 合并）：外掛→插件、`card.1000009`「无瑕的星结卡」（`zh-CN`／`zh-TW`，此卡名各语言原为占位）、`TrialKibo` 等残留简体清理、补 `KiboRelease` 的 `zh-TW`、启动器切语言时连动写入 `cabbird.ini`（option-2）、台湾用语（重新整理→刷新、臺→台）与 RouteCapture 残留简体（#72）、路线捕捉「无瑕的星结卡」卡面（#91）、家园自动化 `assets/names.json` 的 57 处台服名称（#94）、探索工具台服兼容修正（#71）、路线捕捉挖矿修正（#93）、地图标记修正（#103）、台湾用语（#104）、奇波放生修正（#105）、路线捕捉加强（#106）、新插件 WorkKibo（#107）、家园奇波排班中文路径修正（#113）、OptiScaler 补帧兼容（#127）、家园自动化「领奖时不弹窗」（#142）、独立窗口模式绘制插件图片（#151）。
- **本版保留三十一个 patch**（依序套用到干净的上游 release `v1.5.0`（`0592cbb`），文件名 `patches/Cabbird-upstream-v1.5.0-*.patch`）：launcher-tw-update（启动器改为本仓库版：自动更新查询 `liuyuns2/Cabbird-TW`、执行档改名 `CabbirdLauncher-TW.exe`；仅属本整合版，不送上游）；RarityScan-reset-0400（稀有度扫描的「今天」从凌晨 4 点算起）；WorkKibo-zh-TW、zh-TW-wording、zh-TW-wording-2（只改繁中文字）；HomeAutomation-PR115-fixes（#115 正式版之外的续跑补修）；HomeKiboPlanner-feeding（饱食度管理，实验功能）；BossKibo-PR120-fixes（地图名称、跑完后保留完成状态）；HomeKiboPlanner-autoscan（进入游戏世界后才自动扫描）；HomeAutomation-account（续跑只接续同一个账号的任务）；BossKibo-range（首领巡回的追击范围从首领点算起）；CardPictures-retry（星结卡图片读取失败时自动重试）；RouteCapture-skip-log（日志写明跳过附近奇波的原因）；Collectibles-PR139、Collectibles-PR139-categories、PerformanceTuning-PR126、HomeAutomation-PR149（采用上游 [#139](https://github.com/CabbirdAP/Cabbird/pull/139)、[#126](https://github.com/CabbirdAP/Cabbird/pull/126)、[#149](https://github.com/CabbirdAP/Cabbird/pull/149)；#149 已于 v1.5.0 之后合并）；KiboNames-zh-TW（奇波的繁体名字）；upstream-PRs-fixes（#126、#139 审查意见的修正，以及取不到输入需求时改为全部轮询）；AutoShop-guards、StoryTools-rescue（在 #133、#141 合并版之上保留本仓库的保护：角色离开世界即结束本轮等三项；「任务物件救援」只找回物件，不发送任务完成请求）；InputQueue-lock（主程序的键鼠输入加锁，避免开关菜单时闪退）；HomeAutomation-PR149-merged、SpecialDormOutfit-PR144（改用上游合并后的 [#149](https://github.com/CabbirdAP/Cabbird/pull/149)、[#144](https://github.com/CabbirdAP/Cabbird/pull/144)）；SpecialDormOutfit-zh-TW-wording、EasyRotation-zh-TW-wording（只改繁中文字）；EasyRotation-PR155、AppearanceTools-PR152、HomeAutomation-PR157、StoryTools-PR156、Collectibles-PR139-update（采用上游 [#155](https://github.com/CabbirdAP/Cabbird/pull/155)、[#152](https://github.com/CabbirdAP/Cabbird/pull/152)、[#157](https://github.com/CabbirdAP/Cabbird/pull/157)、[#156](https://github.com/CabbirdAP/Cabbird/pull/156) 及 #139 新版，均待审；#139 另修正复审意见，#157、#156 与本仓库的续跑、任务物件救援修正一并保留）。上游 v1.5.0 已合并的 #115、#119、#120、#127、#128、#130、#133、#140、#141、#142、#148、#151 改用合并后的正式版，本仓库当初的审查修正上游已自行修好的不再携带。外观工具改从 #152 的源码构建，不再使用临时版成品。另含社群插件 KiboOriginal（定点捕捉／击杀 0.3.2，作者夜雨）的成品，作者未公开 C++ 源码，本仓库只做繁中化（新增 zh-TW、`capture.lua` 转繁体、`plugin.dll` 内中文同长度改繁体），不在 patch 里。
- **打包阶段产物（不在源码树）**：`cabbird.ini [Platform] Language=zh-TW`、整合打包、上游已封存的 `PlayerCoords` 不随包出货。
- 依 **AGPL-3.0-only** 公开完整源码（本家线 `cabbird-1.5.0-upstream-tw-src/`；替代线 `cabbird-1.5.4-tw-src/`）。社群插件的繁中贡献见 `community-plugins/`（仅文本／源码，不含 binary）。家园奇波排班已由上游合并（PR #92），`test-builds-tw/` 目前不收录插件。
