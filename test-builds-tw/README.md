# 上游插件測試版的繁中文字檔

這裡收錄 `.3` release（`v1.2.1-upstream-tw.3`）出貨的兩個**上游插件測試版**的繁中文字檔，方便對照與重套。

| 資料夾 | 插件 | 版本 | 收錄檔案 |
|---|---|---|---|
| `HomeAutomation-1.2.0-test/` | 家園自動化 | 1.2.0（測試版） | `manifest.json`、`locales/zh-CN.json`、`locales/zh-TW.json`、`assets/names.json`、`profile/compatibility.profile.json` |
| `RouteCapture-0.4.3-test/` | 路線捕捉 | 0.4.3（測試版） | `manifest.json`、`locales/zh-CN.json`、`locales/zh-TW.json` |

- 兩者皆為原作者（Sakuya）發佈的測試版成品；**上游 `main` 尚未收錄這兩個版本的源碼**，所以 `cabbird-1.2.1-upstream-tw-src/plugins/` 裡仍是 HomeAutomation 1.1.0、RouteCapture 0.4.0，這裡的文字檔與那份源碼不對應，不要混用。
- 只收錄和源碼樹不同的文字檔；RouteCapture 的卡片圖、點位資料與 profile 跟源碼樹相同，不重複收錄。不含 `plugin.dll` 等 binary。
- 繁中處理：介面用語校正為台灣用語；家園自動化的 `assets/names.json`（菜品、商品、材料、奇波蛋名稱）已對照台服客戶端字串改為官方用字（約 95% 一致），台服查不到的新物品仍為簡轉繁。
- 檔案內容與 `.3` release asset 內同名檔逐位元組一致。上游收錄源碼後，以上游版本為準。
