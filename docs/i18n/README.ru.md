# dynfetch

[English](../../README.md) · [فارسی](README.fa.md) · [Español](README.es.md) · [简体中文](README.zh-CN.md) · [Deutsch](README.de.md) · **Русский**

[![License: GPL v2](https://img.shields.io/github/license/BDadmehr0/dynfetch)](../../LICENSE)
[![Build](https://img.shields.io/github/actions/workflow/status/BDadmehr0/dynfetch/ci.yml?branch=main&label=build)](https://github.com/BDadmehr0/dynfetch/actions)
[![Top language](https://img.shields.io/github/languages/top/BDadmehr0/dynfetch?logo=c&label=C)](https://github.com/BDadmehr0/dynfetch)
[![Issues](https://img.shields.io/github/issues/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/issues)
[![Stars](https://img.shields.io/github/stars/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/stargazers)
[![Last commit](https://img.shields.io/github/last-commit/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/commits)

**dynfetch** — это **вывод информации о системе для Linux в стиле [fastfetch](https://github.com/fastfetch-cli/fastfetch)/[neofetch](https://github.com/dylanaraps/neofetch)**, написанный на C, но с одной особенностью: вместо статичного логотипа или изображения он рисует **анимированный ASCII-логотип** рядом с привычным списком «ключ-значение».

Без протоколов изображений, без sixel, без kitty graphics и без chafa — только крошечный бинарник на C без зависимостей, который проигрывает плавные ASCII-анимации в вашем терминале. Встроенная анимация — вращающийся каркасный **куб**, а свои покадровые ASCII-анимации можно импортировать простым текстовым форматом.

<picture>
  <img src="../../docs/demo.gif" alt="демонстрация dynfetch: анимированный ASCII-куб рядом с информацией о системе Linux" width="720">
</picture>

<a id="features"></a>
## Возможности

- **Анимированный ASCII-логотип** — встроенный вращающийся куб, отрисовка в реальном времени с настраиваемым FPS (по умолчанию 15 fps, ~6 с на оборот)
- **Импорт собственных анимаций** — текстовые файлы с кадрами (разделитель `---`) и необязательными директивами `fps`, `ramp` (рампа символов от тёмного к светлому) и `colors`; готовый шаблон лежит в [`animations/template.anim`](../../animations/template.anim)
- **Поверхность опций, совместимая с fastfetch** — `--structure`, `--color-keys`, `--key-width`, `--percent-type`, `--bar-*`, `--size-*`, `--json`, `--gen-config`, `--list-*`, `--stat`, `--pipe`, опции вращения и другие (полная таблица ниже)
- **21 информационный модуль** — title, separator, os, host, kernel, uptime, packages, shell, display, de, wm, terminal, cpu, gpu, memory, swap, disk, battery, locale, initsystem, break
- **Конфиг и пресеты** — построчный конфиг в `~/.config/dynfetch/config.conf` плюс встроенные пресеты (`default`, `minimal`, `neon`)
- **Вывод в JSON** для скриптов (`--json` / `--format json`)
- **Полосы процентов и цвета** — `--percent-type` в стиле fastfetch (число / полоса / оба), пороговые цвета и настраиваемые символы полос
- **Иконки ключей Nerd Font** — `--key-type icon|both` для ключей с иконкой
- **Ноль зависимостей** — чистый C11 + libc + libm; без графических библиотек, без libchafa и без требований во время выполнения
- **Маленький и быстрый** — единственный бинарник, заметно меньше 200 КБ; информация читается прямо из `/proc`, `/sys` и нескольких известных файлов

<a id="toc"></a>
## Содержание

- [Переводы](#translations)
- [Установка](#installation)
- [Быстрый старт](#quick-start)
- [Логотипы и анимации](#logos--animations)
  - [Встроенный: куб](#built-in-cube)
  - [Импорт своей анимации](#importing-your-own-animation)
  - [Формат файла анимации](#animation-file-format)
- [Конфигурация](#configuration)
  - [Формат файла конфигурации](#config-file-format)
  - [Пресеты](#presets)
- [Модули и структура](#modules--structure)
- [Справочник опций](#options-reference)
- [Вывод в JSON](#json-output)
- [Отличия от fastfetch](#differences-from-fastfetch)
- [Планы](#roadmap)
- [Вопросы и ответы](#faq)
- [Разработка](#development)
- [Лицензия](#license)

<a id="translations"></a>
## Переводы

Этот README есть и на других языках. Если вашего языка нет — добавьте его, см. [руководство по переводу](README.md).

<a id="installation"></a>
## Установка

<a id="build-from-source"></a>
### Сборка из исходников

dynfetch не требует ничего, кроме компилятора C и `make`:

```bash
git clone https://github.com/BDadmehr0/dynfetch.git
cd dynfetch
make
sudo make install     # installs to /usr/local/bin + shared data
```

Или с CMake:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

Проверка сборки:

```bash
dynfetch --version
dynfetch --pipe        # one static frame, no colors — works in scripts
```

<a id="run-without-installing"></a>
### Запуск без установки

```bash
make
./dynfetch             # animations load from ./animations/ automatically
```

> **Пакеты для дистрибутивов:** dynfetch пока не упакован — сейчас поддерживаемый способ установки это сборка из исходников. Упаковка (AUR, deb, rpm, …) есть в [планах](#roadmap).

<a id="quick-start"></a>
## Быстрый старт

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

Добавьте его в автозапуск шелла, чтобы получить ощущение живого системного монитора:

```bash
# ~/.bashrc, ~/.zshrc, ...
dynfetch
```

Нажмите <kbd>Ctrl</kbd>+<kbd>C</kbd>, чтобы остановить анимацию (курсор и настройки переноса строк восстанавливаются).

<a id="logos--animations"></a>
## Логотипы и анимации

dynfetch рисует **только анимированный ASCII-арт**. Статичные логотипы и изображения намеренно вне области проекта — в этом вся его суть.

<a id="built-in-cube"></a>
### Встроенный: куб

Логотип по умолчанию — вращающийся каркасный куб:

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
### Импорт своей анимации

Скопируйте шаблон и отредактируйте кадры:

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

Именованные анимации ищутся по путям данных (см. `dynfetch --list-data-paths`):

1. `$DYNFETCH_ANIM_DIR`
2. `~/.config/dynfetch/animations/`
3. `./animations/` (текущий каталог)
4. `/usr/local/share/dynfetch/animations/`
5. `/usr/share/dynfetch/animations/`

`make install` кладёт шаблон в общий каталог, так что он доступен по имени во всей системе.

<a id="animation-file-format"></a>
### Формат файла анимации

Файл анимации — обычный текст UTF-8. **Кадры разделяются строкой, содержащей только `---`**:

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

| Правило | Детали |
|:--|:--|
| Заголовок | Строки, начинающиеся с `#` **до первого `---`**, — это директивы/комментарии |
| `name:` | Имя анимации (в кавычках, если есть пробелы) |
| `fps:` | Частота кадров этого файла по умолчанию; перекрывается `--fps` / `--dynamic-interval` |
| `ramp:` | ASCII-символы от тёмного к светлому; каждый символ получает свой уровень цвета. Без `colors` уровни рисуются 256-цветной серой рампой (отлично для ASCII-арта) |
| `colors:` | До 9 цветов через `;` (`90;97`, `cyan;magenta`, `"#39e639;#e6f239"`). Опция `--logo-color-N` в командной строке важнее файла |
| `#` внутри кадров | Обычный арт — директивы разбираются только в заголовке |
| `---` | Разделитель кадров; файл без `---` — один кадр |
| Размеры | Кадры дополняются до самого большого (и обрезаются/дополняются до `--logo-width/height`, если задано) |
| Ограничения | ≤ 512 кадров, ≤ 1 МиБ на файл, ≤ 400×200 на кадр |

Комментированный рабочий пример — [`animations/template.anim`](../../animations/template.anim).

<a id="configuration"></a>
## Конфигурация

dynfetch автоматически загружает конфиг, если он существует, в таком порядке (побеждает первый найденный — см. `dynfetch --list-config-paths`):

1. `$DYNFETCH_CONFIG`
2. `$XDG_CONFIG_HOME/dynfetch/config.conf` (по умолчанию: `~/.config/dynfetch/config.conf`)
3. `/etc/dynfetch/config.conf`

Создать конфиг из текущих настроек:

```bash
dynfetch --gen-config                                  # print to stdout
dynfetch --gen-config ~/.config/dynfetch/config.conf   # write it
```

Загрузить конкретный конфиг или пресет либо вовсе отключить загрузку конфига:

```bash
dynfetch -c presets/neon.conf        # path
dynfetch -c neon                     # preset name (see --list-presets)
dynfetch -c -                        # read config from stdin
dynfetch --config none               # no config at all
```

<a id="config-file-format"></a>
### Формат файла конфигурации

Одна опция на строку — **те же имена, что у флагов CLI, но без `--`** (`colorKeys` ≡ `--color-keys`, `logoType` ≡ `--logo-type`). `#` начинает комментарий; значения с пробелами или начинающиеся с `#` берите в кавычки:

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

Флаги командной строки всегда перекрывают конфиг, независимо от порядка.

<a id="presets"></a>
### Пресеты

Встроенные пресеты лежат в [`presets/`](../../presets) и устанавливаются в `share/dynfetch/presets`:

| Пресет | Что делает |
|:--|:--|
| `default` | Документирует каждую распространённую опцию со значениями по умолчанию |
| `minimal` | Только необходимое: os, kernel, uptime, cpu, memory, disk |
| `neon` | Цвета логотипа, иконки Nerd Font, полосы процентов, цветные ключи |

```bash
dynfetch -c neon
```

<a id="modules--structure"></a>
## Модули и структура

Список информации — это упорядоченная **структура** ключей модулей (в стиле fastfetch):

```bash
dynfetch --print-structure                       # the default order
dynfetch --list-modules                          # all keys + descriptions
dynfetch -s title:separator:os:host:kernel:uptime:cpu:memory:disk:break
dynfetch --structure-disabled gpu:swap:battery   # remove modules from the default
```

| Ключ | Вывод |
|:--|:--|
| `title` | `user@host` |
| `separator` | горизонтальная линия под заголовком (шириной с логотип) |
| `os` | дистрибутив (`PRETTY_NAME` из `/etc/os-release`) |
| `host` | имя продукта DMI + имя хоста |
| `kernel` | версия ядра |
| `uptime` | время с загрузки (`1 hour, 23 minutes`; с `--duration-abbreviation` → `1h 23m`) |
| `packages` | число пакетов по менеджерам (`283 (dpkg)`, pacman, rpm, xbps, apk, flatpak, snap) |
| `shell` | `$SHELL` + версия (`bash 5.2.15`) |
| `display` | разрешение монитора (xrandr, иначе DRM sysfs) |
| `de` | окружение рабочего стола (`XDG_CURRENT_DESKTOP`) |
| `wm` | оконный менеджер (скан процессов + XDG-сессия) |
| `terminal` | эмулятор терминала (цепочка родительских процессов + окружение) |
| `cpu` | модель, число ядер, максимальная частота |
| `gpu` | модель(и) GPU через `lspci` |
| `memory` | занято / всего + процент (с цветом, опциональная полоса) |
| `swap` | использование swap (скрывается, если swap нет) |
| `disk` | каждое физическое монтирование: `(/) 412.50 GiB / 953.87 GiB (42%)` |
| `battery` | ёмкость + статус зарядки |
| `locale` | `LC_ALL` / `LC_CTYPE` / `LANG` |
| `initsystem` | PID 1 (`systemd`, `OpenRC`, `runit`, …) |
| `break` | пустая строка |

Модули, данных для которых нет (нет батареи, нет GPU, headless-дисплей, …), просто не попадают в вывод — как в fastfetch.

<a id="options-reference"></a>
## Справочник опций

dynfetch повторяет общую поверхность опций fastfetch (Informative / Config / Logo / Display). Для подробностей запускайте:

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
### Informative (информационные)

| Опция | Аргумент | По умолчанию | Описание |
|:--|:--|:--|:--|
| `--help` | `[topic]` | — | Показать эту справку или подробную справку по <topic> |
| `--version` | — | — | Вывести информацию о версии |
| `--list-config-paths` | — | — | Список путей поиска конфига |
| `--list-data-paths` | — | — | Список каталогов поиска файлов анимаций |
| `--list-logos` | — | — | Список доступных имён логотипов |
| `--list-modules` | — | — | Список доступных модулей структуры |
| `--list-presets` | — | — | Список доступных пресетов |
| `--list-features` | — | — | Список возможностей, с которыми собран dynfetch |
| `--print-logos` | — | — | Напечатать все встроенные логотипы |
| `--print-structure` | — | — | Напечатать структуру по умолчанию |
| `--format` | `<format>` | `default` | Задать формат вывода |
| `--json` | `[bool]` | `false` | Сокращение для --format json |
| `--dynamic-interval` | `<ms>` | `0` | Интервал между кадрами анимации в миллисекундах<br/>_0 использует --fps; положительное значение играет анимацию с фиксированным интервалом_ |
| `--watch` | `[sec]` | `0` | Повторно определять информацию о системе каждые <sec> секунд во время анимации<br/>_Без значения используется 1 секунда_ |

<a id="config"></a>
### Config (конфигурация)

| Опция | Аргумент | По умолчанию | Описание |
|:--|:--|:--|:--|
| `--config` | `<path>` | — | Указать конфиг или пресет для загрузки<br/>_Ищется в порядке --list-config-paths. "-" читает из stdin, "none" отключает загрузку конфига_ |
| `--gen-config` | `[path]` | — | Записать текущую конфигурацию в <path> (или stdout)<br/>_Неинтерактивно: записывает опции, которые dynfetch использует прямо сейчас_ |

<a id="logo"></a>
### Logo (логотип)

| Опция | Аргумент | По умолчанию | Описание |
|:--|:--|:--|:--|
| `--logo` | `<logo>` | — | Источник логотипа: встроенное имя, файл анимации или "none"<br/>_Доступные имена: "dynfetch --list-logos"_ |
| `--logo-type` | `<type>` | `auto` | Тип логотипа, заданного через --logo<br/>_Графические типы (sixel, kitty, iterm, chafa, ...) намеренно не поддерживаются — dynfetch рисует только анимированный ASCII_ |
| `--logo-width` | `<num>` | `0` | Ширина логотипа в символах<br/>_0 = натуральный размер; для --logo cube задаёт ширину холста анимации_ |
| `--logo-height` | `<num>` | `0` | Высота логотипа в символах<br/>_0 = натуральный размер; для --logo cube задаёт высоту холста анимации_ |
| `--logo-preserve-aspect-ratio` | `[bool]` | `true` | Принимается для совместимости с fastfetch<br/>_Арт никогда не масштабируется: кадры обрезаются или дополняются до --logo-width/--logo-height_ |
| `--logo-color-1-9` | `<color>` | `1: light_black, 2: light_white` | Задать цвет <n> (1–9), используемый анимацией<br/>_Уровни логотипа сопоставляются этим цветам; у импортированных анимаций может быть своя рампа_ |
| `--logo-padding` | `<num>` | `0` | Отступ слева и справа от логотипа |
| `--logo-padding-left` | `<num>` | `0` | Отступ слева от логотипа |
| `--logo-padding-right` | `<num>` | `0` | Отступ справа от логотипа |
| `--logo-padding-top` | `<num>` | `0` | Отступ сверху от логотипа |
| `--logo-padding-bottom` | `<num>` | `0` | Отступ снизу от логотипа |
| `--logo-print-remaining` | `[bool]` | `true` | Печатать оставшиеся строки логотипа, если он выше списка модулей |
| `--logo-position` | `<pos>` | `auto` | Позиция логотипа<br/>_"auto" выбирает слева, если терминал достаточно широкий, иначе сверху_ |
| `--logo-animation-frame` | `<num>` | `0` | Отрисовать кадр <num> как статичную картинку и выйти<br/>_0 проигрывает анимацию; 1 и больше рисует этот кадр как статичный (совместимо с fastfetch)_ |
| `--logo-spin-speed-per-round` | `<sec>` | `6` | Сколько секунд длится один оборот куба<br/>_Считается по часам, поэтому при редком обновлении куб поворачивается дальше, а не замедляется_ |
| `--logo-spin-speed-per-frame` | `<deg>` | `0` | Поворот куба в градусах за кадр<br/>_Используется только если --logo-spin-speed-per-round не задан явно_ |
| `--logo-spin-tilt` | `<deg>` | `30` | Наклон камеры куба в градусах |
| `--logo-spin-angle` | `<deg>` | `0` | Поворот первого кадра в градусах<br/>_360 — то же, что 0_ |
| `--file` | `<path>` | — | Сокращение для --logo-type file --logo <path><br/>_Загружает файл анимации — см. "dynfetch --help animation"_ |
| `--file-raw` | `<path>` | — | Как --file, но директивы в заголовке файла игнорируются |
| `--hide-logo` | `[bool]` | `false` | Сокращение для --logo-type none |
| `--fps` | `<fps>` | `15` | Частота кадров анимации<br/>_0 рисует один статичный кадр; --dynamic-interval имеет приоритет_ |

<a id="display"></a>
### Display (отображение)

| Опция | Аргумент | По умолчанию | Описание |
|:--|:--|:--|:--|
| `--structure` | `<keys>` | — | Задать структуру фетча<br/>_Ключи модулей через двоеточие или точку с запятой; см. "dynfetch --list-modules"_ |
| `--structure-disabled` | `<keys>` | — | Отключить отдельные модули в структуре<br/>_Ключи модулей через двоеточие или точку с запятой_ |
| `--stat` | `[bool]` | `false` | Показать время выполнения (мс) отдельных модулей |
| `--pipe` | `[bool]` | `auto` | Отключить цвета и анимацию<br/>_Определяется через isatty(1); --pipe false принудительно включает цвета при передаче в конвейер_ |
| `--color` | `<colors>` | — | Задать цвета логотипа (список через точку с запятой)<br/>_Псевдоним для --logo-color-1 ... --logo-color-9_ |
| `--color-keys` | `<color>` | `default` | Цвет ключей<br/>_Список цветов: "dynfetch --help colors"_ |
| `--color-title` | `<color>` | `default` | Цвет заголовка<br/>_Список цветов: "dynfetch --help colors"_ |
| `--color-output` | `<color>` | `default` | Цвет вывода модулей<br/>_Список цветов: "dynfetch --help colors"_ |
| `--color-separator` | `<color>` | `default` | Цвет разделителя ключа и значения<br/>_Список цветов: "dynfetch --help colors"_ |
| `--duration-abbreviation` | `[bool]` | `false` | Сокращать значения длительности ("1h 2m" вместо "1 hour, 2 mins") |
| `--duration-space-before-unit` | `<mode>` | `default` | Указывает, ставить ли пробел перед единицей в значениях длительности |
| `--key-width` | `<num>` | `0` | Выровнять ширину ключей по <num> символам<br/>_0 = автоматически (самый широкий ключ в структуре)_ |
| `--key-padding-left` | `<num>` | `0` | Отступ слева у ключей |
| `--key-type` | `<type>` | `string` | Показывать ли иконку перед текстовыми ключами<br/>_Значения: none \| string \| icon \| both \| both-0 ... both-4 (иконки требуют Nerd Font)_ |
| `--bright-color` | `[bool]` | `true` | Печатать ключи, заголовок и логотип ярким цветом |
| `--separator` | `<str>` | `": "` | Разделитель между ключом и значением |
| `--show-errors` | `[bool]` | `false` | Печатать ошибки по мере возникновения |
| `--disable-linewrap` | `[bool]` | `true` | Отключать ли перенос строк во время выполнения |
| `--hide-cursor` | `[bool]` | `true` | Скрывать ли курсор во время выполнения<br/>_В dynfetch по умолчанию true, потому что логотип анимируется; в fastfetch — false_ |
| `--percent-type` | `<num>` | `9` | Стиль вывода процентов<br/>_1 = число, 2 = многоцветная полоса, 3 = оба, 6 = только полоса, 9 = цветное число, 10 = одноцветная полоса_ |
| `--percent-ndigits` | `<num>` | `0` | Число знаков после запятой при выводе процентов |
| `--percent-color-green` | `<color>` | `green` | Цвет «зелёного» состояния полос и чисел процентов |
| `--percent-color-yellow` | `<color>` | `light_yellow` | Цвет «жёлтого» состояния полос и чисел процентов |
| `--percent-color-red` | `<color>` | `light_red` | Цвет «красного» состояния полос и чисел процентов |
| `--percent-space-before-unit` | `<mode>` | `default` | Ставить ли пробел перед знаком процента |
| `--percent-width` | `<num>` | `0` | Ширина числа процента в символах<br/>_Влияет только на числа, не на полосы_ |
| `--bar-char-elapsed` | `<str>` | `■` | Символ заполненной части полос процентов |
| `--bar-char-total` | `<str>` | `-` | Символ общей части полос процентов |
| `--bar-border-left` | `<string>` | `"[ "` | Строка левой границы полос процентов |
| `--bar-border-right` | `<string>` | `" ]"` | Строка правой границы полос процентов |
| `--bar-color-elapsed` | `<color>` | `auto` | Цвет заполненной части полос<br/>_По умолчанию выбирается автоматически из percent-color-{green,yellow,red}_ |
| `--bar-color-total` | `<color>` | `light_white` | Цвет общей части полос |
| `--bar-color-border` | `<color>` | `light_white` | Цвет границ полос процентов |
| `--bar-width` | `<num>` | `10` | Ширина полос процентов в символах |
| `--no-buffer` | `[bool]` | `false` | Отключать ли буферизацию stdout |
| `--size-ndigits` | `<num>` | `2` | Число знаков после запятой при выводе размеров |
| `--size-binary-prefix` | `<prefix>` | `IEC` | Система двоичных приставок при выводе размеров<br/>_IEC: 1024 байта = 1 KiB, SI: 1000 байт = 1 kB, JEDEC: 1024 байта = 1 KB_ |
| `--size-max-prefix` | `<unit>` | `YiB` | Наибольшая двоичная приставка при выводе размеров<br/>_B, kB/KiB, MB/MiB, GB/GiB, TB/TiB, PB/PiB, EB/EiB, ZB/ZiB, YB/YiB_ |
| `--size-space-before-unit` | `<mode>` | `default` | Ставить ли пробел перед единицей в размерах |
| `--freq-ndigits` | `<num>` | `2` | Число знаков после запятой при выводе частот |
| `--freq-space-before-unit` | `<mode>` | `default` | Ставить ли пробел перед единицей в частотах |
| `--detect-version` | `[bool]` | `true` | Определять и показывать ли версии shell и других программ |

<a id="development-options"></a>
### Development (разработка)

| Опция | Аргумент | По умолчанию | Описание |
|:--|:--|:--|:--|
| `--dump-frames` | `<dir>` | — | Записать отрисованные кадры анимации как ANSI-текст в <dir><br/>_Используется scripts/make-demo-gif.py для записи демо-GIF_ |
| `--dump-count` | `<num>` | `60` | Сколько кадров пишет --dump-frames |

<a id="json-output"></a>
## Вывод в JSON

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

Режим JSON никогда не анимирует и не выводит цвета, поэтому его безопасно передавать в `jq`.

<a id="differences-from-fastfetch"></a>
## Отличия от fastfetch

dynfetch стремится быть привычным для пользователей fastfetch:

| | dynfetch | fastfetch |
|:--|:--|:--|
| Язык | C11, только libc | C11 |
| Логотип | **только анимированный ASCII** (встроенный куб + импортированные файлы `.anim`) | статичный ASCII-арт **и** изображения (sixel/kitty/iterm/chafa) |
| Информационные модули | 21 распространённый модуль | 100+ модулей |
| Конфиг | построчный `config.conf` + пресеты | JSONC |
| Имена опций | повторяют fastfetch (`--structure`, `--color-keys`, `--percent-type`, …) | — |
| Платформа | Linux (проверено на x86-64) | Linux, BSD, macOS, Windows, Android, … |

Намеренно **не поддерживается** (по замыслу или ещё не реализовано):

- Графические бэкенды логотипа: `--sixel`, `--kitty`, `--iterm`, `--chafa`, *изображения* в `--file`, `--raw`, `--data`, `--command-raw`, `--logo-cache` — в dynfetch поддержки изображений нет вообще
- Форматные строки модулей (`--os-format …`), `--key-language`, опции Windows/WMI (`--wmi-timeout`, `--ds-force-drm`), `--thread`
- Опции `--freq-*` / `--temp-*` / `--fraction-*` (таких модулей пока нет)
- `--gen-config` работает неинтерактивно (fastfetch открывает интерфейс в терминале)

Всё остальное в таблице работает как описано; на неизвестное dynfetch отвечает понятной ошибкой, а не молчаливым игнорированием.

<a id="roadmap"></a>
## Планы

- [ ] Больше встроенных анимаций (plasma, matrix, snake, oscilloscope, …)
- [ ] Дополнительные модули: fonts, theme, локальный IP, температура GPU, медиаплееры
- [ ] Пакеты для дистрибутивов (AUR, deb, rpm, Alpine)
- [ ] Страница `man dynfetch` + автодополнение для shell (bash/zsh/fish)
- [ ] Форматные строки модулей (`--cpu-format`)
- [ ] Нативное определение дисплея в Wayland
- [ ] Галерея пресетов в вики

<a id="faq"></a>
## Вопросы и ответы

### В: Почему нет изображений? Я хочу логотип Arch в виде PNG в терминале.

Это осознанный компромисс dynfetch: без протоколов изображений нет libchafa, нет определения kitty/iterm/sixel и нет эвристик размера шрифта — только маленький бинарник на C и плавные ASCII-кадры. Нужны графические логотипы — берите fastfetch; нужна *динамика* — берите dynfetch.

### В: Где мой конфиг?

dynfetch никогда не создаёт его сам. Запустите `dynfetch --gen-config`, чтобы записать текущие настройки, или скопируйте [`presets/default.conf`](../../presets/default.conf). Порядок поиска: `dynfetch --list-config-paths`.

### В: Как сделать свою анимацию?

Скопируйте [`animations/template.anim`](../../animations/template.anim), отредактируйте кадры между разделителями `---`, затем `dynfetch --file my.anim`. Строка `# ramp:` автоматически раскрашивает ASCII-полутона. См. [Формат файла анимации](#animation-file-format).

### В: dynfetch выводит всё чёрно-белым / ломает мой приглашение (p10k instant prompt).

Ваше окружение терминала инициализировалось до запуска dynfetch. Поставьте `dynfetch` в rc-файл *перед* фреймворками приглашения или используйте `NO_COLOR=1 dynfetch` / `dynfetch --pipe` для простого вывода. dynfetch соблюдает соглашение [`NO_COLOR`](https://no-color.org/).

### В: Можно ли использовать в скриптах?

Да: `dynfetch --pipe` печатает один статичный кадр без цветов и выходит; `dynfetch --json` выдаёт машиночитаемые данные. Оба режима неинтерактивны и безопасны в конвейерах.

### В: Как записать демо-GIF?

```bash
./dynfetch --dump-frames frames --dump-count 90
python3 scripts/make-demo-gif.py frames docs/demo.gif
```

(`--dump-frames` пишет именно отрисованные кадры как ANSI-текст; скрипт рендерит их через Pillow.)

### В: fastfetch показывает локальный IP / погоду / медиа — почему dynfetch нет?

Эти модули ещё не реализованы — см. [планы](#roadmap). Система модулей устроена так, что новый детектор — это примерно 30 строк в `src/info.c`.

<a id="development"></a>
## Разработка

```bash
make            # build (cc -O2 -std=gnu11 -Wall -Wextra)
make test       # smoke tests (tests/smoke.sh)
make install    # PREFIX=/usr/local
```

Структура проекта:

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

Вклад приветствуется — багрепорты и PR через [GitHub Issues](https://github.com/BDadmehr0/dynfetch/issues).

<a id="license"></a>
## Лицензия

[GPL-2.0](../../LICENSE) — та же лицензия, что у fastfetch и neofetch.

dynfetch вдохновлён [fastfetch](https://github.com/fastfetch-cli/fastfetch) (имена опций, структура модулей, философия конфигурации) и [neofetch](https://github.com/dylanaraps/neofetch) (жанр fetch). Спасибо их авторам и участникам.

---

**Ключевые слова:** dynfetch, animated fetch, ASCII animation, system information, system info, fastfetch alternative, neofetch alternative, Linux fetch tool, terminal fetch, C program, command line, sysinfo, cube animation, ASCII art, dotfiles, shell prompt, CLI tool, GNU/Linux
