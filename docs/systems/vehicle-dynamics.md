# Vehicle Dynamics, Suspension, Tires, and Collision

**Question answered:** How does `GTMAIN` step up to six cars from prior wheel contacts through drivetrain, axle spin, aerodynamics, swept collisions, surface queries, and suspension into the next race tick?  
**Inputs:** The `CarSlot` array (`6` × `3,380` B, each embedding `CarPhys` in `src/GTMAIN/car_physics.h`), per-car `CarCfg`, track sector geometry, and player/AI controls.  
**Observable result:** Updated world position, orientation, wheel spin, tire wear, chassis pitch/roll/heave, and contact state for the next race tick.

Gran Turismo's physics engine uses no floating-point arithmetic. Every vehicle in a race is stepped in 32-bit and 64-bit fixed-point integer math (`include/gt_phys_math.h`) across multiple passes over the **array of `CarSlot` records**, multiplexing the PlayStation's 1 KiB Scratchpad RAM (`0x1F800000`) as per-pass scratch data.

## Worked Trace: One Corner from Wheel Contact to Next Tick

Following a single corner of one car through one tick of `step_race_physics` (`src/GTMAIN/step_race_physics.c`):

1. **Prior wheel contacts feed loads and slip:** The previous tick's `WheelPhys` ground height, surface ID, and wear drive `update_car_wheel_loads` and `update_car_slip_angles` (`src/GTMAIN/tire_slip_physics.c`), while `car_update_time_step` scales this car's `dt` by `scale / 4096` and scales `inv_dt` inversely.
2. **Drivetrain and first axle half-step (`step_car_dynamics`, `src/GTMAIN/tire_slip_physics.c`):** `car_calc_drivetrain` writes front/rear drive and brake torques into `PhysScratch` at `0x1F800000`, `car_calc_longitudinal_forces` computes initial tire force, and `car_integrate_axle_speed` advances axle angular velocity by **`dt >> 1`** (clamped against `saved_speed`).
3. **Mid-step force update and full longitudinal step:** `car_calc_longitudinal_forces` recomputes traction at the mid-step axle speed; then `car_store_wheel_slip`, `car_update_wheel_grip`, `car_calc_cornering_forces`, `car_calc_lateral_forces`, and `car_integrate_longitudinal` advance the chassis over the full `dt`.
4. **Remaining axle half-step (`dt - (dt >> 1)`):** `car_integrate_axle_speed` finishes the axle update (for an odd `dt` such as PAL 25 Hz `2621`, the split is `1310 + 1311`, giving the extra unit to the second half), followed by gearbox, yaw/lateral, world velocity, and tire-wear updates.
5. **Collision and swept wall probes (`update_car_collisions`, `src/GTMAIN/car_collision.c`):** Sweeps all four body corners via `WallProbe` records at `0x1F800004` and resolves car-to-car impulses and penetration push-out.
6. **Surface contact update (`build_wheel_surface_queries` -> `probe_wheel_surfaces` -> `update_wheel_contacts`):** Queries track height, surface ID, and flags at the new corner positions (an invalid `height == 0x7fffffff` sample clears `ripple_height`, not all wheel state; `src/GTMAIN/wheel_contacts.c`).
7. **Suspension and chassis pose (`update_car_suspensions`, `src/GTMAIN/car_suspension.c`):** Evaluates spring/bump-stop/6-regime damper forces, anti-roll bars, weight transfer, and chassis pitch/roll/heave — producing the updated suspension compression and loads that feed step 1 on the next tick.

## Fixed-Point Units and Math (`include/gt_phys_math.h`)

The simulation shares one SI fixed-point unit system:

| Quantity | Scale | Verified Examples in Source |
| --- | --- | --- |
| Length / world position | `Q12` meters (`4096 = 1.0 m`) | Pit jack height `1228` (`0.30 m`, `src/GTMAIN/step_race_physics.c`); wall-clearance offsets |
| Course longitudinal distance | `Q16` meters (`65536 = 1.0 m`) | `pos << 4`; checkpoints `50, 100, 200, 400, 1000` shifted `<< 16` (`src/GTMAIN/race_progress.c`) |
| Velocity | `Q12` m/s (`4096 = 1.0 m/s`) | `1138 = 1 km/h`, `2276 = 2 km/h`, `5690 = 5 km/h`, `11380 = 10 km/h`, `45520 = 40 km/h`, `113800` (`0x1BC88`) `= 100 km/h` |
| Time step (`dt`) | `Q16` seconds (`65536 = 1.0 s`) | `car_update_time_step` (`car_update_time_step.c`); `inv_dt` in `Q12` Hz |
| Angles | `4096 = 360°` (`yaw & 0xFFF`) | `512 = 45°`, `1024 = 90°`, `2048 = 180°`; `gt_sin_tbl` / `gt_cos_tbl` in `Q12` |
| Gravity | `Q12` m/s² | `40141` (`40141 / 4096 = 9.80005 m/s²`, `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_physics_reset.c`) |

`include/gt_phys_math.h` defines truncating signed fixed-point multiplies that add `+4095` (or `+65535`) to negative products before arithmetic right shift, matching GCC 2.7.2's signed division-by-power-of-two expansion:
- **`FMUL` / `FMUL_16`** widen to a **64-bit** (`long long`) intermediate before biasing and shifting, whereas **`FMUL32` / `FMUL32_16`** use a **32-bit** (`int`) intermediate.
- Signed truncation toward zero matters numerically: a negative `Q12` product of `-1` biases to `+4094` and shifts to **`0`** (not `-1` as raw arithmetic right shift would yield).

## Multi-Pass Physics Pipeline (`src/GTMAIN/step_race_physics.c`, `src/GTMAIN/car_aero_pose.c`, `src/GTMAIN/tire_slip_physics.c`)

Each race tick, `step_race_physics` (`src/GTMAIN/step_race_physics.c`) iterates over the array of `CarSlot` records across five ordered passes:

1. **`update_car_physics` (`src/GTMAIN/car_aero_pose.c`):**
   - Updates per-car timers and timestep (`car_update_time_step`, `car_update_time_step.c`): `car->dt` scales with `scale / 4096` and **`inv_dt` scales inversely** (used for rubber-banding and Western start-kind 1 scaling).
   - Evaluates aerodynamic drag, downforce, and slipstream reduction.
   - Evaluates peak engine torque (`curve_eval_i32`) and RPM-proportional engine braking torque.
   - Computes dynamic wheel loads (`update_car_wheel_loads`) and tire slip angles (`update_car_slip_angles`).
   - Dispatches player pad / replay input (`decode_car_controls`, `car_update_player_controls`) or AI (`car_update_ai`).
   - Runs `step_car_dynamics` (`src/GTMAIN/tire_slip_physics.c`) and caches position/yaw step deltas (`car_cache_step_deltas`, `src/GTMAIN/car_update_time_step.c`).
2. **Collision pass (`step_collision` → `update_car_collisions`, `src/GTMAIN/car_collision.c`):** Skipped during the start countdown (`start_countdown_seconds != 0`); runs swept wall checks, car-to-car impulse resolution, penetration push-out, and pairwise proximity/slipstream detection.
3. **Surface & wheel-contact pass:** `build_wheel_surface_queries` → `probe_wheel_surfaces` → `update_wheel_contacts` (`src/GTMAIN/wheel_contacts.c`), staging 24 `ContactSample` records in Scratchpad RAM at `0x1F800004` (`WHEEL_QUERY_SCRATCHPAD`).
4. **Suspension & chassis pose pass:** `update_car_body_poses` invokes `update_car_suspensions` (`src/GTMAIN/car_suspension.c`), `car_update_local_velocities`, and `car_update_feedback` (`src/GTMAIN/car_collision.c`).
5. **Standings, lap progression, race clock, render pose, and catch-up pass:** `race_standings_update` → `update_race_progress` → race clock tick → `update_car_render_pose` → `ai_update_catchup` / 2P battle catch-up.

### 1 KiB Scratchpad RAM (`0x1F800000`) Pass Multiplexing

