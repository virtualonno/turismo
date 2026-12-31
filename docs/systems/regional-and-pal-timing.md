# Regional capability predicates and PAL timing

One C and assembly source tree compiles into all fifteen retail PlayStation executables (`SCPS-10045` Japan, `SCUS-94194` North America, `SCES-00984` Europe). Rather than scattering raw territory macros across gameplay code, the tree centralizes regional identity into orthogonal `0`/`1` predicates (`include/gt_config.h`), timing and display geometry constants (`include/region.h`), and regional race/camera/audio manifests (`include/gt_race_manifests.h`).

## Orthogonal capability architecture

Command-line build flags (`VERSION_US`, `VERSION_EU`, `REGION_PAL`, `PROGRAM_GTOS`, `PROGRAM_GTEND`) normalize inside `include/gt_config.h` into three orthogonal axes so territory localization, television refresh rate, and executable role never conflate:

| Axis | Predicate macro | Japan (`SCPS-10045`) | North America (`SCUS-94194`) | Europe (`SCES-00984`) | Primary consumers |
| --- | --- | :---: | :---: | :---: | --- |
| Video standard | `GT_VIDEO_NTSC` / `GT_VIDEO_PAL` | `1` / `0` | `1` / `0` | `0` / `1` | `include/region.h`, `src/GTMAIN/race/race_progress.c`, `src/GTMAIN/system/init.c` |
| Territory | `GT_LOCALE_JP` / `GT_LOCALE_US` / `GT_LOCALE_EU` | `1` / `0` / `0` | `0` / `1` / `0` | `0` / `0` / `1` | Units (`mph` vs `km/h`), `engine_sound.c`, `show_region_screen()`, `language_select()` |
| Shared West | `GT_LOCALE_WEST` | `0` | `1` | `1` | `GtosSpuState` layout, `MESSAGES.DAT`, `CARINF.DAT`, `START_GTOS` scale, `award_race_prize()` |
| Program role | `GT_PROG_GTOS` / `GT_PROG_GTEND` | per EXE | per EXE | per EXE | `GT_CRT_OWNS_BUF_SIZE`, `GT_CRT_OWNS_HEAP_RESERVE` |
| Data stride | `GT_PART_TAIL_COUNT` | `3` | `2` | `2` | Twelve tuning tables in `CARINF.DAT` (`include/parts/part_row_layout.h`) |

Only the three `ASMPSX` binary asset wrappers (`src/BOOT/splash/splash_data.s`, `src/GTMAIN/font/gtmain_fonts.s`, `src/GTMENU/font/gtmenu_fonts.s`) test `VERSION_US` and `VERSION_EU` directly. Under `src/lib/`, Sony Runtime Library differences are gated separately by `SDK_RELEASE` (`370`, `410`, `420`, `421`), `LIBPAD_PRE42`, and `LIBSPU_JP_ID`.

## Decoupled PAL adaptation: display, physics, clock, and audio

Europe's 50 Hz PAL conversion is not a single global framerate multiplier; four independent subsystems adjust at compile time (`include/region.h`, `include/gt_race_manifests.h`):

### 1. Physics timestep and odd-tick half-step splitting

`init_race_state()` (`src/GTMAIN/race/race_grid_init.c`) loads `PHYS_DT_FULL` (60/50 Hz mode 1, Hi-Fi) and `PHYS_DT_HALF` (30/25 Hz modes 0 and 2) in `Q16` seconds (`65536 = 1.0 s`):

```math
v1
ntsc_full: dt_60 = 1092 / 65536
ntsc_half: dt_30 = 2184 / 65536
pal_full: dt_50 = 1310 / 65536
pal_half: dt_25 = 2621 / 65536
```

- At 60 Hz NTSC, `1092 / 65536 = 16.6626 ms` (30 Hz = `2184 / 65536 = 33.3252 ms`, exact `2 × 1092`).
- At 50 Hz PAL, `1310 / 65536 = 19.9890 ms`, while 25 Hz rounds up to odd `2621 / 65536 = 39.9933 ms` (`2 × 1310 + 1`).
- Inside `step_car_dynamics()` (`src/GTMAIN/physics/tire_slip_physics.c`), `car_integrate_axle_speed()` runs two half-steps (`dt >> 1` and `dt - (dt >> 1)`), splitting NTSC `2184` symmetrically into `1092 + 1092` and PAL `2621` asymmetrically into `1310 + 1311`.

