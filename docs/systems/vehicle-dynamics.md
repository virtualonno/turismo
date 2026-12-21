# Vehicle dynamics, suspension, tires, and collision

Gran Turismo's physics engine uses no floating-point arithmetic. Each race tick, `step_race_physics` (`src/GTMAIN/step_race_physics.c`) advances up to six cars stored in `CarSlot` (`6 × 3,380` B, each embedding `CarPhys` in `src/GTMAIN/car_physics.h`) in 32-bit and 64-bit SI fixed-point integer math (`include/gt_phys_math.h`) across five ordered passes, multiplexing the 1 KiB Scratchpad RAM (`0x1F800000`) as per-pass scratch data.

## One corner from wheel contact to the next tick

Tracing a single wheel corner through `step_race_physics`:

1. Prior wheel contacts feed loads and slip: the previous tick's `WheelPhys` ground height, surface ID, and wear drive `update_car_wheel_loads` and `update_car_slip_angles` (`src/GTMAIN/tire_slip_physics.c`), while `car_update_time_step` scales this car's `dt` by `scale / 4096` and scales `inv_dt` inversely.
2. Drivetrain and first axle half-step (`step_car_dynamics` in `src/GTMAIN/tire_slip_physics.c`): `car_calc_drivetrain` writes front and rear drive and brake torques into `PhysScratch` at `0x1F800000`, `car_calc_longitudinal_forces` evaluates initial traction, and `car_integrate_axle_speed` advances axle angular velocity by `dt >> 1` (clamped against `saved_speed`).
3. Mid-step traction refresh and full longitudinal step: `car_calc_longitudinal_forces` recomputes traction at the mid-step axle speed; `car_store_wheel_slip`, `car_update_wheel_grip`, `car_calc_cornering_forces`, `car_calc_lateral_forces`, and `car_integrate_longitudinal` then advance the chassis across the full `dt`.
4. Second axle half-step (`dt - (dt >> 1)`): `car_integrate_axle_speed` finishes axle spin (an odd `dt` such as PAL 25 Hz 2,621 splits as `1310 + 1311`, placing the extra unit in the second half), followed by gearbox, yaw/lateral, world velocity, and tire-wear updates.
5. Collision and swept wall probes (`update_car_collisions` in `src/GTMAIN/car_collision.c`): sweeps all four body corners via `WallProbe` records at `0x1F800004` and resolves car-to-car impulses and penetration push-out.
6. Surface contact refresh (`build_wheel_surface_queries` -> `probe_wheel_surfaces` -> `update_wheel_contacts` in `src/GTMAIN/wheel_contacts.c`): samples track height, surface ID, and flags at the new corner positions (an invalid `height == 0x7fffffff` clears `ripple_height` without resetting other wheel state).
7. Suspension and chassis pose (`update_car_suspensions` in `src/GTMAIN/car_suspension.c`): evaluates spring, bump-stop, 6-regime damper, anti-roll bar, weight-transfer, and pitch/roll/heave updates, producing the compression and wheel loads that feed step 1 on the next tick.

## Fixed-point units and math (`include/gt_phys_math.h`)

The simulation uses one SI fixed-point unit system:

| Quantity | Scale | Verified examples in source |
| --- | --- | --- |
| Length / world position | `Q12` meters (4,096 = 1.0 m) | Pit jack height 1,228 (0.30 m, `src/GTMAIN/step_race_physics.c`); wall-clearance offsets |
| Course longitudinal distance | `Q16` meters (65,536 = 1.0 m) | `pos << 4`; checkpoints 50, 100, 200, 400, 1,000 m shifted `<< 16` (`src/GTMAIN/race_progress.c`) |
| Velocity | `Q12` m/s (4,096 = 1.0 m/s) | 1,138 = 1 km/h, 2,276 = 2 km/h, 5,690 = 5 km/h, 11,380 = 10 km/h, 45,520 = 40 km/h, 113,800 (`0x1BC88`) = 100 km/h |
| Time step (`dt`) | `Q16` seconds (65,536 = 1.0 s) | `car_update_time_step` (`car_update_time_step.c`); `inv_dt` in `Q12` Hz |
| Angles | 4,096 = 360° (`yaw & 0xFFF`) | 512 = 45°, 1,024 = 90°, 2,048 = 180°; `gt_sin_tbl` / `gt_cos_tbl` in `Q12` |
| Gravity | `Q12` m/s² | 40,141 (`40141 / 4096 = 9.80005` m/s², `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_physics_reset.c`) |