| Pass | Scratchpad Layout | Footprint / Addresses | Source |
| --- | --- | --- | --- |
| Drivetrain & half-step dynamics | `PhysScratch` (`int step_time` + `6` × `84` B `PhysScratchCar`) | `508` B at `0x1F800000` | `src/GTMAIN/tire_slip_physics.c` |
| Swept wall probing & step deltas | `4` × `WallProbe` corner rays at **`0x1F800004`**; `SCRATCH_STEP_DELTA` at **`0x1F8000B4`** | `0x1F800004` / `0x1F8000B4` | `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_collision.c` |
| Wheel-to-track surface queries | `WHEEL_QUERY_SCRATCHPAD` (`24` `ContactSample` records) | `0x1F800004` | `src/GTMAIN/wheel_contacts.c` |
| Suspension & chassis pose | `SpadSusp` (`int dt` + `6` × `56` B `SpadCar`) | **`340` B** at `0x1F800000` | `src/GTMAIN/car_suspension.c` |
| 3D viewport & quad subdivision | `RenderCtx` + `subdiv_stk[25]` / `subdiv_v[38]` | `~1,024` B at `0x1F800000` | `src/GTMAIN/race_frame_loop.c`, `src/GTMAIN/course_block_draw_clipped.c` |

### Two Axle Half-Steps with a Mid-Step Force Update (`step_car_dynamics`, `src/GTMAIN/tire_slip_physics.c`)

Inside `step_car_dynamics`, `PhysScratch` (`4 + 6 × 84 = 508` B at `0x1F800000`) stages per-car drivetrain outputs, heading trig, inverse inertia, saved speed, and rolling resistance. Axle angular velocity is advanced in two half-steps around a mid-step longitudinal force refresh (a stability split for wheel spin, not a claim that the full six-body solver is symplectic):

1. `car_calc_drivetrain` and `car_apply_collision_force`, plus rolling resistance (`SPAD->cars[i].drag`).
2. `car_calc_longitudinal_forces` at the start of the step.
3. **First axle half-step (`dt >> 1`):** `car_integrate_axle_speed` for front and rear axles, clamped against `saved_speed` so tire traction cannot reverse slip sign mid-step.
4. **Mid-step force update:** `car_calc_longitudinal_forces` re-evaluated at the updated axle speed.
5. **Full-step body update:** `car_store_wheel_slip` → `car_update_wheel_grip` → `car_calc_cornering_forces` → `car_calc_lateral_forces` → `car_integrate_longitudinal`.
6. **Second axle half-step (`dt - (dt >> 1)`):** `car_integrate_axle_speed` with overshoot clamping (odd `dt` gives the extra unit here, e.g. `2621 = 1310 + 1311`).
7. `car_update_gearbox` → `car_integrate_yaw_and_lateral` (yaw rate clamped to `±4096`) → `car_integrate_world_velocity` (snapping nearly-stopped cars within `±1137` ≈ `±1 km/h` to rest) → `car_update_tire_wear` (when enabled and `(flags_3a & 0x10) == 0`, i.e. outside the pit-lane no-wear flag; `src/GTMAIN/tire_slip_physics.c`).

## Aerodynamics, Induced Drag, and Slipstream (`src/GTMAIN/car_physics_reset.c`, `src/GTMAIN/car_aero_pose.c`, `src/GTMAIN/car_proximity.c`)

In `car_build_physics_params` (`src/GTMAIN/car_physics_reset.c`), frontal area (`width * height`) and air-density factor (`g_gtmain_air_density_q12 = 3276` ≈ `0.80`) derive three per-car coefficients, with **10% induced drag from wing downforce**:

```c
area          = FMUL(width, height);
drag_k        = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (cd_raw << 12) / 100));
downforce_k_f = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clf_raw << 12) / 100));
downforce_k_r = FMUL_I(area, FMUL_I(g_gtmain_air_density_q12 / 2, (clr_raw << 12) / 100));
drag_k       += (downforce_k_r + downforce_k_f) / 10;
```

Every tick (`update_car_physics`, `calc_drag`, and `calc_downforce` in `src/GTMAIN/car_aero_pose.c`), dynamic pressure `q = ((|fwd_speed| >> 5)^2) / 4096` is scaled by `update_slipstream(phys)` and applied identically to **both drag and front/rear downforce**:

