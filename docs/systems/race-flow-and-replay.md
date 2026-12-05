# Race Flow, AI, Rubber-Banding, Timing, and Replay Compression

**Question answered:** How does `GTMAIN` dispatch the seven race modes, advance its regional race clocks, drive AI overtaking and catch-up scaling, and compress controller inputs into replay streams?  
**Inputs:** `g_gtmain_session_settings[0..1]` (start kind and race mode), per-tick player/AI controls, track progress, and `struct InputStream` buffers.  
**Observable result:** Mode-specific race/license outcomes, next-executable selection (`gtos.exe` / `gtmenu.exe` / `gtend.exe`), and EDC-protected replay streams.

`GTMAIN.EXE` orchestrates seven **race modes** (`include/game_mode.h`: Arcade `0`, Time Trial `1`, 2P Battle `2`, Championship `3`, License Test `4`, Special Event `5`, Hi-Fi `6`; `game_mode.h` also defines `-1` for save/load), sub-tick lap/split timing, AI driving and catch-up scaling, post-race executable dispatch, and delta-masked RLE replays.

## Session Dispatch and Post-Race Routing (`session.c`, `replay_times_commit.c`, `race_finish.c`, `arcade_finish.c`, `race_prize_award.c`)

- **Entry & default exit (`run_session`, `src/GTMAIN/gt_mode_session.c`):** Reads launch kind (`include/start_kind.h`) from `g_gtmain_session_settings[0]` (while `g_gtmain_session_settings[1]` selects the race mode):
  - `START_GTOS (1)` → `run_arcade_session()`, default `next_exe = "gtos.exe"`.
  - `START_GTMENU (2)` → `run_gt_mode_session()`, sets `next_exe = "gtmenu.exe"`.
  - `START_REPLAY (3)` (and `START_DEMO (4)` in US/EU, setting `demo_replay = 1`) → `run_replay_session()`, returns to `"gtos.exe"`.
- **Ending triggers (`"gtend.exe"`):**
  - **Arcade Mode (`src/GTMAIN/arcade_finish.c`):** Winning on Normal so that `all_arcade_tracks_cleared_normal()` transitions from `0` to nonzero switches `next_exe` to `"gtend.exe"`.
  - **GT Mode (`race_prize_award.c`):** Winning the fourth championship tier (`g_gtmain_active_series_or_license_class == 3`) in 1st place (`place == 0`) with the prerequisite cups won (`(state->best.word & 0xFFFFFF) == 0x10101`) sets `next_exe = "gtend.exe"`.
- **Per-tick race loop (`race_update`, `replay_times_commit.c`):** Polls pads (`update_player_pads`), runs pause or license overlay menus, updates audio, and while unpaused ticks `tick_start_countdown` → `race_finish_update` → `update_smoke_particles` → `update_race_cars` → `update_race_timers` → `camera_update` (plus second camera and `update_split_mode` in 2P Battle) → `race_hud_overlay_update`. Pausing calls `stop_all_pad_vibration()`.
- **Mode finish dispatch (`race_finish`, `race_finish.c`):** Routes completion to `arcade_finish`, `time_attack_finish`, `battle_finish`, `championship_finish` (each followed by `play_finish_track`), or `special_event_finish`.

## Sub-Tick Timing, NTSC vs PAL Clocks, and License Tests (`src/GTMAIN/race_progress.c`, `src/GTMAIN/lap_timing.c`, `src/GTMAIN/car_update_time_step.c`)

Keep the **race clock** separate from each car's **physics `dt` clock**: `g_gtmain_race_clock_ticks` advances only once the start countdown reaches zero (`countdown == 0`), whereas each car's local catch-up `dt` is an independent per-car simulation step.

- **NTSC `1/3 ms` clock vs PAL `1 ms` clock (`src/GTMAIN/race_progress.c`):**
  - **Japan & North America (NTSC):** In software time units, `g_gtmain_race_clock_ticks` advances in **`1/3 ms` ticks**: `+50` per 60 Hz tick (`frame_rate_mode == 1`) or `+100` per 30 Hz tick (`frame_rate_mode == 0` / `2`). Recorded millisecond timestamps divide `(ticks + interp) / 3`, and the empty sentinel is `0x405F7DFD` (`3 × 99:59:59.999`).
  - **Europe (`VERSION_EU`, `#ifdef REGION_PAL` in `src/GTMAIN/race_progress.c`):** Counts directly in **integer milliseconds**: `+20` (`0x14`) per 50 Hz tick (`g_gtmain_eu_fps_mode == 1`) or `+40` (`0x28`) per 25 Hz tick, with sentinel `0x157529FF` (`99:59:59.999`).
