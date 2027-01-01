# Runtime verification and relocation shiftability

Byte-exact reproduction against the pinned period toolchains establishes that this source tree compiles and links into the exact bytes of all fifteen unpacked retail executables (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across Japan `SCPS-10045`, North America `SCUS-94194`, and Europe `SCES-00984`). Two independent verification layers extend that proof beyond fixed-address linking: **uniform-origin relocation shiftability** across all fifteen binaries, and **22 deterministic lockstep execution scenarios** (`24,812` compared frames across `19/19` retail disc files) comparing rebuilt executables side by side against the retail executables inside a deterministic PlayStation emulator.

```mermaid
flowchart TD
    L1["Layer 1: Byte-exact period reproduction (15 / 15 unpacked EXEs + 15 / 15 PSLZ disc files, 14,882 / 14,882 exact routines)"]
    L2["Layer 2: Uniform-origin relocation shiftability (15 / 15 EXEs rebased at +0x100 and +0x1000 under GNU ld 2.9.1 ecoff-align4)"]
    L3["Layer 3: Deterministic lockstep execution (22 / 22 scenarios equal, 24,812 compared frames, 19 / 19 disc files, 0 unimplemented calls)"]
    L1 --> L2 --> L3
```

## Deterministic lockstep execution suite (22 scenarios, 24,812 steps)

Each scenario executes two instances of a deterministic PlayStation emulator side by side on the same retail CD-ROM image and input script: one running the retail executable(s) and one running rebuilt executable(s), with child executables (`GTOS.EXE`, `GTMENU.EXE`, `GTMAIN.EXE`) packed via the matched `PSLZ` encoder and mounted as disc-file overrides so full multi-executable chains run rebuilt code end to end.

Every frame compares:

- **Video output and GPU command stream:** per-frame display image digest (`frame_sha256`), GP0 command stream digest (`gpu_cmd_digest`), and rendered primitive counts.
- **Storage and audio I/O:** CD-ROM sector read stream digest (`cd_read_digest`), SPU register-write digest (`spu_write_digest`), SPU RAM snapshot (`spu_ram_sha256`), and Memory Card slot 0 state (`memcard0_sha256`).
- **Control flow and gameplay state:** executable `Exec` handoff epochs (`entry_pc` and handoff frame), console output markers, and typed RAM state watches (checksums, title cursor, Simulation HTML page IDs, race countdown, race clock, RPM, speedometer, forward/lateral velocity, course distance, movie frame counter, and credits scroll).

All **22 / 22** scenarios judge equal with **0** unimplemented hardware or BIOS calls across **24,812** compared frames (**24,719** declared schedule frames; `gtmain_race_jp_interactive` runs predicate-gated steps that finish at frame 2,493 vs its 2,400-frame nominal schedule).

### Cold-boot and multi-executable fixed-frame scenarios (14 scenarios)

