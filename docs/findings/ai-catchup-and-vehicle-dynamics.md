---
schema: monograph.findings.v1
slug: ai-catchup-and-vehicle-dynamics
title: AI catch-up mechanics, slipstream wakes, and vehicle dynamics defects
kind: mechanics
status: evidenced
basis: [source, build-diff]
builds: [japan, usa, europe]
order: 50
---

# AI catch-up mechanics, slipstream wakes, and vehicle dynamics defects

Gran Turismo's AI rubber-banding is not a single cheat multiplier applied to opponent horsepower. In 74 of the 88 retail race-parameter rows (`g_gtmain_event_race_params_tbl[88]`), `ai_update_catchup()` operates in Mode 0 (`AI_RUBBERBAND_GRIP`), warping each computer car's own physics timestep `CarPhys::dt` via `CarPhys::mass` relative to the adjacent car in the race order toward the player — which silently distorts car-to-car collision mass by up to `22.19%` under default `±10%` bounds and `64.23%` under Arcade Easy bounds. Across all 88 retail events, 13 Simulation Mode events disable rubber-banding completely (all 5 Tuned Cup races, all 5 Normal Cup races, and all 3 Endurance races), Mode 1 (`AI_RUBBERBAND_SPEED_SCALE`) is unused (`0/88`), and Mode 2 (`AI_RUBBERBAND_SPEED_OFFSET`) appears in exactly one event (`1/88`: row 9, GT Cup Race 4).

Direct reading of the matched `GTMAIN` physics and AI modules (`src/GTMAIN/physics/`, `src/GTMAIN/ai/`, `src/GTMAIN/cars/`, `src/GTMAIN/race/`) also establishes the exact geometry and state machines behind the 8-zone proximity radar, the 3-state spin-recovery controller, the asymmetric drafting wake (which cuts both drag and wing downforce by up to 75% and lingers for 4.0 s), the 8-surface material table, the 150.0 km car-sheen extinction curve, and nine shipped vehicle-dynamics bugs — including an out-of-bounds read past `drag_setup.assist_gains[4]` into `g_gtmain_ai_rank_pace_table[0] = 12805` (`0x00003205`), front tire wear biased by `rear_sprung_weight`, roll-damper torque using pitch-inertia levers, identical active-AWD branches, a regional wall-friction lateral sign flip, a dimensional `velocity * dt` bug in `car_integrate_longitudinal()`, a 12.5% analog pedal floor, an automatic-gearbox wheelspin hold that tests chassis speed on emergency upshifts, and hidden always-on ABS plus 2WD-only TCS active in Reverse.

## Summary of findings

| Subsystem | Proven behavior | Scope |
| --- | --- | --- |
| 88-event AI catch-up inventory | 74/88 active Mode 0 (`GRIP` time-warp), 13/88 disabled (`0%`: 5 Tuned, 5 Normal, 3 Endurances), 0/88 Mode 1 (`SPEED_SCALE`), 1/88 Mode 2 (`SPEED_OFFSET`, row 9 GT Cup Race 4). | All builds |
| Mode 0 collision-mass distortion | `car_collision_resolve()` weights momentum by `CarPhys::mass` (the Q12 catch-up timestep scale), making a `+10%` boosting chaser (`4505`) `22.19%` heavier than a `-10%` slowed leader (`3687`). | All builds |
| Western 2P Battle boost compounding | `battle_apply_catchup()` multiplies `scale` by `g_gtmain_ai_handicap_global_scale` (`5120`), compounding Strong `+20%` boost (`4915`) to `6143/4096 = 1.500×` local physics time. | US, EU vs. JP |
| AI proximity radar & spin recovery | 8-zone clearance within 20 m (`0x14000` Q12 m) with shadow bleeds, TTC thresholds `4096`/`2048`/`1024`, and a 3-state spin FSM triggering at `60.03°` (`683`), clearing at `29.97°` (`341`) and `5.0 km/h` (`5691`). | All builds |
| Slipstream wake physics | Activates behind cars faster than `100.02 km/h` (`0x1BC88`), spans `1.0 s` behind, sums additively across multiple leaders, builds in ~`1.0 s` but lingers `4.0 s`, and cuts both drag and wing downforce by `-75%`. | All builds |
| Surface table & sheen extinction | Eight material IDs (`0..7`) scale grip, drag, and ripple; `update_car_dirt_level()` extinguishes body sheen linearly over `150.0 km` (`600,000` units of `car->travel`), accelerated `8×` by off-track dust. | All builds |
| OOB `assist_gains[5..6]` read | `physics_unpack_constants()` indexes `assist_gains[5]` and `[6]` past the 5-byte array into little-endian `g_gtmain_ai_rank_pace_table[0] = 12805` (`0x05`, `0x32`), loading damper gain `5` and return gain `50`. | All builds |
| Vehicle dynamics & transmission bugs | Front wear uses `rear_sprung_weight`; roll damper uses pitch inertia; ATTESA AWD branches identically; West flips wall lateral friction sign; `car_integrate_longitudinal()` multiplies by `dt` instead of `inv_dt`; analog pedals jump to `12.5%`; EU-only `hold_shift` locks AT gears. | All builds (regional deltas noted) |

