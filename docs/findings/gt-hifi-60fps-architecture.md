---
schema: monograph.findings.v1
slug: gt-hifi-60fps-architecture
title: GT Hi-Fi 60/50 Hz architecture and budget cuts
kind: mechanics
status: evidenced
basis: [source, build-diff]
builds: [japan, usa, europe]
order: 40
---

# GT Hi-Fi 60/50 Hz architecture and budget cuts

Gran Turismo's hidden 60 Hz NTSC / 50 Hz PAL mode (Arcade Hi-Fi and GT Hi-Fi, `GAME_MODE_HIFI = 6`) achieves double-rate rendering without cutting framebuffer resolution, without adding Trial Mountain, and without altering a single polygon shader or GTE lighting pass. Every standard race already renders into a 320×240 progressive back buffer (`upper_buffer_rect = { 0, 0, 320, 240 }`, `lower_buffer_rect = { 0, 240, 320, 240 }` in `src/GTMAIN/race/race_buffers.c`), and zero geometry or shading routines branch on `frame_rate_mode`. Instead, the engine meets its halved 16.67 ms NTSC (20.00 ms PAL) frame budget through six concrete cuts: solo 1-car occupancy, double-blocked ghost cars, a disabled rear-view mirror pass (which nonetheless still allocates and clears 33,552 bytes of unused mirror ordering-table RAM), disabled tire-smoke billboards, three stripped night-course archives (`hifi_shortway`, `hifi_highway`, and `hifi_outbahn`), and rescaled VSync, physics timestep, stopwatch, Doppler, intro-camera, and replay parameters.