| Scenario | Rebuilt chain | Region & video | Steps (declared / compared) | Verified path, inputs, and watched state transitions |
| --- | --- | --- | ---: | --- |
| `boot_jp` | `BOOT` | JP NTSC 60 Hz | 270 / 270 | Boot splashes, `GTOS.EXE` preload, `store_gtos_state` checksum `0 -> 0x1702D3AD`, `Exec` into `GTOS.EXE` at frame 215 (`0x8006E648`), `SYSTEM.DAT` read |
| `boot_us` | `BOOT_US` | US NTSC 60 Hz | 264 / 264 | Boot splashes, `GTOS.EXE` preload, `store_gtos_state` checksum `0 -> 0x9A7309AE`, `Exec` into `GTOS.EXE` at frame 215 (`0x80045E80`), `SYSTEM.DAT` read |
| `boot_eu` | `BOOT_EU` | EU PAL 50 Hz | 420 / 420 | EU warning screen + PAL splashes, `GTOS.EXE` preload, `store_gtos_state` checksum `0 -> 0xD174DC70`, `Exec` into `GTOS.EXE` at frame 376 (`0x800461C8`), `SYSTEM.DAT` read |
| `gtos_sim_jp` | `BOOT` -> `GTOS` | JP NTSC 60 Hz | 880 / 880 | `Start` skip opening, `Down`/`Cross` title cursor `0 -> 2` (Simulation), confirm `0 -> 1`, `Exec` into `GTMENU.EXE` at frame 823 (`0x800452EC`), `MENU_RAW.ARC` read |
| `gtos_boot_us` | `BOOT_US` -> `GTOS_US` | US NTSC 60 Hz | 500 / 500 | `PSLZ` unpack, `SYSTEM.DAT`/`STREAM.DAT`/`ARCADE2.DAT` reads, `Start` skip, `init auto load.` and `AUTO LOAD : set slot 1` |
| `gtos_boot_eu` | `BOOT_EU` -> `GTOS_EU` | EU PAL 50 Hz | 640 / 640 | `PSLZ` unpack, `SYSTEM.DAT`/`STREAM.DAT`/`ARCADE2.DAT` reads, `Start` skip, `init auto load.` and `AUTO LOAD : set slot 1` |
| `gtos_sim_us` | `BOOT_US` -> `GTOS_US` | US NTSC 60 Hz | 1,200 / 1,200 | `SwCARD` auto-load (`AUTO LOAD : file not found.`), skip opening, title cursor `0 -> 2`, confirm `0 -> 1`, `Exec` into `GTMENU.EXE` at frame 947 (`0x8004CF4C`), `MENU_RAW.ARC` read |
| `gtos_sim_eu` | `BOOT_EU` -> `GTOS_EU` | EU PAL 50 Hz | 1,400 / 1,400 | `SwCARD` auto-load (`AUTO LOAD : file not found.`), select English, title cursor `0 -> 2`, confirm `0 -> 1`, `Exec` into `GTMENU.EXE` at frame 1,206 (`0x8004CF74`), `MENU_RAW.ARC` read |
| `gtmenu_browser_jp` | `BOOT` -> `GTOS` -> `GTMENU` | JP NTSC 60 Hz | 1,680 / 1,680 | `MENU_RAW.ARC`/`MENU_IMG.ARC` reads, `doc_list_ptr` `0 -> 0x801C26C0`, scripted D-pad/Cross/Triangle browsing across 7 pages (`map.htm -> home.htm -> GARAGE.HTM -> home.htm -> map.htm -> TOYOTA.HTM -> TOYOTA-NEW.HTM`, IDs `0 -> 1 -> 2 -> 110 -> 2 -> 1 -> 50 -> 51`) |
| `gtmenu_browser_us` | `BOOT_US` -> `GTOS_US` -> `GTMENU_US` | US NTSC 60 Hz | 1,850 / 1,850 | `MENU_RAW.ARC`/`MENU_IMG.ARC` reads, `doc_list_ptr` `0 -> 0x80191AB0`, 7-page Simulation browse (`0 -> 1 -> 2 -> 110 -> 2 -> 1 -> 50 -> 51`) |
| `gtmenu_browser_eu` | `BOOT_EU` -> `GTOS_EU` -> `GTMENU_EU` | EU PAL 50 Hz | 2,050 / 2,050 | `MENU_RAW.ARC`/`MENU_IMG.ARC` reads, `doc_list_ptr` `0 -> 0x80191AE0`, 7-page Simulation browse (`0 -> 1 -> 2 -> 110 -> 2 -> 1 -> 50 -> 51`) |
| `gtmain_race_jp` | `BOOT` -> `GTOS` -> `GTMAIN` | JP NTSC 60 Hz | 2,080 / 2,080 | `Exec` at frame 1,310 (`0x80064334`), `COURSE.DAT`/`CAR.DAT` reads, countdown `1 -> 0`, NTSC race clock `0 -> 100 -> 200`, `464,192` GP0 polygons (`640` distinct frames), driven throttle + right steering: RPM `600 -> 726`, `vel_y` `0 -> 651`, `fwd_speed` `0 -> 1284`, `speedo` `0 -> 1`, `course_dist` `198,460,020 -> 198,460,650` |
| `gtmain_race_us` | `BOOT_US` -> `GTOS_US` -> `GTMAIN_US` | US NTSC 60 Hz | 2,300 / 2,300 | `Exec` at frame 1,432 (`0x80063CE4`), `COURSE.DAT`/`CAR.DAT` reads, countdown `1 -> 0`, NTSC race clock `0 -> 100 -> 200`, `489,134` GP0 polygons (`686` distinct frames), driven throttle + right steering: RPM `600 -> 793`, `vel_y` `0 -> 536`, `fwd_speed` `0 -> 1064`, `speedo` `0 -> 1`, `course_dist` `198,448,040 -> 198,448,670` |
| `gtmain_race_eu` | `BOOT_EU` -> `GTOS_EU` -> `GTMAIN_EU` | EU PAL 50 Hz | 2,450 / 2,450 | `Exec` at frame 1,698 (`0x80063BE4`), `COURSE.DAT`/`CAR.DAT` reads, countdown `1 -> 0`, PAL race clock `0 -> 40 -> 80`, `471,768` GP0 polygons (`702` distinct frames), driven throttle + right steering: RPM `600 -> 870`, `vel_y` `0 -> 1164`, `fwd_speed` `0 -> 1287`, `speedo` `0 -> 1`, `course_dist` `198,448,040 -> 198,448,670` |

