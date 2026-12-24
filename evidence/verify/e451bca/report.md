# Check of e451bca

**Result: NOT PASSED.** 14 failing, 0 not checked.

2026-12-23, compared with `checkpoints/12-crowds-and-lake`. Pictures and films are on this computer in `captures/verify/e451bca/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| Memphis and the Parthenon from the garden island (solved) | pass | pass | pass | pass | pass | Unchanged from checkpoint 12, as intended. |
| Bird's-eye from the west (solved) | pass | pass | pass | pass | pass | Pallas Athena now stands clear beside the temple as in the photograph; before she was a low lump. Nothing else moved. |
| Memphis across Lily Lake (solved, on the west bank of the lake) | pass | **fail** | pass | **fail** | pass | No visible change from checkpoint 12, whose verdict stands: Seen from the west bank since 23 December 2026. Water, reflection, castle hill, awning, reeds and bush fall where the photograph has them, and people now line the far walk. Still wrong: the rides and arch behind the lake are missing, the pavilion's dome stands in front of the pyramid (known conflict), the three great leaves sink into the dark reeds, and the far bushes are one solid clump. |
| | | | | | | *Known conflict, chosen by Daniel on 23 December 2026: the camera was moved down to the west bank of Lily Lake, where the pyramid (3.0 px rms) and the far waterline (within 3.3 m) fit. In exchange the Knights of Pythias dome lands 168 px too far left (124 px before) and the top of the castle tower 59 px too high. Not a new fault; do not move or resize anything to hide it.* |
| Pallas Athena and the Parthenon's east front (solved) | pass | pass | pass | pass | **fail** | Height, pose, pedestal and temple agree with the photograph. The temple front is greyer than the pale staff in the picture. Open lawn; the photograph has long benches on it. |
| The picture hall, with the later Athena Parthenos (by eye) | pass | pass | pass | **fail** | pass | No reference: a later statue in an inferred room. Judged by eye against published photographs of the statue. Pictures and gilt are simple close up; the shield is smooth inside. |
| Bandstand, flagstaff and the Parthenon (by eye) | pass | pass | pass | pass | pass | Camera now worked back from the photograph. Bandstand, walk, flagstaff, statue and temple fall in the same order and size. Seats and bushes along the walk are thinner than in 1897. |
| The crowd at the main entrance (plate 46) (plan) | pass | pass | pass | pass | pass | The figure over the gate is the new model of Pallas Athena, close to the pose and drapery in plate 46. The rest is as in checkpoint 12: people press in at both booths; the gate is in shade at our hour and sunlit in the photograph. |
| Visitors on the walks (plate 42) (by eye) | **fail** | **fail** | **fail** | pass | pass | No visible change from checkpoint 12, whose verdict stands: Still a failure. The new crowd by the lake was fitted to a different stop, so from this spot it is mostly out of sight: a few people on the bridge and far walks, where the photograph has a hundred. Our spot is not the photographer's and a lamp post stands in the middle. |
| The Parthenon (plan) | pass | pass | pass | **fail** | pass | The visitor now stands higher, about 1.2 m below the temple floor at eye level, as the photograph shows. Shaded columns are still too grey. |
| Woman's Building (plan) | **fail** | pass | pass | pass | **fail** | No visible change from checkpoint 12, whose verdict stands: More people, but the same faults: from our stop the roof pavilion that makes it recognisable is out of sight, and the front is flat grey shade. |
| Negro Building (plan) | pass | pass | pass | pass | pass | No visible change from checkpoint 12, whose verdict stands: No visible change. Good match in towers, arches, roof frame and reflection. One large tree still covers the right wing, where the photograph shows open bank. |
| Illinois Building (plan) | pass | pass | pass | pass | pass | No visible change from checkpoint 12, whose verdict stands: The dome has its ribs, dark panels, openings and crown. People on the path now hide part of the lawn lettering, which the photograph shows clear. The stage below the dome is a plain octagon; the photograph shows a square with curved corners. |
| Vanity Fair (no photograph) | – | – | pass | pass | pass | No visible change from checkpoint 12, whose verdict stands: Now a street with people in it: a knot at the show front, couples in the middle of the lane. No photograph shows this lane from here, so where they stand is a guess. The bank by the Cyclorama is too low. |
| Visitors at conversation distance (no photograph) | **fail** | – | pass | **fail** | pass | No visible change from checkpoint 12, whose verdict stands: Different people from before, because the crowd is new. Better: hats, collars, a sewn sleeve, a face each. Still weak: skin is smooth as a doll's, arms hang stiffly away from the body, cloth has little weave, and the child looks like a porcelain doll. |
| Parthenon columns and pediment, close (no photograph) | – | – | pass | pass | pass | The lawn is higher, so the visitor stands higher and the lion and benches sit lower in the frame. The lion's face is still simple. |

## In a real browser

Load on the computer at the end: 6.5.

- **walk**: 26 passed, 0 failed
- **opening**: 17 passed, 0 failed
- **compare**: 8 passed, 0 failed
- **travel**: 21 passed, 0 failed
- **hall**: 9 passed, 0 failed
- **shapes**: 5 passed, 0 failed
- **recover**: 16 passed, 0 failed
- **picture**: 12 passed, 0 failed
- **speed**: 7 passed, 0 failed

## Speed, memory and size


Apple M5 Max, 2880 x 1800 pixels, High, load 6.5 to 7.9.

| What | Measured | Goal | |
|---|---|---|---|
| Front page and opening, first visit: waiting until walking is smooth | 7.43 s | 8 s | pass |
| Front page and opening, later visit | 3.34 s | 6 s | pass |
| Link to a stop, first visit: until walking is smooth | 6.51 s | 8 s | pass |
| Link to a stop, later visit | 3.33 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 18.1 ms | 18.5 ms | pass |
| Longest frame | 18.9 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 4171 MB | 3500 MB | **fail** |
| World memory | 213 MB | 256 MB | pass |
| Download, as stored | 21 MB | 24 MB | pass |
| Download, compressed | 19.7 MB | 16 MB | **fail** |
| Everything measured at High | 0 not at High | 0 not at High | pass |
| Screen refreshes with a new picture, worst place | 100 % | at least 95 % | pass |

## The 30-second walk

| File | Size | Seconds | Sound | |
|---|---|---|---|---|
| `captures/verify/e451bca/walk-before.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |
| `captures/verify/e451bca/walk-after.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |
| `captures/verify/e451bca/walk-side-by-side.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |

## Biggest remaining issue

Not written yet.

## Decision for Daniel

None.

## Everything that failed

- Memphis across Lily Lake: placement
- Memphis across Lily Lake: material
- Pallas Athena and the Parthenon's east front: light
- The picture hall, with the later Athena Parthenos: material
- Visitors on the walks (plate 42): silhouette
- Visitors on the walks (plate 42): placement
- Visitors on the walks (plate 42): proportion
- The Parthenon: material
- Woman's Building: silhouette
- Woman's Building: light
- Visitors at conversation distance: silhouette
- Visitors at conversation distance: material
- speed: Browser memory at peak
- speed: Download, compressed
