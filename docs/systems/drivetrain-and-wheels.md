# Drivetrain, engine, turbo, gears, and wheels

`GTMAIN` turns encoded sidewall dimensions, torque curves, dual-turbo spool state, driver pedals, and gearbox and differential rules into front and rear axle torques staged in `PhysScratch` (`0x1F800000`), advancing engine RPM, gear selection, speedometer readout, controller vibration, and `car->travel` dirt accumulation each tick.

## Engine torque curves, dual-turbo lag, and dyno math (`src/GTMAIN/engine_torque_curve.c`, `src/GTMAIN/engine_calc_turbo_boost.c`, `src/GTMAIN/car_engine_torque.c`)

Engine state uses two distinct speed units: torque-curve X coordinates (`eng->xs[i]`) and `car->engine_speed` are revolutions per second in `Q12` (`((rpm * 100) << 12) / 60`), whereas `car->rpm`, `car->spool[0..1]`, and `cfg->max_rpm` are integer RPM.

`engine_build_torque_curve` (`src/GTMAIN/engine_torque_curve.c`) converts up to 16 `(curve_rpm, curve_torque)` pairs from `CarSpec` into `EnginePhys` (`xs[i]` in `Q12` rev/s) and computes linear RPM-proportional pumping/friction braking `eng->engine_brake_slope` (`car->f694 = FMUL(engine_brake_slope, engine_speed)`). Alongside the naturally aspirated curve, `engine_init_turbo_curve` and `src/GTMAIN/engine_calc_turbo_boost.c` support up to two independent boost stages contributing whenever `height[i] != 0` and spool is below `2 * center[i]` (`center[i] = rpm_peak * 100`), summed as downward-opening parabolas:

```c
boost = 4096 + sum_i( height[i] - ((((spool[i] - center[i])^2 / 4096) * scale[i]) >> 12) );
```

Each race tick, `car_engine_torque` (`src/GTMAIN/car_engine_torque.c`) updates both active shafts (`cfg->turbine[i] != 0`, `car->spool[0]` and `car->spool[1]`) with independent first-order lag toward `target = FMUL32(car->boost_ratio, car->rpm)` using `cfg->spool_rate[i]` over `SCRATCH_STEP_TIME`, clamped so spool never exceeds `car->rpm`. Effective boost-weighted throttle is `FMUL32(car->accel, engine_calc_boost_clamped(cfg->torque_curve, car->spool[0], car->spool[1]))` normalized against full-spool boost at `car->rpm`. Dropping throttle below 50% (`< 2048`) latches the blow-off valve trigger `car->f32 = max(boost, 1)` for one tick, then holds `-1` until throttle rises back above 75% (`> 3072`). The rev limiter (`car->rev_cut`) cuts fuel at `car->rpm >= cfg->max_rpm` with 500 RPM hysteresis (re-enabling below `cfg->max_rpm - 500`), returning pure engine braking `-car->f694` while cut and `FMUL(throttle, car->f690 + car->f694) - car->f694` otherwise.

For dealership and garage dyno graphs, `engine_sample_dyno` (`src/GTMAIN/engine_torque_curve.c`) sweeps 100 RPM steps up to `max_rpm` and converts output units per region: Japan reports metric PS (`(torque_kgfm * rpm) / 2864`) and kgf·m (`r * 10 / 39`); Europe (`GT_LOCALE_EU`) converts PS to mechanical BHP (`* 1000 / 1014`) while keeping kgf·m; North America (`GT_LOCALE_US`) converts both PS to BHP and kgf·m to lb·ft (`* 72329 / 10000`).

## Tire radius, gear ratios, and inertia (`src/GTMAIN/car_build_transmission.c`)

Before a race begins, `car_build_transmission` (`src/GTMAIN/car_build_transmission.c`) builds each car's runtime transmission tables. It maps `car->drivetrain` and `car->awd_type` into five internal drivetrain modes: 0 (RWD), 1 (FWD), 2 (front-biased 4WD with viscous center coupling), 3 (fixed-split rear-biased 4WD), and 4 (active rear-biased AWD), converting `front_torque_split` into `Q12` (`(split << 12) / 100`). Total gear ratios compute as `((long long)gear_ratios[i] * ((long long)final_drive << 12)) / 1000000` in `Q12`, paired with `speed_factor[i] = (total_ratio[i] << 12) / ((tire_radius * 25736) / 4096)` (where `25736 / 4096 = 2π = 6.2832`).

