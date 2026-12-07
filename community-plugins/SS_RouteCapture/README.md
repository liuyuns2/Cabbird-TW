# SS_RouteCapture — 繁体中文（台服）本地化贡献

`azur.route-capture`（作者 **Azur**）**0.4.2-test** 的繁体中文（台湾用语）本地化。

> **版本线**：该插件已被上游 Cabbird（`CarolBcsi/Cabbird`）于 1.5.2 收为**内置插件**（`plugins/RouteCapture`，id `azur.route-capture`，内置基准 version 0.3.11）；作者 Azur 的独立发布线（[`LA-Sakuya/Cabbird`](https://github.com/LA-Sakuya/Cabbird) 的 `kibo_jp` 分支）已推进到 **0.4.2-test**。
> 本目录与仓库其余部分一样 **只放文本**：此处不含 `plugin.dll`，只提供我方产出的繁中 locale 与 dll 字符串对照记录，可直接合并到插件的 `locales/`。
> 源码在 `kibo_jp` 分支 `AzurPlugins/plugins/RouteCapture`（该目录是个薄壳：`plugin.cpp` 以 `#define AZUR_ROUTE_CAPTURE` 引入 `AzurPlugins/plugins/Capture` 的实现，并共用 `AzurPlugins/common/`），作者可在源码端把 dll 内可见字符串移入 `locales/`。本目录按惯例仅保留文本贡献，不附源码 patch。

## 0.4.x 新增功能（本地化已覆盖）

- 自动放生本次捕捉到的普通奇波；
- 单次捕捉上限设置（0 为不限，抓满自动停止）；
- 星结卡不足时自动快速制卡；
- （0.4.2）屏蔽放生时的素材返还弹窗。

## 内容

| 路径 | 说明 |
|---|---|
| `locales/zh-TW.json` | 繁体 locale（`locale: zh-TW`，193 键）。插件 manifest 已声明 `cabbird.localization`，放进插件 `locales/` 即可在繁中环境加载 |
| `locales/zh-CN.json` | 同繁体内容、`locale` 字段为 `zh-CN`，供无 zh-TW 选项的官方宿主也显示繁体；官方若已支持 zh-TW 可忽略 |
| `RouteCapture-dll-字串對照.txt` | 0.4.2 `plugin.dll` 内硬编码简体字符串 → 繁体 的对照（1109 个相异串，多为怪物名库＋UI／log 状态文字） |

## 本地化方式

- locale：193 键，以官方 zh-CN 为源、台湾用语修正（插件、刷新、脚本→腳本、连线、背包、量词「隻」等）；既有键沿用旧版已校正译文，放生／捕捉上限／制卡等新键另行翻译（单次捕捉上限、放生、制卡、「已放生 N 隻　已製作星結卡 N 張」等）；0 残留简体、0 U+FFFD、占位符 `{0}` 保持对齐。0.4.2 与 0.4.1 的 locale 内容相同（0.4.2 只改 dll 行为、不新增字符串）。
- dll 内硬编码简体（locale 覆盖不到、在台服显示简体）：我方发行的 binary（取自 Azur 0.4.2-test）另做了同长度 UTF-8 patch（解析 PE、只改非执行段、连续 ≥2 CJK run、同长度覆盖，大小不变，扫 2566 run / 改 1109 相异串 / 0 跳过）；此处仅附字符串对照，**不含 binary**。建议作者从源码端将这些可见字符串移入 `locales/`。

## 注意

- 仅在繁体（台湾）语境测试文字；**尚未游戏内实测**。
- 插件为破坏性操作（捕捉＋击杀＋放生，放生不可撤销），与 Kibo / RarityScan 捕捉、SS_奇波路线、杀戮光环互斥。