```timing
v1
title "NTSC 30 Hz (33.33 ms, 1/3 ms clock) vs PAL 25 Hz (40.00 ms, 1 ms clock) physics & axle half-step cadence over 120 ms"
unit=ms
lane "NTSC 30 Hz (dt=2184: 1092+1092)"
lane "NTSC 1/3 ms clock"
lane "PAL 25 Hz (dt=2621: 1310+1311)"
lane "PAL 1 ms clock"
span "NTSC 30 Hz (dt=2184: 1092+1092)" range=0..16.7 label="1092" fill=light
span "NTSC 30 Hz (dt=2184: 1092+1092)" range=16.7..33.3 label="1092" fill=white
span "NTSC 30 Hz (dt=2184: 1092+1092)" range=33.3..50.0 label="1092" fill=light
span "NTSC 30 Hz (dt=2184: 1092+1092)" range=50.0..66.7 label="1092" fill=white
span "NTSC 30 Hz (dt=2184: 1092+1092)" range=66.7..83.3 label="1092" fill=light
span "NTSC 30 Hz (dt=2184: 1092+1092)" range=83.3..100.0 label="1092" fill=white
span "NTSC 30 Hz (dt=2184: 1092+1092)" range=100.0..116.7 label="1092" fill=light
event "NTSC 1/3 ms clock" at=33.3 label="+100 (33.3 ms)" fill=solid
event "NTSC 1/3 ms clock" at=66.7 label="+100 (66.7 ms)" fill=solid
event "NTSC 1/3 ms clock" at=100.0 label="+100 (100.0 ms)" fill=solid
span "PAL 25 Hz (dt=2621: 1310+1311)" range=0..20 label="1310" fill=light
span "PAL 25 Hz (dt=2621: 1310+1311)" range=20..40 label="1311" fill=solid
span "PAL 25 Hz (dt=2621: 1310+1311)" range=40..60 label="1310" fill=light
span "PAL 25 Hz (dt=2621: 1310+1311)" range=60..80 label="1311" fill=solid
span "PAL 25 Hz (dt=2621: 1310+1311)" range=80..100 label="1310" fill=light
span "PAL 25 Hz (dt=2621: 1310+1311)" range=100..120 label="1311" fill=solid
event "PAL 1 ms clock" at=40 label="+40 ms" fill=solid
event "PAL 1 ms clock" at=80 label="+80 ms" fill=solid
event "PAL 1 ms clock" at=120 label="+120 ms" fill=solid
```

### 2. Dual software race clocks: 1/3 ms NTSC vs 1 ms PAL

Because 60 Hz (`16.666... ms`) and 30 Hz (`33.333... ms`) do not divide integer milliseconds cleanly, NTSC builds run `g_gtmain_race_clock_ticks` (`src/GTMAIN/race/race_progress.c`) at 3,000 Hz (`1/3 ms` per tick), whereas PAL builds run at 1,000 Hz (`1 ms` per tick) because 50 Hz (`20 ms`) and 25 Hz (`40 ms`) are exact integers:

| Clock constant (`include/region.h`, `include/gt_race_manifests.h`) | Japan & North America (`GT_VIDEO_NTSC`) | Europe (`GT_VIDEO_PAL`) | Wall-clock equivalent |
| --- | ---: | ---: | --- |
| `RACE_CLOCK_STEP_HALF` (mode 1: 60 / 50 Hz) | `0x32` (`+50` ticks) | `0x14` (`+20` ms) | 16.67 ms / 20.00 ms |
| `RACE_CLOCK_STEP_FULL` (modes 0 & 2: 30 / 25 Hz) | `0x64` (`+100` ticks) | `0x28` (`+40` ms) | 33.33 ms / 40.00 ms |
| `AI_START_GRACE_TIME` (straight steering hold) | `6000` ticks | `2000` ms | 2.000 s (both) |
| `GAP_SECTOR_INIT_TIME` (empty time sentinel) | `0x405F7DFD` (`3 × 99:59:59.999`) | `0x157529FF` (`99:59:59.999`) | Max display time |
| Sub-tick readout conversion | `(ticks + interp) / 3` | `ticks + interp` | Integer milliseconds |

### 3. Exact 6/5 PAL scaling in camera, Doppler, sound, and credits

Every velocity-per-tick threshold and timing constant in Europe scales by `60 / 50 = 6 / 5` (or `5 / 6` for tick counts):

- **Camera & intro:** `START_CAM_DELAY` drops `120 -> 100` ticks (2.0 s); `CAM_SPEED_LIMIT` rises `11605 -> 13926` (`11605 × 6 / 5 = 13926`); intro cutpoints (`GT_INTRO_CAM_FRAMES_A_INIT` / `B_INIT`) shift from US `{108, 336}` / `{-1, 443}` to EU `{90, 280}` / `{-1, 370}` (`108 × 5 / 6 = 90`, `336 × 5 / 6 = 280`).
- **Audio Doppler & sequencer rate:** `DOPPLER_C_SOUND_2VBLANK` scales `0xB554 -> 0xD998` (`46420 × 6 / 5 = 55704`); `DOPPLER_C_SOUND_1VBLANK` scales `0x5AAA -> 0x6CCC` (`23210 × 6 / 5 = 27852`); `GTOS` and `GTMAIN` call `sound_set_rate(50)` and `seq_set_rate(50)` so the 480 PPQN `"SEQG"` sequencer stays on tempo (`step = 480000000 / rate`).
- **Playtime & ending:** `GtosSpuState.elapsed_seconds` divides VSync ticks by `GTOS_STATE_FRAME_RATE` (`50` vs `60`). `GTEND` adjusts `wait_one_second()` (`0x32` vs `0x3C` VBlanks), post-roll `credits_hold` (`75` vs `90` US / `150` JP ticks), `credits_fade` threshold (`250` vs `300`), and Root Counter 2 post-VBlank draw delay (`0x4E20` = 20,000 ticks vs `0x1838` = 6,200 ticks in `src/GTEND/ending/ending.c`).