Outer tire radius derives directly from encoded sidewall dimensions:

```c
tire_width_m = ((tire_width * 10 + 5) * 4096) / 1000;
rim_radius   = (rim_inch * 127 * 8192) / 20000;          /* inches * 25.4 mm / 2 in Q12 */
tire_radius  = rim_radius + (tire_width_m * (tire_aspect * 5)) / 100;
inv_radius   = 0x1000000 / tire_radius;
```

For example, `tire_width = 20` (205 mm), `tire_aspect = 11` (55%), and `rim_inch = 16` (203.2 mm rim radius) give a 112.75 mm sidewall and a nominal 315.95 mm (~316 mm) outer radius before `Q12` truncation. `car_build_transmission` also clamps raw wheel inertia (`raw - 12`, minimum 1), calculates per-gear reflected inverse inertia `inv_inertia[i]`, and computes automatic shift thresholds `gear_shift_up` and `gear_shift_down` from `eng->min_rpm` and `eng->max_rpm`.

## Per-tick torque split, clutch, and braking (`src/GTMAIN/tire_slip_physics.c`)

Each race tick, `car_calc_drivetrain(car, idx)` writes front and rear drive and brake torques into `PhysScratch` (`0x1F800000`) and sets per-axle masks (`flag_f`, `flag_r`: bit 3 = primary driven axle with reflected engine inertia, bit 2 = secondary driven axle, bit 1 = braking active, bit 0 = axle airborne).

- Four-state clutch (`car->clutch`): 0 = disengaged/neutral, 1 = locked, 2 = standing-start slipping launch clutch (`clutch_t2`), and 3 = rev-matching shift clutch (`clutch_t3`, forcing throttle to 0 when `rpm_copy > gear_rpm` or 4096 otherwise to synchronize engine and gearbox speed). In Japan, engaging from neutral always selects state 2; in North America and Europe (`GT_LOCALE_WEST`), forward speeds outside `[-11380, +11380]` (±10 km/h) select rev-matching state 3 instead.
- Braking and handbrake torque: scales `f016 * spec->brake_f`, `f018 * spec->brake_r`, and rear-only `handbrake * spec->handbrake_r` by `>> 12`.
- AWD torque distribution: viscous coupling (`drive_type == 2`) transfers `FMUL12(FMUL12(k, speed_f) - speed_r, vcd_ratio)` from front to rear; fixed-split 4WD (`drive_type == 3`) assigns `front = FMUL12(torque, vcd_ratio)` and `rear = torque - front`; active rear-biased AWD (`drive_type == 4`) stays 100% RWD until `speed_r - speed_f > 0`, then ramps front transfer linearly with rear speed (saturating at 45,520 = 40 km/h) up to a 50% (2048) front cap and sets `flag_f = 4`. (`car_calc_drivetrain` computes `lat = |car->local_accel[1]|` and branches on `if (lat > 0)`, with both arms running the same torque-split formula.)
- Longitudinal slip and two-half-step axle integration (`calc_wheel_slip_ratio`, `car_calc_longitudinal_forces`, `car_integrate_axle_speed`): when `wheel_speed` lies in `[-568, 568]` (±0.5 km/h), avoids small-divisor blowup by setting `dir = -1` and `slip = 4096` whenever `wheel_speed != car_speed` (`sign = ±1`, or 0 when equal). Outside that band, it divides `(car_speed - wheel_speed) << 12` by `wheel_speed` (driving, `dir = 1`) or `car_speed` (braking, `dir = -1`, zeroing `slip` if `car_speed` itself lies in `[-568, 568]`), clamps `slip` to `[-4096, 4096]`, and tapers it linearly by `|v| / 22760` below 20 km/h (22,760). `car_calc_longitudinal_forces` looks up front and rear longitudinal friction curves, and `car_integrate_axle_speed` advances axle speed in two half-steps (`dt >> 1` and `dt - (dt >> 1)`), clamping braking deceleration at 0 without reversing wheel direction.

