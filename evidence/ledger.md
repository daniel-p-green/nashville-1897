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
| S29, Lily Lake | held to the bank shown on M01 | 6.2 px rms on the pyramid | **Conflict.** The best free fit stands somewhere M01 does not allow. Held to the bank, the Knights of Pythias dome is 124 px out. S39 now confirms M01's place for that pavilion (see below), so the fault lies in this camera, not in the pavilion |

S39 was very probably taken from the Giant See-saw: the solved camera is 50 m up and 31 m from the see-saw's place on the plan. That is our inference; no caption says so.

## What photographs changed

- **Commerce, north end.** S39 shows an open porch where a fourth tower had been assumed. Measured through the solved camera, its front falls at z -81.4 m; M01 alone had put it at -82. Tower height, pale dome and column spacing come from the same photograph. The wording on its pediment cannot be read and is left blank. The two southern towers repeat the measured one (`INFER`).
- **Whose tower is at the right of S39.** Commerce's north-east tower, not the Auditorium's. Its three upright edges stand at bearings 27.43, 29.35 and 32.88 degrees; read as a square block set parallel to the plan, both visible sides give the same width, 0.084 of its distance. With its east face on the Commerce wall that M01 prints, the side is 8.49 m and the north face falls at z -78.5 m, against -79.3 on M01. The Auditorium bears about 44 degrees, outside the frame, whose right edge is at about 37. S16 shows the same tower on Commerce.
- **Main entrance.** Two rows of seven square piers, from R46. The admission booths are inferred.
- **Illinois.** The turf bank with its name in white letters is from S15.

## The west side: Education, Commerce's tower, Knights of Pythias and the grotto rock

Code: `src/west.hpp`; roads in `src/site.hpp`; planting in `src/plants.hpp`.

| Feature | Documented | `INFER` |
|---|---|---|
| Education: paired arched windows, five-bay columned entrance, cornice, parapet with raised blocks, figures at two corners, long low lantern storey | S39, west and south sides | The north and east sides, which repeat the others; column order in detail; doors; what the figures are |
| Education: size | M01's block, 157 ft a side. S39 agrees at the printed centre. The booklet's 144 ft (E, written before it was built) would need the building 15 m further west | Ground 1.5 m higher there, to fit S39 |
| Commerce tower: one large arch a face, paired pilasters, four pediments, low pale dome | S39, S16 | The infill of the arches, pale in S39, is built as pale boards. The dome's ribs and peeling paint are not modelled |
| Commerce, north-west corner | S39 shows no tower. W128's plan prints a corner room there | Built without a tower |
| Knights of Pythias: columned and pedimented porch, wing with tall windows, star on the wall, pale ribbed dome with a lantern | S29; S39, distant | East and south sides, all sizes, colour of the dome |
| Grotto rock: tall two-stage round tower with battlements and flag, awning-roofed deck, pavilion, rustic arch | S29, plate 42 (R42), R45 | Heights: rock 9 m, tower top 18.5 m, flag 25 m, each give or take 2 m because the three pictures differ (S29 about 20 m to the top, R42 17 to 21, R45 14 to 20). Rocks, planting, the grotto mouth. S29's arch reads "Blue Grotto"; ours is blank |
| Roads and round bed west of Education | S39, traced through its camera. The photograph and M01 differ by up to 9 m here; the photograph is followed | Everything outside the frame; the flowers |
| Trees on that lawn: fifteen, by place and height; two poles; a small hip-roofed shelter | S39 | Kinds of tree |
| Restaurant moved about 6 m north, and the Gas exhibit about 4 m | S39 shows open road and lawn where they stood; M01's blocks agree with the new places | |
| Reeds, three great leaves and bushes at the foot of S29 | S29 | Species, exact places, and everything behind the camera |

### Open questions for the owner

- **S29's camera.** S39's bearing to the Knights of Pythias dome passes within 0.02 m of M01's place for it, so the pavilion stays where the plan has it and is still about 124 px out in S29. A camera fitted to the pyramid and the castle together stands near M01 (636.6, 371), 11.5 m up, and puts the dome within 3 px without having been told of it. It would need a lens of about 41% of the focal length of the other two cameras, and would leave the great leaves in the foreground some 9 m up in the air. Neither camera is satisfactory, and nothing has been moved to suit either.
- **Plate 42.** The building behind at the left is Machinery Hall (two square towers and a pedimented porch, as in S23), not Agriculture; the one at the right, with two domed towers, is the Negro Building. With the castle on its plan rock they line up from about M01 (567, 413), looking over the south end of Lily Lake, to within 36 px. The largest misfit is Machinery Hall's towers: ours stand 31 m apart, the plate suggests 22 to 24 m.