`include/gt_phys_math.h` defines truncating signed fixed-point multiplies that add `+4095` (or `+65535`) to negative products before arithmetic right shift, matching GCC 2.7.2's signed division-by-power-of-two expansion. `FMUL` and `FMUL_16` widen to 64-bit `long long` intermediates before biasing and shifting, while `FMUL32` and `FMUL32_16` stay in 32-bit `int`. Truncation toward zero changes small negative results: a `Q12` product of `-1` biases to `+4094` and shifts to 0 rather than `-1`.

## Multi-pass tick order and 1 KiB Scratchpad multiplexing

```mermaid
flowchart TD
    TICK["step_race_physics() (up to 6 CarSlot × 3,380 B; Q12 m / m/s, Q16 dt & lap distance)"]

    subgraph PASS1["Pass 1: update_car_physics() — Scratchpad 0x1F800000 = PhysScratch (532 B: step_time + 6×84 B CarScratch + 6×4 B CarCtrlScratch)"]
        direction TB
        PREP["car_update_time_step (dt/inv_dt), aero drag/downforce/slipstream, update_car_wheel_loads, update_car_slip_angles, pad/replay/AI controls"]
        DYN1["step_car_dynamics(): car_calc_drivetrain → car_engine_torque (dual-turbo spool[0..1] lag & rev limiter) + car_apply_collision_force + rolling drag"]
        HALF1["Initial car_calc_longitudinal_forces → Half-step 1: car_integrate_axle_speed(dt / 2), clamped to saved_speed"]
        MID["Mid-step car_calc_longitudinal_forces → full-dt car_store_wheel_slip, car_update_wheel_grip, cornering/lateral forces, car_integrate_longitudinal"]
        HALF2["Half-step 2: car_integrate_axle_speed(dt - dt / 2) → car_update_gearbox → yaw/lateral → world velocity → car_update_tire_wear → car_cache_step_deltas"]
        PREP --> DYN1 --> HALF1 --> MID --> HALF2
    end

    PASS2["Pass 2: step_collision() → update_car_collisions() — 4 × WallProbe @ 0x1F800004 & SCRATCH_STEP_DELTA @ 0x1F8000B4: 4-corner wall rays (car_probe_wall_hits), car-car impulses, separation, slipstream"]
    PASS3["Pass 3: build_wheel_surface_queries → probe_wheel_surfaces → update_wheel_contacts — WHEEL_QUERY_SCRATCHPAD (24 ContactSample @ 0x1F800004)"]
    PASS4["Pass 4: update_car_body_poses → update_car_suspensions — SpadSusp (340 B @ 0x1F800000: dt + 6×56 B SpadCar): springs, 6-regime dampers (solve_wheel_suspension), quadratic ARBs, pitch/roll/heave or pit jack, local vel & feedback"]
    PASS5["Pass 5: race_standings_update → update_race_progress → race_clock_tick → update_car_render_pose → ai_update_catchup / battle_update_catchup"]

    TICK --> PASS1 --> PASS2 --> PASS3 --> PASS4 --> PASS5
    PASS5 -.->|"next race tick (wheel ground height, surface ID, loads)"| PASS1
```

Each tick, `step_race_physics` runs five passes over the `CarSlot` array:

1. `update_car_physics` (`src/GTMAIN/car_aero_pose.c`): updates `car->dt` and `inv_dt` (`car_update_time_step`), evaluates drag, downforce, and slipstream, evaluates peak engine torque (`curve_eval_i32`) and engine braking, computes wheel loads (`update_car_wheel_loads`) and slip angles (`update_car_slip_angles`), dispatches player/replay input (`decode_car_controls`, `car_update_player_controls`) or AI (`car_update_ai`), runs `step_car_dynamics`, and caches step deltas (`car_cache_step_deltas`).
2. Collision pass (`step_collision` -> `update_car_collisions` in `src/GTMAIN/car_collision.c`): skipped during `start_countdown_seconds != 0`; runs swept wall checks, car-to-car impulses, penetration push-out, and proximity/slipstream scans.
3. Surface pass (`build_wheel_surface_queries` -> `probe_wheel_surfaces` -> `update_wheel_contacts` in `src/GTMAIN/wheel_contacts.c`): stages 24 `ContactSample` records at `0x1F800004` (`WHEEL_QUERY_SCRATCHPAD`).
4. Suspension and pose pass (`update_car_body_poses`): runs `update_car_suspensions`, `car_update_local_velocities`, and `car_update_feedback`.
5. Standings and progression pass: runs `race_standings_update`, `update_race_progress`, race clock tick, `update_car_render_pose`, and `ai_update_catchup` or 2P battle catch-up.

