---
schema: monograph.findings.v1
slug: regional-revisions
title: Regional revision deltas (Japan SCPS-10045, North America SCUS-94194, Europe SCES-00984)
kind: regional-delta
status: evidenced
basis: [source, build-diff, retail-media]
builds: [japan, usa, europe]
order: 10
---

# Regional revision deltas (Japan SCPS-10045, North America SCUS-94194, Europe SCES-00984)

One shared source tree builds all fifteen retail PlayStation executables across Japan (`SCPS-10045`, ISO timestamps 28 November 1997), Europe (`SCES-00984`, 14 April 1998), and North America (`SCUS-94194`, 15 April 1998). Comparing the matched C and assembly sources across `include/gt_config.h`, `include/region.h`, and `include/gt_race_manifests.h` separates two distinct axes of change: the four-and-a-half-month Japan-to-West overhaul (`GT_LOCALE_WEST`) shared by North America and Europe, and the television-standard, localization, and audio split between 60 Hz North America (`GT_LOCALE_US`) and 50 Hz five-language Europe (`GT_LOCALE_EU`, `GT_VIDEO_PAL`).

Pre-release demo discs (August 1997 *Test Drive*, November 1997 *Taikenban*, and March 1998 Western demos) are outside the matched target set; every claim below rests exclusively on the fifteen matched retail executables and three retail disc manifests. Companion findings on RNG seeding and prize-car tables live in [RNG, prize cars, and progression draws](rng-and-prize-cars.md); toolchain and linker divergence across the same fifteen executables lives in [Compiler forensics, linker alignment, and shiftability](compiler-forensics-and-shiftability.md).

## Retail build capability matrix

| Subsystem behavior | Japan (`SCPS-10045`) | North America (`SCUS-94194`) | Europe (`SCES-00984`) |
| --- | --- | --- | --- |
| Video timing (`FPS_FULL` / `FPS_HALF` / `MENU_DISP_HEIGHT`) | 60 / 30 Hz, 480 lines | 60 / 30 Hz, 480 lines | 50 / 25 Hz, 512 lines (`PAL_Y_OFFSET = 16`, `GTMAIN_HUD_PAL_Y_SHIFT = 8`) |
| Physics timestep (`PHYS_DT_FULL` / `PHYS_DT_HALF` in `Q16` s) | 1,092 / 2,184 | 1,092 / 2,184 | 1,310 / 2,621 |
| Race clock step (`RACE_CLOCK_STEP_HALF` / `FULL`) & sentinel | 1/3 ms (`+50` / `+100`), `0x405F7DFD` | 1/3 ms (`+50` / `+100`), `0x405F7DFD` | 1 ms (`+20` / `+40`), `0x157529FF` |
| `GtosSpuState` magic / payload / checksum offset | `0x47544F53` (`"GTOS"`) / `0xB390` B / `+0xB394` | `0x47546F73` (`"GTos"`) / `0xB394` B / `+0xB398` | `0x47546F73` (`"GTos"`) / `0xB394` B / `+0xB398` |
| `CARINF.DAT` `SPEC` stride & active tuning-table tails | 448 B (`175` rows), `GT_PART_TAIL_COUNT = 3` | 424 B (`178` rows), `GT_PART_TAIL_COUNT = 2` | 424 B (`178` rows), `GT_PART_TAIL_COUNT = 2` |
| `MENU_IMG.ARC` container layout | Flat `@(#)GT-ARC` (25.07 MB, 1,148 entries) | 6 nested inner `@(#)GT-ARC` (121.24 MB, index 0) | 6 nested inner `@(#)GT-ARC` (121.24 MB, indices 1–5) |
| Externalized shell text & outer-edge QA file | Compiled into `GTOS.EXE` (no `MEASURE.QA`) | `GAMEFONT.DAT`, `MESSAGES.DAT`, `TITLE.DAT`, `MEASURE.QA` | Identical four files to North America |
| Display units (`speed_unit`, dyno power/torque, currency) | km/h, PS, kgf·m, yen-scale (`¥`) | mph, BHP, lb·ft, `Cr.` (yen-scale / 100) | km/h, BHP, kgf·m, `Cr.` (yen-scale / 100) |
| Arcade (`START_GTOS`) base timestep scale | 1.00× (`4096` in `Q12`) | 1.25× (`5120` in `Q12`) | 1.25× (`5120` in `Q12`) |
| Chase views (`LAST_CHASE_VIEW`) & switching | 2 views (`0..1`), gradual `±1` step | 3 views (`0..2`), immediate switch | 3 views (`0..2`), immediate switch |
| Intro camera segment frames (`A` / `B`) & `START_CAM_DELAY` | `{78, 288}` / `{-1, 366}`, delay `120` | `{108, 336}` / `{-1, 443}`, delay `120` | `{90, 280}` / `{-1, 370}`, delay `100` |
| Analog brake input flag test (`decode_car_controls()`) | `(flags & 2) == 0` (throttle bit) | `(flags & 4) == 0` (independent brake bit) | `(flags & 4) == 0` (independent brake bit) |
| License fail screen on `medal == 0` (`license_result_menu()`) | Shown (`if (medal < 0)` skips only `< 0`) | Skipped (`if (medal <= 0)` skips `0`) | Skipped (`if (medal <= 0)` skips `0`) |
| Single-race prize-place source (`award_race_prize()`) | Always reads `g_gtmain_champ_overall_place` | Reads `g_gtmain_player_finish_rank` if single race | Reads `g_gtmain_player_finish_rank` if single race |
| Racing Mod Weight Reduction Stage 3 prerequisite | Required (`-4` -> `NEED-LIGHTWEIGHT.HTM`) | Removed | Removed |
| Rolling clutch engage (>10 km/h) & automatic lockup guard | Launch clutch (`2`), no `hold_shift` | Rev-match clutch (`3`), no `hold_shift` | Rev-match clutch (`3`) + `hold_shift` guard |
| Engine sound crossfader (`src/sound/engine_sound.c`) | 200 RPM floor, live slew clamps, ADSR `0x3000F` | 200 RPM floor, live slew clamps, ADSR `0x3000F` | No RPM floor, no slew clamps, ADSR `0x7000F` |
| Doppler `c_sound` (`frame_rate_mode == 2` / `0,1`) | `0xB554` / `0x5AAA` | `0xB554` / `0x5AAA` | `0xD998` / `0x6CCC` (exact `6/5` PAL ratio) |

