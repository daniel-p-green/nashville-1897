# Evidence ledger

What each part of the fairground rests on, and how sure it is. Files named here are in `../Research`, which was only read; all 84 files still match the checksums in `Sources.csv`.

Three grades are used in the page, on the map and in the code:

- **Photographs (16 buildings):** massing and main features follow at least one 1897 photograph; position follows the engineer's plan. Sides no photograph shows are guessed to match.
- **Descriptions (11):** the plan gives the position, 1897 text gives the character, and the look is ours.
- **Plan only (40):** the footprint and name are real. The building on it is a plausible stand-in.

## Position and scale

| Check | Result | Where |
|---|---|---|
| Site plan traced from | M01, engineering plan; 0.9237 m per pixel, fixed by S36 and the Parthenon | `src/plan.hpp` |
| Against a second 1897 plan, M02, with one scale and one turn | 17 buildings agree to 3.5 m rms; worst is the gate, 9.2 m | `mapcheck.txt` |
| Lengths against printed dimensions | within 5%, except Education, 9% too long on each side | `mapcheck.txt` |
| Widths against printed dimensions | within 7%, except three: Minerals (+31%) and Auditorium (+19%), whose boxes take in side wings, and Education (+9%) | `mapcheck.txt` |

M02 centres were read by eye, to about 3 m. Heights of ground away from the lake are inferred; neither plan gives levels.

## The three matched photographs

| View | Camera | Fit | Confidence |
|---|---|---|---|
| S36, Memphis and the Parthenon from the garden island | solved | 4.1 px rms on a 2440 x 2590 px frame | High. The Commerce dome and flagstaff were left out of the fit and landed within 0.16 and 0.09 degrees |
| S39, bird's-eye | solved from the Parthenon alone | 3.6 px rms | High. The pyramid, 280 m away, lands 1.4 to 3.5 m off |
| S29, Lily Lake | held to the bank shown on M01 | 6.2 px rms on the pyramid | **Conflict.** The best free fit stands somewhere M01 does not allow. Held to the bank, the Knights of Pythias dome is 124 px out. Either that pavilion moved or M01 draws it wrongly. The reeds and planting are not matched |

S39 was very probably taken from the Giant See-saw: the solved camera is 50 m up and 31 m from the see-saw's place on the plan. That is our inference; no caption says so.

## What photographs changed

- **Commerce, north end.** S39 shows an open porch where a fourth tower had been assumed. Measured through the solved camera, its front falls at z -81.4 m; M01 alone had put it at -82. Tower height, pale dome and column spacing come from the same photograph. The wording on its pediment cannot be read and is left blank. The two southern towers repeat the measured one.
- **Main entrance.** Two rows of seven square piers, from R46. The admission booths are inferred.
- **Illinois.** The turf bank with its name in white letters is from S15.

## From words, not pictures

| Item | Source |
|---|---|
| Water wheel below the entrance bridge | Official Guide; its construction is ours |
| Swans, and tables serving ices on the grotto isle | Official Guide |
| Mercury over the Commerce front | Official Guide |
| Rialto, Red Men's wigwam, several state buildings | Illustrated booklet, Official Guide |
| Boat ride to the garden island | Gondolas are documented; this landing stage and route are inferred |

## Invented or assumed

Tree, bench, lamp and flower-bed positions; young evergreens beyond the few seen by the Parthenon; ticket stands, banners, barrels and pennants along Vanity Fair; paint colours except where a text names one; time of day outside S36; all interiors (doors are closed). These are marked `INFER` in the source where they are placed.

## Photographed surfaces

Gravel, lawn, bark, cloth, plaster and board textures are modern CC0 photographs from Poly Haven, listed in the README. They stand in for materials the 1897 pictures are too coarse to show: the size of the gravel, the weave of the cloth and the finish of the staff are all `INFER`. Beaded boarding under the pavilion roofs and plank decking on their floors are also `INFER`.

## The visitors

About 1,600 modelled figures stroll, talk, queue and sit. What the photographs support: women in white or light shirtwaists with full sleeves, long skirts, trimmed straw hats and black parasols; men in dark suits with boaters, soft hats and canes; a boy in a dark suit and cap; a queue at the gabled ticket booths (plates R42 and R46).

Their bodies and faces are shaped from MakeHuman, a modern CC0 model of a human figure. Every face, age, build and expression is `INFER`; none is a likeness of a named person.

Everything else about them is `INFER`: how many there are, where they walk, the colours of cloth, and who stands with whom. They are not a count of who came. Black and white visitors are shown among each other throughout; that is a modelling choice and not evidence that the grounds were integrated. No figure is a portrait of a real person. Side-by-side comparisons with photographs leave the figures out, because none of them stands where a real visitor stood.

The flower and shrub borders along the walks are also `INFER` beyond the lakeside ones visible in R42.

## Handling the history

The Negro Building keeps its official name, with a note that the exposition placed Black exhibitors apart a year after *Plessy v. Ferguson*, and names what they showed. The 1897 guide describes the Old Plantation and the Chinese Village in racist terms; that language is not repeated and the attractions are not played for charm. S16, S36, S29 and the other photographs are Library of Congress items; M03 is an 1896 proposal, not a record of what was built, and was not used for positions.
