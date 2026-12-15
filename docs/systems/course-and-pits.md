# Course geometry, racing lines, wall probing, and pit stops

`GTMAIN` tracks every car around a circuit in three coordinate systems at once: discrete `TrackNode` sector indices for local 3D surface and wall tests, continuous `Q16` course distance for laps and pit markers, and piecewise straight-and-arc `CourseLineWaypoint` curves for AI lookahead and pit guidance. Together they turn 3D world positions and `COURSE.DAT` geometry into monotonic lap progress, swept wall-hit rollbacks, pit-corridor flags, and `drive_mode` transitions (`DRIVE_RACE` <-> `DRIVE_PIT_IN` -> `DRIVE_PIT_STOP` -> `DRIVE_PIT_OUT`).

## Track sectors and continuous lap distance (`course_data.h`, `track_node.h`, `src/GTMAIN/course_sectors.c`, `src/GTMAIN/wheel_contacts.c`)

`CourseData` (`g_gtmain_course_data_ptr`, `src/GTMAIN/course_data.h`) stores pointers to `TrackNodes`, course 3D models, camera events, up to 8 `gap_points` (sector split distances plus the lap line at `gap_point_count`), starting grid origin and heading (`grid_origin`, `grid_angle`), 16 starting `grid_pos[16][3]` slots, and 33 object buckets: `objects[0..31]` gated by the 32-bit visibility mask plus `objects[32]` drawn unconditionally.

Each `TrackNode` defines an entry plane (`origin[3]`, `normal[3]`), cumulative lap `distance`, and projection weights (`scale_here`, `scale_next`). Starting from a car's current sector, `update_course_sector` (`src/GTMAIN/course_sectors.c`) walks `prev` or `next` links until `dot(pos - node->origin, node->normal) >= 0` and the next node's dot product is negative. `course_distance` then projects the car onto both the current and next sector planes using 64-bit widened products before shifting, guarding against a zero denominator and interpolating modulo `TrackNodes->length`:

```c
from     = ((long long)dot_long_short(pos - node->origin, node->normal) * node->scale_here) >> 12;
to       = ((long long)dot_long_short(next->origin - pos, next->normal) * node->scale_next) >> 12;
total    = to + from;
fraction = (total != 0) ? ((long long)from * 4096) / total : 0;
```

License tests on the stadium oval (mode 4) skip `TrackNode` lookup altogether. `oval_track_frame_set` and `oval_track_distance` (`src/GTMAIN/wheel_contacts.c`) project `(pos - origin)` onto an analytical 2D stadium frame (`|x| <= 0xA000` straights with semicircular ends scaled by 84, total lap `0x7C0000` in `Q16` meters).

## Swept wall probing and pit-corridor flags (`src/GTMAIN/course_sectors.c`, `src/GTMAIN/car_suspension.c`, `src/GTMAIN/wheel_contacts.c`)

`car_probe_wall_hits` (`src/GTMAIN/car_suspension.c`) packs a car's four swept corner segments (`edge[prev][0..3] << 4` to `edge[cur][0..3] << 4`) into four `WallProbe` records in Scratchpad RAM at `0x1F800004`, initialized with `hit_t = 4096` (the no-hit sentinel). `probe_track_walls` (`src/GTMAIN/course_sectors.c`) intersects all four rays against three sectors (`node`, `node->next`, and `node->prev` via `intersect_course_walls`). `car_probe_wall_hits` returns a 4-bit corner hit mask, writes the earliest hit fraction (`*out_t`) and winning corner index (`*out_idx`) through output parameters, and stores the wall normal directly into `car->hit_normal[0..1]`.

