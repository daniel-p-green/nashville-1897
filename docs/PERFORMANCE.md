# Speed, memory and size

The orchestrating session owns these. They are measured after every integration with `tools/verify/verify.sh speed`, on a real walk in a real browser, and a regression is fixed before new work is added.

**The aim: steady 60 frames a second at High on Daniel's Mac**, in a 1440 x 900 window at double density (2880 x 1800 pixels).

| What | Goal | Why this number |
|---|---|---|
| Cold opening, until walking is smooth | 8 s | The limit the browser test has always used |
| Warm opening, until walking is smooth | 6 s | Checkpoint 09 was ready in 4.9 to 5.4 s when quiet, before any settling |
| Median frame | 17 ms | 60 a second |
| 95 frames in 100 | 18.5 ms | No visible unevenness |
| Longest frame while walking | 50 ms | Nothing that reads as a stutter |
| Frames slower than 25 ms | 1% | |
| Browser memory at peak, all its processes | 3,500 MB | Provisional: set from the first quiet measurement |
| World memory | 256 MB | 203 MB today, with room for people and trees |
| Download as stored / compressed | 24 / 16 MB | 17.5 MB today; the new people alone want 15.8 MB, so this will force a decision |

- **Two ways in are timed apart.** Most visitors come through the front page and the opening; a link to a stop goes round both. Until 23 December 2026 only the link was timed, so earlier opening times (up to checkpoint 11) are for the link alone. For the front page we add the wait until it draws smoothly to the wait between Skip and smooth walking; time spent watching the opening is not counted.
- **People are switched on for the speed check**, though the page opens without them, because that is the heavier case and the one earlier checkpoints were measured in. `PEOPLE=off node tools/verify/perf.mjs CHROMIUM OUT.json` measures what a first-time visitor gets.
- "Smooth" is the first moment after the page says it is ready that is followed by 50 pictures within one second. Pictures are counted when the engine draws them, not when the screen refreshes.
- Every figure must be taken at High, and the check fails if the page stepped down on its own.
- "Cold" makes the browser compile the graphics programs afresh. It does not include internet download time; everything is served from this computer.
- A measurement on a busy computer (load above 0.6 per core) is marked provisional. It is kept, but it is not a verdict.
- Goals live in `tools/verify/goals.json`. Tighten freely. Loosening one is Daniel's decision.
- These figures are for this Mac only. Safari, Firefox, phones and weaker graphics are unmeasured.

## Budgets for work in progress

The world holds at most 3,000,000 vertices; checkpoint 12 uses 2,460,071, because the visitors now arrive in a file of their own. At most 4,400 collision boxes, of which 4,185 are used; any beyond that are dropped without a word, so count them (`nObs`). Each piece reports its count before it is combined.

Latest results: the newest folder in `evidence/verify/`.

## Found on 23 December 2026

- **Memory ran away in Chrome on a Mac (over 100 GB asked for within seconds).** WebGL takes a triangle's flat value from its last corner; Apple's Metal takes it from the first. The browser made up the difference by rewriting the world's 8.3 million indices, draw after draw. `web/shell.js` now asks for the first corner (`WEBGL_provoking_vertex`), and `tests/run.mjs` checks that all three corners agree. It most likely caused the stalls in the opening (they stopped with the fix) and may explain the full swap on this Mac. Checkpoint 09 has the same fault.
- **A page that never opened.** The browser refuses `?:` between structures in a shader; native drawing accepts it. Run `verify.sh page --parts walk` after every shader change.
- If a measurement looks wrong, first see whether another session is using a browser: the lock lets one run at a time, but a loop in another session can hold up every other check.
- **The baked light travelled unpacked**, at 8.7 MB. `web/ao.z` halves each value, stores the difference from its neighbour and deflates: 4.0 MB, and no value moves by more than one step in 255. Do not leave an old `web/ao.bin` beside it, or the size check counts both.
