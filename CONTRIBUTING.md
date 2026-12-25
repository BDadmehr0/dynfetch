# Contributing to dynfetch

Thanks for helping with dynfetch. Small, focused changes are welcome, especially fixes, tests, and documentation.

## Before you start

- Search the open issues first. If an issue matches your idea, comment on it to claim it before you start work.
- For a new feature, open an issue first so the approach can be discussed.
- Keep one change per pull request.

## Build and test

You need a C compiler, `make`, and the ncurses development headers. On Debian or Ubuntu:

```bash
sudo apt install build-essential libncurses-dev
```

Then build and run the tests:

```bash
make
make test
./dynfetch --help
```

Please make sure `make` and `make test` pass before opening a pull request, and say in the pull request if you could not run them.

## Code style

- Match the style of the file you are editing: indentation, brace placement, and naming.
- Keep functions small and give new options a short help entry in `--help` output.
- Avoid adding new dependencies without discussing it in an issue first.
- Update the README or docs when behaviour, options, or config keys change.

## Your first pull request

New to contributing? Follow the short guide in [docs/first-pr.md](docs/first-pr.md). It walks through claiming an issue, forking, branching, testing, and opening the pull request.

## Reporting bugs

Use the bug report template. Include your distro, terminal, dynfetch version or commit, the exact command you ran, what you expected, and what happened instead.
