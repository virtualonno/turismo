# Course geometry, racing lines, wall probing, and pit stops

`GTMAIN` tracks every car around a circuit in three coordinate systems at once: discrete `TrackNode` sector indices for local 3D surface and wall tests, continuous `Q16` course distance for laps and pit markers, and piecewise straight-and-arc `CourseLineWaypoint` curves for AI lookahead and pit guidance. Together they turn 3D world positions and `COURSE.DAT` geometry into monotonic lap progress, swept wall-hit rollbacks, pit-corridor flags, and `drive_mode` transitions (`DRIVE_RACE` <-> `DRIVE_PIT_IN` -> `DRIVE_PIT_STOP` -> `DRIVE_PIT_OUT`).

## Track sectors and continuous lap distance

`CourseData` (`g_gtmain_course_data_ptr`, `src/GTMAIN/course_data.h`) stores pointers to `TrackNodes`, course 3D models, camera events, up to 8 `gap_points` (sector split distances plus the lap line at `gap_point_count`), starting grid origin and heading (`grid_origin`, `grid_angle`), 16 starting `grid_pos[16][3]` slots, and 33 object buckets: `objects[0..31]` gated by the 32-bit visibility mask plus `objects[32]` drawn unconditionally.

Each `TrackNode` defines an entry plane (`origin[3]`, `normal[3]`), cumulative lap `distance`, and projection weights (`scale_here`, `scale_next`). Starting from a car's current sector, `update_course_sector` (`src/GTMAIN/course/course_sectors.c`) walks `prev` or `next` links until `dot(pos - node->origin, node->normal) >= 0` and the next node's dot product is negative. `course_distance` then projects the car onto both the current and next sector planes using 64-bit widened products before shifting, guarding against a zero denominator and interpolating modulo `TrackNodes->length`:

```c
from     = ((long long)dot_long_short(pos - node->origin, node->normal) * node->scale_here) >> 12;
to       = ((long long)dot_long_short(next->origin - pos, next->normal) * node->scale_next) >> 12;
total    = to + from;
fraction = (total != 0) ? ((long long)from * 4096) / total : 0;
```

License tests on the stadium oval (mode 4) skip `TrackNode` lookup altogether. `oval_track_frame_set` and `oval_track_distance` (`src/GTMAIN/physics/wheel_contacts.c`) project `(pos - origin)` onto an analytical 2D stadium frame (`|x| <= 0xA000` straights with semicircular ends scaled by 84, total lap `0x7C0000` in `Q16` meters).

## Swept wall probing and pit-corridor flags

`car_probe_wall_hits()` (`src/GTMAIN/physics/car_suspension.c`) packs a car's four swept corner segments (`edge[prev][0..3] << 4` to `edge[cur][0..3] << 4`) into four `WallProbe` records in Scratchpad RAM at `0x1F800004`, initialized with `dist = 4096` (the no-hit sentinel). `probe_track_walls()` (`src/GTMAIN/course/course_sectors.c`) intersects all four rays against three sectors (`node`, `node->next`, and `node->prev` via `intersect_course_walls()`). `car_probe_wall_hits()` returns a 4-bit corner hit mask, writes the earliest hit fraction (`*out_t`) and winning corner index (`*out_idx`) through output parameters, and stores the wall normal directly into `car->hit_normal[0..1]`.

