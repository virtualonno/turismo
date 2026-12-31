# AI racing lines, proximity radar, and catch-up scaling

Computer-controlled drivers in `GTMAIN` drive through the exact same fixed-point `CarPhys` vehicle model, ABS/TCS loops, and tire-wear physics as the player (`step_car_dynamics()`). Rather than moving on rails, `ai_drive_race()` (`src/GTMAIN/ai/ai_drive_race.c`) samples piecewise analytical racing lines (`CourseLineTbl`), calculates banked-corner braking distances from live tire grip, arbitrates overtaking via an 8-zone proximity radar (`car_update_proximity()`), executes a 3-state spin/wall recovery routine, and adapts pace across three catch-up modes (including per-car physics timestep warping).

## Analytical racing lines and lookahead

Each circuit's `CourseLineTbl` (`g_gtmain_course_line_tbl_ptr`) stores up to 8 analytical `CourseLine` arrays composed of 40-byte `CourseLineWaypoint` segments (`COURSE_LINE_SEG_STRAIGHT = 0`, `COURSE_LINE_SEG_CORNER = 1`):

- **Lines 0–2:** Main racing line and two alternate passing lines (`course_line_pick()`, `course_line_toward_1()`, `course_line_toward_2()`, `course_line_rejoin()`).
- **Line 3:** Open pit-in / pit-out lane (`DRIVE_PIT_IN`, `DRIVE_PIT_OUT`).
- **Line 4:** Open pit-box alignment lane (`DRIVE_PIT_STOP`), sampled via `course_line_sample_open()`.

At course load (`course_lines_init()` in `src/GTMAIN/ai/course_lines_init.c`), the engine probes the 3D road mesh around every waypoint to populate actual `surface_height`, `pitch_angle`, and `bank_angle`. Each tick during racing, `ai_sample_lookahead()` (`src/GTMAIN/ai/ai_drive_race.c`) evaluates `ahead + car->course_dist` along `car->line` and advances `ahead` in `0x10000` (1.0 m `Q16`) steps (up to 10 probes) whenever the octagonal horizontal distance to the target point drops below `0x5000` (~5.0 m).

## Banked-corner braking, steering demand, and recovery

```mermaid
flowchart TD
    START["ai_drive_race(): check AI_START_GRACE_TIME (2.0 s: 6,000 ticks NTSC / 2,000 ms PAL)"]
    LOOK["ai_sample_lookahead() -> curvature yaw demand yaw_req = (cross(vel, target) * speed / dist^2) * 1304"]
    BRAKE["course_line_check_braking(): v_target = sqrt(r * grip / (1 ± sin(bank))), brake when (wp_pos - dist)>>4 <= (v^2 - v_target^2)/(2*a)"]
    RADAR["car_update_proximity(): 8-zone radar (lane_clear[8]) & lane_blocked -> course_line_toward_1 / 2 / rejoin"]
    STEER["Proportional steering on (yaw_req - yaw_rate) + slip-angle feedforward + RWD counter-steer throttle lift (up to -50%)"]
    RECOV{"Heading error >= 60 deg (683) or stuck?"}
    REV["3-state ai_recovery_state: reverse until aligned within 30 deg (341) and speed >= 5 km/h"]
    PIT["Pit-lane targets: 122 km/h (0x21E54) approach -> 102 km/h (0x1C56C) lane -> 20 km/h (22,760) box"]

    START --> LOOK --> BRAKE --> RADAR --> STEER --> RECOV
    RECOV -->|"Yes"| REV
    RECOV -->|"Pit mode"| PIT
```

- **Start grace window (`AI_START_GRACE_TIME`):** For the first 2.0 seconds after launch (`6000` ticks at 3,000 Hz in Japan/US; `2000` ms in Europe), AI holds steering straight to avoid first-frame grid tangles.
- **Corner speed and braking (`course_line_check_braking()` in `src/GTMAIN/ai/course_line_follow.c`):** Scans upcoming circular-arc segments (`segment_type == 1`), computing target corner speed from `sqrt(r * grip / (1 ± sin(bank)))` using live 4-wheel tire-wear grip and probed banking, clamped between 20 km/h (`22,760` `Q12` m/s) and top speed. Braking initiates once `(wp_pos - cur_dist) >> 4 <= (v^2 - v_target^2) / (2 * a_decel)`.
- **Curvature steering and throttle control (`ai_drive_race()`):** Computes target yaw rate `yaw_req = (cross(vel_dir, lookahead) * speed / dist^2) * 1304`, steers proportionally to `yaw_req - yaw_rate` plus slip-angle feedforward, modulates throttle/brake via `ai_clamp_control()` (clamping speed delta to `±11380` = `±10 km/h`), and cuts throttle up to `-50%` on RWD cars when counter-steering or saturating maximum steering lock.
- **Spin and wall recovery (`car->ai_recovery_state`):** A three-state machine engages reverse recovery whenever heading error reaches `>= 60°` (`683` angle units) and releases back to forward driving once aligned within `30°` (`341`) and moving `>= 5 km/h`.
- **Pit-lane speed targets:** AI enters the pit corridor automatically when worn tires drop below 87% grip (setting AI pit-request bit `0x08` in `car->flags_3a`), targeting 122 km/h (`0x21E54`) on approach, 102 km/h (`0x1C56C`) in the lane, and 20 km/h (`22,760`) entering the pit box.

