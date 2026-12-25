# README translations

Translations of the main [README](../../README.md) live in this directory:

| Language | File | Status |
|:--|:--|:--|
| English | [`../../README.md`](../../README.md) | source of truth |
| فارسی (Persian) | [`README.fa.md`](README.fa.md) | complete |
| Español (Spanish) | [`README.es.md`](README.es.md) | complete |
| 简体中文 (Simplified Chinese) | [`README.zh-CN.md`](README.zh-CN.md) | complete |
| Deutsch (German) | [`README.de.md`](README.de.md) | complete |
| Русский (Russian) | [`README.ru.md`](README.ru.md) | complete |

## Adding a new language

1. Pick a [BCP 47](https://www.rfc-editor.org/info/bcp47) tag and name the file
   `README.<tag>.md` (use the script subtag for Chinese: `zh-CN`, `zh-TW`).
2. Copy the English `README.md` into `docs/i18n/README.<tag>.md`, then translate.
3. Keep the language switcher line at the top, with your language marked in bold and
   every other language linked to its file.
4. Adjust relative links: files that live in the repository root need `../../`
   (`../../LICENSE`, `../../animations/template.anim`, `../../presets/...`), and the
   demo image is `../../docs/demo.gif`.
5. Keep in-page links working: each translated heading is preceded by an English
   anchor such as `<a id="installation"></a>`, so the table of contents and
   cross-references keep working in every language.
6. Add your file to the table above and to the "Translations" section of the main
   `README.md`.
7. Run the checker:

   ```bash
   ./scripts/check-translations.sh
   ```

## Translation rules

- **Do not translate** option names, module keys, preset names, file paths, commands,
  environment variables, or the contents of code blocks. `--logo-type`, `config.conf`,
  `--percent-type` and friends stay exactly as they are, otherwise copy-paste breaks.
- Translate prose, headings, table headers, FAQ questions and the descriptive part of
  option tables. Table cells that only contain a flag or value stay English.
- Keep the badge block, `<picture>` block and the trailing keywords section (the
  keywords can be translated, but keep the English ones too — they help search).
- Prefer natural phrasing over literal translation; add a short note if a translator
  choice is unusual.
- When the English README changes, update the translation or add a
  `> ⚠️ This translation is out of date` note at the top. Partial updates are better
  than none.

## Why bother

Most visitors who bounce off the project do so because the README is English-only.
A translation is a one-file PR that makes dynfetch discoverable for a whole language
community — one of the best "good first issue" contributions available.
