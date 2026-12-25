# dynfetch

[English](../../README.md) · [فارسی](README.fa.md) · [Español](README.es.md) · [简体中文](README.zh-CN.md) · **Deutsch** · [Русский](README.ru.md)

[![License: GPL v2](https://img.shields.io/github/license/BDadmehr0/dynfetch)](../../LICENSE)
[![Build](https://img.shields.io/github/actions/workflow/status/BDadmehr0/dynfetch/ci.yml?branch=main&label=build)](https://github.com/BDadmehr0/dynfetch/actions)
[![Top language](https://img.shields.io/github/languages/top/BDadmehr0/dynfetch?logo=c&label=C)](https://github.com/BDadmehr0/dynfetch)
[![Issues](https://img.shields.io/github/issues/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/issues)
[![Stars](https://img.shields.io/github/stars/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/stargazers)
[![Last commit](https://img.shields.io/github/last-commit/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/commits)

**dynfetch** ist ein **Systeminformations-Tool für Linux im Stil von [fastfetch](https://github.com/fastfetch-cli/fastfetch)/[neofetch](https://github.com/dylanaraps/neofetch)**, geschrieben in C — mit einem Unterschied: Statt eines statischen Logos oder Bildes rendert es ein **animiertes ASCII-Logo** neben der gewohnten Schlüssel/Wert-Liste.

Keine Bildprotokolle, kein sixel, keine kitty-Grafik, kein chafa — nur ein winziges C-Binary ohne Abhängigkeiten, das flüssige ASCII-Animationen in deinem Terminal abspielt. Die derzeit eingebaute Animation ist ein rotierender Drahtgitter-**Würfel**, und du kannst eigene frame-basierte ASCII-Animationen in einem einfachen Textformat importieren.

<picture>
  <img src="../../docs/demo.gif" alt="dynfetch-Demo: animierter ASCII-Würfel neben Linux-Systeminformationen" width="720">
</picture>

<a id="features"></a>
## Funktionen

- **Animiertes ASCII-Logo** — eingebauter rotierender Würfel, live mit konfigurierbarer Bildrate gerendert (Standard: 15 fps, ~6 s pro Umdrehung)
- **Eigene Animationen importieren** — reine Textdateien mit Frames (getrennt durch `---`) und optionalen Direktiven `fps`, `ramp` (Zeichenrampe von dunkel nach hell) und `colors`; eine fertige Vorlage liegt in [`animations/template.anim`](../../animations/template.anim)
- **Zu fastfetch kompatible Optionsoberfläche** — `--structure`, `--color-keys`, `--key-width`, `--percent-type`, `--bar-*`, `--size-*`, `--json`, `--gen-config`, `--list-*`, `--stat`, `--pipe`, Spin-Optionen und mehr (vollständige Tabelle weiter unten)
- **21 Informationsmodule** — title, separator, os, host, kernel, uptime, packages, shell, display, de, wm, terminal, cpu, gpu, memory, swap, disk, battery, locale, initsystem, break
- **Konfigurationsdateien & Presets** — zeilenbasierte Konfiguration in `~/.config/dynfetch/config.conf`, dazu mitgelieferte Presets (`default`, `minimal`, `neon`)
- **JSON-Ausgabe** für Skripte (`--json` / `--format json`)
- **Prozentbalken & Farben** — `--percent-type` im fastfetch-Stil (Zahl / Balken / beides), Schwellwertfarben, anpassbare Balkenzeichen
- **Nerd-Font-Schlüsselsymbole** — `--key-type icon|both` für Symbole vor den Schlüsseln
- **Keine Abhängigkeiten** — reines C11 + libc + libm; keine Bildbibliotheken, kein libchafa, keine Laufzeitabhängigkeiten
- **Klein & schnell** — ein einziges Binary, deutlich unter 200 KB; alle Informationen kommen direkt aus `/proc`, `/sys` und einigen bekannten Dateien

<a id="toc"></a>
## Inhaltsverzeichnis

- [Übersetzungen](#translations)
- [Installation](#installation)
- [Schnellstart](#quick-start)
- [Logos & Animationen](#logos--animations)
  - [Eingebaut: Würfel](#built-in-cube)
  - [Eigene Animation importieren](#importing-your-own-animation)
  - [Dateiformat für Animationen](#animation-file-format)
- [Konfiguration](#configuration)
  - [Format der Konfigurationsdatei](#config-file-format)
  - [Presets](#presets)
- [Module & Struktur](#modules--structure)
- [Optionsreferenz](#options-reference)
- [JSON-Ausgabe](#json-output)
- [Unterschiede zu fastfetch](#differences-from-fastfetch)
- [Roadmap](#roadmap)
- [FAQ](#faq)
- [Entwicklung](#development)
- [Lizenz](#license)

<a id="translations"></a>
## Übersetzungen

Diese README gibt es auch in anderen Sprachen. Fehlt deine, kannst du sie hinzufügen — siehe [Übersetzungsanleitung](README.md).

<a id="installation"></a>
## Installation

<a id="build-from-source"></a>
### Aus dem Quellcode bauen

dynfetch braucht nichts außer einem C-Compiler und `make`:

```bash
git clone https://github.com/BDadmehr0/dynfetch.git
cd dynfetch
make
sudo make install     # installs to /usr/local/bin + shared data
```

Oder mit CMake:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

Build prüfen:

```bash
dynfetch --version
dynfetch --pipe        # one static frame, no colors — works in scripts
```

<a id="run-without-installing"></a>
### Ohne Installation ausprobieren

```bash
make
./dynfetch             # animations load from ./animations/ automatically
```

> **Distro-Pakete:** dynfetch ist noch nicht paketiert — der Bau aus dem Quellcode ist derzeit der unterstützte Weg. Paketierung (AUR, deb, rpm, …) steht auf der [Roadmap](#roadmap).

<a id="quick-start"></a>
## Schnellstart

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

Trage es in deine Shell-Startdatei ein, wenn du ein Live-Systemmonitor-Gefühl willst:

```bash
# ~/.bashrc, ~/.zshrc, ...
dynfetch
```

<kbd>Ctrl</kbd>+<kbd>C</kbd> beendet die Animation (Cursor und Zeilenumbruch werden wiederhergestellt).

<a id="logos--animations"></a>
## Logos & Animationen

dynfetch rendert **ausschließlich animierte ASCII-Kunst**. Statische Logos und Bildlogos sind bewusst außerhalb des Projektumfangs — genau darum geht es hier.

<a id="built-in-cube"></a>
### Eingebaut: Würfel

Das Standardlogo ist ein rotierender Drahtgitterwürfel:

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
### Eigene Animation importieren

Vorlage kopieren und Frames bearbeiten:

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

Benannte Animationen werden im Datenpfad gesucht (siehe `dynfetch --list-data-paths`):

1. `$DYNFETCH_ANIM_DIR`
2. `~/.config/dynfetch/animations/`
3. `./animations/` (aktuelles Verzeichnis)
4. `/usr/local/share/dynfetch/animations/`
5. `/usr/share/dynfetch/animations/`

`make install` legt die Vorlage im gemeinsamen Verzeichnis ab, damit sie systemweit per Name verfügbar ist.

<a id="animation-file-format"></a>
### Dateiformat für Animationen

Eine Animationsdatei ist reiner UTF-8-Text. **Frames werden durch eine Zeile getrennt, die nur `---` enthält**:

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

| Regel | Details |
|:--|:--|
| Kopfbereich | Zeilen, die **vor dem ersten `---`** mit `#` beginnen, sind Direktiven/Kommentare |
| `name:` | Name der Animation (in Anführungszeichen, wenn er Leerzeichen enthält) |
| `fps:` | Standard-Bildrate dieser Datei; wird von `--fps` / `--dynamic-interval` überschrieben |
| `ramp:` | ASCII-Zeichen von dunkel nach hell; jedes Zeichen bekommt eine eigene Farbstufe. Ohne `colors` werden die Stufen als 256-Farben-Graurampe gerendert (ideal für ASCII-Kunst) |
| `colors:` | Bis zu 9 Farben, mit `;` getrennt (`90;97`, `cyan;magenta`, `"#39e639;#e6f239"`). `--logo-color-N` auf der Kommandozeile gewinnt gegen die Datei |
| `#` in Frames | Normale Kunst — nur der Kopfbereich wird als Direktiven gelesen |
| `---` | Frame-Trenner; eine Datei ohne `---` ist ein einzelner Frame |
| Größen | Frames werden auf den größten Frame aufgefüllt (bzw. auf `--logo-width/height` beschnitten/aufgefüllt) |
| Limits | ≤ 512 Frames, ≤ 1 MiB pro Datei, ≤ 400×200 pro Frame |

Ein kommentiertes, funktionierendes Beispiel liegt in [`animations/template.anim`](../../animations/template.anim).

<a id="configuration"></a>
## Konfiguration

dynfetch lädt automatisch eine Konfigurationsdatei, falls vorhanden, in dieser Reihenfolge (die erste gefundene gewinnt — siehe `dynfetch --list-config-paths`):

1. `$DYNFETCH_CONFIG`
2. `$XDG_CONFIG_HOME/dynfetch/config.conf` (Standard: `~/.config/dynfetch/config.conf`)
3. `/etc/dynfetch/config.conf`

Eine aus den aktuellen Einstellungen erzeugen:

```bash
dynfetch --gen-config                                  # print to stdout
dynfetch --gen-config ~/.config/dynfetch/config.conf   # write it
```

Eine bestimmte Konfiguration oder ein Preset laden, oder das Laden ganz abschalten:

```bash
dynfetch -c presets/neon.conf        # path
dynfetch -c neon                     # preset name (see --list-presets)
dynfetch -c -                        # read config from stdin
dynfetch --config none               # no config at all
```

<a id="config-file-format"></a>
### Format der Konfigurationsdatei

Eine Option pro Zeile — **dieselben Namen wie die CLI-Flags ohne `--`** (`colorKeys` ≡ `--color-keys`, `logoType` ≡ `--logo-type`). `#` beginnt einen Kommentar; Werte mit Leerzeichen oder mit führendem `#` in Anführungszeichen setzen:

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

CLI-Flags überschreiben immer die Konfigurationsdatei, unabhängig von der Reihenfolge.

<a id="presets"></a>
### Presets

Die mitgelieferten Presets liegen in [`presets/`](../../presets) und werden nach `share/dynfetch/presets` installiert:

| Preset | Was es macht |
|:--|:--|
| `default` | Dokumentiert jede gängige Option mit den eingebauten Standardwerten |
| `minimal` | Nur das Wesentliche: os, kernel, uptime, cpu, memory, disk |
| `neon` | Logofarben, Nerd-Font-Symbole, Prozentbalken, farbige Schlüssel |

```bash
dynfetch -c neon
```

<a id="modules--structure"></a>
## Module & Struktur

Die Info-Liste ist eine geordnete **Struktur** aus Modulschlüsseln (fastfetch-Stil):

```bash
dynfetch --print-structure                       # the default order
dynfetch --list-modules                          # all keys + descriptions
dynfetch -s title:separator:os:host:kernel:uptime:cpu:memory:disk:break
dynfetch --structure-disabled gpu:swap:battery   # remove modules from the default
```

| Schlüssel | Ausgabe |
|:--|:--|
| `title` | `user@host` |
| `separator` | horizontale Linie unter dem Titel (Breite des Logos) |
| `os` | Distribution (`PRETTY_NAME` aus `/etc/os-release`) |
| `host` | DMI-Produktname + Hostname |
| `kernel` | Kernel-Release |
| `uptime` | Zeit seit dem Boot (`1 hour, 23 minutes`, mit `--duration-abbreviation` → `1h 23m`) |
| `packages` | installierte Pakete je Paketmanager (`283 (dpkg)`, pacman, rpm, xbps, apk, flatpak, snap) |
| `shell` | `$SHELL` + Version (`bash 5.2.15`) |
| `display` | Monitorauflösung (xrandr, sonst DRM-sysfs) |
| `de` | Desktop-Umgebung (`XDG_CURRENT_DESKTOP`) |
| `wm` | Fenstermanager (Prozessscan + XDG-Session) |
| `terminal` | Terminalemulator (Elternprozesskette + Umgebung) |
| `cpu` | Modell, Kernanzahl, maximale Frequenz |
| `gpu` | GPU-Modell(e) über `lspci` |
| `memory` | belegt / gesamt + Prozent (farbig, optional Balken) |
| `swap` | Swap-Nutzung (wird ohne Swap ausgeblendet) |
| `disk` | jeder physische Mount: `(/) 412.50 GiB / 953.87 GiB (42%)` |
| `battery` | Kapazität + Ladestatus |
| `locale` | `LC_ALL` / `LC_CTYPE` / `LANG` |
| `initsystem` | PID 1 (`systemd`, `OpenRC`, `runit`, …) |
| `break` | Leerzeile |

Module, deren Daten nicht verfügbar sind (kein Akku, keine GPU, Headless-Display, …), werden einfach weggelassen — genau wie bei fastfetch.

<a id="options-reference"></a>
## Optionsreferenz

dynfetch spiegelt die allgemeine Optionsoberfläche von fastfetch (Informative / Config / Logo / Display). Für Details eine der folgenden Varianten ausführen:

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
### Informative (Information)

| Option | Argument | Standard | Beschreibung |
|:--|:--|:--|:--|
| `--help` | `[topic]` | — | Diese Hilfe oder Detailhilfe zu <topic> anzeigen |
| `--version` | — | — | Versionsinformation ausgeben |
| `--list-config-paths` | — | — | Suchpfade der Konfigurationsdatei auflisten |
| `--list-data-paths` | — | — | Verzeichnisse für Animationsdateien auflisten |
| `--list-logos` | — | — | Verfügbare Logonamen auflisten |
| `--list-modules` | — | — | Verfügbare Strukturmodule auflisten |
| `--list-presets` | — | — | Verfügbare Konfigurations-Presets auflisten |
| `--list-features` | — | — | Funktionen auflisten, mit denen dynfetch gebaut wurde |
| `--print-logos` | — | — | Alle eingebauten Logos ausgeben |
| `--print-structure` | — | — | Standardstruktur ausgeben |
| `--format` | `<format>` | `default` | Ausgabeformat festlegen |
| `--json` | `[bool]` | `false` | Kurzform für --format json |
| `--dynamic-interval` | `<ms>` | `0` | Frame-Intervall der Animation in Millisekunden<br/>_0 nutzt --fps; ein positiver Wert spielt die Animation in festem Intervall ab_ |
| `--watch` | `[sec]` | `0` | Systeminformationen während der Animation alle <sec> Sekunden neu erkennen<br/>_Ohne Wert wird 1 Sekunde verwendet_ |

<a id="config"></a>
### Config (Konfiguration)

| Option | Argument | Standard | Beschreibung |
|:--|:--|:--|:--|
| `--config` | `<path>` | — | Zu ladende Konfigurationsdatei oder Preset angeben<br/>_Wird in der Reihenfolge von --list-config-paths gesucht. "-" liest aus stdin, "none" deaktiviert das Laden_ |
| `--gen-config` | `[path]` | — | Aktuelle Konfiguration nach <path> (oder stdout) schreiben<br/>_Nicht interaktiv: schreibt die Optionen, die dynfetch gerade verwendet_ |

<a id="logo"></a>
### Logo

| Option | Argument | Standard | Beschreibung |
|:--|:--|:--|:--|
| `--logo` | `<logo>` | — | Logo-Quelle: eingebauter Name, Animationsdatei oder "none"<br/>_Verfügbare Namen zeigt "dynfetch --list-logos"_ |
| `--logo-type` | `<type>` | `auto` | Typ des mit --logo angegebenen Logos<br/>_Bildtypen (sixel, kitty, iterm, chafa, ...) werden bewusst nicht unterstützt - dynfetch rendert nur animiertes ASCII_ |
| `--logo-width` | `<num>` | `0` | Breite des Logos in Zeichen<br/>_0 = natürliche Größe; bei --logo cube die Breite der Animationsfläche_ |
| `--logo-height` | `<num>` | `0` | Höhe des Logos in Zeichen<br/>_0 = natürliche Größe; bei --logo cube die Höhe der Animationsfläche_ |
| `--logo-preserve-aspect-ratio` | `[bool]` | `true` | Aus fastfetch-Kompatibilität akzeptiert<br/>_Kunst wird nie skaliert: Frames werden auf --logo-width/--logo-height beschnitten oder aufgefüllt_ |
| `--logo-color-1-9` | `<color>` | `1: light_black, 2: light_white` | Farbe <n> (1-9) der Animation festlegen<br/>_Logostufen werden auf diese Farben abgebildet; importierte Animationen können eine eigene Rampe definieren_ |
| `--logo-padding` | `<num>` | `0` | Abstand links und rechts des Logos |
| `--logo-padding-left` | `<num>` | `0` | Abstand links des Logos |
| `--logo-padding-right` | `<num>` | `0` | Abstand rechts des Logos |
| `--logo-padding-top` | `<num>` | `0` | Abstand über dem Logo |
| `--logo-padding-bottom` | `<num>` | `0` | Abstand unter dem Logo |
| `--logo-print-remaining` | `[bool]` | `true` | Restliche Logozeilen ausgeben, wenn das Logo höher als die Modulliste ist |
| `--logo-position` | `<pos>` | `auto` | Position des Logos<br/>_"auto" wählt links, wenn das Terminal breit genug ist, sonst oben_ |
| `--logo-animation-frame` | `<num>` | `0` | Frame <num> als Standbild rendern und beenden<br/>_0 spielt die Animation; 1 oder höher rendert diesen Frame als Standbild (fastfetch-kompatibel)_ |
| `--logo-spin-speed-per-round` | `<sec>` | `6` | Dauer einer Würfelumdrehung in Sekunden<br/>_Wird aus der Uhr gelesen: eine langsame Aktualisierung dreht weiter, statt das Logo zu verlangsamen_ |
| `--logo-spin-speed-per-frame` | `<deg>` | `0` | Würfeldrehung in Grad pro Frame<br/>_Nur wirksam, wenn --logo-spin-speed-per-round nicht explizit gesetzt ist_ |
| `--logo-spin-tilt` | `<deg>` | `30` | Kameraneigung des Würfels in Grad |
| `--logo-spin-angle` | `<deg>` | `0` | Drehung des ersten Frames in Grad<br/>_360 ist dasselbe wie 0_ |
| `--file` | `<path>` | — | Kurzform für --logo-type file --logo <path><br/>_Lädt eine Animationsdatei - siehe "dynfetch --help animation"_ |
| `--file-raw` | `<path>` | — | Wie --file, aber Direktiven im Dateikopf werden ignoriert |
| `--hide-logo` | `[bool]` | `false` | Kurzform für --logo-type none |
| `--fps` | `<fps>` | `15` | Bildrate der Animation<br/>_0 rendert ein einzelnes Standbild; --dynamic-interval hat Vorrang_ |

<a id="display"></a>
### Display (Anzeige)

| Option | Argument | Standard | Beschreibung |
|:--|:--|:--|:--|
| `--structure` | `<keys>` | — | Struktur des Fetch festlegen<br/>_Mit Doppelpunkt oder Semikolon getrennte Modulschlüssel; siehe "dynfetch --list-modules"_ |
| `--structure-disabled` | `<keys>` | — | Einzelne Module in der Struktur deaktivieren<br/>_Mit Doppelpunkt oder Semikolon getrennte Modulschlüssel_ |
| `--stat` | `[bool]` | `false` | Ausführungszeit (ms) einzelner Module anzeigen |
| `--pipe` | `[bool]` | `auto` | Farben und Animation deaktivieren<br/>_Wird über isatty(1) erkannt; --pipe false erzwingt Farben beim Piping_ |
| `--color` | `<colors>` | — | Logofarben festlegen (mit Semikolon getrennte Liste)<br/>_Alias für --logo-color-1 ... --logo-color-9_ |
| `--color-keys` | `<color>` | `default` | Farbe der Schlüssel<br/>_Liste der Farben: "dynfetch --help colors"_ |
| `--color-title` | `<color>` | `default` | Farbe des Titels<br/>_Liste der Farben: "dynfetch --help colors"_ |
| `--color-output` | `<color>` | `default` | Farbe der Modulausgabe<br/>_Liste der Farben: "dynfetch --help colors"_ |
| `--color-separator` | `<color>` | `default` | Farbe des Schlüssel-Wert-Trenners<br/>_Liste der Farben: "dynfetch --help colors"_ |
| `--duration-abbreviation` | `[bool]` | `false` | Zeitangaben kürzen ("1h 2m" statt "1 hour, 2 mins") |
| `--duration-space-before-unit` | `<mode>` | `default` | Legt fest, ob bei Zeitangaben ein Leerzeichen vor der Einheit steht |
| `--key-width` | `<num>` | `0` | Breite der Schlüssel auf <num> Zeichen ausrichten<br/>_0 = automatisch (breitester Schlüssel der Struktur)_ |
| `--key-padding-left` | `<num>` | `0` | Abstand links der Schlüssel |
| `--key-type` | `<type>` | `string` | Gibt an, ob ein Symbol vor Textschlüsseln erscheint<br/>_Werte: none \| string \| icon \| both \| both-0 ... both-4 (Symbole brauchen eine Nerd Font)_ |
| `--bright-color` | `[bool]` | `true` | Schlüssel, Titel und Logo in heller Farbe ausgeben |
| `--separator` | `<str>` | `": "` | Trennzeichen zwischen Schlüssel und Wert |
| `--show-errors` | `[bool]` | `false` | Fehler beim Auftreten ausgeben |
| `--disable-linewrap` | `[bool]` | `true` | Legt fest, ob der Zeilenumbruch während der Ausführung deaktiviert wird |
| `--hide-cursor` | `[bool]` | `true` | Legt fest, ob der Cursor während der Ausführung verborgen wird<br/>_dynfetch nutzt standardmäßig true, weil das Logo animiert; fastfetch nutzt false_ |
| `--percent-type` | `<num>` | `9` | Stil der Prozentausgabe<br/>_1 = Zahl, 2 = mehrfarbiger Balken, 3 = beides, 6 = nur Balken, 9 = farbige Zahl, 10 = einfarbiger Balken_ |
| `--percent-ndigits` | `<num>` | `0` | Anzahl der Nachkommastellen für Prozentwerte |
| `--percent-color-green` | `<color>` | `green` | Farbe für den grünen Zustand von Prozentbalken und -zahlen |
| `--percent-color-yellow` | `<color>` | `light_yellow` | Farbe für den gelben Zustand von Prozentbalken und -zahlen |
| `--percent-color-red` | `<color>` | `light_red` | Farbe für den roten Zustand von Prozentbalken und -zahlen |
| `--percent-space-before-unit` | `<mode>` | `default` | Legt fest, ob vor dem Prozentzeichen ein Leerzeichen steht |
| `--percent-width` | `<num>` | `0` | Breite der Prozentzahl in Zeichen<br/>_Betrifft nur Zahlen, nicht Balken_ |
| `--bar-char-elapsed` | `<str>` | `■` | Zeichen für den gefüllten Teil der Prozentbalken |
| `--bar-char-total` | `<str>` | `-` | Zeichen für den Gesamtteil der Prozentbalken |
| `--bar-border-left` | `<string>` | `"[ "` | Zeichenkette am linken Rand der Prozentbalken |
| `--bar-border-right` | `<string>` | `" ]"` | Zeichenkette am rechten Rand der Prozentbalken |
| `--bar-color-elapsed` | `<color>` | `auto` | Farbe des gefüllten Teils der Balken<br/>_Standardmäßig automatisch aus percent-color-{green,yellow,red} gewählt_ |
| `--bar-color-total` | `<color>` | `light_white` | Farbe des Gesamtteils der Balken |
| `--bar-color-border` | `<color>` | `light_white` | Farbe der Ränder der Prozentbalken |
| `--bar-width` | `<num>` | `10` | Breite der Prozentbalken in Zeichen |
| `--no-buffer` | `[bool]` | `false` | Legt fest, ob die stdout-Pufferung deaktiviert wird |
| `--size-ndigits` | `<num>` | `2` | Anzahl der Nachkommastellen für Größenangaben |
| `--size-binary-prefix` | `<prefix>` | `IEC` | Binäres Präfixsystem für Größenangaben<br/>_IEC: 1024 Byte = 1 KiB, SI: 1000 Byte = 1 kB, JEDEC: 1024 Byte = 1 KB_ |
| `--size-max-prefix` | `<unit>` | `YiB` | Größtes binäres Präfix für Größenangaben<br/>_B, kB/KiB, MB/MiB, GB/GiB, TB/TiB, PB/PiB, EB/EiB, ZB/ZiB, YB/YiB_ |
| `--size-space-before-unit` | `<mode>` | `default` | Legt fest, ob bei Größen ein Leerzeichen vor der Einheit steht |
| `--freq-ndigits` | `<num>` | `2` | Anzahl der Nachkommastellen für Frequenzangaben |
| `--freq-space-before-unit` | `<mode>` | `default` | Legt fest, ob bei Frequenzen ein Leerzeichen vor der Einheit steht |
| `--detect-version` | `[bool]` | `true` | Legt fest, ob Versionen von Shell und anderen erkannt und angezeigt werden |

<a id="development-options"></a>
### Development (Entwicklung)

| Option | Argument | Standard | Beschreibung |
|:--|:--|:--|:--|
| `--dump-frames` | `<dir>` | — | Gerenderte Animationsframes als ANSI-Textdateien in <dir> schreiben<br/>_Wird von scripts/make-demo-gif.py für das Demo-GIF genutzt_ |
| `--dump-count` | `<num>` | `60` | Anzahl der von --dump-frames geschriebenen Frames |

<a id="json-output"></a>
## JSON-Ausgabe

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

Der JSON-Modus animiert nie und gibt keine Farben aus, ist also sicher für `jq`.

<a id="differences-from-fastfetch"></a>
## Unterschiede zu fastfetch

dynfetch soll sich für fastfetch-Nutzer vertraut anfühlen:

| | dynfetch | fastfetch |
|:--|:--|:--|
| Sprache | C11, nur libc | C11 |
| Logo | **nur animiertes ASCII** (eingebauter Würfel + importierte `.anim`-Dateien) | statische ASCII-Kunst **und** Bilder (sixel/kitty/iterm/chafa) |
| Infomodule | 21 gängige Module | über 100 Module |
| Konfiguration | zeilenbasierte `config.conf` + Presets | JSONC |
| Optionsnamen | spiegelt fastfetch (`--structure`, `--color-keys`, `--percent-type`, …) | — |
| Plattform | Linux (getestet auf x86-64) | Linux, BSD, macOS, Windows, Android, … |

Bewusst **nicht** unterstützt (per Design oder noch nicht umgesetzt):

- Bildlogo-Backends: `--sixel`, `--kitty`, `--iterm`, `--chafa`, `--file` mit *Bildern*, `--raw`, `--data`, `--command-raw`, `--logo-cache` — dynfetch hat überhaupt keine Bildunterstützung
- Modul-Formatstrings (`--os-format …`), `--key-language`, Windows/WMI-Optionen (`--wmi-timeout`, `--ds-force-drm`), `--thread`
- `--freq-*` / `--temp-*` / `--fraction-*` (solche Module gibt es noch nicht)
- `--gen-config` arbeitet nicht interaktiv (fastfetch öffnet dafür eine Oberfläche im Terminal)

Alles andere in der Tabelle funktioniert wie dokumentiert; Unbekanntes schlägt mit einer klaren Fehlermeldung fehl, statt still ignoriert zu werden.

<a id="roadmap"></a>
## Roadmap

- [ ] Weitere eingebaute Animationen (plasma, matrix, snake, oscilloscope, …)
- [ ] Zusätzliche Module: fonts, theme, lokale IP, GPU-Temperatur, Mediaplayer
- [ ] Distro-Pakete (AUR, deb, rpm, Alpine)
- [ ] `man dynfetch`-Seite + Shell-Completions (bash/zsh/fish)
- [ ] Modul-Formatstrings (`--cpu-format`)
- [ ] Wayland-native Display-Erkennung
- [ ] Eine Preset-Galerie im Wiki

<a id="faq"></a>
## FAQ

### F: Warum keine Bilder? Ich will das Arch-Logo als PNG im Terminal.

Genau dieser Kompromiss ist Absicht: keine Bildprotokolle bedeutet kein libchafa, keine kitty/iterm/sixel-Erkennung, keine Heuristiken zur Schriftgröße — nur ein kleines C-Binary und flüssige ASCII-Frames. Wenn du Bildlogos brauchst, nimm fastfetch; wenn du *Bewegung* willst, nimm dynfetch.

### F: Wo ist meine Konfigurationsdatei?

dynfetch legt nie automatisch eine an. Mit `dynfetch --gen-config` schreibst du deine aktuellen Einstellungen, oder du kopierst [`presets/default.conf`](../../presets/default.conf). Suchreihenfolge: `dynfetch --list-config-paths`.

### F: Wie erstelle ich meine eigene Animation?

Kopiere [`animations/template.anim`](../../animations/template.anim), bearbeite die Frames zwischen den `---`-Trennern und starte `dynfetch --file my.anim`. Eine Zeile `# ramp:` färbt ASCII-Schattierungen automatisch ein. Siehe [Dateiformat für Animationen](#animation-file-format).

### F: dynfetch läuft schwarzweiß / zerstört meinen Prompt (p10k instant prompt).

Dein Terminal-Setup wurde initialisiert, bevor dynfetch lief. Setze `dynfetch` in deiner rc-Datei *vor* die Prompt-Frameworks oder nutze `NO_COLOR=1 dynfetch` / `dynfetch --pipe` für einfache Ausgabe. dynfetch respektiert die [`NO_COLOR`](https://no-color.org/)-Konvention.

### F: Kann ich es in Skripten verwenden?

Ja: `dynfetch --pipe` gibt einen statischen, farblosen Frame aus und beendet sich; `dynfetch --json` liefert maschinenlesbare Daten. Beides ist nicht interaktiv und in Pipelines sicher.

### F: Wie nehme ich das Demo-GIF auf?

```bash
./dynfetch --dump-frames frames --dump-count 90
python3 scripts/make-demo-gif.py frames docs/demo.gif
```

(`--dump-frames` schreibt die exakt gerenderten Frames als ANSI-Textdateien; das Skript rendert sie mit Pillow.)

### F: fastfetch zeigt meine lokale IP / Wetter / Medien — warum dynfetch nicht?

Diese Module sind noch nicht implementiert — siehe [Roadmap](#roadmap). Das Modulsystem ist so gebaut, dass ein neuer Detektor etwa 30 Zeilen in `src/info.c` braucht.

<a id="development"></a>
## Entwicklung

```bash
make            # build (cc -O2 -std=gnu11 -Wall -Wextra)
make test       # smoke tests (tests/smoke.sh)
make install    # PREFIX=/usr/local
```

Projektstruktur:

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

Beiträge sind willkommen — Bugreports und PRs über [GitHub Issues](https://github.com/BDadmehr0/dynfetch/issues).

<a id="license"></a>
## Lizenz

[GPL-2.0](../../LICENSE) — dieselbe Lizenz wie fastfetch und neofetch.

dynfetch ist inspiriert von [fastfetch](https://github.com/fastfetch-cli/fastfetch) (Optionsnamen, Modulstruktur, Konfigurationsphilosophie) und [neofetch](https://github.com/dylanaraps/neofetch) (das Fetch-Genre). Danke an deren Autoren und Mitwirkende.

---

**Schlagwörter:** dynfetch, animated fetch, ASCII animation, system information, system info, fastfetch alternative, neofetch alternative, Linux fetch tool, terminal fetch, C program, command line, sysinfo, cube animation, ASCII art, dotfiles, shell prompt, CLI tool, GNU/Linux