| Pass | Scratchpad layout | Footprint / addresses | Source |
| --- | --- | --- | --- |
| Drivetrain and half-step dynamics | `PhysScratch` (`int step_time` + 6 × 84 B `CarScratch` + 6 × 4 B `CarCtrlScratch`) | 532 B at `0x1F800000` | `src/GTMAIN/car_physics.h`, `src/GTMAIN/tire_slip_physics.c` |
| Swept wall probing and step deltas | 4 × `WallProbe` corner rays at `0x1F800004`; `SCRATCH_STEP_DELTA` at `0x1F8000B4` | `0x1F800004` / `0x1F8000B4` | `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_collision.c` |
| Wheel-to-track surface queries | `WHEEL_QUERY_SCRATCHPAD` (24 `ContactSample` records) | `0x1F800004` | `src/GTMAIN/wheel_contacts.c` |
| Suspension and chassis pose | `SpadSusp` (`int dt` + 6 × 56 B `SpadCar`) | 340 B at `0x1F800000` | `src/GTMAIN/car_suspension.c` |
| 3D viewport and quad subdivision | `RenderCtx` + `subdiv_stk[25]` / `subdiv_v[38]` | ~1,024 B at `0x1F800000` | `src/GTMAIN/race_frame_loop.c`, `src/GTMAIN/course_block_draw_clipped.c` |

Inside `step_car_dynamics` (`src/GTMAIN/tire_slip_physics.c`), `PhysScratch` stages drivetrain outputs, heading trig, inverse inertia, saved speed, and rolling resistance (`PHYS_SCRATCH->car[i].drag`). Axle speed advances in two half-steps around a mid-step longitudinal traction refresh: `car_calc_drivetrain` and `car_apply_collision_force` -> `car_calc_longitudinal_forces` -> first half-step `car_integrate_axle_speed` (`dt >> 1`, clamped against `saved_speed` so traction cannot invert slip sign mid-step) -> mid-step `car_calc_longitudinal_forces` -> full-step body update (`car_store_wheel_slip`, `car_update_wheel_grip`, `car_calc_cornering_forces`, `car_calc_lateral_forces`, `car_integrate_longitudinal`) -> second half-step `car_integrate_axle_speed` (`dt - (dt >> 1)`) -> `car_update_gearbox` -> `car_integrate_yaw_and_lateral` (yaw rate clamped to ±4,096) -> `car_integrate_world_velocity` (snapping cars within ±1,137 ≈ ±1 km/h to rest) -> `car_update_tire_wear` (when enabled and `(flags_3a & 0x10) == 0`, outside the pit corridor).

## Aerodynamics, induced drag, and slipstream (`src/GTMAIN/car_physics_reset.c`, `src/GTMAIN/car_aero_pose.c`, `src/GTMAIN/car_proximity.c`)

`car_build_physics_params` (`src/GTMAIN/car_physics_reset.c`) derives drag and front/rear downforce coefficients from frontal area (`width * height`) and air-density constant `g_gtmain_air_density_q12 = 3276` (~0.80), adding 10% of combined wing downforce as induced drag:

```c
area          = FMUL(width, height);
drag_k        = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (cd_raw << 12) / 100));
downforce_k_f = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clf_raw << 12) / 100));
downforce_k_r = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clr_raw << 12) / 100));
drag_k       += (downforce_k_r + downforce_k_f) / 10;
```

Every tick (`update_car_physics`, `calc_drag`, `calc_downforce` in `src/GTMAIN/car_aero_pose.c`), dynamic pressure `q = ((|fwd_speed| >> 5)^2) / 4096` is scaled by `update_slipstream(phys)` and applied equally to both drag and front/rear downforce.

In `car_update_proximity` (`src/GTMAIN/car_proximity.c`), drafting triggers only behind a car exceeding `0x1BC88` (113,800 `Q12` m/s = 100.0 km/h), within 1.0 second of travel behind (`-lead_speed < dx < 0`, capped by the `0x64000` = 100 m broadphase) and inside the leader's body half-width (`|dy| < lead_halfw`). Raw slipstream rises linearly from 0 at 1 second behind to 4,096 (100%) at the bumper (`((dx + spd) << 12) / spd`), summing across multiple lead cars up to 4,096. `update_slipstream` ramps `phys->slipstream` up at `(slipstream_in * (dt / 16)) / 4096` and decays it by `dt / 64` outside the wake, interpolating the aero multiplier from 4,096 (1.00) down to `g_gtmain_slipstream_min_drag_q12 = 0x0400` (1,024 = 0.25), cutting both drag and downforce by 75% at full draft.