- **Slipstream wake geometry (`car_update_proximity`, `car_proximity.c`):** Activates only when the lead car exceeds `0x1BC88` (`113,800` Q12 m/s = **`100.0 km/h`**). The trailing car must lie behind the leader within `1.0` second of travel (`-lead_speed < dx < 0`, capped by the `0x64000` = `100 m` broadphase) and inside the leader's body half-width (`|dy| < lead_halfw`). Raw slipstream input rises linearly from `0` at 1 second behind to `4096` (`100%`) at the rear bumper (`((dx + spd) << 12) / spd`), accumulating across multiple lead cars up to `4096`.
- **Smooth ramp and 75% aero cut (`update_slipstream`, `src/GTMAIN/car_aero_pose.c`):** `phys->slipstream` ramps up at `(slipstream_in * (dt / 16)) / 4096` and decays at `dt / 64` when out of the wake. The aerodynamic multiplier interpolates from `4096` (`1.00`) down to `g_gtmain_slipstream_min_drag_q12 = 0x0400` (`1024` = **`0.25`**) — full slipstream cuts both drag and downforce by 75%.

## Suspension, Dampers, Anti-Roll Bars, and Weight Transfer (`src/GTMAIN/solve_wheel_suspension.c`, `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_physics_reset.c`)

`car_build_physics_params` (`src/GTMAIN/car_physics_reset.c`) computes sprung mass (`mass - 2 * (unsprung_f + unsprung_r)`) and solves static ride sag analytically — using the quadratic formula `(-k1 + sqrt(k1^2 - 4*k2*c)) / (2*k2)` whenever progressive bump-stop stiffness `k_bump` is nonzero.

Each tick, `update_car_suspensions` (`src/GTMAIN/car_suspension.c`) stages per-car working data in **`SpadSusp` (`4 + 6 × 56 = 340` B at `0x1F800000`)** across five passes:

1. **Suspension travel & ground mask:** Computes each wheel's compression `susp_len[k]` from `car->pos[2] + w->offset_z - w->ground_height - w->ripple_height` scaled by `inv_scale = (car->f80 << 12) / car->axis_z[2]` plus `ride_offset - ride_h[axle]`, flagging bottomed-out corners (`susp_len < min_comp`) in `car->ground_mask`.
2. **Per-wheel spring and 6-regime damper (`solve_wheel_suspension`, `src/GTMAIN/solve_wheel_suspension.c`):**
   - If `comp > max_comp`, the wheel leaves the ground (`grounded = 0`, `air_count++`, `force_total = 0`, `damper_f = 0`, returns `-preload`).
   - Otherwise `comp` clamps at `min_comp`, producing linear spring force `-(clamped * k_spring) / 4096` plus a **quadratic bump-stop term** `+ FMUL((clamped * clamped) / 4096, k_bump)` when compressed past zero (`clamped < 0`).
   - Damper force evaluates compression velocity `vel = FMUL(comp - prev_comp, inv_dt)` against a **6-segment asymmetric piecewise-linear bump/rebound curve** with independent low-speed slopes (`d_pos_slope1`, `d_neg_slope1`), high-speed slopes (`d_pos_slope2`, `d_neg_slope2`), knee speeds (`d_*_speed1`), and saturation ceilings (`d_*_speed2`, `d_*_force2`).
3. **Quadratic anti-roll bars and load transfer (`src/GTMAIN/car_suspension.c`):**
   - Anti-roll bar force is **quadratic in left-right travel difference**: `diff = w[L].comp - w[R].comp`, `arb = FMUL(sign(diff) * FMUL32(diff, diff), spec->arb_k)`.
   - Longitudinal and lateral chassis acceleration (`f79c - f794` and `-local_accel[1]`) transfer load through CG-height-to-wheelbase/track ratios (`cfg->cg_wheelbase_ratio`, `cfg->cg_track_ratio`), combined with half of `downforce_f` / `downforce_r` at each corner.
