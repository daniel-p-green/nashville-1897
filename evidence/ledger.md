# Evidence ledger

What each part of the fairground rests on, and how sure it is. Files named here are in `../Research`, which was only read; all 84 files still match the checksums in `Sources.csv`.

Three grades are used in the page, on the map and in the code:

- **Photographs (18 buildings):** massing and main features follow at least one 1897 photograph; position follows the engineer's plan. Sides no photograph shows are guessed to match.
- **Descriptions (13):** the plan gives the position, 1897 text gives the character, and the look is ours.
- **Plan only (36):** the footprint and name are real. The building on it is a plausible stand-in.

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
| S29, Lily Lake | solved on the west bank of the lake as M01 draws it, 1.7 m above the ground; held to x -44.6 | 3.0 px rms on the pyramid; far waterline within 3.3 m | **Conflict, accepted.** The Knights of Pythias dome lands 168 px too far left (124 px with the camera used before) and the castle tower's top 59 px too high. Daniel chose this camera on 23 December 2026. S39 confirms M01's place for the pavilion (see below), so nothing has been moved |

S39 was very probably taken from the Giant See-saw: the solved camera is 50 m up and 31 m from the see-saw's place on the plan. That is our inference; no caption says so.

## What photographs changed

- **Commerce, north end.** S39 shows an open porch where a fourth tower had been assumed. Measured through the solved camera, its front falls at z -81.4 m; M01 alone had put it at -82. Tower height, pale dome and column spacing come from the same photograph. The wording on its pediment cannot be read and is left blank. The two southern towers repeat the measured one (`INFER`).
- **Whose tower is at the right of S39.** Commerce's north-east tower, not the Auditorium's. Its three upright edges stand at bearings 27.43, 29.35 and 32.88 degrees; read as a square block set parallel to the plan, both visible sides give the same width, 0.084 of its distance. With its east face on the Commerce wall that M01 prints, the side is 8.49 m and the north face falls at z -78.5 m, against -79.3 on M01. The Auditorium bears about 44 degrees, outside the frame, whose right edge is at about 37. S16 shows the same tower on Commerce.
- **Main entrance.** Two rows of seven square piers, from R46. The admission booths are inferred.
- **Illinois.** The turf bank with its name in white letters is from S15. The dome is eight-sided in S15: three dark sunk panels to a side, each with a pale hanging ornament, between pale raised ribs; beaded ribs on the corners; a band of dark openings below; a slotted collar and a ring of small figures above; a panelled drum. Proportions are read off S15 by eye. Colours, the pattern of the ornament and what the figures are: `INFER`. Still wrong below the drum: S15 shows the colonnaded stage as a square with cut corners, a bowed bay in each corner and about eight columns on a long side; ours is a regular octagon.

## The west side: Education, Commerce's tower, Knights of Pythias and the grotto rock

Code: `src/west.hpp`; roads in `src/site.hpp`; planting in `src/plants.hpp`.

| Feature | Documented | `INFER` |
|---|---|---|
| Education: paired arched windows, five-bay columned entrance, cornice, parapet with raised blocks, figures at two corners, long low lantern storey | S39, west and south sides | The north and east sides, which repeat the others; column order in detail; doors; what the figures are |
| Education: size | M01's block, 157 ft a side. S39 agrees at the printed centre. The booklet's 144 ft (E, written before it was built) would need the building 15 m further west | Ground 1.5 m higher there, to fit S39 |
| Commerce tower: one large arch a face, paired pilasters, four pediments, low pale dome | S39, S16 | The infill of the arches, pale in S39, is built as pale boards. The dome's ribs and peeling paint are not modelled |
| Commerce, north-west corner | S39 shows no tower. W128's plan prints a corner room there | Built without a tower |
| Knights of Pythias: columned and pedimented porch, wing with tall windows, star on the wall, pale ribbed dome with a lantern | S29; S39, distant | East and south sides, all sizes, colour of the dome |
| Grotto rock: tall two-stage eight-sided tower with battlements and flag, awning-roofed deck, pavilion, rustic arch | S29, plate 42 (R42), R45 | Heights: rock 9 m, tower top 18.5 m, flag 25 m, each give or take 2 m because the three pictures differ (S29 about 20 m to the top, R42 17 to 21, R45 14 to 20). The mound is now thickly planted with a few half-sunk rocks, as S29 and R42 show it, instead of piled boulders; kinds and places of the plants, the rocks and the grotto mouth. S29's arch reads "Blue Grotto"; ours is blank. S29 shows the deck's striped awning with a dark scalloped edge, and the pavilion's dark counter with a row of pale rings under a white cloth; their colours, and the sides not seen, are `INFER` |
| Roads and round bed west of Education | S39, traced through its camera. The photograph and M01 differ by up to 9 m here; the photograph is followed | Everything outside the frame; the flowers |
| Trees on that lawn: fifteen, by place and height; two poles; a small hip-roofed shelter | S39 | Kinds of tree |
| Restaurant moved about 6 m north, and the Gas exhibit about 4 m | S39 shows open road and lawn where they stood; M01's blocks agree with the new places | |
| Lily Lake's planting in S29: a dense stand of dark reeds leaning to the right in front, three great drooping leaves, a dark mass of bushes at the lower right with taller growth behind, two curled dead leaves, a thin stake in the shallows, open water, pads at the far left, before the reeds and in a belt to the right; on the far bank lawn with one tall plant, a clump of reeds, then bushes that grow taller to the right | S29; pads also S30 | Species, colours, exact places and depths, what the stake was, and everything outside the picture. Growth is lower than the photograph's where the Transportation stop looks across the lake |
| Lily Lake's outline | M01. The east bank between about M01 y 364 and 378 was moved 1.8 m east on 23 December 2026, on to the printed line | Depth |

