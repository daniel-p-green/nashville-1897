# How verification is stored

Each run has a folder here: `judgement.json` (what a person saw in each view), `page.json` (browser), `speed.json`, `film.json`, `route.csv` (the walk) and `report.md`. Every record carries a `build` stamp, worked out from the files in `src/` and `web/` and the script that did the checking. The report counts a record only if its stamp matches the files that are here now and the check ran to its end; otherwise it says NOT FINISHED. Records made before 23 December 2026 have no stamp, so their reports stand as written and cannot be made again.

The pictures and films are in `captures/verify/RUN/`, which stays on this computer.