4. **Pitch, roll, heave, and pit-jack override (`src/GTMAIN/car_suspension.c`, `src/GTMAIN/step_race_physics.c`):**
   - During a pit stop (`timer_0c >= 2`), `pit_jack_lift_height` lifts the chassis linearly over `0.5 s` to `1228` (`0.30 m`), holds it raised for `4.0 s` while slewing yaw onto the pit-box heading (`CourseLineTbl->lines[4]`) at `(dt * 341) / 65536`, and drops it back to `0` over the final `0.5 s`, resetting pitch/roll/vertical velocity via `car_apply_body_height_floor`.
   - Normally, pitch, roll, and vertical velocity integrate spring impulses followed by damper impulses; any damper impulse that flips the sign of `pitch_vel`, `roll_vel`, or `vel[2]` snaps that velocity to `0`. Pitch and roll clamp to `±512` (`±45°`). Gravity subtracts `FMUL32_16(dt, 40141)` (`9.80 m/s²`) from `vel[2]`.
   - **Observed roll-damper lever asymmetry:** In `src/GTMAIN/car_suspension.c` (all three regions), roll spring torque uses the front/rear roll lever-over-inertia constants `cfg->roll_lever_inv_inertia_f` and `cfg->roll_lever_inv_inertia_r` (`half_track / I_roll`), whereas roll damper torque immediately below uses `cfg->pitch_lever_inv_inertia_f` and `cfg->pitch_lever_inv_inertia_r` (`wheelbase_arm / I_pitch`) — an observed asymmetry consistent with a copy-paste hypothesis.
5. **Bottom-out geometry correction (`src/GTMAIN/car_suspension.c`):** If any corner remains below `min_comp`, adjusts chassis `roll`, `pitch`, and `pos[2]` directly via `atan2_long` and clamps downward velocity `vel[2]` to the road plane tangent.

## Tires, Camber, Surface Tables, and Tire Wear

- **Dynamic camber & load sensitivity (`update_car_wheel_loads`, `src/GTMAIN/tire_slip_physics.c`):** Effective camber at each wheel equals `|static_camber ∓ (car_roll - road_roll)|`, looked up through front/rear camber curves (`curve_table_lookup`). Each wheel's vertical load is scaled by its tire-wear grip factor (when wear is active), passed through a nonlinear **load-sensitivity curve** (`curve_eval_i32`), multiplied by its camber factor, and finally scaled by `g_gtmain_surface_grip_scale_q12[surface]`.
- **Slip-angle deadband and lateral damping (`calc_slip_angle`, `car_calc_cornering_forces`, `calc_low_speed_lateral_damping`, `car_calc_lateral_forces` in `src/GTMAIN/tire_slip_physics.c`):**
  - Slip-angle weighting fades linearly from `0` at `<= 1138` (`1.0 km/h`) to `4096` (`1.0`) at `>= 11380` (`10.0 km/h`).
  - Below `5690` (`5.0 km/h`) with axle slip within `±1137`, `calc_low_speed_lateral_damping` adds viscous lateral damping.
  - `tire_curve_eval_angle` folds slip angles symmetrically around `±90°` (`±1024`).
- **8-Surface Physics Tables (`physics_init_tables`, `src/GTMAIN/tire_slip_physics.c`; `update_wheel_contacts`, `src/GTMAIN/wheel_contacts.c`):**
  Ground height per wheel is exponentially filtered (`0.25 * old + 0.75 * (new >> 4)`), and an invalid `height == 0x7fffffff` query clears `ripple_height` without resetting other wheel state (`src/GTMAIN/wheel_contacts.c`). Surfaces `0..7` carry table-driven parameters initialized from `drag_setup` (surface names below reflect observed physics effects rather than embedded material strings):

  | Surface ID | Grip (`g_gtmain_surface_grip_scale_q12`) | Rolling Drag Mult (`g_gtmain_surface_drag_scale_q12`) | Vertical Ripple (`surface_ripple_scale`) | Observed Effects |
  | --- | ---: | ---: | ---: | --- |
  | `0` (Paved / primary) | `100%` | `0.1×` | `0%` | Only surface that accumulates tire wear |
  | `1` (Curb / rumble) | `90%` | `0.2×` | `0%` | Triggers front-wheel vibration in `car_update_feedback` |
  | `2`, `5`, `6` (High-drag off-track) | `80%` | `12.8×` | `50%` (`2`), `100%` (`5`), `0%` (`6`) | Surfaces `2..5` zero `skid_volume` and accumulate dust into `car->travel` |
  | `3`, `4` (Extreme-drag off-track) | `80%` | `25.5×` | `50%` (`3`), `100%` (`4`) | `255×` surface-0 drag + procedural `sin(x)+cos(z)` suspension ripple + dust |
  | `7` (Full-grip high-drag apron) | `100%` | `1.0×` | `0%` | Full grip, `10×` surface-0 rolling drag |

  Rolling resistance also multiplies total surface-weighted load by an 8-point speed curve `g_gtmain_aero_drag_curve` (`0, 4, 20, 58, 116, 200, 308, 400 km/h` → coefficients `0.000, 0.000, 0.010, 0.015, 0.032, 0.072, 0.144, 0.255`).
