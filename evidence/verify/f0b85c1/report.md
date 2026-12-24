# Check of f0b85c1

**Result: NOT PASSED.** 15 failing, 0 not checked.

2026-12-23, compared with `checkpoints/09-photographed-surfaces`. Pictures and films are on this computer in `captures/verify/f0b85c1/`; they include museum pictures and stay out of git.

## Pictures

| View | Silhouette | Placement | Proportion | Material | Light | What we see |
|---|---|---|---|---|---|---|
| Memphis and the Parthenon from the garden island (solved) | pass | pass | pass | pass | pass | Roofline matches the photograph. Turf now reads as mown lawn, not tall blades. The photograph has denser, darker planting at the front and the building sits a little lower in our frame. |
| Bird's-eye from the west (solved) | **fail** | **fail** | pass | **fail** | pass | The bare 'sea' behind the grounds is gone: wooded hills, fields and houses. Still wrong: the Education building has no paired arched windows, lantern roof or rich cornice; the tower at the right has the wrong dome and windows; the road that crosses in front is lawn with too many trees on it. |
| Memphis across Lily Lake (solved, held to the bank on the plan) | **fail** | **fail** | pass | pass | pass | The trees that hid this view are gone and pyramid and castle tower now stand clear. The building in front of the pyramid needs a columned porch and a pale ribbed dome, not an orange one. The tower is too short and thick. The dense reeds at the front are missing. |
| | | | | | | *Known conflict: the photograph and plan M01 disagree about where the camera stood. The Knights of Pythias dome lands 124 px out. Not a new fault; do not move anything to hide it.* |
| Pallas Athena and the Parthenon's east front (by eye) | pass | pass | pass | pass | pass | Was a mannequin with a spear and shield, which no source shows. Now the raised arm, helmet, rolled mantle and cut-corner pedestal of the photograph, with the lion stair behind. Up close the face, hands and folds are still soft, and there are more evergreens than the photograph shows. |
| Bandstand, flagstaff and the Parthenon (by eye) | pass | pass | pass | pass | pass | Was a red-roofed shelter. Now white with dome, onion cupola and pointed fretwork arches. The dome shows hard facets where the photograph is smooth, and nobody is playing or listening. |
| The crowd at the main entrance (plate 46) (plan) | pass | pass | pass | pass | pass | The gate reads as the photograph does and the light under it is warm instead of brown. It is almost deserted: the photograph has dozens of people at the booths, we have one man. ADMISSION is in blocky letters. |
| Visitors on the walks (plate 42) (by eye) | **fail** | **fail** | **fail** | pass | pass | The castle tower should be taller and thinner on a larger mound. The photograph is full of people; ours has two. The Negro Building and Agriculture do not line up behind the mound as they should. |
| The Parthenon (plan) | pass | pass | pass | pass | pass | Closest view we have. The pediment is now sculpture, and benches and lions are in. The front is in shade at our hour, sunlit in the photograph. Fountain jets are solid white lines. |
| Woman's Building (plan) | **fail** | pass | pass | pass | **fail** | From our stop the roof pavilion that makes this building recognisable is out of sight. The front is flat grey shade. The steps are clear of grass now. |
| Negro Building (plan) | pass | pass | pass | pass | pass | Good match in towers, arches and roof frame, and in the reflection. One large tree still covers the right wing, where the photograph shows open bank. The water is choppier than the photograph's. |
| Illinois Building (plan) | pass | pass | pass | **fail** | pass | Good match in shape. The dome should have open ribs with dark panels between, not pale tiles. The lettering over the door is blocky. |
| Vanity Fair (no photograph) | – | – | pass | **fail** | pass | No photograph at this spot. The weakest place in the fair: plain walls, blocky lettering, target-like posters, almost nobody there. The grass strip follows a strip on the 1897 plan that has crossings and may have been a channel. |
| Visitors at conversation distance (no photograph) | – | – | **fail** | **fail** | pass | Much better than before, but still dolls: long tube necks, narrow faces, balloon sleeves without weight. New people from real body shapes are being made separately and are not in this version. |
| Parthenon columns and pediment, close (no photograph) | – | – | pass | pass | pass | Stone, benches and turf hold up at arm's length. The turf on the bank grows in visible clumps. |

## In a real browser

Load on the computer at the end: 14.3.

- **opening**: 17 passed, 0 failed
- **walk**: 23 passed, 0 failed
- **compare**: 8 passed, 0 failed
- **shapes**: 5 passed, 0 failed
- **picture**: 12 passed, 0 failed
- **speed**: 7 passed, 0 failed

## Speed, memory and size

**Provisional:** the computer was busy, so these times are not a verdict.

Apple M5 Max, 2880 x 1800 pixels, load 13.2 to 11.3.

| What | Measured | Goal | |
|---|---|---|---|
| Cold: until walking is smooth | 5.56 s | 8 s | pass |
| Warm: until walking is smooth | 2.87 s | 6 s | pass |
| Median frame, worst place | 16.7 ms | 17 ms | pass |
| 95th frame in 100, worst place | 18.5 ms | 18.5 ms | pass |
| Longest frame | 18.7 ms | 50 ms | pass |
| Frames slower than 25 ms | 0 % | 1 % | pass |
| Browser memory at peak | 3719 MB | 3500 MB | **fail** |
| World memory | 205 MB | 256 MB | pass |
| Download, as stored | 18.3 MB | 24 MB | pass |
| Download, compressed | 13.7 MB | 16 MB | pass |

## The 30-second walk

| File | Size | Seconds | Sound | |
|---|---|---|---|---|
| `captures/verify/f0b85c1/walk-before.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |
| `captures/verify/f0b85c1/walk-after.mp4` | 1920 x 1080, not enlarged, High | 30.0 | none | pass |
| `captures/verify/f0b85c1/walk-side-by-side.mp4` | 1920 x 1080, not enlarged, High | 30.0 | yes | pass |

## Biggest remaining issue

The people. They are few, and close up they still look like dolls. Everything around them is now better than they are.

## Decision for Daniel

Realistic people need about 16 MB more download, which breaks the 24 MB goal. Allow it, load them after the visitor walks in, or make fewer kinds.

## Everything that failed

- Bird's-eye from the west: silhouette
- Bird's-eye from the west: placement
- Bird's-eye from the west: material
- Memphis across Lily Lake: silhouette
- Memphis across Lily Lake: placement
- Visitors on the walks (plate 42): silhouette
- Visitors on the walks (plate 42): placement
- Visitors on the walks (plate 42): proportion
- Woman's Building: silhouette
- Woman's Building: light
- Illinois Building: material
- Vanity Fair: material
- Visitors at conversation distance: proportion
- Visitors at conversation distance: material
- speed: Browser memory at peak (provisional)
