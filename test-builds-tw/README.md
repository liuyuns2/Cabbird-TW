# 上游插件測試版的繁中文字檔

這裡收錄本家線 release（`v1.2.1-upstream-tw.3` 起，現行 `v1.3.1-upstream-tw.7`）出貨、但**上游 `main` 尚未收錄源碼**的插件（上游作者另行發佈的測試版與新插件）的繁中文字檔，方便對照與重套。

> 家園自動化 1.2.0、路線捕捉 0.4.4 的測試版文字檔已於 `v1.3.1-upstream-tw.5` 移除：作者已送上游 PR [#84](https://github.com/CabbirdAP/Cabbird/pull/84)／[#83](https://github.com/CabbirdAP/Cabbird/pull/83)，改從 PR 源碼建置，見 `cabbird-1.3.1-upstream-tw-src/` 與 `patches/`。舊檔可在 git 歷史（`v1.3.1-upstream-tw.4` tag）找到。

| 資料夾 | 插件 | 版本 | 收錄檔案 |
|---|---|---|---|
| `HomeKiboPlanner-1.1.1/` | 家園奇波排班（`cabbird.home-kibo-planner`） | 1.1.1（`v1.3.1-upstream-tw.3` 起；之前為 1.0.0） | `manifest.json`、`locales/zh-CN.json`、`locales/zh-TW.json`、`package.sha256` |

- 家園奇波排班為上游作者（Cabbird）另行發佈的新插件（1.1.1 新增「全崗位／精簡常駐」排班模式、生產崗優先效率／優先返還）。**上游 `main` 尚未收錄它的源碼**，`cabbird-1.3.1-upstream-tw-src/plugins/` 裡沒有家園奇波排班。
- 不含 `plugin.dll` 等 binary。
- 家園奇波排班原包只有簡體：兩個 locale 都轉為繁體（台灣用語）；`package.sha256` 已依修改後的檔案重算（含新增的 `zh-TW.json`）。
- **家園奇波排班的 `plugin.dll` 另有 13 個詞做了同長度修改**（不在這裡收錄 binary；1.1.1 與 1.0.0 是同樣 13 個詞，改法相同）：插件會拿遊戲在地化後的天性名稱與設施名稱去比對 dll 內寫死的簡體字串，台服是繁體，不改就比對不到。對照台服客戶端字串改為官方用字：
  先锋→先鋒、直觉→直覺、熔炼→熔煉、熔炉→熔爐、熔炼铺→熔煉鋪、制革→製革、纺织→紡織、纺车→紡車、提炼→提煉、元素石炉→元素石爐、锻造→鍛造、锻造铺→鍛造鋪、牧场产出效率→牧場生產效率（最後一項台服查無原文，依台服「牧場生產效率」推定，未驗證）。
- 檔案內容與現行 release asset（`v1.3.1-upstream-tw.7`）內同名檔逐位元組一致。上游收錄源碼後，以上游版本為準。
