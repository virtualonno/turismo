# Vehicle dynamics, suspension, tires, and collision

Gran Turismo's physics engine uses no floating-point arithmetic. Each race tick, `step_race_physics()` (`src/GTMAIN/physics/step_race_physics.c`) advances up to six cars stored in `CarSlot` (`6 × 3,380` B, each embedding `CarPhys` in `src/GTMAIN/car_physics.h`) in 32-bit and 64-bit SI fixed-point integer math (`include/math/gt_phys_math.h`) across five ordered passes, time-multiplexing the 1 KiB Scratchpad RAM (`0x1F800000`) as per-pass working storage.

## Fixed-point units and math

The simulation uses one SI fixed-point unit system (see also [../program-map.md](../program-map.md#fixed-point-coordinate-and-timing-conventions) for coordinate-frame swaps and regional timing):

| Quantity | Scale | Verified examples in source |
| --- | --- | --- |
| Length / world position | `Q12` meters (4,096 = 1.0 m) | Pit jack height `1,228` (`0.30 m`, `src/GTMAIN/physics/step_race_physics.c`); wall-clearance offsets |
| Course longitudinal distance | `Q16` meters (65,536 = 1.0 m) | `pos << 4`; checkpoints 50, 100, 200, 400, 1,000 m shifted `<< 16` (`src/GTMAIN/race/race_progress.c`) |
| Velocity | `Q12` m/s (4,096 = 1.0 m/s) | `1,138` = 1 km/h, `2,276` = 2 km/h, `5,690` = 5 km/h, `11,380` = 10 km/h, `45,520` = 40 km/h, `113,800` (`0x1BC88`) = `100.01953125` km/h |
| Time step (`dt`) | `Q16` seconds (65,536 = 1.0 s) | `car_update_time_step()` (`src/GTMAIN/physics/car_update_time_step.c`); `inv_dt` in `Q12` Hz |
| Angles | 4,096 = 360° (`yaw & 0xFFF`) | `512` = 45°, `1,024` = 90°, `2,048` = 180°; `gt_sin_tbl` / `gt_cos_tbl` in `Q12` |
| Gravity | `Q12` m/s² | `40,141` (`40141 / 4096 = 9.80005` m/s², `src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/car_physics_reset.c`) |

`include/math/gt_phys_math.h` defines truncating signed fixed-point multiplies that add `+4095` (or `+65535`) to negative products before arithmetic right shift, matching GCC 2.7.2's signed division-by-power-of-two expansion. `FMUL` and `FMUL_16` widen to 64-bit `long long` intermediates before biasing and shifting, while `FMUL32` and `FMUL32_16` stay in 32-bit `int`. Truncation toward zero changes small negative results: a `Q12` product of `-1` biases to `+4094` and shifts to `0` rather than `-1`.

## Multi-pass tick order and 1 KiB Scratchpad multiplexing

Each tick of `step_race_physics()` (`src/GTMAIN/physics/step_race_physics.c`) feeds the prior tick's wheel ground contacts, surface IDs, and slipstream input (`slipstream_in`) into five sequential passes over the `CarSlot` array, reusing the 1 KiB Scratchpad at `0x1F800000` for each pass:

```mermaid
flowchart TD
    TICK["step_race_physics() (up to 6 CarSlot x 3,380 B; Q12 m / m/s, Q16 dt & lap distance)"]

    subgraph PASS1["Pass 1: update_car_physics() — Scratchpad 0x1F800000 = PhysScratch (532 B: step_time + 6x84 B CarScratch + 6x4 B CarCtrlScratch)"]
        direction TB
        PREP["car_update_time_step (dt/inv_dt), aero drag/downforce/update_slipstream, engine torque/brake, wheel loads & slip angles, pad/replay/AI controls"]
        DYN1["step_car_dynamics(): car_calc_drivetrain -> car_engine_torque (dual-turbo spool[0..1] lag & rev limiter) + car_apply_collision_force + rolling drag"]
        HALF1["Initial car_calc_longitudinal_forces -> Half-step 1: car_integrate_axle_speed(dt >> 1), clamped to saved_speed"]
        MID["Mid-step car_calc_longitudinal_forces -> full-dt car_store_wheel_slip, car_update_wheel_grip, cornering/lateral forces, car_integrate_longitudinal"]
        HALF2["Half-step 2: car_integrate_axle_speed(dt - (dt >> 1)) -> car_update_gearbox -> yaw/lateral -> world velocity -> car_update_tire_wear -> car_cache_step_deltas"]
        PREP --> DYN1 --> HALF1 --> MID --> HALF2
    end

    PASS2["Pass 2: step_collision() -> update_car_collisions() — 4 x WallProbe @ 0x1F800004 & SCRATCH_STEP_DELTA @ 0x1F8000B4 (skipped during countdown): wall rays, car-car impulses, separation, car_update_proximity()"]
    PASS3["Pass 3: build_wheel_surface_queries -> probe_wheel_surfaces -> update_wheel_contacts — WHEEL_QUERY_SCRATCHPAD (24 ContactSample @ 0x1F800004)"]
    PASS4["Pass 4: update_car_body_poses -> update_car_suspensions — SpadSusp (340 B @ 0x1F800000: dt + 6x56 B SpadCar): springs, 6-regime dampers (solve_wheel_suspension), quadratic ARBs, pitch/roll/heave or pit jack, local vel & feedback"]
    PASS5["Pass 5: race_standings_update -> update_race_progress -> race_clock_tick -> update_car_render_pose -> ai_update_catchup / battle_update_catchup"]

    TICK --> PASS1 --> PASS2 --> PASS3 --> PASS4 --> PASS5
    PASS5 -.->|"next tick: wheel ground height, surface ID, loads, slipstream_in"| PASS1
```

| Pass | Scratchpad layout | Footprint / addresses | Source |
| --- | --- | --- | --- |
| Pass 1: Drivetrain & half-step dynamics | `PhysScratch` (`int step_time` + 6 × 84 B `CarScratch` + 6 × 4 B `CarCtrlScratch`) | 532 B at `0x1F800000` | `src/GTMAIN/car_physics.h`, `src/GTMAIN/physics/tire_slip_physics.c` |
| Pass 2: Swept wall probing & step deltas | 4 × `WallProbe` corner rays at `0x1F800004`; `SCRATCH_STEP_DELTA` at `0x1F8000B4` | `0x1F800004` / `0x1F8000B4` | `src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/car_collision.c` |
| Pass 3: Wheel-to-track surface queries | `WHEEL_QUERY_SCRATCHPAD` (24 `ContactSample` records) | `0x1F800004` | `src/GTMAIN/physics/wheel_contacts.c` |
| Pass 4: Suspension & chassis pose | `SpadSusp` (`int dt` + 6 × 56 B `SpadCar`) | 340 B at `0x1F800000` | `src/GTMAIN/physics/car_suspension.c` |
| 3D viewport & quad subdivision | `RenderCtx` + `subdiv_stk[25]` / `subdiv_v[38]` | ~1,024 B at `0x1F800000` | `src/GTMAIN/race/race_frame_loop.c`, `src/GTMAIN/course/course_block_draw_clipped.c` |

Inside `step_car_dynamics()` (`src/GTMAIN/physics/tire_slip_physics.c`), `PhysScratch` stages drivetrain outputs, heading trig, inverse inertia, saved speed, and rolling resistance (`PHYS_SCRATCH->car[i].drag`). Axle speed advances in two half-steps (`dt >> 1`, clamped against `saved_speed` so traction cannot invert slip sign mid-step, then `dt - (dt >> 1)` — placing the extra unit of odd PAL 25 Hz `dt = 2,621` into the second half as `1,310 + 1,311`) around a mid-step `car_calc_longitudinal_forces()` traction refresh. Yaw rate clamps to `±4,096`, `car_integrate_world_velocity()` snaps cars within `±1,137` (`≈ ±1 km/h`) to rest, and `car_update_tire_wear()` runs whenever tire wear is enabled and `(car->flags_3a & 0x10) == 0` (outside the pit corridor).

Across `CarPhys` (`src/GTMAIN/car_physics.h`), the status byte `car->flags_3a` tracks five track/pit flags shared across passes: bit `0x01` (wrong-way driving), bit `0x02` (crossed start/finish in reverse), bit `0x04` (hot tire fell below 87% grip), bit `0x08` (AI pit-stop request / in-pit flag), and bit `0x10` (wheel touching pit-lane corridor surface `flags & 2`).

## Aerodynamics, induced drag, and slipstream

`car_build_physics_params()` (`src/GTMAIN/physics/car_physics_reset.c`) derives drag and front/rear downforce coefficients from frontal area (`width * height`) and air-density constant `g_gtmain_air_density_q12 = 3276` (`~0.80`), adding 10% of combined wing downforce as induced drag:

```c
area          = FMUL(width, height);
drag_k        = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (cd_raw << 12) / 100));
downforce_k_f = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clf_raw << 12) / 100));
downforce_k_r = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clr_raw << 12) / 100));
drag_k       += (downforce_k_r + downforce_k_f) / 10;
```

Every tick in Pass 1 (`update_car_physics()`, `calc_drag()`, `calc_downforce()` in `src/GTMAIN/physics/car_aero_pose.c`), dynamic pressure `q = ((|fwd_speed| >> 5)^2) / 4096` is scaled by `update_slipstream(phys)` and applied equally to both drag and front/rear downforce.

In Pass 2 (`car_update_proximity()` in `src/GTMAIN/physics/car_proximity.c`), drafting triggers only behind a leader exceeding strict `>` `0x1BC88` (`113,800` `Q12` m/s: `113800 * 3.6 / 4096 = 100.01953125 km/h`), within 1.0 second of travel behind (`-spd < bx < 0`, capped by the `0x64000` = 100 m broadphase) and inside the leader's body half-width (`-b_halfw < by < b_halfw`). Raw slipstream rises linearly from `0` at 1.0 s behind to `4,096` (100%) at the bumper (`((long long)(bx + spd) << 12) / spd`), summing across multiple lead cars up to `4,096`. On the following tick's Pass 1, `update_slipstream()` ramps `phys->slipstream` up by `(phys->slipstream_in * (SCRATCH_STEP_TIME / 16)) / 4096` and decays it by `SCRATCH_STEP_TIME / 64` outside the wake, interpolating the aero multiplier from `4,096` (`1.00`) down to `g_gtmain_slipstream_min_drag_q12 = 0x0400` (`1,024 = 0.25`), cutting both drag and downforce by 75% at full draft.

### Constructed example: one slipstream wake tick across Pass 2 -> Pass 1

Because `step_race_physics()` (`src/GTMAIN/physics/step_race_physics.c`) executes Pass 1 (`update_car_physics()`) *before* Pass 2 (`step_collision()` -> `update_car_collisions()` -> `car_clear_proximity()` + `car_update_proximity()`), `update_slipstream()` always consumes the `slipstream_in` latched during the **previous** tick's collision/proximity pass before Pass 2 clears and recomputes it for the next tick.

Consider a constructed NTSC 30 Hz (`dt = 2,184` in `Q16` s) example where trailing car `a` starts with `a->slipstream = 0` directly behind leading car `b` (`by = 0`, inside `(-b_halfw, +b_halfw)`) with `b->fwd_speed = 163,840` (`40.0 m/s = 144.0 km/h > 113,800`) at longitudinal offset `bx = -81,920` (`-20.0 m`, halfway through the `1.0 s` wake window):

1. **Tick `k`, Pass 2 (`car_update_proximity()` in `src/GTMAIN/physics/car_proximity.c`):**
   `spd = 163840 > 0x1bc88` and `-163840 < -81920 < 0` pass, latching `a->slipstream_in = ((-81920 + 163840) << 12) / 163840 = (81920 * 4096) / 163840 = 2,048` (`0.50` in `Q12`).
2. **Tick `k + 1`, Pass 1 (`update_car_physics()` -> `update_slipstream()` in `src/GTMAIN/physics/car_aero_pose.c`):**
   - `SCRATCH_STEP_TIME / 16 = 2184 / 16 = 136` (integer truncation of `136.5`).
   - `a->slipstream += (2048 * 136) / 4096 = 278528 / 4096 = 68` (`0 -> 68`).
   - With `g_gtmain_slipstream_min_drag_q12 = 1,024`, the aero multiplier is `FMUL32(4096 - 1024, 4096 - 68) + 1024 = (3072 * 4028) >> 12 + 1024 = 3021 + 1024 = 4,045` (`4045 / 4096 ≈ 98.75%` of free-air dynamic pressure `q`, reducing `drag_force`, `downforce_f`, and `downforce_r` together by `1.25%` on that first tick in the wake).
3. **Tick `k + 1`, Pass 2:** `update_car_collisions()` calls `car_clear_proximity()` (resetting `a->slipstream_in = 0`) and recomputes `a->slipstream_in` from updated post-step positions for tick `k + 2`.

## Suspension, dampers, anti-roll bars, and weight transfer

`car_build_physics_params()` (`src/GTMAIN/physics/car_physics_reset.c`) computes sprung mass (`mass - 2 * (unsprung_f + unsprung_r)`) and solves static ride sag analytically, using the quadratic formula `(-k1 + sqrt(k1^2 - 4*k2*c)) / (2*k2)` whenever progressive bump-stop stiffness `k_bump` is nonzero.

Each tick, `update_car_suspensions()` (`src/GTMAIN/physics/car_suspension.c`) stages working state in `SpadSusp` (340 B at `0x1F800000`) across five steps:

1. Suspension travel and ground mask: computes `susp_len[k]` from `car->pos[2] + w->offset_z - w->ground_height - w->ripple_height` scaled by `inv_scale = (car->body_axis_z[2] << 12) / car->axis_z[2]` plus `cfg->susp_f.ride_offset - cfg->tire_radius[0]` (front) or `cfg->susp_r.ride_offset - cfg->tire_radius[1]` (rear), flagging bottomed corners (`susp_len < min_comp`) in `car->ground_mask`.
2. Per-wheel spring and 6-regime damper (`solve_wheel_suspension()` in `src/GTMAIN/physics/solve_wheel_suspension.c`): if `comp > max_comp`, the wheel lifts (`grounded = 0`, `air_count++`, `force_total = 0`, `damper_f = 0`, `spring_f = -preload`, returns `-preload`). Otherwise `comp` clamps at `min_comp`, adding linear spring force `-(clamped * k_spring) / 4096` and quadratic bump-stop force `+ FMUL((clamped * clamped) / 4096, k_bump)` when `clamped < 0`. Damper force evaluates `vel = FMUL(comp - prev_comp, inv_dt)` against a 6-segment asymmetric piecewise-linear bump/rebound curve with independent low-speed slopes (`d_pos_slope1`, `d_neg_slope1`), high-speed slopes (`d_pos_slope2`, `d_neg_slope2`), knee speeds (`d_*_speed1`), and ceilings (`d_*_speed2`, `d_*_force2`).
3. Quadratic anti-roll bars and load transfer: anti-roll bar force is quadratic in left-right travel difference (`diff = w[L].comp - w[R].comp`, `arb = FMUL(sign(diff) * FMUL32(diff, diff), spec->arb_k)`). Longitudinal and lateral terms (`car->lon_force_total - car->collision_lon_force` and `-car->lat_accel`) transfer load via CG-height-to-wheelbase/track ratios (`cfg->cg_wheelbase_ratio`, `cfg->cg_track_ratio`), combined with half of `car->downforce_f` or `car->downforce_r` at each corner.
4. Pitch, roll, heave, and pit-jack override (`src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/step_race_physics.c`): during a pit stop (`car->pit_stop_timer >= 2`), `pit_jack_lift_height()` raises the floor linearly over the first 0.5 s to `1,228` (`0.30 m`, `phase = 1`), holds at `1,228` for 4.0 s (`phase = 2`) while slewing yaw onto `CourseLineTbl->lines[4]->segs[car->pit_entry_index].angle` at `(dt * 341) / 65536`, and drops the jack floor back to `0` (`body_pos[2]`, `phase = 0`) for the final 0.5 s so `car_apply_body_height_floor()` settles the car back onto its tires. Outside pits, pitch, roll, and vertical velocity integrate spring then damper impulses, snapping `pitch_vel`, `roll_vel`, or `vel[2]` to `0` whenever damping flips its sign. Pitch and roll clamp to `±512` (`±45°`), and gravity subtracts `FMUL32_16(dt, 40141)` (`9.80 m/s²`) from `vel[2]`. Across all three regions in `src/GTMAIN/physics/car_suspension.c`, roll spring torque uses `cfg->roll_lever_inv_inertia_f` and `cfg->roll_lever_inv_inertia_r`, whereas roll damper torque immediately below uses `cfg->pitch_lever_inv_inertia_f` and `cfg->pitch_lever_inv_inertia_r`.
5. Bottom-out correction: if any corner stays below `min_comp`, adjusts chassis `roll`, `pitch`, and `pos[2]` directly via `atan2_long()` and clamps downward `vel[2]` to the road plane tangent.

## Tires, camber, surface tables, and tire wear

`update_car_wheel_loads()` (`src/GTMAIN/physics/tire_slip_physics.c`) computes effective camber `|static_camber ∓ (car_roll - road_roll)|` through front/rear camber curves (`curve_table_lookup()`), scales vertical load by tire-wear grip, passes it through a nonlinear load-sensitivity curve (`curve_eval_i32()`), multiplies by the camber factor, and scales by `g_gtmain_surface_grip_scale_q12[surface]`. Slip-angle weighting (`calc_slip_angle()`) fades linearly from `0` at `<= 1,138` (`1.0 km/h`) to `4,096` at `>= 11,380` (`10.0 km/h`); below `5,690` (`5.0 km/h`) with axle slip within `±1,137`, `calc_low_speed_lateral_damping()` adds viscous lateral damping; `tire_curve_eval_angle()` folds slip angles symmetrically around `±90°` (`±1,024`).

`update_wheel_contacts()` (`src/GTMAIN/physics/wheel_contacts.c`) filters wheel ground height exponentially (`0.25 * old + 0.75 * (new >> 4)` — an invalid `height == 0x7fffffff` clears `ripple_height` without resetting prior ground height). `physics_init_tables()` (`src/GTMAIN/physics/tire_slip_physics.c`) initializes surfaces 0–7 from `drag_setup` (descriptive labels below reflect observed physics parameters rather than embedded surface-name strings):

| Surface ID | Grip (`g_gtmain_surface_grip_scale_q12`) | Rolling drag mult (`g_gtmain_surface_drag_scale_q12`) | Vertical ripple (`surface_ripple_scale`) | Effects |
| --- | ---: | ---: | ---: | --- |
| 0 (paved / primary) | 100% | 0.1× | 0% | Only surface that accumulates tire wear |
| 1 (curb / rumble) | 90% | 0.2× | 0% | Triggers front-wheel vibration in `car_update_feedback()` |
| 2, 5, 6 (high-drag off-track) | 80% | 12.8× | 50% (2), 100% (5), 0% (6) | Surfaces 2–5 zero `skid_volume` and add dust to `car->travel` |
| 3, 4 (extreme-drag off-track) | 80% | 25.5× | 50% (3), 100% (4) | 255× surface-0 drag, procedural `sin(x)+cos(z)` ripple, and dust |
| 7 (full-grip high-drag apron) | 100% | 1.0× | 0% | Full grip, 10× surface-0 rolling drag |

Rolling resistance also scales surface-weighted load by an 8-point speed curve `g_gtmain_aero_drag_curve` (0, 4, 20, 58, 116, 200, 308, 400 km/h -> 0.000, 0.000, 0.010, 0.015, 0.032, 0.072, 0.144, 0.255).

In `car_update_tire_wear()` (`src/GTMAIN/physics/tire_slip_physics.c`) and `set_tire_temperature_level()` (`src/GTMAIN/physics/car_aero_pose.c`), tires wear only on surface 0 proportionally to `((load + static_load) / 3) * (lon_slip * k_lon + lat_slip * k_lat) * dt`, with longitudinal weight `k_lon` (35%) equal to 4.375× lateral weight `k_lat` (8%) (`src/GTMAIN/physics/car_physics_reset.c`) and stickier compounds (`grip >= 175`) wearing at twice the street-tire slope. Each tire starts cold at negative temperature (`-50,000` in level 1; `-30,000` in level 2) with a `-10%` grip penalty, reaches 100% peak grip at `0`, degrades gently to 85% at the knee (`300,000` / `150,000`), and drops to 75% at saturation (`350,000` / `180,000`). Once any hot tire drops below 87% grip (`g_gtmain_tire_pit_grip_thresh_q12`), `car->flags_3a |= 4` (plus `|= 8` for AI) signals a pit stop.

## Wall collisions and car-to-car collision

`car_advance_check_wall()` and `car_slide_along_wall()` (`src/GTMAIN/physics/car_collision.c`) advance `(x, y, z, yaw)`, flip the double-buffered 4-corner array (`car_update_corners()`), and cast four corner rays via `car_probe_wall_hits()` (`WallProbe` at `0x1F800004`, `SCRATCH_STEP_DELTA` at `0x1F8000B4`). On impact at fraction `t`, the solver rolls back `(4096 - t)` of the step, nudges outward by `(-hit_nx >> 4, +hit_nz >> 4)`, applies steering kickback (`car_wall_hit_response()`, clamped to `±64`), projects velocity onto the wall tangent, and runs one secondary wall check on the remainder. Japan skips wall checks when `car_at_line_endpoint()` is nonzero; North America and Europe check `start_countdown_seconds` instead.

Between cars, `car_collision_resolve()` (`src/GTMAIN/physics/car_update_time_step.c`) exchanges mass-weighted normal momentum `(mA*vA - mB*vB) / (mA + mB)` plus a constant minimum rebound velocity of `5,690` (`5.0 km/h`) along the contact normal (against immobile `state == 4` cars, the moving car absorbs 2× weight, `w = 8192`). `car_collision_separate()` tests rival corners against an inner box (`15/16` length, `15/32` half-width), clamps normalized penetration `max_pen` to `[2048, 4096]`, scales by stiffness `313,601`, and applies equal-and-opposite `external_force[0..1]` push forces (doubled against `state == 4`).

Engine torque curves, dual-turbo spooling, drivetrain torque splits, ABS/TCS, and gearbox rules live in [drivetrain-and-wheels.md](drivetrain-and-wheels.md).

Proof: `src/GTMAIN/car_physics.h`, `include/math/gt_phys_math.h`, `src/GTMAIN/physics/step_race_physics.c`, `src/GTMAIN/physics/car_aero_pose.c`, `src/GTMAIN/physics/car_proximity.c`, `src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/solve_wheel_suspension.c`, `src/GTMAIN/physics/car_physics_reset.c`, `src/GTMAIN/physics/tire_slip_physics.c`, `src/GTMAIN/physics/wheel_contacts.c`, `src/GTMAIN/physics/car_collision.c`, `src/GTMAIN/physics/car_update_time_step.c`.
