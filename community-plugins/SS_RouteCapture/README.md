# SS_RouteCapture — 繁体中文（台服）本地化贡献

`azur.route-capture`（作者 **Azur**）0.3.11-test 的繁体中文（台湾用语）本地化。

> **本版状态变更**：该插件已被上游 Cabbird（`CarolBcsi/Cabbird`）于 1.5.2 收为**内置插件**（`plugins/RouteCapture`，id `azur.route-capture`，version 0.3.11）。
> 本目录与仓库其余部分一样 **只放文本**：此处不含 `plugin.dll`，只提供我方产出的繁中 locale 与 dll 字符串对照记录。可直接合并到插件的 `locales/`。
> 该插件源码已于 [`LA-Sakuya/Cabbird`](https://github.com/LA-Sakuya/Cabbird)（`AzurPlugins/`，kibo_jp 分支）开源、且已进上游内置，作者可在源码端处理 dll 内硬编码字符串；本目录按惯例仅保留文本贡献，不附源码 patch。

## 内容

| 路径 | 说明 |
|---|---|
| `locales/zh-TW.json` | 繁体 locale（`locale: zh-TW`，185 键）。插件 manifest 已声明 `cabbird.localization`，放进插件 `locales/` 即可在繁中环境加载 |
| `locales/zh-CN.json` | 同繁体内容、`locale` 字段为 `zh-CN`，供无 zh-TW 选项的官方宿主也显示繁体；官方若已支持 zh-TW 可忽略 |
| `RouteCapture-dll-字串對照.txt` | 上游内置 0.3.11 `plugin.dll` 内硬编码简体字符串 → 繁体 的对照（866 个相异串，多为怪物名库＋UI／log 状态文字） |

## 本地化方式

- locale：以官方 zh-CN（185 键）为源，OpenCC `s2twp` + 台湾用语修正（插件、刷新、脚本→腳本、连线、背包、量词「隻」等）；沿用旧版已校正译文（s2t 正规化比对，185 键中 152 键沿用、33 键新转）；0 残留简体、0 U+FFFD、占位符 `{0}` 保持对齐。
- dll 内硬编码简体（locale 覆盖不到、在台服显示简体）：我方发行的 binary（取自上游内置 0.3.11）另做了同长度 UTF-8 patch（解析 PE、只改非执行段、连续 ≥2 CJK run、同长度覆盖，大小不变，扫 3271 run / 改 2278 / 0 跳过）；此处仅附字符串对照，**不含 binary**。建议作者从源码端将这些可见字符串移入 `locales/`。

## 注意

- 仅在繁体（台湾）语境测试文字；**尚未游戏内实测**。
- 插件为破坏性操作（捕捉＋击杀），与 Kibo / RarityScan 捕捉、SS_奇波路线、杀戮光环互斥。
