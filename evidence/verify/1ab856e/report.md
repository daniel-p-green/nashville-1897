# Check of 1ab856e

**Result: NOT PASSED.** 7 failing, 1 not checked.

2026-12-23, compared with `None`. Pictures and films are on this computer in `captures/verify/1ab856e/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| The crowd at the main entrance (plate 46) (plan) | pass | **fail** | pass | pass | pass | One woman where plate 46 shows a dense crowd of dozens at the booths. Same as before this change; the crowd's placing was not touched. |
| Visitors on the walks (plate 42) (by eye) | pass | **fail** | pass | pass | pass | The nearest pair look natural from behind, and the man's coat collar sits flat. Plate 42 shows scores of people along these walks and we show about ten. Same as before this change. |
| Visitors at conversation distance (no photograph) | **fail** | pass | pass | **fail** | **fail** | Not good enough. Daniel, 2026-12-23: the people 'look super weird', the scene 'is not photorealistic', it 'looks like low budget video game still'. Enlarged, that is right: skin is painted by formula, hair is one solid lump, blouses look like clay, grass is flat tufts on a smooth bank. The belt, tie and round elbow are fixed, but the neck ribbon on the older woman still has a ragged edge and the inside of the elbow has a dark nick. Better than checkpoint 11, and still short of the bar. |

## In a real browser

Load on the computer at the end: 5.5.

- **walk**: 26 passed, 0 failed
- **opening**: 17 passed, 0 failed
- **compare**: 8 passed, 0 failed
- **shapes**: 5 passed, 0 failed
- **picture**: 12 passed, 0 failed
- **speed**: 7 passed, 0 failed

## Speed, memory and size


Apple M5 Max, 2880 x 1800 pixels, load 5.5 to 5.8.

| What | Measured | Goal | |
|---|---|---|---|
| Cold: until walking is smooth | 5.81 s | 8 s | pass |
| Warm: until walking is smooth | 2.81 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 17.5 ms | 18.5 ms | pass |
| Longest frame | 17.7 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 3949 MB | 3500 MB | **fail** |
| World memory | 208 MB | 256 MB | pass |
| Download, as stored | 20 MB | 24 MB | pass |
| Download, compressed | 18.9 MB | 16 MB | **fail** |

## Biggest remaining issue

Not written yet.

## Decision for Daniel

None.

## Everything that failed

- The crowd at the main entrance (plate 46): placement
- Visitors on the walks (plate 42): placement
- Visitors at conversation distance: silhouette
- Visitors at conversation distance: material
- Visitors at conversation distance: light
- speed: Browser memory at peak
- speed: Download, compressed

## Not checked

- film
