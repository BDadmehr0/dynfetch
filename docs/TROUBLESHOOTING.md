# Troubleshooting dynfetch

Use this guide when dynfetch does not build, does not start, or shows system information or animations incorrectly. Change one thing at a time and rerun dynfetch after each check.

## Record your setup first

Note your distribution and version, terminal emulator, shell, compiler, and the dynfetch commit or release. Keep a copy of any config file, preset, or custom animation before testing.

Run these and save the output for a bug report:

```sh
dynfetch --version
dynfetch --list-config-paths
dynfetch --list-data-paths
dynfetch --pipe
```

`--pipe` prints one static, colourless frame, so it separates detection problems from animation and colour problems.

## The build fails

1. dynfetch needs only a C compiler, `make`, libc, and libm. Confirm the compiler is on your `PATH` with `cc --version`.
2. Build from a clean checkout with `make`, or with CMake using `cmake -B build -DCMAKE_BUILD_TYPE=Release` followed by `cmake --build build`.
3. Read the first error rather than the last one. Later errors are often caused by the first failure.
4. If linking fails on maths functions, check that you are using the project `Makefile` or `CMakeLists.txt`, which link libm.

## dynfetch does not start, or the wrong copy runs

- Run `./dynfetch` from the build directory to test the copy you just built, and compare it with `command -v dynfetch` to see which copy your shell finds first.
- After `sudo make install`, dynfetch is installed to `/usr/local/bin`. A stale copy earlier on your `PATH` can shadow it.
- Run `dynfetch --help` and `dynfetch --version` in a terminal so error messages stay visible.

## A config file or preset breaks the output

Config files are searched in this order, first found wins: `$DYNFETCH_CONFIG`, then `$XDG_CONFIG_HOME/dynfetch/config.conf` (usually `~/.config/dynfetch/config.conf`), then `/etc/dynfetch/config.conf`. `dynfetch --list-config-paths` prints the exact paths on your system.

- Run `dynfetch -c none` to disable config loading. If that fixes the output, the problem is in your config or preset.
- Compare with the bundled presets using `dynfetch -c default`, `dynfetch -c minimal`, and `dynfetch -c neon`. See `dynfetch --list-presets`.
- Config options use the CLI flag names without `--`, so `colorKeys` matches `--color-keys`. Quote values that contain spaces or start with `#`, because `#` starts a comment.
- CLI flags always override the config file, so test a single option on the command line before editing the file.
- Generate a known good starting point with `dynfetch --gen-config`.

## The animation does not play, or looks wrong

- Check the frame rate first: `--fps 0` renders a single still frame, and `--dynamic-interval` overrides `--fps` when set. The default is 15 fps.
- For the built in cube, `--logo-spin-speed-per-round` sets seconds per revolution (default 6) and `--logo-spin-tilt` sets the camera tilt (default 30 degrees).
- Widen the terminal. With `--logo-position auto`, dynfetch puts the logo on the left when the terminal is wide enough and on top otherwise.
- Frames are cropped or padded to `--logo-width` and `--logo-height`, never scaled. If art is cut off, raise those values or set them to 0 for natural size.
- Press Ctrl+C to stop the animation. The cursor and line wrap settings are restored on exit.

## A custom animation file is not found or renders badly

Named animations are searched in this order: `$DYNFETCH_ANIM_DIR`, `~/.config/dynfetch/animations/`, `./animations/` in the current directory, `/usr/local/share/dynfetch/animations/`, then `/usr/share/dynfetch/animations/`. `dynfetch --list-data-paths` and `dynfetch --list-logos` show what dynfetch can see.

- Test the file directly with `dynfetch --file path/to/name.anim` before relying on name lookup.
- Frames are separated by a line containing only `---`. A file without `---` is a single frame.
- Directives such as `name:`, `fps:`, `ramp:`, and `colors:` only parse in the header, before the first `---`. A `#` inside a frame is ordinary art.
- Limits are 512 frames, 1 MiB per file, and 400 by 200 characters per frame.
- Compare your file with `animations/template.anim`, which is a commented working example.
- Use `--file-raw` only when you want header directives ignored.

## Colours, icons, or bars look wrong

- dynfetch honours `NO_COLOR`. Unset it, or check whether your shell startup files set it.
- If output is black and white or breaks a prompt framework such as p10k instant prompt, run dynfetch before the prompt framework in your rc file, or use `dynfetch --pipe` for plain output.
- Key icons from `--key-type icon` or `--key-type both` need a Nerd Font. Missing glyphs usually mean the terminal font lacks them.
- Percentage bars are controlled by `--percent-type`, `--bar-width`, and the `--bar-char-*` options. Test with `--percent-type 1` for plain numbers to isolate bar rendering.

## A module is missing or shows a wrong value

- Modules with no available data are omitted, for example battery on a desktop, GPU without `lspci`, or display on a headless session. Check `dynfetch --list-modules` and `dynfetch --print-structure`.
- Test one module at a time, for example `dynfetch -s os:cpu:memory`, and add `--show-errors` to print detection errors.
- Use `dynfetch --stat` to see per module execution time if startup feels slow.
- For scripts and bug reports, `dynfetch --json` prints machine readable data with no animation or colours.
- Cross check the value in another system tool. Package counts come from the package managers found on the system, display falls back from `xrandr` to DRM sysfs, and desktop and window manager detection use the XDG session variables, so an empty `XDG_CURRENT_DESKTOP` can explain a missing desktop entry.

## Reporting a problem

Open an issue with your distribution, terminal, shell, dynfetch version, the exact command you ran, the full error message, and the smallest config, preset, or animation file that reproduces the problem. Include the output of `dynfetch --pipe` and, for layout problems, your terminal size. Remove private paths and host names before posting.
