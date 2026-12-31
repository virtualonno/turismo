# Drivetrain, engine, turbo, gears, and wheels

`GTMAIN` turns encoded sidewall dimensions, torque curves, dual-turbo spool state, driver pedals, and gearbox and differential rules into front and rear axle torques staged in `PhysScratch` (`0x1F800000`), advancing engine RPM, gear selection, speedometer readout, controller vibration, and `car->travel` dirt accumulation each tick.

```mermaid
flowchart LR
    PED["Driver / AI pedals (throttle_pedal, brake_pedal, handbrake)"]
    ASS["car_apply_abs() & 2WD car_apply_tcs() -> brake_front, brake_rear, throttle"]
    ENG["car_engine_torque(): dual-turbo spool[0..1] lag, blowoff_state, rev_limiter_active (500 RPM hysteresis)"]
    CLU["car_calc_drivetrain(): 4-state clutch_state (0 neutral, 1 locked, 2 launch, 3 rev-match) & 5-mode drivetrain split"]
    SPAD["PhysScratch @ 0x1F800000: axle[0..1].drive, axle[0..1].brake, axle_flags[0..1]"]
    HALF["Two axle half-steps: car_integrate_axle_speed(dt >> 1) -> mid-step traction -> car_integrate_axle_speed(dt - (dt >> 1))"]
    GEAR["car_update_gearbox() -> car_select_gear() (auto_shift / manual_shift; EU hold_shift guard)"]

    PED --> ASS --> ENG --> CLU --> SPAD --> HALF --> GEAR
```

## Engine torque curves, dual-turbo lag, and dyno math

Engine state uses two distinct speed units: torque-curve X coordinates (`eng->xs[i]` in `EngineCurve`, `include/physics/engine_curve.h`) and `car->engine_speed` are revolutions per second in `Q12` (`((rpm * 100) << 12) / 60`), whereas `car->rpm`, `car->spool[0..1]`, `eng->max_rpm`, and `cfg->rev_limit` are integer RPM.

`engine_build_torque_curve()` (`src/GTMAIN/physics/engine_torque_curve.c`) converts up to 16 `(curve_rpm, curve_torque)` pairs from `CarSpec` into `EngineCurve` (`xs[i]` in `Q12` rev/s) and computes linear RPM-proportional pumping/friction braking `eng->engine_brake_slope` (`car->engine_brake_torque = MUL_FX12(cfg->engine_brake_slope, car->engine_speed)` in `src/GTMAIN/physics/car_aero_pose.c`). Alongside the naturally aspirated curve, `engine_init_turbo_curve()` and `engine_calc_turbo_boost()` (`src/GTMAIN/physics/engine_calc_turbo_boost.c`) support up to two independent boost stages contributing whenever `boost_peak[i] != 0` (`height[i] != 0`) and spool is below `2 * boost_rpm[i]` (`boost_rpm[i] = rpm_peak * 100`), summed as downward-opening parabolas:

```math
v1
boost: B = 4096 + sum_i(boost_peak_i - ((((spool_i - boost_rpm_i)^2 / 4096) * boost_falloff_i) >> 12))
torque: T_net = FMUL(throttle_eff, T_peak + T_brake) - T_brake
```

Each race tick, `car_engine_torque()` (`src/GTMAIN/physics/car_engine_torque.c`) updates both active shafts (`cfg->turbo_center[i] != 0`, `car->spool[0]` and `car->spool[1]`) with independent first-order lag toward `target = FMUL32(car->boost_ratio, car->rpm)` using `cfg->turbo_spool_rate[i]` over `SCRATCH_STEP_TIME`, clamped so spool never crosses past `car->rpm`. Effective boost-weighted throttle is `FMUL32(car->throttle, engine_calc_boost_clamped((EngineCurve *)&cfg->torque_curve, car->spool[0], car->spool[1]))` normalized against full-spool boost at `car->rpm`. Dropping throttle below 50% (`< 2048`) while armed (`blowoff_state == 0`) latches the blow-off valve trigger `car->blowoff_state = max(boost, 1)` for one tick, then holds `-1` (`CAR_BLOWOFF_READY`) until throttle rises back above 75% (`> 3072`). The rev limiter (`car->rev_limiter_active`) cuts fuel at `car->rpm >= cfg->rev_limit` with 500 RPM hysteresis (re-enabling below `cfg->rev_limit - 500`), returning pure engine braking `-car->engine_brake_torque` while cut and `FMUL(throttle, car->full_throttle_torque + car->engine_brake_torque) - car->engine_brake_torque` otherwise.

