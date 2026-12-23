# Nashville 1897

A walkable C++20 / WebAssembly world of the 1897 Tennessee Centennial Exposition. This applies to every session and every helper working here.

Read before you change anything:

- [docs/PRODUCT.md](docs/PRODUCT.md): what we are making, the history we carry, rights, and whose decision is whose
- [docs/DESIGN.md](docs/DESIGN.md): how it should look, move and sound, and how to judge a picture
- [docs/PERFORMANCE.md](docs/PERFORMANCE.md): the speed, memory and size goals, and the last measured figures
- [evidence/ledger.md](evidence/ledger.md): what each part rests on

## Before you say something is done

Use the `verify` skill (`.claude/skills/verify/SKILL.md`, entry point `tools/verify/verify.sh`). Passing tests are not proof that it looks right. Look at the pictures it makes, beside the photographs. Report failures as failures.

## Working here

- The project is in `~/Downloads/Nashville 1897`, outside iCloud. Quote the path. Do not make working copies under Documents or Desktop.
- One job, one branch, one working copy under `threads/`. Change only the files your job names. The orchestrating session combines the work. Never `git stash`; never merge to `main` without Daniel's word.
- `../Research` is read-only and never enters git. No downloads, installs, publishing or spending without Daniel's yes.
- After a change of shape: `make`, which rebakes the light. Never run `./out/shoreline` with no command; it opens a window.
- Share the computer: one bake and one browser check at a time (both scripts queue), close every browser you start, even when a script fails, and keep big files out of the folder.
- Report what is still weak. Mark guesses `INFER`.
