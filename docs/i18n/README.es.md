# dynfetch

[English](../../README.md) · [فارسی](README.fa.md) · **Español** · [简体中文](README.zh-CN.md) · [Deutsch](README.de.md) · [Русский](README.ru.md)

[![License: GPL v2](https://img.shields.io/github/license/BDadmehr0/dynfetch)](../../LICENSE)
[![Build](https://img.shields.io/github/actions/workflow/status/BDadmehr0/dynfetch/ci.yml?branch=main&label=build)](https://github.com/BDadmehr0/dynfetch/actions)
[![Top language](https://img.shields.io/github/languages/top/BDadmehr0/dynfetch?logo=c&label=C)](https://github.com/BDadmehr0/dynfetch)
[![Issues](https://img.shields.io/github/issues/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/issues)
[![Stars](https://img.shields.io/github/stars/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/stargazers)
[![Last commit](https://img.shields.io/github/last-commit/BDadmehr0/dynfetch)](https://github.com/BDadmehr0/dynfetch/commits)

**dynfetch** es un **visor de información del sistema para Linux al estilo de [fastfetch](https://github.com/fastfetch-cli/fastfetch)/[neofetch](https://github.com/dylanaraps/neofetch)**, escrito en C — con un detalle: en lugar de un logotipo estático o una imagen, dibuja un **logotipo ASCII animado** junto a la habitual lista de clave/valor.

Sin protocolos de imagen, sin sixel, sin kitty graphics y sin chafa — solo un pequeño binario en C sin dependencias que reproduce animaciones ASCII fluidas en tu terminal. La animación integrada actual es un **cubo** de alambre en rotación, y puedes importar tus propias animaciones ASCII basadas en fotogramas con un formato de texto sencillo.

<picture>
  <img src="../../docs/demo.gif" alt="demostración de dynfetch: un cubo ASCII animado junto a la información del sistema Linux" width="720">
</picture>

<a id="features"></a>
## Características

- **Logotipo ASCII animado** — cubo en rotación integrado, renderizado en vivo a una tasa de fotogramas configurable (por defecto: 15 fps, ~6 s por vuelta)
- **Importa tus propias animaciones** — archivos de texto plano con fotogramas separados por `---`, con directivas opcionales `fps`, `ramp` (rampa de caracteres de oscuro a claro) y `colors`; hay una plantilla lista para copiar en [`animations/template.anim`](../../animations/template.anim)
- **Superficie de opciones compatible con fastfetch** — `--structure`, `--color-keys`, `--key-width`, `--percent-type`, `--bar-*`, `--size-*`, `--json`, `--gen-config`, `--list-*`, `--stat`, `--pipe`, opciones de giro y más (tabla completa más abajo)
- **21 módulos de información** — title, separator, os, host, kernel, uptime, packages, shell, display, de, wm, terminal, cpu, gpu, memory, swap, disk, battery, locale, initsystem, break
- **Archivos de configuración y presets** — configuración línea a línea en `~/.config/dynfetch/config.conf`, más presets incluidos (`default`, `minimal`, `neon`)
- **Salida JSON** para scripting (`--json` / `--format json`)
- **Barras de porcentaje y colores** — `--percent-type` al estilo fastfetch (número / barra / ambos), colores por umbral y glifos de barra personalizables
- **Iconos de clave con Nerd Font** — `--key-type icon|both` para claves con icono delante
- **Cero dependencias** — C11 puro + libc + libm; sin bibliotecas de imagen, sin libchafa y sin requisitos en tiempo de ejecución
- **Pequeño y rápido** — un único binario, muy por debajo de 200 KB; la información se lee directamente de `/proc`, `/sys` y unos pocos archivos conocidos

<a id="toc"></a>
## Índice

- [Traducciones](#translations)
- [Instalación](#installation)
- [Inicio rápido](#quick-start)
- [Logotipos y animaciones](#logos--animations)
  - [Integrado: cubo](#built-in-cube)
  - [Importar tu propia animación](#importing-your-own-animation)
  - [Formato de archivo de animación](#animation-file-format)
- [Configuración](#configuration)
  - [Formato del archivo de configuración](#config-file-format)
  - [Presets](#presets)
- [Módulos y estructura](#modules--structure)
- [Referencia de opciones](#options-reference)
- [Salida JSON](#json-output)
- [Diferencias con fastfetch](#differences-from-fastfetch)
- [Hoja de ruta](#roadmap)
- [Preguntas frecuentes](#faq)
- [Desarrollo](#development)
- [Licencia](#license)

<a id="translations"></a>
## Traducciones

Este README también está disponible en otros idiomas. Si falta el tuyo, puedes añadirlo — consulta la [guía de traducción](README.md).

<a id="installation"></a>
## Instalación

<a id="build-from-source"></a>
### Compilar desde el código fuente

dynfetch no necesita nada más que un compilador de C y `make`:

```bash
git clone https://github.com/BDadmehr0/dynfetch.git
cd dynfetch
make
sudo make install     # installs to /usr/local/bin + shared data
```

O con CMake:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

Comprueba la compilación:

```bash
dynfetch --version
dynfetch --pipe        # one static frame, no colors — works in scripts
```

<a id="run-without-installing"></a>
### Ejecutar sin instalar

```bash
make
./dynfetch             # animations load from ./animations/ automatically
```

> **Paquetes de distribución:** dynfetch todavía no está empaquetado — compilar desde el código fuente es, por ahora, la forma admitida de instalarlo. El empaquetado (AUR, deb, rpm, …) está en la [hoja de ruta](#roadmap).

<a id="quick-start"></a>
## Inicio rápido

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

Añádelo al arranque de tu shell para tener la sensación de un monitor del sistema en vivo:

```bash
# ~/.bashrc, ~/.zshrc, ...
dynfetch
```

Pulsa <kbd>Ctrl</kbd>+<kbd>C</kbd> para detener la animación (se restauran el cursor y el ajuste de línea).

<a id="logos--animations"></a>
## Logotipos y animaciones

dynfetch dibuja **solo arte ASCII animado**. Los logotipos estáticos y de imagen quedan deliberadamente fuera del alcance — de eso va todo el proyecto.

<a id="built-in-cube"></a>
### Integrado: cubo

El logotipo por defecto es un cubo de alambre en rotación:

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
### Importar tu propia animación

Copia la plantilla y edita los fotogramas:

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

Las animaciones con nombre se buscan en la ruta de datos (ver `dynfetch --list-data-paths`):

1. `$DYNFETCH_ANIM_DIR`
2. `~/.config/dynfetch/animations/`
3. `./animations/` (directorio actual)
4. `/usr/local/share/dynfetch/animations/`
5. `/usr/share/dynfetch/animations/`

`make install` instala la plantilla en el directorio compartido, así que está disponible por nombre en todo el sistema.

<a id="animation-file-format"></a>
### Formato de archivo de animación

Un archivo de animación es texto UTF-8 plano. **Los fotogramas se separan con una línea que contenga solo `---`**:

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

| Regla | Detalle |
|:--|:--|
| Cabecera | Las líneas que empiezan por `#` **antes del primer `---`** son directivas/comentarios |
| `name:` | Nombre de la animación (entre comillas si contiene espacios) |
| `fps:` | Tasa de fotogramas por defecto de este archivo; se anula con `--fps` / `--dynamic-interval` |
| `ramp:` | Caracteres ASCII ordenados de oscuro a claro; cada carácter recibe su propio nivel de color. Sin `colors`, los niveles se dibujan como una rampa de grises de 256 colores (ideal para arte ASCII) |
| `colors:` | Hasta 9 colores separados por `;` (`90;97`, `cyan;magenta`, `"#39e639;#e6f239"`). La opción `--logo-color-N` de la línea de comandos tiene prioridad sobre el archivo |
| `#` dentro de fotogramas | Es arte normal — solo la cabecera interpreta directivas |
| `---` | Separador de fotogramas; un archivo sin `---` es un único fotograma |
| Tamaños | Los fotogramas se rellenan al mayor (y se recortan/rellenan a `--logo-width/height` si se indica) |
| Límites | ≤ 512 fotogramas, ≤ 1 MiB por archivo, ≤ 400×200 por fotograma |

Consulta [`animations/template.anim`](../../animations/template.anim) para ver un ejemplo funcional y comentado.

<a id="configuration"></a>
## Configuración

dynfetch carga automáticamente un archivo de configuración, si existe, en este orden (gana el primero que se encuentre — ver `dynfetch --list-config-paths`):

1. `$DYNFETCH_CONFIG`
2. `$XDG_CONFIG_HOME/dynfetch/config.conf` (por defecto: `~/.config/dynfetch/config.conf`)
3. `/etc/dynfetch/config.conf`

Genera uno a partir de tu configuración actual:

```bash
dynfetch --gen-config                                  # print to stdout
dynfetch --gen-config ~/.config/dynfetch/config.conf   # write it
```

Carga una configuración o un preset concreto, o desactiva la carga de configuración:

```bash
dynfetch -c presets/neon.conf        # path
dynfetch -c neon                     # preset name (see --list-presets)
dynfetch -c -                        # read config from stdin
dynfetch --config none               # no config at all
```

<a id="config-file-format"></a>
### Formato del archivo de configuración

Una opción por línea — **los mismos nombres que las opciones de la línea de comandos, sin `--`** (`colorKeys` ≡ `--color-keys`, `logoType` ≡ `--logo-type`). `#` inicia un comentario; pon entre comillas los valores con espacios o que empiecen por `#`:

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

Las opciones de la línea de comandos siempre tienen prioridad sobre el archivo, sin importar el orden.

<a id="presets"></a>
### Presets

Los presets incluidos están en [`presets/`](../../presets) y se instalan en `share/dynfetch/presets`:

| Preset | Qué hace |
|:--|:--|
| `default` | Documenta cada opción habitual con los valores por defecto |
| `minimal` | Solo lo esencial: os, kernel, uptime, cpu, memory, disk |
| `neon` | Colores del logotipo, iconos Nerd Font, barras de porcentaje, claves coloreadas |

```bash
dynfetch -c neon
```

<a id="modules--structure"></a>
## Módulos y estructura

La lista de información es una **estructura** ordenada de claves de módulo (al estilo fastfetch):

```bash
dynfetch --print-structure                       # the default order
dynfetch --list-modules                          # all keys + descriptions
dynfetch -s title:separator:os:host:kernel:uptime:cpu:memory:disk:break
dynfetch --structure-disabled gpu:swap:battery   # remove modules from the default
```

| Clave | Salida |
|:--|:--|
| `title` | `user@host` |
| `separator` | línea horizontal bajo el título (con el ancho del logotipo) |
| `os` | distribución (`PRETTY_NAME` de `/etc/os-release`) |
| `host` | nombre del producto DMI + nombre de host |
| `kernel` | versión del kernel |
| `uptime` | tiempo desde el arranque (`1 hour, 23 minutes`; con `--duration-abbreviation` → `1h 23m`) |
| `packages` | paquetes instalados por gestor (`283 (dpkg)`, pacman, rpm, xbps, apk, flatpak, snap) |
| `shell` | `$SHELL` + versión (`bash 5.2.15`) |
| `display` | resolución del monitor (xrandr; si no, DRM sysfs) |
| `de` | entorno de escritorio (`XDG_CURRENT_DESKTOP`) |
| `wm` | gestor de ventanas (escaneo de procesos + sesión XDG) |
| `terminal` | emulador de terminal (cadena de procesos padre + entorno) |
| `cpu` | modelo, número de núcleos, frecuencia máxima |
| `gpu` | modelo(s) de GPU vía `lspci` |
| `memory` | usado / total + porcentaje (coloreado, barra opcional) |
| `swap` | uso de swap (oculto si no hay swap) |
| `disk` | cada montaje físico: `(/) 412.50 GiB / 953.87 GiB (42%)` |
| `battery` | capacidad + estado de carga |
| `locale` | `LC_ALL` / `LC_CTYPE` / `LANG` |
| `initsystem` | PID 1 (`systemd`, `OpenRC`, `runit`, …) |
| `break` | línea vacía |

Los módulos cuyos datos no están disponibles (sin batería, sin GPU, pantalla headless, …) simplemente se omiten de la salida — igual que fastfetch.

<a id="options-reference"></a>
## Referencia de opciones

dynfetch replica la superficie de opciones generales de fastfetch (Informative / Config / Logo / Display). Ejecuta cualquiera de estas para ver los detalles:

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
### Informative (informativas)

| Opción | Argumento | Por defecto | Descripción |
|:--|:--|:--|:--|
| `--help` | `[topic]` | — | Muestra esta ayuda, o la ayuda detallada de <topic> |
| `--version` | — | — | Muestra la información de versión |
| `--list-config-paths` | — | — | Lista las rutas de búsqueda del archivo de configuración |
| `--list-data-paths` | — | — | Lista los directorios donde se buscan animaciones |
| `--list-logos` | — | — | Lista los nombres de logotipo disponibles |
| `--list-modules` | — | — | Lista los módulos de estructura disponibles |
| `--list-presets` | — | — | Lista los presets de configuración disponibles |
| `--list-features` | — | — | Lista las características con las que se compiló dynfetch |
| `--print-logos` | — | — | Imprime todos los logotipos integrados |
| `--print-structure` | — | — | Imprime la estructura por defecto |
| `--format` | `<format>` | `default` | Define el formato de salida |
| `--json` | `[bool]` | `false` | Atajo de --format json |
| `--dynamic-interval` | `<ms>` | `0` | Intervalo entre fotogramas de la animación en milisegundos<br/>_0 usa --fps; un valor positivo reproduce la animación a intervalo fijo_ |
| `--watch` | `[sec]` | `0` | Vuelve a detectar la información del sistema cada <sec> segundos mientras anima<br/>_Si no se da valor, usa 1 segundo_ |

<a id="config"></a>
### Config (configuración)

| Opción | Argumento | Por defecto | Descripción |
|:--|:--|:--|:--|
| `--config` | `<path>` | — | Especifica el archivo de configuración o preset a cargar<br/>_Se busca en el orden de --list-config-paths. Usa "-" para leer de stdin, o "none" para desactivar la carga_ |
| `--gen-config` | `[path]` | — | Escribe la configuración actual en <path> (o stdout)<br/>_No interactivo: escribe las opciones que dynfetch usa ahora mismo_ |

<a id="logo"></a>
### Logo (logotipo)

| Opción | Argumento | Por defecto | Descripción |
|:--|:--|:--|:--|
| `--logo` | `<logo>` | — | Define el origen del logotipo: un nombre integrado, un archivo de animación o "none"<br/>_Usa "dynfetch --list-logos" para ver los nombres disponibles_ |
| `--logo-type` | `<type>` | `auto` | Define el tipo de logotipo indicado por --logo<br/>_Los tipos de imagen (sixel, kitty, iterm, chafa, ...) no están soportados a propósito - dynfetch solo dibuja ASCII animado_ |
| `--logo-width` | `<num>` | `0` | Ancho del logotipo en caracteres<br/>_0 = tamaño natural; con --logo cube define el ancho del lienzo de animación_ |
| `--logo-height` | `<num>` | `0` | Alto del logotipo en caracteres<br/>_0 = tamaño natural; con --logo cube define el alto del lienzo de animación_ |
| `--logo-preserve-aspect-ratio` | `[bool]` | `true` | Aceptada por compatibilidad con fastfetch<br/>_El arte nunca se escala: los fotogramas se recortan o rellenan a --logo-width/--logo-height_ |
| `--logo-color-1-9` | `<color>` | `1: light_black, 2: light_white` | Define el color <n> (1-9) que usa la animación<br/>_Los niveles del logotipo se mapean a estos colores; las animaciones importadas pueden definir su propia rampa_ |
| `--logo-padding` | `<num>` | `0` | Margen izquierdo y derecho del logotipo |
| `--logo-padding-left` | `<num>` | `0` | Margen izquierdo del logotipo |
| `--logo-padding-right` | `<num>` | `0` | Margen derecho del logotipo |
| `--logo-padding-top` | `<num>` | `0` | Margen superior del logotipo |
| `--logo-padding-bottom` | `<num>` | `0` | Margen inferior del logotipo |
| `--logo-print-remaining` | `[bool]` | `true` | Imprime las líneas restantes del logotipo cuando es más alto que la lista de módulos |
| `--logo-position` | `<pos>` | `auto` | Define la posición del logotipo<br/>_"auto" elige izquierda si la terminal es suficientemente ancha, si no arriba_ |
| `--logo-animation-frame` | `<num>` | `0` | Dibuja el fotograma <num> como imagen fija y sale<br/>_0 reproduce la animación; 1 o más dibuja ese fotograma como imagen fija (compatible con fastfetch)_ |
| `--logo-spin-speed-per-round` | `<sec>` | `6` | Segundos que tarda una vuelta completa del cubo<br/>_Se lee del reloj, así que una actualización lenta avanza más en lugar de ralentizar el logotipo_ |
| `--logo-spin-speed-per-frame` | `<deg>` | `0` | Rotación del cubo en grados por fotograma<br/>_Solo se usa cuando --logo-spin-speed-per-round no se indica explícitamente_ |
| `--logo-spin-tilt` | `<deg>` | `30` | Inclinación de la cámara del cubo, en grados |
| `--logo-spin-angle` | `<deg>` | `0` | Rotación del primer fotograma, en grados<br/>_360 es lo mismo que 0_ |
| `--file` | `<path>` | — | Atajo de --logo-type file --logo <path><br/>_Carga un archivo de animación - ver "dynfetch --help animation"_ |
| `--file-raw` | `<path>` | — | Como --file, pero ignora las directivas de la cabecera |
| `--hide-logo` | `[bool]` | `false` | Atajo de --logo-type none |
| `--fps` | `<fps>` | `15` | Define la tasa de fotogramas de la animación<br/>_0 dibuja un solo fotograma fijo; --dynamic-interval tiene prioridad_ |

<a id="display"></a>
### Display (visualización)

| Opción | Argumento | Por defecto | Descripción |
|:--|:--|:--|:--|
| `--structure` | `<keys>` | — | Define la estructura del fetch<br/>_Lista de claves de módulo separadas por dos puntos o punto y coma; ver "dynfetch --list-modules"_ |
| `--structure-disabled` | `<keys>` | — | Desactiva módulos concretos de la estructura<br/>_Lista de claves de módulo separadas por dos puntos o punto y coma_ |
| `--stat` | `[bool]` | `false` | Muestra el tiempo de ejecución (ms) de cada módulo |
| `--pipe` | `[bool]` | `auto` | Desactiva colores y animación<br/>_Se detecta con isatty(1); --pipe false fuerza color al usar tuberías_ |
| `--color` | `<colors>` | — | Define los colores del logotipo (lista separada por punto y coma)<br/>_Alias de --logo-color-1 ... --logo-color-9_ |
| `--color-keys` | `<color>` | `default` | Color de las claves<br/>_Ver "dynfetch --help colors" para la lista de colores_ |
| `--color-title` | `<color>` | `default` | Color del título<br/>_Ver "dynfetch --help colors" para la lista de colores_ |
| `--color-output` | `<color>` | `default` | Color de la salida de los módulos<br/>_Ver "dynfetch --help colors" para la lista de colores_ |
| `--color-separator` | `<color>` | `default` | Color del separador clave-valor<br/>_Ver "dynfetch --help colors" para la lista de colores_ |
| `--duration-abbreviation` | `[bool]` | `false` | Abrevia las duraciones ("1h 2m" en lugar de "1 hour, 2 mins") |
| `--duration-space-before-unit` | `<mode>` | `default` | Indica si poner un espacio antes de la unidad en las duraciones |
| `--key-width` | `<num>` | `0` | Alinea el ancho de las claves a <num> caracteres<br/>_0 = automático (la clave más ancha de la estructura)_ |
| `--key-padding-left` | `<num>` | `0` | Margen izquierdo de las claves |
| `--key-type` | `<type>` | `string` | Indica si mostrar un icono antes de las claves de texto<br/>_Valores: none \| string \| icon \| both \| both-0 ... both-4 (los iconos requieren Nerd Font)_ |
| `--bright-color` | `[bool]` | `true` | Imprime claves, título y logotipo en color brillante |
| `--separator` | `<str>` | `": "` | Define el separador entre clave y valor |
| `--show-errors` | `[bool]` | `false` | Muestra los errores cuando ocurren |
| `--disable-linewrap` | `[bool]` | `true` | Indica si desactivar el ajuste de línea durante la ejecución |
| `--hide-cursor` | `[bool]` | `true` | Indica si ocultar el cursor durante la ejecución<br/>_dynfetch usa true por defecto porque el logotipo se anima; fastfetch usa false_ |
| `--percent-type` | `<num>` | `9` | Estilo de salida de porcentajes<br/>_1 = número, 2 = barra multicolor, 3 = ambos, 6 = solo barra, 9 = número coloreado, 10 = barra monocroma_ |
| `--percent-ndigits` | `<num>` | `0` | Número de decimales al formatear porcentajes |
| `--percent-color-green` | `<color>` | `green` | Color del estado verde de barras y números de porcentaje |
| `--percent-color-yellow` | `<color>` | `light_yellow` | Color del estado amarillo de barras y números de porcentaje |
| `--percent-color-red` | `<color>` | `light_red` | Color del estado rojo de barras y números de porcentaje |
| `--percent-space-before-unit` | `<mode>` | `default` | Indica si poner un espacio antes del símbolo de porcentaje |
| `--percent-width` | `<num>` | `0` | Ancho del número de porcentaje, en caracteres<br/>_Esta opción solo afecta a los números, no a las barras_ |
| `--bar-char-elapsed` | `<str>` | `■` | Carácter de la parte transcurrida de las barras de porcentaje |
| `--bar-char-total` | `<str>` | `-` | Carácter de la parte total de las barras de porcentaje |
| `--bar-border-left` | `<string>` | `"[ "` | Cadena del borde izquierdo de las barras de porcentaje |
| `--bar-border-right` | `<string>` | `" ]"` | Cadena del borde derecho de las barras de porcentaje |
| `--bar-color-elapsed` | `<color>` | `auto` | Color de la parte transcurrida de las barras<br/>_Por defecto se elige automáticamente de percent-color-{green,yellow,red}_ |
| `--bar-color-total` | `<color>` | `light_white` | Color de la parte total de las barras |
| `--bar-color-border` | `<color>` | `light_white` | Color de los bordes de las barras de porcentaje |
| `--bar-width` | `<num>` | `10` | Ancho de las barras de porcentaje en caracteres |
| `--no-buffer` | `[bool]` | `false` | Indica si desactivar el búfer de stdout |
| `--size-ndigits` | `<num>` | `2` | Número de decimales al formatear tamaños |
| `--size-binary-prefix` | `<prefix>` | `IEC` | Sistema de prefijos binarios al formatear tamaños<br/>_IEC: 1024 bytes = 1 KiB, SI: 1000 bytes = 1 kB, JEDEC: 1024 bytes = 1 KB_ |
| `--size-max-prefix` | `<unit>` | `YiB` | Prefijo binario mayor al formatear tamaños<br/>_B, kB/KiB, MB/MiB, GB/GiB, TB/TiB, PB/PiB, EB/EiB, ZB/ZiB, YB/YiB_ |
| `--size-space-before-unit` | `<mode>` | `default` | Indica si poner un espacio antes de la unidad en los tamaños |
| `--freq-ndigits` | `<num>` | `2` | Número de decimales al formatear frecuencias |
| `--freq-space-before-unit` | `<mode>` | `default` | Indica si poner un espacio antes de la unidad en las frecuencias |
| `--detect-version` | `[bool]` | `true` | Indica si detectar y mostrar versiones para el shell y otros |

<a id="development-options"></a>
### Development (desarrollo)

| Opción | Argumento | Por defecto | Descripción |
|:--|:--|:--|:--|
| `--dump-frames` | `<dir>` | — | Escribe los fotogramas dibujados como archivos de texto ANSI en <dir><br/>_Lo usa scripts/make-demo-gif.py para grabar el GIF de demostración_ |
| `--dump-count` | `<num>` | `60` | Número de fotogramas que escribe --dump-frames |

<a id="json-output"></a>
## Salida JSON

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

El modo JSON nunca anima ni emite colores, así que es seguro pasarlo a `jq`.

<a id="differences-from-fastfetch"></a>
## Diferencias con fastfetch

dynfetch quiere resultar familiar a los usuarios de fastfetch:

| | dynfetch | fastfetch |
|:--|:--|:--|
| Lenguaje | C11, solo libc | C11 |
| Logotipo | **solo ASCII animado** (cubo integrado + archivos `.anim` importados) | arte ASCII estático **y** imágenes (sixel/kitty/iterm/chafa) |
| Módulos de información | 21 módulos habituales | más de 100 módulos |
| Configuración | `config.conf` línea a línea + presets | JSONC |
| Nombres de opción | replica fastfetch (`--structure`, `--color-keys`, `--percent-type`, …) | — |
| Plataforma | Linux (probado en x86-64) | Linux, BSD, macOS, Windows, Android, … |

Deliberadamente **no** soportado (por diseño o aún sin implementar):

- Backends de logotipo de imagen: `--sixel`, `--kitty`, `--iterm`, `--chafa`, *imágenes* en `--file`, `--raw`, `--data`, `--command-raw`, `--logo-cache` — dynfetch no tiene ningún soporte de imágenes
- Formatos de módulo (`--os-format …`), `--key-language`, opciones de Windows/WMI (`--wmi-timeout`, `--ds-force-drm`), `--thread`
- Opciones `--freq-*` / `--temp-*` / `--fraction-*` (todavía no existen esos módulos)
- `--gen-config` no es interactivo (fastfetch abre una interfaz en la terminal)

Todo lo demás en la tabla funciona como se documenta; cualquier cosa desconocida falla con un error claro en lugar de ignorarse en silencio.

<a id="roadmap"></a>
## Hoja de ruta

- [ ] Más animaciones integradas (plasma, matrix, snake, oscilloscope, …)
- [ ] Más módulos: fonts, theme, local IP, temperatura de GPU, reproductores multimedia
- [ ] Paquetes de distribución (AUR, deb, rpm, Alpine)
- [ ] Página `man dynfetch` + autocompletado de shell (bash/zsh/fish)
- [ ] Formatos de módulo (`--cpu-format`)
- [ ] Detección nativa de pantalla en Wayland
- [ ] Una galería de presets en la wiki

<a id="faq"></a>
## Preguntas frecuentes

### P: ¿Por qué no hay imágenes? Quiero el logotipo de Arch como PNG en mi terminal.

Ese es el intercambio que dynfetch hace a propósito: sin protocolos de imagen no hay libchafa, ni detección de kitty/iterm/sixel, ni heurísticas de tamaño de fuente — solo un binario C pequeño y fotogramas ASCII fluidos. Si necesitas logotipos de imagen, usa fastfetch; si quieres *movimiento*, usa dynfetch.

### P: ¿Dónde está mi archivo de configuración?

dynfetch nunca crea uno automáticamente. Ejecuta `dynfetch --gen-config` para escribir tu configuración actual, o copia [`presets/default.conf`](../../presets/default.conf). Orden de búsqueda: `dynfetch --list-config-paths`.

### P: ¿Cómo hago mi propia animación?

Copia [`animations/template.anim`](../../animations/template.anim), edita los fotogramas entre los separadores `---` y ejecuta `dynfetch --file my.anim`. Usa una línea `# ramp:` para colorear automáticamente el sombreado ASCII. Ver [Formato de archivo de animación](#animation-file-format).

### P: dynfetch se ve en blanco y negro / rompe mi prompt (p10k instant prompt).

Tu entorno de terminal se inicializó antes de ejecutar dynfetch. Pon `dynfetch` *antes* de los frameworks de prompt en tu archivo rc, o usa `NO_COLOR=1 dynfetch` / `dynfetch --pipe` para una salida simple. dynfetch respeta la convención [`NO_COLOR`](https://no-color.org/).

### P: ¿Puedo usarlo en scripts?

Sí: `dynfetch --pipe` imprime un fotograma estático sin color y sale; `dynfetch --json` imprime datos legibles por máquina. Ambos son no interactivos y seguros en tuberías.

### P: ¿Cómo grabo el GIF de demostración?

```bash
./dynfetch --dump-frames frames --dump-count 90
python3 scripts/make-demo-gif.py frames docs/demo.gif
```

(`--dump-frames` escribe los fotogramas exactos como archivos de texto ANSI; el script los dibuja con Pillow.)

### P: fastfetch muestra mi IP local / el clima / multimedia — ¿por qué dynfetch no?

Esos módulos aún no están implementados — ver la [hoja de ruta](#roadmap). El sistema de módulos está pensado para que añadir un detector nuevo sean unas 30 líneas en `src/info.c`.

<a id="development"></a>
## Desarrollo

```bash
make            # build (cc -O2 -std=gnu11 -Wall -Wextra)
make test       # smoke tests (tests/smoke.sh)
make install    # PREFIX=/usr/local
```

Estructura del proyecto:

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

Las contribuciones son bienvenidas — informes de errores y PR a través de [GitHub Issues](https://github.com/BDadmehr0/dynfetch/issues).

<a id="license"></a>
## Licencia

[GPL-2.0](../../LICENSE) — la misma licencia que fastfetch y neofetch.

dynfetch se inspira en [fastfetch](https://github.com/fastfetch-cli/fastfetch) (nombres de opciones, estructura de módulos, filosofía de configuración) y en [neofetch](https://github.com/dylanaraps/neofetch) (el género fetch). Gracias a sus autores y colaboradores.

---

**Palabras clave:** dynfetch, animated fetch, ASCII animation, system information, system info, fastfetch alternative, neofetch alternative, Linux fetch tool, terminal fetch, C program, command line, sysinfo, cube animation, ASCII art, dotfiles, shell prompt, CLI tool, GNU/Linux
