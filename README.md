# Cabbird-TW — 繁體中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
![servers](https://img.shields.io/badge/%E4%BC%BA%E6%9C%8D-%E5%9C%8B%E9%9A%9B%2F%E6%97%A5%2F%E9%99%B8%20%E9%80%9A%E7%94%A8-brightgreen)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

**Cabbird 是《藍色星原：旅謠》的遊戲內插件平台**，用一個啟動器掛載多個插件，把各種輔助功能收在同一個中文選單裡。這裡是由 **liuyuns2** 維護的 **繁體中文（台灣用語）整合版**。**正式版（Latest）為本家線**，直接跟進上游 **CabbirdAP**（本版以上游 release **`v1.8.0`**（`9b4eb82`）為基底，再加本倉庫的修改），內含 **65 個插件**（61 個來自上游，另收錄送審中的「效能調整」、上游 v1.6.0 起停用的「外觀工具」「宿舍外觀外穿」（本版照樣保留），以及社群插件「定點捕捉／擊殺」）；另保留一條以上游 **v1.5.4**（CarolBcsi fork）為基底的**替代／舊線**，功能相近、可繼續使用。

> **本倉庫正式版（Latest）＝ 本家線 `v1.8.0-upstream-tw.1`**（上游 CabbirdAP release `v1.8.0`（`9b4eb82`），再加本倉庫的 27 個 patch；版號跟著上游：`tw.11`～`tw.21` 是 1.4.0，`1.5.0-upstream-tw.1`、`tw.2` 是 1.5.0，`1.5.1-upstream-tw.1` 是 1.5.1，`1.6.0-upstream-tw.1` 是 1.6.0，`1.6.1-upstream-tw.1` 是 1.6.1，`1.7.0-upstream-tw.1` 是 1.7.0，本版起改為 1.8.0，`tw` 序號從 1 重新算）。前一版 `v1.7.0-upstream-tw.1`、`v1.6.1-upstream-tw.1`、`v1.6.0-upstream-tw.1`、`v1.5.1-upstream-tw.1`、`v1.5.0-upstream-tw.2`、`v1.5.0-upstream-tw.1`、`v1.4.0-upstream-tw.21`、`v1.4.0-upstream-tw.20`、`v1.4.0-upstream-tw.19`、`v1.4.0-upstream-tw.18`、`v1.4.0-upstream-tw.17`、`v1.4.0-upstream-tw.16`、`v1.4.0-upstream-tw.15`、`v1.4.0-upstream-tw.14`、`v1.4.0-upstream-tw.13`、`v1.4.0-upstream-tw.12`、`v1.4.0-upstream-tw.11`、`v1.3.1-upstream-tw.10`、`v1.3.1-upstream-tw.9`、`v1.3.1-upstream-tw.8`、`v1.3.1-upstream-tw.7`、`v1.3.1-upstream-tw.6`、`v1.3.1-upstream-tw.5`、`v1.3.1-upstream-tw.4`、`v1.3.1-upstream-tw.3`、`v1.3.1-upstream-tw.2`、`v1.3.1-upstream-tw`、`v1.2.1-upstream-tw.3` 保留為舊版。`v1.5.4-tw`（CarolBcsi fork 線）保留為**替代／舊線**。兩條是**不同 fork、版號不可互比**（本家線基底是 CabbirdAP 的 1.x，不是這條的 1.5.x）。

> 🀄 **介面全繁體**，台灣用語校正過，字型用完整字形（繁體字不缺字）。
> 🌏 **三服通用**：國際服（台港澳）／日服／陸服都能用，啟動器裡選對應客戶端即可；介面語言不受伺服器影響。
> 🧩 可和姊妹作 **[Kibo-TW](https://github.com/liuyuns2/Kibo-TW)** 同時使用（雙注入）。
> ✅ **上游 `main` 已原生內建繁體中文**（採納了我們早期貢獻的 i18n／字形框架），我方的繁中 overlay 大部分也已併回上游（#47／#48／#49），台灣用語 overlay（#72）、星結卡卡面（#91）、家園自動化的台服名稱（#94）、探索工具台服修正（#71）、路線捕捉挖礦修正（#93）、地圖標記（#103）、台灣用語（#104）、奇波放生（#105）、路線捕捉加強（#106）、新插件「抓工作奇波」（#107）、家園奇波排班中文路徑修正（#113）、OptiScaler 補幀相容（#127）、家園自動化「領獎時不跳彈窗」（#142）與日服獨立視窗的插件圖片（#151）也已合併。本整合版只剩啟動器改版、家園奇波排班的飽食度管理與自動掃描、奇波的繁中名字、主程式輸入加鎖、對上游插件的補修、保留上游 v1.6.0 停用的外觀工具與宿舍外觀外穿（特殊宿舍服裝不限擁有），以及先收進來、還在待審的上游 PR（#126），見下方〈繁體中文整合做了什麼〉。

---

## 📥 下載與安裝

> ⬇️ **下載哪個？** 第一次安裝或手動更新 → 下載 **`Cabbird-TC-upstream-v1.8.0-tw.1.zip`**；已經在用 `CabbirdLauncher-TW.exe` → 什麼都不用下載，打開啟動器會自動更新。`…-runtime.zip`（給啟動器自動更新用）和「Source code」（原始碼）都**不用下載**。

1. 到 **[Releases](https://github.com/liuyuns2/Cabbird-TW/releases)** 下載最新的正式版 **`Cabbird-TC-upstream-v1.8.0-tw.1.zip`**（本家線完整運行包，已含 65 個插件）。
2. 解壓到任意資料夾（建議全英文路徑）。系統需先裝好 **Visual C++ x64 執行庫**。
3. 解壓後執行**頂層**的 **`CabbirdLauncher-TW.exe`**（在 `Cabbird/` 的上一層，不是 `Cabbird/` 裡面）。
4. 在啟動器裡 **選擇客戶端**（國際／日服／陸服），確認 **啟動器目錄** 與 **遊戲目錄**（要直接含 `AzurPromilia.exe`），關閉遊戲後按 **啟動**。
5. 進遊戲後，選單預設按 **`Insert`** 開／關。本整合預設已走 `zh-TW`（`cabbird.ini [Platform] Language=zh-TW`）。

> 💡 更新運行包前先關遊戲和啟動器。首次執行會自動生成設定檔，發佈包不含個人設定。

> 🔄 **自動更新跟隨本倉庫**（自 `v1.3.1-upstream-tw.2` 起）：啟動器會檢查 **本倉庫** 的最新正式版，不會再抓上游 CabbirdAP 的官方包來覆蓋。怎麼分辨：啟動器檔名與標題列是 **`CabbirdLauncher-TW`**、「目前版本」顯示 **`1.8.0-upstream-tw.1`** 這類帶 `upstream-tw` 的版號、「關於」的 GitHub 指向本倉庫；本家官方版則是 `CabbirdLauncher`、版號 `1.8.0`。從舊版（`CabbirdLauncher.exe`）升上來需要**手動下載一次**，建議解壓到新資料夾，或刪掉舊的 `CabbirdLauncher.exe`，避免兩個啟動器並存。

## ✨ 插件亮點

本家線完整 **65 個插件**（61 個來自上游，另收錄送審中的「效能調整」、上游 v1.6.0 起停用的「外觀工具」「宿舍外觀外穿」（本版照樣保留），以及社群插件「定點捕捉／擊殺」）皆為繁體中文介面。常用的幾個（版本以本版運行包為準）：

| 插件 | 做什麼 |
| --- | --- |
| **BuffTools（增益工具）** | 依名稱選取遊戲原生增益，切換角色後保留 |
| **DamageReplay（傷害重放）** | 透過遊戲自身執行回放傷害、記錄事件次數；上游 v1.6.0 起只對自己有效，拿掉隊友倍攻 |
| **CombatTools（戰鬥工具）** | 能量、潛行、捕捉冷卻、怪物行為、無限等戰鬥設定；上游 v1.6.0 拿掉「殺戮光環」 |
| **RarityScan（稀有度掃描）** | 掃描整張地圖的野生奇波並顯示稀有度／分類；「今天」從伺服器時間凌晨 4 點算起，跨日自動清掉前一天的結果（上游 PR #167，已合併） |
| **MapMarkers（地圖標記）** | 列出大地圖標記並可逐一傳送，其他地圖的標記也能跨圖傳送；只列還能拿的寶箱與奇波蛋，可在目前地圖一鍵開寶箱、撿蛋（1.4.1，上游 PR #78、#103，已合併） |
| **RouteCapture（路線捕捉）** | 奇波自動捕捉，可按鄰近／整張地圖／未收錄圖鑑規劃路線；新芽山谷與弗利斯城邦**雙圖輪替**、等待重生時**換圖挖礦**（挖完自動換另一張圖）、傳送失敗自動重試、挖礦日誌與**錯誤日誌**，這些功能預設關閉（上游 PR #106，已合併）；捕捉時自動關掉凌晨 4 點跳出的月卡領獎頁，獎勵照樣到帳（上游 PR #148，已合併）；v1.8.0 起放生可設資質保底（S／SS／SSS 以上留下，上游 PR #361，已合併） |
| **WorkKibo（抓工作奇波）** | 勾選想要的工種與奇波（標示 T0～T3 分級），自動規劃路線去抓，抓到後列出工種評分；有「一鍵配置」可一次勾好所有工種；可選擇放生未達標的（**無法復原**，預設關閉），v1.8.0 起可設資質保底、另外保留特殊個體或稀有種。由路線捕捉改作，插件本身預設不啟用（上游 PR #107、#362，已合併） |
| **KiboOriginal（定點捕捉／擊殺）** | 按記錄點捕捉、擊殺或兩者混合，跨圖自動返回；另有每日探索（雙地圖寶箱、奇波蛋、特殊奇波、種子購買）、六大任務自由排序循環、家園管理（磨坊、孵蛋、做菜、商品製作）、巡迴空檔自動挖礦、按職業／評分／天賦抓工作奇波，以及多重條件的放生保護。作者夜雨的社群插件（0.3.2，成品，作者在國服、日服測過，台服由本倉庫實測過），插件本身預設不啟用 |
| **BossKibo（首領巡迴）** | 依序傳送到兩張大地圖的首領點，捕捉勾選的特殊個體首領、擊殺其餘首領，跑完設定的輪數就停。不要和路線捕捉、抓工作奇波一起開（上游 PR #120，作者 Sakuya，已合併；本版另把追擊範圍改從首領點算起） |
| **ExplorationTools（探索工具）** | 自動探索；修正小遊戲和解謎卡住、領不到獎勵（上游 PR #119，已合併）；探索進度可以一次選好幾個類別（上游 PR #140，已合併） |
| **Collectibles（收集物）** | 掃描目前地圖的收集物並依序傳送採集；補齊名稱與分類，可用名稱、距離篩選和排序（上游 PR #139，作者 qi525，已合併；改用上游合併版後，以前存的勾選設定可能要重新勾一次） |
| **StoryTools（劇情工具）** | 自動跳過劇情等；自動跳過和連續跳過會等劇情真的開始播放才跳，減少跳完黑屏，原本的「安全跳過防護」拿掉（上游 PR #156，已合併）；可一次接取所有能接的支線（上游 PR #212，已合併）；本版的「任務物件救援」只叫回任務物件，不替玩家送出任務完成 |
| **AutoShop（自動購買）** | 自動購買家園商店與尤尼商店裡勾選的商品，可設定貨幣保留下限；要自己勾商品、按「開始」才會買，也可以開「上線後自動購買」；1.2.1 新增閃亮奇珍自動購買（上游 PR #133、#182、#306，已合併；本版另加三項保護） |
| **PerformanceTuning（效能調整）** | 陰影與細節、遊戲日誌、記憶體清理、卡頓處理與統計，各自獨立開關，預設全部關閉（上游 PR #126，待審，本版大幅修改過） |
| **FirstPerson（第一人稱視角）** | 用角色眼睛的視角玩，會自動對準眼睛的位置；可調前後、視角大小，也能自己設快捷鍵。插件打開就會直接切成第一人稱，不要和相機工具的視角功能一起開（上游 PR #116，已合併） |
| **PlayerTeleport（玩家傳送）** | 傳送受控玩家、追蹤目標、游標所指地圖座標；v1.8.0 起可在大地圖按 Ctrl + 左鍵直接傳送（上游 PR #359，已合併） |
| **CharacterScale（角色模型縮放）** | 放大／縮小受控角色模型，可相機跟隨 |
| **HomeAutomation（家園自動化）** | 澆水、收穫、補種、牧場、石磨；1.2.0 新增「工坊」頁：自動孵蛋、烹飪、製作商品（上游 PR #84，已合併；工坊設定即時生效、佇列滿時自動停止，上游 PR #94，已合併）；1.3.0 新增重新上線後接著做上次的石磨與工坊任務（上游 PR #115，已合併，本版另修了幾個問題）；可選「領獎時不跳彈窗」（上游 PR #142，已合併）；孵蛋時星結卡不足的蛋直接跳過，不再一直跳彈窗（上游 PR #149，已合併）；手動撤回的蛋，這一輪不會再被自動放回孵化樁（上游 PR #157，已合併）；1.4.0 改成依任務排程、錯開批量收穫、不跳家園經驗數字，可關閉自動收穫語音（上游 PR #245、#237，已合併）；1.4.2 新增奇波照顧、自動出售、星級烹飪目標與商品分頁，修正可孵化機率顯示（上游 PR #305，已合併）；1.4.4 固定補種改填數量、可補進耕作小屋的種子倉庫，清單預設收合（上游 PR #339、#351，已合併） |
| **NoSkillCD（技能無冷卻）** | 清除角色、奇波合擊、坐騎技能與衝刺的冷卻；1.0.1 修正長時間使用後失效，並加強執行期安全檢查（上游 PR #79，已合併） |
| **HomeInventory（家園倉庫）** | 把倉庫、家園與奇波匯出成 JSON 並檢視 |
| **HomeKiboPlanner（家園奇波排班）** | 依奇波天性推薦家園派駐，可一鍵套用推薦或清空在崗奇波；套用時會撤下不在推薦名單的在崗奇波；「保留現有放牧奇波」可以不動正在放牧的；本版另加**飽食度管理**（實驗功能，預設關閉）（1.1.1，上游 PR #92、#117，已合併） |
| **KiboOrganize（奇波小屋整理）** | 依來源小屋、元素、物種、種族、階段、工種和等級篩選倉庫奇波，預覽後依設定間隔逐隻搬進目標小屋；目標小屋滿 30 格後多出的不動（上游 PR #197，已合併） |
| **KeepOneHp（保留一滴血）** | 用遊戲自帶的血量鎖把怪物壓在最後一點血，BOSS（保留約 5% 血量）、稀有變體、普通奇波可分別開關；被鎖的怪不會死，擊殺任務、掉落與擊殺統計不會推進（上游 PR #76，已合併） |
| **DormOutfit（宿舍外觀外穿）** | 勾選的角色在宿舍以外（大世界、家園）也顯示宿舍形象，只改本機顯示（0.1.5，上游 PR #89；上游 v1.6.0 已停用，本版照樣收錄） |
| **SpecialDormOutfit（特殊宿舍服裝）** | 塗山小玉、米砂、源千代、佩佩的專屬宿舍造型，可調衣物慣性和各部位的不透明度；源千代商城直購外觀的和服衣身與蝴蝶結可分開顯示，只改本機顯示（1.2.2，上游 PR #144、#255、#273、#365，作者 Lazarites，已合併；上游只能穿已擁有的造型，本版拿掉這個限制，沒擁有也能穿） |
| **AppearanceTools（外觀工具）** | 本機換裝、角色與奇波皮膚、宿舍背景、試用角色；1.1.0 換裝後不再重置動作和 buff、從宿舍外進入時背景與出生點正確，新增「角色滿臨階」（同時補滿星賜槽位），「角色滿定弦」改為只改畫面；技能特寫跟著皮膚換（上游 PR #152，作者 DayDreamerDD；上游 v1.6.0 已移除，本版照樣收錄，遊戲更新後若失效由本倉庫自行修正） |
| **EasyRotation（簡化輸出循環）** | 法蘭塔的普通攻擊必定接上追擊；1.2.0 新增自動閃避／格擋、快速蓄力、源千代自動星鳴技與補火循環（僅 0 弦）；1.2.1 修好源千代快速閃 A、自動星鳴技與業火補充（上游 PR #155、#226、#288、#308，已合併） |
| **DamageStats（傷害統計）** | 傷害與受擊統計、互動戰報、懸浮榜和本機回放（0.3.56，上游 PR #165，作者 CarolBicsi，已合併） |
| **EquipHelper（裝備助手）** | 依規則批量鎖定飾品與靈子，熔煉、分解其餘；元素微粒總覽、綠裝批量強化；0.3.0 新增隨身做綠裝與一鍵防溢出；0.3.2 戰鬥中不強化、高縮放自動調整版面、可隱藏製作完成視窗（上游 PR #252、#291、#342、#370 等，作者 Sakuya，已合併） |
| **GachaTracker（抽卡紀錄）** | 保存抽卡歷史，統計保底與出率（0.1.0，上游 PR #271，作者 Sakuya，已合併） |
| **CaptureBook／EggHud／KiboEggScanner／Radar** | 捕捉圖鑑標記附近還沒集齊的奇波、野外奇波蛋 HUD（v1.7.0 新增進階篩選與最近目標指引）、奇波蛋掃描（特殊優先、可傳送，v1.8.0 起傳送抵達後會再確認蛋還在）、探索雷達（上游 PR #163、#162、#335、#290、#356、#164，已合併） |
| **ChiyoTeamAuto（多隊伍智慧合軸）** | 自動辨識隊伍與定弦，依戰鬥情境調整破韌、爆發與循環；0.2.0 新增自適應破韌與源千代閃避取消（上游 PR #302、#331，作者 qingsiweisan，已合併） |
| **GlobalExtermination（全圖滅絕計畫）** | 在新芽山谷、弗利斯城邦巡迴奇波刷新點，清掉已載入的普通奇波，特殊奇波一律不殺；路線可選全圖或蝴蝶／蝙蝠（0.41.5，上游 PR #326，作者 yandifei，已合併） |
| **SpecialKiboDaily（奇波日報）** | 記錄每天新獲得的特殊、普通與孵蛋奇波，凌晨 04:00 換日（1.0.0，上游 PR #328，作者 Stars426，已合併） |
| **AutoGift（一鍵送禮）** | 替勾選的角色批次送好感禮物，可偏好優先、滿級不溢出、每種禮物保留數量與每日上限（1.0.0，上游 PR #349，作者 mowuwuwu，已合併） |
| **ButterflyBatExtermination（蝴蝶／蝙蝠滅殺計畫）** | 巡迴蝴蝶與蝙蝠的固定刷新點，逐點傳送清場，特殊奇波一律不殺，冷卻後自動重掃（0.1.9，上游 PR #336，作者 yandifei，已合併） |
| **KiboRelease（放生）** | 依安全規則批次放生倉庫奇波（不可逆，會先確認） |
| **BackgroundMute（背景靜音）** | 遊戲視窗退到背景時靜音 |

> 功能可用性看遊戲版本與當前場景；選單會顯示目前可用狀態與原因。部分插件為破壞性操作（捕捉、放生等），彼此可能互斥，選單會提示。**遊戲更新後請用配套版本。**

## 🀄 繁體中文整合做了什麼

上游 `main` 自 **`b37d0a9`** 起已**原生內建繁體中文**（`Locale::ZhTw`、遊戲內可選「繁體中文」、完整字形 `GetGlyphRangesChineseFull()`、host 與各插件 `zh-TW.json`，`NOTICE` 致謝採用我方 TC contribution package）。我方早期貢獻的 i18n／字形框架，以及後續大部分的繁中 overlay 都已併回上游，所以本家線的整合工作已大幅下降，目前只剩：

- **上游已採納的部分**（隨 **#47 / #48 / #49 / #71 / #72 / #91 / #93 / #94 / #103～#107 / #113 / #127 / #142 / #151 合併**進 CabbirdAP 本家）：外掛→插件、`card.1000009` 卡名補成「無瑕的星結卡」、TrialKibo 等殘簡清理、補 `KiboRelease` 的 `zh-TW` locale、option-2 啟動器語言連動（上游版本寫入啟動器旁的 `Cabbird/cabbird.ini`）；台灣用語（重新整理→刷新、臺→台）與 RouteCapture 殘簡（#72）；路線捕捉的無瑕的星結卡卡面（#91）；家園自動化 `assets/names.json` 的 57 處台服名稱（#94，作者採用我們在 #84 整理的對照表）；探索工具的台服相容修正、多關鍵字與撿書修正（#71）；路線捕捉的挖礦修正（#93）；地圖標記的跨圖傳送、單顆寶箱、換圖座標修正（#103）；台灣用語（#104）；奇波放生的「每個物種至少保留一隻」修正（#105）；路線捕捉的雙圖輪替、換圖挖礦、錯誤日誌（#106）；新插件抓工作奇波（#107）；家園奇波排班的中文路徑修正（#113）；OptiScaler 補幀相容（#127）；家園自動化「領獎時不跳彈窗」（#142）；Cabbird 選單開在獨立視窗時（日服客戶端一律如此）也能顯示插件圖片，例如路線捕捉的星結卡卡圖（#151）。
- **上游已合併、本版直接沿用上游的插件**：家園自動化 1.2.0 工坊（[#84](https://github.com/CabbirdAP/Cabbird/pull/84)、[#94](https://github.com/CabbirdAP/Cabbird/pull/94)）、宿舍外觀外穿 0.1.5（[#89](https://github.com/CabbirdAP/Cabbird/pull/89)）、探索工具（[#71](https://github.com/CabbirdAP/Cabbird/pull/71)）、保留一滴血 1.0.0（[#76](https://github.com/CabbirdAP/Cabbird/pull/76)）、技能無冷卻 1.0.1（[#79](https://github.com/CabbirdAP/Cabbird/pull/79)）；上游 v1.5.0 合併、本倉庫先前以 patch 先收的：家園自動化重新上線後繼續（[#115](https://github.com/CabbirdAP/Cabbird/pull/115)）、探索工具 1.1.0（[#119](https://github.com/CabbirdAP/Cabbird/pull/119)）、首領巡迴（[#120](https://github.com/CabbirdAP/Cabbird/pull/120)）、降低輸入輪詢與介面刷新負擔（[#128](https://github.com/CabbirdAP/Cabbird/pull/128)）、稀有度掃描減負（[#130](https://github.com/CabbirdAP/Cabbird/pull/130)）、自動購買（[#133](https://github.com/CabbirdAP/Cabbird/pull/133)）、探索進度多類別（[#140](https://github.com/CabbirdAP/Cabbird/pull/140)）、劇情工具安全跳過防護（[#141](https://github.com/CabbirdAP/Cabbird/pull/141)）、捕捉時關掉月卡領獎頁（[#148](https://github.com/CabbirdAP/Cabbird/pull/148)）。這些改用上游合併後的正式版，本倉庫當初替它們做的審查修正，上游已自行修好的就不再帶。上游 v1.5.0 之後才合併、本版改用合併版的：家園自動化孵蛋缺卡跳過（[#149](https://github.com/CabbirdAP/Cabbird/pull/149)）、特殊宿舍服裝（[#144](https://github.com/CabbirdAP/Cabbird/pull/144)）、外觀工具 1.1.0（[#152](https://github.com/CabbirdAP/Cabbird/pull/152)）、簡化輸出循環（[#155](https://github.com/CabbirdAP/Cabbird/pull/155)）、劇情工具自動跳過改版（[#156](https://github.com/CabbirdAP/Cabbird/pull/156)）、手動撤回的蛋不再孵（[#157](https://github.com/CabbirdAP/Cabbird/pull/157)）、特殊奇波標記修正（[#166](https://github.com/CabbirdAP/Cabbird/pull/166)）、稀有度掃描依伺服器時間凌晨 4 點換日並清掉跨日結果（[#167](https://github.com/CabbirdAP/Cabbird/pull/167)，取代本倉庫原本以電腦時間計算的修改）、診斷頁的插件耗時統計（[#168](https://github.com/CabbirdAP/Cabbird/pull/168)）、自動探索修正（[#171](https://github.com/CabbirdAP/Cabbird/pull/171)、[#179](https://github.com/CabbirdAP/Cabbird/pull/179)、[#180](https://github.com/CabbirdAP/Cabbird/pull/180)）、自動購買「上線後自動購買」（[#182](https://github.com/CabbirdAP/Cabbird/pull/182)）。上游 v1.6.0 合併、本版改用合併版的：收集物（[#139](https://github.com/CabbirdAP/Cabbird/pull/139)，取代本倉庫先收的 2.0.0 與補修）、奇波小屋整理（[#197](https://github.com/CabbirdAP/Cabbird/pull/197)）、自動收集「資源秒採」（[#204](https://github.com/CabbirdAP/Cabbird/pull/204)）、劇情工具一次接取支線（[#212](https://github.com/CabbirdAP/Cabbird/pull/212)）與求助信卡住修正（[#209](https://github.com/CabbirdAP/Cabbird/pull/209)）、稀有度掃描漏掃修正（[#211](https://github.com/CabbirdAP/Cabbird/pull/211)）、孵蛋清單區分同名的蛋（[#190](https://github.com/CabbirdAP/Cabbird/pull/190)）、家園排班加入元素祭壇（[#199](https://github.com/CabbirdAP/Cabbird/pull/199)）、12/17 遊戲更新後清怪不扣血與誤算擊殺的修正（[#221](https://github.com/CabbirdAP/Cabbird/pull/221)、[#223](https://github.com/CabbirdAP/Cabbird/pull/223)）等。上游 v1.6.0 同時移除外觀工具、停用宿舍外觀外穿、特殊宿舍服裝改成只能穿已擁有的造型——本版三者照樣收錄，特殊宿舍服裝不限擁有；戰鬥工具的殺戮光環、傷害重放的隊友倍攻照上游拿掉。上游 v1.6.1 合併、本版直接沿用的：家園自動化依任務排程與批量收穫（[#245](https://github.com/CabbirdAP/Cabbird/pull/245)）、關閉自動收穫語音（[#237](https://github.com/CabbirdAP/Cabbird/pull/237)）、簡化輸出循環自動閃避／格擋與源千代自動星鳴技（[#226](https://github.com/CabbirdAP/Cabbird/pull/226)、[#288](https://github.com/CabbirdAP/Cabbird/pull/288)）、特殊宿舍服裝新版（[#255](https://github.com/CabbirdAP/Cabbird/pull/255)、[#273](https://github.com/CabbirdAP/Cabbird/pull/273)）、劇情工具救援不再重複觸發互動（[#279](https://github.com/CabbirdAP/Cabbird/pull/279)）、路線捕捉跑完回待機點等刷新、換名單後重查跳過的點、恢復預設設定（[#280](https://github.com/CabbirdAP/Cabbird/pull/280)、[#286](https://github.com/CabbirdAP/Cabbird/pull/286)、[#298](https://github.com/CabbirdAP/Cabbird/pull/298)）、探索工具雙圖輪替（[#293](https://github.com/CabbirdAP/Cabbird/pull/293)）、背景時限制 FPS（[#295](https://github.com/CabbirdAP/Cabbird/pull/295)），以及新插件傷害統計、裝備助手、抽卡紀錄、捕捉圖鑑、野外奇波蛋 HUD、奇波蛋掃描、探索雷達、奇波圖鑑技能任務自動化、部件顯隱編輯、本機模型替換、ObjectInspector 等。上游 v1.7.0 合併、本版直接沿用的：家園自動化 1.4.2（[#305](https://github.com/CabbirdAP/Cabbird/pull/305)）、自動購買閃亮奇珍（[#306](https://github.com/CabbirdAP/Cabbird/pull/306)）、裝備助手 0.3.0（[#291](https://github.com/CabbirdAP/Cabbird/pull/291)）、野外奇波蛋 HUD 進階篩選（[#335](https://github.com/CabbirdAP/Cabbird/pull/335)）、簡化輸出循環 1.2.1 修正（[#308](https://github.com/CabbirdAP/Cabbird/pull/308)）、定點擊殺不再把上一隻的遲到死亡算給目前目標（[#323](https://github.com/CabbirdAP/Cabbird/pull/323)）、劇情工具批量接支線略過「家園擴建一」與 VS 2026 編譯修正（[#337](https://github.com/CabbirdAP/Cabbird/pull/337)、[#325](https://github.com/CabbirdAP/Cabbird/pull/325)）、特殊奇波標記騎乘時的掃描修正（[#330](https://github.com/CabbirdAP/Cabbird/pull/330)）、啟動器中文使用者名稱直接啟動時的著色器快取閃退（[#312](https://github.com/CabbirdAP/Cabbird/pull/312)），以及新插件多隊伍智慧合軸（[#302](https://github.com/CabbirdAP/Cabbird/pull/302)、[#331](https://github.com/CabbirdAP/Cabbird/pull/331)）、全圖滅絕計畫（[#326](https://github.com/CabbirdAP/Cabbird/pull/326)）、奇波日報（[#328](https://github.com/CabbirdAP/Cabbird/pull/328)）。上游 v1.8.0 合併、本版直接沿用的：路線捕捉放生資質保底（[#361](https://github.com/CabbirdAP/Cabbird/pull/361)）、抓工作奇波放生資質保底與保留特殊／稀有（[#362](https://github.com/CabbirdAP/Cabbird/pull/362)）、大地圖 Ctrl + 左鍵傳送（[#359](https://github.com/CabbirdAP/Cabbird/pull/359)）、特殊宿舍服裝 1.2.2 和服衣身與蝴蝶結分開顯示（[#365](https://github.com/CabbirdAP/Cabbird/pull/365)）、裝備助手 0.3.1／0.3.2（[#342](https://github.com/CabbirdAP/Cabbird/pull/342)、[#370](https://github.com/CabbirdAP/Cabbird/pull/370)）、家園自動化 1.4.3／1.4.4 固定補種（[#339](https://github.com/CabbirdAP/Cabbird/pull/339)、[#351](https://github.com/CabbirdAP/Cabbird/pull/351)）、奇波圖鑑技能任務自動化 1.0.6 自動補齊未完成圖鑑（[#353](https://github.com/CabbirdAP/Cabbird/pull/353)）、特殊奇波標記 1.1.10 大地圖標記與 Alt + 左鍵傳送（[#352](https://github.com/CabbirdAP/Cabbird/pull/352)）、奇波蛋掃描改進（[#356](https://github.com/CabbirdAP/Cabbird/pull/356)），以及新插件一鍵送禮（[#349](https://github.com/CabbirdAP/Cabbird/pull/349)）、蝴蝶／蝙蝠滅殺計畫（[#336](https://github.com/CabbirdAP/Cabbird/pull/336)）。
- **本倉庫保留的 patch（27 個，依序套在乾淨上游 release `v1.8.0`（`9b4eb82`））**：
  - `patches/Cabbird-upstream-v1.8.0-launcher-tw-update.patch`：啟動器改為本倉庫版——自動更新查詢 `liuyuns2/Cabbird-TW`、更新包名 `Cabbird-TW-<版本>-runtime.zip`、執行檔改名 `CabbirdLauncher-TW.exe`、標題列／檔案資訊／「關於」連結標示 TW、不預設上游網盤連結。只屬於本整合版，不送上游。
  - `patches/Cabbird-upstream-v1.8.0-WorkKibo-zh-TW.patch`：抓工作奇波的幾句繁中說明，只改文字。
  - `patches/Cabbird-upstream-v1.8.0-HomeKiboPlanner-feeding.patch`：家園奇波排班的飽食度管理（實驗功能，預設關閉）。
  - `patches/Cabbird-upstream-v1.8.0-zh-TW-wording.patch`：首領巡迴等插件的台灣用語，只改文字。
  - `patches/Cabbird-upstream-v1.8.0-BossKibo-PR120-fixes.patch`：首領巡迴說明裡的地圖名稱改用遊戲名稱（新芽山谷、弗利斯城邦），跑完設定輪數後保留「已完成」的狀態。
  - `patches/Cabbird-upstream-v1.8.0-HomeKiboPlanner-autoscan.patch`：家園奇波排班等角色進入遊戲世界後才自動掃描，不再一開遊戲就報錯。
  - `patches/Cabbird-upstream-v1.8.0-BossKibo-range.patch`：首領巡迴的追擊範圍改從首領點算起，不再越追越遠；卡片範圍內的特殊個體照樣捕捉。
  - `patches/Cabbird-upstream-v1.8.0-CardPictures-retry.patch`：路線捕捉、抓工作奇波、首領巡迴的星結卡圖片讀取失敗時自動重試，並寫進錯誤日誌。
  - `patches/Cabbird-upstream-v1.8.0-RouteCapture-skip-log.patch`：路線捕捉的日誌寫明為什麼跳過附近的奇波（已處理過、編號對不上、不算敵人等）。
  - `patches/Cabbird-upstream-v1.8.0-PerformanceTuning-PR126.patch`：新插件效能調整。採用上游 [#126](https://github.com/CabbirdAP/Cabbird/pull/126)（作者 laoyb114514，待審；不含它的說明文件）。
  - `patches/Cabbird-upstream-v1.8.0-KiboNames-zh-TW.patch`：路線捕捉、抓工作奇波、首領巡迴、試用奇波的奇波名字改成台服繁中，原本這些名單只有簡中名字。
  - `patches/Cabbird-upstream-v1.8.0-upstream-PRs-fixes.patch`：修正 #126 審查發現的問題並補上效能調整的繁中介面；主程式取不到插件的輸入需求時改為全部輪詢。
  - `patches/Cabbird-upstream-v1.8.0-AutoShop-guards.patch`：自動購買（上游 #133、#182、v1.7.0 #306 正式版）加上本倉庫的三項保護：角色離開遊戲世界或切換角色時這一輪立即結束（「上線後自動購買」開始的那一輪也一樣）、插件啟動後先等一次回應時間才買、遊戲更新出錯時先等 5 秒再讀餘額。新的閃亮奇珍商店走同一套購買流程，一樣受保護。
  - `patches/Cabbird-upstream-v1.8.0-StoryTools-rescue.patch`：劇情工具（上游 #156、#279 正式版）的「任務物件救援」只叫回任務物件，不再替玩家送出任務完成的請求，避免主線卡住；已完成的機關不會被叫回。上游 v1.6.1 改寫救援後仍會送出任務完成，本版照樣拿掉。
  - `patches/Cabbird-upstream-v1.8.0-InputQueue-lock.patch`：主程式的滑鼠鍵盤輸入加鎖，避免開關選單時視窗執行緒和繪圖執行緒同時改同一塊資料而閃退。
  - `patches/Cabbird-upstream-v1.8.0-zh-TW-wording-2.patch`：探索工具小遊戲視窗訊息、家園自動化領獎彈窗訊息的台灣用語（視窗、回呼、錯誤日誌），只改文字。
  - `patches/Cabbird-upstream-v1.8.0-SpecialDormOutfit-zh-TW-wording.patch`：特殊宿舍服裝的台灣用語（全域設定、套用、本機膚色、宿舍造型、模型、聯絡），只改文字。
  - `patches/Cabbird-upstream-v1.8.0-EasyRotation-zh-TW-wording.patch`：簡化輸出循環的台灣用語（錯誤日誌），只改文字。
  - `patches/Cabbird-upstream-v1.8.0-HomeAutomation-resume.patch`：家園自動化「重新上線後繼續」的補修，在上游 v1.7.0 的 1.4.2（[#305](https://github.com/CabbirdAP/Cabbird/pull/305)，上游自己也改寫了續跑）之上重新合併——保留上游的星級烹飪、商品分頁與「今日漲價」續做，另外：登入後要等讀得到遊戲資料才接續、照存檔當時的商品模式接續、「今日漲價」只在 24 小時內接著做剩下的、等待家園載入時不洗版、玩家自己按開始會取代還沒接上的舊任務；只接續同一個帳號的任務，換帳號不會拿新帳號的素材接著做。
  - `patches/Cabbird-upstream-v1.8.0-zh-TW-wording-3.patch`：探索工具新的掃描錯誤訊息改用「刷新」，只改文字。
  - `patches/Cabbird-upstream-v1.8.0-zh-TW-wording-4.patch`：收集物（上游 #139 合併版）沿用本倉庫先前的台灣用語（略過、辨識）；奇波小屋整理的「正序／倒序」改成「遞增／遞減」，清空勾選的按鈕由「反選」改成「取消全選」（它不是反向選取），只改文字。
  - `patches/Cabbird-upstream-v1.8.0-AppearanceTools-keep.patch`：保留外觀工具：上游 v1.6.0 刪除了它的源碼並讓主程式拒絕載入，本倉庫放回上游 [#152](https://github.com/CabbirdAP/Cabbird/pull/152) 合併版（1.1.0，含本倉庫的用語），加回建置，安裝時不刪、主程式不擋。上游不再維護，遊戲更新後若失效由本倉庫自行修正。
  - `patches/Cabbird-upstream-v1.8.0-DormOutfit-keep.patch`：保留宿舍外觀外穿：上游 v1.6.0 把它封存（源碼還在），停止建置並讓主程式拒絕載入；本倉庫加回建置，安裝時不刪、主程式不擋。
  - `patches/Cabbird-upstream-v1.8.0-SpecialDormOutfit-no-ownership.patch`：特殊宿舍服裝改用上游 1.2.2（[#255](https://github.com/CabbirdAP/Cabbird/pull/255)、[#273](https://github.com/CabbirdAP/Cabbird/pull/273)、v1.8.0 [#365](https://github.com/CabbirdAP/Cabbird/pull/365)），只關掉擁有檢查（`kOwnershipLock`），沒擁有的造型也能穿；「專屬宿舍外觀只套用到原皮」的規則照上游保留。資料夾沿用 `SpecialDormOutfit`（上游 v1.6.1 改名 `SpecialAppearanceandOpacity`）：啟動器更新只覆蓋不刪檔，改名會留下舊資料夾，兩份同 id 會被主程式一起停用。
  - `patches/Cabbird-upstream-v1.8.0-zh-TW-wording-5.patch`：上游 v1.6.1 新插件的台灣用語（傷害統計、裝備助手、奇波圖鑑技能任務自動化、ObjectInspector：重新整理→刷新、識別→辨識、布局→版面），只改文字。
  - `patches/Cabbird-upstream-v1.8.0-zh-TW-wording-6.patch`：上游 v1.7.0 新增或改版插件的台灣用語（全圖滅絕計畫、奇波日報、家園自動化：設置→設定、運行→執行、數據→資料、本地日期→本機日期、對象→物件、標籤頁→分頁），只改文字。
  - `patches/Cabbird-upstream-v1.8.0-zh-TW-wording-7.patch`：上游 v1.8.0 新增或改版插件的台灣用語（一鍵送禮、蝴蝶／蝙蝠滅殺計畫、裝備助手、家園自動化、奇波圖鑑技能任務自動化、特殊奇波標記：計劃→計畫、數據→資料、保存→儲存、重載→重新載入、延時→延遲、添加→新增、獲取→取得、點擊→點選、重新整理→刷新），只改文字。
- **打包與台服預設**：`cabbird.ini [Platform] Language=zh-TW`；整合上游的 61 個插件、送審中的「效能調整」、上游 v1.6.0 起停用的「外觀工具」「宿舍外觀外穿」與社群插件「定點捕捉／擊殺」，共 65 個（上游已封存的 `PlayerCoords`（含 `ARCHIVED.md`）本版不收）。除了定點捕捉／擊殺，其餘 64 個都從源碼建置；定點捕捉／擊殺（KiboOriginal 0.3.2，作者夜雨）是作者在社群釋出的成品，作者沒有公開 C++ 源碼、也沒有送上游，本倉庫只做繁中化：新增 `zh-TW.json`、捕捉腳本 `capture.lua` 轉成繁體（它用遊戲顯示的「閃光」「異色」「星彩」判斷特殊個體，台服要繁體才比對得到）、`plugin.dll` 內寫死的中文同長度改成繁體，內建奇波名稱表換成台服官方名稱，介面文字另改成台灣用語（帳號、偵測、逾時、重設、關鍵字、辨識等），程式碼區段不動；新版附帶的地圖資料、卡圖與設定檔沒有中文，原樣收錄。外觀工具用上游 #152 合併版的源碼建置（上游 v1.6.0 已移除，本版保留）。家園奇波排班沿用舊版的資料夾名 `plugins/cabbird.home-kibo-planner/`、特殊宿舍服裝沿用 `plugins/SpecialDormOutfit/`（上游 v1.6.1 改名 `SpecialAppearanceandOpacity`），讓自動更新直接覆蓋舊版。清除執行期暫存與個人設定後出貨。

> 本家線的插件主要來自上游 `main`。已向上游送 PR、源碼公開的插件，從該 PR 的源碼自行建置（目前是效能調整 #126）；上游合併或修改後以上游版本為準，但外觀工具、宿舍外觀外穿、特殊宿舍服裝這三個本版一定保留，上游停用或加限制也一樣。**也會收錄社群釋出的成品插件**（目前是定點捕捉／擊殺），這些沒有對應源碼，會在本頁與更新說明標明。社群插件的源碼貢獻（供上游採納）另放在 `community-plugins/`。

## 🌿 本家線（CabbirdAP upstream，`v1.8.0-upstream-tw`）

本倉庫的**正式版（Latest）**即這條 **本家線**：直接以 **CabbirdAP/Cabbird 上游**（本版為 release `v1.8.0`，`9b4eb82`）為基底的繁體（台服）整合。版號跟著上游：`tw.11`～`tw.21` 為 `1.4.0-upstream-tw.N`，`1.5.0-upstream-tw.1`、`tw.2` 為 1.5.0，`1.5.1-upstream-tw.1` 為 1.5.1，`1.6.0-upstream-tw.1` 為 1.6.0，`1.6.1-upstream-tw.1` 為 1.6.1，`1.7.0-upstream-tw.1` 為 1.7.0，本版起為 `1.8.0-upstream-tw.N`，N 從 1 重新算。

- 源碼樹：`cabbird-1.8.0-upstream-tw-src/`（上游 `v1.8.0` ＋ 上方 27 個 patch）。
- 免編譯 prebuilt：`prebuilt-1.8.0-upstream/`（`Cabbird.Core.dll`、`CabbirdLauncher-TW.exe`）。
- patch：`patches/Cabbird-upstream-v1.8.0-*.patch`，共 27 個，套用順序見上方〈繁體中文整合做了什麼〉。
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

- 繁中化後的完整源碼在 `cabbird-1.8.0-upstream-tw-src/`（上游 `v1.8.0` ＋ 本倉庫的 patch），用 CMake preset `windows-vs2026`（VS 2026 BuildTools 內建 CMake）建置、組態 `RelWithDebInfo`，版號帶 `-DCABBIRD_RELEASE_VERSION=1.8.0-upstream-tw.1`（要與 release tag 去掉 `v` 後一致，啟動器才會判斷版本）。相對上游 `v1.8.0` 的差異只有 27 個 patch（`patches/Cabbird-upstream-v1.8.0-*.patch`），依〈繁體中文整合做了什麼〉列出的順序以 `git apply --binary -p1` 套到乾淨的 `v1.8.0`；套完的結果與 `cabbird-1.8.0-upstream-tw-src/` 完全相同。
- 免編譯：`prebuilt-1.8.0-upstream/Cabbird.Core.dll`、`prebuilt-1.8.0-upstream/CabbirdLauncher-TW.exe`（**自上述源碼以 `RelWithDebInfo` 重新編譯**，含完整字形 glyph、無內嵌建置路徑；非上游 binary）。`Cabbird.Core.dll` 放進安裝目錄的 `Cabbird/`、`CabbirdLauncher-TW.exe` 放在 `Cabbird/` 的上一層。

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
- **本版保留二十七个 patch**（依序套用到干净的上游 release `v1.8.0`（`9b4eb82`），文件名 `patches/Cabbird-upstream-v1.8.0-*.patch`）：launcher-tw-update（启动器改为本仓库版：自动更新查询 `liuyuns2/Cabbird-TW`、执行档改名 `CabbirdLauncher-TW.exe`；仅属本整合版，不送上游）；WorkKibo-zh-TW、zh-TW-wording、zh-TW-wording-2、zh-TW-wording-3、zh-TW-wording-4、SpecialDormOutfit-zh-TW-wording、EasyRotation-zh-TW-wording（只改繁中文字）；HomeKiboPlanner-feeding（饱食度管理，实验功能）；BossKibo-PR120-fixes（地图名称、跑完后保留完成状态）；HomeKiboPlanner-autoscan（进入游戏世界后才自动扫描）；BossKibo-range（首领巡回的追击范围从首领点算起）；CardPictures-retry（星结卡图片读取失败时自动重试）；RouteCapture-skip-log（日志写明跳过附近奇波的原因）；PerformanceTuning-PR126（采用上游 [#126](https://github.com/CabbirdAP/Cabbird/pull/126)，待审）；KiboNames-zh-TW（奇波的繁体名字）；upstream-PRs-fixes（#126 审查意见的修正，以及取不到输入需求时改为全部轮询）；AutoShop-guards、StoryTools-rescue（在 #133／#182、#156 合并版之上保留本仓库的保护：角色离开世界即结束本轮等三项；「任务物件救援」只找回物件，不发送任务完成请求）；InputQueue-lock（主程序的键鼠输入加锁，避免开关菜单时闪退）；HomeAutomation-resume（在上游 1.4.2（#305）之上重新合并的续跑补修，并只接续同一个账号的任务）；AppearanceTools-keep、DormOutfit-keep（上游 v1.6.0 移除外观工具、停用宿舍外观外穿，本整合版照常构建和发布，宿主不拒绝加载）；SpecialDormOutfit-no-ownership（改用上游 1.2.2，只关闭「必须已拥有造型」检查；文件夹沿用 SpecialDormOutfit，让启动器自动更新直接覆盖旧版）；zh-TW-wording-5、zh-TW-wording-6、zh-TW-wording-7（v1.6.1、v1.7.0、v1.8.0 新插件的台湾用语）。上游已合并的 #115、#119、#120、#127、#128、#130、#133、#139～#142、#144、#148、#149、#151、#152、#155～#157、#166～#168、#171、#179、#180、#182 以及 v1.6.0 的 #186～#212、#221、#223、v1.6.1 的 #162～#298、v1.7.0 的 #291～#337、v1.8.0 的 #336～#370 改用合并后的正式版；收集物改用上游合并的 #139，本仓库先收的 2.0.0 与补修不再携带；战斗工具的杀戮光环、伤害重放的队友倍攻照上游移除。另含社群插件 KiboOriginal（定点捕捉／击杀 0.3.2，作者夜雨）的成品，作者未公开 C++ 源码，本仓库只做繁中化（新增 zh-TW、`capture.lua` 转繁体、`plugin.dll` 内中文同长度改繁体），不在 patch 里。
- **打包阶段产物（不在源码树）**：`cabbird.ini [Platform] Language=zh-TW`、整合打包、上游已封存的 `PlayerCoords` 不随包出货。
- 依 **AGPL-3.0-only** 公开完整源码（本家线 `cabbird-1.8.0-upstream-tw-src/`；替代线 `cabbird-1.5.4-tw-src/`）。社群插件的繁中贡献见 `community-plugins/`（仅文本／源码，不含 binary）。家园奇波排班已由上游合并（PR #92），`test-builds-tw/` 目前不收录插件。