## From words, not pictures

| Item | Source |
|---|---|
| Water wheel below the entrance bridge | Official Guide; its construction is ours |
| Swans, and tables serving ices on the grotto isle | Official Guide |
| Mercury over the Commerce front | Official Guide |
| Rialto, Red Men's wigwam, several state buildings | Illustrated booklet, Official Guide |
| Boat ride to the garden island | Gondolas are documented; this landing stage and route are inferred |

## Invented or assumed

Tree, bench, lamp and flower-bed positions; young evergreens beyond the few seen by the Parthenon; ticket stands, banners, barrels and pennants along Vanity Fair; paint colours except where a text names one; time of day outside S36; all interiors (doors are closed, except the Parthenon’s east doors, which open on a bare hall). These are marked `INFER` in the source where they are placed.

## Parthenon sculpture, doors and benches

What the photographs show, and what is `INFER`:

| Feature | Photograph | Inferred |
|---|---|---|
| East pediment: number, places and poses of the figures; one horse with a prop under it and a chariot to the left of centre; a second rearing animal to the right; the striding nude and the draped woman | S17, from the south-east. S36 and R55 show the same end | Faces, hands, folds, and what the shape between the two gods is (read as the olive tree) |
| West pediment: crowded, animal shape left of centre | S39, distant | The whole arrangement. It repeats the east composition in a coarser mesh |
| East metopes, first seven from the south | S17, legible | Details of dress |
| East metopes, last seven | S17 shows fighting groups, some with a horse body | Which pose is in which field |
| South metopes: man against centaur | S17 | Order of the groups |
| West metopes: leaning, fighting groups | S39, distant | Every pose |
| North metopes | None legible | All of it |
| Winged beasts at the corners | S17 | Their exact kind and faces |
| Palmette at the apex | S17, east end | None placed on the west, because S39 shows none |
| Parthenon east door standing open | S17, dark opening with a person on the sill | The panelled leaves and the bare hall behind them |
| Parthenon west door, shut | None | All of it |
| Hall doors | R48 and R56 show plain dark doorways in pale frames | Panels, glass, handles and thresholds, in ordinary 1890s joinery |
| Machinery Hall pediment figures | S23, R45, too small to read | Poses |
| Slat benches on the mound foot and terrace, south and east | S17, R55 | Exact number and the gaps |
| Slat benches, north and west | None | All of it |

### Pallas Athena, the gate figure, the east stair and the bandstand

T is the museum tour in Books, PDF page 14. E and W are the period notices listed at the top.

| Feature | Source | Inferred |
|---|---|---|
| Athena: raised right arm, left forearm held out, helmet, mantle rolled across the waist, square pedestal with cut corners, dentils and spreading foot | T, first and fourth pictures | The back, the face, what the left hand held, every single fold |
| Athena's height, 40 to 41 feet with the pedestal, and that Enid Yandell made it | E, W. Another notice gives the figure alone as 25 feet, and that is what is built | How the total divides |
| Athena faces east | E: toward the State House | The exact angle |
| Helmeted figure with a raised arm over the main entrance | R46 | That it was the same model |
| East stair: two flights, a landing, side blocks with a lion each, a third lion on a block in the lower flight, a pier at the north | T, first picture | The pier at the south, the lions' faces and legs, and all sizes, read against the columns |
| Open lawn between Athena and the temple | T, first and fourth pictures | Which small evergreens stand there |
| Bandstand: white, eight-sided, dome with an onion cupola, pointed arches in fretwork, spindle rail | T, fourth picture | The ceiling, the floor and the side away from the camera |

Open question: M01 draws a long narrow strip along Broadway in Vanity Fair, crossed by solid black blocks that look like bridges. It may have been a channel or a ditch. The world shows only a strip of grass there.

## Photographed surfaces