### Drivetrain mode matrix (`car_build_transmission()`, `car_calc_drivetrain()`)

| Internal `drivetrain` | Layout | Front / Rear torque split rule | Primary / secondary `axle_flags[0..1]` |
| ---: | --- | --- | --- |
| `0` (`DRIVETRAIN_REAR`) | RWD | 0% front / 100% rear | Rear primary (`axle_flags[1] = 8`) |
| `1` (`DRIVETRAIN_FRONT`) | FWD | 100% front / 0% rear | Front primary (`axle_flags[0] = 8`) |
| `2` (`DRIVETRAIN_4WD_FRONT`) | Viscous front-biased 4WD | Transfers `FMUL(FMUL_INNER(k, axle_fwd_speed[0]) - axle_fwd_speed[1], vcd_ratio)` front -> rear | Front primary (`8`), rear secondary (`4`) |
| `3` (`DRIVETRAIN_4WD`) | Fixed-split rear-biased 4WD | `front = FMUL(torque, vcd_ratio)`, `rear = torque - front` | Front secondary (`4`), rear primary (`8`) |
| `4` (`DRIVETRAIN_4WD_REAR`) | Active rear-biased AWD | 100% RWD until `speed_r > speed_f`, then ramps front linearly with `speed_r` (saturating at 40 km/h = 45,520) up to 50% (2,048) | Rear primary (`8`), front secondary (`axle_flags[0] = 4`); identical `if (lat > 0)` arms |

For chassis suspension, slipstream wake, and collision dynamics driven by these axle forces, see [vehicle-dynamics.md](vehicle-dynamics.md) and [collision-and-surfaces.md](collision-and-surfaces.md); for regional clutch/gearbox changes, see [../findings/regional-revisions.md](../findings/regional-revisions.md).

For dealership and garage dyno graphs, `engine_sample_dyno()` (`src/GTMAIN/physics/engine_torque_curve.c`) sweeps 100 RPM steps up to `max_rpm` and converts output units per region: Japan reports metric PS (`(scaled_torque * rpm) / 2864`) and kgf·m (`raw_torque * 10 / 39`); Europe (`GT_LOCALE_EU`) converts PS to mechanical BHP (`* 1000 / 1014`) while keeping kgf·m; North America (`GT_LOCALE_US`) converts both PS to BHP and kgf·m to lb·ft (`* 72329 / 10000`).

## Tire radius, gear ratios, and inertia

Before a race begins, `car_build_transmission()` (`src/GTMAIN/physics/car_build_transmission.c`) builds each car's runtime transmission tables. It maps `car->drivetrain` and `car->awd_type` into five internal drivetrain modes: `0` (RWD), `1` (FWD), `2` (front-biased 4WD with viscous center coupling), `3` (fixed-split rear-biased 4WD), and `4` (active rear-biased AWD), converting `front_torque_split` into `Q12` (`(split << 12) / 100`). Total gear ratios compute as `((long long)gear_ratios[i] * ((long long)final_drive << 12)) / 1000000` in `Q12`, paired with `speed_factor[i] = ((long long)total_ratio[i] << 12) / ((tire_radius * 25736) / 4096)` (where `25736 / 4096 = 2π = 6.2832`).

Outer tire radius derives directly from encoded sidewall dimensions:

```c
tire_width_m = ((tire_width * 10 + 5) * 4096) / 1000;
rim_radius   = (rim_inch * 127 * 8192) / 20000;          /* inches * 25.4 mm / 2 in Q12 */
tire_radius  = rim_radius + (tire_width_m * (tire_aspect * 5)) / 100;
inv_radius   = 0x1000000 / tire_radius;
```

For example, `tire_width = 20` (205 mm), `tire_aspect = 11` (55%), and `rim_inch = 16` (203.2 mm rim radius) give a 112.75 mm sidewall and a nominal 315.95 mm (~316 mm) outer radius before `Q12` truncation. `car_build_transmission()` also clamps raw wheel inertia (`raw - 12`, minimum 1), calculates per-gear reflected inverse inertia `inv_inertia[i]`, and computes automatic shift thresholds `gear_shift_up` and `gear_shift_down` from `eng->min_rpm` and `eng->max_rpm`.

## Per-tick torque split, clutch, and braking

