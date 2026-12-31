# Race cameras, rear-view mirror, and HUD rendering

`GTMAIN` manages up to two active `RaceCamera` instances (`g_gtmain_p1_camera_state` and `+1` for Player 2 in 2P Battle), switching between driver chase/bumper cameras, countdown intro paths, license orbit cameras, and trackside `CameraEvent` replay directors. Alongside the main 3D viewport, it renders a live `110×32` rear-view mirror pass in bumper view and draws a procedural vector tachometer, four-wheel thermal-color tire indicator, minimap, split-time deltas, and regional status banners into `g_gtmain_ot_cur_prio2_hud`.

## Camera state machine

Each tick, `camera_update()` (`src/GTMAIN/camera/race_camera.c`) saves `cam->prev_pos = cam->pos`, clears `in_car` and `look_back`, dispatches on `cam->mode` (`CAMERA_MODE_COURSE` vs `CAMERA_MODE_CAR`), builds the camera view basis (`camera_build_view_rotation()`), and computes per-tick camera speed `cam->speed` for Doppler audio (`update_car_audio()`):

```mermaid
flowchart TD
    UPD["camera_update(cam): save prev_pos, clear in_car & look_back"]
    MODE{"cam->mode"}
    CRS["CAMERA_MODE_COURSE: camera_update_course() -> camera_event_find(lap, course_dist)"]
    EV{"CameraEvent found?"}
    TYPES["CAMERA_EVENT_PATH / FIXED / PRESET / ZOOM -> camera_place_*()"]
    CAR["CAMERA_MODE_CAR: camera_update_car()"]
    CMODE{"cam->car_mode"}
    DRV["CAMERA_CAR_MODE_DRIVER: camera_update_driver() -> chase/bumper view + look_back"]
    CNT["CAMERA_CAR_MODE_COUNTDOWN: camera_update_countdown() -> camera_update_start_intro()"]
    ORB["CAMERA_CAR_MODE_ORBIT: camera_orbit_car() (+16 yaw/tick, pitch -64, dist -0x58000, fov 214)"]
    VEL["camera_build_view_rotation() -> vector_subtract() -> vector_scale_to_short() -> cam->speed (< CAM_SPEED_LIMIT)"]

    UPD --> MODE
    MODE --> CRS --> EV
    EV -->|"Yes"| TYPES --> VEL
    EV -->|"No (fallback)"| CAR
    MODE --> CAR --> CMODE
    CMODE --> DRV --> VEL
    CMODE --> CNT --> VEL
    CMODE --> ORB --> VEL
```

### Trackside replay director (`camera_update_course()`, `camera_event_find()`)

In course camera mode (`src/GTMAIN/course/course_camera.c`, `src/GTMAIN/course/course_sectors.c`), `camera_event_find(lap, course_dist)` walks `g_gtmain_course_data_ptr->camera_events` (wrapping `lap = ((lap - 1) % mod) + 1` when `mod != 0`), handles start/finish wraparound (`end < start` adds `TrackNodes->length`), computes normalized `Q12` progress `g_gtmain_camera_event_frac_q12 = ((long long)dist * 0x1000) / end`, and dispatches across four event types: `CAMERA_EVENT_PATH`, `CAMERA_EVENT_FIXED`, `CAMERA_EVENT_PRESET`, and `CAMERA_EVENT_ZOOM`. If no trackside zone covers the car's `(lap, course_dist)`, it falls back cleanly to `camera_update_car()`.

### Chase/bumper cameras, intro timelines, and two preserved camera bugs

Inside `camera_update_driver()` and `camera_update_chase()` (`src/GTMAIN/camera/race_camera.c`), three regional behaviors and two retail bugs govern live gameplay:

1. **Two vs three chase views:** Japan sets `LAST_CHASE_VIEW = 1` (view 0 bumper, view 1 chase), steps `chase_view_cur` toward `chase_view` by `±1` per tick, and skips pitch/roll rotation on the bumper offset. North America and Europe raise `LAST_CHASE_VIEW = 2` (view 0 bumper, view 1 near chase, view 2 far chase), snap `chase_view_cur = chase_view` immediately, and rotate bumper offsets by `(ofs_pitch, ofs_roll)`. Pressing `0x200` cycles views; holding `0x100` sets `cam->look_back = 1`, adding `0x800` (180°) to yaw and negating bumper pitch/roll.
2. **Regional countdown intro paths:** `camera_update_countdown()` drops `car_mode` to `0` once `start_countdown_seconds < 2` and runs `camera_update_start_intro()`, interpolating keyframe offsets across `GT_INTRO_CAM_FRAMES_A_INIT` / `B_INIT`: `{78, 288}` / `{-1, 366}` in Japan, `{108, 336}` / `{-1, 443}` in North America, and `{90, 280}` / `{-1, 370}` in Europe (`include/gt_race_manifests.h`).
3. **Unreachable replay-angle branch (`camera_update_driver()`):** Line 391 evaluates `mode = (unsigned char)(buttons & 0x100);`. Truncating `0x100` into an 8-bit `unsigned char` always yields `0`, so `if (!mode)` is unconditionally true and the `else { camera_update_replay_angle((char *)cam); }` branch (which selects among the six `k_gtmain_replay_cam_presets[6]` car-mounted cameras in `camera_place_car_angle()`) is dead code across all three retail releases.
4. **Negative right-shift speed collapse (`camera_update()`):** When computing `cam->speed` at lines 601–606, `vector_scale_to_short()` returns a negative `shift` for slow camera movement, yet the `else` branch executes `len >>= shift;` without negating `shift` (matching `update_car_audio()`'s sibling bug in `src/GTMAIN/audio/race_audio_banks.c`). On MIPS R3000A, `srav` masks the shift modulo 32, collapsing slow camera velocities to `0` before the `len < CAM_SPEED_LIMIT` guard (`11605` NTSC / `13926` PAL).

### Car-mounted replay camera presets (`k_gtmain_replay_cam_presets[6]`)

`camera_place_car_angle()` (`src/GTMAIN/camera/race_camera.c`) defines six local car-attached camera presets (`CamPreset`), rotating each `ofs` into world space with `rotation_from_yxz()` and `rotate_vector_long()`:

| Preset index | Role | Yaw offset (`4096 = 360°`) | Pitch offset | Local offset `(x, y, z)` (`Q16` m) | Attitude handling |
| ---: | --- | ---: | ---: | --- | --- |
| `0` (`CAM_PRESET_CHASE`) | Standard chase/bumper | `0` | `0` | `(0, 0, 0)` | Delegates to `camera_update_chase()` with `in_car = 1` |
| `1` (`CAM_PRESET_FRONT_HOOD`) | Rearward hood view | `2048` (`180°`) | `-227` (`0xFF1D`) | `(0, 0x20000, 0x50000)` | Zeroes car pitch & roll |
| `2` (`CAM_PRESET_REAR_LEFT`) | Rear-left fender | `125` (`+11.0°`) | `0` | `(-0x20000, 0x10000, -0x50000)` | Zeroes car pitch & roll |
| `3` (`CAM_PRESET_REAR_RIGHT`) | Rear-right fender | `-125` (`0xFF83`) | `0` | `(0x20000, 0x10000, -0x50000)` | Zeroes car pitch & roll |
| `4` (`CAM_PRESET_LEFT_SIDE`) | Left wheel-well | `0` | `0` | `(-0x18000, 0x8000, 0)` | Zeroes `body_yaw_delta` (`yaw_add = 0`) |
| `5` (`CAM_PRESET_RIGHT_SIDE`) | Right wheel-well | `0` | `0` | `(0x18000, 0x8000, 0)` | Zeroes `body_yaw_delta` (`yaw_add = 0`) |

## Rear-view mirror pass

When driving in bumper view (`cam->in_car != 0`) with mirror enabled, `draw_race_viewport()` (`src/GTMAIN/race/race_frame_loop.c`) invokes `draw_rear_view_mirror()` to render a full secondary 3D scene into `g_gtmain_ot_cur_prio4_mirror` (4,194 OT slots):

- Builds a `110×32` (`0x6E × 0x20`) `MirrorCamera` viewport with center `(55, 16)`, projection distance `55` (`0x37`), and pitch `-32` (`-2.8°`), multiplied by `k_gtmain_z_flip_matrix` to mirror horizontally and look backward from local offset `(0, 0x3333, 0x8000)` above and behind the camera origin.
- Programs GTE `H`, `OFX`, and `OFY`, emits a GPU draw-area scissor covering the mirror box (`x = 0x69..0xD6`, `y = buf_y + 14..buf_y + 0x2D`), and draws `draw_sky_backdrop()`, `draw_course_blocks(..., 1)` (using each block's mirror bounding box `box[1]`), `draw_mirror_cars()` (forcing LOD 2 and capping distance at `<= 0x95FFFF`), and two nested frame borders (`draw_rect_outline()`).

## Procedural HUD, tachometer, tire thermal colors, and minimap

`draw_race_overlay()` (`src/GTMAIN/race/race_frame_loop.c`) checks `g_gtmain_p1_camera_hud_hide` (indexed by stride `276` = `256 + 16 + 4` bytes per player) to run either `draw_mode_race_hud()` or `draw_replay_start_captions()`, followed by `draw_pause_menu()`. In `SPLIT_SHARED` 2P Battle, Japan passes `scenario->entry->value` to `draw_race_overlay()`, whereas North America and Europe pass literal `0`.

- **Procedural vector tachometer (`src/GTMAIN/hud/hud_tacho_quad.c`, `hud_meter.c`, `meter_point_rotate.c`):** `init_tachometer()` rounds `max_rpm` up to the next 1,000 (`thousands = (mr + 999) / 1000`), sets `num_ticks = thousands * 4 - 1` (250 RPM per tick), and sets `redline_idx = redline_rpm / 250`. Every tick vertex and needle corner rotates through `rotate_meter_point()` (`angle = rpm * 2298 / max_rpm_round + 1399`, using `gt_cos_tbl`/`gt_sin_tbl` with `+ 576 >> 4` rounding). `draw_tachometer_dial()` emits `0x03000000` white/gray tick lines, `0x05000000` black/red (`0x28000000` vs `0x28000080`) arc quads past `graph->split`, and numeric `RACE_FONT_6` labels every 1,000 RPM (`i / 4`). `draw_meter()` emits an 8-word Gouraud needle quad (`0x08000000`), `RACE_FONT_12` speed (`"km/h"` or `"mph"` via `speedUnit` in West), and `draw_gear()` (dimming amber `0x4080` to `0x2040` whenever `clutch_state != 1`).
- **Four-wheel tire temperature colors (`src/GTMAIN/physics/tire_temperature_color.c`):** `draw_wheel_icon()` draws four `2×6` rectangles over the `16×26` wheel-icon TIM sprite (`load_wheel_icon_tim()`), mapping each wheel's `temperature_index` through `tire_temperature_color()` (`scaled = temperature << 2`):
  - `scaled < -255`: black (`0x000000`).
  - `-255 <= scaled < 0` (cold): blue-to-green gradient (`G = scaled + 255`, `B = -scaled`).
  - `0 <= scaled < 256` (optimal to warm): green-to-yellow gradient (`R = scaled`, `G = 255`).
  - `scaled >= 256` (overheated): yellow-to-red gradient (`R = 255`, `G = (scaled & 0xFC) ^ 0xFF`).
- **Minimap, split deltas, and regional banners (`src/GTMAIN/results/race_result_headings.c`):** `draw_course_map()` scales each active car's world `(x, z)` by `((pos >> 16) * 163) >> 12` to plot outlined dots (player 0 in red `0x0000FF`). `draw_split_time_delta()` renders green (`0x8000`) for `-` ahead and yellow (`0x8080`) for `+` behind, flipping sign and color for Player 2 at `y = 190` in split-screen. `draw_race_status_banner()` draws `"WRONG WAY"`, `"FINAL LAP"`, `"CAUTION"`, `"PIT IN"`, and `"PIT OUT"`; under `GT_LOCALE_WEST`, it returns early if `g_gtmain_finish_phase != 0` and calls `hide_lap_checkpoint_time()` so banners never collide with split times.

For 3D course, car, and flare packet rendering underneath the HUD, see [mesh-rendering.md](mesh-rendering.md) and [gte-and-gpu-pipeline.md](gte-and-gpu-pipeline.md).

Proof: `src/GTMAIN/camera/race_camera.c` (`camera_update`, `camera_update_driver`, `camera_update_chase`, `camera_place_car_angle`), `src/GTMAIN/course/course_camera.c` (`camera_update_course`), `src/GTMAIN/course/course_sectors.c` (`camera_event_find`), `src/GTMAIN/race/race_frame_loop.c` (`draw_rear_view_mirror`, `draw_race_overlay`), `src/GTMAIN/hud/hud_meter.c` (`draw_meter`), `src/GTMAIN/physics/tire_temperature_color.c` (`tire_temperature_color`), `src/GTMAIN/results/race_result_headings.c` (`draw_course_map`, `draw_race_status_banner`).
