# GTE wall raycasting, surface contacts, and vehicle collisions

During Passes 2 and 3 of `step_race_physics()` (`src/GTMAIN/physics/step_race_physics.c`), `GTMAIN` advances every active car's world coordinates against track barrier walls, resolves car-to-car momentum exchanges and interpenetration push-out, and samples 3D road heights and surface materials beneath all four wheels. Remarkably, the swept 2D track-wall intersection test runs inside the PlayStation Geometry Transformation Engine (COP2) rather than on the CPU, multiplexing the 1 KiB Scratchpad RAM at `0x1F800004` across `WallProbe` rays and 24-slot `ContactSample` road queries.

```mermaid
flowchart TD
    ADV["Pass 2: car_advance_check_wall() -> flip 4-corner footprint -> 4 x WallProbe @ 0x1F800004"]
    GTE["probe_track_walls() -> intersect_course_walls(): GTE MVMVA c2 0x406012 & 0x42e012 across 3 TrackNodes"]
    SLIDE["Hit t < 4096: rollback (4096 - t), nudge normal, car_wall_hit_response(), tangent slide + 2nd probe"]
    CAR["Car-to-car: project corners -> sweep pairs -> car_collision_resolve() (mass-weighted + 5 km/h) -> car_collision_separate() (external_force)"]
    PROX["car_update_proximity(): 8-sector radar (lane_clear[8]) & slipstream_in for next tick Pass 1"]
    SURF["Pass 3: build_wheel_surface_queries() -> 24 ContactSample @ 0x1F800004 -> probe_wheel_surfaces() -> update_wheel_contacts()"]
    PIT["Exponential height filter (0.25/0.75), surface ID 0..7, surface flags & 2 -> car->flags_3a |= 0x10 (pit corridor)"]

    ADV --> GTE --> SLIDE --> CAR --> PROX --> SURF --> PIT
```

## Hardware GTE 2D wall raycasting

`car_advance_check_wall()` (`src/GTMAIN/physics/car_collision.c`) advances a car's `(x, y, z, yaw)`, flips its double-buffered 4-corner footprint (`car_update_corners()`), and calls `car_probe_wall_hits()` (`src/GTMAIN/physics/car_suspension.c`). Four `WallProbe` records staged in Scratchpad RAM at `0x1F800004` store each corner's previous-to-current segment (`edge[prev][0..3] << 4` to `edge[cur][0..3] << 4`) with `dist = 4096` (no-hit sentinel).

`probe_track_walls()` (`src/GTMAIN/course/course_sectors.c`) tests all four rays against three `TrackNode` sectors (`node`, `node->next`, and `node->prev`) via `intersect_course_walls()`. Rather than performing 2D cross products on the MIPS R3000A, `intersect_course_walls()` packs each wall edge and all four corner segments directly into the GTE Rotation (`$0..$3`) and Light (`$8..$11`) matrices:

1. Precomputes each ray's local 2D direction `(neg_dz = -dz, dx)` in Scratchpad (zeroing out-of-range coordinates outside `[-32767, 32767]`) and zeroes GTE `V0.z` (`$1`), `V1.z` (`$3`), `R33` (`$4`), and `L33` (`$12`).
2. For each wall edge in the sector, loads edge direction into `V0` (`GTE_LWC2_RAW(0, edge->dir)`), vertex 0 into `R31/R32` (`$3`) and `L11/L12` (`$8`), and vertex 1 into `L31/L32` (`$11`).
3. For each of the 4 corner probes (`inner = 4` down to `1`), loads the ray's `(lx0, lz0)` and `(lx1, lz1)` into Rotation Matrix `$0..$2`, fires `c2 0x406012` (`MVMVA` with Rotation Matrix × `V0`), loads the ray into Light Matrix `$9..$10` and `(neg_dz, dx)` into `V1` (`$2`), and fires `c2 0x42e012` (`MVMVA` with Light Matrix × `V1`).
4. Reads `MAC1..MAC3` (`$25..$27`) from both `MVMVA` passes: opposing signs on the first pass (`(mac1 ^ mac2) < 0`) prove the corner ray straddles the wall line, and opposing signs on the second pass (`(mac3 ^ d3) < 0`) prove the wall segment straddles the ray line.
5. Computes exact hit fraction `t = ((long long)mac1 * 4096) / (mac1 - mac2)`. If `t < cur->dist`, updates `cur->dist = t`, reads the wall vector back out of `V0` (`GTE_SWC2_RAW(0, cur->hit_x)`), and rotates `(hx, hz) -> (hz, -hx)` to record the inward wall normal.

### GTE register allocation inside `intersect_course_walls()`

| GTE register | Operand loaded | Purpose in hardware `MVMVA` intersection test |
| --- | --- | --- |
| `V0` (`$0..$1`) | `edge->dir`, `0` | Track wall edge direction vector `(ex, ez, 0)` |
| `V1` (`$2..$3`) | `cur->neg_dz`, `cur->dx`, `0` | Corner ray perpendicular normal `(-dz, dx, 0)` |
| `R11..R33` (`$0..$4`) | `m0` (`lx0, lz0`), `m1` (`lx1, lz1`), `vert0`, `0` | Evaluates signed perpendicular distances of ray endpoints from wall line (`c2 0x406012`) |
| `L11..L33` (`$8..$12`) | `vert0`, `m1`, `vert1`, `0` | Evaluates signed perpendicular distances of wall endpoints from ray line (`c2 0x42e012`) |
| `MAC1..MAC3` (`$25..$27`) | Cross-product outputs | `(mac1 ^ mac2) < 0` and `(mac3 ^ d3) < 0` certify a true segment-segment intersection |