- **Sub-tick line-crossing interpolation (`car_update_lap_and_splits`, `src/GTMAIN/race_progress.c`):** Whenever a car crosses a speed-test distance checkpoint (`distance_checkpoints[5] = {50, 100, 200, 400, 1000}` m, `race_timing.c`), a course `gap_points[]` split, or the start/finish line, the crossing timestamp is linearly interpolated inside the tick by `((crossing_pos - prev_pos) * frame_ticks) / (cur_pos - prev_pos)`.
- **Anti-reverse lap guard & standings (`src/GTMAIN/race_progress.c`, `race_standings_update` in `src/GTMAIN/car_update_time_step.c`):** Crossing the start/finish line backwards sets `flags_3a |= 2`, suppressing split/lap credit and decrementing effective lap count in `race_standings_update` (insertion sort over `g_gtmain_cars_by_rank[6]`) until crossed forward again. Lap count saturates at `10,000`.
- **Four License Test modes (`RaceCtrl` at `g_gtmain_race_ctrl_state`, `race_ctrl.h`, `src/GTMAIN/race_progress.c`):**
  - Any license test aborts immediately (`race_ctrl_abort`) if **all 4 wheels leave the track** (`car_count_offtrack_wheels == 4`, code `4`) or a wall impact exceeds `0x400` (`car->impact > 1024`, code `5`).
  - **Mode 1 (Accel & Braking):** Uses `car_corner_course_span`: rear-most corner must pass `target`, front-most corner must not pass `limit` (overshoot aborts with code `3`), speed must drop below `0x472` (`1138` = `1.0 km/h`) with `0` wheels off-track, and adds sub-tick stopping-time `bonus = (speed * frame_ticks) / 0x472`.
  - **Mode 2 (Single sector):** Finishes on sector `1`, recording best split time.
  - **Mode 3 (Full lap):** Finishes when `lap > target`, recording best lap time.
  - **Mode 4 (Oval / multi-lap):** Tracks `oval_track_distance` (lap length `0x7C0000`) and records cumulative time at `lap == target`.

## AI Driving, Overtaking, and Catch-Up Scaling (`course_line_follow.c`, `ai_drive_race.c`, `catchup_params_init.c`, `car_update_time_step.c`, `car_init.c`)

- **Physics-based corner speed & braking (`course_line_check_braking`, `src/GTMAIN/course_line_follow.c`):** For every circular-arc corner (`CourseLineWaypoint.f00 == 1`), AI computes target cornering speed from `sqrt(r * grip / (1 ± sin(bank)))`, incorporating measured road banking and live 4-wheel tire-wear grip, clamped between `20 km/h` (`22760`) and top speed. Braking triggers when `(wp_pos - cur_dist) >> 4 <= (v^2 - v_target^2) / (2 * a_decel)`.
- **Pure-pursuit yaw steering & recovery (`ai_drive_race`, `src/GTMAIN/ai_drive_race.c`):**
  - Holds steering straight for `START_GRACE_TIME` at race start: **`6000` ticks** in Japan/US (`2.0 s` at `3000 Hz`), **`2000` ticks** in Europe (`2.0 s` at `1000 Hz` — identical 2-second duration).
  - Computes curvature yaw-rate demand `yaw_req = (cross(vel_dir, lookahead) * speed / dist^2) * 1304`, steers proportionally to `yaw_req - yaw_rate` plus slip-angle feedforward `car->f6cc`, and lifts throttle (up to `-50%` on RWD cars) when counter-steering or saturating `max_steer`.
  - Uses a 3-state spin/wall recovery FSM (**`car->ai_recovery_state`**, `ai_drive_race.c:194-218`: enters reverse recovery if heading error `>= 60°` (`683`), exits once aligned within `30°` (`341`) and moving `>= 5 km/h`).
  - Uses the 8-zone proximity radar and time-to-collision `threat` from `car_update_proximity` (`car_proximity.c`) to switch between racing lines (`course_line_toward_1` / `toward_2` / `rejoin`) when overtaking or yielding.
  - Enforces pit-lane AI speed targets of `122 km/h` (`0x21E54`) on pit approach, `102 km/h` (`0x1C56C`) in pit lane, and `20 km/h` (`22760`) in the pit box.
- **Per-car catch-up scaling (`src/GTMAIN/car_update_time_step.c`, `battle_apply_catchup.c`, `catchup_params_init.c`):**
  - Each car's local physics timestep scales by `car->mass / 4096` (`car->dt = (scale * g_gtmain_phys_dt_fixed) / 4096`, with `inv_dt` scaling inversely).
  - In single-player races (`step_race_physics.c`), `ai_update_catchup` measures each AI car against the **adjacent car in the standings toward the player** and supports three modes (`g_gtmain_ai_rubberband_mode`): **Mode 0** scales `car->mass` directly (default up to `+10%` boost over `50–100 m` trailing, `-10%` slowdown over `10–50 m` leading); **Mode 1** scales AI target corner speed multiplicatively via **`car->ai_speed_catchup`**; **Mode 2** writes a corner-speed offset into **`car->ai_speed_catchup`** (`±100 km/h` per `±1.0` scale).
  - In **2P Battle**, `battle_apply_catchup` scales the trailing player's timestep using `set_catchup_boost_level` (`src/GTMAIN/car_aero_pose.c`): Weak = up to `+15%` over `20–100 m`; Strong = up to `+20%` over `10–20 m` (disabled in pit lane).