## Built-in ABS and 2WD-only TCS (`src/GTMAIN/course_line_follow.c`, `src/GTMAIN/car_update_time_step.c`)

Although Gran Turismo 1 exposes no assist toggles in menus, `race_setup_defaults` (`src/GTMAIN/gtmain_race_setup.c`) enables both proportional ABS and 2WD-only TCS by default, and `car_update_player_controls` and `ai_drive_race` run them every tick.

`car_apply_abs` (`src/GTMAIN/course_line_follow.c`) modulates `brake_f` and `brake_r` independently from the worst grounded-wheel slip on each axle against `spec->f256`/`f296`, using baseline `0xCCC` (0.80) and slope `spec->f4d0`/`f4d4`; fitting a Brake Balance Controller changes that slope from default 70 (7.0) to `160 - setting` (`src/GTMAIN/car_physics_reset.c`). `car_apply_tcs` returns immediately whenever the clutch is unlocked (`car->f69b != 1`), on all 4WD modes (`traction_mode == 2, 3, 4`), when RPM (`car->f26`) is below half of `car->f5be`, or when `car->throttle == 0`. On 2WD cars passing all four checks, it pulls throttle back proportionally to excess slip (`g_gtmain_tcs_base_scale_q12 = 1.0`, slope `g_gtmain_tcs_slip_gain_q12 = 0.5`). In Reverse (`gear == 0`), `car_update_player_controls` requests `car_apply_tcs` unconditionally, while still honoring those four early-outs inside `car_apply_tcs`.

## Gearbox, automatic shifting, and regional changes (`src/GTMAIN/tire_slip_physics.c`, `src/GTMAIN/car_engine_torque.c`)

`car_update_gearbox` updates `car->engine_speed` and `car->rpm` (free-revving in neutral, locking to driven-axle speed when `clutch == 1`, or snapping `clutch = 1` the tick engine speed crosses `gear_rpm`) and calls `car_select_gear`. In automatic mode, `auto_shift` first checks an emergency overspeed upshift whenever `fwd_speed > (rev_limit + 1000) / gear_ratio`. After requiring `clutch_state == 1` (and `hold_shift == 0` in Europe), it refuses normal upshifts above `up_rpm` unless at least one grounded driven wheel exceeds `cfg->drive_peak_slip_r` (RWD/4WD) or `cfg->drive_peak_slip_f` (FWD/4WD), preventing premature shifts during wheelspin.

Two regional changes split the gearbox across builds: North America and Europe reorder neutral free-rev integration in `car_update_gearbox` from `FMUL(FMUL32_16(torque, dt), f490)` to `FMUL_16(FMUL(torque, f490), dt)`, and Europe alone passes `hold_shift = 1` into `car_select_gear` on the tick clutch lock-up finishes, guarding the normal automatic shift path after the emergency overspeed check.

## Velocity projection, speedometer, and feedback (`src/GTMAIN/car_collision.c`)

`car_update_local_velocities` projects 3D `vel` onto `axis_x` (`fwd_speed`) and `axis_y` (`side_speed`), locks undriven axles (`axle_flags[a] == 0`) to `fwd_speed`, converts `car->engine_speed` (`Q12` rev/s) to integer `car->rpm = (engine_speed * 60) / 4096`, advances visual wheel spin by `FMUL(FMUL(FMUL_16(step_time, axle_fwd_speed), inv_tire_radius), 652)` (`652 / 4096 ≈ 1 / 2π` turns), and computes `car->speedometer`: `FMUL(|fwd_speed|, 14745) >> 12` (km/h) in Japan and Europe, vs `FMUL(|fwd_speed|, 9164) >> 12` (mph) in North America (`GT_LOCALE_US`).

`car_update_feedback` computes `WheelPhys.skid_volume` and `WheelPhys.smoke`, drives vibration outputs (`car->vibration_level` 0–255 from slip, dampers, surface-1 curb hits `FMUL(w->force_total / 8, car->fwd_speed / 64)` with a Western `if (v < 0) v = -v;` sign guard, and collisions; `car->vibration_on` held for 1/5 s after impact), and accumulates off-track dust into `car->travel` for GT Mode's Car Wash. Menu dyno graph rendering (`src/GTMAIN/chart_draw.c`) runs independently of the race drivetrain solver.