## Three-mode AI catch-up, rank-chain coupling, and the 88-event inventory

### Coupled rank-chain catch-up warps local physics time in 74 events, leaves 13 events pure, and uses `SPEED_OFFSET` once

On every physics tick in Arcade Race, Championship, and Special Events, `step_race_physics()` (`src/GTMAIN/physics/step_race_physics.c`) updates each computer car's catch-up state not directly against the player, but against the **immediately adjacent car in the race order toward the player** (`g_gtmain_cars_by_rank[]`):

```mermaid
flowchart LR
    P1["Rank 1 (AI)\ncompared to Rank 2"] -->|"slows if ahead of Rank 2"| P2["Rank 2 (AI)\ncompared to Player"]
    P2 -->|"slows if ahead of Player"| PL["Rank 3 (Player)\nanchor (mass = base)"]
    P4["Rank 4 (AI)\ncompared to Player"] -->|"boosts if behind Player"| PL
    P5["Rank 5 (AI)\ncompared to Rank 4"] -->|"boosts if behind Rank 4"| P4
    P6["Rank 6 (AI)\ncompared to Rank 5"] -->|"boosts if behind Rank 5"| P5
```

Every car ahead of the player (`i < player.rank - 1`) calls `ai_update_catchup(rank[i + 1], rank[i])`, and every car behind the player (`i >= player.rank`) calls `ai_update_catchup(rank[i - 1], rank[i])`. Inside `ai_update_catchup()` (`src/GTMAIN/physics/car_update_time_step.c`), `car_progress_diff()` measures `(lap_diff, pos_diff)` from `neighbour` to `car`, and `g_gtmain_boost_and_tire_tune_bytes[2]` selects one of three modes (`AI_RUBBERBAND_GRIP = 0`, `AI_RUBBERBAND_SPEED_SCALE = 1`, `AI_RUBBERBAND_SPEED_OFFSET = 2`). Both `ai_catchup_boost()` (`src/GTMAIN/ai/battle_update_catchup.c`, clamped to `4096` while in pit lane) and `ai_catchup_slowdown()` interpolate linearly in Q12 between each event's start gap (`byte[4]` or `byte[7]` << 16, in Q16 meters) and peak gap (`byte[5] * 10` or `byte[8] * 10` << 16):

```math
v1
boost: s_trail = 4096 + floor(clamp(frac(d - d_start, d_peak - d_start), 0, 1) * max_boost_q12)
slow: s_lead = 4096 - floor(clamp(frac(d - d_start, d_peak - d_start), 0, 1) * max_slow_q12)
mode0_dt: car_dt = floor((floor((s * base_handicap) / 4096) * g_gtmain_phys_dt_fixed) / 4096)
mode2_off: ai_speed_catchup = floor(((s - 4096) * 113800) / 4096)
```

In Mode 0 (`AI_RUBBERBAND_GRIP`), `car->mass` becomes `(s * g_gtmain_ai_base_handicap_q12) / 4096`, directly stretching or compressing `car->dt` (`car_update_time_step()`). Every acceleration, braking force, tire slip integration, and velocity step executes faster or slower in wall-clock time without changing the car's geometric path. In Mode 1 (`AI_RUBBERBAND_SPEED_SCALE`) and Mode 2 (`AI_RUBBERBAND_SPEED_OFFSET`), `car->mass` stays fixed at `g_gtmain_ai_base_handicap_q12` while `car->ai_speed_catchup` scales (`FMUL(ai_speed_catchup, speed)`) or offsets (`+ ai_speed_catchup`, where `113,800` Q12 m/s = `100.0 km/h` per `1.0` Q12 unit, so `±10%` shifts target corner speed by `±10.0 km/h`) `car->next_segment_speed` inside `src/GTMAIN/ai/course_line_follow.c`.

Inspecting all 88 rows of `g_gtmain_event_race_params_tbl[88]` (`src/GTMAIN/cars/gtmain_car_table.c` and `GT_EVENT_RACE_PARAMS_DIFF_INIT` in `include/gt_race_manifests.h`), mapped to events by `current_race_param_index()` (`src/GTMAIN/race/race_param_index.c`), yields the complete retail inventory:

| Row range | Event / mode | Rows | Mode (`catchup[0]`) | Base handicap (`ai_handicap`) | Lead slowdown (max% / start–peak m) | Trail boost (max% / start–peak m) | Tire wear |
| --- | --- | ---: | --- | ---: | --- | --- | --- |
| `0–2` | Sunday Cup (Races 1–3) | 3 | `0` (`GRIP`) | `90–95%` | `15–20%` / `20–60` to `30–60 m` | `15–20%` / `20–60` to `30–60 m` | Off |
| `3–5` | Clubman Cup (Races 1–3) | 3 | `0` (`GRIP`) | `95–96%` | `15%` / `30–60` to `30–70 m` | `15–20%` / `30–60` to `30–80 m` | Off |
| `6–8` | GT Cup (Races 1–3) | 3 | `0` (`GRIP`) | `95%` | `10%` / `50–100` to `60–100 m` | `10%` / `60–150` to `70–150 m` | Off |
| `9` | GT Cup Race 4 | 1 | **`2` (`SPEED_OFFSET`)** | `95%` | `10%` (`-10 km/h`) / `50–100 m` | `10%` (`+10 km/h`) / `70–150 m` | Off |
| `10–15` | GT World Cup (Races 1–6) | 6 | `0` (`GRIP`) | `100%` | `5%` / `70–150 m` | `10%` / `70–150 m` | Off |
| `16–20` | Tuned Cup (Races 1–5) | 5 | `0` (**disabled**) | `100%` | `0%` (none) | `0%` (none) | Off |
| `21–25` | Normal Cup (Races 1–5) | 5 | `0` (**disabled**) | `100%` | `0%` (none) | `0%` (none) | Off |
| `26–37` | Lightweight, FF, FR, 4WD Cups | 12 | `0` (`GRIP`) | `95–100%` | `10%` / `20–50` to `30–60 m` | `15–20%` / `20–50` to `40–100 m` | Off |
| `38–42` | Spot Races 1–5 | 5 | `0` (`GRIP`) | `95%` | `15–20%` / `20–50` to `30–60 m` | `20%` / `20–50` to `30–60 m` | Off |
| `43–45` | Mega Speed Cup (Races 1–3) | 3 | `0` (`GRIP`) | `100%` | `10%` / `100–200 m` | `10%` / `100–200 m` | Off |
| `46–60` | US vs. JP, UK vs. JP, UK vs. US | 15 | `0` (`GRIP`) | `95–100%` | `5%` / `50–100` to `70–150 m` | `10%` / `50–100` to `70–150 m` | Off |
| `61–63` | GV300, SSR11 All-Night I & II | 3 | `0` (**disabled**) | `100%` | `0%` (none) | `0%` (none) | **On** (JP 20% / West 30% max loss) |
| `64–71` | Arcade Easy (8 tracks) | 8 | `0` (`GRIP`) | `93–98%` | `25–30%` / `5–100 m` | `15%` / `5–100 m` | Off |
| `72–79` | Arcade Normal (8 tracks) | 8 | `0` (`GRIP`) | `95–100%` | `15–20%` / `5–100 m` | `15–17%` / `5–100 m` | Off |
| `80–87` | Arcade Hard (8 tracks) | 8 | `0` (`GRIP`) | `98–100%` | `10–20%` / `5–100 m` | `15–20%` / `5–100 m` | Off |