## Timing, PAL adaptation, and hardware display modes

### Europe decouples PAL video height, UI vertical offset, and 50/25 Hz physics constants

Rather than scaling one master tick variable, Europe's PAL port modifies three independent subsystems guarded by `GT_VIDEO_PAL` and `GT_LOCALE_EU` in `include/region.h` and `include/gt_race_manifests.h`:

1. **Physics and race clock:** `PHYS_DT_FULL` widens from `1092` (`1092/65536 = 16.6626 ms`, 60.01 Hz) to `1310` (`19.9890 ms`, 50.03 Hz), and `PHYS_DT_HALF` widens from `2184` (`33.3252 ms`) to `2621` (`39.9933 ms`). Because `step_car_dynamics()` splits axle integration into `dt >> 1` and `dt - (dt >> 1)`, Europe's odd `2621` splits asymmetrically into `1310 + 1311`, putting the extra `Q16` unit into the second axle half-step. Simultaneously, `race_clock_tick()` switches software clock granularity from NTSC's `1/3 ms` (`+50` per 60 Hz tick, `+100` per 30 Hz tick, divided by 3 on readout, empty sentinel `0x405F7DFD`) to PAL's exact integer millisecond (`+20` per 50 Hz tick, `+40` per 25 Hz tick, empty sentinel `0x157529FF`).
2. **Camera and audio 6/5 ratio:** `START_CAM_DELAY` drops from `120` to `100` ticks (2.0 s), `CAM_SPEED_LIMIT` scales from `11605` to `13926` (`11605 * 6 / 5 = 13926` exact), and `update_car_audio()` scales `c_sound` from `0xB554`/`0x5AAA` to `0xD998`/`0x6CCC` (`46420 * 6 / 5 = 55704`, `23210 * 6 / 5 = 27852` exact). In `GTEND`, `frame_loop_run()` widens the Root Counter 2 post-VBlank draw delay from `0x1838` (6,200 ticks, ~1.46 ms) to `0x4E20` (20,000 ticks, ~4.72 ms) and `wait_one_second()` drops from 60 to 50 VBlanks.
3. **Display modes and vertical centering:** `MENU_DISP_HEIGHT` grows from 480 to 512 lines, `GTMENU` adds `PAL_Y_OFFSET = 16` inside `parse_tag_area()` and `GTOS` shifts UI elements into the 512-line frame, while `GTMAIN` applies `GTMAIN_HUD_PAL_Y_SHIFT = 8` (`draw_split_hud()`, `draw_race_times()`).

