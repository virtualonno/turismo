# Race flow, AI, rubber-banding, timing, and replay compression

`GTMAIN.EXE` dispatches seven race modes (`include/race/game_mode.h`: Arcade 0, Time Trial 1, 2P Battle 2, Championship 3, License Test 4, Special Event 5, Hi-Fi 6, plus `-1` for save/load), ticks separate NTSC 1/3 ms and PAL 1 ms race clocks, drives AI cornering and per-car catch-up timestep warping, selects the next executable on exit, and compresses controller inputs into delta-masked RLE replay streams.

## Session dispatch and post-race routing

`run_session` (`src/GTMAIN/race/gt_mode_session.c`) reads the launch kind (`include/race/start_kind.h`) from `g_gtmain_session_settings[0]` while `g_gtmain_session_settings[1]` selects the race mode:

- `START_GTOS` (1) runs `run_arcade_session`, defaulting `next_exe` to `"gtos.exe"`.
- `START_GTMENU` (2) runs `run_gt_mode_session`, setting `next_exe = "gtmenu.exe"`.
- `START_REPLAY` (3), and `START_DEMO` (4) in US/EU (which sets `demo_replay = 1`), run `run_replay_session` and return to `"gtos.exe"`.

Two conditions override `next_exe` to `"gtend.exe"`: winning an Arcade race on Normal so `all_arcade_tracks_cleared_normal()` transitions from 0 to nonzero (`src/GTMAIN/race/arcade_finish.c`), or finishing 1st (`place == 0`) in the fourth championship tier (`g_gtmain_active_series_or_license_class == 3`) with the prerequisite cups cleared (`(state->best.word & 0xFFFFFF) == 0x10101`, `src/GTMAIN/race/gt_event_record.c`).

Each frame, `race_update` (`src/GTMAIN/replay/replay_header_init.c`) polls controllers (`update_player_pads`), services pause or license overlays (calling `stop_all_pad_vibration` when paused), updates audio, and while unpaused steps `tick_start_countdown` -> `race_finish_update` -> `update_smoke_particles` -> `update_race_cars` -> `update_race_timers` -> `camera_update` (plus second camera and `update_split_mode` in 2P Battle) -> `race_hud_overlay_update`. On race completion, `race_finish` (`src/GTMAIN/race/race_finish.c`) dispatches to `arcade_finish`, `time_attack_finish`, `battle_finish`, `championship_finish` (each followed by `play_finish_track`), or `special_event_finish`.

## Sub-tick timing, NTSC vs PAL clocks, and license tests

The race clock (`g_gtmain_race_clock_ticks`) is separate from each car's local catch-up physics `dt`: it advances only after `countdown == 0`. In Japan and North America (NTSC), `g_gtmain_race_clock_ticks` advances in 1/3 ms units (+50 per 60 Hz tick in mode 1, +100 per 30 Hz tick in modes 0 and 2), divides `(ticks + interp) / 3` when recording millisecond timestamps, and uses empty sentinel `0x405F7DFD` (`3 × 99:59:59.999`). In Europe (`GT_VIDEO_PAL`), it counts directly in integer milliseconds (+20 / `0x14` per 50 Hz tick in mode 1, +40 / `0x28` per 25 Hz tick in modes 0 and 2) with sentinel `0x157529FF` (`99:59:59.999`).

Whenever a car crosses a speed-test distance checkpoint (`distance_checkpoints[5] = {50, 100, 200, 400, 1000}` m in `src/GTMAIN/results/race_timing.c`), a course `gap_points[]` split, or the start/finish line, `car_update_lap_and_splits()` (`src/GTMAIN/race/race_progress.c`) linearly interpolates the crossing timestamp inside the tick as `((crossing_pos - prev_pos) * frame_ticks) / (cur_pos - prev_pos)`. Crossing the start/finish line in reverse sets reverse-crossing bit `0x02` in `car->flags_3a`, suppressing split and lap credit and decrementing effective lap count in `race_standings_update()` (`src/GTMAIN/physics/car_update_time_step.c`, an insertion sort over `g_gtmain_cars_by_rank[6]`) until crossed forward again; lap count saturates at 10,000.

License tests (`RaceCtrl` at `g_gtmain_race_ctrl_state`, `src/GTMAIN/race_ctrl.h`, `src/GTMAIN/race/race_progress.c`) share two global abort rules (`race_ctrl_abort`): all four wheels off-track (`car_count_offtrack_wheels == 4`, code 4) or a wall impact exceeding `0x400` (`car->impact > 1024`, code 5). Four sub-modes govern completion:

1. Mode 1 (acceleration and braking): checks `car_corner_course_span` so the rear-most corner clears `target`, the front-most corner stays short of `limit` (overshoot aborts with code 3), speed drops below `0x472` (1,138 = 1.0 km/h) with 0 wheels off-track, and adds sub-tick stopping bonus `(speed * frame_ticks) / 0x472`.
2. Mode 2 (single sector): completes on sector 1, recording best split time.
3. Mode 3 (full lap): completes when `lap > target`, recording best lap time.
4. Mode 4 (oval / multi-lap): tracks `oval_track_distance` (lap length `0x7C0000`) and records cumulative time at `lap == target`.

## AI driving, overtaking, and catch-up scaling

For each circular-arc corner (`CourseLineWaypoint.segment_type == COURSE_LINE_SEG_CORNER`, value `1` in `src/GTMAIN/course_line.h`), `course_line_check_braking()` (`src/GTMAIN/ai/course_line_follow.c`) computes target cornering speed from `sqrt(r * grip / (1 ± sin(bank)))` using probed road banking and live 4-wheel tire-wear grip, clamped between 20 km/h (22,760) and top speed. Braking starts when `(wp_pos - cur_dist) >> 4 <= (v^2 - v_target^2) / (2 * a_decel)`.

`ai_drive_race()` (`src/GTMAIN/ai/ai_drive_race.c`) holds steering straight for `START_GRACE_TIME` at race start (6,000 ticks at 3,000 Hz in Japan/US and 2,000 ticks at 1,000 Hz in Europe, both 2.0 seconds). Thereafter it computes curvature yaw-rate demand `yaw_req = (cross(vel_dir, lookahead) * speed / dist^2) * 1304`, steers proportionally to `yaw_req - yaw_rate` plus front slip-angle feedforward `car->slip_angle[0]`, and lifts throttle (up to `-50%` on RWD cars) when counter-steering or saturating `max_steer`. A 3-state spin/wall recovery state machine (`car->ai_recovery_state`) enters reverse recovery if heading error reaches `>= 60°` (683) and exits once aligned within `30°` (341) and moving `>= 5 km/h`. Using the 8-zone proximity radar (`car->lane_clear[8]`) and closing-rate blocking (`car->lane_blocked`) from `car_update_proximity()` (`src/GTMAIN/physics/car_proximity.c`), AI switches racing lines (`course_line_toward_1()`, `course_line_toward_2()`, `course_line_rejoin()`) to overtake or yield. Pit-lane AI targets 122 km/h (`0x21E54`) on pit approach, 102 km/h (`0x1C56C`) in pit lane, and 20 km/h (22,760) in the pit box.

Catch-up scaling alters each car's local physics timestep `car->dt = (scale * g_gtmain_phys_dt_fixed) / 4096` (with `inv_dt` scaling inversely):

- Single-player AI (`ai_update_catchup` in `src/GTMAIN/physics/car_update_time_step.c`, invoked from `src/GTMAIN/physics/step_race_physics.c`): compares each AI car against the adjacent car in standings toward the player across three modes in `g_gtmain_ai_rubberband_mode`: Mode 0 scales `car->mass` directly (default up to +10% trailing over 50–100 m, -10% leading over 10–50 m); Mode 1 scales AI target corner speed multiplicatively via `car->ai_speed_catchup`; Mode 2 adds a corner-speed offset into `car->ai_speed_catchup` (±100 km/h per ±1.0 scale).
- 2P Battle (`battle_apply_catchup` in `src/GTMAIN/ai/battle_apply_catchup.c`, `set_catchup_boost_level` in `src/GTMAIN/physics/car_aero_pose.c`): grants the trailing player up to +15% (Weak, over 20–100 m) or +20% (Strong, over 10–20 m), disabled in pit lane.
- Western `START_GTOS` 1.25× base scale (`src/GTMAIN/physics/car_init.c`, `set_catchup_base_scale.c`, `src/GTMAIN/physics/car_physics_reset.c`): under `GT_LOCALE_WEST`, `apply_game_mode_settings` calls `set_catchup_base_scale(125)` when `g_gtmain_session_settings[0] == 1` (`START_GTOS`), setting `g_gtmain_ai_handicap_global_scale = 5120` (1.25 in `Q12`) instead of 4096 (1.00). `car_reset`, `catchup_params_init`, and `battle_apply_catchup` propagate that base scale into cars' timestep multiplier while per-car catch-up still modulates around it.

## Replay input compression and storage