### Interactive predicate-driven driving scenarios (2 scenarios)

| Scenario | Rebuilt chain | Region & video | Steps (declared / compared) | Verified path, inputs, and watched state transitions |
| --- | --- | --- | ---: | --- |
| `gtmain_race_jp_interactive` | `BOOT` -> `GTOS` -> `GTMAIN` | JP NTSC 60 Hz | 2,400 / 2,493 | Predicate-gated `wait_until` transitions across `GTOS.EXE` (frame 215), `GTMAIN.EXE` (frame 1,052), and countdown `1 -> 0`; holds throttle 180 frames (asserts `race_clock > 1000`, `speedo > 20`, `rpm > 1500`), ramps right analog steering (`+14000`, 90 frames) and left analog steering (`-12000`, 90 frames) under throttle, brakes 45 frames (`Square`), re-accelerates 180 frames, triggers and closes the pause menu (`Start` twice), and holds throttle 90 frames (asserts `race_clock > 5000`, `speedo > 20`, `rpm > 1500`). Reaches `109 km/h`, `6,656 RPM`, `fwd_speed = 124,647`, `race_clock = 35,300` (`11.77 s`), `1,098,299` GP0 polygons, and `970` distinct frames. |
| `gt1_arcade_race_3d` | `BOOT` -> `GTOS` -> `GTMAIN` | JP NTSC 60 Hz | 2,335 / 2,335 | Seven staged reactive assertions across 13 `GTMAIN` RAM watches: `GTMAIN` unpack, green flag with player 1 active, full-throttle launch (`race_clock > 10000`, `speedo > 45`, `rpm > 4000`, `throttle == 4096`, `gear >= 1`, `fwd_speed > 50000`), signed right/left analog+digital steering sweeps (`steer < 0` then `> 0`), braking deceleration (`brake > 0`), and sustained 3D Lap 1 racing (`81 km/h`, `6,923 RPM`, 2nd gear, `>= 500` GP0 polygons/frame, non-black display luma). |

### Cold-boot and SPU-seeded `GTEND` scenarios (6 scenarios)

Because `GTEND.EXE` checks `GtosSpuState[+0x6BF4]` immediately after reading SPU RAM `[0x2000, 0xD3BF]`, cold boots test the fast-exit guard while SPU-seeded runs exercise live `STREAM.DAT` MDEC decoding and Root Counter 2 credits rendering:

| Scenario | Rebuilt executable | Region & video | SPU `0x2000` setup | Steps (declared / compared) | Verified path and watched state transitions |
| --- | --- | --- | --- | ---: | --- |
| `gtend_jp` | `GTEND` | JP NTSC 60 Hz | Cold (zeroed) | 140 / 140 | `ending_branch_byte == 0`, immediate `GTOS.EXE` load & `Exec` at frame 123 (`0x8006E648`) |
| `gtend_us` | `GTEND_US` | US NTSC 60 Hz | Cold (zeroed) | 120 / 120 | `ending_branch_byte == 0`, immediate `GTOS.EXE` load & `Exec` at frame 88 (`0x80045E80`) |
| `gtend_eu` | `GTEND_EU` | EU PAL 50 Hz | Cold (zeroed) | 100 / 100 | `ending_branch_byte == 0`, immediate `GTOS.EXE` load & `Exec` at frame 73 (`0x800461C8`) |
| `gtend_warm_jp` | `GTEND` | JP NTSC 60 Hz | Seeded `0xB3C0` B JP ending state | 630 / 630 | `STREAM.DAT` read, `movie_frame` `1 -> 2 -> 3`, `credits_scroll` `0 -> 2`, `Start` fade-out and `Exec` return to `GTOS.EXE` at frame 486 (`0x8006E648`) |
| `gtend_warm_us` | `GTEND_US` | US NTSC 60 Hz | Seeded `0xB3C0` B West ending state | 600 / 600 | `STREAM.DAT` read, `movie_frame` `1 -> 2 -> 3`, `credits_scroll` `0 -> 2`, `Start` fade-out and `Exec` return to `GTOS.EXE` at frame 457 (`0x80045E80`) |
| `gtend_warm_eu` | `GTEND_EU` | EU PAL 50 Hz | Seeded `0xB3C0` B West ending state | 410 / 410 | PAL `STREAM.DAT` read, `movie_frame` `1 -> 2 -> 3`, `credits_scroll` `0 -> 2`, `Start` fade-out and `Exec` return to `GTOS.EXE` at frame 390 (`0x800461C8`) |