Wheel surface probing runs through a separate scratchpad pass (`build_wheel_surface_queries`, `probe_wheel_surfaces`, and `update_wheel_contacts` staging 24 `ContactSample` queries at `0x1F800004`). Whenever any wheel gets a valid surface hit carrying `flags & 2` (the surface record's pit-lane corridor bit), `update_wheel_contacts` sets bit `0x10` on the car's own state byte (`flags_3a`). Downstream, `step_car_dynamics` (`src/GTMAIN/tire_slip_physics.c`) checks `(flags_3a & 0x10) == 0` before calling `car_update_tire_wear`, suspending tire wear inside the pit corridor; proximity and slipstream checks isolate pit-lane cars from track cars, and `car_update_pit_state` gates pit entry on bit `0x10`.

## Analytical racing lines and track-bank probing (`course_lines_init.c`, `course_line_follow.c`, `course_line.h`)

`CourseLineTbl` (`g_gtmain_course_line_tbl_ptr`, `src/GTMAIN/course_line.h`) indexes up to 8 `CourseLine` arrays (`lines[0..7]`): main and alternate overtaking lines (0–2, switched via `course_line_pick`, `course_line_toward_1`, `course_line_toward_2`, and `course_line_rejoin`), the pit-in/pit-out lane (line 3), and the pit-box line (line 4).

Each 40-byte `CourseLineWaypoint` (`src/GTMAIN/course_line_follow.c`) encodes either a straight (`f00 == 0`) or a constant-radius circular arc (`f00 == 1`) with start `(x, y)`, longitudinal `pos`, signed `radius`, tangent `angle`, and road banking `f20`. `course_line_sample` interpolates closed racing lines linearly on straights and angularly around arc centers on curves; `course_line_sample_open` samples open pit-lane segments with half-lap wraparound. At course load time, `course_lines_init` (`src/GTMAIN/course_lines_init.c`) walks every waypoint, tracks its `TrackNode` sector, and probes the 3D road mesh around each point to populate banking and elevation directly from track geometry.

## Pit-stop state machine and lap-seam wraparound (`src/GTMAIN/course_line_follow.c`, `src/GTMAIN/pit_menu.c`)

`car_update_pit_state(car, cur_dist, prev_dist)` (`src/GTMAIN/course_line_follow.c`) reads `CourseLineTbl->pit` (`struct PitLaneTable`, holding `count` and `struct PitLaneNode entries[]`) through a unit-local `CourseLineTbl` view. Because pit lanes normally straddle the start/finish line, a car driving through the pit corridor wraps from `prev_dist = track_len - 0x40000` to `cur_dist = 0x20000`. Before comparing any marker, `car_update_pit_state` adds `track_len` to `cur_dist` whenever `cur_dist < track_len / 2` (and likewise for `prev_dist`), keeping box (`entries[box].f14`) and exit (`entries[count - 2].f14` / `entries[count - 1].f14`) tests strictly monotonic across the lap seam.

Switching `car->drive_mode` via `car_set_drive_mode` assigns the matching analytical line (`DRIVE_PIT_IN` and `DRIVE_PIT_OUT` take line 3; `DRIVE_PIT_STOP` takes line 4 and clears active car-to-car collision pairs; `DRIVE_RACE` calls `course_line_pick(6)`):

1. Pit-lane entry (`default` -> `DRIVE_PIT_IN = 2`): entering the pit corridor (`f3a & 0x10`) and crossing `entries[1].f14` (or `entries[0].f14` for AI cars needing tires, `f3a & 8`) hands the car to pit control.
2. Entry speed check and abort (`DRIVE_PIT_IN = 2`): immediately aborts to `DRIVE_PIT_OUT` (4) if the race lap limit (`g_gtmain_race_lap_limit`) is already reached (notice 8) or tire wear is disabled (`g_gtmain_tire_temp_max == 0`, notice 9). At `entries[box].f14 - 0x140000` (20 m before the car's pit box), it checks forward speed `f6bc <= 0x1E8FB` (125,179 `Q12` m/s, ~110.0 km/h): cars at or below 110 km/h enter `DRIVE_PIT_STOP` (3), while faster cars abort to `DRIVE_PIT_OUT` (4) with notice 7.
3. Pit-box stop and 5-second service (`DRIVE_PIT_STOP = 3`): in Japan, there is no tire-wear prerequisite at box crossing; crossing `entries[box].f14` calls `car_reset` and starts the 5.0-second jack and service timer (`f0c = 5 * g_gtmain_frame_rate_alias`, or 1 when `g_gtmain_pit_menu_stage_flag != 0`), mounting fresh tires at 1.0 s remaining (`f0c == frame_rate` -> `car_reset_tires`). In North America and Europe (`GT_LOCALE_WEST`), `car_update_pit_state` counts worn wheels across all four `struct PitStateWheel` entries (`wheels[i].wear != g_gtmain_tire_temp_cold_min`); if `worn == 0`, the car skips box service and leaves mode 3 for `DRIVE_PIT_OUT` (4) once `cur_dist >= target + 0x10000`.
4. Pit exit (`DRIVE_PIT_OUT = 4` -> `DRIVE_RACE = 0`): uses the penultimate marker (`entries[count - 2].f14`) for active players and the final marker (`entries[count - 1].f14`) for AI cars (`f699 != 0`) and already-finished cars (`car->race_finished != 0`). Crossing `exit_dist` returns control to `DRIVE_RACE` (or calls `car_mark_finished` when `car->race_finished != 0`); a player leaving the pit corridor early (`(f3a & 0x10) == 0 && cur_dist < track_len`) returns to `DRIVE_RACE` immediately.

Pre-race and practice pit menus (`src/GTMAIN/pit_menu.c`, `pit_menu_open` in `src/GTMAIN/menu_context_init.c`) pause CD-XA audio (`xa_stop(1)`), open `tune_pit_screen` or `g_gtmain_tune_file_screen_desc`, and run `race_menu_run_loop`. 3D course rendering is documented in [mesh-rendering.md](mesh-rendering.md), and on-disc `COURSE.DAT` packing lives in [../formats.md](../formats.md).