Three structural quirks emerge from the matched C sources across Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`): Arcade Hi-Fi and GT Hi-Fi sit behind two completely independent unlock gates that never share progress; Japan's GT Hi-Fi Records screen exposes six leaderboard slots (`QM_SECONDARY_RECORD_COUNT = 6`) repeating the three night courses twice whereas Western builds clamp the screen to three slots; and Western Arcade Hi-Fi inherits `apply_game_mode_settings()`'s `1.25×` Arcade timestep multiplier (`car->dt = 1365` in NTSC, `1637` in PAL) while the race stopwatch ticks at `1.00×`. On PAL hardware, Q16 truncation of `PHYS_DT_FULL = 1310` against the ideal `65536 / 50 = 1310.72` additionally introduces a deterministic `-32.96 ms/min` drift between simulated physics time and the 1 ms race clock.

All code paths, byte budgets, equations, and regional splits below are code-read from the matched sources across `src/GTOS/`, `src/GTMENU/`, `src/GTMAIN/`, and `include/`.

## Summary of findings

| Subject | Proven behavior | Scope |
| --- | --- | --- |
| Framebuffer resolution in Hi-Fi mode | Unchanged (`320×240` progressive); standard 30/25 Hz races already run at `320×240` (`blank_display()`, `video_set_mode()`). | All builds |
| Playable Hi-Fi course roster | Exactly three night courses (`hifi_shortway`, `hifi_highway`, `hifi_outbahn`); Trial Mountain (`mountain`) has no Hi-Fi entry in any table. | All builds |
| Render-shader branches on `frame_rate_mode` | Zero branches in sky, course, car-body, or GTE rendering; `frame_rate_mode` gates only VSync, `dt`, clock, Doppler, intro camera, mirror, smoke, ghost, and replay headers. | All builds |
| Arcade Hi-Fi vs. GT Hi-Fi unlock gates | Completely independent: Arcade Hi-Fi requires all 8×3 Hard clears (`>= 4`) in `arcade_hifi_unlocked()`; GT Hi-Fi requires `get_race_trophy(3) == 1` (GT World Cup). | All builds |
| GT Hi-Fi Records slot count | Japan binds `QM_SECONDARY_RECORD_COUNT = 6`, repeating the three `hifi_*` course names twice (`k_gtmain_hifi_course_name_table[0..5]`); West clamps `QM_SECONDARY_RECORD_COUNT = 3`. | JP vs. US, EU |
| Unused mirror ordering-table RAM | `init_race_display()` disables `g_gtmain_mirror_render_enable` when `frame_rate_mode < 2`, yet still registers `0x1062` words per buffer (`33,552` B across both buffers) for `g_gtmain_ot_node_prio4_mirror`. | All builds |
| PAL Hi-Fi Q16 physics-vs-clock drift | `PHYS_DT_FULL = 1310` (`19.9890 ms`) lags the `+20 ms` PAL clock by `-0.01099 ms/frame`, totaling `-32.96 ms/min` (`-14.65 ms/min` in NTSC). | EU (PAL) vs. JP, US (NTSC) |
| Western Arcade Hi-Fi `1.25×` speed anomaly | `apply_game_mode_settings()` sets `g_gtmain_ai_handicap_global_scale = 5120` whenever `SESSION_SETTINGS[0] == 1`, accelerating Arcade Hi-Fi `car->dt` to `1365` (NTSC) / `1637` (PAL) against a `1.00×` clock. | US, EU vs. JP |

## Dispelling three Hi-Fi mode myths

### Standard races already run at 320×240p, Trial Mountain has no Hi-Fi course, and zero render shaders inspect `frame_rate_mode`

Three widespread claims about Gran Turismo's 60 Hz mode contradict the retail binaries. First, Hi-Fi mode does not halve vertical or horizontal resolution to save GPU fillrate: `init_session()` (`src/GTMAIN/race/race_session.c`) configures `video_set_mode(GTOS_MENU_DISP_MODE)` once at session startup, and `blank_display()` (`src/GTMAIN/race/race_buffers.c`) clears two fixed `320×240` progressive VRAM buffers (`{ 0, 0, 320, 240 }` and `{ 0, 240, 320, 240 }`) identically for 6-car 30/25 Hz races and solo 60/50 Hz runs. Only `GTMENU` and `GTOS` menus run interlaced (`640×480` NTSC / `640×512` PAL); `GTMAIN` never changes display dimensions when `frame_rate_mode` switches from `2` to `1`.

Second, Trial Mountain has no hidden or unlockable Hi-Fi variant in any executable. Across all three programs that index Hi-Fi courses, the roster contains exclusively the three night tracks: Clubman Stage Route 5 (`hifi_shortway`), Special Stage Route 5 (`hifi_highway`), and Special Stage Route 11 (`hifi_outbahn`):

| Program | Course table symbol | Entries |
| --- | --- | --- |
| `GTOS` | `k_gtos_course_id_strs_hifi[4]` (`src/GTOS/course/course_movie_pause.c`, `src/GTOS/replay/replay_dir.c`) | `"hifi_shortway"`, `"hifi_highway"`, `"hifi_outbahn"`, `0` |
| `GTOS` | `g_gtos_course_movie_ids_hifi_west[4]` (`src/GTOS/arcade/gtos_arcade_tables_jp.c`, `src/GTOS/cars/draw_car_badge.c`) | `{ 3, 6, 8, 0 }` (preview movies for Clubman R5, SS R5, SS R11) |
| `GTMENU` | `g_gtmenu_hifi_course_cmd_table[3]` (`src/GTMENU/ui/menu_command_dispatch.c`) | Three HTML command slots (`COURSEH1`, `COURSEH2`, `COURSEH3`) passing `0..2` to `set_game_mode(GAME_MODE_HIFI, ...)` |
| `GTMAIN` | `k_gtmain_ranking_hifi_course_names[]` (`src/GTMAIN/menus/menu_stack_push.c`) | `"hifi_shortway"`, `"hifi_highway"`, `"hifi_outbahn"`, `0` |
| `GTMAIN` | `k_gtmain_hifi_course_name_table[7]` (`src/GTMAIN/race/gt_mode_session.c`) | `"hifi_shortway"`, `"hifi_highway"`, `"hifi_outbahn"`, `"hifi_shortway"`, `"hifi_highway"`, `"hifi_outbahn"`, `0` |

Third, an exhaustive audit of every reference to `frame_rate_mode` (and its linker alias `g_gtmain_fps_mode_alias`) across `src/GTMAIN/` proves zero render-shader or geometry-detail branches. Neither `draw_sky()`, `draw_course_blocks()`, `draw_course_objects()`, `draw_race_cars()`, nor any COP2/GTE transformation routine reads `frame_rate_mode`. Every reader in `GTMAIN` belongs to session setup, timing, audio Doppler, camera countdown scaling, or feature toggles:

| File | Routine | Exact `frame_rate_mode` check and effect |
| --- | --- | --- |
| `src/GTMAIN/race/race_session.c` | `init_session_state()` | Initializes `frame_rate_mode = 2` (30/25 Hz default). |
| `src/GTMAIN/race/arcade_session.c` | `run_arcade_session()` | `GAME_MODE_HIFI` sets `frame_rate_mode = 1` and rewrites `g_gtmain_session_settings[1] = 1` (`GAME_MODE_TIME_TRIAL`). |
| `src/GTMAIN/race/gt_mode_session.c` | `run_gt_mode_session()` | `GAME_MODE_HIFI` sets `frame_rate_mode = 1` and rewrites `SESSION->game_mode = GAME_MODE_TIME_TRIAL`. |
| `src/GTMAIN/race/gt_mode_session.c` | `run_replay_session()` | Restores `frame_rate_mode` from the saved replay header byte at `+0x815`. |
| `src/GTMAIN/replay/replay_header_init.c` | `init_replay_header()` | Records `frame_rate_mode` into the replay header byte at `+0x815`. |
| `src/GTMAIN/race/race_grid_init.c` | `init_race_state()` | `FPS_MODE_60` (`1`) selects `FPS_FULL` / `PHYS_DT_FULL`; also clears slot 1's active bit (`flag_bit = 0`) to suppress ghost cars. |
| `src/GTMAIN/race/race_frame_loop.c` | `run_race_loop()` | Calls `video_set_vsync_interval(frame_rate_mode)`, setting VSync wait interval to `1` VBlank instead of `2`. |
| `src/GTMAIN/race/race_buffers.c` | `init_race_display()` | Disables `g_gtmain_mirror_render_enable = 0` in `GAME_MODE_TIME_TRIAL` unless `frame_rate_mode >= 2`. |
| `src/GTMAIN/hud/race_cars_draw.inc` | `validate_ghost_replay()` | Zeroes the ghost replay header's car-count byte (`+0x822`) whenever `frame_rate_mode == 1`. |
| `src/GTMAIN/render/smoke_billboards.c` | `alloc_smoke_particle()` | Returns `0` immediately when `frame_rate_mode < 2`, preventing any smoke billboard allocation. |
| `src/GTMAIN/race/race_progress.c` | `race_clock_tick()`, `race_ctrl_check_car()`, split macros | Switches clock and sub-tick interpolation step from `+100`/`+40` to `+50`/`+20` when `frame_rate_mode == 1`. |
| `src/GTMAIN/camera/race_camera.c` | `camera_update_start_intro()` | Skips `frame <<= 1` when `frame_rate_mode == 1` so the 60/50 Hz intro camera runs at identical wall-clock duration. |
| `src/GTMAIN/audio/race_audio_banks.c` | `update_car_audio()` | Selects `DOPPLER_C_SOUND_1VBLANK` (`0x5AAA` NTSC / `0x6CCC` PAL) instead of `DOPPLER_C_SOUND_2VBLANK` (`0xB554` / `0xD998`) when `frame_rate_mode != 2`. |

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/race_buffers.c`, `init_race_display()`, `blank_display()`, `src/GTMAIN/race/race_session.c`, `init_session()`, `init_session_state()`, `src/GTMAIN/race/arcade_session.c`, `run_arcade_session()`, `src/GTMAIN/race/gt_mode_session.c`, `run_gt_mode_session()`, `run_replay_session()`, `src/GTMAIN/race/race_grid_init.c`, `init_race_state()`, `src/GTMAIN/hud/race_cars_draw.inc`, `validate_ghost_replay()`, `src/GTMAIN/render/smoke_billboards.c`, `alloc_smoke_particle()`, `src/GTMAIN/race/race_progress.c`, `race_clock_tick()`, `src/GTMAIN/camera/race_camera.c`, `camera_update_start_intro()`, `src/GTMAIN/audio/race_audio_banks.c`, `update_car_audio()`, `src/GTOS/course/course_movie_pause.c`, `k_gtos_course_id_strs_hifi`.