### Open questions for the owner

- **S29's camera.** S39's bearing to the Knights of Pythias dome passes within 0.02 m of M01's place for it, so the pavilion stays where the plan has it and is 168 px out in S29. A camera fitted to the pyramid and the castle together stands near M01 (636.6, 371), 11.5 m up, and puts the dome within 3 px without having been told of it. It would need a lens of about 41% of the focal length of the other two cameras, and would leave the great leaves in the foreground some 9 m up in the air. No camera tried satisfies everything, and nothing has been moved to suit any of them.
- **S29's camera was moved (Daniel's choice, 23 December 2026).** The one used before stood 8.9 m above the lake at (-44.6, -246.4). From it, five points on the photograph's far waterline land 19 to 22 m beyond M01's east bank, so the picture showed too little water; with the eye 5 m up at the same spot they land on it, 1.3 m rms. The new camera is fitted to the pyramid and that waterline together, held to x -44.6: M01 (595.3, 325.9), X -44.6, Y 3.11, Z -226.8, yaw 131.66 degrees, pitch -0.12729 rad, roll 0.0154 rad, focal length 2935 px, centre column 1201 px. The ground there is 1.38 m, so the eye is 1.73 m above it.
  - Better: pyramid 3.0 px rms (6.2 before); waterline within 3.3 m; the castle tower, which the fit was not told about, 22 px sideways (236 before); and the three great leaves, read off the photograph, now hang within about half a metre of the ground and are 0.35 to 0.45 m long, where the old camera made them giants.
  - Worse: the Knights of Pythias dome is 168 px too far left (124 before), and the castle tower's top is 59 px too high (18 px too low before). The tower's height is uncertain by 2 m in any case.
  - Loose: places up to 12 m further west fit the pyramid slightly better (2.5 px) but run into the Transportation building. The centre row is taken as the middle of the 2590 px frame, 1295, not solved: with 1095 to 1495 the pyramid fits within 2.8 to 3.5 px, and the pitch changes to make up for it.
  - The numbers live in `web/places.js`; the checks and `tools/pairs.sh` read them from there through `tools/s29cam.py`. `src/plants.hpp` repeats them, for planting only. `evidence/fit_s29.json` and `evidence/s29_position.txt` still hold the earlier fits.