- **Cold-to-Overheated Tire Wear Model (`car_update_tire_wear`, `src/GTMAIN/tire_slip_physics.c`; `set_tire_temperature_level`, `src/GTMAIN/car_aero_pose.c`):**
  - Tires accumulate wear/heat only on surface `0`, proportional to `((load + static_load) / 3) * (lon_slip * k_lon + lat_slip * k_lat) * dt`. In `src/GTMAIN/car_physics_reset.c`, the longitudinal weighting coefficient `k_lon` (`35%`) is `4.375×` the lateral coefficient `k_lat` (`8%`) (a ratio of weighting coefficients, not a measured heating-rate ratio on arbitrary laps), and stickier compounds (`grip >= 175`) wear at twice the slope of street tires.
  - Each tire starts **cold** at negative temperature (`-50,000` in level 1; `-30,000` in level 2) with a `-10%` cold-grip penalty, warms to `100%` peak grip at `0`, wears gently to `85%` grip at the knee (`300,000` / `150,000`), and drops steeply to `75%` grip at saturation (`350,000` / `180,000`). Once any hot tire drops below `87%` grip (`g_gtmain_tire_pit_grip_thresh_q12`), `flags_3a |= 4` (plus `|= 8` for AI) signals a pit stop.

## Wall Collisions and Car-to-Car Collision (`src/GTMAIN/car_collision.c`, `src/GTMAIN/car_update_time_step.c`)

1. **Swept wall probing and tangent slide (`car_advance_check_wall`, `car_slide_along_wall`, `src/GTMAIN/car_collision.c`):** Advances `(x, y, z, yaw)`, flips the double-buffered 4-corner array (`car_update_corners`), and casts 4 corner rays via `car_probe_wall_hits` (`WallProbe` at `0x1F800004`, `SCRATCH_STEP_DELTA` at `0x1F8000B4`). On impact at fraction `t`, rolls back `(4096 - t)` of the step, nudges outward by `(-hit_nx >> 4, +hit_nz >> 4)`, computes steering kickback (`car_wall_hit_response`, clamped to `±64`), projects velocity onto the wall tangent, and performs one secondary wall check on the remaining fraction. *Regional difference:* Japan skips wall checks when `car_at_line_endpoint` is nonzero; North America and Europe check `start_countdown_seconds` instead.
2. **Car-to-car impulse & separation (`car_collision_resolve`, `car_collision_separate`):**
   - `car_collision_resolve` exchanges mass-weighted normal momentum `(mA*vA - mB*vB) / (mA + mB)` **plus a constant minimum rebound velocity of `5690` (`5.0 km/h`)** along the contact normal. Against immobile `state == 4` cars, the moving car absorbs `2×` weight (`w = 8192`).
   - `car_collision_separate` re-checks rival corners against an inner box (`15/16` length, `15/32` half-width), clamps normalized penetration `max_pen` to `[2048, 4096]`, scales by stiffness `313,601`, and applies equal-and-opposite `push[0..1]` forces (doubled against `state == 4`).

*Boundary:* Engine torque curves, sequential twin-turbo spooling, drivetrain torque splits, ABS/TCS, and gearbox shifting live in [drivetrain-and-wheels.md](drivetrain-and-wheels.md).