Totals across all 88 rows: `74` active Mode 0 rows, `13` zero-catch-up rows (Tuned Cup, Normal Cup, and the three Endurances), `0` Mode 1 (`AI_RUBBERBAND_SPEED_SCALE`) rows, and `1` Mode 2 (`AI_RUBBERBAND_SPEED_OFFSET`) row (GT Cup Race 4).

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/step_race_physics.c`, `step_race_physics()`, `src/GTMAIN/physics/car_update_time_step.c`, `ai_update_catchup()`, `car_update_time_step()`, `src/GTMAIN/ai/battle_update_catchup.c`, `ai_catchup_boost()`, `src/GTMAIN/ai/catchup_params_init.c`, `catchup_params_init()`, `src/GTMAIN/ai/course_line_follow.c`, `src/GTMAIN/cars/gtmain_car_table.c`, `g_gtmain_event_race_params_tbl`, `src/GTMAIN/race/race_param_index.c`, `current_race_param_index()`, `include/gt_race_manifests.h`, `GT_EVENT_RACE_PARAMS_DIFF_INIT`.

### Mode 0 catch-up distorts collision mass by 22.19%, and Western 2P Battle compounds boost to 1.500×

Because `CarPhys::mass` stores the Q12 catch-up timestep multiplier rather than the vehicle's actual mass (`CarCfg::mass`), `car_collision_resolve()` (`src/GTMAIN/physics/car_update_time_step.c`) feeds the catch-up scale straight into elastic momentum transfer:

```math
v1
impulse: J = floor((dot(n, m_A * v_A - m_B * v_B) << 12) / (m_A + m_B))
mass_ratio_default: R_def = frac(4096 + 409, 4096 - 409) = frac(4505, 3687)
mass_ratio_west_2p: m_2P_max = floor((4915 * 5120) / 4096) = 6143
```

Constructed numerical traces (evaluated from `ai_update_catchup()`, `battle_apply_catchup()`, and `car_collision_resolve()`):

- **Default `±10%` Mode 0 collision asymmetry:** Under default catch-up bounds (`g_gtmain_ai_lead_slowdown_max_q12 = 409`, `g_gtmain_ai_trail_boost_max_q12 = 409`, `base = 4096`), a leading AI car slowed to `mass = 3687` (`0.9001×`) colliding with a trailing AI car boosted to `mass = 4505` (`1.0999×`) suffers a `4505 / 3687 = 1.22186` (**22.19% heavier**) momentum bias in favor of the boosting chaser; against a neutral player (`4096`), a `+20%` boosted chaser (`4915`) carries 20.0% more collision weight than the player regardless of actual vehicle tonnage. On Arcade Easy (`-30%` lead slowdown -> `2868`, `+15%` trail boost -> `4710`), the mass ratio reaches `4710 / 2868 = 1.6423` (+64.23%).
- **2P Battle boost compounding in North America and Europe:** `set_catchup_boost_level()` (`src/GTMAIN/physics/car_aero_pose.c`) sets Weak boost to `+15%` over `20–100 m` (`max_q12 = 614`, `scale = 4710`) and Strong boost to `+20%` over `10–20 m` (`max_q12 = 819`, `scale = 4915`), disabled while in pit lane (`bit 4` of the car's pit/lap flags byte). In Japan, `battle_apply_catchup()` (`src/GTMAIN/ai/battle_apply_catchup.c`) assigns `car->mass = scale` (`1.200×` max). In North America and Europe (`GT_LOCALE_WEST`), it executes `car->mass = FMUL32(scale, g_gtmain_ai_handicap_global_scale)`: in Arcade 2P Battle (`START_GTOS`, `g_gtmain_ai_handicap_global_scale = 5120`), Strong boost compounds to `(4915 * 5120) >> 12 = 6143` (`6143 / 4096 = 1.4998×`, **1.500×** normal physics speed), giving the trailing player `car->dt = (6143 * 2184) / 4096 = 3275` (NTSC 30 Hz) or `3930` (PAL 25 Hz) while the leader runs at `1.250×` (`5120`).

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_update_time_step.c`, `car_collision_resolve()`, `src/GTMAIN/ai/battle_apply_catchup.c`, `battle_apply_catchup()`, `src/GTMAIN/ai/battle_update_catchup.c`, `battle_update_catchup()`, `src/GTMAIN/physics/car_aero_pose.c`, `set_catchup_boost_level()`.

## Proximity radar, spin-recovery state machine, and slipstream wake

### AI cars scan an eight-zone 20 m radar with shadow bleeds and recover from spins via a 60.03°/29.97° hysteresis FSM

Every physics step, `update_car_collisions()` calls `car_update_proximity(a, b)` (`src/GTMAIN/physics/car_proximity.c`) on each unordered active pair `(i, j)` sharing pit-lane status and passing an octant-norm bounding check (`dist <= 0x64000` = `100.0 m` and vertical overlap within `height + 5.0 m`). Within `dist <= 0x14000` (`20.0 m` in Q12 meters), each car populates an 8-element clearance array `car->lane_clear[0..7]` in local `(ax, ay)` coordinates (`2` = direct occupancy, `1` = diagonal shadow bleed):

- **Ahead (`ax > b_rear + a_front`):** right of half-widths sets zone `1 = 2`; left sets zone `2 = 2`; centered sets zone `0 = 2` and bleeds `1` into either zone `2` (`ay > 0`) or zone `1` (`ay <= 0`).
- **Behind (`ax < -(b_front + a_rear)`):** right sets zone `5 = 2`; left sets zone `6 = 2`; centered sets zone `7 = 2` and bleeds `1` into zone `6` (`ay > 0`) or zone `5` (`ay <= 0`).
- **Alongside (`-(b_front + a_rear) <= ax <= b_rear + a_front`):** right (`ay < 0`) sets zone `3 = 2` and bleeds `1` into zone `1` (`ax > 0`) or zone `5` (`ax <= 0`); left (`ay >= 0`) sets zone `4 = 2` and bleeds `1` into zone `2` (`ax > 0`) or zone `6` (`ax <= 0`).

For any AI-controlled car, `car_update_proximity()` also checks the forward corridor (`gap = ax - b_rear - a_front > 0`, `|ay| < a_width + b_width`) and classifies closing-rate risk into `car->lane_blocked`:

- `4096` (emergency block) if closing velocity `rvx < -40968` (`-10.002 m/s = -36.01 km/h`).
- `2048` (time-to-collision block) if `rvx < -1138` (`-1.00 km/h`) and time-to-collision `(gap << 12) / (-rvx) < 12288` (`< 3.0 s`).
- `1024` (close-tailgate block) if still `0` and `gap < 4096` (`< 1.0 m`).

