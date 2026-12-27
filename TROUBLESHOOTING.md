# Troubleshooting

Common problems when building or running dynfetch, and how to fix them.

## The build fails

- Install the build dependencies listed in the README for your distribution.
- Run the build from a clean checkout so stale objects do not hide the real error.
- Copy the first compiler error, not the last one, when reporting the problem.

## The animation looks broken or misaligned

- Make the terminal wider. Small windows can clip the ASCII art.
- Use a monospace font with good Unicode and box drawing coverage.
- Check that your terminal supports true colour if colours look flat or wrong.

## My configuration is ignored

- Confirm the config file is in the location described in the README.
- Check for typos in key names and restart dynfetch after editing.
- Try a preset from the presets folder to rule out a broken custom config.

## System information is missing or wrong

- Some fields depend on tools or files being present on your system. Install the helpers named in the README.
- Run dynfetch directly in a terminal rather than through a pipe, as some detection needs a real TTY.

## Still stuck?

Open an issue with your distribution, terminal emulator, dynfetch version, and the exact command you ran.