Replays store controller inputs rather than car coordinates: `CAR_CTRL_REPLAY` (5) and `CAR_CTRL_REPLAY_ONCE` (6) (`src/GTMAIN/car_physics.h`) re-simulate from initial state, race mode, and recorded inputs (sharing the codec format across regions does not make playback interchangeable across builds with differing physics or tick rates).

```bitfield
v1
word bits=8 endian=little title="InputStream RLE run header byte (src/GTMAIN/input/input_stream.c)"
field name="repeat[2:0]" bits=0..2 role=count
field name="pad_flags" bits=3..3 role=flag fill=light
field name="buttons" bits=4..4 role=flag fill=light
field name="steer" bits=5..5 role=flag fill=light
field name="pedals" bits=6..6 role=flag fill=light
field name="ext_rep (>=8)" bits=7..7 role=flag fill=solid
```

Each tick packs 4 bytes into `struct InputStream` (`src/GTMAIN/input_stream.h`): `pad_flags` (analog mode bits), low 8 `buttons`, signed 8-bit `steer`, and `pedals` (4-bit `throttle` in bits 0–3, 4-bit `brake` in bits 4–7). Identical consecutive ticks increment `stream->repeat`; when any of the 4 bytes changes, `input_stream_put_run` emits a 1-byte header (bits 0–2 hold `repeat & 7`; bits 3–6, masks `0x08`, `0x10`, `0x20`, `0x40`, flag which of `pad_flags`, `buttons`, `steer`, `pedals` follow; bit 7, `0x80`, flags an extended repeat when `repeat >= 8`), 0–4 changed payload bytes, and (if bit 7 is set) 1–4 big-endian prefix-coded bytes encoding `repeat >> 3`: `0xxxxxxx` (7-bit, `< 128`), `10xxxxxx xxxxxxxx` (14-bit, `< 16,384`), `110xxxxx ...` (21-bit, `< 2,097,152`), or `1110xxxx ...` (28-bit).

For example, an initial run lasting 9 identical ticks (`repeat = 8` additional ticks) with `pad_flags = 1`, `buttons = 0x10`, `steer = 0`, `throttle = 15`, and `brake = 0` (`pedals = 0x0F`) emits the 6 bytes `F8 01 10 00 0F 01`: `0xF8` (`0x78` all four fields present | `0x80` extended repeat | `0` low repeat bits), followed by the four state bytes `01 10 00 0F`, followed by `01` (`8 >> 3 = 1`). Later runs emit only changed fields, and `input_stream_play` restores the low button byte while keeping high button bits and reusing unflagged fields. `input_stream_put_run` sets `stream->ended = 1` after a completed write reaches `stream->offset >= 8184`.

`replay_header_set_edc` and `replay_header_verify_edc` (`src/GTMAIN/replay/replay_edc.c`) compute the 32-bit EDC over the `0x1780`-byte (6,016 B) replay header with `+0x1708` zeroed during hashing (covering the header, not necessarily trailing payload frames). `mc_select_replay_blocks` lets the player choose `2..max_blocks` Memory Card blocks, yielding `(blocks << 6) - 47` 128-byte payload frames. `replay_list_draw` (`src/GTMAIN/replay/replay_list_build.c`, `src/GTOS/replay/replay_list_build.c`) renders the replay catalog with neGcon button prompts when `(raw_pad[1] & 0xF0) == 0x20` and shifts the usage bar down 4 pixels (`y + 190` vs `y + 186`) in Western releases.

Deep dives on sibling race subsystems live in [ai-and-racing-lines.md](ai-and-racing-lines.md) (lookahead, proximity radar, and catch-up), [camera-and-hud.md](camera-and-hud.md) (cameras, mirror, and HUD), [arcade-and-simulation-progression.md](arcade-and-simulation-progression.md) (unlocks, licenses, and championships), [regional-and-pal-timing.md](regional-and-pal-timing.md) (NTSC vs PAL clocks), and [../findings/rng-and-prize-cars.md](../findings/rng-and-prize-cars.md) (PRNG, opponent generation, and prize draws).

Proof: `src/GTMAIN/race/gt_mode_session.c`, `src/GTMAIN/replay/replay_header_init.c`, `src/GTMAIN/race/race_finish.c`, `src/GTMAIN/race/arcade_finish.c`, `src/GTMAIN/race/gt_event_record.c`, `src/GTMAIN/race/race_progress.c`, `src/GTMAIN/ai/course_line_follow.c`, `src/GTMAIN/ai/ai_drive_race.c`, `src/GTMAIN/physics/car_update_time_step.c`, `src/GTMAIN/input/input_stream.c`, `src/GTMAIN/replay/replay_edc.c`, `src/GTMAIN/replay/replay_list_build.c`.