- **Western start-kind 1 (`START_GTOS`) `1.25×` base multiplier (`src/GTMAIN/car_init.c`, `set_catchup_base_scale.c`, `src/GTMAIN/car_physics_reset.c`):**
  - Under `#if defined(VERSION_US) || defined(VERSION_EU)`, `apply_game_mode_settings` checks `g_gtmain_session_settings[0] == 1` (`START_GTOS`) and calls `set_catchup_base_scale(125)`, setting base multiplier `g_gtmain_ai_handicap_global_scale = 5120` (`1.25` in `Q12`) rather than `4096` (`1.00`).
  - `car_reset`, `catchup_params_init`, and `battle_apply_catchup` propagate that base multiplier into cars' timestep scale, while per-car catch-up logic can still modify an individual car's local scale relative to that base.

## Replay Input Compression and Storage (`src/GTMAIN/input_stream.c`, `src/GTMAIN/replay_edc.c`, `src/GTMAIN/replay_list_build.c`)

Replays do not record car coordinates; `CarSlot.ctrl_type` (`CAR_CTRL_REPLAY = 5`, `CAR_CTRL_REPLAY_ONCE = 6`, `car_physics.h`) **re-simulates from compatible initial state, modes, and recorded controller inputs** (equality of the input codec across regions does not by itself guarantee identical playback across different builds, RNG states, or tick schedules).

- **Delta-masked RLE codec (`struct InputStream`, `input_stream.h`, `src/GTMAIN/input_stream.c`):**
  - Each tick packs 4 bytes of controller state: `pad_flags` (analog mode bits), low 8 `buttons`, signed 8-bit `steer`, and `pedals` (4-bit `throttle` in low nibble `0..15`, 4-bit `brake` in high nibble `0..15`).
  - Identical consecutive ticks increment `stream->repeat`. Whenever any of the 4 bytes changes, `input_stream_put_run` (`src/GTMAIN/input_stream.c`) emits:
    1. **1-byte header:** bits `0..2` hold `repeat & 7`; bits `3..6` (`0x08`, `0x10`, `0x20`, `0x40`) flag which of `pad_flags`, `buttons`, `steer`, `pedals` follow; bit `7` (`0x80`) flags an extended repeat count (`repeat >= 8`).
    2. **0–4 payload bytes:** Only the fields flagged in bits `3..6`.
    3. **1–4 extended repeat bytes (if bit 7 set):** Big-endian prefix-coded `repeat >> 3`: `0xxxxxxx` (7-bit, `< 128`), `10xxxxxx xxxxxxxx` (14-bit, `< 16,384`), `110xxxxx ...` (21-bit, `< 2,097,152`), or `1110xxxx ...` (28-bit).
  - **Worked encoding/decoding example:** Suppose the first full-state run lasts **9 identical ticks** with `pad_flags = 1`, `buttons = 0x10`, `steer = 0`, `throttle = 15`, `brake = 0` (`pedals = 0x0F`, `repeat = 8` additional ticks). `input_stream_put_run` emits the 6 bytes **`F8 01 10 00 0F 01`**:
    - `0xF8` = `0x78` (all 4 fields present) | `0x80` (extended repeat) | `0` (`8 & 7`),
    - `01 10 00 0F` = the four changed state bytes,
    - `01` = high repeat part (`8 >> 3 = 1`, giving `1 × 8 + 0 = 8` additional ticks, 9 total).
    Subsequent runs emit only the fields that changed; `input_stream_play` restores the low button byte while keeping high button bits and reusing unflagged fields.
  - **End-of-buffer rule (`input_stream_put_run`, `src/GTMAIN/input_stream.c`):** The writer sets `stream->ended = 1` **after** a completed write reaches `stream->offset >= 8184` bytes (rather than truncating mid-run at an exact 8,184-byte hard length).
- **Memory-card replay integrity and block sizing (`src/GTMAIN/replay_edc.c`, `src/GTMAIN/replay_list_build.c`, `src/GTOS/replay_list_build.c`):**
  - `replay_header_set_edc` / `replay_header_verify_edc` compute a 32-bit EDC over the **`0x1780`-byte (`6,016` B) replay header** (zeroing the EDC field at `+0x1708` while computing; this checks the header, not necessarily all trailing input-stream payload frames).
  - `mc_select_replay_blocks` lets the user allocate `2..max_blocks` memory-card blocks, setting payload capacity to `(blocks << 6) - 47` 128-byte frames.
  - `replay_list_draw` (`src/GTMAIN/replay_list_build.c`, `src/GTOS/replay_list_build.c`) renders the scrollable replay catalogue (with localized prompts and neGcon-specific button hints when `(raw_pad[1] & 0xF0) == 0x20`), shifting the usage bar `4 px` lower (`y + 190` vs `y + 186`) in Western releases.