## Suspension, dampers, anti-roll bars, and weight transfer (`src/GTMAIN/solve_wheel_suspension.c`, `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_physics_reset.c`)

`car_build_physics_params` computes sprung mass (`mass - 2 * (unsprung_f + unsprung_r)`) and solves static ride sag analytically, using the quadratic formula `(-k1 + sqrt(k1^2 - 4*k2*c)) / (2*k2)` whenever progressive bump-stop stiffness `k_bump` is nonzero.

Each tick, `update_car_suspensions` (`src/GTMAIN/car_suspension.c`) stages working state in `SpadSusp` (340 B at `0x1F800000`) across five steps:

1. Suspension travel and ground mask: computes `susp_len[k]` from `car->pos[2] + w->offset_z - w->ground_height - w->ripple_height` scaled by `inv_scale = (car->f80 << 12) / car->axis_z[2]` plus `ride_offset - ride_h[axle]`, flagging bottomed corners (`susp_len < min_comp`) in `car->ground_mask`.
2. Per-wheel spring and 6-regime damper (`solve_wheel_suspension` in `src/GTMAIN/solve_wheel_suspension.c`): if `comp > max_comp`, the wheel lifts (`grounded = 0`, `air_count++`, `force_total = 0`, `damper_f = 0`, returns `-preload`). Otherwise `comp` clamps at `min_comp`, adding linear spring force `-(clamped * k_spring) / 4096` and quadratic bump-stop force `+ FMUL((clamped * clamped) / 4096, k_bump)` when `clamped < 0`. Damper force evaluates `vel = FMUL(comp - prev_comp, inv_dt)` against a 6-segment asymmetric piecewise-linear bump/rebound curve with independent low-speed slopes (`d_pos_slope1`, `d_neg_slope1`), high-speed slopes (`d_pos_slope2`, `d_neg_slope2`), knee speeds (`d_*_speed1`), and ceilings (`d_*_speed2`, `d_*_force2`).
3. Quadratic anti-roll bars and load transfer: anti-roll bar force is quadratic in left-right travel difference (`diff = w[L].comp - w[R].comp`, `arb = FMUL(sign(diff) * FMUL32(diff, diff), spec->arb_k)`). Longitudinal and lateral accelerations (`f79c - f794` and `-local_accel[1]`) transfer load via CG-height-to-wheelbase/track ratios (`cfg->cg_wheelbase_ratio`, `cfg->cg_track_ratio`), combined with half of `downforce_f` or `downforce_r` at each corner.
4. Pitch, roll, heave, and pit-jack override (`src/GTMAIN/car_suspension.c`, `src/GTMAIN/step_race_physics.c`): during a pit stop (`timer_0c >= 2`), `pit_jack_lift_height` raises the chassis linearly over 0.5 s to 1,228 (0.30 m), holds for 4.0 s while slewing yaw onto `CourseLineTbl->lines[4]` at `(dt * 341) / 65536`, and lowers over the final 0.5 s (`car_apply_body_height_floor`). Outside pits, pitch, roll, and vertical velocity integrate spring then damper impulses, snapping `pitch_vel`, `roll_vel`, or `vel[2]` to 0 whenever damping flips its sign. Pitch and roll clamp to ±512 (±45°), and gravity subtracts `FMUL32_16(dt, 40141)` (9.80 m/s²) from `vel[2]`. Across all three regions in `src/GTMAIN/car_suspension.c`, roll spring torque uses `cfg->roll_lever_inv_inertia_f` and `cfg->roll_lever_inv_inertia_r`, whereas roll damper torque immediately below uses `cfg->pitch_lever_inv_inertia_f` and `cfg->pitch_lever_inv_inertia_r`.
5. Bottom-out correction: if any corner stays below `min_comp`, adjusts chassis `roll`, `pitch`, and `pos[2]` directly via `atan2_long` and clamps downward `vel[2]` to the road plane tangent.

## Tires, camber, surface tables, and tire wear

`update_car_wheel_loads` (`src/GTMAIN/tire_slip_physics.c`) computes effective camber `|static_camber ∓ (car_roll - road_roll)|` through front/rear camber curves (`curve_table_lookup`), scales vertical load by tire-wear grip, passes it through a nonlinear load-sensitivity curve (`curve_eval_i32`), multiplies by the camber factor, and scales by `g_gtmain_surface_grip_scale_q12[surface]`. Slip-angle weighting (`calc_slip_angle`) fades linearly from 0 at `<= 1138` (1.0 km/h) to 4,096 at `>= 11380` (10.0 km/h); below 5,690 (5.0 km/h) with axle slip within ±1,137, `calc_low_speed_lateral_damping` adds viscous lateral damping; `tire_curve_eval_angle` folds slip angles symmetrically around ±90° (±1,024).