## Independent unlock paths and Japan's six-slot Hi-Fi leaderboard

### Arcade Hi-Fi and GT Hi-Fi check disjoint save fields, and Japan exposes six repeating GT Hi-Fi record slots

Unlocking 60/50 Hz mode in one half of Gran Turismo never unlocks it in the other. `GTOS` and `GTMENU` evaluate two completely separate persistent records inside `GtosSpuState`:

```mermaid
flowchart LR
    ARC["Arcade 8x3 clear matrix\n(g_gtmain_arcade_records_bss + 0x8FC)"] --> CHK_A{"arcade_hifi_unlocked()\nall 24 bytes >= 4?"}
    CHK_A -->|"Yes (Hard bit 2 set on all 8x3)"| UNL_A["GTOS unlocks Arcade Hi-Fi\n(START_GTOS + GAME_MODE_HIFI)"]
    CHK_A -->|"No"| LCK_A["Arcade Hi-Fi locked"]

    SIM["GT League trophies\n(g_gtmenu_cup_results[3])"] --> CHK_G{"get_race_trophy(3) == 1?\n(GT World Cup 1st place)"}
    CHK_G -->|"Yes"| UNL_G["GTMENU page_set_hifi_locked(0)\nopens GTF-HIFI.HTM (START_GTMENU)"]
    CHK_G -->|"No"| LCK_G["GTMENU page_set_hifi_locked(1)\nblocks GTF-HIFI.HTM"]
```

