---
name: verify
description: Check the Nashville 1897 world before calling any change done - same-camera before/after pictures beside the 1897 photographs, real-browser walking, map, sound and return, speed and memory goals, and the 30-second before/after walk. Use after every integration, before every pull request or checkpoint, and whenever someone asks whether it looks right or still runs well.
---

# Verify

The question is **would a person standing there believe it**, not "do the tests pass". A changed pixel is not a fault and a passing test is not proof.

One entry point, from the project folder:

```
tools/verify/verify.sh pictures   # fixed cameras: 1897 photograph | before | after; Standard and Film for the marked views
tools/verify/verify.sh page       # real browser: W A S D, map, stops, comparison, screen sizes, picture levels, sound, return
tools/verify/verify.sh speed      # opening, frame times, memory, download, against tools/verify/goals.json
tools/verify/verify.sh film       # 30 seconds at 1920 x 1080 on one recorded walk, before and after
tools/verify/verify.sh report     # writes evidence/verify/RUN/report.md
tools/verify/verify.sh selftest   # after changing anything in tools/verify: proves the report cannot pass on crashed, missing or stale checks
```

"Before" is the newest checkpoint; choose another with `--before checkpoints/NAME`. For a small change use `pictures --only s36,parthenon`.

## What to do

1. Build (`make`) so the baked light matches the shape. The harness stops if the light is missing.
2. Run `pictures`. **Open every sheet** in `captures/verify/RUN/`. For each view fill in `evidence/verify/RUN/judgement.json`: silhouette, placement, proportion, material, light, each `true`, `false` or `"n/a"`, and one plain sentence of what you see. Leave `null` for anything you did not look at. `docs/DESIGN.md` says how to judge.
3. Run `page`, then `speed`. Run them one at a time. If the computer is busy the speed report says "provisional": repeat it when it is quiet, and never quote it as a pass or a fail.
4. At a milestone, run `film`, and watch it.
5. Write `_summary` into `judgement.json` with `issue` (the biggest thing still wrong) and `decision` (what Daniel must choose, or "None"). Run `report`.

A check counts only if it ran to its end on the build that is here now. After any change to `src/`, `web/` or the checking scripts, run the checks again: the report will say NOT FINISHED until you do. That is the report working, not a fault in it.

## Rules for judging

- **S36 and S39** are solved cameras. Alignment counts.
- **S29 has a known conflict** with the plan: since the camera was moved to the west bank (Daniel, 23 December 2026) the Knights of Pythias dome lands 168 px too far left, and the castle tower stands 59 px too high. Report both as known. Never move a building to hide it.
- Views marked "by eye" have no solved camera. Judge character and proportion, never alignment.
- **Museum guide pictures** (page 14: Athena, the bandstand) are for looking only. Their sheets stay in `captures/`, out of git and out of anything shared.
- Judge people at 1.5, 6 and 30 m. "Good for a game" is a fail.
- Use the same camera, lens, shape, moment and picture level on both sides. If a camera must change, change it in `views.json` for both and say so.
- Someone who did not make the change should judge it when it matters.
- An honest fail is a good result. Do not relax a goal or a view to turn it green; changing `goals.json` is Daniel's decision.

## Manners

One browser and one bake at a time; the scripts queue. Every script closes its own browser, and `speed` stops itself after 170 seconds or at 12 GB. If you write a new one, do the same.

## A native picture does not prove the page opens

The browser refuses some shader code that desktop graphics accept (for example `?:` between structures). On 23 December 2026 the grown trees looked right in every native picture while the page could not open at all. After any change to a shader, run `verify.sh page --parts walk` before calling it done or handing it over.