`update_wheel_contacts` (`src/GTMAIN/wheel_contacts.c`) filters wheel ground height exponentially (`0.25 * old + 0.75 * (new >> 4)`). `physics_init_tables` (`src/GTMAIN/tire_slip_physics.c`) initializes surfaces 0–7 from `drag_setup` (descriptive labels below reflect observed physics parameters rather than embedded surface-name strings):

| Surface ID | Grip (`g_gtmain_surface_grip_scale_q12`) | Rolling drag mult (`g_gtmain_surface_drag_scale_q12`) | Vertical ripple (`surface_ripple_scale`) | Effects |
| --- | ---: | ---: | ---: | --- |
| 0 (paved / primary) | 100% | 0.1× | 0% | Only surface that accumulates tire wear |
| 1 (curb / rumble) | 90% | 0.2× | 0% | Triggers front-wheel vibration in `car_update_feedback` |
| 2, 5, 6 (high-drag off-track) | 80% | 12.8× | 50% (2), 100% (5), 0% (6) | Surfaces 2–5 zero `skid_volume` and add dust to `car->travel` |
| 3, 4 (extreme-drag off-track) | 80% | 25.5× | 50% (3), 100% (4) | 255× surface-0 drag, procedural `sin(x)+cos(z)` ripple, and dust |
| 7 (full-grip high-drag apron) | 100% | 1.0× | 0% | Full grip, 10× surface-0 rolling drag |

Rolling resistance also scales surface-weighted load by an 8-point speed curve `g_gtmain_aero_drag_curve` (0, 4, 20, 58, 116, 200, 308, 400 km/h -> 0.000, 0.000, 0.010, 0.015, 0.032, 0.072, 0.144, 0.255).

In `car_update_tire_wear` (`src/GTMAIN/tire_slip_physics.c`) and `set_tire_temperature_level` (`src/GTMAIN/car_aero_pose.c`), tires wear only on surface 0 proportionally to `((load + static_load) / 3) * (lon_slip * k_lon + lat_slip * k_lat) * dt`, with longitudinal weight `k_lon` (35%) equal to 4.375× lateral weight `k_lat` (8%) (`src/GTMAIN/car_physics_reset.c`) and stickier compounds (`grip >= 175`) wearing at twice the street-tire slope. Each tire starts cold at negative temperature (`-50,000` in level 1; `-30,000` in level 2) with a `-10%` grip penalty, reaches 100% peak grip at 0, degrades gently to 85% at the knee (300,000 / 150,000), and drops to 75% at saturation (350,000 / 180,000). Once any hot tire drops below 87% grip (`g_gtmain_tire_pit_grip_thresh_q12`), `flags_3a |= 4` (plus `|= 8` for AI) signals a pit stop.

## Wall collisions and car-to-car collision (`src/GTMAIN/car_collision.c`, `src/GTMAIN/car_update_time_step.c`)

`car_advance_check_wall` and `car_slide_along_wall` advance `(x, y, z, yaw)`, flip the double-buffered 4-corner array (`car_update_corners`), and cast four corner rays via `car_probe_wall_hits` (`WallProbe` at `0x1F800004`, `SCRATCH_STEP_DELTA` at `0x1F8000B4`). On impact at fraction `t`, the solver rolls back `(4096 - t)` of the step, nudges outward by `(-hit_nx >> 4, +hit_nz >> 4)`, applies steering kickback (`car_wall_hit_response`, clamped to ±64), projects velocity onto the wall tangent, and runs one secondary wall check on the remainder. Japan skips wall checks when `car_at_line_endpoint` is nonzero; North America and Europe check `start_countdown_seconds` instead.

Between cars, `car_collision_resolve` exchanges mass-weighted normal momentum `(mA*vA - mB*vB) / (mA + mB)` plus a constant minimum rebound velocity of 5,690 (5.0 km/h) along the contact normal (against immobile `state == 4` cars, the moving car absorbs 2× weight, `w = 8192`). `car_collision_separate` tests rival corners against an inner box (15/16 length, 15/32 half-width), clamps normalized penetration `max_pen` to `[2048, 4096]`, scales by stiffness 313,601, and applies equal-and-opposite `push[0..1]` forces (doubled against `state == 4`).

Engine torque curves, dual-turbo spooling, drivetrain torque splits, ABS/TCS, and gearbox rules live in [drivetrain-and-wheels.md](drivetrain-and-wheels.md).
