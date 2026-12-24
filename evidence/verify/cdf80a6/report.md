# Check of cdf80a6

**Result: NOT PASSED.** 11 failing, 1 not checked.

2026-12-23, compared with `../../checkpoints/11-people-and-streets`. Pictures and films are on this computer in `captures/verify/cdf80a6/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| Memphis and the Parthenon from the garden island (solved) | pass | pass | pass | pass | pass | No people in this view and no change seen. The reference picture is not on this computer, so the marks are carried over from the earlier comparison. |
| Bird's-eye from the west (solved) | pass | pass | pass | pass | pass | Seen from above, people stand in small groups on the walks. Buildings unchanged. The reference picture is not on this computer, so the marks are carried over from the earlier comparison. |
| Memphis across Lily Lake (solved, held to the bank on the plan) | pass | **fail** | **fail** | **fail** | pass | The bridge and the lakeside walk now carry a crowd. From this height the people left of the bridge read as a line along the water's edge. The rest is unchanged: too much lawn, too little open water, dome too far right, straw-yellow reeds. The reference picture is not on this computer, so this repeats the earlier comparison. |
| | | | | | | *Known conflict: the photograph and plan M01 disagree about where the camera stood. The Knights of Pythias dome lands 124 px out. Not a new fault; do not move anything to hide it.* |
| Pallas Athena and the Parthenon's east front (by eye) | pass | pass | pass | pass | pass | Strollers now cross in front of the Parthenon, one with a white parasol near the statue; the photograph shows nobody. Face, hands and folds of the statue are still soft up close, and our stop is further back than the photograph. |
| Bandstand, flagstaff and the Parthenon (by eye) | pass | pass | pass | pass | pass | Couples now walk behind the bandstand. A woman's head and a hat are cut off by the bottom edge of the picture, which looks like a mistake from this camera. The dome shows hard facets, and nobody is playing. |
| The crowd at the main entrance (plate 46) (plan) | pass | pass | pass | pass | pass | About twenty people now press round the booths with their backs to us, three black parasols and one white among them, and a couple stands apart at the left as in the photograph. Still short of it: the photograph has more people and deeper ranks, and ours stand more upright and evenly lit. |
| Visitors on the walks (plate 42) (by eye) | **fail** | **fail** | **fail** | pass | pass | No better, and the foreground is emptier than before: the two people who stood here are gone. The photograph has a hundred people on a broad walk; our camera looks over a lawn where that walk should be, so there is nowhere to stand them, and a lamp post cuts the view. The crowd by the lake is at the Blue Grotto stop, which these 14 pictures do not include. The view or the ground has to change, not the crowd. |
| The Parthenon (plan) | pass | pass | pass | pass | pass | Parties of two to four along the walk, close to the photograph's three figures in kind but more in number. The front is in shade at our hour and sunlit in the photograph. Fountain jets are solid white lines. |
| Woman's Building (plan) | **fail** | pass | pass | pass | **fail** | A few people stand looking at the front. The building is unchanged: from our stop the roof pavilion that makes it recognisable is out of sight, and the front is flat grey shade. |
| Negro Building (plan) | pass | pass | pass | pass | pass | People are small dots at the doors, as before. Good match in towers, arches, roof frame and reflection. One large tree still covers the right wing, where the photograph shows open bank. |
| Illinois Building (plan) | pass | pass | pass | **fail** | pass | People now stand and walk toward the building. Nobody is on the bank with the lettering, but from this stop the two couples and the group at the left still cover part of both names. The dome should have open ribs with dark panels between, not pale tiles. |
| Vanity Fair (no photograph) | – | – | pass | pass | pass | No longer empty: a knot of people at the Ostrich Farm counter, couples strolling up the street, more in the distance. No photograph of this crowd was used, so who stands where is a guess. The left half of the street is still bare, and the bank by the Cyclorama is too low. |
| Visitors at conversation distance (no photograph) | – | – | pass | **fail** | pass | Different people from the last picture, because the crowd was laid out again: a man, a woman and a girl near the fountain. The figures themselves are unchanged. Skin and cloth are still too smooth, and the man's face is stiff. |
| Parthenon columns and pediment, close (no photograph) | – | – | pass | pass | pass | No change seen. The lion's face is still simple. |

## In a real browser

Load on the computer at the end: 6.3.

- **walk**: 26 passed, 0 failed
- **opening**: 17 passed, 0 failed
- **compare**: 8 passed, 0 failed
- **travel**: 21 passed, 0 failed
- **shapes**: 5 passed, 0 failed
- **recover**: 16 passed, 0 failed
- **picture**: 12 passed, 0 failed
- **speed**: 7 passed, 0 failed

## Speed, memory and size


Apple M5 Max, 2880 x 1800 pixels, High, load 6.3 to 5.7.

| What | Measured | Goal | |
|---|---|---|---|
| Front page and opening, first visit: waiting until walking is smooth | 6.53 s | 8 s | pass |
| Front page and opening, later visit | 2.9 s | 6 s | pass |
| Link to a stop, first visit: until walking is smooth | 3.97 s | 8 s | pass |
| Link to a stop, later visit | 2.8 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 17.3 ms | 18.5 ms | pass |
| Longest frame | 18.7 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 3402 MB | 3500 MB | pass |
| World memory | 208 MB | 256 MB | pass |
| Download, as stored | 21.8 MB | 24 MB | pass |
| Download, compressed | 20.2 MB | 16 MB | **fail** |
| Everything measured at High | 0 not at High | 0 not at High | pass |
| Screen refreshes with a new picture, worst place | 100 % | at least 95 % | pass |

## Biggest remaining issue

The general view (plate 42) still fails: its camera looks over a lawn where the photograph has a broad walk full of people. After that, sameness: there are only 23 figures, so the same clothes come round again.

## Decision for Daniel

Move the general view to the lakeside walk, where the crowd now is, or lay the missing walk in front of it?

## Everything that failed

- Memphis across Lily Lake: placement
- Memphis across Lily Lake: proportion
- Memphis across Lily Lake: material
- Visitors on the walks (plate 42): silhouette
- Visitors on the walks (plate 42): placement
- Visitors on the walks (plate 42): proportion
- Woman's Building: silhouette
- Woman's Building: light
- Illinois Building: material
- Visitors at conversation distance: material
- speed: Download, compressed

## Not checked

- film: never run