### 4. Vertical PAL display modes and UI coordinate shifts

Europe calls `SetVideoMode(1)` (`src/GTMAIN/system/init.c`) and selects PAL display mode indices (`GTOS_MENU_DISP_MODE = 0x21`, `MENU_DISP_VIDEO_MODE = 47`, `ENDING_DISP_VIDEO_MODE = 46`, `TITLE_DISP_VIDEO_MODE = 54`), expanding interlaced height from 480 to 512 lines (`MENU_DISP_HEIGHT = 512`). To center 480-line art inside the 512-line PAL raster without redrawing layouts:

- `GTMENU` adds `PAL_Y_OFFSET = 16` (`PAL_PACKED_Y_OFFSET = 0x00100000`) to `<AREA>` rectangle and circle hitboxes in `parse_tag_area()` (`src/GTMENU/pages/page_tag_parse.c`) and menu overlays.
- `GTMAIN` shifts race HUD elements by `GTMAIN_HUD_PAL_Y_SHIFT = 8` (`draw_split_hud()`, `draw_race_times()` in `src/GTMAIN/results/race_result_headings.c`), shifts `REPLAY_LABEL_Y` from `0xD8` to `0xE4`, and adjusts finish-banner heights (`RESULT_BANNER_CAPTION_Y = 4` vs `12`, `RESULT_BANNER_TOP_H = 16` vs `24`, `RESULT_BANNER_SUB_H = 40` vs `48`).
- `BOOT` displays `k_boot_splash_eu_warning_gtzip` for 150 PAL VBlanks (3.0 s) inside `show_region_screen()` (`src/BOOT/splash/splash.c`), pulling five display units earlier in `config/gt/BOOT_EU.LNK` (`show_region_screen()` is an empty 16-byte-frame stub in `BOOT_US`).

## Territory unit conversions and localization tables

| Quantity | Japan (`GT_LOCALE_JP`) | North America (`GT_LOCALE_US`) | Europe (`GT_LOCALE_EU`) | Source |
| --- | --- | --- | --- | --- |
| Speedometer factor (`car_update_local_velocities()`) | `14745 / 4096` (km/h) | `9164 / 4096` (mph) | `14745 / 4096` (km/h) | `src/GTMAIN/physics/car_collision.c` |
| Boot default `speed_unit` / `view_position` | `0` / `0` | `1` (mph) / `2` | `0` (km/h) / `0` | `src/BOOT/system/main.c` |
| Dyno power (`engine_sample_dyno()`, `confirm_draw()`) | PS (`(t * rpm) / 2864`) | BHP (`* 1000 / 1014`) | BHP (`* 1000 / 1014`) | `src/GTMAIN/physics/engine_torque_curve.c`, `src/GTMENU/widgets/confirm_dialog.c` |
| Dyno & spec torque (`car_spec.c`) | kgf·m | lb·ft (`* 72329 / 10000`) | kgf·m | `src/GTMAIN/physics/engine_torque_curve.c`, `src/GTMENU/cars/car_spec.c` |
| Currency print (`font_print_amount()`) | Yen-scale (`¥`) | `amount / 100` (`Cr.`) | `amount / 100` (`Cr.`) | `src/GTMENU/font/menu_font.c` |
| Save product codes (`SAVE_PRODUCT_CODE` / `SETTING` / `REPLAY`) | `BISCPS-10045{GT,CS,RT}` | `BASCUS-94194{GT,CS,RT}` | `BESCES-00984{GT,CS,RT}` | `include/region.h` |

For the full investigative dossier on every regional code, physics, and audio revision, see [../findings/regional-revisions.md](../findings/regional-revisions.md) and [../history.md](../history.md).

Proof: `include/gt_config.h`, `include/region.h`, `include/gt_race_manifests.h`, `include/gt_ui_manifests.h`, `src/GTMAIN/race/race_grid_init.c`, `src/GTMAIN/race/race_progress.c`, `src/GTMAIN/physics/tire_slip_physics.c`, `src/GTMAIN/physics/car_collision.c`, `src/GTMAIN/physics/engine_torque_curve.c`, `src/GTMENU/pages/page_tag_parse.c`, `src/GTEND/ending/ending.c`.