- **Plate 42.** The building behind at the left is Machinery Hall (two square towers and a pedimented porch, as in S23), not Agriculture; the one at the right, with two domed towers, is the Negro Building. The camera now stands at about M01 (605, 413), 2.4 m up, on the broad junction of walks south of Lily Lake.
  - *How the spot was found.* The bearings of the castle, Machinery Hall's towers and the Negro Building's two towers fix a line of possible spots, not one spot: from (599, 408) to (606, 413.5) they fit about equally (21 to 35 px in a picture 1,528 px wide). The foreground chose among them by eye: the walk in front, the bed at the lower right, the lawn at the left. At (605, 413) the four bearings miss by 19 to 43 px, 33 px overall. The old spot, (567, 413), stood where M01 draws a restaurant.
  - *The walk.* Its line and width are those of M01, unchanged. The plate supports that it is broad, bare and full of people here. It also shows lawn about 12 to 30 m ahead at the left, where M01 has walk. We keep M01.
  - *The bed at the lower right.* The plate shows it: a low flowered edge, a strip of thin grass, then a tangle of tall grassy and broad leaves. Its outline was drawn from the plate and reaches about 4 m further into the walk than the lawn M01 draws there. The kinds of plant and all colours are `INFER`.
  - *The bench and bushes.* A settee with people on it just past the bed, and dark bushes at the left, are in the plate. The bench's pattern, exact place and angle are `INFER`; the bushes stand on the nearest lawn M01 allows, farther off than in the plate.
  - *The people.* Forty standing people and four on the bench are placed from where feet meet the ground in the plate: good to about 1 m in front and 3 m at the back. Eleven had to move because M01 has lawn where they would stand: seven at the bridge came 2 to 6 m nearer along the same line of sight, four at the right moved within the crowd there. Who each one is, their faces and colours are `INFER`. In the plate a woman and a boy in front look at the camera; ours do not.
  - *Whose day it was.* The *Official History* (J p. 201) prints this same photograph, more clearly, under the title "Negro Day". Its chapter calls the occasion Emancipation Day, 22 September 1897, when Booker T. Washington spoke; that the two are the same day is `INFER`. In that print the boy in front, the two men at the right and most of the group by the settee are Black visitors. We had made most of them white, which was wrong. Twenty-five of our forty standing figures and two of the four on the bench are now Black. The book says nearly as many white people came that day, so the crowd stays mixed; the balance, and anyone whose face cannot be read, is `INFER`. That people mixed on this day is not evidence that the grounds were integrated on others.
  - *Still wrong.* The footbridge and the gate beside it have a different shape. The mound in the plate is rockier, with pale ground showing and a broad pale canvas roof in front; ours is greener. The plate still has more people in the distance than ours: 61 now stand on the far shore, and the world holds no more than 2,000 in all.
- **Machinery Hall, remeasured (R45, S23, plate 42, and J: Justi, *Official History*, 1898, p. 344).** J, G, E and W all give 375 by 138 ft. R45 looks at the front nearly square on; taking the 375 ft from porch to porch sets its scale. If it means the body alone, everything here is about 6% small.
  - *Plan.* Towers 23.3 m apart, centre to centre (ours stood 31 m apart), each 9.7 m wide; five groups of five windows in each wing. J shows a pedimented porch of four Doric columns on the end, and R45 shows one on the other end too. We had read them as wall. The body is therefore about 109 m long.
  - *Heights*, from S23 against an 18.5 m tower, good to about 1 m: window heads 8.7 m, wing 12.2 m (ours was 8.3 m), tower gallery 13 to 15 m, porch floor 3 m.
  - *Details.* The galleries are open and daylight shows through them; the parapet has a block over each pier (J). The front porch stands on three ledges and a plain wall, with pale urn pedestals before it, not on a broad flight of steps (S23, J). The three front doorways stand open and dark. The frieze is plain. There is an open frame on the left tower, use not known, and small windows at the foot of the right wing (S23).
  - `INFER`: the narrow steps in the middle of the front, the end porches' depth, steps and doors, what stands behind the doorways, all colours, and that the side away from the lake matches the front.
- **The castle tower has eight sides (J p. 107).** Earlier notes here called it round, then square, and called ours too stout. All were wrong. J shows four faces whose widths, 60:140:150:60, are those of a regular octagon seen corner on. S29 shows only one of the edges clearly, which is why it can pass for square, and in plate 42 the sunlit faces have bleached into the sky, which makes it look half as wide. Corner to corner 4.3 and 2.6 m (S29; J agrees on their ratio). The doorway onto the lower roof is near the right edge of one face in both J and S29, which sets the turn to about 10 degrees. The door at its foot, the flag's colour and the darker band are read from coarse prints.
- **The top of the mound (plate 42, J p. 107, S29).** Dark and pale figures, small pointed trees and a fence of rough poles run round the edge. How many there are, and where, is `INFER`. A visitor to our world cannot walk up there. J also shows bare rock faces, large willow-like trees at the waterline, a board reading "Entrance to Theatre" and white gondolas; we do not have those here yet.

## From words, not pictures

| Item | Source |
|---|---|
| Water wheel below the entrance bridge | Official Guide; its construction is ours |
| Swans, and tables serving ices on the grotto isle | Official Guide |
| Mercury over the Commerce front | Official Guide |
| Rialto, Red Men's wigwam, several state buildings | Illustrated booklet, Official Guide |
| Boat ride to the garden island | Gondolas are documented; this landing stage and route are inferred |

## Invented or assumed