Across the union of all 22 scenarios, **19 / 19** exerciseable retail disc files are read and verified (`ARCADE.DAT`, `ARCADE2.DAT`, `BG.DAT`, `CAR.DAT`, `CARCADE.DAT`, `CARINF.DAT`, `COURSE.DAT`, `GAMEFONT.DAT`, `GTMAIN.EXE`, `GTMENU.EXE`, `GTOS.EXE`, `MENU_IMG.ARC`, `MENU_RAW.ARC`, `MESSAGES.DAT`, `MUSIC.DAT`, `SOUND.DAT`, `STREAM.DAT`, `SYSTEM.DAT`, and `TITLE.DAT`).

## Relocation shiftability (`15/15` executables at `+0x100` and `+0x1000`)

All fifteen executables (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across Japan, North America, and Europe) relink cleanly with uniform-origin section shifts of `+0x100` and `+0x1000` under patched GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`).

**What uniform-origin rebasing proves — and what it does not:**

- **Proved:** Every main-RAM symbol reference in `.text`, `.rdata`, `.data`, and `.bss` resolves through ECOFF relocations rather than hardcoded `0x80xxxxxx` address literals, and no instruction, jump table, or data pointer depends on the retail `0x80010000` load origin.
- **Distinguished from intra-section padding insertion:** Rebasing the whole image uniformly shifts every section by the same offset while preserving the relative spacing between adjacent objects inside a section. Eliminating intra-section layout fragility requires separate per-unit checks — for example, consolidating `splash_draw()`, `splash_update()`, `splash_is_done()`, and `k_boot_splash_stage_sentinel[4]` into `src/BOOT/splash/splash.c` removed a real cross-unit `.data` adjacency dependency, whereas the three single-instruction `matrix_shift_left` stubs (`src/GTMAIN/math/gtmain_matrix_shift_left.s`, `src/GTMENU/math/matrix_shift_left.s`, `src/GTOS/math/matrix_shift_left.s`) explicitly depend on `.LNK` adjacency ahead of `matrix_shift_right` ([findings/compiler-forensics-and-shiftability.md](findings/compiler-forensics-and-shiftability.md#relocation-shiftability-1515-caught-a-real-cross-unit-data-adjacency-bug-in-boot)).

## Emulator timing model and explicit verification boundaries

The deterministic PlayStation emulator models hardware video, CD-ROM, timer, and DMA clocks while using simplified CPU timing:

- **Modelled:** NTSC field period (`571,192` cycles, 263 scanlines, VBlank at scanline 240), PAL field period (`680,582` cycles, 314 scanlines, VBlank at scanline 256), CD-ROM 2× (`225,792` cycles/sector, 150 sectors/s) and 1× (`451,584` cycles/sector, 75 sectors/s) streaming cadence, Root Counters 0 (dotclock), 1 (HBlank), and 2 (`sysclk / 8`), and DMA transfer timing (1 cycle/word MDEC/GPU/OTC, 4 cycles/word SPU, 24 cycles/word CD-ROM).
- **Simplified (not cycle-exact to retail silicon):** fixed 2 cycles per MIPS instruction (no I-cache miss or main-RAM wait-state model), no GTE/MUL/DIV pipeline stall cycles, and fixed CD-ROM command acknowledge (`25,000` cycles) and completion (`50,000` cycles) latencies.

**Explicit boundaries of what this suite does NOT verify:**

- **Not full-game path coverage:** The 22 scenarios cover boot, shell auto-load and language selection, Simulation HTML browsing, Arcade race start and interactive driving (throttle, steering ramps, braking, pause/resume), and cold/warm ending playback. They do not traverse every championship event, license exam, pit-stop cycle, tuning-shop purchase, 2P split-screen battle, Memory Card save/format/corrupt-card recovery, or replay save/load path (and disc files outside the 19-file union — `REPLAY.DAT`, `GAMEMENU.DAT`, `PITMENU.DAT`, and Western `MEASURE.QA` — are not read by these 22 scripts).
- **Not hardware-silicon audio waveform testing:** SPU verification compares register-write streams and SPU RAM contents rather than analog DAC waveforms.
- **Not arbitrary intra-section reordering:** Uniform-origin `+0x100`/`+0x1000` shiftability does not claim that arbitrary per-object shuffling inside a section preserves the 12 `.bss` layout container units or the 3 `matrix_shift_left` fallthrough stubs.

Proof: `config/gt/builds.tsv`, `src/BOOT/splash/splash.c`, `src/GTMAIN/math/gtmain_matrix_shift_left.s`, `src/GTMENU/math/matrix_shift_left.s`, `src/GTOS/math/matrix_shift_left.s`, `docs/build-identities.md`, `docs/findings/compiler-forensics-and-shiftability.md`.
