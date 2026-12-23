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

- "Smooth" is the first moment after the page says it is ready that is followed by 50 frames within one second.
- "Cold" makes the browser compile the graphics programs afresh. It does not include internet download time; everything is served from this computer.
- A measurement on a busy computer (load above 0.6 per core) is marked provisional. It is kept, but it is not a verdict.
- Goals live in `tools/verify/goals.json`. Tighten freely. Loosening one is Daniel's decision.
- These figures are for this Mac only. Safari, Firefox, phones and weaker graphics are unmeasured.

## Budgets for work in progress

The world holds at most 3,000,000 vertices; it uses 2,529,240. People may add 500,000 in place of the old ones, trees 150,000, Vanity Fair 130,000, the opening 60,000. That does not all fit, so each piece reports its count before it is combined.

Latest results: the newest folder in `evidence/verify/`.