In Arcade Mode, winning a race in 1st place (`arcade_race_result()` in `src/GTMAIN/race/arcade_finish.c`) sets bit `1 << shift` (`1` Easy, `2` Normal, `4` Hard) in the 8-track × 3-class byte matrix at offset `+0x8FC` of `g_gtmain_arcade_records_bss`. Inside `GTOS`, `arcade_hifi_unlocked()` (`src/GTOS/arcade/arcade_bonus_makers.c`) scans all 8 rows (`course = 0..7`, stride 4 bytes) and all 3 class columns (`+0x8FC..+0x8FE`), returning `1` only when every one of the 24 bytes satisfies `flag >= 4` (Hard cleared in Classes A, B, and C on all 8 tracks). In `GTMAIN`, `all_arcade_tracks_cleared_hard()` runs the identical 8×3 check to detect the first transition on the finish screen.

In Simulation Mode, `GTMENU` ignores the Arcade matrix entirely. Both `open_menu_entry_page()` (`src/GTMENU/pages/open_menu_entry_page.c`) and `dispatch_race_command()` (`src/GTMENU/ui/menu_command_dispatch.c`) initialize `page_set_hifi_locked(1)`, query `get_race_trophy(3)` (`g_gtmenu_cup_results[3]`, GT World Cup best finish), and call `page_set_hifi_locked(0)` solely when `get_race_trophy(3) == 1`. While `g_gtmenu_hifi_mode_locked != 0`, `src/GTMENU/pages/page_init.c` intercepts navigation to `"GTF-HIFI.HTM"` and draws the locked overlay via `draw_hifi_overlay()`.