## Eight-zone proximity radar and slipstream isolation

`car_update_proximity()` (`src/GTMAIN/physics/car_proximity.c`) performs broadphase distance culling (`dist = dx + ((dy + dz) >> 2) > 0x64000`, 100 m), isolates pit-corridor cars (`car->flags_3a & 0x10`) from on-track cars, and classifies every nearby rival into an 8-sector relative radar (`car->lane_clear[8]`) with closing-rate time-to-collision blocking (`car->lane_blocked` = `1024` / `2048` / `4096`). Those sector masks drive both AI overtaking line switches (`course_line_toward_1()` / `course_line_toward_2()` / `course_line_rejoin()`) and aerodynamic slipstream calculation (`lead_speed > 0x1BC88` = `100.01953125 km/h`, within 1.0 s behind and inside `b_halfw`, linearly scaling drag and downforce down to 25% `g_gtmain_slipstream_min_drag_q12 = 1024`).

## Per-car physics time-warping and regional catch-up scaling

Gran Turismo implements catch-up (rubber-banding) primarily by scaling each car's individual physics integration timestep (`car->dt = (scale * g_gtmain_phys_dt_fixed) / 4096` and inversely scaling `car->inv_dt` in `car_update_time_step()`, `src/GTMAIN/physics/car_update_time_step.c`), while leaving the race clock (`g_gtmain_race_clock_ticks`) untouched:

```math
v1
dt_car: dt_i = (car_mass_i * dt_base) / 4096
west_base: scale_west = (scale_catchup * g_gtmain_ai_handicap_global_scale) / 4096
```

| Mode / Caller | Mechanism | Tuned parameters | Source |
| --- | --- | --- | --- |
| Single-player AI Mode 0 (`g_gtmain_ai_rubberband_mode == 0`) | Directly modulates `car->mass` (physics `dt` scale) against the adjacent ranked car toward the player | Default up to `+10%` trailing (over 50–100 m) and `-10%` leading (over 10–50 m) | `src/GTMAIN/physics/car_update_time_step.c` (`ai_update_catchup()`) |
| Single-player AI Mode 1 | Multiplicative corner-speed target scaling via `car->ai_speed_catchup` | Preserves unmodified `car->dt` | `src/GTMAIN/physics/car_update_time_step.c` |
| Single-player AI Mode 2 | Additive corner-speed offset into `car->ai_speed_catchup` | `±100 km/h` per `±1.0` scale | `src/GTMAIN/physics/car_update_time_step.c` |
| 2P Battle (`battle_apply_catchup()`) | Boosts trailing player's `car->mass` (`0x1000` if in pit corridor `car->flags_3a & 0x10` or leading) | Weak: up to `+15%` (20–100 m); Strong: up to `+20%` (10–20 m) | `src/GTMAIN/ai/battle_apply_catchup.c`, `src/GTMAIN/physics/car_aero_pose.c` |
| Western Arcade base scale (`GT_LOCALE_WEST`) | `apply_game_mode_settings()` calls `set_catchup_base_scale(125)` on `START_GTOS` | `g_gtmain_ai_handicap_global_scale = 5120` (`1.25×` in `Q12`) vs `4096` (`1.00×`) in Japan | `src/GTMAIN/physics/car_init.c`, `set_catchup_base_scale.c` |

Because `car_collision_resolve()` (`src/GTMAIN/physics/car_collision.c`) also reads `car->mass` as each car's mass term in `(mA * vA - mB * vB) / (mA + mB)`, time-warped cars carry proportionately shifted collision momentum whenever two cars collide at different catch-up scales ([collision-and-surfaces.md](collision-and-surfaces.md)).

### Worked catch-up scaling comparison (Japan vs West Arcade)

Consider a 2P Battle on Weak catch-up (`max = +15%` = `614` in `Q12`, ramp from `20 m` to `100 m`) where Player 2 trails Player 1 by `60 m` (50% through the ramp, adding `+7.5%` = `307`, so `scale = 4096 + 307 = 4403`):

- **Japan (`g_gtmain_ai_handicap_global_scale = 4096`):** Player 1 runs at `car->mass = 4096` (`1.000×` nominal `dt`); Player 2 runs at `car->mass = 4403` (`1.075×` nominal `dt`, gaining 7.5% local simulation speed while outside the pit corridor).
- **North America & Europe (`START_GTOS` `g_gtmain_ai_handicap_global_scale = 5120` = `1.25×`):** `battle_apply_catchup()` multiplies `FMUL32(scale, 5120)`, placing Player 1 at `5120` (`1.250×` nominal `dt`) and trailing Player 2 at `(4403 * 5120) >> 12 = 5503` (`1.344×` nominal `dt`).

For pit-lane transitions and course sector indexing, see [course-and-pits.md](course-and-pits.md); for the broader race session flow, see [race-flow-and-replay.md](race-flow-and-replay.md).

Proof: `src/GTMAIN/course_line.h`, `src/GTMAIN/ai/course_lines_init.c`, `src/GTMAIN/ai/course_line_follow.c`, `src/GTMAIN/ai/ai_drive_race.c`, `src/GTMAIN/physics/car_proximity.c`, `src/GTMAIN/physics/car_update_time_step.c`, `src/GTMAIN/ai/battle_apply_catchup.c`, `src/GTMAIN/physics/car_init.c`, `src/GTMAIN/ai/set_catchup_base_scale.c`.