Wheel surface probing runs through a separate scratchpad pass (`build_wheel_surface_queries()`, `probe_wheel_surfaces()`, and `update_wheel_contacts()` in `src/GTMAIN/physics/wheel_contacts.c`, staging 24 `ContactSample` queries at `0x1F800004`). Whenever any wheel gets a valid surface hit carrying `flags & 2` (the surface record's pit-lane corridor bit), `update_wheel_contacts()` sets pit-corridor bit `0x10` on `car->flags_3a` (`CarPhys.flags_3a`, whose other bits mark wrong-way `0x01`, reverse lap crossing `0x02`, hot-tire pit alert `0x04`, and AI pit request `0x08`). Downstream, `step_car_dynamics()` (`src/GTMAIN/physics/tire_slip_physics.c`) checks `(car->flags_3a & 0x10) == 0` before calling `car_update_tire_wear()`, suspending tire wear inside the pit corridor; proximity and slipstream checks isolate pit-lane cars from track cars, and `car_update_pit_state()` gates pit entry on bit `0x10`.

## Analytical racing lines and track-bank probing

`CourseLineTbl` (`g_gtmain_course_line_tbl_ptr`, `src/GTMAIN/course_line.h`) indexes up to 8 `CourseLine` arrays (`lines[0..7]`): main and alternate overtaking lines (0–2, switched via `course_line_pick`, `course_line_toward_1`, `course_line_toward_2`, and `course_line_rejoin`), the pit-in/pit-out lane (line 3), and the pit-box line (line 4).

Each 40-byte `CourseLineWaypoint` (`src/GTMAIN/course_line.h`) encodes either a straight (`segment_type == COURSE_LINE_SEG_STRAIGHT`, `0`) or a constant-radius circular arc (`segment_type == COURSE_LINE_SEG_CORNER`, `1`) with start `(x, y)`, `surface_height`, longitudinal `pos`, signed `radius`, `pitch_angle`, road `bank_angle`, and tangent `angle`. `course_line_sample()` interpolates closed racing lines linearly on straights and angularly around arc centers on curves; `course_line_sample_open()` samples open pit-lane segments with half-lap wraparound. At course load time, `course_lines_init()` (`src/GTMAIN/ai/course_lines_init.c`) walks every waypoint, tracks its `TrackNode` sector, and probes the 3D road mesh around each point to populate banking and elevation directly from track geometry.

## Pit-stop state machine and lap-seam wraparound

```mermaid
stateDiagram-v2
    [*] --> DRIVE_RACE : mode 0 (lines 0..2)
    DRIVE_RACE --> DRIVE_PIT_IN : mode 2 (line 3) — flags_3a & 0x10 and entry marker crossed
    DRIVE_PIT_IN --> DRIVE_PIT_OUT : abort if lap limit reached (notice 8), wear off (notice 9), or speed > 110 km/h (0x1E8FB, notice 7)
    DRIVE_PIT_IN --> DRIVE_PIT_STOP : mode 3 (line 4) — 20 m before box and speed <= 110 km/h
    DRIVE_PIT_STOP --> DRIVE_PIT_OUT : JP always 5 s jack & car_reset_tires at 1 s; West skips service if 0 worn tires
    DRIVE_PIT_OUT --> DRIVE_RACE : exit marker crossed (count-2 player / count-1 AI) or early corridor exit
```

`car_update_pit_state(car, cur_dist, prev_dist)` (`src/GTMAIN/ai/course_line_follow.c`) reads `g_gtmain_course_line_tbl_ptr->lines[4]` (`CourseLine`, holding `count` and `CourseLineWaypoint segs[]`). Because pit lanes normally straddle the start/finish line, a car driving through the pit corridor wraps from `prev_dist = track_len - 0x40000` to `cur_dist = 0x20000`. Before comparing any marker, `car_update_pit_state()` adds `track_len` to `cur_dist` whenever `cur_dist < track_len / 2` (and likewise for `prev_dist`), keeping box (`entries[car->pit_entry_index].pos`) and exit (`entries[count - 2].pos` / `entries[count - 1].pos`) tests strictly monotonic across the lap seam.

### Worked lap-seam arithmetic example

Suppose a circuit has `track_len = 0x300000` (`48.0 * 65536` in `Q16`, halfway mark `0x180000`), pit entry sits at `0x2D0000`, pit box sits at `0x020000` (after start/finish), and pit exit sits at `0x060000`. As a car crosses the start/finish line inside the pit corridor from `prev_dist = 0x2F8000` to `cur_dist = 0x008000`:

- `prev_dist >= 0x180000`, so `prev_dist` stays `0x2F8000`.
- `cur_dist < 0x180000`, so `car_update_pit_state()` normalizes `cur_dist` to `0x008000 + 0x300000 = 0x308000`.
- The box marker `0x020000` (likewise shifted above `track_len` to `0x320000`) and its 20 m speed-check gate (`0x320000 - 0x140000 = 0x1E0000`, or `target - 0x140000`) stay strictly ordered across the seam with zero false wrap triggers.

Switching `car->drive_mode` via `car_set_drive_mode()` assigns the matching analytical line (`DRIVE_PIT_IN` and `DRIVE_PIT_OUT` take line 3; `DRIVE_PIT_STOP` takes line 4 and clears active car-to-car collision pairs; `DRIVE_RACE` calls `course_line_pick(6)`):

1. Pit-lane entry (`default` -> `DRIVE_PIT_IN = 2`): entering the pit corridor (`car->flags_3a & 0x10`) and crossing `entries[1].pos` (or `entries[0].pos` for AI cars needing tires, `car->flags_3a & 8`) hands the car to pit control.
2. Entry speed check and abort (`DRIVE_PIT_IN = 2`): immediately aborts to `DRIVE_PIT_OUT` (4) if the race lap limit (`g_gtmain_race_lap_limit`) is already reached (notice 8) or tire wear is disabled (`g_gtmain_tire_temp_max == 0`, notice 9). At `entries[car->pit_entry_index].pos - 0x140000` (20 m before the car's pit box), it checks forward speed `car->fwd_speed <= 0x1e8fb` (125,179 `Q12` m/s, ~110.0 km/h): cars at or below 110 km/h enter `DRIVE_PIT_STOP` (3), while faster cars abort to `DRIVE_PIT_OUT` (4) with notice 7.
3. Pit-box stop and 5-second service (`DRIVE_PIT_STOP = 3`): in Japan, there is no tire-wear prerequisite at box crossing; crossing `entries[car->pit_entry_index].pos` calls `car_reset()` and starts the 5.0-second jack and service timer (`car->pit_stop_timer = g_gtmain_frame_rate_alias * 5`, or 1 when `g_gtmain_pit_menu_stage_flag != 0`), raising the chassis by 0.30 m (`1228` in `Q12`, `pit_jack_lift_height()`) over 0.5 s, slewing yaw onto line 4, and mounting fresh tires at 1.0 s remaining (`car->pit_stop_timer == g_gtmain_frame_rate_alias` -> `car_reset_tires()`). In North America and Europe (`GT_LOCALE_WEST`), `car_update_pit_state()` counts worn wheels across all four wheel records (`car->w[i].temperature != g_gtmain_tire_temp_cold_min`); if `worn == 0`, the car skips box service and leaves mode 3 for `DRIVE_PIT_OUT` (4) once `cur_dist >= target + 0x10000`.
4. Pit exit (`DRIVE_PIT_OUT = 4` -> `DRIVE_RACE = 0`): uses the penultimate marker (`entries[count - 2].pos`) for active players and the final marker (`entries[count - 1].pos`) for AI cars (`car->state != 0`) and already-finished cars (`car->finished != 0`). Crossing `exit_dist` returns control to `DRIVE_RACE` (or calls `car_mark_finished()` when `car->finished != 0`); a player leaving the pit corridor early (`(car->flags_3a & 0x10) == 0 && cur_dist < track_len`) returns to `DRIVE_RACE` immediately.

Pre-race and practice pit menus (`src/GTMAIN/pit/pit_menu.c`, `pit_menu_open()` in `src/GTMAIN/menus/menu_context_init.c`) pause CD-XA audio (`xa_stop(1)`), open `tune_pit_screen` or `g_gtmain_tune_file_screen_desc`, and run `race_menu_run_loop()`. Hardware GTE wall raycasting and surface material physics live in [collision-and-surfaces.md](collision-and-surfaces.md), AI corner braking and line switching live in [ai-and-racing-lines.md](ai-and-racing-lines.md), 3D course rendering is documented in [mesh-rendering.md](mesh-rendering.md), and on-disc `COURSE.DAT` packing lives in [../formats.md](../formats.md).

Proof: `src/GTMAIN/course_data.h`, `src/GTMAIN/course_line.h`, `src/GTMAIN/course/course_sectors.c`, `src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/wheel_contacts.c`, `src/GTMAIN/ai/course_lines_init.c`, `src/GTMAIN/ai/course_line_follow.c`, `src/GTMAIN/pit/pit_menu.c`, `src/GTMAIN/tuning/tune_pit_menu.c`.