Japan and the West also diverge on how `GTMAIN` displays the GT Hi-Fi Records screen (`time_records_init()` and `draw_course_times()` in `src/GTMAIN/menus/quick_menu_update.c`). Inside `include/memcard/save_records.h`, the saved secondary leaderboard reserves six course slots (`RecordEntry hifi_records[6][2]`), matching the six non-null entries of `k_gtmain_hifi_course_name_table[7]` (`"hifi_shortway"`, `"hifi_highway"`, `"hifi_outbahn"` listed twice). In Japan (`include/gt_race_manifests.h`), `QM_SECONDARY_RECORD_COUNT` is `6`, so opening Records from GT Hi-Fi (`state->kind == 9`) exposes all six slots — slots `3..5` repeat the same three course names against three unreachable blank record slots that `g_gtmenu_hifi_course_cmd_table[3]` (`0..2`) can never launch. North America and Europe reduce `QM_SECONDARY_RECORD_COUNT` to `3`, hiding the three trailing duplicate slots while keeping the `hifi_records[6][2]` save layout unchanged for binary compatibility with `SaveRecords`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTOS/arcade/arcade_bonus_makers.c`, `arcade_hifi_unlocked()`, `src/GTMAIN/race/arcade_finish.c`, `arcade_race_result()`, `all_arcade_tracks_cleared_hard()`, `src/GTMENU/pages/open_menu_entry_page.c`, `src/GTMENU/pages/page_init.c`, `page_set_hifi_locked()`, `src/GTMENU/ui/menu_command_dispatch.c`, `src/GTMENU/save/save_state_access.c`, `get_race_trophy()`, `src/GTMAIN/menus/quick_menu_update.c`, `time_records_init()`, `draw_course_times()`, `src/GTMAIN/race/gt_mode_session.c`, `k_gtmain_hifi_course_name_table`, `include/gt_race_manifests.h`, `QM_SECONDARY_RECORD_COUNT`, `include/memcard/save_records.h`.

## Six engine budget cuts and the unused mirror ordering-table pool

### Hi-Fi mode reaches 60/50 Hz by cutting scene work while still allocating and clearing 33,552 bytes of unused mirror OT RAM

Doubling frame rate from 30 Hz to 60 Hz (NTSC) or 25 Hz to 50 Hz (PAL) halves both CPU physics/transform time and GPU rasterization time per frame. Rather than rewriting rendering shaders, `GAME_MODE_HIFI` eliminates six workloads across the session and per-frame pipeline:

1. **Solo single-car field:** Both `run_arcade_session()` and `run_gt_mode_session()` set `g_gtmain_configured_car_count = 1` and invoke `clear_opponent_lineup()`, removing five AI vehicles from GTE transformation, reflection mapping, five-pass physics, wall raycasting, and car-to-car collision sweeps.
2. **Double-blocked ghost vehicle:** Unlike standard Time Trial (`GAME_MODE_TIME_TRIAL`), neither `GAME_MODE_HIFI` handler calls `init_ghost_car_spec()`. Even if a ghost replay buffer survives in RAM, `validate_ghost_replay()` (`src/GTMAIN/hud/race_cars_draw.inc`) zeroes the replay header's car-count byte at `+0x822` whenever `frame_rate_mode == 1`, and `init_race_state()` (`src/GTMAIN/race/race_grid_init.c`) independently forces `flag_bit = 0` on car slot `1` whenever `g_gtmain_fps_mode_alias == FPS_MODE_60`.
3. **Disabled rear-view mirror pass with full OT retention:** Because both `GAME_MODE_HIFI` handlers rewrite the active event kind to `GAME_MODE_TIME_TRIAL` (`1`) while setting `frame_rate_mode = 1`, `init_race_display()` (`src/GTMAIN/race/race_buffers.c`) hits `case GAME_MODE_TIME_TRIAL: if (frame_rate_mode >= 2) break;` and falls through to `g_gtmain_mirror_render_enable = 0`. In `draw_race_viewport()` (`src/GTMAIN/race/race_frame_loop.c`), skipping `draw_rear_view_mirror()` saves an entire second 3D camera pass (`draw_sky_backdrop()`, `draw_course_blocks(..., 1)`, `draw_mirror_cars()`). However, `init_race_display()` unconditionally registers `g_gtmain_ot_node_prio4_mirror` with length `0x1062` (`4,194` 32-bit entries = `16,776` B per buffer) across both double-buffered ordering tables (`g_gtmain_race_ot_buf_0` and `g_gtmain_race_ot_buf_1`, `0x20C8` = `8,392` entries = `33,568` B per buffer). Thus `33,552` bytes — 49.98% of the `67,136`-byte dual ordering-table pool — stay permanently reserved and cleared every frame by `ot_begin_frame(0)` even though zero mirror primitives are ever linked in Hi-Fi mode.
4. **Disabled tire-smoke billboards:** `alloc_smoke_particle()` (`src/GTMAIN/render/smoke_billboards.c`) opens with `if (frame_rate_mode < 2) return 0;`, blocking all 128 particle slots from spawning translucent `POLY_FT4` smoke quads (`code = 0x2E`). `load_smoke_textures()` still unpacks the 612-byte TIM asset into VRAM at race start, and `update_smoke_particles()` / `draw_smoke_particles()` still scan the 4-word all-zero allocation bitmap each frame with zero primitives emitted.
5. **Stripped night-track archives (`hifi_*`):** Selecting `hifi_shortway`, `hifi_highway`, or `hifi_outbahn` loads dedicated course packages that omit daytime scenery, crowd grandstands, and high-overdraw trackside geometry while relying on dark night skies and specular lamp flares.
6. **VSync, timestep, clock, camera, and audio rescaling:** `video_set_vsync_interval(frame_rate_mode)` lowers `DispState::vsync` from `2` to `1` VBlank in `run_frame_loop()` (`src/GTMAIN/video/frame_loop.c`); `init_race_state()` selects `FPS_FULL` (`60` NTSC / `50` PAL) and `PHYS_DT_FULL` (`1092` / `1310`); `race_clock_tick()` halves per-tick clock increments (`+50` vs. `+100` in 1/3 ms NTSC units; `+20` vs. `+40` in 1 ms PAL units); `camera_update_start_intro()` drops its `frame <<= 1` doubling; `update_car_audio()` selects `DOPPLER_C_SOUND_1VBLANK`; and `init_replay_header()` / `run_replay_session()` round-trip `frame_rate_mode` through replay header byte `+0x815` so saved Hi-Fi replays play back at 60/50 Hz.

```memory-map
v1
title "GTMAIN double-buffered race ordering table pool (init_race_buffers / init_race_display, 67,136 B total)"
region 0x0000..0x0004 label="Buf 0 Prio 1 overlay (len 1)" note="4 B" fill=white
region 0x0004..0x000C label="Buf 0 Prio 2 HUD (len 2)" note="8 B" fill=white
region 0x000C..0x4194 label="Buf 0 Prio 4 mirror OT (len 0x1062, unused in Hi-Fi)" note="16,776 B" fill=hatch
region 0x4194..0x8314 label="Buf 0 Prio 5 world OT (len 0x1060)" note="16,768 B" fill=light
region 0x8314..0x8320 label="Buf 0 Prio 6 bg (len 2) + 4 B tail" note="12 B" fill=white
region 0x8320..0xC4B4 label="Buf 1 Prio 1/2 (12 B) + Prio 4 mirror OT (len 0x1062, unused in Hi-Fi)" note="16,788 B" fill=hatch
region 0xC4B4..0x10640 label="Buf 1 Prio 5 world OT (16,768 B) + Prio 6 bg + tail (12 B)" note="16,780 B" fill=light
marker at=0x8320 label="33,552 B total unused mirror OT (49.98% of pool)"
```

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/race_buffers.c`, `init_race_buffers()`, `init_race_display()`, `src/GTMAIN/race/race_frame_loop.c`, `draw_race_viewport()`, `draw_rear_view_mirror()`, `run_race_loop()`, `src/GTMAIN/video/frame_loop.c`, `run_frame_loop()`, `src/GTMAIN/video/video_set_vsync_interval.c`, `video_set_vsync_interval()`, `src/GTMAIN/hud/race_cars_draw.inc`, `validate_ghost_replay()`, `src/GTMAIN/race/race_grid_init.c`, `init_race_state()`, `src/GTMAIN/render/smoke_billboards.c`, `alloc_smoke_particle()`, `src/GTMAIN/replay/replay_header_init.c`, `init_replay_header()`, `src/GTMAIN/race/gt_mode_session.c`, `run_replay_session()`.

