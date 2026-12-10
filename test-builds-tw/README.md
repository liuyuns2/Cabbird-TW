# 上游插件測試版的繁中文字檔

這裡收錄本家線 release 出貨、但**上游尚無源碼**的插件（上游作者另行發佈的測試版與新插件）的繁中文字檔，方便對照與重套。

**目前沒有收錄任何插件**：本家線出貨的插件現在都有源碼（上游 `main`、上游 PR 或本倉庫），都從源碼建置，見 `cabbird-1.4.0-upstream-tw-src/` 與 `patches/`。

| 曾收錄 | 移除版本 | 原因 |
|---|---|---|
| 家園自動化 1.2.0、路線捕捉 0.4.4 | `v1.3.1-upstream-tw.5` | 作者送了上游 PR [#84](https://github.com/CabbirdAP/Cabbird/pull/84)／[#83](https://github.com/CabbirdAP/Cabbird/pull/83)，改從 PR 源碼建置 |
| 家園奇波排班 1.1.1（`HomeKiboPlanner-1.1.1/`） | `v1.3.1-upstream-tw.8` | 作者送了上游 PR [#92](https://github.com/CabbirdAP/Cabbird/pull/92)，改從 PR 源碼建置；繁中 `zh-TW.json` 與台服名稱改在源碼裡（`patches/Cabbird-upstream-d1d390f-HomeKiboPlanner-pr92.patch`），不再需要改 `plugin.dll` |

舊檔可在 git 歷史找到（`v1.3.1-upstream-tw.4`、`v1.3.1-upstream-tw.7` tag）。
