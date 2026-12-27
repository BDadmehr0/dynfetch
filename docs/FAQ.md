# dynfetch FAQ

## What is dynfetch?

Dynfetch is a C project with a terminal interface, animations and presets. The entry point is `main.c`, shared code is in `src`, and translations live in `docs/i18n`.

## Where should I start?

Read the README for build and usage instructions, then read [first-pr.md](first-pr.md) if you plan to contribute. Contribution rules are in `CONTRIBUTING.md`.

## How do I build it?

The project provides both `CMakeLists.txt` and a `Makefile`. Follow the README for the supported build route on your operating system and keep build output out of your commit.

## Where do animations and presets live?

Animations are in `animations` and presets are in `presets`. When you add one, follow the naming and format of the existing files and mention the new file in your pull request.

## The build fails. What should I check first?

Check your compiler version, confirm you followed the README steps for your operating system, and try a clean build directory. Include the full compiler output when you report the problem.

## What should I include in a bug report?

Include your operating system, terminal, compiler version, the command you ran, what you expected, what happened and any error output.