Inside `ai_drive_race()` (`src/GTMAIN/ai/ai_drive_race.c`), once the initial start-grace timer expires, heading error `abs_angle = |angle_delta(atan2_long(-dx, dy), car->yaw)|` (in 12-bit binary turns, `4096 = 360°`) drives a three-state spin-recovery FSM (`car->ai_recovery_state`):

```mermaid
flowchart TD
    NORM["AI_RECOVER_NORMAL (0)\nForward racing drive"] -->|"abs_angle >= 683\n(60.03 deg)"| REV["AI_RECOVER_REVERSE (1)\nBrake if v >= 2277 (2.0 km/h)\nelse reverse gear"]
    REV -->|"abs_angle < 341 (29.97 deg)\nand fwd_speed >= 5691 (5.0 km/h)"| NORM
    REV -->|"abs_angle < 341 and fwd_speed < 5691\nOR rear wall hit (track_hit & 0xC)"| FWD["AI_RECOVER_FORWARD (2)\nLow-speed forward extraction"]
    FWD -->|"abs_angle < 341 (29.97 deg)\nand fwd_speed >= 5691 (5.0 km/h)"| NORM
    FWD -->|"front wall hit\n(track_hit & 0x3)"| REV
```

In 12-bit turns, entry threshold `683` equals `683 * 360 / 4096 = 60.03°`, exit threshold `341` equals `341 * 360 / 4096 = 29.97°`, and forward recovery speed `5691` Q12 m/s equals `5691 * 3.6 / 4096 = 5.002 km/h`. Wall-corner flags (`track_hit & 0xC` rear corners, `track_hit & 0x3` front corners) toggle the car cleanly between `AI_RECOVER_REVERSE` and `AI_RECOVER_FORWARD` to prevent an AI car from wedging permanently against a barrier.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_proximity.c`, `car_clear_proximity()`, `car_update_proximity()`, `src/GTMAIN/ai/ai_drive_race.c`, `ai_drive_race()`.

### Slipstream wakes require 100.02 km/h, linger four seconds, and strip 75% of both drag and wing downforce

Drafting is computed in two stages: spatial wake accumulation inside `car_update_proximity()` (`src/GTMAIN/physics/car_proximity.c`) and temporal envelope filtering inside `update_slipstream()` (`src/GTMAIN/physics/car_aero_pose.c`). A leader `b` casts a rectangular wake onto follower `a` when all four conditions hold:

1. Leader forward speed `spd = b->fwd_speed > 0x1BC88` (`113,800` Q12 m/s = `27.7832 m/s` = **`100.02 km/h`**).
2. Follower lies strictly behind the leader within a **1.0-second** longitudinal wake (`-spd < bx < 0`, e.g., `27.8 m` at `100 km/h` and `55.6 m` at `200 km/h`).
3. Follower lies laterally within the leader's full width (`-b_width < by < b_width`, where local variable `b_halfw` is loaded with `cb->width` — full car width, so the wake spans `±1.0 × width` around the leader's centerline).
4. Multiple leaders sum additively into `a->slipstream_in`, each contributing `((bx + spd) << 12) / spd` (`4096` immediately behind the bumper, tapering linearly to `0` at `-1.0 s`), clamped at `4096`.

`update_slipstream()` filters `slipstream_in` into `phys->slipstream` (`0..4096`) and scales dynamic pressure `q` before computing *both* aerodynamic drag and front/rear wing downforce:

```math
v1
build: delta_up = floor((slipstream_in * (dt >> 4)) / 4096)
decay: delta_down = -(dt >> 6)
aero_scale: k_aero = floor(((4096 - 1024) * (4096 - slipstream)) / 4096) + 1024
```

At full `slipstream_in = 4096`, `dt >> 4` advances `slipstream` at `4096` Q12 units per second (**1.0 s** rise time from `0` to `4096`). Once the follower leaves the wake (`slipstream_in == 0`), `dt >> 6` decays `slipstream` at only `1024` Q12 units per second — a **4.0 s linger** during which the driver can pull out to overtake while still carrying reduced drag. Because `g_gtmain_slipstream_min_drag_q12 = (2 << 12) / 8 = 1024` (`0.25`) scales `q` *before* `drag_force`, `downforce_f`, and `downforce_r` are evaluated in `update_car_physics()`, full slipstream reduces **both aerodynamic drag and front/rear wing downforce by 75%** — causing high-downforce racing-modified cars to lose three-quarters of their aero cornering grip when tucked closely behind another car through fast sweepers.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_proximity.c`, `car_update_proximity()`, `src/GTMAIN/physics/car_aero_pose.c`, `update_car_physics()`, `src/GTMAIN/physics/tire_slip_physics.c`, `drag_setup`, `g_gtmain_slipstream_min_drag_q12`.

## Surface materials and body-sheen extinction

### Eight surface IDs scale grip, drag, and rumble while body sheen decays linearly over 150.0 km

