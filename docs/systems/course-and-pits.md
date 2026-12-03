# Course Geometry, Racing Lines, Wall Probing, and Pit Stops

**Question answered:** How does `GTMAIN` track each car's position around a circuit, sweep corners against track walls, detect the pit-lane corridor, and drive pit stops cleanly across the start/finish lap seam?  
**Inputs:** `COURSE.DAT` (`CourseData` / `TrackNodes`), `CourseLineTbl` analytical racing/pit lines, and per-car 3D world positions.  
**Observable result:** Monotonic lap distance, wall-hit normals and rollback fractions, surface/corridor flags, and `drive_mode` transitions (`DRIVE_RACE` ↔ `DRIVE_PIT_IN` → `DRIVE_PIT_STOP` → `DRIVE_PIT_OUT`).

## Three Complementary Track Coordinates

Every car is tracked in **three separate coordinate systems**, each used where it fits best:
1. **Sector index (`TrackNode`):** Used for local 3D surface queries, swept wall probing (`node`, `node->next`, `node->prev`), and course visibility-list selection.
2. **Continuous course distance (`Q16` meters along the lap):** Used for lap/split/checkpoint crossings, standings, and pit-lane marker comparisons.
3. **Analytical line / segment (`CourseLineWaypoint`):** Piecewise straight-and-arc curves used by AI lookahead steering, pit-lane guidance, and pit-box yaw alignment.

## Track Sectors and Continuous Lap Distance (`course_data.h`, `track_node.h`, `src/GTMAIN/course_sectors.c`, `src/GTMAIN/wheel_contacts.c`)

- **`CourseData` (`g_gtmain_course_data_ptr`, `src/GTMAIN/course_data.h`):** Holds pointers to `TrackNodes`, course 3D models, camera events, up to 8 `gap_points` (sector split distances plus the lap line at index `gap_point_count`), starting grid origin/angle (`grid_origin`, `grid_angle`), 16 starting `grid_pos[16][3]` slots, and **32 visibility-masked object buckets (`objects[0..31]`) plus 1 unconditional bucket (`objects[32]`)**.
- **Sector tracking (`update_course_sector`, `src/GTMAIN/course_sectors.c`):** Each `TrackNode` defines an entry plane (`origin[3]`, `normal[3]`), cumulative lap `distance`, and projection weights (`scale_here`, `scale_next`). Starting from a car's current sector, `update_course_sector` walks `prev` or `next` links until `dot(pos - node->origin, node->normal) >= 0` and the next node's dot product is `< 0`.
- **Continuous lap distance (`course_distance`, `src/GTMAIN/course_sectors.c`):** Projects the car onto both current and next sector planes using widened 64-bit products before shifting, and guards against a zero denominator:
  ```c
  from     = ((long long)dot_long_short(pos - node->origin, node->normal) * node->scale_here) >> 12;
  to       = ((long long)dot_long_short(next->origin - pos, next->normal) * node->scale_next) >> 12;
  total    = to + from;
  fraction = (total != 0) ? ((long long)from * 4096) / total : 0;
  ```
  and interpolates modulo `TrackNodes->length`.
- **Analytical stadium-oval distance (`oval_track_frame_set`, `oval_track_distance`, `src/GTMAIN/wheel_contacts.c`):** License tests on the oval (mode `4`) bypass `TrackNode` lookup altogether, projecting `(pos - origin)` onto an analytical 2D stadium frame (`|x| <= 0xA000` straights with semicircular ends scaled by `* 84`, total lap `0x7C0000` in `Q16` meters).

## Swept Wall Probing and Pit-Corridor Surface Flags (`src/GTMAIN/course_sectors.c`, `src/GTMAIN/car_suspension.c`, `src/GTMAIN/wheel_contacts.c`)

