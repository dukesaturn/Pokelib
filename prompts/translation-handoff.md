# Handoff: translating the Pokélib documentation

**How to use it.** Open a new session, paste **this whole file** and write, on a single line at the top: `LANGUAGE = <code>`. The work is one language per session.

| Code | Language | Target folder |
|---|---|---|
| `en` | English | `docs/md/en/` |
| `fr` | French | `docs/md/fr/` |
| `es` | Spanish | `docs/md/es/` |
| `pt` | Portuguese | `docs/md/pt/` |
| `de` | German | `docs/md/de/` |
| `ja` | Japanese | `docs/md/ja/` |
| `zh` | Chinese (Simplified) | `docs/md/zh/` |

If `LANGUAGE` is missing or not in the table, ask which one before starting.

---

## Context

Pokélib is a C++23 library for Pokémon games (`/home/what/Templates/pokelib`, not a git repository). The **reference documentation is the Italian one**, in `docs/md/it/`: it is complete, up to date and deliberately verbose. It must be translated into the chosen language **without shortening it**: same chapters, same sections, same examples, same tables.

Files to translate (35, about 36,000 words), with the same structure in `docs/md/<language>/`. The list below uses the names the files have today; the numbering of the whole documentation (see rule 10) is the source of truth, so always take the real names from `docs/md/it/`:

```
00-index.md  01-architecture.md
core/00-index.md  core/01-json.md  core/02-primitives.md  core/03-resources.md
guide/00-concepts.md  01-first-steps.md  02-events.md  03-pokemon.md  04-trainers.md
      05-items.md  06-battles.md  07-text-and-random.md  08-saving.md  09-your-content.md
      10-world.md  11-places-and-people.md  12-game-loop.md  13-data-editor.md
reference/00-index.md ... 07-events.md   (8 files)
porting/python/ (00-index.md, 01-python.md, 06-python-examples.md, guide/, reference/)
```

The three other files of `porting/python/` (`03-python-api-services.md`, `04-python-api-model.md`, `05-python-api-data.md`) are **generated** from the Python type stub by `python3 scripts/build_python_api.py`: do not translate them by hand. Add the language to `TEXT` and `DESCRIPTIONS` in that script (the labels and the one-line descriptions) and run it. The code blocks of `porting/python/` are checked by `porting/Python/tests/test_docs.py` (valid Python, existing `pokelib` names): keep them identical to the Italian ones.

Italian has one extra folder, `reference/`: translate it into every language.

## Rules

1. **Never translate** the **real** identifiers of the library, otherwise the code does not compile: names of Pokélib classes, interfaces, services and methods (`GameState`, `IBattleController`, `newGame`, `pokemonFactory()`), JSON keys (`inflictStatus`, `machines`), data ids (`charmander`, `route_1`), file names and shell commands.
   **Do translate**, in code blocks (and in the text that mentions them), all the names **invented for the example**, that is the classes, functions, variables, folders and files that the reader writes: for example `MyService` becomes `MioServizio` in Italian, `MiServicio` in Spanish, `MeuServico` in Portuguese, `MonService` in French, `MeinService` in German, `マイサービス` in Japanese, `我的服务` in Chinese (for `ja` and `zh`, use an identifier that is valid in the programming language, so only ASCII: in that case romanize, for example `MaiSabisu`/`WoDeFuwu`, and explain the meaning in the text). The same rule applies to `MyController`, `FirstMove`, `my_game/data`, `mio_gioco`, and so on. Use the same translated name throughout the file and across all files (keep a correspondence table and report it at the end).
   A name is never to be translated if it appears in `include/`, `src/`, `examples/` or `game_template/` of the project: when in doubt, check it with `grep -r` and leave it as it is.