### Wall rollback, sliding, and regional countdown gating

On any corner hit at fraction `t < 4096`, `car_slide_along_wall()` (`src/GTMAIN/physics/car_collision.c`):

- Rolls the car back by `(4096 - t)` of its step delta (`SCRATCH_STEP_DELTA` at `0x1F8000B4`).
- Nudges position outward along the wall normal by `(-hit_nx >> 4, +hit_nz >> 4)`.
- Applies steering kickback (`car_wall_hit_response()`, clamped to `±64`) and records impact magnitude in `car->impact` (aborts license tests when `car->impact > 1024`, and triggers collision SFX ID 13 when `car->impact_timer == frame_rate`).
- Projects velocity onto the wall tangent and runs one secondary wall probe on the remaining displacement.

Wall-probe gating differs by region (`src/GTMAIN/physics/car_collision.c`): Japan skips wall checks when `car_at_line_endpoint(car)` is nonzero, whereas North America and Europe test `start_countdown_seconds == 0` (`WALL_COUNTDOWN_SECS == 0`).

## Car-to-car impulses and penetration separation

Pairwise vehicle collisions run in two stages during Pass 2 (skipped while `start_countdown_seconds != 0`, and cleared whenever a car enters `DRIVE_PIT_STOP`; implemented in `src/GTMAIN/physics/car_update_time_step.c` and orchestrated by `update_car_collisions()` in `src/GTMAIN/physics/car_collision.c`):

1. **Normal momentum exchange (`car_collision_resolve()`):** Computes relative velocity along the contact normal and exchanges impulse weighted by each car's `car->mass` field: `(mA * vA - mB * vB) / (mA + mB)`, adding a constant minimum rebound velocity of `5,690` (`5.0 km/h` in `Q12` m/s) so glancing contacts separate cleanly. Against an immobile car (`state == 4`), the moving car takes `2×` weight (`w = 8192`). Because `car->mass` doubles as the catch-up physics timestep multiplier (`4096` nominal, `5120` in Western Arcade `START_GTOS`), rubber-banding directly shifts relative collision momentum ([../findings/regional-revisions.md](../findings/regional-revisions.md#western-arcade-mode-applies-a-125-base-physics-timestep-multiplier-that-also-alters-collision-momentum)).
2. **Inner-box push-out (`car_collision_separate()`):** Tests rival corners against an inner bounding box (`15/16` length, `15/32` half-width), clamps maximum normalized penetration `max_pen` into `[2048, 4096]`, multiplies by repulsion stiffness `313,601`, and applies equal-and-opposite `external_force[0..1]` separation forces (doubled against `state == 4`).

## Wheel surface probing, exponential smoothing, and surface materials

Pass 3 updates ground height, surface material ID, and corridor flags for up to 6 cars × 4 wheels = 24 corners staged in Scratchpad RAM (`WHEEL_QUERY_SCRATCHPAD` at `0x1F800004`, `src/GTMAIN/physics/wheel_contacts.c`):

1. `update_wheel_offsets()` projects each wheel's local `(front/rear_axle_arm, half_track)` onto the car's world axes `(axis_x, axis_y)`.
2. `build_wheel_surface_queries()` packs all active wheels into `ContactSample` entries; `probe_wheel_surfaces()` intersects them against the current `TrackNode` mesh.
3. `update_wheel_contacts()` applies a first-order exponential height filter `0.25 * old + 0.75 * (new >> 4)` (if the probe returns invalid sentinel `0x7FFFFFFF`, it clears `ripple_height` without resetting prior ground height), extracts surface ID `0..7`, and checks surface `flags & 2` (the pit-lane corridor bit): any wheel touching `flags & 2` sets bit `0x10` in `car->flags_3a` (`CarPhys.flags_3a` track/pit status byte), suspending tire wear, isolating the car from track slipstream/proximity, and enabling pit-lane entry ([course-and-pits.md](course-and-pits.md)).

| Surface ID | Grip (`Q12` scale) | Rolling drag mult | Procedural ripple | Special effects |
| --- | ---: | ---: | ---: | --- |
| `0` (asphalt) | 100% | `0.1×` | 0% | Accumulates tire wear in `car_update_tire_wear()`; paved skid audio `>= 96` |
| `1` (curb) | 90% | `0.2×` | 0% | Front-wheel vibration in `car_update_feedback()` (West adds `|v|` guard when reversing) |
| `2`, `5`, `6` (off-track) | 80% | `12.8×` | 50% / 100% / 0% | Surfaces 2–5 mute tire screech (`skid_volume = 0`), accumulate dust in `car->travel`, and count toward license off-track abort (`4` wheels = abort code 4) |
| `3`, `4` (deep gravel/grass) | 80% | `25.5×` | 50% / 100% | `255×` asphalt rolling drag, procedural `sin(x) + cos(z)` vertical ripple, dust |
| `7` (high-drag apron) | 100% | `1.0×` | 0% | Full grip with `10×` asphalt rolling drag |

For suspension spring/damper integration fed by these wheel contacts, see [vehicle-dynamics.md](vehicle-dynamics.md); for the four other non-standard GTE passes, see [gte-and-gpu-pipeline.md](gte-and-gpu-pipeline.md).

Proof: `src/GTMAIN/course/course_sectors.c`, `src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/car_collision.c`, `src/GTMAIN/physics/car_update_time_step.c`, `src/GTMAIN/physics/wheel_contacts.c`, `src/GTMAIN/physics/car_proximity.c`, `src/GTMAIN/car_physics.h`.
