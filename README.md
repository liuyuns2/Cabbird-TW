# Cabbird-TW — 繁体中文（台服）整合版 Cabbird

[![License: AGPL v3](https://img.shields.io/badge/License-AGPL_v3-blue.svg)](LICENSE)
[![based on CabbirdAP/Cabbird](https://img.shields.io/badge/based%20on-CabbirdAP%2FCabbird-informational)](https://github.com/CabbirdAP/Cabbird)
![platform](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![lang](https://img.shields.io/badge/UI-%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-success)
[![sister repo: Kibo-TW](https://img.shields.io/badge/sister%20repo-Kibo--TW-ff69b4)](https://github.com/liuyuns2/Kibo-TW)

本仓库是 [Cabbird Team — Cabbird](https://github.com/CabbirdAP/Cabbird)（《蓝色星原：旅谣》插件平台）的 **繁体中文（台服）整合版**，由 liuyuns2 整合，基线为 [`CarolBcsi/Cabbird`](https://github.com/CarolBcsi/Cabbird) 的 **v1.5.2** 公开源码（该仓库 fork 自上游 CabbirdAP/Cabbird）。
上游与本仓库均采用 **AGPL-3.0-only**（见 `LICENSE`）。本仓库为修改 / 衍生作品，依 AGPL 要求公开完整源码。

---

## 目录结构

| 路径 | 内容 |
|---|---|
| `cabbird-1.5.2-tw-src/` | 繁体中文化后的 **完整 Cabbird 1.5.2 源码**，可直接按上游方式 build |
| `patches/Cabbird-1.5.2-TW-i18n-繁中化.patch` | 相对干净 1.5.2 源码的 **纯繁中化 diff**（9 个文件，可 `git apply` 到干净 1.5.2 源码树） |
| `prebuilt/Cabbird.Core.dll` | 预编译核心（已启用完整字形，约 9.9 MB，上游约 6.5 MB） |
| `prebuilt/CabbirdLauncher.exe` | 预编译启动器（原生版本号即 1.5.2，高于上游公开发布，不触发「发现新版本」提示；本次无需 binary patch） |
| `LICENSE` / `NOTICE` | 上游许可与声明，原样保留 |
| `community-plugins/` | 第三方社群插件的繁中贡献（仅文本：locale＋dll 字符串对照，源码开源者另附 build 补丁，均不含 binary）。目前：`SS_RouteCapture`（上游内置基准 0.3.11；Azur 独立线已对齐 **0.4.2-test**）、`SS_Capture`（均作者 Azur） |

---

## 主要改动与文件定位（source 层，相对干净 1.5.2 源码）

核心是在 i18n 管线里 **新增一条真正的 `zh-TW` / `Locale::ZhTw` 路径**，并把字形范围改为完整字形以渲染繁体字：

1. **`include/cabbird/i18n.hpp`** — `LanguagePreference` 与 `Locale` 枚举各加入 `ZhTw`。
2. **`src/i18n/i18n.cpp`** — 解析 `"zh-TW"` → `ZhTw`；`auto` 时侦测 Windows 地区 `zh-TW` / `zh-HK` / `zh-MO` / `zh-Hant` → `Locale::ZhTw`；`LocaleName()` / `PreferenceName()` 输出 `"zh-TW"`。
3. **`src/ui/platform_settings.cpp`** — 设定读写 `zh-TW`、校验讯息补上 `zh-TW`。
4. **`apps/launcher/main.cpp`** — 启动器语言切换加入「繁体中文」选项；忙碌态 `disabled_mask` 由 `0x7` → `0xF`（多一格）。
5. **`src/ui/platform_host.cpp`** — 游戏内设定「界面语言」下拉由 3 项 → 4 项，加入 `zh-TW`。
6. **`include/cabbird/i18n_messages.inc`** — 新增讯息 `SettingsTraditionalChinese`（`settings.option.traditional_chinese`）。
7. **`locales/host/en-US.json`、`locales/host/zh-CN.json`** — 新增 `settings.option.traditional_chinese` 标签。
8. **`src/ui/cabbird_ui_theme.cpp`** — 字形范围 `GetGlyphRangesChineseSimplifiedCommon()` → `GetGlyphRangesChineseFull()`（渲染繁体字形）。

套用 patch 到干净 1.5.2 源码树：

```bash
# 在干净 1.5.2 源码树根目录
git apply patches/Cabbird-1.5.2-TW-i18n-繁中化.patch
# 或
patch -p1 < patches/Cabbird-1.5.2-TW-i18n-繁中化.patch
```

---

## 不在本仓库（打包阶段以脚本处理）

依「**只放源码**」原则，以下属于打包 / 发布环节，用脚本（OpenCC `s2twp` + 二进制 patch）处理，**不随源码进本仓库**：

- `locales/host/zh-TW.json`（由 `zh-CN.json` OpenCC 转繁生成）与各处繁体字面文字；
- `cabbird.ini` `[Platform] Language=zh-TW`；
- `CabbirdLauncher.exe` 的更新提示抑制（1.5.2 原生版本号已高于上游公开发布，本次无需 binary patch；发布版亦不含 `CabbirdLauncher.json`）；
- 34 个插件（29 内置 + 5 社群）的繁体 locale 与 dll binary patch、以及整合打包（本版 **RouteCapture** 内置基准 0.3.11、独立线已对齐 Azur **0.4.2-test**，**DamageReplay**〔伤害重放〕升 1.2.1，RarityScan / MapMarkers 升 1.4.0、HomeInventory 升 1.2.0 等）。

> 完整、开箱即用的整合包（含 34 插件）为另行发布的 **Cabbird-TC-1.5.2** 成品，不在本源码仓库内。

---

## 编译

编译方式见上游说明（`cabbird-1.5.2-tw-src/README.md`）。本整合在 VS / CMake preset `windows-vs2026` 下编译通过，核心产物见 `prebuilt/`。

---

## 许可与归属

- 许可：**AGPL-3.0-only**，与上游一致。
- 基于 [Cabbird Team — CabbirdAP/Cabbird](https://github.com/CabbirdAP/Cabbird)，上游 `LICENSE` / `NOTICE` 原样保留。
- 本仓库仅为繁体中文（台服）本地化衍生，不隶属于、也不代表上游 Cabbird Team。
