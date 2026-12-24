# The independent audit of 23 December 2026, finding by finding

Each finding was tried in a real browser on the code as it was (`before-the-fixes.txt`), then again after the change (`after-the-fixes.txt`). The tests stay in the project: `tests/browser.mjs` parts `travel` and `recover`, `tests/run.mjs`, and `verify.sh selftest`.

| # | Finding | On the old code | Now |
|---|---|---|---|
| 1 | Losing the graphics on the gondola strands you | **True, both ways.** Standing in the lake, 0.00 m of movement | The crossing goes on from the same point and lands on the far bank; you can walk |
| 2 | The report can pass on checks that crashed | **True.** One dead browser section, the other five never run, 1 of 14 views judged: it said PASSED | 20 cases in the self-test, none can pass wrongly. A real browser killed halfway: "did not finish", NOT PASSED (`killed-browser.txt`) |
| 3 | Opening times skip the opening | **True.** Only the direct link was timed; the picture level was recorded as nothing | Both ways in are timed at High, counting pictures really drawn. A 3 s hold-up in the opening's preparation alone moved the front page from 7.4 to 10.6 s and the direct link from 2.8 to 2.9 s (`entry-timing.txt`) |
| 4 | Dragging the comparison line draws extra | **Partly true.** At Memphis, 192 pictures in 101 screen refreshes. **Not true** for the other two (90 in 90). No grass was laid again anywhere: the camera is put back where it already was, so every patch is already right | One picture a refresh at all three; the photograph, camera and your own view stay put |
| 5 | Map travel keeps your momentum | **True.** Up to 46.1 cm (the audit worked out 47); 5.7 cm after R | Under 2 cm at all 20 stops and after R |
| 6 | A stalled extra file blocks the way in | **True.** Still waiting after 30 s for the light, for one surface, and for the world (40 s) | Without the light: in after 11.2 s. Without one surface: 8.7 s. The picture panel says what is missing. World stalled: "try again" after 15.2 s, and trying again works |

## Two more faults the same tests found, also fixed

- After a graphics loss, R went to the gate and not to the stop you had chosen (430 m away in the test).
- A comparison open during a graphics loss came back out of line.

## Choices made

- The world may take as long as it needs while bytes keep coming; 15 s of silence offers another try.
- Once the world is here, extras get as long again as it took, and at least 8 s. After that you go in with the painted surfaces or without the baked light. They are not added later in that visit.
- A run timed on a busy computer is now "not finished"; before, it could count as passed.

## Not checked

- Safari, Firefox and phones. A real graphics-driver crash (the tests use the browser's own way of losing and restoring the graphics).
- Graphics lost again while the page is still loading.
- No new film: all 14 pictures are identical, byte for byte, to checkpoint 11, so the report says NOT PASSED for the picture faults already known there, and lists the film as not made.
- Times on a quiet computer. The speed check ran twice, both with other work going on (load 23 to 114, then 12 to 10, against a limit of 10.8). Peak memory came out at 3,457 and then 3,856 MB, so one reading is not enough to call that goal met.
