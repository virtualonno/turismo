# Drivetrain, Engine, Turbo, Gears, and Wheels

**Question answered:** How does `GTMAIN` turn encoded sidewall dimensions, engine torque tables, dual-turbo spool state, driver pedals, and gearbox/differential rules into front and rear axle torques and telemetry?  
**Inputs:** Tuned runtime `CarSpec` / `CarCfg`, per-tick `accel` / brake / handbrake controls, current wheel slip, and `SCRATCH_STEP_TIME`.  
**Observable result:** Front/rear drive and brake torques staged in `PhysScratch` (`0x1F800000`), updated engine RPM and gear selection, HUD speedometer, vibration outputs, and `car->travel` dirt accumulation.

## Engine Torque Curves, Dual-Turbo Lag, and Dyno Math (`src/GTMAIN/engine_torque_curve.c`, `src/GTMAIN/engine_calc_turbo_boost.c`, `src/GTMAIN/car_engine_torque.c`)

Keep units distinct across engine variables: curve X coordinates (`eng->xs[i]`) and `car->engine_speed` are **revolutions per second in `Q12`** (`((rpm * 100) << 12) / 60`), whereas `car->rpm`, `car->spool[0..1]`, and `cfg->max_rpm` are **integer RPM**.

- **Torque curve & engine braking (`engine_build_torque_curve`, `src/GTMAIN/engine_torque_curve.c`):** Converts up to 16 `(curve_rpm, curve_torque)` points from `CarSpec` into `EnginePhys` (`xs[i]` in `Q12` rev/s) and derives linear RPM-proportional pumping/friction drag **`eng->engine_brake_slope`** (`car->f694 = FMUL(engine_brake_slope, engine_speed)`).
- **Two optional parabolic boost contributions (`engine_init_turbo_curve` in `src/GTMAIN/engine_torque_curve.c`, `src/GTMAIN/engine_calc_turbo_boost.c`):** Up to two independent boost stages contribute whenever `height[i] != 0` and input spool lies below `2 * center[i]` (`center[i] = rpm_peak * 100`), evaluated as downward-opening parabolas with explicit shift grouping:
  ```c
  boost = 4096 + sum_i( height[i] - ((((spool[i] - center[i])^2 / 4096) * scale[i]) >> 12) );
  ```
- **Per-tick spool lag, blow-off trigger, and rev limiter (`car_engine_torque`, `src/GTMAIN/car_engine_torque.c`):**
  - Each active shaft (`cfg->turbine[i] != 0`, `car->spool[0]` and `car->spool[1]`) integrates independent first-order lag toward `target = FMUL32(car->boost_ratio, car->rpm)` using **`cfg->spool_rate[i]`** over `SCRATCH_STEP_TIME`, clamped so spool never overshoots `car->rpm`. (This models two parabolic lagged shafts; it does not identify a specific commercial turbo system.)
  - Effective boost-weighted throttle is `boost = FMUL32(car->accel, engine_calc_boost_clamped(cfg->torque_curve, car->spool[0], car->spool[1]))`, normalized against full-spool boost at `car->rpm`.
  - **Blow-off trigger (`car->f32`):** Dropping throttle below `50%` (`< 2048`) latches `car->f32 = max(boost, 1)` for one tick to trigger the blow-off sound, then holds `-1` until throttle rises back above `75%` (`> 3072`).
  - **Rev limiter (`car->rev_cut`):** Cuts fuel at `car->rpm >= cfg->max_rpm` with **`500 RPM` hysteresis** (re-enabling when `car->rpm < cfg->max_rpm - 500`). While cut, returns pure engine braking `-car->f694`; otherwise returns `FMUL(throttle, car->f690 + car->f694) - car->f694`.
- **Regional dealership/garage dyno unit conversion (`engine_sample_dyno`, `src/GTMAIN/engine_torque_curve.c`):** Sweeps `100 RPM` steps up to `max_rpm`:
  - **Japan:** metric `PS` (`(torque_kgfm * rpm) / 2864`) and `kgf·m` (`r * 10 / 39`).
  - **Europe (`VERSION_EU`):** converts `PS` → mechanical `BHP` via `* 1000 / 1014`, keeping metric torque.
  - **North America (`VERSION_US`):** converts `PS` → `BHP` (`* 1000 / 1014`) **and** `kgf·m` → `lb·ft` (`* 72329 / 10000`).

## Tire Radius, Gear Ratios, and Inertia (`src/GTMAIN/car_build_transmission.c`)

Before a race starts, `car_build_transmission` (`src/GTMAIN/car_build_transmission.c`) builds each car's runtime transmission tables:

