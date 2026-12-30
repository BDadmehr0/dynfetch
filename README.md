# dynfetch

[![License: GPL v2](https://img.shields.io/github/license/BDadmehr0/dynfetch)](LICENSE)
[![Build](https://img.shields.io/github/actions/workflow/status/BDadmehr0/dynfetch/ci.yml?branch=main&label=build)](https://github.com/BDadmehr0/dynfetch/actions)
[![Top language](https://img.shields.io/github/languages/top/BDadmehr0/dynfetch?logo=c&label=C)](https://github.com/BDadmehr0/dynfetch)
[![Issues](https://img.shields.io/github/issues/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/issues)
[![Stars](https://img.shields.io/github/stars/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/stargazers)
[![Last commit](https://img.shields.io/github/last-commit/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/commits)

**English** · [فارسی](docs/i18n/README.fa.md) · [Español](docs/i18n/README.es.md) · [简体中文](docs/i18n/README.zh-CN.md) · [Deutsch](docs/i18n/README.de.md) · [Русский](docs/i18n/README.ru.md)

**dynfetch** is a [fastfetch](https://github.com/fastfetch-cli/fastfetch)/[neofetch](https://github.com/dylanaraps/neofetch)-style **system information fetch for Linux**, written in C — with one twist: instead of a static logo or an image, it renders an **animated ASCII logo** next to the usual key/value info list.

No image protocols, no sixel, no kitty graphics, no chafa — just a tiny, dependency-free C binary that plays smooth ASCII animations in your terminal. The current built-in animation is a rotating wireframe **cube**, and you can import your own frame-based ASCII animations with a simple text format.

<picture>
  <img src="docs/demo.gif" alt="dynfetch demo: animated ASCII cube next to Linux system information" width="720">
</picture>

## Translations

- [فارسی](docs/i18n/README.fa.md)
- [Español](docs/i18n/README.es.md)
- [简体中文](docs/i18n/README.zh-CN.md)
- [Deutsch](docs/i18n/README.de.md)
- [Русский](docs/i18n/README.ru.md)

Translations may lag behind the English README. Want your language here? See the [translation guide](docs/i18n/README.md) — non-English users find the project through these pages.

## Features

- **Animated ASCII logo** — built-in rotating cube, rendered live at a configurable FPS (default: 15 fps, ~6 s per revolution)
- **Import your own animations** — plain-text frame files (`---` separated), with optional `fps`, `ramp` (dark→bright character ramp) and `colors` directives; a ready-to-copy template ships in [`animations/template.anim`](animations/template.anim)
- **fastfetch-compatible option surface** — `--structure`, `--color-keys`, `--key-width`, `--percent-type`, `--bar-*`, `--size-*`, `--json`, `--gen-config`, `--list-*`, `--stat`, `--pipe`, spin options and more (full table below)
- **21 info modules** — title, separator, os, host, kernel, uptime, packages, shell, display, de, wm, terminal, cpu, gpu, memory, swap, disk, battery, locale, initsystem, break
- **Config files & presets** — line-based config in `~/.config/dynfetch/config.conf`, plus bundled presets (`default`, `minimal`, `neon`)
- **JSON output** for scripting (`--json` / `--format json`)
- **Percentage bars & colors** — fastfetch-style `--percent-type` (number / bar / both), threshold colors, customizable bar glyphs
- **Nerd Font key icons** — `--key-type icon|both` for icon-prefixed keys
- **Zero dependencies** — plain C11 + libc + libm; no image libraries, no libchafa, no runtime requirements
- **Small & fast** — single binary, well under 200 KB, information detected directly from `/proc`, `/sys` and a handful of well-known files

## Table of contents

- [Translations](#translations)
- [Features](#features)
- [Installation](#installation)
- [Quick start](#quick-start)
- [Logos & animations](#logos--animations)
  - [Built-in: cube](#built-in-cube)
  - [Importing your own animation](#importing-your-own-animation)
  - [Animation file format](#animation-file-format)
- [Configuration](#configuration)
  - [Config file format](#config-file-format)
  - [Presets](#presets)
- [Modules & structure](#modules--structure)
- [Options reference](#options-reference)
- [JSON output](#json-output)
- [Differences from fastfetch](#differences-from-fastfetch)
- [Roadmap](#roadmap)
- [FAQ](#faq)
- [Development](#development)
- [License](#license)

## Installation

### Build from source

dynfetch needs nothing but a C compiler and `make`:

```bash
git clone https://github.com/BDadmehr0/dynfetch.git
cd dynfetch
make
sudo make install     # installs to /usr/local/bin + shared data
```

Or with CMake:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

Check the build:

```bash
dynfetch --version
dynfetch --pipe        # one static frame, no colors — works in scripts
```

### Run without installing

```bash
make
./dynfetch             # animations load from ./animations/ automatically
```

> **Distro packages:** dynfetch is not packaged yet — building from source is currently the supported way to install it. Packaging (AUR, deb, rpm, …) is on the [roadmap](#roadmap).

## Quick start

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

Add it to your shell startup for a live system monitor feel:

```bash
# ~/.bashrc, ~/.zshrc, ...
dynfetch
```

Press <kbd>Ctrl</kbd>+<kbd>C</kbd> to stop the animation (the cursor and line-wrap settings are restored).

## Logos & animations

dynfetch renders **only animated ASCII art**. Static logos and image logos are intentionally out of scope — that is the whole point of the project.

### Built-in: cube

The default logo is a rotating wireframe cube:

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

### Importing your own animation

Copy the template and edit the frames:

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

Named animations are searched on the data path (see `dynfetch --list-data-paths`):

1. `$DYNFETCH_ANIM_DIR`
2. `~/.config/dynfetch/animations/`
3. `./animations/` (current directory)
4. `/usr/local/share/dynfetch/animations/`
5. `/usr/share/dynfetch/animations/`

`make install` installs the template into the shared directory, so it is available by name system-wide.

### Animation file format

An animation file is plain UTF-8 text. **Frames are separated by a line containing only `---`**:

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

| Rule | Detail |
|:--|:--|
| Header | Lines starting with `#` **before the first `---`** are directives/comments |
| `name:` | Animation name (quoted if it contains spaces) |
| `fps:` | Default frame rate for this file; overridden by `--fps` / `--dynamic-interval` |
| `ramp:` | ASCII characters ordered dark → bright; each character gets its own color level. Without `colors`, levels render as a 256-color gray ramp (great for ASCII art) |
| `colors:` | Up to 9 colors, `;`-separated (`90;97`, `cyan;magenta`, `"#39e639;#e6f239"`). CLI `--logo-color-N` wins over the file |
| `#` inside frames | Ordinary art — only the header parses directives |
| `---` | Frame separator; a file without `---` is a single frame |
| Sizes | Frames are padded to the largest frame (cropped/padded to `--logo-width/height` if set) |
| Limits | ≤ 512 frames, ≤ 1 MiB per file, ≤ 400×200 per frame |

See [`animations/template.anim`](animations/template.anim) for a commented, working example.

## Configuration

dynfetch loads a config file automatically, if one exists, in this order (first found wins — see `dynfetch --list-config-paths`):

1. `$DYNFETCH_CONFIG`
2. `$XDG_CONFIG_HOME/dynfetch/config.conf` (default: `~/.config/dynfetch/config.conf`)
3. `/etc/dynfetch/config.conf`

Generate one from your current settings:

```bash
dynfetch --gen-config                                  # print to stdout
dynfetch --gen-config ~/.config/dynfetch/config.conf   # write it
```

Load an explicit config or preset, or disable config loading:

```bash
dynfetch -c presets/neon.conf        # path
dynfetch -c neon                     # preset name (see --list-presets)
dynfetch -c -                        # read config from stdin
dynfetch --config none               # no config at all
```

### Config file format

One option per line — **the same names as the CLI flags without `--`** (`colorKeys` ≡ `--color-keys`, `logoType` ≡ `--logo-type`). `#` starts a comment; quote values that contain spaces or start with `#`:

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

CLI flags always override the config file, regardless of order.

### Presets

Bundled presets live in [`presets/`](presets) and are installed to `share/dynfetch/presets`:

| Preset | What it does |
|:--|:--|
| `default` | Documents every common option with the built-in defaults |
| `minimal` | Only the essentials: os, kernel, uptime, cpu, memory, disk |
| `neon` | Logo colors, Nerd Font icons, percentage bars, colored keys |

```bash
dynfetch -c neon
```

## Modules & structure

The info list is an ordered **structure** of module keys (fastfetch style):

```bash
dynfetch --print-structure                       # the default order
dynfetch --list-modules                          # all keys + descriptions
dynfetch -s title:separator:os:host:kernel:uptime:cpu:memory:disk:break
dynfetch --structure-disabled gpu:swap:battery   # remove modules from the default
```

| Key | Output |
|:--|:--|
| `title` | `user@host` |
| `separator` | horizontal line under the title (width of the logo) |
| `os` | distribution (`PRETTY_NAME` from `/etc/os-release`) |
| `host` | DMI product name + hostname |
| `kernel` | kernel release |
| `uptime` | time since boot (`1 hour, 23 minutes`, `--duration-abbreviation` → `1h 23m`) |
| `packages` | installed packages per manager (`283 (dpkg)`, pacman, rpm, xbps, apk, flatpak, snap) |
| `shell` | `$SHELL` + version (`bash 5.2.15`) |
| `display` | monitor resolution (xrandr, fallback DRM sysfs) |
| `de` | desktop environment (`XDG_CURRENT_DESKTOP`) |
| `wm` | window manager (process scan + XDG session) |
| `terminal` | terminal emulator (parent process chain + env) |
| `cpu` | model, core count, max frequency |
| `gpu` | GPU model(s) via `lspci` |
| `memory` | used / total + percentage (colored, optional bar) |
| `swap` | swap usage (hidden when no swap) |
| `disk` | every physical mount: `(/) 412.50 GiB / 953.87 GiB (42%)` |
| `battery` | capacity + charge status |
| `locale` | `LC_ALL` / `LC_CTYPE` / `LANG` |
| `initsystem` | PID 1 (`systemd`, `OpenRC`, `runit`, …) |
| `break` | empty line |

Modules whose data is not available (no battery, no GPU, headless display, …) are simply omitted from the output — just like fastfetch.

## Options reference

dynfetch mirrors fastfetch's general option surface (Informative / Config / Logo / Display). Run any of these for details:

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

### Informative

| Option | Argument | Default | Description |
|:--|:--|:--|:--|
| `--help` | `[topic]` | — | Show this help, or detailed help for <topic> |
| `--version` | — | — | Print version information |
| `--list-config-paths` | — | — | List the config file search paths |
| `--list-data-paths` | — | — | List the directories searched for animation files |
| `--list-logos` | — | — | List available logo names |
| `--list-modules` | — | — | List available structure modules |
| `--list-presets` | — | — | List available config presets |
| `--list-features` | — | — | List features dynfetch was built with |
| `--print-logos` | — | — | Print all built-in logos |
| `--print-structure` | — | — | Print the default structure |
| `--format` | `<format>` | `default` | Set the output format |
| `--json` | `[bool]` | `false` | Shortcut for --format json |
| `--dynamic-interval` | `<ms>` | `0` | Set the animation frame interval in milliseconds<br/>_0 uses --fps; a positive value plays the animation at a fixed interval_ |
| `--watch` | `[sec]` | `0` | Re-detect system info every <sec> seconds while animating<br/>_Defaults to 1 second when no value is given_ |

### Config

| Option | Argument | Default | Description |
|:--|:--|:--|:--|
| `--config` | `<path>` | — | Specify the config file or preset to load<br/>_Searched in the order shown by --list-config-paths. Use "-" to read from stdin, or "none" to disable config loading_ |
| `--gen-config` | `[path]` | — | Write the current configuration to <path> (or stdout)<br/>_Non-interactive: writes the options dynfetch currently uses_ |

### Logo

| Option | Argument | Default | Description |
|:--|:--|:--|:--|
| `--logo` | `<logo>` | — | Set the logo source: a built-in name, an animation file, or "none"<br/>_Use "dynfetch --list-logos" to see available names_ |
| `--logo-type` | `<type>` | `auto` | Set the type of logo specified by --logo<br/>_Image logo types (sixel, kitty, iterm, chafa, ...) are intentionally not supported - dynfetch renders animated ASCII only_ |
| `--logo-width` | `<num>` | `0` | Set the width of the logo in characters<br/>_0 = natural size; for --logo cube it sets the animation canvas width_ |
| `--logo-height` | `<num>` | `0` | Set the height of the logo in characters<br/>_0 = natural size; for --logo cube it sets the animation canvas height_ |
| `--logo-preserve-aspect-ratio` | `[bool]` | `true` | Accepted for fastfetch compatibility<br/>_Art is never scaled: frames are cropped or padded to --logo-width/--logo-height instead_ |
| `--logo-color-1-9` | `<color>` | `1: light_black, 2: light_white` | Set color <n> (1-9) used by the animation<br/>_Levels of the logo are mapped to these colors; imported animations may define their own ramp_ |
| `--logo-padding` | `<num>` | `0` | Set the padding on the left and right sides of the logo |
| `--logo-padding-left` | `<num>` | `0` | Set the left padding of the logo |
| `--logo-padding-right` | `<num>` | `0` | Set the right padding of the logo |
| `--logo-padding-top` | `<num>` | `0` | Set the top padding of the logo |
| `--logo-padding-bottom` | `<num>` | `0` | Set the bottom padding of the logo |
| `--logo-print-remaining` | `[bool]` | `true` | Print the remaining logo lines when the logo is taller than the module list |
| `--logo-position` | `<pos>` | `auto` | Set the display position of the logo<br/>_"auto" picks left when the terminal is wide enough, else top_ |
| `--logo-animation-frame` | `<num>` | `0` | Render frame <num> of the animation as a still image and exit<br/>_0 plays the animation; 1 or higher renders that frame as a still image (fastfetch compatible)_ |
| `--logo-spin-speed-per-round` | `<sec>` | `6` | Set how many seconds one revolution of the cube takes<br/>_Read from the clock, so a slow refresh turns further instead of slowing the logo down_ |
| `--logo-spin-speed-per-frame` | `<deg>` | `0` | Set the rotation of the cube in degrees per frame<br/>_Used only when --logo-spin-speed-per-round is not given explicitly_ |
| `--logo-spin-tilt` | `<deg>` | `30` | Set the camera tilt of the cube, in degrees |
| `--logo-spin-angle` | `<deg>` | `0` | Set the rotation of the first frame, in degrees<br/>_360 is the same as 0_ |
| `--file` | `<path>` | — | Short for --logo-type file --logo <path><br/>_Loads an animation file - see "dynfetch --help animation"_ |
| `--file-raw` | `<path>` | — | Like --file, but directives in the file header are ignored |
| `--hide-logo` | `[bool]` | `false` | Shortcut for --logo-type none |
| `--fps` | `<fps>` | `15` | Set the animation frame rate<br/>_0 renders a single still frame; --dynamic-interval overrides this_ |

### Display

| Option | Argument | Default | Description |
|:--|:--|:--|:--|
| `--structure` | `<keys>` | — | Set the structure of the fetch<br/>_Colon or semicolon separated list of module keys; see "dynfetch --list-modules"_ |
| `--structure-disabled` | `<keys>` | — | Disable specific modules in the structure<br/>_Colon or semicolon separated list of module keys_ |
| `--stat` | `[bool]` | `false` | Show execution time (ms) of individual modules |
| `--pipe` | `[bool]` | `auto` | Disable colors and animation<br/>_Auto-detected from isatty(1); --pipe false forces colors when piping_ |
| `--color` | `<colors>` | — | Set the logo colors (semicolon separated list)<br/>_Alias for --logo-color-1 ... --logo-color-9_ |
| `--color-keys` | `<color>` | `default` | Set the color of the keys<br/>_See "dynfetch --help colors" for the list of available colors_ |
| `--color-title` | `<color>` | `default` | Set the color of the title<br/>_See "dynfetch --help colors" for the list of available colors_ |
| `--color-output` | `<color>` | `default` | Set the color of module output<br/>_See "dynfetch --help colors" for the list of available colors_ |
| `--color-separator` | `<color>` | `default` | Set the color of the key-value separator<br/>_See "dynfetch --help colors" for the list of available colors_ |
| `--duration-abbreviation` | `[bool]` | `false` | Abbreviate duration values ("1h 2m" instead of "1 hour, 2 mins") |
| `--duration-space-before-unit` | `<mode>` | `default` | Specify whether to put a space before the unit in duration values |
| `--key-width` | `<num>` | `0` | Align the width of keys to <num> characters<br/>_0 = auto (widest key in the structure)_ |
| `--key-padding-left` | `<num>` | `0` | Set the left padding of keys |
| `--key-type` | `<type>` | `string` | Specify whether to show an icon before string keys<br/>_Values: none \| string \| icon \| both \| both-0 ... both-4 (icons require a Nerd Font)_ |
| `--bright-color` | `[bool]` | `true` | Print keys, title and logo in bright color |
| `--separator` | `<str>` | `": "` | Set the separator between key and value |
| `--show-errors` | `[bool]` | `false` | Print errors when they occur |
| `--disable-linewrap` | `[bool]` | `true` | Specify whether to disable line wrap during execution |
| `--hide-cursor` | `[bool]` | `true` | Specify whether to hide the cursor during execution<br/>_dynfetch defaults to true because the logo animates; fastfetch defaults to false_ |
| `--percent-type` | `<num>` | `9` | Set the percentage output style<br/>_1 = number, 2 = multi-color bar, 3 = both, 6 = bar only, 9 = colored number, 10 = monochrome bar_ |
| `--percent-ndigits` | `<num>` | `0` | Set the number of decimal places to use when formatting percentages |
| `--percent-color-green` | `<color>` | `green` | Set color used for the green state of percentage bars and numbers |
| `--percent-color-yellow` | `<color>` | `light_yellow` | Set color used for the yellow state of percentage bars and numbers |
| `--percent-color-red` | `<color>` | `light_red` | Set color used for the red state of percentage bars and numbers |
| `--percent-space-before-unit` | `<mode>` | `default` | Specify whether to put a space before the percentage symbol |
| `--percent-width` | `<num>` | `0` | Set the width of the percentage number, in characters<br/>_This option affects only percentage numbers, not bars_ |
| `--bar-char-elapsed` | `<str>` | `■` | Set the character used for the elapsed part of percentage bars |
| `--bar-char-total` | `<str>` | `-` | Set the character used for the total part of percentage bars |
| `--bar-border-left` | `<string>` | `"[ "` | Set the string to use at the left border of percentage bars |
| `--bar-border-right` | `<string>` | `" ]"` | Set the string to use at the right border of percentage bars |
| `--bar-color-elapsed` | `<color>` | `auto` | Set color used for the elapsed part of percentage bars<br/>_By default this is auto-selected from percent-color-{green,yellow,red}_ |
| `--bar-color-total` | `<color>` | `light_white` | Set color used for the total part of percentage bars |
| `--bar-color-border` | `<color>` | `light_white` | Set color used for percentage bar borders |
| `--bar-width` | `<num>` | `10` | Set the width of percentage bars in characters |
| `--no-buffer` | `[bool]` | `false` | Specify whether stdout buffering should be disabled |
| `--size-ndigits` | `<num>` | `2` | Set the number of decimal places to use when formatting sizes |
| `--size-binary-prefix` | `<prefix>` | `IEC` | Set the binary prefix system to use when formatting sizes<br/>_IEC: 1024 Bytes = 1 KiB, SI: 1000 Bytes = 1 kB, JEDEC: 1024 Bytes = 1 KB_ |
| `--size-max-prefix` | `<unit>` | `YiB` | Set the largest binary prefix to use when formatting sizes<br/>_B, kB/KiB, MB/MiB, GB/GiB, TB/TiB, PB/PiB, EB/EiB, ZB/ZiB, YB/YiB_ |
| `--size-space-before-unit` | `<mode>` | `default` | Specify whether to put a space before the unit in size values |
| `--freq-ndigits` | `<num>` | `2` | Set the number of decimal places to use when formatting frequencies |
| `--freq-space-before-unit` | `<mode>` | `default` | Specify whether to put a space before the unit in frequency values |
| `--detect-version` | `[bool]` | `true` | Specify whether to detect and display versions for shell and others |

### Development

| Option | Argument | Default | Description |
|:--|:--|:--|:--|
| `--dump-frames` | `<dir>` | — | Write rendered animation frames as ANSI text files into <dir><br/>_Used by scripts/make-demo-gif.py to record the demo GIF_ |
| `--dump-count` | `<num>` | `60` | Set the number of frames written by --dump-frames |

## JSON output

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

JSON mode never animates and never emits colors, so it is safe to pipe into `jq`.

## Differences from fastfetch

dynfetch aims to be familiar to fastfetch users:

| | dynfetch | fastfetch |
|:--|:--|:--|
| Language | C11, libc only | C11 |
| Logo | **animated ASCII only** (built-in cube + imported `.anim` files) | static ASCII art, **and** images (sixel/kitty/iterm/chafa) |
| Info modules | 21 common modules | 100+ modules |
| Config | line-based `config.conf` + presets | JSONC |
| Option names | mirrors fastfetch (`--structure`, `--color-keys`, `--percent-type`, …) | — |
| Platform | Linux (tested on x86-64) | Linux, BSD, macOS, Windows, Android, … |

Intentionally **not** supported (by design or not yet implemented):

- Image logo backends: `--sixel`, `--kitty`, `--iterm`, `--chafa`, `--file` *images*, `--raw`, `--data`, `--command-raw`, `--logo-cache` — dynfetch has no image support at all
- Module format strings (`--os-format …`), `--key-language`, Windows/WMI options (`--wmi-timeout`, `--ds-force-drm`), `--thread`
- `--freq-*` / `--temp-*` / `--fraction-*` options (no such modules yet)
- `--gen-config` is non-interactive (fastfetch opens a UI in a terminal)

Everything else in the table below works as documented; anything unknown fails with a clear error instead of being silently ignored.

## Roadmap

- [ ] More built-in animations (plasma, matrix, snake, oscilloscope, …)
- [ ] Extra modules: fonts, theme, local IP, GPU temperature, media players
- [ ] Distro packages (AUR, deb, rpm, Alpine)
- [ ] `man dynfetch` page + shell completions (bash/zsh/fish)
- [ ] Module format strings (`--cpu-format`)
- [ ] Wayland-native display detection
- [ ] A preset gallery in the wiki

## FAQ

### Q: Why no images? I want the Arch logo as a PNG in my terminal.

That is the trade dynfetch makes on purpose: no image protocols means no libchafa, no kitty/iterm/sixel detection, no font-size heuristics — just a small C binary and smooth ASCII frames. If you need image logos, use fastfetch; if you want *motion*, use dynfetch.

### Q: Where is my config file?

dynfetch never creates one automatically. Run `dynfetch --gen-config` to write your current settings, or copy [`presets/default.conf`](presets/default.conf). Search order: `dynfetch --list-config-paths`.

### Q: How do I make my own animation?

Copy [`animations/template.anim`](animations/template.anim), edit the frames between the `---` separators, then `dynfetch --file my.anim`. Use a `# ramp:` line to color ASCII shading automatically. See [Animation file format](#animation-file-format).

### Q: dynfetch runs in black and white / breaks my prompt (p10k instant prompt).

Your terminal setup initialized before dynfetch ran. Put `dynfetch` *before* prompt frameworks in your rc file, or use `NO_COLOR=1 dynfetch` / `dynfetch --pipe` for plain output. dynfetch honors the [`NO_COLOR`](https://no-color.org/) convention.

### Q: Can I use it in scripts?

Yes: `dynfetch --pipe` prints one static, colorless frame and exits; `dynfetch --json` prints machine-readable data. Both are non-interactive and safe in pipelines.

### Q: How do I record the demo GIF?

```bash
./dynfetch --dump-frames frames --dump-count 90
python3 scripts/make-demo-gif.py frames docs/demo.gif
```

(`--dump-frames` writes the exact rendered frames as ANSI text files; the script renders them with Pillow.)

### Q: fastfetch shows my local IP / weather / media — why doesn't dynfetch?

Those modules are not implemented yet — see the [roadmap](#roadmap). The module system is designed so new detectors are a ~30-line addition in `src/info.c`.

## Development

```bash
make            # build (cc -O2 -std=gnu11 -Wall -Wextra)
make test       # smoke tests (tests/smoke.sh) + translation checks
make test-i18n  # only check docs/i18n (no build needed)
make install    # PREFIX=/usr/local
```

Project layout:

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
docs/i18n/       translated READMEs + translation guide
scripts/         demo GIF recorder, translation checker
```

Contributions are welcome — bug reports and PRs via [GitHub Issues](https://github.com/BDadmehr0/dynfetch/issues).
Translations are a one-file PR: see [`docs/i18n/README.md`](docs/i18n/README.md).

## License

[GPL-2.0](LICENSE) — the same license as fastfetch and neofetch.

dynfetch is inspired by [fastfetch](https://github.com/fastfetch-cli/fastfetch) (option names, module structure, config philosophy) and [neofetch](https://github.com/dylanaraps/neofetch) (the fetch genre). Thanks to their authors and contributors.

---

**Keywords:** dynfetch, animated fetch, ASCII animation, system information, system info, fastfetch alternative, neofetch alternative, Linux fetch tool, terminal fetch, C program, command line, sysinfo, cube animation, ASCII art, dotfiles, shell prompt, CLI tool, GNU/Linux

## Troubleshooting

Build, config, animation, colour, or module detection problem? See the [troubleshooting guide](docs/TROUBLESHOOTING.md).