Gravel, lawn, bark, cloth, plaster and board textures are modern CC0 photographs from Poly Haven, listed in the README. They stand in for materials the 1897 pictures are too coarse to show: the size of the gravel, the weave of the cloth and the finish of the staff are all `INFER`. Beaded boarding under the pavilion roofs and plank decking on their floors are also `INFER`.

## The visitors

About 1,600 modelled figures stroll, talk, queue and sit. What the photographs support: women in white or light shirtwaists with full sleeves, long skirts, trimmed straw hats and black parasols; men in dark suits with boaters, soft hats and canes; a boy in a dark suit and cap; a queue at the gabled ticket booths (plates R42 and R46).

What each part of a figure rests on:

| Feature | Rests on | Inferred |
| --- | --- | --- |
| Shirtwaists, full sleeves, long skirts, trimmed straw hats, black parasols | Plates R42 and R46 | Colours, trimmings, belts, buckles, brooches, neckwear and bags |
| Some women with a smaller sleeve puff | General knowledge that sleeves were shrinking by 1897; no plate | Which figures have it, and how full it is |
| Dark suits, boaters, soft hats, canes | R42 and R46 | Bowlers, waistcoats, lapel shape, ties, collar shape, pockets, watch chains, buttons |
| A boy in a dark suit and cap | R42 and R46 | His face, bow tie and waistcoat; the second boy |
| Girls in light dresses with plaits | Nothing specific in the plates | All of it |
| Faces, ages, skin and hair colour | Nothing; the plates are too small to show faces | All of it. No figure is a portrait of a real person |
| Hair styles, moustaches, beards | General knowledge of the 1890s; not legible in the plates | All of it |
| Hands, gloves and how things are held | Canes and parasols are in the plates | Hand poses, gloves and who wears them |
| Black and white visitors together, in the same range of dress | A modelling choice, as the ledger already says | It is not evidence that the grounds were integrated |

Everything else about them is `INFER`: how many there are, where they walk, the colours of cloth, and who stands with whom. They are not a count of who came. Black and white visitors are shown among each other throughout; that is a modelling choice and not evidence that the grounds were integrated. No figure is a portrait of a real person. Side-by-side comparisons with photographs leave the figures out, because none of them stands where a real visitor stood.

The flower and shrub borders along the walks are also `INFER` beyond the lakeside ones visible in R42.

## Sound

Everything heard is made by the program (`src/sound.hpp`, `src/march.hpp`). There are no recordings, and nobody knows what an afternoon here sounded like.

| Sound | What the sources say | `INFER` |
|---|---|---|
| Band | A band stand in the plan (M01) and the accounts (US report, p. 252); two still standing afterwards (p. 247); music "down by the Rialto" in the evening (Official Guide, p. 71). Bands engaged included Bellstedt-Ballenberg, Innes, Victor Herbert's Twenty-second Regiment Band and Conterno | The music. Two marches written for this model in 2026 in the general manner of the period. They are not period pieces, and no tune played at the fair is imitated. No players are drawn, so the band never sounds close |
| Fountains, falling water at the entrance wheel | Fountains in the accounts (US report, p. 255) and the guide (pp. 68, 79); the wheel and its fall (guide, pp. 18-21) | How loud, and their pitch |
| Gondola | Gondolas on the lake with gondoliers (guide, p. 10) | The oar's rhythm and creak |
| Visitors | Crowds are in the photographs | The murmur. It is random vowels, with no words in any language, and gets louder with the figures near you |
| Footsteps | Gravel walks, lawns, steps and bridges as drawn | Which surface is wood or stone, where the drawing does not settle it. The Rialto deck is taken as planks |
| Birds, wind, leaves, lake edge, flags | Trees, lake and flags are in the photographs; no source describes these sounds outdoors | All of it, including which birds: cardinal, mockingbird, Carolina wren, robin, house sparrow, mourning dove |

## Handling the history

The Negro Building keeps its official name, with a note that the exposition placed Black exhibitors apart a year after *Plessy v. Ferguson*, and names what they showed. The 1897 guide describes the Old Plantation and the Chinese Village in racist terms; that language is not repeated and the attractions are not played for charm. S16, S36, S29 and the other photographs are Library of Congress items; M03 is an 1896 proposal, not a record of what was built, and was not used for positions.
