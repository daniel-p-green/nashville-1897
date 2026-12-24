# Check of 2f3eecb

**Result: NOT PASSED.** 11 failing, 1 not checked.

2026-12-23, compared with `checkpoints/11-people-and-streets`. Pictures and films are on this computer in `captures/verify/2f3eecb/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| Memphis and the Parthenon from the garden island (solved) | pass | pass | pass | pass | pass | Unchanged but for greener reeds on the near bank. Still close. The bank at the front is brighter and thinner than the photograph's dark planting. |
| Bird's-eye from the west (solved) | pass | pass | pass | pass | pass | No visible change. Ours is cleaner, and the Parthenon's red and blue frieze is louder than a grey print can confirm. |
| Memphis across Lily Lake (solved, on the west bank of the lake) | pass | **fail** | pass | **fail** | pass | Seen from the west bank now, before and after. Broad water, the pyramid and its reflection, the planted castle hill, the striped awning, leaning dark reeds and the bush at the right all fall where the photograph has them. Still wrong: the rides and arch behind the lake are missing, the pavilion's dome stands in front of the pyramid (known conflict), the three great leaves are so dark they sink into the reeds, and the far bushes are one solid clump. |
| | | | | | | *Known conflict, chosen by Daniel on 23 December 2026: the camera was moved down to the west bank of Lily Lake, where the pyramid (3.0 px rms) and the far waterline (within 3.3 m) fit. In exchange the Knights of Pythias dome lands 168 px too far left (124 px before) and the top of the castle tower 59 px too high. Not a new fault; do not move or resize anything to hide it.* |
| Pallas Athena and the Parthenon's east front (by eye) | pass | pass | pass | pass | pass | No visible change from checkpoint 11. One evergreen that hid the lawn is gone and Education stands behind as it should. Face, hands and folds are still soft up close, and our stop is further back than the photograph. |
| Bandstand, flagstaff and the Parthenon (by eye) | pass | pass | pass | pass | pass | No visible change from checkpoint 11. The dome shows hard facets, and nobody is playing or listening. |
| The crowd at the main entrance (plate 46) (plan) | pass | pass | **fail** | pass | pass | No visible change from checkpoint 11. ADMISSION is properly lettered. From here only one woman is in sight; the photograph has dozens at the booths. A queue exists but stands behind the camera. Marked as a failure now: last time the empty gate was noted but passed. |
| Visitors on the walks (plate 42) (by eye) | **fail** | **fail** | **fail** | pass | pass | The castle hill is planted and the pavilion has its counter and pale roof edge. Our spot is still not the photographer's, a lamp post stands in the middle, and two people walk where the photograph has a hundred. A fuller crowd is being made in the visitors session. |
| The Parthenon (plan) | pass | pass | pass | pass | pass | No visible change from checkpoint 11. Still the closest view. The lions read as lions. The front is in shade at our hour and sunlit in the photograph. Fountain jets are solid white lines. |
| Woman's Building (plan) | **fail** | pass | pass | pass | **fail** | No visible change from checkpoint 11. From our stop the roof pavilion that makes it recognisable is out of sight, and the front is flat grey shade. |
| Negro Building (plan) | pass | pass | pass | pass | pass | No visible change from checkpoint 11. Good match in towers, arches, roof frame and reflection. One large tree still covers the right wing, where the photograph shows open bank. |
| Illinois Building (plan) | pass | pass | pass | pass | pass | The dome has its raised ribs, dark panels, ring of openings and crown of figures. The colonnaded stage below is a plain octagon; the photograph shows a square with curved corners. |
| Vanity Fair (no photograph) | – | – | pass | pass | pass | No visible change from checkpoint 11. From the weakest place to a street: ten signs in period letters, painted show cloths, the animal show's towered front, the Phantom Swing, the mine. Shapes come from guides and newspapers, most colours are guesses. Still too empty, and the bank by the Cyclorama is too low. |
| Visitors at conversation distance (no photograph) | – | – | pass | **fail** | pass | No visible change from checkpoint 11. The same two women in the same place, before and after. Shaped like people now: necks, shoulders, waists, sleeves that hang. Still weak: skin is smooth as a doll's, white cotton looks like moulded plaster, lips and brows look painted on. Better faces and hair are being made in the people session. |
| Parthenon columns and pediment, close (no photograph) | – | – | pass | pass | pass | No visible change from checkpoint 11. I passed this last time and should not have: the lion had round paws and a blob for a face. It now has a mane, muzzle, eyes and toes, and the hard grey patches on all sculpture are gone. Its face is still simple. |

## In a real browser

Load on the computer at the end: 5.6.

- **walk**: 26 passed, 0 failed
- **opening**: 17 passed, 0 failed
- **compare**: 8 passed, 0 failed
- **travel**: 21 passed, 0 failed
- **shapes**: 5 passed, 0 failed
- **recover**: 16 passed, 0 failed
- **picture**: 12 passed, 0 failed
- **speed**: 7 passed, 0 failed

## Speed, memory and size


Apple M5 Max, 2880 x 1800 pixels, High, load 5.2 to 6.3.

| What | Measured | Goal | |
|---|---|---|---|
| Front page and opening, first visit: waiting until walking is smooth | 6.21 s | 8 s | pass |
| Front page and opening, later visit | 2.87 s | 6 s | pass |
| Link to a stop, first visit: until walking is smooth | 5.58 s | 8 s | pass |
| Link to a stop, later visit | 2.81 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 16.9 ms | 18.5 ms | pass |
| Longest frame | 18.8 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 3803 MB | 3500 MB | **fail** |
| World memory | 208 MB | 256 MB | pass |
| Download, as stored | 19.6 MB | 24 MB | pass |
| Download, compressed | 18.5 MB | 16 MB | **fail** |
| Everything measured at High | 0 not at High | 0 not at High | pass |
| Screen refreshes with a new picture, worst place | 100 % | at least 95 % | pass |

## Biggest remaining issue

The fair is empty where the photographs are full: the gate, the walks and Vanity Fair. The visitors session is working on it. In the Lily Lake view, the Blue Grotto's rides and arch are missing behind the water.

## Decision for Daniel

The visitors' file makes the compressed download about 18.5 MB against a goal of 16. Accept 20 MB as the new goal, or have fewer kinds of visitor?

## Everything that failed

- Memphis across Lily Lake: placement
- Memphis across Lily Lake: material
- The crowd at the main entrance (plate 46): proportion
- Visitors on the walks (plate 42): silhouette
- Visitors on the walks (plate 42): placement
- Visitors on the walks (plate 42): proportion
- Woman's Building: silhouette
- Woman's Building: light
- Visitors at conversation distance: material
- speed: Browser memory at peak
- speed: Download, compressed

## Not checked

- film: never run