Each race tick, `car_calc_drivetrain(car, idx)` (`src/GTMAIN/physics/tire_slip_physics.c`) writes front and rear drive and brake torques into `PhysScratch` (`0x1F800000`) and sets per-axle masks (`car->axle_flags[0]`, `car->axle_flags[1]`: bit 3 = primary driven axle with reflected engine inertia, bit 2 = secondary driven axle, bit 1 = braking active, bit 0 = axle airborne).

- Four-state clutch (`car->clutch_state`): `0` (`CLUTCH_DISENGAGED`) = neutral, `1` (`CLUTCH_ENGAGED`) = locked, `2` (`CLUTCH_ENGAGING`) = standing-start slipping launch clutch (`spec->clutch_t2`), and `3` (`CLUTCH_SHIFTING`) = rev-matching shift clutch (`spec->clutch_t3`, forcing `car->throttle` to `0` when `rpm_copy > gear_rpm` or `4096` otherwise to synchronize engine and gearbox speed). In Japan, engaging from neutral always selects state `2`; in North America and Europe (`GT_LOCALE_WEST`), forward speeds outside `[-11380, +11380]` (`±10 km/h`) select rev-matching state `3` instead.
- Braking and handbrake torque: computes 32-bit `Q12` products `FMUL32(car->brake_front, spec->brake_torque_f)` for front brakes and `FMUL32(car->brake_rear, spec->brake_torque_r) + FMUL32(car->handbrake, spec->handbrake_torque_r)` for rear brakes.
- AWD torque distribution: viscous coupling (`DRIVETRAIN_4WD_FRONT == 2`) transfers `FMUL(FMUL_INNER(k, axle_fwd_speed[0]) - axle_fwd_speed[1], spec->vcd_ratio)` from front to rear; fixed-split 4WD (`DRIVETRAIN_4WD == 3`) assigns `front = FMUL(torque, spec->vcd_ratio)` and `rear = torque - front`; active rear-biased AWD (`DRIVETRAIN_4WD_REAR == 4`) stays 100% RWD until `axle_fwd_speed[1] - axle_fwd_speed[0] > 0`, then ramps front transfer linearly with rear speed (saturating at `45,520 = 40 km/h`) up to a 50% (`2,048`) front cap and sets `car->axle_flags[0] = 4`. (`car_calc_drivetrain()` computes `lat = |car->lat_accel|` and branches on `if (lat > 0)`, with both arms running the same torque-split formula.)
- Longitudinal slip and two-half-step axle integration (`calc_wheel_slip_ratio()`, `car_calc_longitudinal_forces()`, `car_integrate_axle_speed()`): when `wheel_speed` lies in `[-568, 568]` (`±0.5 km/h`), avoids small-divisor blowup by setting `dir = -1` and `slip = 4096` whenever `wheel_speed != car_speed` (`sign = ±1`, or `0` when equal). Outside that band, it divides `(car_speed - wheel_speed) << 12` by `wheel_speed` (driving, `dir = 1`) or `car_speed` (braking, `dir = -1`, zeroing `slip` if `car_speed` itself lies in `[-568, 568]`), clamps `slip` to `[-4096, 4096]`, and tapers it linearly by `|v| / 22760` below `20 km/h` (`22,760`). `car_calc_longitudinal_forces()` looks up front and rear longitudinal friction curves, and `car_integrate_axle_speed()` advances axle speed in two half-steps (`dt >> 1` and `dt - (dt >> 1)`), clamping braking deceleration at `0` without reversing wheel direction.

## Built-in ABS and 2WD-only TCS

Although Gran Turismo 1 exposes no assist toggles in menus, `race_setup_defaults` (`src/GTMAIN/race/gtmain_race_setup.c`) enables both proportional ABS and 2WD-only TCS by default, and `car_update_player_controls()` (`src/GTMAIN/physics/car_update_time_step.c`) and `ai_drive_race()` run them every tick.

