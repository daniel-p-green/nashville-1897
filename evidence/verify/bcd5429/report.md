# Check of bcd5429

**Result: NOT PASSED.** 13 failing, 2 not checked.

2026-12-23, compared with `checkpoints/11-people-and-streets`. Pictures and films are on this computer in `captures/verify/bcd5429/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| Memphis and the Parthenon from the garden island (solved) | pass | pass | pass | pass | pass | Unchanged and still close. The bank at the front is brighter and thinner than the photograph's dark planting. The kiosk sign still has blocky letters. |
| Bird's-eye from the west (solved) | pass | pass | pass | pass | pass | The largest gain. Education has its paired arched windows, columned entrance, parapet and lantern roof; the tower at the right, the crossing road, the small trees and the flower bed now fall where the photograph has them. Ours is cleaner, and the Parthenon's red and blue frieze is louder than a grey print can confirm. |
| Memphis across Lily Lake (solved, held to the bank on the plan) | pass | **fail** | **fail** | **fail** | pass | Better: slim two-stage tower with an awning deck, columned porch and pale ribbed dome, reeds in front. Still wrong: far more lawn and far less open water than the photograph, the dome sits too far right, the castle rock looks like piled boulders instead of a planted hill, the reeds are straw yellow, and the great leaves are small and bright. An unsupported statue was taken out. |
| | | | | | | *Known conflict: the photograph and plan M01 disagree about where the camera stood. The Knights of Pythias dome lands 124 px out. Not a new fault; do not move anything to hide it.* |
| Pallas Athena and the Parthenon's east front (by eye) | pass | pass | pass | pass | pass | One evergreen that hid the lawn is gone and Education stands behind as it should. Face, hands and folds are still soft up close, and our stop is further back than the photograph. |
| Bandstand, flagstaff and the Parthenon (by eye) | pass | pass | pass | pass | pass | Unchanged. The dome shows hard facets, and nobody is playing or listening. |
| The crowd at the main entrance (plate 46) (plan) | pass | pass | **fail** | pass | pass | ADMISSION is properly lettered. From here only one woman is in sight; the photograph has dozens at the booths. A queue exists but stands behind the camera. Marked as a failure now: last time the empty gate was noted but passed. |
| Visitors on the walks (plate 42) (by eye) | **fail** | **fail** | **fail** | pass | pass | The castle is now the right kind: slim tower, rock, awning deck, pavilion, arch. Our spot is not the photographer's, so the buildings do not line up, and a lamp post stands in the middle. Two people where the photograph has a hundred. |
| The Parthenon (plan) | pass | pass | pass | pass | pass | Still the closest view. The lions read as lions. The front is in shade at our hour and sunlit in the photograph. Fountain jets are solid white lines. |
| Woman's Building (plan) | **fail** | pass | pass | pass | **fail** | No change to the building. From our stop the roof pavilion that makes it recognisable is out of sight, and the front is flat grey shade. |
| Negro Building (plan) | pass | pass | pass | pass | pass | Good match in towers, arches, roof frame and reflection. One large tree still covers the right wing, where the photograph shows open bank. |
| Illinois Building (plan) | pass | pass | pass | **fail** | pass | The lawn lettering now has the serifs of the photograph. The dome should have open ribs with dark panels between, not pale tiles. |
| Vanity Fair (no photograph) | – | – | pass | pass | pass | From the weakest place to a street: ten signs in period letters, painted show cloths, the animal show's towered front, the Phantom Swing, the mine. Shapes come from guides and newspapers, most colours are guesses. Still too empty, and the bank by the Cyclorama is too low. |
| Visitors at conversation distance (no photograph) | – | – | pass | **fail** | pass | The same two women in the same place, before and after. Shaped like people now: necks, shoulders, waists, sleeves that hang. Still weak: skin is smooth as a doll's, white cotton looks like moulded plaster, lips and brows look painted on. Better faces and hair are being made in the people session. |
| Parthenon columns and pediment, close (no photograph) | – | – | pass | pass | pass | I passed this last time and should not have: the lion had round paws and a blob for a face. It now has a mane, muzzle, eyes and toes, and the hard grey patches on all sculpture are gone. Its face is still simple. |

## In a real browser

Load on the computer at the end: 18.6.

- **walk**: 26 passed, 0 failed
- **opening**: 17 passed, 0 failed
- **compare**: 8 passed, 0 failed
- **travel**: 21 passed, 0 failed
- **shapes**: 5 passed, 0 failed
- **recover**: 16 passed, 0 failed
- **picture**: 12 passed, 0 failed
- **speed**: 7 passed, 0 failed

## Speed, memory and size

**Provisional:** the computer was busy, so these times are not a verdict.

Apple M5 Max, 2880 x 1800 pixels, High, load 11.5 to 10.2.

| What | Measured | Goal | |
|---|---|---|---|
| Front page and opening, first visit: waiting until walking is smooth | 6.58 s | 8 s | pass |
| Front page and opening, later visit | 3 s | 6 s | pass |
| Link to a stop, first visit: until walking is smooth | 6.49 s | 8 s | pass |
| Link to a stop, later visit | 2.95 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 17.6 ms | 18.5 ms | pass |
| Longest frame | 17.9 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 3856 MB | 3500 MB | **fail** |
| World memory | 208 MB | 256 MB | pass |
| Download, as stored | 19.5 MB | 24 MB | pass |
| Download, compressed | 18.4 MB | 16 MB | **fail** |
| Everything measured at High | 0 not at High | 0 not at High | pass |
| Screen refreshes with a new picture, worst place | 100 % | at least 95 % | pass |

## Biggest remaining issue

The fair is empty where the photographs are full. The gate, the walks and Vanity Fair each show a handful of people against dozens in 1897. After that, the Lily Lake view (S29): too little water, too much lawn.

## Decision for Daniel

The visitors' file makes the compressed download about 18 MB against a goal of 16. Accept 20 MB as the new goal, or have fewer kinds of visitor?

## Everything that failed

- Memphis across Lily Lake: placement
- Memphis across Lily Lake: proportion
- Memphis across Lily Lake: material
- The crowd at the main entrance (plate 46): proportion
- Visitors on the walks (plate 42): silhouette
- Visitors on the walks (plate 42): placement
- Visitors on the walks (plate 42): proportion
- Woman's Building: silhouette
- Woman's Building: light
- Illinois Building: material
- Visitors at conversation distance: material
- speed: Browser memory at peak (provisional)
- speed: Download, compressed (provisional)

## Not checked

- speed: the computer was busy, so the times need measuring again
- film: never run