- **Corner-ray wall intersection (`car_probe_wall_hits`, `src/GTMAIN/car_suspension.c`; `probe_track_walls`, `src/GTMAIN/course_sectors.c`):** Packs each car's four swept corner segments (`edge[prev][0..3] << 4` to `edge[cur][0..3] << 4`) into four **`WallProbe`** records in Scratchpad RAM at **`0x1F800004`**, initialized to `hit_t = 4096` (the sentinel for "no hit"). `probe_track_walls` tests all four rays against **three sectors** — `node`, `node->next`, and `node->prev` (`intersect_course_walls`). `car_probe_wall_hits` **returns a 4-bit corner hit mask**, writes the earliest fraction (`*out_t`) **and winning corner index (`*out_idx`)** through output parameters, and stores the wall normal directly into `car->hit_normal[0..1]` (not as return values).
- **Surface `flags & 2` → car bit `0x10` → no-wear guard:** `build_wheel_surface_queries` / `probe_wheel_surfaces` / `update_wheel_contacts` stage 24 `ContactSample` queries at `0x1F800004`. Whenever any wheel has a valid surface hit carrying **`flags & 2`** (the pit-lane corridor bit in the surface record), `update_wheel_contacts` sets bit **`0x10`** on the car's own state-flags byte (`flags_3a` — a separate bitmask in a different record). Downstream, `step_car_dynamics` (`src/GTMAIN/tire_slip_physics.c`) checks `(flags_3a & 0x10) == 0` before calling `car_update_tire_wear`, suspending tire wear while inside the pit corridor, while proximity/slipstream checks isolate pit-lane cars from track cars and `car_update_pit_state` gates pit entry on bit `0x10`.

## Analytical Racing Lines and Track-Bank Probing (`course_lines_init.c`, `course_line_follow.c`, `course_line.h`)

`CourseLineTbl` (`g_gtmain_course_line_tbl_ptr`, `src/GTMAIN/course_line.h`) indexes up to 8 `CourseLine` arrays (`lines[0..7]`): main and alternate overtaking lines (`0..2`, selected via `course_line_pick`, `course_line_toward_1`, `course_line_toward_2`, `course_line_rejoin`), the pit-in/pit-out lane (`line 3`), and the pit-box line (`line 4`).

- **Straight + circular-arc waypoints (`CourseLineWaypoint`, `src/GTMAIN/course_line_follow.c:4-15`):** Each 40-byte `CourseLineWaypoint` encodes either a **straight (`f00 == 0`)** or a **constant-radius circular arc (`f00 == 1`)** with start `(x, y)`, longitudinal `pos`, signed `radius`, tangent `angle`, and measured road banking `f20`. `course_line_sample` interpolates closed racing lines (linearly on straights, angularly around arc centers on curves); `course_line_sample_open` samples open pit-lane segments with half-lap wraparound.
- **Load-time surface probing (`course_lines_init`, `course_lines_init.c`):** When a course loads, `course_lines_init` walks every racing-line waypoint, tracks its `TrackNode` sector, and probes the 3D road mesh around each waypoint to populate banking and elevation directly from track geometry.

## Pit-Stop State Machine and Lap-Seam Trace (`src/GTMAIN/course_line_follow.c`, `src/GTMAIN/pit_menu.c`)

