# Check of 374e045

**Result: NOT PASSED.** 5 failing, 1 not checked.

2026-12-23, compared with `checkpoints/10-close-up`. Pictures and films are on this computer in `captures/verify/374e045/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| The crowd at the main entrance (plate 46) (plan) | pass | **fail** | pass | pass | pass | One man where plate 46 shows a dense crowd of dozens at the booths. Same as before this change; the crowd's placing was not touched. |
| Visitors on the walks (plate 42) (by eye) | pass | **fail** | pass | pass | pass | The nearest pair now have natural proportions. Plate 42 shows scores of people along these walks and we show about ten. Same as before this change. |
| Visitors at conversation distance (no photograph) | pass | – | pass | **fail** | pass | Natural heads, necks, eyes and shoulders where the old figures were mannequins. Still weak at 1.5 m: sleeves crinkle like paper instead of hanging in gathers, skin is smooth and doll-like, and the two women have nearly the same face, age and hairstyle. |

## In a real browser

Load on the computer at the end: 7.7.

- **walk**: 26 passed, 0 failed
- **opening**: 17 passed, 0 failed
- **compare**: 8 passed, 0 failed
- **shapes**: 5 passed, 0 failed
- **picture**: 12 passed, 0 failed
- **speed**: 7 passed, 0 failed

## Speed, memory and size


Apple M5 Max, 2880 x 1800 pixels, load 7.7 to 7.7.

| What | Measured | Goal | |
|---|---|---|---|
| Cold: until walking is smooth | 5.56 s | 8 s | pass |
| Warm: until walking is smooth | 2.75 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 18.5 ms | 18.5 ms | pass |
| Longest frame | 18.7 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 3691 MB | 3500 MB | **fail** |
| World memory | 208 MB | 256 MB | pass |
| Download, as stored | 23.4 MB | 24 MB | pass |
| Download, compressed | 19.1 MB | 16 MB | **fail** |

## Biggest remaining issue

The people are too alike and their sleeves crinkle close up; the entrance and walks are far emptier than the photographs.

## Decision for Daniel

Compressed download is 19.1 MB against the 16 MB goal, 5.4 MB of it the people. Keep the detail or make them simpler?

## Everything that failed

- The crowd at the main entrance (plate 46): placement
- Visitors on the walks (plate 42): placement
- Visitors at conversation distance: material
- speed: Browser memory at peak
- speed: Download, compressed

## Not checked

- film