- **Five internal drivetrain modes:** Maps `car->drivetrain` and `car->awd_type` to `0` (RWD), `1` (FWD), `2` (front-biased 4WD with viscous center coupling), `3` (fixed-split rear-biased 4WD), and `4` (active rear-biased AWD), converting `front_torque_split` into `Q12` (`(split << 12) / 100`).
- **Total gear ratios (`Q12`):** `((long long)gear_ratios[i] * ((long long)final_drive << 12)) / 1000000`, plus `speed_factor[i] = (total_ratio[i] << 12) / ((tire_radius * 25736) / 4096)` (where `25736 / 4096 = 2π = 6.2832`).
- **Physical tire radius from encoded sidewall fields:**
  ```c
  tire_width_m = ((tire_width * 10 + 5) * 4096) / 1000;
  rim_radius   = (rim_inch * 127 * 8192) / 20000;          /* inches * 25.4 mm / 2 in Q12 */
  tire_radius  = rim_radius + (tire_width_m * (tire_aspect * 5)) / 100;
  inv_radius   = 0x1000000 / tire_radius;
  ```
  *Worked example:* Encoded fields `tire_width = 20` (`20 × 10 + 5 = 205 mm`), `tire_aspect = 11` (`11 × 5 = 55%`), and `rim_inch = 16` (`16 in` diameter → `203.2 mm` rim radius) yield a sidewall height of `205 × 0.55 = 112.75 mm` and a nominal outer tire radius of `203.2 + 112.75 = 315.95 mm` (`~316 mm` before `Q12` integer truncation).
- **Drivetrain rotational inertia & AT shift points:** Clamps raw wheel inertia (`raw - 12`, minimum `1`), computes per-gear reflected inverse inertia `inv_inertia[i]`, and derives `gear_shift_up` / `gear_shift_down` RPM thresholds against `eng->min_rpm` and `eng->max_rpm`.

## Per-Tick Torque Split, Clutch, and Braking (`src/GTMAIN/tire_slip_physics.c`)

Each race tick, `car_calc_drivetrain(car, idx)` (`src/GTMAIN/tire_slip_physics.c`) writes front/rear drive and brake torques into `PhysScratch` (`0x1F800000`) and updates per-axle drive masks (`flag_f`, `flag_r`: bit `3` = primary driven axle with reflected engine inertia, bit `2` = secondary driven axle, bit `1` = braking active, bit `0` = axle airborne):

1. **Four-state clutch (`car->clutch`):**
   - `0` = disengaged/neutral; `1` = locked; `2` = standing-start slipping launch clutch (`clutch_t2`); `3` = rev-matching shift clutch (`clutch_t3`), overriding throttle to `0` (`rpm_copy > gear_rpm`) or `4096` (`rpm_copy <= gear_rpm`) to synchronize engine and gearbox speed.
   - **Regional change (`#if defined(VERSION_US) || defined(VERSION_EU)`):** In Japan, engaging from neutral (`clutch == 0`) always selects `clutch = 2`. In North America and Europe, speeds outside `[-11380, +11380]` (`±10 km/h`) select `clutch = 3` (rev-matched engagement) instead.
2. **Braking & handbrake torque:** Scales `f016 * spec->brake_f`, `f018 * spec->brake_r`, and `handbrake * spec->handbrake_r` (rear axle only) by `>> 12`.
3. **AWD torque distribution:**
   - **Viscous coupling (`drive_type == 2`):** `vcd_torque = FMUL12(FMUL12(k, speed_f) - speed_r, vcd_ratio)` transfers torque from front to rear based on axle speed difference.
   - **Fixed-split 4WD (`drive_type == 3`):** `front = FMUL12(torque, vcd_ratio)`, `rear = torque - front`.
   - **Active rear-biased AWD (`drive_type == 4`):** Runs 100% RWD until rear wheels spin faster than front (`speed_r - speed_f > 0`). Transfer then ramps linearly with rear speed (saturating at `45520` = `40 km/h`) up to a **50% (`2048`) front cap** and sets `flag_f = 4`. *(Code note: `src/GTMAIN/tire_slip_physics.c` computes `lat = |car->local_accel[1]|` and branches on `if (lat > 0)`, with both arms executing the identical torque-split formula.)*
4. **Longitudinal slip & two-half-step axle integration (`calc_wheel_slip_ratio`, `car_calc_longitudinal_forces`, `car_integrate_axle_speed` in `src/GTMAIN/tire_slip_physics.c`):** Computes per-axle `Q12` longitudinal slip and separate `sign`/`dir` flags: when `wheel_speed` lies in `[-568, 568]` (`≈ ±0.5 km/h`), avoids small-divisor division by setting `dir = -1` and `slip = 4096` whenever `wheel_speed != car_speed` (with `sign = ±1`, or `0` only when equal); outside that band, divides `(car_speed - wheel_speed) << 12` by `wheel_speed` (driving, `dir = 1`) or `car_speed` (braking, `dir = -1`, zeroing `slip` if `car_speed` itself is in `[-568, 568]`), clamps `slip` to `[-4096, 4096]`, and tapers it linearly by `|v| / 22760` below `22760` (`20 km/h`, where `v` is `wheel_speed` for `dir > 0` or `car_speed` for `dir < 0`). `car_calc_longitudinal_forces` then looks up front/rear longitudinal friction curves, and `car_integrate_axle_speed` integrates axle speeds across two half-steps (`dt >> 1` and `dt - (dt >> 1)`), clamping braking deceleration cleanly at `0` without reversing direction.

