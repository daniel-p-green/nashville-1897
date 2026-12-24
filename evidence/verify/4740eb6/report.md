# Check of 4740eb6

**Result: NOT PASSED.** 16 failing, 0 not checked.

2026-12-23, compared with `checkpoints/12-crowds-and-lake`. Pictures and films are on this computer in `captures/verify/4740eb6/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| Memphis and the Parthenon from the garden island (solved) | pass | pass | pass | pass | pass | Unchanged from checkpoint 12, as intended. |
| Bird's-eye from the west (solved) | pass | pass | pass | pass | pass | Pallas Athena now stands clear beside the temple as in the photograph; before she was a low lump. Nothing else moved. |
| Memphis across Lily Lake (solved, on the west bank of the lake) | **fail** | **fail** | pass | pass | pass | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: The trees that hid this view are gone and pyramid and castle tower now stand clear. The building in front of the pyramid needs a columned porch and a pale ribbed dome, not an orange one. The tower is too short and thick. The dense reeds at the front are missing. |
| | | | | | | *Known conflict, chosen by Daniel on 23 December 2026: the camera was moved down to the west bank of Lily Lake, where the pyramid (3.0 px rms) and the far waterline (within 3.3 m) fit. In exchange the Knights of Pythias dome lands 168 px too far left (124 px before) and the top of the castle tower 59 px too high. Not a new fault; do not move or resize anything to hide it.* |
| Pallas Athena and the Parthenon's east front (solved) | pass | pass | pass | pass | **fail** | Height, pose, pedestal and temple agree with the photograph. The temple front is greyer than the pale staff in the picture. Open lawn; the photograph has long benches on it. |
| The picture hall, with the later Athena Parthenos (by eye) | pass | pass | pass | **fail** | pass | No reference: a later statue in an inferred room. Judged by eye against published photographs of the statue. Pictures and gilt are simple close up; the shield is smooth inside. |
| Bandstand, flagstaff and the Parthenon (by eye) | pass | pass | pass | pass | pass | Camera now worked back from the photograph. Bandstand, walk, flagstaff, statue and temple fall in the same order and size. Seats and bushes along the walk are thinner than in 1897. |
| The crowd at the main entrance (plate 46) (plan) | pass | pass | pass | pass | pass | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: The gate reads as the photograph does and the light under it is warm instead of brown. It is almost deserted: the photograph has dozens of people at the booths, we have one man. ADMISSION is in blocky letters. |
| Visitors on the walks (plate 42) (by eye) | **fail** | **fail** | **fail** | pass | pass | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: The castle tower should be taller and thinner on a larger mound. The photograph is full of people; ours has two. The Negro Building and Agriculture do not line up behind the mound as they should. |
| The Parthenon (plan) | pass | pass | pass | **fail** | pass | The visitor now stands higher, about 1.2 m below the temple floor at eye level, as the photograph shows. Shaded columns are still too grey. |
| Woman's Building (plan) | **fail** | pass | pass | pass | **fail** | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: From our stop the roof pavilion that makes this building recognisable is out of sight. The front is flat grey shade. The steps are clear of grass now. |
| Negro Building (plan) | pass | pass | pass | pass | pass | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: Good match in towers, arches and roof frame, and in the reflection. One large tree still covers the right wing, where the photograph shows open bank. The water is choppier than the photograph's. |
| Illinois Building (plan) | pass | pass | pass | **fail** | pass | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: Good match in shape. The dome should have open ribs with dark panels between, not pale tiles. The lettering over the door is blocky. |
| Vanity Fair (no photograph) | – | – | pass | **fail** | pass | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: No photograph at this spot. The weakest place in the fair: plain walls, blocky lettering, target-like posters, almost nobody there. The grass strip follows a strip on the 1897 plan that has crossings and may have been a channel. |
| Visitors at conversation distance (no photograph) | – | – | **fail** | **fail** | pass | Unchanged from checkpoint 12. Verdict carried over from f0b85c1: Much better than before, but still dolls: long tube necks, narrow faces, balloon sleeves without weight. New people from real body shapes are being made separately and are not in this version. |
| Parthenon columns and pediment, close (no photograph) | – | – | pass | pass | pass | The lawn is higher here, so the camera is too: the lion and benches sit lower in the frame. Unchanged from checkpoint 12. Verdict carried over from f0b85c1: Stone, benches and turf hold up at arm's length. The turf on the bank grows in visible clumps. |

## In a real browser

Load on the computer at the end: 6.2.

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


Apple M5 Max, 2880 x 1800 pixels, High, load 5.1 to 6.6.

| What | Measured | Goal | |
|---|---|---|---|
| Front page and opening, first visit: waiting until walking is smooth | 7.32 s | 8 s | pass |
| Front page and opening, later visit | 3.72 s | 6 s | pass |
| Link to a stop, first visit: until walking is smooth | 6.3 s | 8 s | pass |
| Link to a stop, later visit | 3.29 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 17.9 ms | 18.5 ms | pass |
| Longest frame | 18.8 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 4106 MB | 3500 MB | **fail** |
| World memory | 213 MB | 256 MB | pass |
| Download, as stored | 21 MB | 24 MB | pass |
| Download, compressed | 19.6 MB | 16 MB | **fail** |
| Everything measured at High | 0 not at High | 0 not at High | pass |
| Screen refreshes with a new picture, worst place | 100 % | at least 95 % | pass |

## The 30-second walk

| File | Size | Seconds | Sound | |
|---|---|---|---|---|
| `captures/verify/4740eb6/walk-before.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |
| `captures/verify/4740eb6/walk-after.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |
| `captures/verify/4740eb6/walk-side-by-side.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |

## Biggest remaining issue

Not written yet.

## Decision for Daniel

None.

## Everything that failed

- Memphis across Lily Lake: silhouette
- Memphis across Lily Lake: placement
- Pallas Athena and the Parthenon's east front: light
- The picture hall, with the later Athena Parthenos: material
- Visitors on the walks (plate 42): silhouette
- Visitors on the walks (plate 42): placement
- Visitors on the walks (plate 42): proportion
- The Parthenon: material
- Woman's Building: silhouette
- Woman's Building: light
- Illinois Building: material
- Vanity Fair: material
- Visitors at conversation distance: proportion
- Visitors at conversation distance: material
- speed: Browser memory at peak
- speed: Download, compressed