```timing
v1
title "Race clock tick accumulation: NTSC 1/3 ms units vs PAL 1 ms units over 0.1 s"
unit=ms
lane "NTSC 60 Hz (mode 1)"
lane "NTSC 30 Hz (modes 0/2)"
lane "PAL 50 Hz (mode 1)"
lane "PAL 25 Hz (modes 0/2)"
span "NTSC 60 Hz (mode 1)" range=0..16.7 label="+50 (16.67 ms)" fill=light
span "NTSC 60 Hz (mode 1)" range=16.7..33.3 label="+50 (33.33 ms)" fill=white
span "NTSC 60 Hz (mode 1)" range=33.3..50.0 label="+50 (50.00 ms)" fill=light
span "NTSC 60 Hz (mode 1)" range=50.0..66.7 label="+50 (66.67 ms)" fill=white
span "NTSC 60 Hz (mode 1)" range=66.7..83.3 label="+50 (83.33 ms)" fill=light
span "NTSC 60 Hz (mode 1)" range=83.3..100.0 label="+50 (100.0 ms)" fill=white
span "NTSC 30 Hz (modes 0/2)" range=0..33.3 label="+100 (33.33 ms)" fill=solid
span "NTSC 30 Hz (modes 0/2)" range=33.3..66.7 label="+100 (66.67 ms)" fill=white
span "NTSC 30 Hz (modes 0/2)" range=66.7..100.0 label="+100 (100.0 ms)" fill=solid
span "PAL 50 Hz (mode 1)" range=0..20 label="+20 ms" fill=light
span "PAL 50 Hz (mode 1)" range=20..40 label="+20 ms" fill=white
span "PAL 50 Hz (mode 1)" range=40..60 label="+20 ms" fill=light
span "PAL 50 Hz (mode 1)" range=60..80 label="+20 ms" fill=white
span "PAL 50 Hz (mode 1)" range=80..100 label="+20 ms" fill=light
span "PAL 25 Hz (modes 0/2)" range=0..40 label="+40 ms" fill=solid
span "PAL 25 Hz (modes 0/2)" range=40..80 label="+40 ms" fill=white
span "PAL 25 Hz (modes 0/2)" range=80..100 label="+40 ms (half)" fill=hatch
```

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `include/region.h`, `include/gt_race_manifests.h`, `src/GTMAIN/race/race_progress.c`, `race_clock_tick()`, `src/GTMAIN/physics/tire_slip_physics.c`, `step_car_dynamics()`, `src/GTMAIN/audio/race_audio_banks.c`, `update_car_audio()`, `src/GTEND/ending/ending.c`, `frame_loop_run()`.

### Western PAL display setup tests an unreachable `mode == 37` value after masking with `& 7`