`physics_unpack_constants()` (`src/GTMAIN/physics/tire_slip_physics.c`) unpacks three 8-entry byte tables from `drag_setup` into Q12 physics multipliers (`g_gtmain_surface_grip_scale_q12`, `g_gtmain_surface_drag_scale_q12`, and `surface_ripple_scale`), while `car_update_feedback()` (`src/GTMAIN/physics/car_collision.c`) and `car_count_offtrack_wheels()` (`src/GTMAIN/race/race_progress.c`) branch on the same `0..7` surface code:

| Surface ID | Role | Grip% -> Q12 (`surface_grip_pct`) | Drag tenths -> Q12 (`surface_drag_tenths`) | Ripple% -> Q12 (`surface_ripple_pct`) | Tire wear (`car_update_tire_wear()`) | Off-track (`surface >= 2`) & dust |
| ---: | --- | --- | --- | --- | --- | --- |
| `0` | Asphalt / road | `100%` (`4,096`) | `0.1` (`409`) | `0%` (`0`) | Active | Legal; tire smoke only |
| `1` | Curb / rumble strip | `90%` (`3,686`) | `0.2` (`819`) | `0%` (`0`) | Inactive | Legal; front-wheel curb rumble |
| `2` | Hard off-track / shoulder | `80%` (`3,276`) | `12.8` (`52,428`) | `50%` (`2,048`) | Inactive | Off-track; dust + `8×` dirt |
| `3` | Grass / verge | `80%` (`3,276`) | `25.5` (`104,448`) | `50%` (`2,048`) | Inactive | Off-track; dust + `8×` dirt |
| `4` | Deep gravel / sand trap | `80%` (`3,276`) | `25.5` (`104,448`) | `100%` (`4,096`) | Inactive | Off-track; dust + `8×` dirt |
| `5` | Rough dirt / turf | `80%` (`3,276`) | `12.8` (`52,428`) | `100%` (`4,096`) | Inactive | Off-track; dust + `8×` dirt |
| `6` | Smooth off-track / apron | `80%` (`3,276`) | `12.8` (`52,428`) | `0%` (`0`) | Inactive | Off-track; no dust branch |
| `7` | Pit-lane / concrete apron | `100%` (`4,096`) | `1.0` (`4,096`) | `0%` (`0`) | Inactive | Off-track if `>= 2`; clean |

Body sheen extinction uses a single accumulator `car->travel` updated every step at the end of `car_update_feedback()` (`src/GTMAIN/physics/car_collision.c`) and converted on session exit by `update_car_dirt_level()` (`src/GTMAIN/cars/car_dirt_level.c`):

```math
v1
travel_step: delta_travel = floor(((dust_sum * 8 + (abs(fwd_speed) >> 10)) * dt) / 65536)
dirt_q12: wear_factor = min(floor((saved_odometer_dist * 4096) / 600000), 4096)
```

Because `fwd_speed` is Q12 m/s, `|fwd_speed| >> 10` equals `4 * v` in m/s; integrating over clean asphalt (`dust_sum = 0`) adds `4` units per meter traveled. Reaching the `600,000` saturation threshold therefore requires exactly `600,000 / 4 = 150,000 m` = **`150.0 km`** of clean tarmac driving, at which point `g_gtmain_car0_wear_factor` saturates at `4096` (minimum car-wash sheen). Driving off-track on surfaces `2–5` adds `8 * dust_sum` per second to the accumulator, dirtying the car several times faster per kilometer.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/tire_slip_physics.c`, `drag_setup`, `physics_unpack_constants()`, `g_gtmain_surface_grip_scale_q12`, `g_gtmain_surface_drag_scale_q12`, `surface_ripple_scale`, `src/GTMAIN/physics/car_collision.c`, `car_update_feedback()`, `src/GTMAIN/cars/car_dirt_level.c`, `update_car_dirt_level()`, `src/GTMAIN/race/race_progress.c`, `car_count_offtrack_wheels()`.

## Nine source-proven vehicle dynamics defects and edge cases

### `physics_unpack_constants()` reads two bytes past `assist_gains[4]` into `g_gtmain_ai_rank_pace_table[0] = 12805`

In `src/GTMAIN/physics/tire_slip_physics.c`, `drag_setup` ends with a 5-byte array `unsigned char assist_gains[5] = { 100, 5, 80, 80, 100 }` (total struct size `48 = 0x30` bytes), followed immediately in `.data` by `int g_gtmain_ai_rank_pace_table[7] = { 12805, 4096, 4096, 4096, 4096, 4096, 4096 }`. Yet `physics_unpack_constants()` indexes seven consecutive entries (`assist_gains[0..6]`):

```memory-map
v1
title "Out-of-bounds read from drag_setup.assist_gains[5..6] into g_gtmain_ai_rank_pace_table[0]"
region 0x0000..0x002B label="drag_setup: aero_density, rolling_drag, surface_* tables (43 B)" fill=white
region 0x002B..0x0030 label="drag_setup.assist_gains[0..4] = {100, 5, 80, 80, 100}" note="5 B" fill=light
region 0x0030..0x0032 label="OOB [5]=0x05 (5), [6]=0x32 (50) -> low 16b of 12805 (0x00003205)" note="2 B bleed" fill=hatch
region 0x0032..0x0034 label="High 16b of g_gtmain_ai_rank_pace_table[0] (0x0000)" note="2 B" fill=solid
region 0x0034..0x004C label="g_gtmain_ai_rank_pace_table[1..6] = {4096, ..., 4096}" note="24 B" fill=white
marker at=0x0030 label="assist_gains[5] reads byte 0 of 12805"
```

Because PlayStation MIPS is little-endian and 1-based race ranks `1..6` never read `g_gtmain_ai_rank_pace_table[0]`, element `0`'s constant `12805 = 0x00003205` supplies byte `0x05` (`5`) to `g_gtmain_steer_damper_gain_q12 = 5 << 12 = 0x5000` and byte `0x32` (`50`) to `g_gtmain_steer_return_gain_q12 = 50 << 12 = 0x32000` — matching their static `.data` initializers verbatim. Any relinking or reordering that separated `drag_setup` from `g_gtmain_ai_rank_pace_table` would corrupt digital steering damping and centering across the entire game.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/tire_slip_physics.c`, `drag_setup`, `g_gtmain_ai_rank_pace_table`, `physics_unpack_constants()`.

