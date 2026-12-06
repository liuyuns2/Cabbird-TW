# SS_Capture — 繁体中文（台服）本地化贡献

`azur.capture`（作者 **Azur**）0.3.0 的繁体中文（台湾用语）本地化。

SS_Capture 是 SS_RouteCapture 的姊妹插件：两者共用 `AzurPlugins/plugins/Capture/plugin.cpp` 母源码，
SS_Capture 为**不带 `AZUR_ROUTE_CAPTURE`** 的变体（纯自动捕捉：附近／指定全图／补充图鉴三模式，无路线规划）。

> 本目录与仓库其余部分一样 **只放文本**，不含 `plugin.dll`。
> 与 SS_RouteCapture 不同的是：作者已在 `kibo_jp` 分支**开源了 Capture 源码**，所以这里除了繁中 locale，
> 还提供可直接套用的**源码 build 补丁**（作者只开源了 `plugin.cpp` 与 `locales/zh-CN.json`，
> 没有 manifest、CMake 也只 wire 了 RouteCapture，无法直接构建成品）。

## 内容

| 路径 | 说明 |
|---|---|
| `locales/zh-TW.json` | 繁体 locale（`locale: zh-TW`，181 键）。插件走 `cabbird.localization`，放进插件 `locales/` 即可在繁中环境加载 |
| `locales/zh-CN.json` | 同繁体内容、`locale` 字段为 `zh-CN`，供无 zh-TW 选项的官方宿主也显示繁体 |
| `Capture-dll-字串對照.txt` | 构建出的 `plugin.dll` 内嵌简体字符串 → 繁体 的对照（727 个相异串，来自内嵌的 `kibo_points.tsv`／`capture.lua` 怪物名库＋UI 状态文字） |
| `source/SS_Capture-build.patch` | 对 `kibo_jp`（097f60f）`AzurPlugins/` 的源码补丁：新增 Capture 的 `manifest.json`、`profile/compatibility.profile.json`，并在 `CMakeLists.txt` 加一个不带 route define 的 build target |
| `source/manifest.json` | 补丁内 manifest 的可读副本（`id: azur.capture`，由 RouteCapture 的 manifest 改写） |
| `source/compatibility.profile.json` | 补丁内 profile 的可读副本（`contract: azur.capture.v1`） |

## 本地化方式

- **locale**：以 `AzurPlugins/plugins/Capture/locales/zh-CN.json`（181 键）为来源，OpenCC `s2twp` + 台湾用语修正
  （插件、刷新、脚本→腳本、连线、背包、量词「隻」等）；0 残留简体、0 U+FFFD、占位符 `{0}` 保持对齐。
- **源码 build 补法**（`source/`）：作者的 Capture 只有源码没有成品。补丁加三样东西即可与 RouteCapture 并存构建：
  1. `plugins/Capture/manifest.json`（照 RouteCapture 改 `id`/`name`/描述，无 route）；
  2. `plugins/Capture/profile/compatibility.profile.json`（`contract: azur.capture.v1`，`collisionMask` 沿用 `2101249`）；
  3. `CMakeLists.txt` 末尾加一行 `azur_add_plugin(azur_capture Capture plugins/Capture/plugin.cpp)`（不带 define）。
  > manifest 为我方按 RouteCapture 重建；作者官方整合时应以自己的为准。
- **dll 内嵌简体**：母源码几乎所有可见中文都走 locale，但内嵌的 `kibo_points.tsv`／`capture.lua`（怪物名库、UI 状态）是简体，
  locale 覆盖不到、在台服显示简体。我方发行的 binary 另做了同长度 UTF-8 patch（解析 PE、只改非执行段、连续 ≥2 CJK run、
  同长度覆盖，大小不变）共 727 个相异串；此处仅附字符串对照，**不含 binary**。
  **根治建议**：把这些可见字符串移入 `locales/`，或在构建阶段以繁体输出内嵌数据；需与 il2cpp 比对的名称保持原样。

## 注意

- 仅在繁体（台湾）语境测试文字；**尚未游戏内实测**，功能正确性请作者自行验证。
- 插件为破坏性操作（捕捉＋击杀），与 Kibo / RarityScan 捕捉、SS_路线捕捉、杀戮光环互斥；
  **SS_Capture 与 SS_RouteCapture 不能同时启用**。