In `src/BOOT/graphics/disp_mode.c`, `disp_set_mode()` masks `int mode = flags & 7;` at entry (restricting `mode` to `0..7`), then evaluates `IS_SCREEN_Y_16_MODE(mode)` (`(mode) == 7 || (mode) == 37` under `GT_LOCALE_WEST` in `include/region.h`, vs `(mode) == 6` in Japan) to pick `screen.y = 0x10` instead of `0x18`. Because `37` (`0x20 | 5`, the raw unmasked `flags` value passed by Europe's `show_region_screen()` in `src/BOOT/splash/splash.c`) has already been masked down to `5`, the `mode == 37` clause is unreachable and Europe's 640×256 progressive boot notice always receives `screen.y = 0x18`.

Simultaneously, Western builds insert that `640×256` progressive PAL entry at index 5 of the video mode table (`src/GTMAIN/font/gtmain_post_font_data.c`, `src/GTMENU/graphics/gtmenu_video_modes.c`), shifting `640×480` interlaced from index 5 to index 6 (`MENU_DISP_VIDEO_MODE` moves from 13 in Japan to 14 in US and 47 in EU; `ENDING_DISP_VIDEO_MODE` moves from 13 to 14 in US and 46 in EU).

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/BOOT/graphics/disp_mode.c`, `disp_set_mode()`, `include/region.h`, `IS_SCREEN_Y_16_MODE`, `src/BOOT/splash/splash.c`, `show_region_screen()`, `src/GTMENU/graphics/gtmenu_video_modes.c`.

## Physics, driving aids, controls, and camera revisions

### Western Arcade Mode applies a 1.25× base physics timestep multiplier that also alters collision momentum

Under `GT_LOCALE_WEST`, `apply_game_mode_settings()` (`src/GTMAIN/physics/car_init.c`) calls `set_catchup_base_scale(125)` whenever `g_gtmain_session_settings[0] == 1` (`START_GTOS`, Arcade Mode), computing `(125 << 12) / 100 = 5120` (`0x1400`, 1.25× in `Q12`) in `g_gtmain_ai_handicap_global_scale` instead of Japan's 4,096 (`1.00×`). `car_reset()`, `catchup_params_init()`, and `battle_apply_catchup()` propagate that base multiplier into every car's `car->mass` scale field, which `car_update_time_step()` multiplies into `car->dt` (`(scale * g_gtmain_phys_dt_fixed) / 4096`) and inversely into `car->inv_dt`.

Because `car_collision_resolve()` (`src/GTMAIN/physics/car_collision.c`) uses that same `car->mass` field in its impulse denominator `(mA * vA - mB * vB) / (mA + mB)`, raising or warping a car's catch-up timestep multiplier simultaneously scales its effective collision momentum against any rival running at a different `car->mass` value.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_init.c`, `apply_game_mode_settings()`, `src/GTMAIN/ai/set_catchup_base_scale.c`, `set_catchup_base_scale()`, `src/GTMAIN/physics/car_update_time_step.c`, `car_update_time_step()`, `src/GTMAIN/physics/car_collision.c`, `car_collision_resolve()`.

### Western driving code decouples steering from mph, separates analog brake flags, and refines clutch, gearbox, and pit rules

Six independent gameplay and control revisions landed between Japan and the Western masters, with one additional gearbox guard specific to Europe:

- **Speed-sensitive steering (`src/GTMAIN/physics/car_update_time_step.c`):** Japan indexes the steering-angle limit curve from `car->speedometer << 7` (integer km/h). Because North America displays mph (`FMUL(|fwd_speed|, 9164) >> 12`), both Western builds index directly from physical forward velocity `(car->fwd_speed * 461) >> 12`, keeping steering response invariant across km/h and mph builds.
- **Analog brake flag bug fix (`src/GTMAIN/race/race_cars_step.c`):** `PlayerPad.analog` (`include/input/player_pad.h`) assigns bit 1 (`0x02`) to analog throttle and bit 2 (`0x04`) to analog brake. Japan's `decode_car_controls()` tests `(flags & 2) == 0` in both the throttle and brake branches, coupling brake input mode to throttle input mode; North America and Europe fix the brake test to `(flags & 4) == 0`.
- **Rolling-start rev-matching and Europe's lockup shift guard (`src/GTMAIN/physics/tire_slip_physics.c`, `src/GTMAIN/physics/car_update_time_step.c`):** Japan always enters standing-start launch clutch (`2`) when leaving neutral. North America and Europe test `car->fwd_speed < -11380 || car->fwd_speed > 11380` (±10 km/h) to choose rev-matching clutch (`3`) while rolling, and reassociate neutral free-rev integration from `FMUL(FMUL32_16(torque, dt), clutch_k)` to `FMUL_16(FMUL(torque, clutch_k), dt)`. Europe alone adds a third `hold_shift` parameter to `car_select_gear()`, set to `1` on the tick clutch lock-up completes to suppress normal automatic shifts immediately after lock-up.
- **Pit-stop tire-wear prerequisite (`src/GTMAIN/ai/course_line_follow.c`):** Western `car_update_pit_state()` counts wheels whose `temperature != g_gtmain_tire_temp_cold_min` and skips the 5-second pit-box stop (exiting `DRIVE_PIT_STOP` once `cur_dist >= target + 0x10000`) when zero tires are worn; Japan services every car that crosses its pit box regardless of wear.
- **Reverse curb vibration sign fix (`src/GTMAIN/physics/car_collision.c`):** Western `car_update_feedback()` takes `if (v < 0) v = -v;` on front-wheel curb vibration `FMUL(w->force_total / 8, car->fwd_speed / 64)` so reversing over a curb vibrates positively instead of clamping negative values.
- **Wall-probe countdown gate (`src/GTMAIN/physics/car_collision.c`):** `car_advance_check_wall()` replaces Japan's `car_at_line_endpoint(car) == 0` wall-probe gate with `start_countdown_seconds == 0` (`WALL_COUNTDOWN_SECS == 0`).

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_update_time_step.c`, `src/GTMAIN/race/race_cars_step.c`, `decode_car_controls()`, `include/input/player_pad.h`, `src/GTMAIN/physics/tire_slip_physics.c`, `car_calc_drivetrain()`, `car_update_gearbox()`, `car_select_gear()`, `src/GTMAIN/ai/course_line_follow.c`, `car_update_pit_state()`, `src/GTMAIN/physics/car_collision.c`, `car_update_feedback()`, `car_advance_check_wall()`.

### Chase camera views, intro framing, and split-screen overlays diverge across all three releases

Race camera behavior splits across both Japan-vs-West and US-vs-EU boundaries (`src/GTMAIN/camera/race_camera.c`, `src/GTMAIN/race/race_frame_loop.c`, `src/GTMAIN/results/race_result_headings.c`, `include/gt_race_manifests.h`):

- **Two vs three chase views:** Japan sets `LAST_CHASE_VIEW = 1` (bumper + single chase), steps `chase_view_cur` toward `chase_view` by `±1` per tick, and applies no pitch/roll rotation to the bumper camera offset. North America and Europe raise `LAST_CHASE_VIEW = 2` (adding a far chase view), snap `chase_view_cur = chase_view` immediately, and rotate bumper offsets by the car's pitch and roll (`ofs_pitch`, `ofs_roll`).
- **Three distinct intro-camera timelines:** `GT_INTRO_CAM_FRAMES_A_INIT` and `GT_INTRO_CAM_FRAMES_B_INIT` take distinct frame cutpoints in every region: Japan `{78, 288}` / `{-1, 366}` (8-second `START_COUNTDOWN`), North America `{108, 336}` / `{-1, 443}` (9-second `START_COUNTDOWN`), and Europe `{90, 280}` / `{-1, 370}` (9-second `START_COUNTDOWN` at 50 Hz, keeping 3.0 s and 9.3 s cuts aligned with PAL ticks).
- **Split-screen and 2P HUD differences:** In `SPLIT_SHARED` mode (`src/GTMAIN/race/race_frame_loop.c`), Japan passes `scenario->entry->value` to `draw_race_overlay()`, whereas North America and Europe hardcode `draw_race_overlay(0)`. In `src/GTMAIN/results/race_result_headings.c`, Western `draw_race_status_banner()` guards against `g_gtmain_finish_phase != 0` and calls `hide_lap_checkpoint_time()` so status banners do not overlap lap splits, and Western 2P Battle draws the start countdown (`draw_start_countdown`) that Japan omits.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/camera/race_camera.c`, `camera_update_chase()`, `camera_update_driver()`, `include/gt_race_manifests.h`, `src/GTMAIN/race/race_frame_loop.c`, `draw_race_overlay()`, `src/GTMAIN/results/race_result_headings.c`, `draw_race_status_banner()`.

## Economy, progression, licenses, and localization

### Western releases relax three license targets, skip the `medal == 0` fail screen, and fix single-race prize lookup

License tests and championship reward dispatch changed in three verifiable ways between Japan and the West:

- **Three lengthened license targets (`src/GTMAIN/license/gtmain_license_tests.inc`, `src/BOOT/system/default_records.c`):** B-3 (`hdeln` on `DF_lisence`) lengthens bronze from 29.000 s to 30.000 s (+1.0 s); IA-4 (`dvpgn` on `test_in2`) lengthens bronze from 83.000 s to 84.000 s (+1.0 s) and its default silver leaderboard seed from 79.300 s (`0x135C4`) to 80.500 s (`0x13A74`, +1.2 s); IA-7 (`vgrfn` on `outbahn`) lengthens bronze from 131.000 s to 134.000 s (+3.0 s) and its default silver seed from 127.700 s (`0x1F2D4`) to 130.000 s (`0x1FBD0`, +2.3 s).
- **Unreachable failed-result screen in the West (`src/GTMAIN/license/license_records_update.c`):** `license_result_menu()` routes Japan on `if (medal < 0)`, displaying `g_gtmain_license_result_screen` (with its `"FAILED"` presentation in `license_result_init()`) whenever `medal == 0`. North America and Europe change the test to `if (medal <= 0)`, jumping straight to `g_gtmain_license_session_screen` on failure and leaving `license_result_init()`'s fail branch unreachable.
- **Single-race vs championship finish rank (`src/GTMAIN/race/gt_event_record.c`):** In `award_race_prize()`, Japan unconditionally reads `g_gtmain_champ_overall_place`. North America and Europe branch on `g_gtmain_is_single_race_flag`, reading `g_gtmain_player_finish_rank` on single-race events (Endurances and Spot Races) and `g_gtmain_champ_overall_place` on multi-round series.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/license/gtmain_license_tests.inc`, `src/BOOT/system/default_records.c`, `src/GTMAIN/license/license_records_update.c`, `license_result_menu()`, `src/GTMAIN/license/license_result.c`, `license_result_init()`, `src/GTMAIN/race/gt_event_record.c`, `award_race_prize()`.

### Western discs nest six `MENU_IMG.ARC` language packages, scale yen by 100 at display time, and drop Racing Mod's weight gate

Localization and economy restructuring spans disc layout, `GTOS`, `GTMENU`, and `CARINF.DAT`:

```bytefield
v1
bytes 16 endian=little title="GtosSpuState header and checksum boundary shift (0xB3C0 B total at SPU 0x2000)"
field name="magic (GTOS / GTos)" offset=0 size=4 value="0x47544F53 / 0x47546F73"
field name="payload data (0xB390 JP / 0xB394 West)" offset=4 size=4 fill=light
field name="checksum (+0xB394 JP / +0xB398 West)" offset=8 size=4 value="32-bit EDC"
field name="pad (0x28 JP / 0x24 West)" offset=12 size=4 fill=hatch
```

- **Six nested `MENU_IMG.ARC` sub-archives and externalized text:** Japan stores 1,148 menu images in one flat `@(#)GT-ARC` (`25,069,888` B, `flags = 0x8001`). Both North America (`121,237,504` B) and Europe (`121,239,552` B) wrap six inner 1,043-member `@(#)GT-ARC` archives inside an outer header (`flags = 0x0001`, `count = 6`): index 0 serves North America (`REGION_MODE = 0`, `language_select(1)` skips the picker while still linking `language_select_update()`/`language_select_draw()`), and indices 1–5 serve Europe's five languages (`REGION_MODE = 1`, `language_select(0)`). Externalizing `GAMEFONT.DAT` (23,077 B), `MESSAGES.DAT` (135,168 B), and `TITLE.DAT` (326,984 B) shrinks unpacked `GTOS.EXE` by >100 KiB (`522,240` B JP -> `417,792` B US / `419,840` B EU).
- **Display-time `/ 100` currency and triple unit split:** Prices stay in yen-scale integers across all regions while saved credits count hundreds (`credits_get() * 100`). Western `font_print_amount()` (`src/GTMENU/font/menu_font.c`) divides printed amounts by 100 (`5000` -> `50 Cr.`). `engine_sample_dyno()` (`src/GTMAIN/physics/engine_torque_curve.c`) and `src/GTMENU/cars/car_spec.c` split all three territories: Japan outputs `PS` + `kgf·m` + `km/h`, Europe outputs `BHP` (`* 1000 / 1014`) + `kgf·m` + `km/h`, and North America outputs `BHP` + `lb·ft` (`* 72329 / 10000`) + `mph` (`* 9164 / 4096`).
- **Racing Modification weight gate and `CARINF.DAT` compaction:** Japanese `part_install_purchased()` (`src/GTMENU/shop/part_install.c`) rejects Racing Modification (`0x1E`) with `-4` (`NEED-LIGHTWEIGHT.HTM`) if `part_weight_stage(car[0x0c] - 1) < 3`; North America and Europe compile out that check. Across `CARINF.DAT`, `SPEC` shrinks from 448 B (175 rows) to 424 B (178 rows) and twelve of the twenty tuning categories drop one 4-byte tail word (`GT_PART_TAIL_COUNT`: 3 -> 2).
- **Double-drawn Western license medals (`src/GTMENU/widgets/menu_status_widgets.c`):** Adding best-time columns to the License Center summary screen introduced a duplicate `draw_menu_icon(ot, (short)x, (short)y, idx + 19)` call inside `if (show_times)` directly ahead of the existing `if (results[i] != 0)` medal draw, emitting every earned medal sprite twice per frame in North America and Europe.

Basis: source, build-diff, retail-media
Builds: japan; usa; europe
Proof: `include/system/gtos_state.h`, `src/GTMENU/ui/menu_img_open.c`, `src/GTOS/screens/title_screen.c`, `src/GTOS/memcard/auto_load_step_west.c`, `src/GTMENU/font/menu_font.c`, `font_print_amount()`, `src/GTMENU/shop/part_install.c`, `part_install_purchased()`, `src/GTMENU/widgets/menu_status_widgets.c`, `src/GTMAIN/physics/engine_torque_curve.c`, `engine_sample_dyno()`.

## Audio crossfader and opponent roster revisions

### Europe removes engine-sound RPM flooring and slew clamps while retuning ADSR

In `src/sound/engine_sound.c`, Japan and North America share one four-argument crossfader API: `engine_sound_update()` floors input RPM at `200`, launches SPU voices with `ENGINE_SOUND_ADSR_INIT = 0x0003000F`, and passes `limit = 1` on surviving voices to `engine_sound_set_pitch()` (clamping per-tick pitch to `[cur / 2, cur * 2]`) and `engine_sound_set_volume()` (clamping per-tick stereo delta to `±4096`). Europe (`GT_LOCALE_EU`) removes the 200 RPM floor, strips the `limit` parameter and both slew clamps (3-argument helpers), and raises voice ADSR to `0x0007000F`.

Separately, both Western releases reverse `play_xa_track()`'s BGM enable polarity (`AUDIO_SETTING_ENABLED(v)` changes from `(v) == 0` in Japan to `(v) != 0` in the West), replace Japan's boolean SFX mute with an 8-bit `g_sfx_master_volume` scalar (`0..255`), and add `seq_set_master_volume()` (`src/sound/seq_set_master_volume.c`).

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/sound/engine_sound.c`, `engine_sound_update()`, `engine_sound_set_pitch()`, `engine_sound_set_volume()`, `include/gt_race_manifests.h`, `include/region.h`, `src/GTMAIN/audio/play_xa_track.c`, `src/sound/seq_set_master_volume.c`.

### Western opponent rosters adjust three pools and retune championship target times

Comparing `src/GTMAIN/race/gtmain_race_tables.c` and `include/gt_race_manifests.h` across Japan and the West shows exact roster and target-time edits:

- **Arcade Class A (`g_gtmain_arcade_class_a_cars`):** expands from 48 to 49 slots by adding `"cc67n"` and reordering entries.
- **Arcade Class C (`g_gtmain_arcade_class_c_cars`):** expands from 45 to 46 slots by adding `"arodn"`.
- **World Cup, Grand Valley 300, and SSR11 Endurance (`g_gtmain_world_cup_opponent_cars`, `g_gtmain_gv300_enduro_cars`, `g_gtmain_ssr11_enduro_cars`):** drop `"hcvor"` (14 -> 13 slots, shifting `GT_SSR11_ENDURO_CARS_SPLIT_IDX` from 14 to 13).
- **Regional target times:** Japan shares one identical 5-race target-time vector `{ 80949, 79176, 56165, 62595, 112730 }` across US vs JP, UK vs JP, and UK vs US; Western builds split those three championships into distinct target vectors (`GT_US_JP_CUP_TARGET_TIMES_INIT`, `GT_UK_JP_CUP_TARGET_TIMES_INIT`, `GT_UK_US_CUP_TARGET_TIMES_INIT`) and retune Sunday, Clubman, GT, FF/FR/4WD, Normal, Tuned, Lightweight, Mega Speed, World Cup, Endurance, and Spot Race times.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/gtmain_race_tables.c`, `include/gt_race_manifests.h`, `src/GTMAIN/race/gt_event_record.c`.

## Boot defaults, UI manifests, and ending credits pacing

### Cold-boot state defaults, menu BGM assignments, and `GTEND` pacing diverge across all three territories

Inspecting `src/BOOT/system/main.c`, `include/gt_ui_manifests.h`, and `src/GTEND/ending/credits_layout_build.c` shows that cold-boot initialization, shell layout constants, and ending credits timing split cleanly along both Japan-vs-West and US-vs-EU boundaries:

| Boot / UI / Credits parameter | Japan (`SCPS-10045`) | North America (`SCUS-94194`) | Europe (`SCES-00984`) | Source |
| --- | ---: | ---: | ---: | --- |
| `BOOT_GTZIP_UNPACK_BUF_SIZE` | `0x28000` (160 KiB) | `0x50000` (320 KiB) | `0x50000` (320 KiB) | `include/gt_ui_manifests.h`, `src/BOOT/system/default_records.c` |
| Cold-boot `view_position` / `speed_unit` | `0` / `0` (km/h) | `2` / `1` (mph) | `0` / `0` (km/h) | `src/BOOT/system/main.c` |
| Cold-boot `music_volume` / `sfx_volume` / `selected_language` | `0` / `0` / `0` | `255` / `255` / `6` | `255` / `255` / `6` | `src/BOOT/system/main.c` |
| `BOOT` `shuffle_0` / `shuffle_1` 10-track tables | Omitted | Seeded via `timer_seed_west()` | Seeded via `timer_seed_west()` | `src/BOOT/system/default_records.c` |
| `MENU_TEST_PAGE_BGM` / `MENU_WASH_PAGE_BGM` | `2` / `3` | `3` / `2` (swapped) | `3` / `2` (swapped) | `include/gt_ui_manifests.h` |
| `TITLE_IDLE_DEMO_SECONDS` & `OPENING_MOVIE_RING_COUNT` | 15 s / 77 slots | 30 s / 76 slots | 30 s / 76 slots | `include/gt_ui_manifests.h`, `src/GTOS/screens/title_screen.c` |
| `OPENING_MOVIE_DECODE_Y_OFF` / `TRADE_PRICE_Y` | `24` / `212` | `24` / `205` | `48` / `221` | `include/gt_ui_manifests.h` |
| `GTEND` credit items (`g_gtend_credits_source_count`) | 270 | 296 | 296 | `src/GTEND/ending/credits_layout_build.c` |
| `CREDITS_SPACER_HEIGHT` / `CREDITS_HOLD_FRAMES` | `104` px / `150` (5.0 s) | `82` px / `90` (3.0 s) | `62` px / `75` (3.0 s) | `include/gt_ui_manifests.h` |
| `GTEND_DRAW_TIMER_TARGET` (RCnt2 post-VBlank delay) | `0x1838` (6,200 ticks) | `0x1838` (6,200 ticks) | `0x4E20` (20,000 ticks) | `include/gt_ui_manifests.h`, `src/GTEND/ending/ending.c` |
| `GTEND` `GPUSTAT` bit-31 interlace field parity lock | `0 -> 1` | `1 -> 0` | `1 -> 0` | `src/GTEND/ending/ending.c` |

In addition, both Western builds add peripheral filtering in `pad_decode_packet()` (`src/BOOT/input/pad_vsync.c`: rejecting Mouse `0x10`, Konami Justifier `0x30`, and GunCon `0x60` as disconnected) and wait in `pad_shutdown()` until every controller port reaches settled states `0`, `2`, or `6` before calling `PadStopCom()`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/BOOT/system/main.c`, `src/BOOT/system/default_records.c`, `src/BOOT/input/pad_vsync.c`, `include/gt_ui_manifests.h`, `src/GTOS/screens/title_screen.c`, `src/GTEND/ending/credits_layout_build.c`, `src/GTEND/ending/ending.c`.