### Front tire wear, roll dampers, active AWD, wall friction, and longitudinal stopping each contain preserved code defects

Five further defects sit directly in the matched chassis, suspension, drivetrain, and collision loops across all three retail releases (with one regional sign reversal in wall friction):

1. **Front tire wear biases load with `rear_sprung_weight`:** In `car_update_tire_wear()` (`src/GTMAIN/physics/tire_slip_physics.c`), both the front axle loop (`i = 0..1`) and the rear axle loop (`i = 2..3`) execute `load = (load + cfg->rear_sprung_weight) / 3;` instead of using `cfg->front_sprung_weight` on front wheels. Nose-heavy FF and FR cars therefore under-heat front tires relative to their actual front static weight, while rear-heavy MR/RR cars over-heat front tires in Endurance races.
2. **Roll-damper torque uses pitch-inertia levers:** In `update_car_suspensions()` (`src/GTMAIN/physics/car_suspension.c`), roll spring acceleration multiplies left-minus-right spring forces by `cfg->roll_lever_inv_inertia_f` and `cfg->roll_lever_inv_inertia_r`, but the roll damper block immediately beneath multiplies left-minus-right damper forces by `cfg->pitch_lever_inv_inertia_f` and `cfg->pitch_lever_inv_inertia_r` (which use axle longitudinal arms and pitch inertia rather than half-track widths and roll inertia).
3. **Identical ATTESA active-AWD branches:** In `car_calc_drivetrain()` (`src/GTMAIN/physics/tire_slip_physics.c`), `case DRIVETRAIN_4WD_REAR` (Nissan ATTESA-style rear-biased active AWD) takes `lat = |car->lat_accel|` and branches on `if (lat > 0)`, yet both the `then` and `else` arms emit the exact same three statements (`axle[0].drive = FMUL(diff, torque); axle[1].drive = torque - axle[0].drive; car->axle_flags[0] = 4;`). Lateral acceleration has zero effect on the front/rear torque split.
4. **Japan-vs.-West wall-friction lateral sign flip:** Inside `tire_slip_physics.c`'s wall-contact friction pass, Japan executes `car->collision_lat_force += q;` whereas North America and Europe (`GT_LOCALE_WEST`) flip the sign to `car->collision_lat_force -= q;`, reversing the lateral component of wall scraping reaction between Japanese and Western releases.
5. **Dimensional `velocity * dt` bug when stopping in `car_integrate_longitudinal()`:** When braking or rolling resistance reverses `car->fwd_speed` across zero inside `car_integrate_longitudinal()` (`src/GTMAIN/physics/tire_slip_physics.c`), the branch that clamps `next = 0` updates `car->lon_accel += MUL_FX12(-car->fwd_speed, car->dt);` instead of `car->inv_dt`. Because `car->dt` is Q16 seconds (`2,184` at 30 Hz NTSC) while `car->inv_dt` is Q12 inverse seconds (`122,880`), the deceleration correction is `56.26×` too small at 30 Hz (`225.05×` at 60 Hz) and dimensionally meters rather than `m/s^2`, leaving residual `lon_accel` during the exact stop tick (masked on the following tick only when the low-speed rest clamp zeroes `lon_accel` once `|fwd_speed| < 1138`).

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/tire_slip_physics.c`, `car_update_tire_wear()`, `car_calc_drivetrain()`, `car_integrate_longitudinal()`, `src/GTMAIN/physics/car_suspension.c`, `update_car_suspensions()`.

### Analog pedals enforce a 12.5% floor, dual-shaft turbos share 500 RPM limiter hysteresis, AT upshifts hold during wheelspin, and hidden ABS/TCS stay active

Four player-control and powertrain rules govern every driven car even though none are documented in-game:

1. **12.5% analog pedal floor:** In `car_apply_player_input()` (`src/GTMAIN/physics/car_update_time_step.c`), any non-zero analog throttle or brake input (`input->flags & 2` or `& 4`) is rescaled by `(pedal * 3584) / 4096 + 512`. Because `512 / 4096 = 1/8 = 12.5%`, feathered DualShock or neGcon inputs cannot command throttle or brake levels in `(0%, 12.5%)` — the smallest non-zero stick deflection jumps straight to 12.5%.
2. **Dual-shaft turbo lag and 500 RPM rev-limiter hysteresis:** `car_engine_torque()` (`src/GTMAIN/physics/car_engine_torque.c`) integrates two independent spool shafts (`car->spool[0..1]`) toward `FMUL32(car->boost_ratio, car->rpm)` at per-stage lag rates `cfg->turbo_spool_rate[i]`, latches a blow-off valve pulse (`car->blowoff_state`) when `car->throttle < 2048` (50%) and re-arms only above `3072` (75%), and triggers fuel cut (`-car->engine_brake_torque`) once `car->rpm >= cfg->rev_limit`, keeping fuel cut latched until `car->rpm < cfg->rev_limit - 500`.
3. **Automatic-transmission wheelspin hold, chassis-speed emergency bypass, and Europe-only `hold_shift` lock:** Inside `car_build_tire_curves()` (`src/GTMAIN/physics/car_speed_limit.c`), longitudinal drive slip is encoded **negative** (`axis[j] = (-x0[i] * 4096) / 255`, so `drive_peak_slip_f <= 0` and `drive_peak_slip_r <= 0`) whereas brake slip is encoded **positive** (`axis[j] = (x1[i] << 12) / 255`). Consequently, in `auto_shift()` (`src/GTMAIN/physics/car_engine_torque.c`), once `car->rpm > up_rpm`, the upshift gate `peak < car->w[i].slip` (`|drive_slip| < |drive_peak_slip|`) **holds the current gear during wheelspin** (`slip <= drive_peak_slip`) and upshifts only when at least one grounded driven wheel hooks up below peak slip. The emergency overspeed bypass directly above (`top_speed < car->fwd_speed`, computed from `rev_limit + 1000` RPM) compares against **`car->fwd_speed`** (chassis road speed, not wheel RPM), so stationary burnouts can never force an upshift. Furthermore, **only Europe (`#if GT_LOCALE_EU`)** honors `if (hold_shift != 0) return -1;` inside `auto_shift()`, allowing European automatic-transmission players to hold the shift button to lock the current gear (Japan and North America compile the parameter out via `(void)hold_shift;`).
4. **Hidden default ABS and 2WD-only TCS active in Reverse:** `race_setup_defaults` (`src/GTMAIN/race/gtmain_race_setup.c`) enables both `abs = 1` and `tcs = 1` for both players with no menu toggle. `car_apply_abs()` (`src/GTMAIN/ai/course_line_follow.c`) pulls back front and rear brake pressure proportionally above `brake_peak_slip_f`/`r` (`scale = 0.80 - (best - peak) * abs_gain`), where `car_build_physics_params()` (`src/GTMAIN/physics/car_physics_reset.c`) sets default `abs_gain = (70 << 12) / 10` (`7.0`) and a fitted Brake Balance Controller changes it to `((160 - setting) << 12) / 10`. Meanwhile `car_update_player_controls()` (`src/GTMAIN/physics/car_update_time_step.c`) calls `car_apply_tcs(car)` whenever `car->gear == 0 || controls[car_idx].tcs != 0` — forcing TCS on in Reverse — while `car_apply_tcs()` immediately returns early for all three 4WD drivetrains (`mode == 2, 3, 4`), leaving TCS active exclusively on 2WD cars (`FF` and `FR`/`MR`/`RR`) above half of `max_shift_rpm` with the clutch engaged.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_update_time_step.c`, `car_apply_player_input()`, `car_update_player_controls()`, `src/GTMAIN/physics/car_engine_torque.c`, `car_engine_torque()`, `car_select_gear()`, `src/GTMAIN/physics/car_speed_limit.c`, `car_build_tire_curves()`, `src/GTMAIN/ai/course_line_follow.c`, `car_apply_abs()`, `car_apply_tcs()`, `src/GTMAIN/physics/car_physics_reset.c`, `car_build_physics_params()`, `src/GTMAIN/race/gtmain_race_setup.c`, `race_setup_defaults`.
