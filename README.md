# Nashville 1897

A walkable C++20 model of the Tennessee Centennial Exposition, running in a desktop browser. Private and local: nothing here has been published.

## Open it

```bash
node tools/serve.mjs
```

Then go to http://127.0.0.1:8197/. If the port is busy it is probably already running.

| Key | Does |
|---|---|
| W A S D or arrows, Shift | walk, hurry |
| Drag | look around |
| M | map; choose any of 20 stops |
| E | read about the nearest place |
| R | back to the last stop |
| Esc | close |

Add `?stop=parthenon` (or any id in `web/places.js`) to start at a stop. Three stops offer a comparison with the 1897 photograph: `memphis` (S36), `blue-grotto` (S29) and `see-saw` (S39).

## Build and test

Needs Homebrew `llvm`, `lld` and `sdl3`, and Node. Nothing is downloaded.

| Command | Does |
|---|---|
| `make` | builds the native program, the baked light (about 25 s) and the browser module |
| `make test` | movement and whole-site tests |
| `node tests/browser.mjs CHROMIUM OUTDIR walk` | the real page in a Chromium you already have; also `compare`, `shapes`, `speed` |
| `node tools/mapcheck.mjs` | site plan against the second map and printed dimensions |
| `tools/pairs.sh OUTDIR` | the three photographs beside the same views |
| `./out/shoreline tour LIST OUTDIR 1920 1080` | stills; `node tools/tourlist.mjs` prints a list of the stops |

If you change any building or planting, run `make` before opening the page. The baked light is tied to the exact world and is ignored if it does not match, which makes everything look flat.

`./out/shoreline profile 2880 1800 72.6 25.6 0.35` prints the milliseconds spent in each drawing pass from a map position and heading.

After any change to the shapes, run `./out/shoreline bake web/ao.bin` (about 25 seconds). The baked light carries the world's fingerprint and is ignored if it no longer matches.

## Where things are

- `src/` the world and renderer. `plan.hpp` is the traced plan, `fair.hpp` and `quarter.hpp` the buildings, `plants.hpp` the planting, `shaders.hpp` the materials and light.
- `web/` the page. `places.js` holds the stops and their text. `local-reference/` holds photograph copies and is for this computer only.
- `evidence/ledger.md` what is documented and what is guessed.
- `checkpoints/03-s36-milestone` the finished shoreline proof; `06-walkable-fairground` the first full fairground; `07-light-and-people` this version.
- `logs/timeline.txt` setup and working times.

## Picking it up again

Read the ledger, then `make test`. The next jobs, in order: the pediment sculpture and door detail up close; the 40 plan-only buildings, starting with Vanity Fair; the Knights of Pythias conflict in S29; interiors.

## How changes land

Work happens on a branch and reaches `main` through a pull request. Before opening one, run `make test`, and the browser checks if the page or the drawing changed. A pull request says what changed, what was checked, what is documented and what is guessed, and shows a still when the picture changed.

The repository holds code, notes and rendered stills only. Research scans and 1897 photographs stay on the computer that has them; with the `Research` folder beside this one, `tools/refs.sh` makes the copies the page uses. Without them everything runs except the photographs and comparisons.
