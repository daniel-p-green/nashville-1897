# The camera of the 1897 Pallas Athena photograph (museum tour guide p. 14, first picture)
Solved from 28 points on the temple front, 0.72 px rms. The printed picture is stretched 1.117 times sideways.
Engine view: `still 110.099 9.075 12.845 -.23705 0 .4811 .27059 -.01845 0` (16:9; engine yaw is negative towards the north).
Measured at x 80.0, z -2.5: figure 7.16 m, pedestal about 5 m, a plain square with no cut corners, shaft about 2.54 m.

## State on 2026-12-23: UNFINISHED
Done: figure, pedestal and a smooth matte staff material (`STATUE`, shader 23) are written. World 16f93af2, 2,558,838 of 3,000,000 corners.
Not done:
1. First pictures (`out/hero/`) came out with every building black. The renderer logged "unit 0 TEXTURE_2D_ARRAY is unloadable"; `web/scans` is present. Cause not found. They show shape only, not colour or light.
2. In the matched view the temple lines up, and the figure is the right size, but the statue stands about 3 m too low. Her ground is 1.7 m here; the photograph wants about 4.6 m. Check the ground there and the solve before moving her.
3. The helmet reads as a cap with a band, not a tall Corinthian helmet. Knotted edge of the aegis is too heavy.
4. Tests, web build and speed have not been run with this change.
Next after that: the matte white Athena Parthenos INSIDE the temple, labelled as a later addition (as unveiled, 1990-2002), Yandell's statue kept outside; walls hung salon-style from the 1897 Fine Arts catalogue.