`car_apply_abs()` (`src/GTMAIN/ai/course_line_follow.c`) modulates `car->brake_front` and `car->brake_rear` independently from the worst grounded-wheel slip on each axle against `cfg->brake_peak_slip_f` / `cfg->brake_peak_slip_r`, using baselines `g_gtmain_abs_front_base_scale_q12` / `g_gtmain_abs_rear_base_scale_q12` (`0xCCC` = `0.80`) and slopes `cfg->front_abs_gain` / `cfg->rear_abs_gain`; fitting a Brake Balance Controller changes that slope from default `70` (`7.0`) to `160 - setting` (`src/GTMAIN/physics/car_physics_reset.c`). `car_apply_tcs()` returns immediately whenever the clutch is unlocked (`car->clutch_state != CAR_CLUTCH_ENGAGED`), on all 4WD modes (`car->cfg.drivetrain` equal to `2`, `3`, or `4`), when `car->rpm < (car->cfg.max_shift_rpm >> 1)`, or when `car->throttle == 0`. On 2WD cars passing all four checks, it pulls throttle back proportionally to excess slip (`g_gtmain_tcs_base_scale_q12 = 1.0`, slope `g_gtmain_tcs_slip_gain_q12 = 0.5`). In Reverse (`car->gear == 0`), `car_update_player_controls()` requests `car_apply_tcs()` unconditionally, while still honoring those four early-outs inside `car_apply_tcs()`.

## Gearbox, automatic shifting, and regional changes

`car_update_gearbox()` (`src/GTMAIN/physics/tire_slip_physics.c`) updates `car->engine_speed` (free-revving in neutral, locking to driven-axle speed when `clutch_state == CLUTCH_ENGAGED`, or snapping `clutch_state = CLUTCH_ENGAGED` the tick engine speed crosses `wheel_rpm`) and calls `car_select_gear()` (`src/GTMAIN/physics/car_engine_torque.c`). In automatic mode, `auto_shift()` first checks an emergency overspeed upshift whenever `fwd_speed > (((cfg->rev_limit + 1000) << 12) / 60 << 12) / cfg->gear_ratio[gear]`. After requiring `car->clutch_state == AUTO_SHIFT_CLUTCH_ENGAGED` (and `hold_shift == 0` in Europe), it refuses normal upshifts above `up_rpm` unless at least one grounded driven wheel exceeds `cfg->drive_peak_slip_r` (RWD/4WD) or `cfg->drive_peak_slip_f` (FWD/4WD), preventing premature shifts during wheelspin.

Two regional changes split the gearbox across builds: North America and Europe reorder neutral free-rev integration in `car_update_gearbox()` from `FMUL(FMUL32_16(torque, dt), cfg->clutch_k)` to `FMUL_16(FMUL(torque, cfg->clutch_k), dt)`, and Europe alone passes `hold_shift = 1` into `car_select_gear()` on the tick clutch lock-up finishes, guarding the normal automatic shift path after the emergency overspeed check.

## Velocity projection, speedometer, and feedback

`car_update_local_velocities()` (`src/GTMAIN/physics/car_collision.c`) projects 3D `vel` onto `axis_x` (`fwd_speed`) and `axis_y` (`side_speed`), locks undriven axles (`axle_flags[a] == 0`) to `fwd_speed`, converts `car->engine_speed` (`Q12` rev/s) to integer `car->rpm = (car->engine_speed * 60) / 4096`, advances visual wheel spin by `FMUL(FMUL(FMUL_16(step_time, axle_fwd_speed), inv_tire_radius), 652)` (`652 / 4096 ≈ 1 / 2π` turns), and computes `car->speedometer`: `FMUL(|fwd_speed|, 14745) >> 12` (km/h) in Japan and Europe, vs `FMUL(|fwd_speed|, 9164) >> 12` (mph) in North America (`GT_LOCALE_US`).

`car_update_feedback()` computes `WheelPhys.skid_volume` and `WheelPhys.smoke`, drives vibration outputs (`car->vibration_level` 0–255 from slip, dampers, surface-1 curb hits `FMUL(w->force_total / 8, car->fwd_speed / 64)` with a Western `if (v < 0) v = -v;` sign guard, and collisions; `car->vibration_on` held for 1/5 s after impact), and accumulates off-track dust into `car->travel`. Menu dyno graph rendering (`src/GTMAIN/pit/chart_draw.c`) runs independently of the race drivetrain solver.

Proof: `src/GTMAIN/car_physics.h`, `include/physics/engine_curve.h`, `src/GTMAIN/physics/engine_torque_curve.c`, `src/GTMAIN/physics/engine_calc_turbo_boost.c`, `src/GTMAIN/physics/car_engine_torque.c`, `src/GTMAIN/physics/car_build_transmission.c`, `src/GTMAIN/physics/tire_slip_physics.c`, `src/GTMAIN/ai/course_line_follow.c`, `src/GTMAIN/physics/car_update_time_step.c`, `src/GTMAIN/physics/car_physics_reset.c`, `src/GTMAIN/physics/car_collision.c`.