## Hidden Built-In ABS and TCS (`src/GTMAIN/course_line_follow.c`, `src/GTMAIN/car_update_time_step.c`)

Although Gran Turismo 1 exposes no ABS/TCS menu toggles, `car_update_player_controls` and `ai_drive_race` run proportional anti-lock and traction controllers under the hood (enabled by default in `race_setup_defaults`, `gtmain_race_setup.c`):

- **Proportional ABS (`car_apply_abs`, `src/GTMAIN/course_line_follow.c`):** Modulates `brake_f` and `brake_r` independently from the worst grounded-wheel slip on each axle against `spec->f256`/`f296` with baseline `0xCCC` (`0.80`) and slope `spec->f4d0`/`f4d4`. Installing a Brake Balance Controller changes the slope from default `70` (`7.0`) to `160 - setting` (`src/GTMAIN/car_physics_reset.c`).
- **2WD-Only TCS (`car_apply_tcs`, `src/GTMAIN/course_line_follow.c`):** Returns early whenever the clutch is not locked (`car->f69b != 1`), for all 4WD modes (`traction_mode == 2, 3, 4`), when RPM (`car->f26`) is below half of `car->f5be`, or when `car->throttle == 0`. On 2WD cars passing all four guards, it throttles back proportionally to excess slip (`g_gtmain_tcs_base_scale_q12 = 1.0`, slope `g_gtmain_tcs_slip_gain_q12 = 0.5`). In Reverse (`gear == 0`), `car_update_player_controls` requests a TCS check regardless of the TCS toggle, **without** bypassing `car_apply_tcs`'s clutch, 4WD, RPM, or zero-throttle early-outs.

## Gearbox, Automatic Shifting, and Regional Changes (`src/GTMAIN/tire_slip_physics.c`, `src/GTMAIN/car_engine_torque.c`)

`car_update_gearbox` (`src/GTMAIN/tire_slip_physics.c`) updates `car->engine_speed` / `car->rpm` (free-revving in neutral, locking to driven-axle speed when `clutch == 1`, or snapping `clutch = 1` the tick engine speed crosses `gear_rpm`) and calls `car_select_gear` (`src/GTMAIN/car_engine_torque.c`):

- **AT wheelspin upshift lock (`auto_shift`, `src/GTMAIN/car_engine_torque.c`):** First checks an emergency overspeed upshift whenever `fwd_speed > (rev_limit + 1000) / gear_ratio`. After requiring `clutch_state == 1` (and in Europe, `hold_shift == 0`), even above `up_rpm` automatic mode refuses to upshift unless at least one grounded driven wheel exceeds **`cfg->drive_peak_slip_r`** (RWD/4WD) or **`cfg->drive_peak_slip_f`** (FWD/4WD), preventing premature shifts during wheelspin.
- **Two regional gearbox changes:**
  - **US & EU neutral free-rev multiplication order (`car_update_gearbox` in `src/GTMAIN/tire_slip_physics.c`):** Reorders neutral integration from `FMUL(FMUL32_16(torque, dt), f490)` (JP) to `FMUL_16(FMUL(torque, f490), dt)` (US/EU).
  - **EU-only `hold_shift` guard (`car_update_gearbox` in `src/GTMAIN/tire_slip_physics.c`, `car_select_gear` in `src/GTMAIN/car_engine_torque.c`):** Europe passes `hold_shift = 1` on the tick clutch lock-up completes, gating the normal automatic shift path *after* the emergency overspeed upshift check (not blocking every possible shift).

## Velocity Projection, Speedometer, and Feedback (`src/GTMAIN/car_collision.c`)

- `car_update_local_velocities` projects 3D `vel` onto `axis_x` (`fwd_speed`) and `axis_y` (`side_speed`), locks undriven axles (`axle_flags[a] == 0`) to `fwd_speed`, converts `car->engine_speed` (`Q12` rev/s) to integer `car->rpm = (engine_speed * 60) / 4096`, advances visual wheel spin by `FMUL(FMUL(FMUL_16(step_time, axle_fwd_speed), inv_tire_radius), 652)` (`652 / 4096 ≈ 1 / 2π` turns), and computes `car->speedometer`:
  - **Japan & Europe:** `FMUL(|fwd_speed|, 14745) >> 12` (`14745 / 4096 = 3.600` → **km/h**).
  - **North America (`VERSION_US`):** `FMUL(|fwd_speed|, 9164) >> 12` (`9164 / 4096 = 2.237` → **mph**).
- `car_update_feedback` computes `WheelPhys.skid_volume` and `WheelPhys.smoke`, sets vibration outputs (`car->vibration_level` `0..255` from slip, dampers, surface-1 curb hits `FMUL(w->force_total / 8, car->fwd_speed / 64)` — with a US/EU `if (v < 0) v = -v;` change — and collisions; `car->vibration_on` for `1/5 s` after impact), and accumulates car travel/dirtiness into **`car->travel`** (`src/GTMAIN/car_collision.c`) from off-track dust and speed for GT Mode's Car Wash.

*Boundary:* Menu dyno graph rendering (`src/GTMAIN/chart_draw.c`) is separate from the per-tick drivetrain solver.
