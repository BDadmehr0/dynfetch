# dynfetch

[English](../../README.md) · **فارسی** · [Español](README.es.md) · [简体中文](README.zh-CN.md) · [Deutsch](README.de.md) · [Русский](README.ru.md)

[![License: GPL v2](https://img.shields.io/github/license/BDadmehr0/dynfetch)](../../LICENSE)
[![Build](https://img.shields.io/github/actions/workflow/status/BDadmehr0/dynfetch/ci.yml?branch=main&label=build)](https://github.com/BDadmehr0/dynfetch/actions)
[![Top language](https://img.shields.io/github/languages/top/BDadmehr0/dynfetch?logo=c&label=C)](https://github.com/BDadmehr0/dynfetch)
[![Issues](https://img.shields.io/github/issues/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/issues)
[![Stars](https://img.shields.io/github/stars/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/stargazers)
[![Last commit](https://img.shields.io/github/last-commit/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/commits)

**dynfetch** یک ابزار **نمایش اطلاعات سیستم به سبک [fastfetch](https://github.com/fastfetch-cli/fastfetch)/[neofetch](https://github.com/dylanaraps/neofetch)** برای لینوکس است که با زبان C نوشته شده — با یک تفاوت: به‌جای لوگوی ثابت یا تصویر، یک **لوگوی ASCII متحرک** را کنار فهرست همیشگی کلید/مقدار رندر می‌کند.

بدون پروتکل تصویر، بدون sixel، بدون kitty graphics و بدون chafa — فقط یک باینِری کوچک C بدون هیچ وابستگی که انیمیشن‌های نرم ASCII را در ترمینال شما پخش می‌کند. انیمیشن داخلی فعلی یک **مکعب** سیمی چرخان است و می‌توانید انیمیشن‌های ASCII قاب‌بندی‌شدهٔ خودتان را با یک قالب متنی ساده وارد کنید.

<picture>
  <img src="../../docs/demo.gif" alt="نمایش dynfetch: مکعب ASCII متحرک در کنار اطلاعات سیستم لینوکس" width="720">
</picture>

<a id="features"></a>
## ویژگی‌ها

- **لوگوی ASCII متحرک** — مکعب چرخان داخلی، با FPS قابل تنظیم به‌صورت زنده رندر می‌شود (پیش‌فرض: ۱۵ فریم بر ثانیه، حدود ۶ ثانیه برای هر دور)
- **وارد کردن انیمیشن خودتان** — فایل‌های قاب‌بندی‌شدهٔ متنی ساده (جداشده با `---`) با دستورهای اختیاری `fps`، `ramp` (شیب کاراکتر تاریک→روشن) و `colors`؛ یک قالب آمادهٔ کپی در [`animations/template.anim`](../../animations/template.anim) هست
- **سطح گزینه‌های سازگار با fastfetch** — `--structure`، `--color-keys`، `--key-width`، `--percent-type`، `--bar-*`، `--size-*`، `--json`، `--gen-config`، `--list-*`، `--stat`، `--pipe`، گزینه‌های چرخش و بیشتر (جدول کامل پایین‌تر)
- **۲۱ ماژول اطلاعاتی** — title، separator، os، host، kernel، uptime، packages، shell، display، de، wm، terminal، cpu، gpu، memory، swap، disk، battery، locale، initsystem، break
- **فایل پیکربندی و پریست‌ها** — پیکربندی خط‌به‌خط در `~/.config/dynfetch/config.conf` به‌همراه پریست‌های همراه (`default`، `minimal`، `neon`)
- **خروجی JSON** برای اسکریپت‌نویسی (`--json` / `--format json`)
- **نوارهای درصد و رنگ‌ها** — `--percent-type` به سبک fastfetch (عدد / نوار / هر دو)، رنگ‌های آستانه‌ای و کاراکترهای قابل تغییر نوار
- **آیکون‌های کلید با Nerd Font** — `--key-type icon|both` برای کلیدهای آیکون‌دار
- **صفر وابستگی** — فقط C11 + libc + libm؛ بدون کتابخانهٔ تصویر، بدون libchafa و بدون نیازمندی زمان اجرا
- **کوچک و سریع** — یک باینِری واحد، خیلی کمتر از ۲۰۰ کیلوبایت؛ اطلاعات مستقیماً از `/proc`، `/sys` و چند فایل شناخته‌شده خوانده می‌شود

<a id="toc"></a>
## فهرست مطالب

- [ترجمه‌ها](#translations)
- [نصب](#installation)
- [شروع سریع](#quick-start)
- [لوگوها و انیمیشن‌ها](#logos--animations)
  - [داخلی: مکعب](#built-in-cube)
  - [وارد کردن انیمیشن خودتان](#importing-your-own-animation)
  - [قالب فایل انیمیشن](#animation-file-format)
- [پیکربندی](#configuration)
  - [قالب فایل پیکربندی](#config-file-format)
  - [پریست‌ها](#presets)
- [ماژول‌ها و ساختار](#modules--structure)
- [مرجع گزینه‌ها](#options-reference)
- [خروجی JSON](#json-output)
- [تفاوت‌ها با fastfetch](#differences-from-fastfetch)
- [نقشهٔ راه](#roadmap)
- [پرسش‌های متداول](#faq)
- [توسعه](#development)
- [مجوز](#license)

<a id="translations"></a>
## ترجمه‌ها

این README به زبان‌های دیگر هم ترجمه شده است؛ اگر زبان شما نیست، می‌توانید اضافه‌اش کنید (راهنما: [`docs/i18n/README.md`](README.md)).

<a id="installation"></a>
## نصب

<a id="build-from-source"></a>
### ساخت از سورس

dynfetch جز یک کامپایلر C و `make` چیز دیگری نمی‌خواهد:

```bash
git clone https://github.com/BDadmehr0/dynfetch.git
cd dynfetch
make
sudo make install     # installs to /usr/local/bin + shared data
```

یا با CMake:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

بررسی ساخت:

```bash
dynfetch --version
dynfetch --pipe        # one static frame, no colors — works in scripts
```

<a id="run-without-installing"></a>
### اجرا بدون نصب

```bash
make
./dynfetch             # animations load from ./animations/ automatically
```

> **پکیج‌های توزیع‌ها:** dynfetch هنوز بسته‌بندی نشده است — در حال حاضر ساخت از سورس روش پشتیبانی‌شدهٔ نصب است. بسته‌بندی (AUR، deb، rpm، …) در [نقشهٔ راه](#roadmap) است.

<a id="quick-start"></a>
## شروع سریع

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

برای حس یک نمایشگر زندهٔ سیستم، آن را به شروع شل خود اضافه کنید:

```bash
# ~/.bashrc, ~/.zshrc, ...
dynfetch
```

برای توقف انیمیشن <kbd>Ctrl</kbd>+<kbd>C</kbd> را بزنید (تنظیمات مکان‌نما و شکستن خط به حالت قبل برمی‌گردد).

<a id="logos--animations"></a>
## لوگوها و انیمیشن‌ها

dynfetch **تنها هنر ASCII متحرک** رندر می‌کند. لوگوهای ثابت و تصویری آگاهانه خارج از محدودهٔ پروژه‌اند — کل ایدهٔ پروژه همین است.

<a id="built-in-cube"></a>
### داخلی: مکعب

لوگوی پیش‌فرض یک مکعب سیمی چرخان است:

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
### وارد کردن انیمیشن خودتان

قالب را کپی کنید و قاب‌ها را ویرایش کنید:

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

انیمیشن‌های نام‌دار در مسیر داده جست‌وجو می‌شوند (ببینید `dynfetch --list-data-paths`):

1. `$DYNFETCH_ANIM_DIR`
2. `~/.config/dynfetch/animations/`
3. `./animations/` (پوشهٔ جاری)
4. `/usr/local/share/dynfetch/animations/`
5. `/usr/share/dynfetch/animations/`

`make install` قالب را در پوشهٔ اشتراکی نصب می‌کند، بنابراین در کل سیستم با نام در دسترس است.

<a id="animation-file-format"></a>
### قالب فایل انیمیشن

فایل انیمیشن متن سادهٔ UTF-8 است. **قاب‌ها با خطی که فقط `---` دارد از هم جدا می‌شوند**:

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

| قاعده | توضیح |
|:--|:--|
| سربرگ | خطوطی که **پیش از نخستین `---`** با `#` شروع می‌شوند، دستور/توضیح‌اند |
| `name:` | نام انیمیشن (اگر فاصله دارد، در گیومه بگذارید) |
| `fps:` | نرخ فریم پیش‌فرض این فایل؛ با `--fps` / `--dynamic-interval` بازنویسی می‌شود |
| `ramp:` | کاراکترهای ASCII از تاریک به روشن؛ هر کاراکتر سطح رنگ خودش را می‌گیرد. بدون `colors`، سطح‌ها به‌صورت شیب خاکستری ۲۵۶ رنگی رندر می‌شوند (عالی برای هنر ASCII) |
| `colors:` | حداکثر ۹ رنگ جداشده با `;` (`90;97`، `cyan;magenta`، `"#39e639;#e6f239"`). گزینهٔ `--logo-color-N` در خط فرمان بر فایل اولویت دارد |
| `#` داخل قاب‌ها | هنر معمولی است — فقط سربرگ دستورها را تفسیر می‌کند |
| `---` | جداکنندهٔ قاب؛ فایلی بدون `---` یک قاب است |
| اندازه‌ها | قاب‌ها به بزرگ‌ترین قاب پر می‌شوند (و با `--logo-width/height` برش/پر می‌شوند) |
| محدودیت‌ها | حداکثر ۵۱۲ قاب، ۱ مگابایت در هر فایل، ۴۰۰×۲۰۰ در هر قاب |

نمونهٔ کامل و توضیح‌دار را در [`animations/template.anim`](../../animations/template.anim) ببینید.

<a id="configuration"></a>
## پیکربندی

dynfetch اگر فایل پیکربندی وجود داشته باشد آن را خودکار و به این ترتیب می‌خواند (اولین پیدا‌شده برنده است — ببینید `dynfetch --list-config-paths`):

1. `$DYNFETCH_CONFIG`
2. `$XDG_CONFIG_HOME/dynfetch/config.conf` (پیش‌فرض: `~/.config/dynfetch/config.conf`)
3. `/etc/dynfetch/config.conf`

از تنظیمات فعلی خود یک فایل بسازید:

```bash
dynfetch --gen-config                                  # print to stdout
dynfetch --gen-config ~/.config/dynfetch/config.conf   # write it
```

یک پیکربندی یا پریست مشخص را بارگذاری کنید، یا بارگذاری پیکربندی را کامل غیرفعال کنید:

```bash
dynfetch -c presets/neon.conf        # path
dynfetch -c neon                     # preset name (see --list-presets)
dynfetch -c -                        # read config from stdin
dynfetch --config none               # no config at all
```

<a id="config-file-format"></a>
### قالب فایل پیکربندی

هر خط یک گزینه — **همان نام‌های گزینه‌های خط فرمان بدون `--`** (`colorKeys` ≡ `--color-keys`، `logoType` ≡ `--logo-type`). `#` شروع توضیح است؛ مقادیری که فاصله دارند یا با `#` شروع می‌شوند را در گیومه بگذارید:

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

گزینه‌های خط فرمان همیشه بر فایل پیکربندی اولویت دارند، مستقل از ترتیب.

<a id="presets"></a>
### پریست‌ها

پریست‌های همراه در [`presets/`](../../presets) هستند و در `share/dynfetch/presets` نصب می‌شوند:

| پریست | کاری که می‌کند |
|:--|:--|
| `default` | همهٔ گزینه‌های رایج را با مقادیر پیش‌فرض مستند می‌کند |
| `minimal` | فقط ضروری‌ها: os، kernel، uptime، cpu، memory، disk |
| `neon` | رنگ‌های لوگو، آیکون‌های Nerd Font، نوارهای درصد، کلیدهای رنگی |

```bash
dynfetch -c neon
```

<a id="modules--structure"></a>
## ماژول‌ها و ساختار

فهرست اطلاعات یک **ساختار** مرتب از کلیدهای ماژول است (به سبک fastfetch):

```bash
dynfetch --print-structure                       # the default order
dynfetch --list-modules                          # all keys + descriptions
dynfetch -s title:separator:os:host:kernel:uptime:cpu:memory:disk:break
dynfetch --structure-disabled gpu:swap:battery   # remove modules from the default
```

| کلید | خروجی |
|:--|:--|
| `title` | `user@host` |
| `separator` | خط افقی زیر عنوان (به عرض لوگو) |
| `os` | توزیع (`PRETTY_NAME` از `/etc/os-release`) |
| `host` | نام محصول DMI + نام میزبان |
| `kernel` | نسخهٔ کرنل |
| `uptime` | زمان از بوت (`1 hour, 23 minutes`، با `--duration-abbreviation` → `1h 23m`) |
| `packages` | بسته‌های نصب‌شده به تفکیک مدیر بسته (`283 (dpkg)`، pacman، rpm، xbps، apk، flatpak، snap) |
| `shell` | `$SHELL` + نسخه (`bash 5.2.15`) |
| `display` | رزولوشن نمایشگر (xrandr، در نبود آن DRM sysfs) |
| `de` | محیط دسکتاپ (`XDG_CURRENT_DESKTOP`) |
| `wm` | مدیر پنجره (پیمایش فرایندها + XDG session) |
| `terminal` | ترمینال (زنجیرهٔ فرایند والد + متغیرهای محیطی) |
| `cpu` | مدل، تعداد هسته، بیشترین فرکانس |
| `gpu` | مدل(های) GPU با `lspci` |
| `memory` | مصرف / کل + درصد (رنگی، با نوار اختیاری) |
| `swap` | مصرف swap (اگر swap نباشد پنهان می‌شود) |
| `disk` | هر مانت فیزیکی: `(/) 412.50 GiB / 953.87 GiB (42%)` |
| `battery` | ظرفیت + وضعیت شارژ |
| `locale` | `LC_ALL` / `LC_CTYPE` / `LANG` |
| `initsystem` | PID 1 (`systemd`، `OpenRC`، `runit`، …) |
| `break` | خط خالی |

ماژول‌هایی که داده‌شان موجود نیست (باتری ندارد، GPU ندارد، نمایشگر headless است، …) به‌سادگی از خروجی حذف می‌شوند — درست مثل fastfetch.

<a id="options-reference"></a>
## مرجع گزینه‌ها

dynfetch سطح گزینه‌های عمومی fastfetch را پوشش می‌دهد (Informative / Config / Logo / Display). برای جزئیات هر کدام را اجرا کنید:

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
### Informative (اطلاعاتی)

| گزینه | آرگومان | پیش‌فرض | توضیح |
|:--|:--|:--|:--|
| `--help` | `[topic]` | — | نمایش این راهنما یا راهنمای تفصیلی <topic> |
| `--version` | — | — | چاپ اطلاعات نسخه |
| `--list-config-paths` | — | — | فهرست مسیرهای جست‌وجوی فایل پیکربندی |
| `--list-data-paths` | — | — | فهرست پوشه‌های جست‌وجوی فایل‌های انیمیشن |
| `--list-logos` | — | — | فهرست نام‌های لوگوی موجود |
| `--list-modules` | — | — | فهرست ماژول‌های ساختار |
| `--list-presets` | — | — | فهرست پریست‌های موجود |
| `--list-features` | — | — | فهرست قابلیت‌هایی که dynfetch با آن‌ها ساخته شده |
| `--print-logos` | — | — | چاپ همهٔ لوگوهای داخلی |
| `--print-structure` | — | — | چاپ ساختار پیش‌فرض |
| `--format` | `<format>` | `default` | تعیین قالب خروجی |
| `--json` | `[bool]` | `false` | میان‌بر `--format json` |
| `--dynamic-interval` | `<ms>` | `0` | فاصلهٔ زمانی فریم انیمیشن به میلی‌ثانیه<br/>_۰ از `--fps` استفاده می‌کند؛ مقدار مثبت انیمیشن را با فاصلهٔ ثابت پخش می‌کند_ |
| `--watch` | `[sec]` | `0` | تشخیص دوبارهٔ اطلاعات سیستم هر <sec> ثانیه در حین انیمیشن<br/>_بدون مقدار، پیش‌فرض ۱ ثانیه است_ |

<a id="config"></a>
### Config (پیکربندی)

| گزینه | آرگومان | پیش‌فرض | توضیح |
|:--|:--|:--|:--|
| `--config` | `<path>` | — | تعیین فایل پیکربندی یا پریست برای بارگذاری<br/>_به ترتیب `--list-config-paths` جست‌وجو می‌شود. برای خواندن از stdin از «-» و برای غیرفعال کردن بارگذاری از «none» استفاده کنید_ |
| `--gen-config` | `[path]` | — | نوشتن پیکربندی فعلی در <path> (یا stdout)<br/>_غیرتعاملی: گزینه‌هایی را می‌نویسد که dynfetch همین حالا استفاده می‌کند_ |

<a id="logo"></a>
### Logo (لوگو)

| گزینه | آرگومان | پیش‌فرض | توضیح |
|:--|:--|:--|:--|
| `--logo` | `<logo>` | — | تعیین منبع لوگو: نام داخلی، فایل انیمیشن یا "none"<br/>_برای دیدن نام‌ها `dynfetch --list-logos` را بزنید_ |
| `--logo-type` | `<type>` | `auto` | تعیین نوع لوگوی مشخص‌شده با `--logo`<br/>_انواع تصویری (sixel، kitty، iterm، chafa، ...) آگاهانه پشتیبانی نمی‌شوند - dynfetch فقط ASCII متحرک رندر می‌کند_ |
| `--logo-width` | `<num>` | `0` | عرض لوگو به کاراکتر<br/>_۰ = اندازهٔ طبیعی؛ برای `--logo cube` عرض بوم انیمیشن را تعیین می‌کند_ |
| `--logo-height` | `<num>` | `0` | ارتفاع لوگو به کاراکتر<br/>_۰ = اندازهٔ طبیعی؛ برای `--logo cube` ارتفاع بوم انیمیشن را تعیین می‌کند_ |
| `--logo-preserve-aspect-ratio` | `[bool]` | `true` | برای سازگاری با fastfetch پذیرفته می‌شود<br/>_هنر هرگز مقیاس نمی‌شود: قاب‌ها به `--logo-width/--logo-height` برش یا پر می‌شوند_ |
| `--logo-color-1-9` | `<color>` | `1: light_black, 2: light_white` | تعیین رنگ <n> (۱ تا ۹) انیمیشن<br/>_سطح‌های لوگو به این رنگ‌ها نگاشت می‌شوند؛ انیمیشن‌های وارد‌شده می‌توانند شیب خودشان را تعریف کنند_ |
| `--logo-padding` | `<num>` | `0` | فاصلهٔ چپ و راست لوگو |
| `--logo-padding-left` | `<num>` | `0` | فاصلهٔ چپ لوگو |
| `--logo-padding-right` | `<num>` | `0` | فاصلهٔ راست لوگو |
| `--logo-padding-top` | `<num>` | `0` | فاصلهٔ بالای لوگو |
| `--logo-padding-bottom` | `<num>` | `0` | فاصلهٔ پایین لوگو |
| `--logo-print-remaining` | `[bool]` | `true` | چاپ خطوط باقی‌ماندهٔ لوگو وقتی لوگو بلندتر از فهرست ماژول‌هاست |
| `--logo-position` | `<pos>` | `auto` | تعیین جایگاه نمایش لوگو<br/>_«auto» اگر ترمینال به‌قدر کافی پهن باشد چپ را انتخاب می‌کند، وگرنه بالا_ |
| `--logo-animation-frame` | `<num>` | `0` | رندر فریم <num> به‌صورت تصویر ثابت و خروج<br/>_۰ انیمیشن را پخش می‌کند؛ ۱ یا بیشتر آن فریم را ثابت رندر می‌کند (سازگار با fastfetch)_ |
| `--logo-spin-speed-per-round` | `<sec>` | `6` | تعیین مدت یک دور چرخش مکعب بر حسب ثانیه<br/>_از ساعت خوانده می‌شود، پس تازه‌سازی کندتر باعث حرکت بیشتر می‌شود نه کندتر_ |
| `--logo-spin-speed-per-frame` | `<deg>` | `0` | تعیین چرخش مکعب بر حسب درجه در هر فریم<br/>_فقط وقتی `--logo-spin-speed-per-round` صریحاً داده نشده باشد استفاده می‌شود_ |
| `--logo-spin-tilt` | `<deg>` | `30` | تعیین زاویهٔ دوربین مکعب بر حسب درجه |
| `--logo-spin-angle` | `<deg>` | `0` | تعیین چرخش فریم اول بر حسب درجه<br/>_۳۶۰ همان ۰ است_ |
| `--file` | `<path>` | — | کوتاه‌شدهٔ `--logo-type file --logo <path>`<br/>_یک فایل انیمیشن بارگذاری می‌کند - ببینید `dynfetch --help animation`_ |
| `--file-raw` | `<path>` | — | مثل `--file`، ولی دستورهای سربرگ فایل نادیده گرفته می‌شوند |
| `--hide-logo` | `[bool]` | `false` | میان‌بر `--logo-type none` |
| `--fps` | `<fps>` | `15` | تعیین نرخ فریم انیمیشن<br/>_۰ یک قاب ثابت رندر می‌کند؛ `--dynamic-interval` بر این اولویت دارد_ |

<a id="display"></a>
### Display (نمایش)

| گزینه | آرگومان | پیش‌فرض | توضیح |
|:--|:--|:--|:--|
| `--structure` | `<keys>` | — | تعیین ساختار نمایش<br/>_فهرست کلیدهای ماژول جداشده با دونقطه یا نقطه‌ویرگول؛ ببینید `dynfetch --list-modules`_ |
| `--structure-disabled` | `<keys>` | — | غیرفعال کردن ماژول‌های خاص در ساختار<br/>_فهرست کلیدهای ماژول جداشده با دونقطه یا نقطه‌ویرگول_ |
| `--stat` | `[bool]` | `false` | نمایش زمان اجرای هر ماژول (میلی‌ثانیه) |
| `--pipe` | `[bool]` | `auto` | غیرفعال کردن رنگ‌ها و انیمیشن<br/>_به‌صورت خودکار از `isatty(1)` تشخیص داده می‌شود؛ `--pipe false` رنگ را هنگام pipe اجباری می‌کند_ |
| `--color` | `<colors>` | — | تعیین رنگ‌های لوگو (فهرست جداشده با نقطه‌ویرگول)<br/>_همنام `--logo-color-1` … `--logo-color-9`_ |
| `--color-keys` | `<color>` | `default` | تعیین رنگ کلیدها<br/>_فهرست رنگ‌ها را با `dynfetch --help colors` ببینید_ |
| `--color-title` | `<color>` | `default` | تعیین رنگ عنوان<br/>_فهرست رنگ‌ها را با `dynfetch --help colors` ببینید_ |
| `--color-output` | `<color>` | `default` | تعیین رنگ خروجی ماژول‌ها<br/>_فهرست رنگ‌ها را با `dynfetch --help colors` ببینید_ |
| `--color-separator` | `<color>` | `default` | تعیین رنگ جداکنندهٔ کلید-مقدار<br/>_فهرست رنگ‌ها را با `dynfetch --help colors` ببینید_ |
| `--duration-abbreviation` | `[bool]` | `false` | کوتاه‌کردن مقادیر مدت (‏«1h 2m» به‌جای «1 hour, 2 mins») |
| `--duration-space-before-unit` | `<mode>` | `default` | تعیین فاصلهٔ قبل از یکا در مقادیر مدت |
| `--key-width` | `<num>` | `0` | هم‌تراز کردن عرض کلیدها روی <num> کاراکتر<br/>_۰ = خودکار (پهن‌ترین کلید در ساختار)_ |
| `--key-padding-left` | `<num>` | `0` | فاصلهٔ چپ کلیدها |
| `--key-type` | `<type>` | `string` | تعیین نمایش آیکون پیش از کلیدهای متنی<br/>_مقادیر: none \| string \| icon \| both \| both-0 ... both-4 (آیکون‌ها به Nerd Font نیاز دارند)_ |
| `--bright-color` | `[bool]` | `true` | چاپ کلیدها، عنوان و لوگو با رنگ روشن |
| `--separator` | `<str>` | `": "` | تعیین جداکنندهٔ کلید و مقدار |
| `--show-errors` | `[bool]` | `false` | چاپ خطاها هنگام رخ دادن |
| `--disable-linewrap` | `[bool]` | `true` | تعیین غیرفعال بودن شکستن خط در زمان اجرا |
| `--hide-cursor` | `[bool]` | `true` | تعیین پنهان بودن مکان‌نما در زمان اجرا<br/>_پیش‌فرض dynfetch درست است چون لوگو متحرک است؛ پیش‌فرض fastfetch نادرست است_ |
| `--percent-type` | `<num>` | `9` | تعیین سبک خروجی درصد<br/>_۱ = عدد، ۲ = نوار چندرنگ، ۳ = هر دو، ۶ = فقط نوار، ۹ = عدد رنگی، ۱۰ = نوار تک‌رنگ_ |
| `--percent-ndigits` | `<num>` | `0` | تعیین تعداد رقم اعشار در قالب‌بندی درصدها |
| `--percent-color-green` | `<color>` | `green` | تعیین رنگ حالت سبز نوارها و اعداد درصد |
| `--percent-color-yellow` | `<color>` | `light_yellow` | تعیین رنگ حالت زرد نوارها و اعداد درصد |
| `--percent-color-red` | `<color>` | `light_red` | تعیین رنگ حالت قرمز نوارها و اعداد درصد |
| `--percent-space-before-unit` | `<mode>` | `default` | تعیین فاصلهٔ قبل از علامت درصد |
| `--percent-width` | `<num>` | `0` | تعیین عرض عدد درصد به کاراکتر<br/>_این گزینه فقط روی اعداد درصد اثر دارد، نه نوارها_ |
| `--bar-char-elapsed` | `<str>` | `■` | کاراکتر بخش طی‌شدهٔ نوارهای درصد |
| `--bar-char-total` | `<str>` | `-` | کاراکتر بخش کل نوارهای درصد |
| `--bar-border-left` | `<string>` | `"[ "` | رشتهٔ حاشیهٔ چپ نوارهای درصد |
| `--bar-border-right` | `<string>` | `" ]"` | رشتهٔ حاشیهٔ راست نوارهای درصد |
| `--bar-color-elapsed` | `<color>` | `auto` | رنگ بخش طی‌شدهٔ نوارهای درصد<br/>_به‌طور پیش‌فرض از percent-color-{green,yellow,red} انتخاب می‌شود_ |
| `--bar-color-total` | `<color>` | `light_white` | رنگ بخش کل نوارهای درصد |
| `--bar-color-border` | `<color>` | `light_white` | رنگ حاشیهٔ نوارهای درصد |
| `--bar-width` | `<num>` | `10` | عرض نوارهای درصد به کاراکتر |
| `--no-buffer` | `[bool]` | `false` | تعیین غیرفعال بودن بافر stdout |
| `--size-ndigits` | `<num>` | `2` | تعداد رقم اعشار در قالب‌بندی اندازه‌ها |
| `--size-binary-prefix` | `<prefix>` | `IEC` | سیستم پیشوند دودویی در قالب‌بندی اندازه‌ها<br/>_IEC: 1024 بایت = 1 KiB، SI: 1000 بایت = 1 kB، JEDEC: 1024 بایت = 1 KB_ |
| `--size-max-prefix` | `<unit>` | `YiB` | بزرگ‌ترین پیشوند دودویی در قالب‌بندی اندازه‌ها<br/>_B، kB/KiB، MB/MiB، GB/GiB، TB/TiB، PB/PiB، EB/EiB، ZB/ZiB، YB/YiB_ |
| `--size-space-before-unit` | `<mode>` | `default` | تعیین فاصلهٔ قبل از یکا در مقادیر اندازه |
| `--freq-ndigits` | `<num>` | `2` | تعداد رقم اعشار در قالب‌بندی فرکانس‌ها |
| `--freq-space-before-unit` | `<mode>` | `default` | تعیین فاصلهٔ قبل از یکا در مقادیر فرکانس |
| `--detect-version` | `[bool]` | `true` | تعیین تشخیص و نمایش نسخه‌ها برای شل و موارد دیگر |

<a id="development-options"></a>
### Development (توسعه)

| گزینه | آرگومان | پیش‌فرض | توضیح |
|:--|:--|:--|:--|
| `--dump-frames` | `<dir>` | — | نوشتن قاب‌های رندرشدهٔ انیمیشن به‌صورت فایل متنی ANSI در <dir><br/>_توسط `scripts/make-demo-gif.py` برای ضبط GIF نمایشی استفاده می‌شود_ |
| `--dump-count` | `<num>` | `60` | تعیین تعداد قاب‌هایی که `--dump-frames` می‌نویسد |

<a id="json-output"></a>
## خروجی JSON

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

حالت JSON هرگز انیمیشن پخش نمی‌کند و رنگ تولید نمی‌کند، پس piping آن به `jq` بی‌خطر است.

<a id="differences-from-fastfetch"></a>
## تفاوت‌ها با fastfetch

dynfetch می‌خواهد برای کاربران fastfetch آشنا باشد:

| | dynfetch | fastfetch |
|:--|:--|:--|
| زبان | C11، فقط libc | C11 |
| لوگو | **فقط ASCII متحرک** (مکعب داخلی + فایل‌های `.anim` وارد‌شده) | هنر ASCII ثابت، **و** تصویرها (sixel/kitty/iterm/chafa) |
| ماژول‌های اطلاعاتی | ۲۱ ماژول رایج | بیش از ۱۰۰ ماژول |
| پیکربندی | `config.conf` خط‌به‌خط + پریست‌ها | JSONC |
| نام گزینه‌ها | آینهٔ fastfetch (`--structure`، `--color-keys`، `--percent-type`، …) | — |
| پلتفرم | لینوکس (آزمایش‌شده روی x86-64) | لینوکس، BSD، macOS، ویندوز، اندروید، … |

آگاهانه **پشتیبانی نمی‌شود** (چه به‌عمد و چه هنوز پیاده‌سازی نشده):

- بک‌اندهای لوگوی تصویری: `--sixel`، `--kitty`، `--iterm`، `--chafa`، *تصویرهای* `--file`، `--raw`، `--data`، `--command-raw`، `--logo-cache` — dynfetch هیچ پشتیبانی تصویری ندارد
- رشته‌های قالب ماژول (`--os-format …`)، `--key-language`، گزینه‌های ویندوز/WMI (`--wmi-timeout`، `--ds-force-drm`)، `--thread`
- گزینه‌های `--freq-*` / `--temp-*` / `--fraction-*` (هنوز چنین ماژول‌هایی نداریم)
- `--gen-config` غیرتعاملی است (fastfetch یک رابط کاربری در ترمینال باز می‌کند)

بقیهٔ موارد در جدول بالا همان‌طور که مستند شده کار می‌کنند؛ هر چیز ناشناخته با خطای روشن رد می‌شود، نه اینکه بی‌صدا نادیده گرفته شود.

<a id="roadmap"></a>
## نقشهٔ راه

- [ ] انیمیشن‌های داخلی بیشتر (plasma، matrix، snake، oscilloscope، …)
- [ ] ماژول‌های بیشتر: fonts، theme، local IP، دمای GPU، مدیاپلیرها
- [ ] پکیج‌های توزیع‌ها (AUR، deb، rpm، Alpine)
- [ ] صفحهٔ `man dynfetch` + تکمیل خودکار شل (bash/zsh/fish)
- [ ] رشته‌های قالب ماژول (`--cpu-format`)
- [ ] تشخیص native نمایشگر در Wayland
- [ ] گالری پریست‌ها در ویکی

<a id="faq"></a>
## پرسش‌های متداول

### پرسش: چرا تصویر ندارد؟ من لوگوی Arch را به‌صورت PNG در ترمینال می‌خواهم.

این همان معامله‌ای است که dynfetch عمداً انجام می‌دهد: نبود پروتکل تصویر یعنی نبود libchafa، نبود تشخیص kitty/iterm/sixel و نبود حدس‌های اندازهٔ فونت — فقط یک باینِری کوچک C و قاب‌های نرم ASCII. اگر لوگوی تصویری می‌خواهید از fastfetch استفاده کنید؛ اگر *حرکت* می‌خواهید، از dynfetch.

### پرسش: فایل پیکربندی من کجاست؟

dynfetch هیچ‌وقت خودش یکی نمی‌سازد. برای نوشتن تنظیمات فعلی `dynfetch --gen-config` را اجرا کنید یا [`presets/default.conf`](../../presets/default.conf) را کپی کنید. ترتیب جست‌وجو: `dynfetch --list-config-paths`.

### پرسش: چطور انیمیشن خودم را بسازم؟

[`animations/template.anim`](../../animations/template.anim) را کپی کنید، قاب‌های بین جداکننده‌های `---` را ویرایش کنید و بعد `dynfetch --file my.anim` بزنید. با یک خط `# ramp:` می‌توانید سایه‌روشن ASCII را خودکار رنگ‌آمیزی کنید. [قالب فایل انیمیشن](#animation-file-format) را ببینید.

### پرسش: dynfetch سیاه‌وسفید اجرا می‌شود / پرامپت من را خراب می‌کند (p10k instant prompt).

تنظیمات ترمینال شما پیش از اجرای dynfetch مقداردهی شده است. `dynfetch` را در فایل rc خود *پیش از* فریم‌ورک‌های پرامپت بگذارید، یا با `NO_COLOR=1 dynfetch` / `dynfetch --pipe` خروجی ساده بگیرید. dynfetch قرارداد [`NO_COLOR`](https://no-color.org/) را رعایت می‌کند.

### پرسش: می‌توانم در اسکریپت‌ها استفاده کنم؟

بله: `dynfetch --pipe` یک قاب ثابت و بی‌رنگ چاپ می‌کند و خارج می‌شود؛ `dynfetch --json` داده‌های قابل پردازش ماشینی می‌دهد. هر دو غیرتعاملی و در pipeline بی‌خطرند.

### پرسش: چطور GIF نمایشی را ضبط کنم؟

```bash
./dynfetch --dump-frames frames --dump-count 90
python3 scripts/make-demo-gif.py frames docs/demo.gif
```

(`--dump-frames` قاب‌های دقیقاً رندرشده را به‌صورت فایل متنی ANSI می‌نویسد؛ اسکریپت آن‌ها را با Pillow رندر می‌کند.)

### پرسش: fastfetch IP محلی / آب‌وهوا / مدیا را نشان می‌دهد — چرا dynfetch نه؟

این ماژول‌ها هنوز پیاده‌سازی نشده‌اند — [نقشهٔ راه](#roadmap) را ببینید. سیستم ماژول‌ها طوری طراحی شده که افزودن یک تشخیص‌دهندهٔ جدید حدود ۳۰ خط در `src/info.c` است.

<a id="development"></a>
## توسعه

```bash
make            # build (cc -O2 -std=gnu11 -Wall -Wextra)
make test       # smoke tests (tests/smoke.sh)
make install    # PREFIX=/usr/local
```

ساختار پروژه:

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

مشارکت خوش‌آمد است — گزارش باگ و PR از طریق [GitHub Issues](https://github.com/BDadmehr0/dynfetch/issues).

<a id="license"></a>
## مجوز

[GPL-2.0](../../LICENSE) — همان مجوز fastfetch و neofetch.

dynfetch از [fastfetch](https://github.com/fastfetch-cli/fastfetch) (نام گزینه‌ها، ساختار ماژول‌ها، فلسفهٔ پیکربندی) و [neofetch](https://github.com/dylanaraps/neofetch) (ژانر fetch) الهام گرفته است. سپاس از نویسندگان و مشارکت‌کنندگانشان.

---

**کلیدواژه‌ها:** dynfetch, animated fetch, ASCII animation, system information, system info, fastfetch alternative, neofetch alternative, Linux fetch tool, terminal fetch, C program, command line, sysinfo, cube animation, ASCII art, dotfiles, shell prompt, CLI tool, GNU/Linux