Tree, bench, lamp and flower-bed positions; young evergreens beyond the few seen by the Parthenon; ticket stands, banners, barrels and pennants along Vanity Fair (see its own table); paint colours except where a text names one; time of day outside S36; all interiors (doors are closed, except the Parthenon’s east doors, which open on a bare hall). These are marked `INFER` in the source where they are placed.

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

### Vanity Fair

E is the illustrated booklet; its page 40 carries three photographs of the street that earlier work had missed. G is the Official Guide: page 86 is a named plan, pages 87 to 95 describe the shows and list prices. W is the Wayne handbook. Modelled in `src/vanity.hpp`.

| Building | Documented | Inferred |
|---|---|---|
| Cyclorama | E p.40, right: pale drum, deep eaves, very large dark capitals round it below the eaves, a castle-like gate with round towers, crenellated heads over a dark line, a pointed doorway, a flag. G p.86 and M01: place. G p.95: 50 cents | Colours; the exact order and size of the gate's parts; the smaller "Battle of Gettysburg" lettering; the roof and lantern |
| Giant See-saw | S38 and G p.90: four latticed legs, engine house at the head, long truss at about 45 degrees, dark roofed cars, wide two-tier roof on white posts, rail fence | Height of the tower, bracing pattern, wheel, sign wording on the board |
| Chutes | E p.40, centre, and G p.93: two wide lanes, dark side boards, boats, trestle, roofed platform with flags, strings of flags, roofed stands by a kerbed basin | Slope, sizes, number of posts, the ticket house and its sign |
| Spain's Palace, or Mirror Maze | S38 shows one round tower painted in blocks with a crenellated head. M01 and G p.86 draw four | The walls between the towers, the arches, both signs |
| Streets of Cairo | E p.40, left, is very probably this street: fronts of uneven height, stepped skyline, dark lattice bays with toothed trim, small pointed windows, a round medallion, striped awning, pennants across the street. G p.90: gateway with music on top, bazaars, a slender mosque with a small porch | That the photograph shows this street; the order, width and colour of each house; the gateway's shape |
| Animal Show | Name and place, M01 and G p.86; "Animal Arena", 25 cents, G p.95. E p.40, right, shows a white building with long dark canopies and a corner belvedere under a dark dome on this side of the street | That the building in the photograph is this one. Sign wording |
| Gorman & Boone, or Ostrich Farm | Name on M01; Ostrich Farm on G p.86; 15 cents. E p.40, right, shows steep dark pyramid roofs on this side | That those roofs belong here; the gate, the canvas, the painted boards |
| Night and Morning | G p.91: like an old Moslem tomb, white with black trimming, its name over the door | Proportions, dome, windows. Which way it faced: the door is put on the open side |
| Moorish Palace | G p.92: large, with domes and minarets; Eden Musee and Chamber of Horrors inside. M01: corner towers | Arcades, windows, colours |
| Gold Mine | G pp.89-90: mountain front, grotto entrance, bucket tramway, the snowy Mountain of the Holy Cross, "Everybody takes it in" | The shape of the mountain, the timbering, the sign |
| Chinese Village | G p.86: buildings round a court. G p.94 and W: theatre, tea house, temple, bazaar | All roofs, railings, colours and the gate |
| Edison's Mirage | G p.86: long hall with an eight-sided end. G p.87: pretty white building, fountain in the court. Earlier work had called this plot a nursery | All detail; the fountain stands in front |
| Alhambra | Name on M01; a cafe with a free stage in G | Everything seen |
| Wildcat distillery | G p.94: rough logs and old-fashioned boards; S38 has log buildings with shingle roofs near it | Layout, still, sign |
| Phantom Swing, Ocean Wave, Gladish Wheel, Shooting Gallery, Big Tree, Cuban Village, Lion Roof Garden, beer garden | Name and place, M01 or G p.86; some prices, G p.95 | Everything seen |
| Old Plantation, Lincoln and Davis cabins | Name and place, M01 and G p.86 | The log cabins, fence and plain name board |

Pay stands, talkers' platforms, painted cloths, folding boards, crates, ladders and pennant poles are period-typical and `INFER` in every place and colour. Their wording uses names, prices and phrases from G and M01, sometimes shortened or joined. "Beer garden" is this project's own older name for its plot, found in neither, so that sign is `INFER`. All letterforms are drawn in code in three 1890s manners; only the black capitals on the Cyclorama follow a photograph.

**Left out on purpose.** The Guide describes the Old Plantation, the Chinese Village and the Cairo street in racist terms, and advertises a "beauty show" and a men-only show. None of that wording or imagery is used. No building sign found in the sources is itself offensive.