2. In Mermaid diagrams, translate the visible labels and leave node ids and syntax untouched.
3. Keep titles, chapter numbering, anchors and table structure. Relative links stay relative to the same structure (`docs/md/<language>/...`). The anchors of internal links (`06-battles.md#lotte-in-un-gioco-a-fotogrammi`) derive from the titles: **recompute them from the translated title** (lowercase slug with hyphens; for `ja` and `zh` use the title as it is) and check that no link is broken.
4. At the top of every file there is a navigation line (`[English version](...) · [Indice](../00-index.md)`). Rewrite it like this: a link to the index in the translated language, plus a link to the Italian version (`[Italiano](../../it/guide/NN-name.md)`), and to the other already translated files only if they exist.
5. Tone: the same as the Italian text, direct and didactic, aimed at whoever writes the game (use the informal "you", or the equivalent informal-polite form of the language). Pokémon terms: use the official ones of the language (for example "Pokémon Center" / "Centre Pokémon" / "ポケモンセンター" / "宝可梦中心"); leave established programming terms in English (enum, callback, seed, JSON, observer).
6. Numbers and facts that must stay the same as in Italian: 151 species, 293 moves, 46 events, 461 tests, names and order of the chapters. Do not add or remove content. If you find an error or an inconsistency in the Italian, **report it at the end**, do not silently fix it in the translation (and do not modify `docs/md/it/`).
7. Do not touch code, `data/`, `tests/`, `porting/`, `game_template/` or the memory files.
8. The `README.md` in the root stays **a single one, in English**: do not create translated READMEs or READMEs in subfolders. Do remember to add the new language to the index/languages line of the README if there is a "Documentation" section, with a link to `docs/md/<language>/index.md`.
9. One language per session. Do not translate the others.
10. **Everything is numbered.** In `docs/md/it/` every file, not only the chapters of `guide/` and `reference/`, carries a numeric prefix in its name (index, architecture, `core/` and so on), and the numbering is done by hand by the project owner. The translation must mirror it exactly: same file names with the same numeric prefixes, same order, same numbers in titles and links. Never invent, change or skip a number, and never renumber `docs/md/it/`. If, when you list `docs/md/it/`, some file still has no numeric prefix, stop and report which ones before translating anything.

## Special case: `LANGUAGE = en`

`docs/md/en/` already exists but it is **old**: it uses numbering 01-12 without chapter 0, has no `reference/` and lacks the latest changes. It must be **replaced**, not updated piece by piece:

1. Translate from `docs/md/it/` as for the other languages, with the **same numbering and the same file names as Italian** (`guide/03-pokemon.md`, `guide/09-your-content.md`, ...).
2. When you are done, delete the old English files that no longer have a counterpart (for example `guide/02-pokemon.md`, `08-your-content.md`, `10-places-and-people.md` ...).
3. Then fix the `[English version](../../en/guide/...)` links at the top of the Italian files and the `docs/md/en/...` links in `README.md`, which point to the old names: they must point to the new ones.
4. The documentation has no changelog file: do not create one.

## How to work

1. List the files of `docs/md/it/` and create `docs/md/<language>/` with the same subfolders.
2. Translate one file at a time, in the order of the numbering of `docs/md/it/` (index first, then the rest as numbered; if the order is unclear: index, `guide/*`, `reference/*`, `core/*`, architecture, `porting/01-python.md`). Write every file in full (do not summarize, do not leave "as above").
3. Long files (`00-concepts.md`, `06-battles.md`, the `reference` files): if they do not fit in a single write, split them by sections, but the final result must be the whole file.
4. At the end, verify:
   - same number of files as `docs/md/it/` (`find docs/md/it -type f | wc -l` against `docs/md/<language>`);
   - every file name, including its numeric prefix, is identical to the Italian one;
   - every file has the same number of code blocks (` ``` `) as the Italian original;
   - no broken relative link (check with a script, `python3 -I`, that every `](path.md#anchor)` points to an existing file and heading);
   - no Italian text left in the translated file, apart from proper names.
5. Report briefly: translated files, the table of translated example names, any inconsistencies found in the Italian, uncertain links or terms.

Do not commit anything (the folder is not a repository). Reply in Italian.