## Fixed-point clock drift and the Western Arcade Hi-Fi speed anomaly

All vehicle kinematics integrate against `CarPhys::dt` in Q16 seconds (`1 s = 65,536` units), scaled by `CarPhys::mass` in Q12 (`1.0 = 4,096` units) inside `car_update_time_step()` (`src/GTMAIN/physics/car_update_time_step.c`), while the race stopwatch integrates independently inside `race_clock_tick()` (`src/GTMAIN/race/race_progress.c`). Decoupling physics time from stopwatch time produces two measurable timing anomalies in Hi-Fi mode.

### Truncating `PHYS_DT_FULL` to Q16 introduces `-32.96 ms/min` of physics-vs-clock drift in PAL Hi-Fi

Ideal frame durations in Q16 seconds are non-integer for both 60 Hz NTSC (`65536 / 60 = 1092.2667`) and 50 Hz PAL (`65536 / 50 = 1310.72`). `include/region.h` truncates both toward zero (`PHYS_DT_FULL = 1092` NTSC, `1310` PAL), while `race_clock_tick()` advances the stopwatch by exact rational frame intervals (`50 / 3 = 16.6667 ms` per NTSC Hi-Fi frame; `20.0000 ms` per PAL Hi-Fi frame). Over one stopwatch minute (`N_min = 3,600` frames NTSC, `3,000` frames PAL), physics integration falls behind the stopwatch by:

```math
v1
dt_phys: T_phys = N_min * frac(PHYS_DT, 65536)
drift_pal_hifi: Delta_PAL = 3000 * (frac(1310, 65536) - frac(1, 50)) = frac(-2160, 65536)
drift_ntsc_hifi: Delta_NTSC = 3600 * (frac(1092, 65536) - frac(1, 60)) = frac(-960, 65536)
```

| Video mode & rate | `PHYS_DT` (Q16 s) | Ideal `65536 / Hz` | Q16 truncation deficit | Frames/min | Simulated physics time per 60.000 s clock | Net drift per minute |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| NTSC 60 Hz Hi-Fi (`JP`, `US`) | `1,092` | `1,092.2667` | `-0.2667` | `3,600` | `59.98535 s` | `-14.65 ms/min` |
| NTSC 30 Hz normal (`JP`, `US`) | `2,184` | `2,184.5333` | `-0.5333` | `1,800` | `59.98535 s` | `-14.65 ms/min` |
| PAL 50 Hz Hi-Fi (`EU`) | `1,310` | `1,310.7200` | `-0.7200` | `3,000` | `59.96704 s` | `-32.96 ms/min` |
| PAL 25 Hz normal (`EU`) | `2,621` | `2,621.4400` | `-0.4400` | `1,500` | `59.98993 s` | `-10.07 ms/min` |

Because `2,621` rounds closer to `2,621.44` than `1,310` does to `1,310.72`, switching a European console from 25 Hz Time Trial to 50 Hz GT Hi-Fi increases the Q16 physics-vs-clock shortfall more than threefold, from `-10.07 ms/min` to `-32.96 ms/min`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `include/region.h`, `PHYS_DT_FULL`, `PHYS_DT_HALF`, `FPS_FULL`, `FPS_HALF`, `src/GTMAIN/race/race_grid_init.c`, `init_race_state()`, `src/GTMAIN/race/race_progress.c`, `race_clock_tick()`, `src/GTMAIN/physics/car_update_time_step.c`, `car_update_time_step()`.

### Western Arcade Hi-Fi runs car physics at 1.25× speed while the race stopwatch stays at 1.00×

In North America and Europe (`GT_LOCALE_WEST`), `apply_game_mode_settings()` (`src/GTMAIN/physics/car_init.c`) checks only the launcher executable byte `SESSION_SETTINGS[0]` (`1 = START_GTOS` Arcade Mode vs. `2 = START_GTMENU` Simulation Mode), never excluding `GAME_MODE_HIFI`:

```c
#if GT_LOCALE_WEST
    int volume = 100;
    if ((unsigned char)SESSION_SETTINGS[0] == 1) {
        volume = 125;
    }
    set_catchup_base_scale(volume);
#endif
```

`set_catchup_base_scale(125)` (`src/GTMAIN/ai/set_catchup_base_scale.c`) writes `g_gtmain_ai_handicap_global_scale = (125 << 12) / 100 = 5120` (`1.25` in Q12). Next, `car_reset()` (`src/GTMAIN/physics/car_physics_reset.c`) copies `g_gtmain_ai_handicap_global_scale` into `car->mass` (`5120`), and `car_update_time_step()` (`src/GTMAIN/physics/car_update_time_step.c`) multiplies `car->mass` into `car->dt` and divides `car->inv_dt` accordingly:

```math
v1
dt_west: car_dt = floor((5120 * PHYS_DT_FULL) / 4096)
ntsc_arcade_hifi: dt_NTSC = floor((5120 * 1092) / 4096) = 1365
pal_arcade_hifi: dt_PAL = floor((5120 * 1310) / 4096) = 1637
```

