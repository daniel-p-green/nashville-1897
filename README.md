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
| P | picture quality: Low, Standard, High or Film, with what it is running on; and Show people, which is off to begin with |
| E | read about the nearest place |
| V | sound on or off; it starts with your first click, and the browser remembers the choice |
| R | back to the last stop |
| Esc | close |

Add `?stop=parthenon` (or any id in `web/places.js`) to start at a stop. Three stops offer a comparison with the 1897 photograph: `memphis` (S36), `blue-grotto` (S29) and `see-saw` (S39).

## Build and test

Needs Homebrew `llvm`, `lld` and `sdl3`, and Node. The build downloads nothing.

| Command | Does |
|---|---|
| `make` | builds the native program, the baked light (about 40 s) and the browser module |
| `make test` | movement and whole-site tests |
| `node tests/browser.mjs CHROMIUM OUTDIR walk` | the real page in a Chromium you already have; also `compare`, `shapes`, `picture`, `speed`. Set `PORT` to test another copy's server |
| `node tools/soundcheck.mjs`; `node tools/soundwalk.mjs CHROMIUM [OUTDIR]` or `... CHROMIUM --route route.csv OUT.wav` | writes each sound, a 38 s walk, or the sound of a recorded walk as WAV files, with their levels |
| `node tools/mapcheck.mjs` | site plan against the second map and printed dimensions |
| `tools/pairs.sh OUTDIR` | the three photographs beside the same views |
| `./out/shoreline tour LIST OUTDIR 1920 1080` | stills; `node tools/tourlist.mjs` prints a list of the stops |

If you change any building or planting, run `make` before opening the page. The baked light is tied to the exact world and is ignored if it does not match, which makes everything look flat.

## Showing people

The fair opens without its visitors. Daniel chose this on 23 December 2026, for now: up close they are still a little unsettling. Tick Show people in the picture settings (P) to bring them in; the browser remembers it. Their voices and footsteps come and go with them, and their file (`web/folk.z`, 6 MB) is fetched only when they are wanted. A link ending in `people=on` or `people=off` settles it for that visit alone.

## Picture quality

High is the starting level (Standard on phones and small windows). If a level the page chose runs slowly, it steps down and says so. A level the visitor chose is left alone, and they are told once. The choice is kept in that browser only.

| | drawn at (1440 x 900 window, 2x screen) | shadow maps near / far | edge smoothing | graphics memory, about |
|---|---|---|---|---|
| Low | 1440 x 900 | 1024 / 2048 | 2x | 355 MB |
| Standard | 2160 x 1350 | 2048 / 2048 | 4x | 490 MB |
| High | 2880 x 1800 | 2048 / 4096 | 4x | 655 MB |
| Film | 4320 x 2700 | 4096 / 8192 | 4x | 1,375 MB |

Memory is the page's own count of what it asked for, because browsers do not report the real figure. Levels are the `LEVEL` table in `src/app.cpp`. `LEVEL=3 ./out/shoreline shot ...` takes stills at a level.

`./out/shoreline profile 2880 1800 72.6 25.6 0.35` prints the milliseconds spent in each drawing pass from a map position and heading.

After any change to the shapes, run `./out/shoreline bake web/ao.z` (about 40 seconds). It works out, for each corner of every building, how much sky it sees and how much light the sunlit gravel, grass and walls around it throw back, with their colour, over two bounces. The sun does not move, so none of this costs time while walking. Trees and visitors are not part of the bake. The baked light carries the world's fingerprint and is ignored if it no longer matches.

## Surfaces

Every surface is first painted by the engine at start-up (`src/paint.hpp`). Eight are then replaced by, or mixed with, photographed ones from `web/scans`: plaster, gravel, lawn, bark, wool, linen, beaded boards and deck planks. If a file is missing, the painted surface stays.

The photographs come from [Poly Haven](https://polyhaven.com) under CC0 1.0: `white_stucco`, `gravel_floor_02`, `leafy_grass`, `bark_brown_02`, `caban`, `rough_linen`, `white_planks_clean` and `weathered_planks`. They are modern materials used for texture. They are not evidence of what the 1897 surfaces looked like; the colours are still the ones in the ledger.

The visitors' bodies start from the base mesh and shape files of [MakeHuman](https://github.com/makehumancommunity/makehuman), CC0 1.0, at commit `a8bc2d5`. `tools/folk` shapes 23 invented people from it, cuts their 1897 clothes, hair and hats in code, and packs them into `web/folk.z`, which the page fetches once the world is under way. To make them again: `make folk MH=path/to/makehuman/data`. The original files are not kept here.

`./out/shoreline pack ORIGINALS web/scans` makes the packed files (needs `ffmpeg`). It evens out blotches so tiling does not show and keeps the average colour of the painted surface. `PAINTED=1 ./out/shoreline shot ...` takes a still without them.

## Where things are

- `src/` the world and renderer. `plan.hpp` is the traced plan, `fair.hpp` and `quarter.hpp` the buildings, `plants.hpp` the planting, `shaders.hpp` the materials and light.
- `web/` the page. `places.js` holds the stops and their text. `local-reference/` holds photograph copies and is for this computer only.
- `evidence/ledger.md` what is documented and what is guessed.
- `checkpoints/03-s36-milestone` the finished shoreline proof; `06-walkable-fairground` the first full fairground; `10-close-up` sculpture, sound, grown trees, bounced light and the opening from 2026; `11-people-and-streets` visitors shaped from real body forms, Vanity Fair rebuilt from the guides and newspapers, and the western buildings; `12-crowds-and-lake` this version, and the one later checks compare with, with fuller crowds placed from plates 42 and 46, Lily Lake seen from the west bank, the Illinois dome, and the fixes from the independent audit corrected from S39 and S29.
- `docs/PRODUCT.md`, `docs/DESIGN.md`, `docs/PERFORMANCE.md` what good looks like and the speed goals.
- `tools/verify/` the one way to check a version: `verify.sh pictures`, `page`, `speed`, `film`, `report`, `selftest`. Results are in `evidence/verify/`.
- `logs/timeline.txt` setup and working times.

## Picking it up again

Read the ledger, then `make test`. The next jobs, in order: fuller crowds and more varied faces; the remaining plan-only buildings; the Knights of Pythias conflict in S29; interiors.

## How changes land

Work happens on a branch and reaches `main` through a pull request. Before opening one, run `make test`, and the browser checks if the page or the drawing changed. A pull request says what changed, what was checked, what is documented and what is guessed, and shows a still when the picture changed.

The repository holds code, notes, rendered stills and the packed CC0 surfaces. Research scans and 1897 photographs stay on the computer that has them; with the `Research` folder beside this one, `tools/refs.sh` makes the copies the page uses. Without them everything runs except the photographs and comparisons.