`car_update_pit_state(car, cur_dist, prev_dist)` (`src/GTMAIN/course_line_follow.c`) uses its own TU-local `CourseLineTbl` view (distinct from `course_line.h`'s shared view) to read `CourseLineTbl->pit` (**`struct PitLaneTable`**, holding `count` and `struct PitLaneNode entries[]`).

- **Worked lap-seam wraparound (`car_update_pit_state` in `src/GTMAIN/course_line_follow.c`):** Because pit lanes typically straddle the start/finish line, a car driving through the pit corridor wraps from `prev_dist = track_len - 0x40000` to `cur_dist = 0x20000` (inside the first half of the new lap). Before testing any marker, `car_update_pit_state` adds `+track_len` to `cur_dist` whenever `cur_dist < track_len / 2` (and likewise for `prev_dist`), keeping box (`entries[box].f14`) and exit (`entries[count - 2].f14` / `entries[count - 1].f14`) comparisons strictly monotonic across the start/finish seam.

Switching `car->drive_mode` via `car_set_drive_mode` moves the car onto the matching analytical line (`DRIVE_PIT_IN` / `DRIVE_PIT_OUT` → line `3`; `DRIVE_PIT_STOP` → line `4`, clearing active car-to-car collision pairs; `DRIVE_RACE` → `course_line_pick(6)`):

1. **Pit-lane entry (`default` → `DRIVE_PIT_IN = 2`):** Entering the pit corridor (`f3a & 0x10`) and crossing entry marker `entries[1].f14` (or `entries[0].f14` for AI cars needing tires, `f3a & 8`) hands the car to pit control (`DRIVE_PIT_IN`).
2. **Entry speed check & abort (`DRIVE_PIT_IN = 2`):**
   - Immediately aborts to `DRIVE_PIT_OUT (4)` if the race lap limit (`g_gtmain_race_lap_limit`) is already satisfied (`notice 8`) or tire wear is disabled (`g_gtmain_tire_temp_max == 0`, `notice 9`).
   - At `entries[box].f14 - 0x140000` (`20 m` before the car's pit box), checks forward speed `f6bc <= 0x1E8FB` (`125,179` Q12 m/s ≈ **`110.0 km/h`**). Cars at or below `110 km/h` enter `DRIVE_PIT_STOP (3)`; faster cars abort straight to `DRIVE_PIT_OUT (4)` with `notice 7`.
3. **Pit-box stop & 5-second service (`DRIVE_PIT_STOP = 3`, `car_update_pit_state` in `src/GTMAIN/course_line_follow.c`):**
   - **Japan:** Has **no tire-wear prerequisite at pit-box crossing** (entry corridor, speed, and lap-limit gates above still apply). Crossing `entries[box].f14` calls `car_reset` and starts the **`5.0`-second** jack/service timer (`f0c = 5 * g_gtmain_frame_rate_alias`, or `1` when `g_gtmain_pit_menu_stage_flag != 0`); fresh tires mount at `1.0 s` remaining (`f0c == frame_rate` → `car_reset_tires`).
   - **North America & Europe (`#if defined(VERSION_US) || defined(VERSION_EU)`):** Counts worn wheels across all four **`struct PitStateWheel`** entries (`wheels[i].wear != g_gtmain_tire_temp_cold_min`). If `worn == 0` (all four tires still fresh), the car does not start box service and instead leaves mode `3` for `DRIVE_PIT_OUT (4)` (clearing `f3a & 4`) once `cur_dist >= target + 0x10000`.
4. **Pit exit (`DRIVE_PIT_OUT = 4` → `DRIVE_RACE = 0`, `car_update_pit_state` in `src/GTMAIN/course_line_follow.c`):** Uses the penultimate marker (`entries[count - 2].f14`) for active players and the **last marker (`entries[count - 1].f14`)** for both AI cars (`f699 != 0`) and **already-finished cars (`car->race_finished != 0`)**. Crossing `exit_dist` returns control to `DRIVE_RACE` (or calls `car_mark_finished` when `car->race_finished != 0`), and a player leaving the pit corridor early (`(f3a & 0x10) == 0 && cur_dist < track_len`) returns to `DRIVE_RACE` immediately.
5. **Pit menu (`src/GTMAIN/pit_menu.c`, `pit_menu_open` in `src/GTMAIN/menu_context_init.c`):** Opens pre-race/practice pit menu screens (`tune_pit_screen` or `g_gtmain_tune_file_screen_desc`), pauses CD-XA audio (`xa_stop(1)`), and runs `race_menu_run_loop` (`race_menu_run_loop_eu` in Europe).

*Boundary:* 3D course polygon rendering is documented in [mesh-rendering.md](mesh-rendering.md), and on-disc `COURSE.DAT` archive packing is summarized in [../formats.md](../formats.md).
