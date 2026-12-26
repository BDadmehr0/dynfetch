# Troubleshooting dynfetch

Use this guide when dynfetch does not build, does not start, or shows system information or animations incorrectly. Change one thing at a time and rerun dynfetch after each check.

## Record your setup first

Note your operating system and version, terminal emulator, shell, compiler, and the dynfetch commit or release you are using. If you changed a preset or configuration file, keep a copy of it before testing.

## The build fails

1. Start from a clean checkout so that old build files cannot hide the real error.
2. Confirm that the compiler and build tools required by the README are installed and available on your `PATH`.
3. Build with the method documented for your platform, using either the `Makefile` or `CMakeLists.txt` as directed.
4. Read the first error in the output rather than the last one. Later errors are often caused by the first failure.
5. If the error names a missing header or library, install the development package for that dependency, then configure the build again.

## dynfetch does not start

- Run the built executable from a terminal so that error messages remain visible.
- Check that the file is executable and that you are running the copy you just built, not an older copy elsewhere on your `PATH`.
- Temporarily move your dynfetch configuration and custom presets aside. If dynfetch starts with the defaults, restore your files one at a time to find the entry that causes the failure.

## Information or animations look wrong

- Try a wider terminal window and a font with the symbols dynfetch needs. Narrow windows and missing glyphs can make correct output look broken.
- Compare the result with the default preset before testing a custom preset.
- Check whether the value is wrong in other system tools as well. That helps separate a dynfetch problem from a problem with the data source.
- For animation problems, note the animation name, terminal, and whether the problem happens every run or only sometimes.

## Reporting a problem

Open an issue with the setup details above, the exact command you ran, the full error message, and the smallest preset or configuration that reproduces the problem. Remove private paths and host names before posting. A screenshot helps for layout problems, but please also include the command and terminal size in text.