**The strip along Broadway.** M01 draws a long narrow strip crossed by solid black blocks. G p.86 hatches the same crossings like stairs and lines them up with entrances, and E p.40, right, shows a turf bank with white-railed steps. The likeliest reading is a grass bank between Broadway and an upper walk, crossed by short flights of steps, not a channel. The world now has five low railed flights there. The bank itself is lower than in the photograph, because the ground there has not been reshaped.

**Not built:** Old Vienna, the Schlitz pavilion and the sod house, all named on G p.86 or M01, have no plot in the world yet.

On 23 December 2026 the Cyclorama and the Chutes were raised to "photographs" on the strength of E p.40, and Edison's Mirage and two Streets of Cairo plots to "descriptions" from G. The counts at the top and the grades on the page include this.

## Photographed surfaces

Gravel, lawn, bark, cloth, plaster and board textures are modern CC0 photographs from Poly Haven, listed in the README. They stand in for materials the 1897 pictures are too coarse to show: the size of the gravel, the weave of the cloth and the finish of the staff are all `INFER`. Beaded boarding under the pavilion roofs and plank decking on their floors are also `INFER`.

## The visitors

About 2,000 modelled figures (1,996 at checkpoint 12, 1,641 at checkpoint 11) stroll, talk, queue and sit. What the photographs support: women in white or light shirtwaists with full sleeves, long skirts, trimmed straw hats and black parasols; men in dark suits with boaters, soft hats and canes; a boy in a dark suit and cap; a queue at the gabled ticket booths (plates R42 and R46).

Their bodies and faces are shaped from MakeHuman, a modern CC0 model of a human figure. Every face, age, build and expression is `INFER`; none is a likeness of a named person.

Until 23 December 2026 the maker, `tools/folk`, gave slightly different figures on each run: it thinned cloth by colours it had not set yet. Commit 228c7b2 and earlier hold one such run. Since then two runs give the same file to the byte (checked on one computer with one compiler), and the figures in `web/folk.z` are from the corrected maker.

What each part of a figure rests on:

| Feature | Rests on | Inferred |
| --- | --- | --- |
| Shirtwaists, full sleeves, long skirts, trimmed straw hats, black parasols | Plates R42 and R46 | Colours, trimmings, belts, buckles, brooches, neckwear and bags |
| Some women with a smaller sleeve puff | General knowledge that sleeves were shrinking by 1897; no plate | Which figures have it, and how full it is |
| Dark suits, boaters, soft hats, canes | R42 and R46 | Bowlers, waistcoats, lapel shape, ties, collar shape, pockets, buttons |
| A boy in a dark suit and cap | R42 and R46 | His face, bow tie and waistcoat; the second boy |
| Girls in light dresses and hats | Nothing specific in the plates | All of it |
| Faces, ages, skin and hair colour | Nothing; the plates are too small to show faces | All of it. No figure is a portrait of a real person |
| Hair styles, moustaches, beards | General knowledge of the 1890s; not legible in the plates | All of it |
| Hands, gloves and how things are held | Canes and parasols are in the plates | Hand poses, gloves and who wears them |
| Black and white visitors together, in the same range of dress | A modelling choice, as the ledger already says | It is not evidence that the grounds were integrated |

Where the crowds of checkpoint 12 stand:

| Place | Rests on | Inferred |
| --- | --- | --- |
| Main entrance: pressing in at both booths and facing in, a couple apart on the left, people behind the booths and between the piers | Plate R46, laid out by eye | Which figure stands where; the exact number |
| The walk south of Lily Lake: a woman alone, a woman with a boy, men in pairs, a group at the bridge, a dense knot at the right, people on a bench | Plate R42, seen from its own spot (see the note on plate 42) | Which figure stands for whom, and which way most of them face |
| Lakeside walk: women alone and with a boy near by, men in pairs, a knot at the bridge and another along the water | Plate R42, by eye. The kinds of party and where they gather; our ground differs, so each spot is fitted to it | Exact spots and numbers |
| Vanity Fair: gathered at the show fronts | Nothing shows this lane from here | All of it, from what the shows were for |
| Every other stop | Nothing | All of it |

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

### The Shepherd Boy and Mermaid

S30 shows one white group at the edge of Lily Lake: a boy leaning over a rock towards a mermaid in the water, below a bank with reeds, a lamp and a building with arched windows in pairs. The world has a crude single figure on rocks as a stand-in; its position is `INFER`. A second stand-in, which stood in the foreground of S29, was removed on 23 December 2026 because neither photograph supports it.
