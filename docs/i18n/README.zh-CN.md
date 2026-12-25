# dynfetch

[English](../../README.md) · [فارسی](README.fa.md) · [Español](README.es.md) · **简体中文** · [Deutsch](README.de.md) · [Русский](README.ru.md)

[![License: GPL v2](https://img.shields.io/github/license/BDadmehr0/dynfetch)](../../LICENSE)
[![Build](https://img.shields.io/github/actions/workflow/status/BDadmehr0/dynfetch/ci.yml?branch=main&label=build)](https://github.com/BDadmehr0/dynfetch/actions)
[![Top language](https://img.shields.io/github/languages/top/BDadmehr0/dynfetch?logo=c&label=C)](https://github.com/BDadmehr0/dynfetch)
[![Issues](https://img.shields.io/github/issues/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/issues)
[![Stars](https://img.shields.io/github/stars/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/stargazers)
[![Last commit](https://img.shields.io/github/last-commit/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/commits)

**dynfetch** 是一个用 C 编写的、[fastfetch](https://github.com/fastfetch-cli/fastfetch)/[neofetch](https://github.com/dylanaraps/neofetch) 风格的 **Linux 系统信息展示工具** —— 有一处不同：它不使用静态 logo 或图片，而是在常见的键值信息列表旁渲染一个**会动的 ASCII logo**。

没有图片协议，没有 sixel，没有 kitty graphics，也没有 chafa —— 只有一个无依赖的小巧 C 程序，在你的终端里播放流畅的 ASCII 动画。目前内置的动画是一个旋转的线框**立方体**，你也可以用简单的文本格式导入自己的逐帧 ASCII 动画。

<picture>
  <img src="../../docs/demo.gif" alt="dynfetch 演示：旋转的 ASCII 立方体与 Linux 系统信息同屏显示" width="720">
</picture>

<a id="features"></a>
## 特性

- **动态 ASCII logo** —— 内置旋转立方体，以可配置的帧率实时渲染（默认 15 fps，每圈约 6 秒）
- **导入自己的动画** —— 纯文本帧文件（用 `---` 分隔），可选 `fps`、`ramp`（由暗到亮的字符梯度）和 `colors` 指令；可直接复制的模板在 [`animations/template.anim`](../../animations/template.anim)
- **与 fastfetch 兼容的选项体系** —— `--structure`、`--color-keys`、`--key-width`、`--percent-type`、`--bar-*`、`--size-*`、`--json`、`--gen-config`、`--list-*`、`--stat`、`--pipe`、旋转相关选项等（完整表格见下）
- **21 个信息模块** —— title、separator、os、host、kernel、uptime、packages、shell、display、de、wm、terminal、cpu、gpu、memory、swap、disk、battery、locale、initsystem、break
- **配置文件与预设** —— 在 `~/.config/dynfetch/config.conf` 中使用逐行配置，另有内置预设（`default`、`minimal`、`neon`）
- **JSON 输出**，便于脚本处理（`--json` / `--format json`）
- **百分比条与颜色** —— fastfetch 风格的 `--percent-type`（数字 / 进度条 / 两者）、阈值颜色、可自定义的进度条字符
- **Nerd Font 键图标** —— `--key-type icon|both` 让键名带图标
- **零依赖** —— 纯 C11 + libc + libm；没有图像库、没有 libchafa，运行时无任何依赖
- **小巧且快速** —— 单个可执行文件，远小于 200 KB；信息直接从 `/proc`、`/sys` 和少数已知文件读取

<a id="toc"></a>
## 目录

- [其他语言](#translations)
- [安装](#installation)
- [快速开始](#quick-start)
- [Logo 与动画](#logos--animations)
  - [内置：立方体](#built-in-cube)
  - [导入自己的动画](#importing-your-own-animation)
  - [动画文件格式](#animation-file-format)
- [配置](#configuration)
  - [配置文件格式](#config-file-format)
  - [预设](#presets)
- [模块与结构](#modules--structure)
- [选项参考](#options-reference)
- [JSON 输出](#json-output)
- [与 fastfetch 的差异](#differences-from-fastfetch)
- [路线图](#roadmap)
- [常见问题](#faq)
- [开发](#development)
- [许可证](#license)

<a id="translations"></a>
## 其他语言

本 README 还有其他语言的版本。如果没有你的语言，欢迎补充 —— 详见[翻译指南](README.md)。

<a id="installation"></a>
## 安装

<a id="build-from-source"></a>
### 从源码编译

dynfetch 只需要一个 C 编译器和 `make`：

```bash
git clone https://github.com/BDadmehr0/dynfetch.git
cd dynfetch
make
sudo make install     # installs to /usr/local/bin + shared data
```

或者使用 CMake：

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

检查编译结果：

```bash
dynfetch --version
dynfetch --pipe        # one static frame, no colors — works in scripts
```

<a id="run-without-installing"></a>
### 免安装直接运行

```bash
make
./dynfetch             # animations load from ./animations/ automatically
```

> **发行版软件包：** dynfetch 尚未打包 —— 目前推荐的安装方式是自行编译。打包工作（AUR、deb、rpm……）已在[路线图](#roadmap)中。

<a id="quick-start"></a>
## 快速开始

```bash
dynfetch                                  # animated cube + full info list
dynfetch --logo-type none                 # info only, no logo
dynfetch -s title:separator:os:kernel:cpu:memory:disk:break   # custom modules
dynfetch --pipe                           # single static frame, no ANSI (scripts)
dynfetch --json                           # machine-readable output
dynfetch --file my-animation.anim         # play your own ASCII animation
dynfetch -c neon                          # load a preset
dynfetch --gen-config > ~/.config/dynfetch/config.conf
```

把它加进 shell 启动文件，就像给终端装了一个实时系统监视器：

```bash
# ~/.bashrc, ~/.zshrc, ...
dynfetch
```

按 <kbd>Ctrl</kbd>+<kbd>C</kbd> 停止动画（光标与自动换行设置会被恢复）。

<a id="logos--animations"></a>
## Logo 与动画

dynfetch **只渲染动态 ASCII 艺术**。静态 logo 与图片 logo 有意不在项目范围内 —— 这正是本项目的核心。

<a id="built-in-cube"></a>
### 内置：立方体

默认 logo 是一个旋转的线框立方体：

```bash
dynfetch --logo cube                        # default
dynfetch --logo-spin-speed-per-round 4      # one revolution per 4 seconds
dynfetch --logo-spin-tilt 45                # camera tilt in degrees
dynfetch --logo-spin-angle 90               # start angle of the first frame
dynfetch --logo-spin-speed-per-frame 5      # fixed degrees per frame (frame-based)
dynfetch --logo-width 40 --logo-height 20   # animation canvas size
dynfetch --logo-color-1 dark_gray --logo-color-2 light_cyan
dynfetch --color "90;96"                    # shorthand for logo colors 1;2
dynfetch --logo none                        # disable the logo
```

<a id="importing-your-own-animation"></a>
### 导入自己的动画

复制模板并修改帧内容：

```bash
cp animations/template.anim ~/.config/dynfetch/animations/bounce.anim
$EDITOR ~/.config/dynfetch/animations/bounce.anim
dynfetch --logo bounce            # select it by name
# or directly:
dynfetch --file bounce.anim
dynfetch --logo-import bounce.anim          # alias of --file
dynfetch --file-raw bounce.anim             # ignore header directives
dynfetch --logo-type file --logo bounce.anim
```

具名动画会在数据路径中搜索（参见 `dynfetch --list-data-paths`）：

1. `$DYNFETCH_ANIM_DIR`
2. `~/.config/dynfetch/animations/`
3. `./animations/`（当前目录）
4. `/usr/local/share/dynfetch/animations/`
5. `/usr/share/dynfetch/animations/`

`make install` 会把模板安装到共享目录，因此可以在系统范围内按名称使用。

<a id="animation-file-format"></a>
### 动画文件格式

动画文件是纯 UTF-8 文本。**帧之间用只含 `---` 的一行分隔**：

```
# name: bounce            (optional - defaults to the file name)
# fps: 20                 (optional - default frame rate of this file)
# ramp: " .:-=+*#%@"      (optional - character -> color level ramp)
# colors: 90;97;208;212   (optional - color level 1..9)

---
frame 1 ... (any width/height)
---
frame 2 ... (frames may have different sizes - dynfetch pads them)
```

| 规则 | 说明 |
|:--|:--|
| 头部 | **第一个 `---` 之前**以 `#` 开头的行是指令/注释 |
| `name:` | 动画名称（含空格时请加引号） |
| `fps:` | 本文件的默认帧率；可被 `--fps` / `--dynamic-interval` 覆盖 |
| `ramp:` | 由暗到亮排列的 ASCII 字符；每个字符对应一个颜色层级。未指定 `colors` 时，层级按 256 色灰阶渲染（非常适合 ASCII 艺术） |
| `colors:` | 最多 9 种颜色，用 `;` 分隔（`90;97`、`cyan;magenta`、`"#39e639;#e6f239"`）。命令行 `--logo-color-N` 优先于文件 |
| 帧内的 `#` | 普通字符 —— 只有头部会解析指令 |
| `---` | 帧分隔符；没有 `---` 的文件就是单帧 |
| 尺寸 | 帧会补齐到最大帧（若设置了 `--logo-width/height` 则裁剪/补齐到该尺寸） |
| 限制 | 最多 512 帧，每个文件 ≤ 1 MiB，每帧 ≤ 400×200 |

带注释的可用示例见 [`animations/template.anim`](../../animations/template.anim)。

<a id="configuration"></a>
## 配置

如果存在配置文件，dynfetch 会按以下顺序自动加载（第一个找到的生效 —— 参见 `dynfetch --list-config-paths`）：

1. `$DYNFETCH_CONFIG`
2. `$XDG_CONFIG_HOME/dynfetch/config.conf`（默认：`~/.config/dynfetch/config.conf`）
3. `/etc/dynfetch/config.conf`

用当前设置生成一份配置：

```bash
dynfetch --gen-config                                  # print to stdout
dynfetch --gen-config ~/.config/dynfetch/config.conf   # write it
```

加载指定的配置或预设，或完全关闭配置加载：

```bash
dynfetch -c presets/neon.conf        # path
dynfetch -c neon                     # preset name (see --list-presets)
dynfetch -c -                        # read config from stdin
dynfetch --config none               # no config at all
```

<a id="config-file-format"></a>
### 配置文件格式

每行一个选项 —— **名称与命令行选项相同，只是不带 `--`**（`colorKeys` ≡ `--color-keys`，`logoType` ≡ `--logo-type`）。`#` 开始注释；含空格或以 `#` 开头的值请加引号：

```
# dynfetch configuration
logo              cube
fps               20
structure         title:separator:os:host:kernel:cpu:memory:disk:break
colorKeys         cyan
colorOutput       "#ff8800"
separator         ": "
percentType       3
hideCursor        true
```

无论顺序如何，命令行选项始终覆盖配置文件。

<a id="presets"></a>
### 预设

内置预设在 [`presets/`](../../presets) 中，安装后会放到 `share/dynfetch/presets`：

| 预设 | 作用 |
|:--|:--|
| `default` | 用内置默认值记录所有常用选项 |
| `minimal` | 只保留必要项：os、kernel、uptime、cpu、memory、disk |
| `neon` | logo 配色、Nerd Font 图标、百分比进度条、彩色键名 |

```bash
dynfetch -c neon
```

<a id="modules--structure"></a>
## 模块与结构

信息列表是一个由模块键组成的有序**结构**（fastfetch 风格）：

```bash
dynfetch --print-structure                       # the default order
dynfetch --list-modules                          # all keys + descriptions
dynfetch -s title:separator:os:host:kernel:uptime:cpu:memory:disk:break
dynfetch --structure-disabled gpu:swap:battery   # remove modules from the default
```

| 键 | 输出 |
|:--|:--|
| `title` | `user@host` |
| `separator` | 标题下方的水平线（宽度与 logo 相同） |
| `os` | 发行版名称（来自 `/etc/os-release` 的 `PRETTY_NAME`） |
| `host` | DMI 产品名 + 主机名 |
| `kernel` | 内核版本 |
| `uptime` | 开机时长（`1 hour, 23 minutes`，加 `--duration-abbreviation` → `1h 23m`） |
| `packages` | 各包管理器安装的包数量（`283 (dpkg)`、pacman、rpm、xbps、apk、flatpak、snap） |
| `shell` | `$SHELL` + 版本（`bash 5.2.15`） |
| `display` | 显示器分辨率（xrandr，退回到 DRM sysfs） |
| `de` | 桌面环境（`XDG_CURRENT_DESKTOP`） |
| `wm` | 窗口管理器（进程扫描 + XDG 会话） |
| `terminal` | 终端模拟器（父进程链 + 环境变量） |
| `cpu` | 型号、核心数、最大频率 |
| `gpu` | GPU 型号（通过 `lspci`） |
| `memory` | 已用 / 总量 + 百分比（带颜色，可选进度条） |
| `swap` | swap 使用情况（没有 swap 时隐藏） |
| `disk` | 每个物理挂载点：`(/) 412.50 GiB / 953.87 GiB (42%)` |
| `battery` | 电量 + 充电状态 |
| `locale` | `LC_ALL` / `LC_CTYPE` / `LANG` |
| `initsystem` | PID 1（`systemd`、`OpenRC`、`runit`……） |
| `break` | 空行 |

数据不可用的模块（没有电池、没有 GPU、无显示器……）会直接从输出中省略 —— 与 fastfetch 一致。

<a id="options-reference"></a>
## 选项参考

dynfetch 沿用了 fastfetch 的通用选项体系（Informative / Config / Logo / Display）。查看详情可运行：

```bash
dynfetch --help                # full help
dynfetch --help <option>       # details for one option (e.g. --help logo-type)
dynfetch --help logo           # all logo options
dynfetch --help display        # all display options
dynfetch --help colors         # available color names
dynfetch --help animation      # animation import format
dynfetch --help config         # config file format
dynfetch --help modules        # structure modules
dynfetch --help markdown       # this table as Markdown
```

<a id="informative"></a>
### Informative（信息类）

| 选项 | 参数 | 默认值 | 说明 |
|:--|:--|:--|:--|
| `--help` | `[topic]` | — | 显示本帮助，或 <topic> 的详细帮助 |
| `--version` | — | — | 输出版本信息 |
| `--list-config-paths` | — | — | 列出配置文件的搜索路径 |
| `--list-data-paths` | — | — | 列出搜索动画文件的目录 |
| `--list-logos` | — | — | 列出可用的 logo 名称 |
| `--list-modules` | — | — | 列出可用的结构模块 |
| `--list-presets` | — | — | 列出可用的配置预设 |
| `--list-features` | — | — | 列出编译 dynfetch 时启用的特性 |
| `--print-logos` | — | — | 打印所有内置 logo |
| `--print-structure` | — | — | 打印默认结构 |
| `--format` | `<format>` | `default` | 设置输出格式 |
| `--json` | `[bool]` | `false` | `--format json` 的简写 |
| `--dynamic-interval` | `<ms>` | `0` | 设置动画帧间隔（毫秒）<br/>_0 表示使用 --fps；正数表示以固定间隔播放动画_ |
| `--watch` | `[sec]` | `0` | 播放动画时每隔 <sec> 秒重新检测系统信息<br/>_不指定数值时默认为 1 秒_ |

<a id="config"></a>
### Config（配置类）

| 选项 | 参数 | 默认值 | 说明 |
|:--|:--|:--|:--|
| `--config` | `<path>` | — | 指定要加载的配置文件或预设<br/>_按 --list-config-paths 的顺序搜索。用 "-" 从标准输入读取，用 "none" 关闭配置加载_ |
| `--gen-config` | `[path]` | — | 把当前配置写入 <path>（或标准输出）<br/>_非交互：写出 dynfetch 当前实际使用的选项_ |

<a id="logo"></a>
### Logo（logo 类）

| 选项 | 参数 | 默认值 | 说明 |
|:--|:--|:--|:--|
| `--logo` | `<logo>` | — | 设置 logo 来源：内置名称、动画文件或 "none"<br/>_用 "dynfetch --list-logos" 查看可用名称_ |
| `--logo-type` | `<type>` | `auto` | 设置 `--logo` 所指 logo 的类型<br/>_图片类型（sixel、kitty、iterm、chafa 等）有意不支持 —— dynfetch 只渲染动态 ASCII_ |
| `--logo-width` | `<num>` | `0` | 设置 logo 宽度（字符数）<br/>_0 = 自然尺寸；对 --logo cube 而言是动画画布宽度_ |
| `--logo-height` | `<num>` | `0` | 设置 logo 高度（字符数）<br/>_0 = 自然尺寸；对 --logo cube 而言是动画画布高度_ |
| `--logo-preserve-aspect-ratio` | `[bool]` | `true` | 为兼容 fastfetch 而接受<br/>_艺术内容从不缩放：帧会按 --logo-width/--logo-height 裁剪或补齐_ |
| `--logo-color-1-9` | `<color>` | `1: light_black, 2: light_white` | 设置动画使用的颜色 <n>（1-9）<br/>_logo 的层级会映射到这些颜色；导入的动画可定义自己的字符梯度_ |
| `--logo-padding` | `<num>` | `0` | 设置 logo 左右两侧的内边距 |
| `--logo-padding-left` | `<num>` | `0` | 设置 logo 左侧内边距 |
| `--logo-padding-right` | `<num>` | `0` | 设置 logo 右侧内边距 |
| `--logo-padding-top` | `<num>` | `0` | 设置 logo 顶部内边距 |
| `--logo-padding-bottom` | `<num>` | `0` | 设置 logo 底部内边距 |
| `--logo-print-remaining` | `[bool]` | `true` | 当 logo 比模块列表更高时，打印剩余的 logo 行 |
| `--logo-position` | `<pos>` | `auto` | 设置 logo 的显示位置<br/>_"auto" 在终端足够宽时选左侧，否则置于上方_ |
| `--logo-animation-frame` | `<num>` | `0` | 把动画第 <num> 帧作为静态画面渲染后退出<br/>_0 播放动画；1 或更大则渲染该帧为静态画面（兼容 fastfetch）_ |
| `--logo-spin-speed-per-round` | `<sec>` | `6` | 设置立方体旋转一圈所需秒数<br/>_基于时钟计算，因此刷新变慢时旋转角度会更大，而不是变慢_ |
| `--logo-spin-speed-per-frame` | `<deg>` | `0` | 设置每帧旋转的角度<br/>_仅当未显式指定 --logo-spin-speed-per-round 时生效_ |
| `--logo-spin-tilt` | `<deg>` | `30` | 设置立方体的相机倾角（度） |
| `--logo-spin-angle` | `<deg>` | `0` | 设置首帧的旋转角度（度）<br/>_360 与 0 相同_ |
| `--file` | `<path>` | — | `--logo-type file --logo <path>` 的简写<br/>_加载动画文件 —— 参见 "dynfetch --help animation"_ |
| `--file-raw` | `<path>` | — | 与 --file 相同，但忽略文件头部的指令 |
| `--hide-logo` | `[bool]` | `false` | `--logo-type none` 的简写 |
| `--fps` | `<fps>` | `15` | 设置动画帧率<br/>_0 只渲染一帧静态画面；--dynamic-interval 会覆盖此设置_ |

<a id="display"></a>
### Display（显示类）

| 选项 | 参数 | 默认值 | 说明 |
|:--|:--|:--|:--|
| `--structure` | `<keys>` | — | 设置 fetch 的结构<br/>_用冒号或分号分隔的模块键列表；参见 "dynfetch --list-modules"_ |
| `--structure-disabled` | `<keys>` | — | 在结构中禁用指定模块<br/>_用冒号或分号分隔的模块键列表_ |
| `--stat` | `[bool]` | `false` | 显示各模块的执行耗时（毫秒） |
| `--pipe` | `[bool]` | `auto` | 关闭颜色与动画<br/>_根据 isatty(1) 自动判断；--pipe false 可在管道中强制彩色_ |
| `--color` | `<colors>` | — | 设置 logo 颜色（分号分隔的列表）<br/>_即 --logo-color-1 ... --logo-color-9 的别名_ |
| `--color-keys` | `<color>` | `default` | 设置键名的颜色<br/>_可用颜色见 "dynfetch --help colors"_ |
| `--color-title` | `<color>` | `default` | 设置标题的颜色<br/>_可用颜色见 "dynfetch --help colors"_ |
| `--color-output` | `<color>` | `default` | 设置模块输出的颜色<br/>_可用颜色见 "dynfetch --help colors"_ |
| `--color-separator` | `<color>` | `default` | 设置键值分隔符的颜色<br/>_可用颜色见 "dynfetch --help colors"_ |
| `--duration-abbreviation` | `[bool]` | `false` | 缩写时长（用 "1h 2m" 代替 "1 hour, 2 mins"） |
| `--duration-space-before-unit` | `<mode>` | `default` | 指定时长数值与单位之间是否加空格 |
| `--key-width` | `<num>` | `0` | 把键名宽度对齐到 <num> 个字符<br/>_0 = 自动（结构中较宽的键名）_ |
| `--key-padding-left` | `<num>` | `0` | 设置键名的左侧内边距 |
| `--key-type` | `<type>` | `string` | 指定文本键名前是否显示图标<br/>_取值：none \| string \| icon \| both \| both-0 ... both-4（图标需要 Nerd Font）_ |
| `--bright-color` | `[bool]` | `true` | 以高亮颜色打印键名、标题和 logo |
| `--separator` | `<str>` | `": "` | 设置键与值之间的分隔符 |
| `--show-errors` | `[bool]` | `false` | 发生错误时打印出来 |
| `--disable-linewrap` | `[bool]` | `true` | 指定执行期间是否关闭自动换行 |
| `--hide-cursor` | `[bool]` | `true` | 指定执行期间是否隐藏光标<br/>_dynfetch 默认隐藏，因为 logo 在动；fastfetch 默认为不隐藏_ |
| `--percent-type` | `<num>` | `9` | 设置百分比输出样式<br/>_1 = 数字，2 = 彩色进度条，3 = 两者，6 = 仅进度条，9 = 彩色数字，10 = 单色进度条_ |
| `--percent-ndigits` | `<num>` | `0` | 设置百分比保留的小数位数 |
| `--percent-color-green` | `<color>` | `green` | 设置百分比进度条与数字处于绿色状态时的颜色 |
| `--percent-color-yellow` | `<color>` | `light_yellow` | 设置百分比进度条与数字处于黄色状态时的颜色 |
| `--percent-color-red` | `<color>` | `light_red` | 设置百分比进度条与数字处于红色状态时的颜色 |
| `--percent-space-before-unit` | `<mode>` | `default` | 指定百分号前是否加空格 |
| `--percent-width` | `<num>` | `0` | 设置百分比数字宽度（字符数）<br/>_该选项只影响数字，不影响进度条_ |
| `--bar-char-elapsed` | `<str>` | `■` | 设置百分比进度条中已完成部分的字符 |
| `--bar-char-total` | `<str>` | `-` | 设置百分比进度条中总量部分的字符 |
| `--bar-border-left` | `<string>` | `"[ "` | 设置百分比进度条左边框的字符串 |
| `--bar-border-right` | `<string>` | `" ]"` | 设置百分比进度条右边框的字符串 |
| `--bar-color-elapsed` | `<color>` | `auto` | 设置进度条已完成部分的颜色<br/>_默认根据 percent-color-{green,yellow,red} 自动选择_ |
| `--bar-color-total` | `<color>` | `light_white` | 设置进度条总量部分的颜色 |
| `--bar-color-border` | `<color>` | `light_white` | 设置百分比进度条边框的颜色 |
| `--bar-width` | `<num>` | `10` | 设置百分比进度条宽度（字符数） |
| `--no-buffer` | `[bool]` | `false` | 指定是否关闭标准输出的缓冲 |
| `--size-ndigits` | `<num>` | `2` | 设置容量数值保留的小数位数 |
| `--size-binary-prefix` | `<prefix>` | `IEC` | 设置容量格式化使用的二进制前缀体系<br/>_IEC：1024 字节 = 1 KiB，SI：1000 字节 = 1 kB，JEDEC：1024 字节 = 1 KB_ |
| `--size-max-prefix` | `<unit>` | `YiB` | 设置容量格式化使用的最大二进制前缀<br/>_B、kB/KiB、MB/MiB、GB/GiB、TB/TiB、PB/PiB、EB/EiB、ZB/ZiB、YB/YiB_ |
| `--size-space-before-unit` | `<mode>` | `default` | 指定容量数值与单位之间是否加空格 |
| `--freq-ndigits` | `<num>` | `2` | 设置频率数值保留的小数位数 |
| `--freq-space-before-unit` | `<mode>` | `default` | 指定频率数值与单位之间是否加空格 |
| `--detect-version` | `[bool]` | `true` | 指定是否检测并显示 shell 等程序的版本 |

<a id="development-options"></a>
### Development（开发类）

| 选项 | 参数 | 默认值 | 说明 |
|:--|:--|:--|:--|
| `--dump-frames` | `<dir>` | — | 把渲染后的动画帧以 ANSI 文本文件写入 <dir><br/>_scripts/make-demo-gif.py 用它录制演示 GIF_ |
| `--dump-count` | `<num>` | `60` | 设置 --dump-frames 输出的帧数 |

<a id="json-output"></a>
## JSON 输出

```bash
dynfetch --json
dynfetch --format json -s os:cpu:memory
```

```json
[
  {"type": "title", "result": {"data": "user@host"}},
  {"type": "os", "result": {"data": "Debian GNU/Linux 12 (bookworm)"}},
  {"type": "cpu", "result": {"data": "Intel(R) Xeon(R) Processor @ 2.60GHz (2)"}},
  {"type": "memory", "result": {"data": "262.08 MiB / 3.85 GiB (7%)"}}
]
```

JSON 模式不会播放动画，也不会输出颜色，因此可以安全地通过管道交给 `jq`。

<a id="differences-from-fastfetch"></a>
## 与 fastfetch 的差异

dynfetch 希望让 fastfetch 用户感到熟悉：

| | dynfetch | fastfetch |
|:--|:--|:--|
| 语言 | C11，仅 libc | C11 |
| Logo | **仅动态 ASCII**（内置立方体 + 导入的 `.anim` 文件） | 静态 ASCII 艺术，**以及**图片（sixel/kitty/iterm/chafa） |
| 信息模块 | 21 个常用模块 | 100+ 个模块 |
| 配置 | 逐行 `config.conf` + 预设 | JSONC |
| 选项名称 | 沿用 fastfetch（`--structure`、`--color-keys`、`--percent-type`……） | — |
| 平台 | Linux（在 x86-64 上测试） | Linux、BSD、macOS、Windows、Android…… |

有意**不支持**（无论出于设计还是尚未实现）：

- 图片 logo 后端：`--sixel`、`--kitty`、`--iterm`、`--chafa`、`--file` 的*图片*、`--raw`、`--data`、`--command-raw`、`--logo-cache` —— dynfetch 完全不支持图片
- 模块格式字符串（`--os-format …`）、`--key-language`、Windows/WMI 选项（`--wmi-timeout`、`--ds-force-drm`）、`--thread`
- `--freq-*` / `--temp-*` / `--fraction-*` 选项（目前还没有对应模块）
- `--gen-config` 是非交互的（fastfetch 会在终端里打开界面）

表格中其余选项均按文档工作；遇到未知选项会给出明确错误，而不是静默忽略。

<a id="roadmap"></a>
## 路线图

- [ ] 更多内置动画（plasma、matrix、snake、oscilloscope……）
- [ ] 更多模块：fonts、theme、本地 IP、GPU 温度、媒体播放器
- [ ] 发行版软件包（AUR、deb、rpm、Alpine）
- [ ] `man dynfetch` 手册页 + shell 补全（bash/zsh/fish）
- [ ] 模块格式字符串（`--cpu-format`）
- [ ] Wayland 原生显示检测
- [ ] wiki 中的预设画廊

<a id="faq"></a>
## 常见问题

### 问：为什么没有图片？我想在终端里显示 Arch 的 PNG logo。

这正是 dynfetch 有意做出的取舍：不用图片协议，就没有 libchafa、没有 kitty/iterm/sixel 检测、没有字号启发式 —— 只有一个小的 C 程序和流畅的 ASCII 帧。需要图片 logo 就用 fastfetch；想看*动态效果*，就用 dynfetch。

### 问：我的配置文件在哪？

dynfetch 不会自动创建配置文件。运行 `dynfetch --gen-config` 写出当前设置，或复制 [`presets/default.conf`](../../presets/default.conf)。搜索顺序：`dynfetch --list-config-paths`。

### 问：怎么做自己的动画？

复制 [`animations/template.anim`](../../animations/template.anim)，修改 `---` 分隔符之间的帧，然后运行 `dynfetch --file my.anim`。用 `# ramp:` 行可以让 ASCII 明暗自动上色。参见[动画文件格式](#animation-file-format)。

### 问：dynfetch 显示成黑白 / 破坏了我的提示符（p10k instant prompt）。

你的终端环境在 dynfetch 运行前就已经初始化了。请把 `dynfetch` 放在 rc 文件中提示符框架*之前*，或使用 `NO_COLOR=1 dynfetch` / `dynfetch --pipe` 获得纯文本输出。dynfetch 遵循 [`NO_COLOR`](https://no-color.org/) 约定。

### 问：可以在脚本里使用吗？

可以：`dynfetch --pipe` 打印一帧静态、无颜色的输出后退出；`dynfetch --json` 输出机器可读的数据。两者都是非交互的，可安全用于管道。

### 问：演示 GIF 是怎么录的？

```bash
./dynfetch --dump-frames frames --dump-count 90
python3 scripts/make-demo-gif.py frames docs/demo.gif
```

（`--dump-frames` 把实际渲染的帧写成 ANSI 文本文件；脚本用 Pillow 把它们渲染成图片。）

### 问：fastfetch 能显示本地 IP / 天气 / 媒体信息 —— 为什么 dynfetch 不行？

这些模块尚未实现 —— 参见[路线图](#roadmap)。模块系统的设计目标就是：新增一个探测器只需在 `src/info.c` 里写大约 30 行。

<a id="development"></a>
## 开发

```bash
make            # build (cc -O2 -std=gnu11 -Wall -Wextra)
make test       # smoke tests (tests/smoke.sh)
make install    # PREFIX=/usr/local
```

项目结构：

```
src/
  main.c        entry point + animation loop
  options.c     option table, CLI + config parsing, help
  logo.c        cube renderer + animation file importer
  info.c        system information modules
  display.c     layout (logo next to info list), JSON output
  color.c       color names / 256-color / truecolor parsing
  util.c        shared helpers (formatting, process spawning, …)
animations/      import template (shipped with `make install`)
presets/         example configs
tests/smoke.sh   CLI/config/import smoke tests
scripts/         demo GIF recorder
```

欢迎贡献 —— 通过 [GitHub Issues](https://github.com/BDadmehr0/dynfetch/issues) 提交 bug 报告和 PR。

<a id="license"></a>
## 许可证

[GPL-2.0](../../LICENSE) —— 与 fastfetch、neofetch 相同的许可证。

dynfetch 受 [fastfetch](https://github.com/fastfetch-cli/fastfetch)（选项命名、模块结构、配置哲学）和 [neofetch](https://github.com/dylanaraps/neofetch)（fetch 这一类型）启发。感谢它们的作者与贡献者。

---

**关键词：** dynfetch, animated fetch, ASCII animation, system information, system info, fastfetch alternative, neofetch alternative, Linux fetch tool, terminal fetch, C program, command line, sysinfo, cube animation, ASCII art, dotfiles, shell prompt, CLI tool, GNU/Linux