Because `run_arcade_session()` rewrites `g_gtmain_session_settings[1] = 1` (`GAME_MODE_TIME_TRIAL`) before `init_race_state()` calls `apply_game_mode_settings()`, `apply_game_mode_settings()` enters `case 1: catchup_params_init(0);` — which keeps `g_gtmain_ai_base_handicap_q12 = g_gtmain_ai_handicap_global_scale = 5120`, leaving `car->mass = 5120` untouched for the entire session. Meanwhile `race_clock_tick()` reads only `frame_rate_mode == 1`, advancing the stopwatch at normal `1.00×` real time (`+50` per 1/3 ms NTSC, `+20` ms PAL).

```timing
v1
title "One 60 Hz NTSC frame (16.67 ms wall time): GT Hi-Fi vs. Western Arcade Hi-Fi physics integration"
unit "ms"
lane "Stopwatch (race_clock_tick)"
lane "JP Arcade & All GT Hi-Fi (car->dt=1092)"
lane "West Arcade Hi-Fi (car->dt=1365)"
span "Stopwatch (race_clock_tick)" range=0..16.67 label="+50/3 = 16.67 ms (1.00x)" fill=white
span "JP Arcade & All GT Hi-Fi (car->dt=1092)" range=0..16.66 label="1092/65536 = 16.66 ms (1.00x)" fill=light
span "West Arcade Hi-Fi (car->dt=1365)" range=0..20.83 label="1365/65536 = 20.83 ms (1.25x)" fill=solid
edge from="+50/3 = 16.67 ms (1.00x)" to="1365/65536 = 20.83 ms (1.25x)" label="+4.17 ms simulated per frame"
```

Constructed numerical trace (evaluated directly from `car_update_time_step()` and `race_clock_tick()` over 60.000 s of stopwatch time on `hifi_shortway`):

| Configuration | `car->mass` (Q12) | `car->dt` (Q16 s) | `car->inv_dt` (Q12 s^-1) | Physics time simulated per 60.000 s stopwatch | Effective clock-relative speed |
| --- | ---: | ---: | ---: | ---: | ---: |
| Japan Arcade Hi-Fi & Japan GT Hi-Fi (`NTSC`) | `4,096` | `1,092` | `245,760` | `59.985 s` | `0.9998×` |
| North America GT Hi-Fi (`START_GTMENU`, `NTSC`) | `4,096` | `1,092` | `245,760` | `59.985 s` | `0.9998×` |
| North America Arcade Hi-Fi (`START_GTOS`, `NTSC`) | `5,120` | `1,365` | `196,608` | `74.982 s` | `1.2497×` |
| Europe GT Hi-Fi (`START_GTMENU`, `PAL`) | `4,096` | `1,310` | `204,800` | `59.967 s` | `0.9995×` |
| Europe Arcade Hi-Fi (`START_GTOS`, `PAL`) | `5,120` | `1,637` | `163,840` | `74.936 s` | `1.2489×` |

Western Arcade Hi-Fi lap times are therefore structurally non-comparable to both Japanese Arcade Hi-Fi and Western GT Hi-Fi: a car driven through Arcade Hi-Fi in North America or Europe simulates 74.98 s (NTSC) or 74.94 s (PAL) of acceleration, braking, and travel inside every 60.00 s of displayed stopwatch time, slicing roughly 20% off every lap time compared to identical hardware in Simulation Mode's GT Hi-Fi.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_init.c`, `apply_game_mode_settings()`, `src/GTMAIN/ai/set_catchup_base_scale.c`, `set_catchup_base_scale()`, `src/GTMAIN/ai/catchup_params_init.c`, `catchup_params_init()`, `src/GTMAIN/physics/car_physics_reset.c`, `car_reset()`, `src/GTMAIN/physics/car_update_time_step.c`, `car_update_time_step()`, `src/GTMAIN/race/arcade_session.c`, `run_arcade_session()`, `src/GTMAIN/race/gt_mode_session.c`, `run_gt_mode_session()`, `src/GTMAIN/race/race_progress.c`, `race_clock_tick()`.
