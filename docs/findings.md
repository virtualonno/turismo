# Findings

Every finding below is a measured fact about Gran Turismo's fifteen retail executables (`SCPS-10045`, `SCUS-94194`, `SCES-00984`, five programs each) or its three retail discs, anchored directly to binary bytes, ECOFF headers, and matched source in this repository. Where pre-release demo discs appear for context, they are marked explicitly as unmatched comparison specimens.

## Investigation dossiers

Nine deep-dive dossiers under `docs/findings/` examine regional differences, reward and RNG mechanics, compiler/linker forensics, Hi-Fi 60/50 Hz architecture, AI catch-up and vehicle dynamics, used-car economy and license rules, save/replay integrity plus hidden hooks, GTE hardware repurposing and lens flares, and Simulation Mode's binary-HTML UI engine and menu archives in full equation- and table-level detail:

| Dossier | Scope | Builds |
| --- | --- | --- |
| [Regional revision deltas](findings/regional-revisions.md) | PAL 50/25 Hz timing, `START_GTOS` 1.25× scaling, nested `MENU_IMG.ARC`, unit/currency splits, camera/HUD changes, and audio crossfader revisions | Japan, USA, Europe |
| [RNG, prize cars, and progression draws](findings/rng-and-prize-cars.md) | `17s + 17` LCG, `RCNT2` vs `timer_seed_west()`, 22-event prize table, Endurance/max-credit screen skips, self-tightening license thresholds, qualifying zero-interval risk, and 108-byte `garage_add_car_entry()` spill | Japan, USA, Europe |
| [Compiler forensics, linker alignment, and shiftability](findings/compiler-forensics-and-shiftability.md) | Four-toolchain fingerprints, `-mhard-float` integer register budget, `12 mod 16` ECOFF alignment proof, relocation shiftability witnesses, and latent UB inventory | Japan, USA, Europe |
| [GT Hi-Fi 60/50 Hz architecture and budget cuts](findings/gt-hifi-60fps-architecture.md) | 320×240p retention, 3 night courses and Japan's 6-slot leaderboard, dual independent unlocks, 6 budget cuts (with 33,552 B unused mirror OT), PAL `-32.96 ms/min` drift, and Western Arcade Hi-Fi `1.25×` speed anomaly | Japan, USA, Europe |
| [AI catch-up mechanics, slipstream wakes, and vehicle dynamics defects](findings/ai-catchup-and-vehicle-dynamics.md) | 3-mode catch-up and 88-event inventory, Mode 0 collision-mass bias (`22.19%`), Western 2P `1.500×` boost, 8-zone radar, spin-recovery FSM, `-75%` drag/downforce slipstream, 8-surface table, `150.0 km` sheen decay, and 9 vehicle dynamics bugs | Japan, USA, Europe |
| [Used-car economy, parts bytecode, and license test rules](findings/used-car-economy-and-license-rules.md) | 600-day calendar with 9-day opening window, 4 B `UsedCar` format, 50%/60% resale with zero part equity, 32-bit `apply_part_commands()` bytecode and non-commutative torque truncation, traded `PART_BRAKE_CONTROLLER` omission, 4 license modes, `5.7%` wall-impact anisotropy, and A-7's invisible dummy car | Japan, USA, Europe |
| [Save EDC flaws, replay RLE limits, and hidden developer hooks](findings/saves-replay-compression-and-hidden-hooks.md) | Non-linear `calc_edc()` OR bug (`"GT01"`/`"GT00"` `0xA597` collision), destructive `replay_header_verify_edc()`, 11-state `LIBCARD` FSM, compaction/`owned_parts` tails, zero-margin `8183 + 9 = 8192` replay RLE with final-frame drop, `force = 0` bypass, EU BGM bug, and uncalled-function inventory | Japan, USA, Europe |
| [GTE hardware repurposing, adaptive subdivision, and lens flares](findings/gte-hardware-repurposing-subdivision-and-flares.md) | `LLM`/`LCM` 4-plane frustum culling, swapped `(lz1, lx1)` `RT`/`LLM` 2D wall raycasting, `GTE_LLV0BK`–`GTE_LLV2BK` reflection UVs, FT3/FT4 scratchpad subdivision (`|area1 - area2| >= 2048` + T-junction fillers), 392 B 13-packet `OFX`/`OFY` hexagonal flares, `H >= 0x183` telephoto LOD promotion, `4 × OP0` road quad classification, and culling HUD | Japan, USA, Europe |
| [Binary-HTML UI engine, directional navigation, and menu archives](findings/binary-html-ui-engine-and-menu-archives.md) | 23-opcode binary-HTML bytecode VM, 651-row dispatch table (`gtf-special-112.htm` duplicate, triple `id = 87` Chevrolet alias, null `strcasecmp`, unterminated scans, stack `heap_free` in `<A>`), Q12 `cos²(theta) / dist` cone navigation, `(old * 2 + dst) / 3` stall-snap glide, 17-packet `32×1` interlaced `MoveImage` cursor backing store, nested 6-language `MENU_IMG.ARC`, and 11 KiB RAM-end wraparound bug | Japan, USA, Europe |

## Sony's `3.7-unix` Runtime Library provenance (NEWS-OS ECOFF)

Four libraries linked by the five Japanese executables (`LIBCARD.A`, `LIBCD.A`, `LIBETC.A`, and `LIBPRESS.A`) come from Sony's Unix (NEWS-OS) ECOFF build of PlayStation Programmer Tool Runtime Library 3.7 rather than the PC PsyQ-kit 3.7 or 4.1 `.LIB` archives.

Direct inspection of those four archives establishes their format and toolchain provenance. They are standard Unix `ar` archives with a big-endian symbol directory (`__________EBEL_`), holding `ecoff-biglittlemips` objects (big-endian ECOFF headers with `f_magic = 0x0162` wrapping little-endian MIPS I code). Every member across all four archives (18 in `LIBCARD.A`, 26 in `LIBCD.A`, 8 in `LIBETC.A`, 7 in `LIBPRESS.A`) carries optional-header and symbol-header `vstamp = 0x020b` (2.11), matching Sony NEWS-OS MIPS tools v2.11 staged under NEWS-OS 4.2.1R. Within that set, `LIBETC`, `LIBCD`, and `LIBPRESS` match GNU C 2.6.0 (`-O2 -G0 -mmips-as -fsigned-char -mhard-float`) assembled by Sony NEWS-OS MIPS `as` v2.11 (which performs basic-block `lui` scheduling distinct from both `ASPSX` and GNU `as`), whereas `LIBCARD` (`INIT` carries the unreferenced static `__ps_libinfo__`) exhibits Sony NEWS-OS MIPS native `cc` v2.11 stack-frame conventions.

Version stamps split cleanly between Japan and the West:

- `LIBCD:BIOS`: all five Japanese unpacked executables embed `$Id: bios.c,v 1.81 1996/12/16 06:24:14 makoto Exp $` with library ID words `0x0c047350, 0x003799da`, whereas all ten North American and European executables embed 4.2's `$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp $` (`0x21047350, 0x004237ad`). This stamps `LIBCD`'s BIOS interface source revision, not a console BIOS or disc revision.
- `LIBETC:INTR`: Japan embeds `$Id: intr.c,v 1.74 1996/12/04 07:30:16 makoto Exp $` without the 1997 copyright banner; North America and Europe embed `$Id: intr.c,v 1.76 1997/02/12 12:45:05 makoto Exp $` with `"Library Programs (c) 1993-1997 Sony Computer Entertainment Inc., All Rights Reserved."`.

Basis: source, toolchain, build-diff
Builds: japan; usa; europe
Proof: Sony `3.7-unix` archives `LIBCARD.A` (`346ab99e...`), `LIBCD.A` (`bf610269...`), `LIBETC.A` (`dd7cee27...`), `LIBPRESS.A` (`cf06c00d...`), `src/lib/cd/bios.c`, `src/lib/etc/intr.c`, `src/lib/card/init.c`, `src/lib/etc/intr_vb.c`.

## In-house SGI IDO C 7.1 sound driver in the own-code region

Every executable except `BOOT` (`GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across all three regions, 12 executables in total) links an in-house 24-voice SPU sound driver inside its own-code region: immediately before Sony's Runtime Library in `GTOS`, `GTMAIN`, and `GTEND`, and ahead of `GTMENU`'s remaining game units (`GTMENU` audio ends at `0x8002F968` JP, `0x800304CC` US, and `0x800304E4` EU while Sony's library begins at `0x80040C9C`, `0x80041A3C`, and `0x80041A50`). `GTEND` links the 24-voice SPU core and `"INST"` bank loader without the `"SEQG"` sequencer.

Unlike the rest of the game (built with GNU C 2.7.2), the driver's machine code uses `or`-based register moves, strict ANSI C89 register allocation, and SGI MIPS C instruction scheduling. Compiled from strict C89 source with SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`), its 20 C code modules reproduce byte for byte alongside 3 lookup-table C units and 8 hand-written CPU-side MIPS assembly voice-driver units (`src/sound/sound_init.c` through `src/sound/voice_start.s`). In `GTMAIN`, the 17 linked IDO C objects each have `.text` padded to a multiple of 16 bytes, yet start at addresses `8 mod 16` in Japan and North America and `12 mod 16` in Europe, proving the linker placed even ELF32 IDO objects on 4-byte section boundaries (Europe's `12 mod 16` rules out both 16-byte and 8-byte alignment caps).

Basis: source, toolchain, build-diff
Builds: japan; usa; europe
Proof: `src/sound/sound_init.c`, `src/sound/sound_update.c`, `config/gt/GTEND.LNK`, `config/gt/GTEND_US.LNK`, and the twelve configured spans in [building.md](building.md#sgi-ido-c-71-sound-driver).

## GNU `ld` 2.9.1 MIPS ECOFF 4-byte section alignment vs stock 16-byte padding

Stock GNU binutils (2.7 through 2.9.1) sets ECOFF input section alignment to 16 bytes unconditionally in BFD's `_bfd_ecoff_new_section_hook`. Linking Gran Turismo's objects with stock GNU `ld` 2.8.1 or 2.9.1 misaligns every Sony library module from the first one (0 of 48 modules at their original addresses in Japanese `BOOT`, shifted by +4 bytes at the first boundary).

Changing that one alignment rule to 4 bytes for input sections while keeping 16-byte alignment for `COMMON` blocks (`ecoff-align4`) reproduces every library module address, `.rdata`/`.data`/`.bss` anchor, symbol definition, and linker boundary (`etext`, `_fdata`, `edata`, `_fbss`, `_gp`, `end`) across all 15 executables. Forcing `COMMON` blocks to 4-byte alignment via an MRI `ALIGNMOD 4` script shifts `_que` to `0x8007AF24` and `end` to `0x8007B0A4` in Japanese `BOOT` instead of the retail `0x8007B0B0`. The patched linker also links raw ELF32 SGI IDO 7.1 sound objects directly without `objcopy -O ecoff-littlemips` (which corrupts MIPS relocations in IDO 7.1 objects). Both GNU `ld` 2.8.1 and 2.9.1 produce identical loaded images across all 15 executables on a 32-bit host (matching the 32-bit `unsigned long` BFD symbol hash of 1997 i386/MIPS hosts), so matching layouts do not single out one historical `ld` version.

Pairing `ecoff-align4` with a 4-byte-aligned MIPS ECOFF assembler (`gnu-as-2.8.1-ecoff-align4`) eliminates every standalone `.rdata`/`.data` padding object and `asm(".rdata")` directive across all fifteen executables. Recovering multi-function translation units such as `src/GTMAIN/hud/championship_standings_draw.c` under GCC 2.7.2's `-O2 -fno-strength-reduce -fno-rerun-cse-after-loop` recipe (`o2_hf_nosr_nr` in `config/gt/flags.tsv`), where `championship_result_theme()`'s `.align 3` switch table generates Japan's exact +4-byte `.rdata` padding at `0x8008A094` while emitting 0 bytes in North America and Europe, allows all 15 executables to link byte for byte from source (retaining 12 `.bss` container units for GNU `ld` `COMMON`/`.bss` ordering plus two explicit 4-byte `.data` alignment pad words — `s_gtmain_west_pit_records_pad` in `src/GTMAIN/pit/gtmain_west_pit_records.c` and `s_gtmain_license_records_pad` in `src/GTMAIN/ui/gtmain_jp_strings.c` — and the mini-CRT slots in `src/crt/`).

Basis: toolchain, build-diff
Builds: japan; usa; europe
Proof: Patched GNU `ld` 2.9.1 `ecoff-align4` (SHA-256 `dde2f1c1c93dae8282eb875c12e8c634e737c0d3f61210656b696969115ab9aa`), `gnu-as-2.8.1-ecoff-align4`, `src/GTMAIN/hud/championship_standings_draw.c`, `championship_result_theme()`, and byte-exact links across all 15 executables.

## Custom 4-entry `LIBGPU:SYS` queue and split `GTEND` library version

Fourteen of the fifteen retail executables link a custom build of Sony's Runtime Library 4.1 `LIBGPU:SYS` absent from any known retail SDK archive. It carries RCS stamp `$Id: sys.c,v 1.135 1997/09/02 13:37:26 noda Exp $` and library ID `gpu_id = { 0x19077350, 0x114085b3 }`. Instead of Sony's standard 64-entry GPU command queue (`_que[64]`, 6,144 bytes in `.bss`/common), Gran Turismo's build compiles with `GPU_QUE_SIZE = 4` (`_que[4]`, `0x180` = 384 bytes), saving 5,760 bytes of RAM per executable (`src/lib/gpu/sys.c`). Every one of those fourteen executables pairs this custom 4.1-q4 `SYS` with `LIBGPU` `P00` and `P01` from Runtime Library 4.2 (which 4.1 lacked).

Japanese `GTEND.EXE` is the sole exception: it links Sony's older 3.7 Unix `LIBGPU` (`sys.c` v1.129 dated `1996/12/25`, with the full 64-entry `_que` common, reconstructed in `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, and `src/lib/gpu/prim_37.c`). North American and European `GTEND.EXE` were rebuilt against the same 4.1-q4 `SYS` plus 4.2 `P00`/`P01` stack as the other programs.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c`, `config/gt/GTEND.LNK`, `config/gt/GTEND_US.LNK`.

## Unarchived pre-4.2 Japanese `LIBPAD` vs `4.2-patches` Western `LIBPAD`

All five Japanese executables link an unarchived pre-4.2 `LIBPAD` carrying stamp `0x1a0c7350` / `0x1041ac0a` (9,264 B `.text`, 32 B `.rdata`, 112 B `.data`, 688 B `.bss`, 48 B common); its 2,316 instructions are byte-identical (with relocations masked) across `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`. All ten North American and European executables upgrade to Sony's `4.2-patches` `LIBPAD.LIB` (SHA-256 `eb41454b3678fdeee1065ff2c892882cdeadd1d04c9d8ad0c7a7c8ba41012fc4`), linking all seven modules (`PADPORTD`, `PADENTRY`, `PADMAIN`, `PADSEQD`, `PADCMD`, `WAITRC2`, `PADIF`) at the head of the Sony library region.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c`, `src/lib/libpad/waitrc2.c`, Sony Runtime Library `4.2-patches` `LIBPAD.LIB` (`eb41454b...`).

## Self-extracting `PSLZ` executable packer

All fifteen retail executables on the three discs are wrapped in the same in-place backward LZ77 self-extractor (`PSLZ`). Each carries an identical 90-word decompression stub (after its 2-word `lui $a0` / `ori $a0` descriptor load at `pc0`), preceded by a 7-word (`0x1C`-byte) descriptor beginning with ASCII `"PSLZ"` (`50 53 4C 5A`, little-endian word `0x5A4C5350`).

One greedy backward encoder configuration reproduces all fifteen packed disc files byte for byte (changing any tested parameter by ±1 breaks at least one of the 15 executables, though matching the corpus does not prove uniqueness over equivalent encoders):

- Parse direction and match bounds: greedy backward parse from the last byte of the unpacked text downward to byte 0; match lengths 3–258 bytes over a sliding window up to 32,768 bytes (`0x8000`).
- Distance encoding: 1-byte distance (`0..127`) for offsets 1–128, or 2-byte big-endian distance with bit 7 (`0x80`) set for offsets 129–32,768. A 3-byte match is emitted only within the 1-byte distance (`<= 128` bytes); longer-distance 3-byte matches fall back to literals.
- Hash-chain search: scans earlier positions sharing the next two bytes, nearest first, capping the chain at 128 candidates (reduced to 32 once a match of 8 or more bytes is found) and stopping immediately at a match of 128 or more bytes; ties prefer the nearest match.
- Header and padding: packed `t_size` includes 2,048-byte CD sector rounding. Compressed bytes start at `0x80010000`, descriptor word 3 points to the last stream byte before 4-byte alignment padding, the `0x1C`-byte descriptor and `0x170`-byte stub (`0x18C` bytes total) follow, and trailing zero padding extends to the sector boundary (`d_addr` names the end of the rounded loaded body and `d_size` records the trailing padding byte count).

Basis: retail-media, toolchain
Builds: japan; usa; europe
Proof: Packed vs unpacked SHA-256 tables in [build-identities.md](build-identities.md) and `PSLZ` header fields in the three retail discs.

## Cross-executable persistence via SPU RAM (`0x2000`)

Because Gran Turismo's five executables overwrite main RAM starting at `0x80010000` on every mode transition via BIOS `A(0x43)` (`Exec`), persistent game state is transferred through the PlayStation's 512 KiB SPU audio RAM across byte addresses `[0x2000, 0xD3BF]` inclusive (`0xB3C0` = 46,016 bytes in `include/system/gtos_state.h`).

Before any `Exec` handoff (`src/BOOT/cd/cd_load_store.c`, `src/GTEND/ending/gtos_state_save.c`), the outgoing program adds elapsed seconds to record offset `+0x40` (payload offset `+0x3C`), stamps its little-endian integer magic (`0x47544F53` `"GTOS"`, bytes `53 4F 54 47`, in Japan; `0x47546F73` `"GTos"`, bytes `73 6F 54 47`, in North America and Europe), computes the 32-bit EDC over `[0, offsetof(checksum))` (`src/BOOT/input/pad_vsync.c`), zeroes all 24 SPU voice volume registers (`0x1F801C00`), and DMAs all `0xB3C0` bytes (including trailing pad) into SPU RAM with `SpuWrite`. On startup (`src/GTEND/ending/credits_layout_build.c`, `src/GTMENU/audio/gtmenu_spu_state_load.c`), the incoming program DMAs `0xB3C0` bytes back via `SpuRead` and checks both magic and EDC over `[0, offsetof(checksum))` (trailing pad is transferred, not required to be zero). On mismatch, the loader zeroes the block and immediately reinstates the regional magic.

Basis: source, runtime
Builds: japan; usa; europe
Proof: `include/system/gtos_state.h`, `src/BOOT/cd/cd_load_store.c`, `src/BOOT/input/pad_vsync.c`, `src/GTEND/ending/credits_layout_build.c`, `src/GTEND/ending/gtos_state_save.c`, `src/GTMENU/audio/gtmenu_spu_state_load.c`, `src/GTMENU/audio/gtmenu_spu_state_save.c`.

## `MEASURE.QA` outer-edge file and Western localization restructure

Comparing the ISO 9660 manifests of all three retail discs shows two storage changes in the Western releases. Both North America and Europe add a 27,648,000-byte (26.37 MiB) file named `MEASURE.QA` at the outer edge of the disc (LBA 281,277 in USA, LBA 279,820 in Europe, identical SHA-256 `f4c77051ab98f1ac6105bc3d3f284bbb9369ddaa6a64e8a333ebc1d1e2b9c76c`, timestamp `1998-04-02T11:51:37+09:00`). Simultaneously, moving shell text and title resources out of `GTOS.EXE` into `GAMEFONT.DAT`, `MESSAGES.DAT`, and `TITLE.DAT` shrank unpacked `GTOS.EXE` by over 100 KiB while allowing Europe's five languages (English, French, German, Spanish, and Italian) to share one executable.

Basis: retail-media, build-diff
Builds: japan; usa; europe
Proof: Retail disc ISO 9660 manifests for `SCPS-10045`, `SCUS-94194`, and `SCES-00984`.

## Five live developer debug flags and telemetry HUD in `GTMAIN`

Every retail `GTMAIN.EXE` (Japan, North America, and Europe) links a 12-byte static control array `menu_panel_flags[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 }` (`src/GTMAIN/cars/wheel_icon_tim.c`). No retail code writes to it, yet five of its bytes have active readers across the race engine (`+8` is sampled once at race initialization, and `+3` is passed into the race frame loop):

| Offset | Symbol | Default | Effect when modified in RAM | Call site |
| ---: | --- | ---: | --- | --- |
| `+0` | `g_gtmain_dbg_disable_sky_flag` | `0` | Nonzero disables sky-dome rendering in `draw_sky_mesh()`. | `src/GTMAIN/render/sky_draw_mesh.c` |
| `+1` | `g_gtmain_dbg_disable_track_pass` | `0` | Nonzero disables trackside course-object rendering (`draw_course_objects()`). | `src/GTMAIN/race/race_frame_loop.c` (`draw_race_viewport()`) |
| `+3` | `g_gtmain_dbg_race_loop_flag` | `0` | Passed to `run_frame_loop()` (`+0x24`): nonzero skips `DrawSync(0)` and issues `ResetGraph(1)` after VSync, aborting overrun GPU drawing instead of dropping frames. | `src/GTMAIN/race/race_frame_loop.c`, `src/GTMAIN/video/frame_loop.c` |
| `+4` | `g_gtmain_dbg_course_stats_flag` | `0` | Nonzero draws a live course-culling telemetry overlay in the top-left corner (`"V:%2d C:%2d L:%2d B:%2d M:%08X"`: visible, clipped, LOD, total blocks, and 32-bit visibility mask). | `src/GTMAIN/course/course_blocks_draw.c` |
| `+8` | `g_gtmain_start_countdown_enable` | `1` | Sampled at race initialization; zero sets `start_countdown_seconds = 0`, launching every race immediately. | `src/GTMAIN/race/race_grid_init.c` |

All three `GTMAIN.EXE` builds also retain unreferenced `.rdata` overflow-assertion strings in the car and course renderers (`"CAROBJDRAWTMP(%d) >= 1024\n"`, `"CARCLIPSAVETMP(%d) > PFDIVWORK\n"` in `src/GTMAIN/cars/gtmain_car_dbg_rdata.c`, and `"Error: CRSDRAWTMP(%d) >= 1024bytes\n"` in `src/GTMAIN/course/gtmain_crs_dbg_rdata.c`).

For comparative context (unmatched pre-release demo specimens): the August 1997 Test Drive demo's array slot 7 gates unrestricted course enumeration, and the November 1997 Taikenban demo exposes a packet-budget telemetry HUD. Demo diagnostic strings such as `"CarPickupRandom"` or an unreferenced message naming `__load` establish developer vocabulary without proving exact retail symbol names or callers.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/cars/wheel_icon_tim.c`, `src/GTMAIN/render/sky_draw_mesh.c`, `src/GTMAIN/race/race_frame_loop.c`, `src/GTMAIN/video/frame_loop.c`, `src/GTMAIN/course/course_blocks_draw.c`, `src/GTMAIN/race/race_grid_init.c`, `src/GTMAIN/cars/gtmain_car_dbg_rdata.c`, `src/GTMAIN/course/gtmain_crs_dbg_rdata.c`.

## Uncalled routines, dormant Western code, and retail TTY diagnostics

Inspection across all fifteen linked executables surfaces several unreachable routines, dormant screens, and live TTY `printf` calls shipped in retail:

- `ending_play_sound_entry()` (`src/GTEND/ending/ending_pad_reset.c`, playing an entry from a 20-byte sound table) and `mc_set_draw_callback_gtos()` (`src/GTOS/memcard/mc_setup_current_replay_save.c`, assigning `MemoryCardState::draw_func`) have zero static callers or table entries in any executable.
- In Japan, `load_race_params()` (`src/GTMAIN/race/race_entries.c`) logs `"Race Paramater Number = %d %08X\n"` (sic) and dumps 32 bytes through `hex_dump()`. North America and Europe remove that call site, leaving `hex_dump()` and its static helper `hex_dump_line()` (`src/GTMAIN/system/hex_dump.c`) linked with no caller in both Western `GTMAIN.EXE` binaries.
- North American `gtos_main_loop()` (`src/GTOS/screens/title_screen.c`) passes `skip_language = 1` to `language_select()`, bypassing the language picker, yet links the complete 5-option `language_select_update()` and `language_select_draw()` routines (`src/GTOS/memcard/auto_load_step_west.c`) alongside Europe's screen.
- North American `BOOT` still calls `show_region_screen()` (`src/BOOT/splash/splash.c`) and retains `RECT vram_clear_rect = { 0, 0, 640, 512 };` in `.data`, even though its body does nothing beyond reserving a 16-byte stack frame.
- Rather than linking stock `libgcc.a`'s `__divdi3`, `GTMENU` and `GTMAIN` wrap `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`) with a custom `__divdi3()` (`src/GTMENU/math/divdi3.c`, `src/GTMAIN/camera/race_camera.c`) that checks `if (v == 0)`, reads `$31` (`$ra`), calls `printf("Division by Zero, called by %08X\n", ra)`, and returns `0`.
- Retail executables still write debug lines to the PlayStation TTY: `"drug name %d <%s><%s>\n"` (0–400 m / 0–1000 m machine-test record entry in `src/GTMAIN/results/speed_test_result.c`), `"Race Paramater Number = %d %08X\n"` (JP `src/GTMAIN/race/race_entries.c`), `"kanji cache area : %x (size=%x)\n"` (`src/GTOS/ui/menu_setup_ot_buffers.c`), and startup heap bounds in Western `GTOS` (`src/GTOS/system/main.c`).

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTEND/ending/ending_pad_reset.c`, `src/GTOS/memcard/mc_setup_current_replay_save.c`, `src/GTMAIN/system/hex_dump.c`, `src/GTMAIN/race/race_entries.c`, `src/GTOS/screens/title_screen.c`, `src/GTOS/memcard/auto_load_step_west.c`, `src/BOOT/splash/splash.c`, `src/GTMENU/math/divdi3.c`, `src/GTMAIN/results/speed_test_result.c`, `src/GTOS/ui/menu_setup_ot_buffers.c`, `src/GTOS/system/main.c`.

## Verified bugs preserved in the matched code

Matching the retail bytes surfaced eight code defects shipped in the retail executables. All eight are proven statically from matched source across the retail binaries; three (`_crt_start()`, `archive_read_header()`, and `update_car_audio()`) are additionally confirmed under live deterministic execution ([runtime-verification.md](runtime-verification.md)):

- **Off-by-one `.bss` clear and Japanese saved `argc`/`argv` wipe (`src/crt_start.c`):** `_crt_start()` clears `.bss` downward with `while (p >= (long *)_fbss) *--p = 0;`. Using `>=` instead of `>` runs one extra iteration at `p == _fbss`, zeroing the 4 bytes immediately before `_fbss` (the last word of `.data`). In Japan, `g_crt_main_argc` and `g_crt_main_argv` lie in uninitialized `COMMON`/`.bss`, so the clear loop wipes those saved globals immediately after storing them (`_crt_start()` still passes its own `argc`/`argv` parameters to `main(argc, argv)`, so `main` does not necessarily receive zero, but later readers of the globals see zero). North America and Europe initialize both globals to `0` so they live in `.data`, while keeping the `>=` off-by-one clear.
- **Unreachable `mode == 37` check in Western PAL display setup (`src/BOOT/graphics/disp_mode.c`):** `disp_set_mode()` masks `int mode = flags & 7;` at entry (restricting `mode` to `0..7`), then under `GT_LOCALE_WEST` tests `if (mode == 7 || mode == 37)` to choose `screen.y = 0x10` vs `0x18`. Because `mode` can never equal 37 (the raw `flags` value `0x20 | 5` passed by EU `show_region_screen()`), the `mode == 37` test is unreachable and EU mode 37 always falls through to `screen.y = 0x18`.
- **Double-drawn license medal icons in Western `GTMENU` (`src/GTMENU/widgets/menu_status_widgets.c`):** When drawing best-time text on the License Center summary screen, Western builds call `draw_menu_icon(ot, (short)x, (short)y, idx + 19)` inside `if (show_times)` and immediately emit the same icon a second time in the following `if (results[i] != 0)` block.
- **Stack-buffer and 2 MiB RAM-end over-read in `archive_read_header()` (`src/common/cd/archive_read_header.c`):** When called with `buf == 0 && size == 0` (the self-allocating path used by `menu_img_open()` in `src/GTMENU/ui/menu_img_open.c`), `archive_read_header()` reads the first 2,048-byte sector into `char sector[2048]` on the stack, computes `size = count * sizeof(ArchiveEntry) + 16`, allocates `size` bytes on the heap, and copies `crt_memcpy(buf, sec, size)` before checking `if (size <= 2048)` to read the remaining sectors from disc. When Japanese `GTMENU` opens `MENU_IMG.ARC` (1,148 entries, `size = 0x35e0` = 13,792 B) near the top of the `0x801FFF00` stack, copying 13,792 bytes from `sector[2048]` over-reads 11,744 bytes past the stack buffer and 11,264 bytes (`0x2c00`) past the end of 2 MiB main RAM (`0x80200000`), wrapping through the PlayStation's 8 MiB RAM mirror into `0x80000000..0x80002bff` before `cd_read_sync()` overwrites bytes `[2048..13792)`.
- **Negative right-shift in `update_car_audio()` Doppler calculation (`src/GTMAIN/audio/race_audio_banks.c`) and `camera_update()` (`src/GTMAIN/camera/race_camera.c`):** `vector_scale_to_short()` (`src/GTMAIN/math/vector_subtract.c`) returns a negative shift count when scaling small vectors upward (such as `-13` for near-stationary velocity at race start and `-4` during early acceleration), yet both `update_car_audio()` (`dist = (dist >> shift1) >> 4;` and `car_speed = (car_speed >> shift2) >> 4;`) and `camera_update()` (`len >>= shift;`) omit unary negation in the `< 0` branch. On the MIPS R3000A, `srav` masks the shift count modulo 32 (`-13 & 31 = 19`, `-4 & 31 = 28`), collapsing slow car and camera speeds to 0 instead of scaling them up.
- **Unreachable replay-angle branch in `camera_update_driver()` (`src/GTMAIN/camera/race_camera.c`):** Computing `mode = (unsigned char)(buttons & 0x100);` truncates bit 8 (`0x100`) to `0` in an 8-bit `unsigned char`, so `if (!mode)` always holds and the `else { camera_update_replay_angle((char *)cam); }` branch is dead code across all three retail releases.
- **108-byte `EQUIP` template copy into 96-byte `GarageCar` slots (`src/GTMENU/widgets/item_list.c`):** Unlike `GTMAIN`'s `garage_add_car()` (which copies 96 bytes), `GTMENU`'s `garage_add_car_entry()` copies `108` bytes from `CARINF.DAT`'s `EQUIP` preset table into `state->records[index]` (stride 96 bytes), spilling 12 bytes into `records[index + 1]` on slots `0..98` and 12 bytes past `garage[99]` into the start of `owned_parts[0x428]` when purchasing a 100th car.
- **Self-tightening license Gold/Silver targets and Endurance/max-credit prize-screen skips (`src/GTMAIN/license/license_briefing.c`, `license_record.c`, `gt_event_record.c`):** `evaluate_license_test_result()` reads Gold and Silver thresholds live from `records[0].time` and `records[1].time` of the mutable 8-entry leaderboard that `license_store_result()` inserts new records into, so beating `"G.T.GOLD"` raises the Gold bar to the player's own record and demotes `"G.T.GOLD"` to Silver. Separately, `award_race_prize()` calls `prize_result_menu()` only `if (amount != 0)`, silently skipping the reveal screen after adding a prize car on all three Endurances (`purse[7] == 0`) or max-credit accounts (`2,000,000,000` stored units), and `generate_qualifying_times()` (`src/GTMAIN/ai/opponent_qualify.c`) computes `interval = (unsigned int)lcg_next(state) % 500` without a nonzero floor before `% interval`.

Basis: source, runtime (`_crt_start()`, `archive_read_header()`, `update_car_audio()`)
Builds: japan; usa; europe
Proof: `src/crt_start.c`, `src/BOOT/graphics/disp_mode.c`, `src/GTMENU/widgets/menu_status_widgets.c`, `src/common/cd/archive_read_header.c`, `src/GTMENU/ui/menu_img_open.c`, `src/GTMAIN/audio/race_audio_banks.c`, `src/GTMAIN/camera/race_camera.c`, `src/GTMAIN/math/vector_subtract.c`, `src/GTMENU/widgets/item_list.c`, `src/GTMAIN/license/license_briefing.c`, `src/GTMAIN/license/license_record.c`, `src/GTMAIN/race/gt_event_record.c`, `src/GTMAIN/ai/opponent_qualify.c`.

## Four compiler and assembler toolchains across 15 executables

Reproducing all 15 executables combines four distinct compiler/assembler recipes across three compiler families (GCC, SGI IDO C, and Sony NEWS-OS MIPS native `cc`):

1. Game and mini-CRT C code matches Polys Entertainment's Unix MIPS GNU C 2.7.2 build (reproduced here via codegen-equivalent Win32 `CC1PSX.EXE` from SN Systems' PsyQ 4.1 kit, not a claim that Polys Entertainment ran the Win32 binary) and 4-byte-aligned MIPS ECOFF GNU `as` 2.8.1 with `-G0 -mmips-as -fsigned-char` across two `-mhard-float` zones (`-O1 -fschedule-insns -fschedule-insns2` baseline and `-O2` zone, plus scoped `-fforce-addr`, `-fno-strength-reduce`, `-fno-rerun-cse-after-loop`, and `-msoft-float` recipes in [building.md](building.md#game-c-compiler-and-per-unit-recipes)). `.sdata` and `.sbss` are empty in all 15 executables (`-G0`; no code addresses `$gp`, though the linker sets header `gp0 = ceil16(_fbss) + 0x8000`).
2. The in-house 24-voice SPU sound driver (`src/sound/`) uses SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) for 20 code modules (plus 3 lookup-table C units) linked as raw ELF32 objects on 4-byte section boundaries by `gnu-ld`, paired with 8 hand-written CPU-side MIPS assembly units ([assembly.md](assembly.md#cpu-side-mips-spu-voice-driver-units)).
3. Japan's Sony `3.7-unix` NEWS-OS archives match GNU C 2.6.0 plus Sony NEWS-OS MIPS `as` v2.11 (`LIBETC.A`, `LIBCD.A`, `LIBPRESS.A`, and JP `GTEND`'s `LIBGPU`), while `LIBCARD.A` (`src/lib/card/card.c`, `init.c`) matches Sony NEWS-OS MIPS native `cc` v2.11 (`ccom2.11`/`uopt2.11`/`ugen2.11`/`as12.11`).
4. Sony Runtime Library 4.1, 4.2, and `4.2-patches` match Cygnus/Sony GCC 2.7.2 (`-O2 -G0 -fsigned-char -mmips-as`, divide-by-zero traps enabled) and Unix MIPS `as`.

Basis: source, toolchain
Builds: japan; usa; europe
Proof: `config/gt/tools.tsv`, `config/gt/flags.tsv`, `config/gt/libraries.tsv`, `src/sound/sound_init.c`, `src/lib/card/card.c`, `src/lib/gpu/sys_37.c`.

## Custom mini-CRT and shared cross-executable infrastructure

Because each of the five executables loads standalone at `0x80010000` with only PlayStation BIOS kernel vectors surviving outside the overwritten program, every program links Polyphony's mini-CRT and core engine infrastructure directly.

Hand-written `_start` in `src/start.s` (`0x80010000`–`0x8001008C`) saves caller `$s0`–`$s7`, `$sp`, and `$ra`, switches `$sp` if `g_crt_stack_top` is nonzero, and jumps to ANSI C89 `_crt_start()` in `src/crt_start.c` (starting at `0x8001008C`, exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`). `_crt_start()` records section extents, clears `.bss`, calls `crt_runtime_init()`, invokes `main(argc, argv)`, and hands its return code to `crt_exit()` (`__do_global_dtors()` then `_crt_exit` via BIOS `A(0x06)` in `src/crt/_exit.s`); `_crt_return` in `src/start.s` restores saved registers for returning to a parent loader.

The mini-CRT spans `include/gt_crt.h`, `src/crt/` (13 `.c` units plus `_exit.s`, including `exit.c`, `ctors.c`, `guard.c`, `heap.c` with its 16 KiB `.comm` buffer, and `libgcc2.c` in `GTMENU`/`GTMAIN`), the five `src/common/memory/heap_*.c` allocator units, `crt_vsprintf()`/`crt_sprintf_gtos_alias()`, `path_resolve()`, `crt_getcwd()`, compiled C89 `crt_memset()` (using `PSX_SWR`/`PSX_SWL`), and four hand-written word-aligned MIPS assembly string routines (`crt_strcpy.s`, `crt_strcmp.s`, `crt_strlen.s`, `crt_strrchr.s`; 39 mini-CRT routines, 6,212 B per region in `GTMAIN`). Alongside the mini-CRT and the shared sound driver, all five programs link matching copies of the ISO 9660 directory loader, `@(#)GT-ZIP` forward LZ77 decoder, `GtosSpuState` SPU-RAM transfer and 32-bit EDC, ordering-table pools, VSync callbacks, controller polling, and BIOS `A(0x43)` trampolines; `GTOS` and `GTEND` both link the GTE `LZCS`/`LZCR` MDEC video decoder and CD-XA streaming controller.

Basis: source, runtime
Builds: japan; usa; europe
Proof: `src/start.s`, `src/crt_start.c`, `src/crt/exit.c`, `src/crt/ctors.c`, `src/crt/_exit.s`, `src/crt/heap.c`, `src/GTMAIN/crt/crt_sprintf.c`, `config/gt/BOOT.LNK`, `config/gt/GTEND.LNK`.

## Race physics, catch-up, assist, and regional gameplay mechanics in `GTMAIN`

Code reading of `GTMAIN` establishes nine concrete race-engine mechanisms and regional splits:

- **Western `START_GTOS` 125% base timestep scale:** Under `GT_LOCALE_WEST`, `apply_game_mode_settings()` (`src/GTMAIN/physics/car_init.c`) calls `set_catchup_base_scale(125)` whenever `g_gtmain_session_settings[0] == 1` (`START_GTOS`, Arcade Mode), setting `g_gtmain_ai_handicap_global_scale = 5120` (1.25 in `Q12`) instead of 4096 (1.00). `car_reset()`, `catchup_params_init()`, and `battle_apply_catchup()` propagate that base multiplier into each car's timestep scale (`car->mass`), which `car_update_time_step()` multiplies into `car->dt`; per-car catch-up still modulates individual cars around that base.
- **Per-car physics clock warping for catch-up:** In Mode 0 and 2P Battle, catch-up scales each car's own timestep `car->dt = (scale * g_gtmain_phys_dt_fixed) / 4096` and inversely scales `inv_dt`. Single-player AI catch-up compares each AI car against the adjacent car toward the player (±10% default time-warp in Mode 0, plus two corner-speed modes in `g_gtmain_ai_rubberband_mode`); 2P Battle grants the trailing player up to +15% (Weak) or +20% (Strong) local time acceleration, disabled in pit lane.
- **Hidden default ABS and 2WD-only TCS:** Although GT1 exposes no assist toggles in its UI, proportional ABS and 2WD-only TCS run active by default (`race_setup_defaults` in `src/GTMAIN/race/gtmain_race_setup.c`). A Brake Balance Controller changes the ABS pullback slope from default 70 to `160 - setting`, while `car_update_player_controls()` requests `car_apply_tcs()` in Reverse (`gear == 0`, still subject to `car_apply_tcs()`'s clutch, RPM, zero-throttle, and 4WD early-outs).
- **Dual-shaft turbo lag and blow-off valve state machine:** `car_engine_torque()` integrates two independent turbocharger spool shafts (`car->spool[0..1]`) with per-stage lag rates (`cfg->turbo_spool_rate[i]`) and parabolic boost curves, latches a blow-off valve trigger (`car->blowoff_state`) when throttle drops below 50% (re-arming above 75%), and cuts fuel at `cfg->rev_limit` with 500 RPM hysteresis.
- **Roll-damper lever mismatch and identical active-AWD branches:** In `update_car_suspensions()` (`src/GTMAIN/physics/car_suspension.c`, all regions), roll spring torque uses `roll_lever_inv_inertia_f` and `roll_lever_inv_inertia_r`, whereas roll damper torque immediately below uses `pitch_lever_inv_inertia_f` and `pitch_lever_inv_inertia_r`. Separately, in `car_calc_drivetrain()` (`src/GTMAIN/physics/tire_slip_physics.c`), active rear-biased AWD (`drive_type == 4`) computes `|car->lat_accel|` and branches on `if (lat > 0)`, with both arms executing the identical torque-split formula.
- **Slipstream wake geometry:** Drafting activates only behind cars exceeding 100 km/h (`0x1BC88` Q12 m/s), extends 1.0 second behind within the leader's half-width, and linearly scales both aerodynamic drag and downforce down to 25% (`g_gtmain_slipstream_min_drag_q12 = 1024`) in full draft, while `car_build_physics_params()` adds 10% of combined wing downforce as induced drag.
- **NTSC 1/3 ms vs PAL 1 ms race clock:** Japan and North America advance `g_gtmain_race_clock_ticks` in 1/3 ms units (+50 in mode 1, +100 in modes 0 and 2) and divide by 3 on readout; PAL (`GT_VIDEO_PAL`) ticks directly in 1 ms units (+20 / +40). Both interpolate sub-tick crossings for laps, splits, and 50/100/200/400/1000 m checkpoints.
- **Delta-masked RLE replay codec:** Replays re-simulate from initial state and 4-byte controller frames (`pad_flags`, `buttons`, `steer`, and 4-bit throttle/brake nibbles in `pedals`), emitting only changed fields under a 4-bit mask with inline 3-bit repeat counts (0–7) and 1-to-4-byte prefix-coded extended runs (`input_stream_put_run()`), setting `ended = 1` once a completed write reaches offset `>= 8184`.
- **Regional driving changes (JP to US to EU):** Western `car_calc_drivetrain()` switches clutch engagement above 10 km/h from launch mode (2) to rev-matching (3); Western `car_update_gearbox()` reorders neutral free-rev fixed-point multiplication, and Europe adds a `hold_shift` parameter guarding automatic shifts after lockup (`car_select_gear()`); Western `car_update_pit_state()` requires at least one worn tire before starting the 5-second pit service; `engine_sample_dyno()` splits display units across JP (`PS` + `kgf·m`), EU (`BHP` + `kgf·m`), and US (`BHP` + `lb·ft`); and Western `car_update_feedback()` takes `|v|` on front-wheel curb vibration when reversing.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_init.c`, `src/GTMAIN/ai/set_catchup_base_scale.c`, `src/GTMAIN/physics/car_update_time_step.c`, `src/GTMAIN/ai/battle_apply_catchup.c`, `src/GTMAIN/ai/course_line_follow.c`, `src/GTMAIN/physics/car_engine_torque.c`, `src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/tire_slip_physics.c`, `src/GTMAIN/physics/car_proximity.c`, `src/GTMAIN/physics/car_aero_pose.c`, `src/GTMAIN/race/race_progress.c`, `src/GTMAIN/input/input_stream.c`, `src/GTMAIN/physics/engine_torque_curve.c`, `src/GTMAIN/physics/car_collision.c`.

## Simulation Mode runs on a pre-tokenized binary HTML page engine (`GTMENU.EXE`)

Simulation Mode UI pages are compiled binary HTML stored in `MENU_RAW.ARC` entry 5, indexed by entry 0's newline page-name list (1,045 JP / 1,043 US and EU distinct names) and dispatched against `g_gtmenu_html_page_table` (651 named rows plus one `{0, -1, 0, 0}` terminator; 650 distinct case-folded names because `gtf-special-112.htm` repeats, in `src/GTMENU/pages/page_table_lookup.c`).

At runtime, `load_menu_page()` (`src/GTMENU/graphics/flush_menu_frames.c`) decodes 23 explicit non-text opcode cases (including skip-byte `0x34`) with bit 7 (`0x80`) marking closing tags, inline string opcode `0x42`, and a default 1-byte node path. Clickable hotspots are `<MAP>`/`<AREA>` records (`src/GTMENU/pages/page_tag_parse.c`, `src/GTMENU/pages/page_link_rects.c`) navigated by 4.12 fixed-point directional cone scoring (`cursor_navigate_dir_gtmenu()`) and an exponentially easing cursor (`cursor_update_glide()`) whose background is saved and restored in interlaced mode through 17 per-field `32×1` VRAM-to-VRAM `MoveImage` (`0x80000000`) GPU packets (`cursor_save_bg()` and `cursor_restore_bg()` in `src/GTMENU/pages/page_nodes.c`).

Basis: source, runtime
Builds: japan; usa; europe
Proof: `src/GTMENU/pages/page_table_lookup.c`, `src/GTMENU/ui/menu_resource_archive.c`, `src/GTMENU/graphics/flush_menu_frames.c`, `src/GTMENU/pages/page_tag_parse.c`, `src/GTMENU/pages/page_link_rects.c`, `src/GTMENU/widgets/cursor_move.c`, `src/GTMENU/pages/page_nodes.c`.

## Western `MENU_IMG.ARC` expands nearly 5× by nesting six language sub-archives

On disc, `MENU_IMG.ARC` grows from 25,069,888 bytes in Japan to 121,237,504 bytes in North America and 121,239,552 bytes in Europe. `MENU_RAW.ARC` holds two separate lookup lists (`src/GTMENU/ui/menu_resource_archive.c`, `src/GTMENU/ui/menu_img_open.c`): directory `+0x10` (entry 0) indexes `+0x4C` (entry 5, the compressed HTML page archive), while directory `+0x1C` (entry 1, starting with `gt.ins`) indexes `MENU_IMG.ARC`.

In Japan, `MENU_IMG.ARC` is a single flat `@(#)GT-ARC` (`flags = 0x8001`, 1,148 members). In both North America and Europe, `MENU_IMG.ARC` is a two-level nested `@(#)GT-ARC` whose outer header (`flags = 0x0001`, `count = 6`) holds six inner `@(#)GT-ARC` archives of 1,043 members each: index 0 for North America and indices 1–5 for Europe's five languages. `menu_img_open()` seeks to `(arc->entries[index].offset >> 11) + base_lba` and opens the selected inner archive, so both Western discs carry all six packages even though US `GTOS` fixes `REGION_MODE = 0` (`gtos_main_loop()` in `src/GTOS/screens/title_screen.c`).

Basis: source, retail-media, build-diff
Builds: japan; usa; europe
Proof: `src/GTMENU/ui/menu_img_open.c`, `src/GTMENU/ui/menu_resource_archive.c`, `src/common/cd/archive_read_header.c`, `src/GTOS/screens/title_screen.c`, retail disc headers and ISO 9660 file sizes.

## Western builds divide yen-scale prices by 100 at display time and drop the Racing Mod weight-reduction gate

Two regional splits in `GTMENU` localize progression and currency without altering the underlying price database. Every car, part, prize, and car wash (5,000) keeps yen-scale units in all three builds while the saved balance counts hundreds (`GtosSpuState`). In North America and Europe, `font_print_amount()` (`src/GTMENU/font/menu_font.c`) divides the yen-scale amount by 100 (`amount / 100`) on output, turning 5,000 into 50 Cr, while `confirm_draw()` (`src/GTMENU/widgets/confirm_dialog.c`) converts PS to HP via `v * 1000 / 1014`.

Separately, Japanese `part_install_purchased()` (`src/GTMENU/shop/part_install.c`) refuses Racing Modification (`0x1e`) with `-4` (`NEED-LIGHTWEIGHT.HTM`) unless Weight Reduction Stage 3 is already fitted (`part_weight_stage(car[0x0c] - 1) < 3`). North America and Europe compile out that check, allowing immediate Racing Modification without buying Weight Reduction Stages 1–3.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMENU/font/menu_font.c`, `src/GTMENU/widgets/confirm_dialog.c`, `src/GTMENU/shop/part_install.c`, `src/GTMENU/cars/car_filter.c`.

## Japan's `decode_car_controls()` tests the throttle-analog bit for the brake

In `GTMAIN`, `PlayerPad.analog` (`include/input/player_pad.h`) assigns bit 1 (`0x02`) to analog throttle and bit 2 (`0x04`) to analog brake. In Japan's `decode_car_controls()` (`src/GTMAIN/race/race_cars_step.c`), both the throttle and brake paths test `(flags & 2) == 0`, coupling brake input mode to throttle input mode. North America and Europe (`GT_LOCALE_WEST`) change the brake test to `(flags & 4) == 0`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/race_cars_step.c`, `include/input/player_pad.h`.

## Single-actuator downmix and DualShock actuator alignment branch on `LIBPAD` protocol state

Gran Turismo drives single-actuator and dual-actuator controllers through one two-channel vibration path (`player_pad_update_actuators()` in `src/GTMAIN/input/player_pad_update_actuators.c`, `pad_poll_actuator()` in `src/GTEND/system/pad_poll_actuator.c`), branching on `LIBPAD` protocol states rather than controller model numbers. When `PadGetState(port)` reports state 2 (`PadStateFindCTP1`), the driver assumes `act_cnt = 1` and downmixes `(v0, v1)` into `[64, v0 ? v0 : (v1 >= 97)]` (`[0x40, ...]`). When it reports state 6 (`PadStateStable`), the driver queries `PadInfoAct(port, -1, 0)`, passes `[v0, v1]` to `PadSetAct`, and retries `PadSetActAlign` with the 6-byte alignment vector `{ 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF }` (`k_gtmain_dualshock_act_align_0` in `src/GTMAIN/save/mc_driver_core.c`) until accepted.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/input/player_pad_update_actuators.c`, `src/GTMAIN/save/mc_driver_core.c`, `src/GTEND/system/pad_poll_actuator.c`, `src/GTMAIN/race/race_cars_step.c`.

## `voice_alloc` always steals the last eligible SPU voice due to a tie-breaker fallthrough bug

When all 24 SPU voices are busy, Pass 2 of `voice_alloc` (`src/sound/voice_alloc.s`, identical across all 12 audio-enabled executables) enforces `v->active == 1` and `v->prio >= req_prio` (lower numeric value means higher priority), then runs three tie-breaker comparisons against the best victim (`cand.prio != best_prio`, `cand.keyon_or_trig < best`, `cand.age > best_age`) between `.Lsteal_cmp` and `.Lsteal_replace`. All three conditional branches jump to `.Lsteal_replace`, and the final fallthrough path executes a `nop` instead of skipping replacement, so every eligible victim unconditionally overwrites the previous candidate. Priority protection still holds, but among stealable voices the driver always steals the last eligible slot in the 24-slot round-robin scan rather than the oldest or lowest-priority voice.

Basis: source
Builds: japan; usa; europe
Proof: `src/sound/voice_alloc.s`.

## GTE Light, Color, and Rotation matrices perform culling, reflection mapping, 2D wall raycasting, flares, and replay LOD

Beyond diffuse lighting, `GTMAIN` and `GTOS` repurpose the PlayStation GTE's matrices across five rendering and physics passes:

- `frustum_cull_points()` (`src/common/math/frustum_cull_points.c`) loads the four side frustum plane normals into the Light (`$8..$12`) and Color (`$16..$20`) matrices, computing left, right, top, and bottom clip outcodes via `GTE_LLIR` (`c2 0x4be012`) and `GTE_LCV1` (`c2 0x4ce012`).
- `car_body_render()` (`src/GTOS/cars/car_body_render.c`) and `model_draw_unclipped()` (`src/GTOS/cars/model_draw_unclipped.c`) load view-space car orientation into the Light Matrix so polygon drawers generate reflection `(u, v)` coordinates directly from vertex normals via `GTE_LLV0BK`–`GTE_LLV2BK`.
- `intersect_course_walls()` (`src/GTMAIN/course/course_sectors.c`) loads 2D wall edges and four swept car-corner segments into the GTE Rotation (`$0..$3`) and Light (`$8..$11`) matrices, firing `c2 0x406012` and `c2 0x42e012` (`MVMVA`) to compute hardware cross-product intersection signs and hit normals.
- `draw_course_light_flares` (`src/GTMAIN/render/draw_course_light_flares.s`) and `draw_object_light_flares` (`src/GTMAIN/render/draw_object_light_flares.s`) redirect GTE `OFX`/`OFY` to each lamp's projected screen center and issue four `RTPT` (`c2 0x280030`) calls over `3547/4096 ≈ √3/2` hexagonal geometry to emit 13-packet (392 B) additive Gouraud flares (`1 DR_TPAGE 0xE1000220` + 6 `POLY_G4` + 6 `POLY_G3`).
- `draw_course_blocks()` (`src/GTMAIN/course/course_blocks_draw.c`) normally renders distant `kind == 3` blocks as flares only (`draw_course_block_lod()`), but when `replay_mode == 1 && H >= 0x183` (telephoto replay zoom) it promotes them to full `draw_course_block()` geometry.

Basis: source
Builds: japan; usa; europe
Proof: `src/common/math/frustum_cull_points.c`, `src/GTOS/cars/car_body_render.c`, `src/GTOS/cars/model_draw_unclipped.c`, `src/GTMAIN/course/course_sectors.c`, `src/GTMAIN/render/draw_course_light_flares.s`, `src/GTMAIN/render/draw_object_light_flares.s`, `src/GTMAIN/course/course_blocks_draw.c`.

## Doppler `c_sound` branches on `frame_rate_mode == 2` and Europe drops engine-sound slew clamps

In `update_car_audio()` (`src/GTMAIN/audio/race_audio_banks.c`), the Doppler ratio `((c_sound + v_cam) << 12) / (c_sound + v_car)` selects `c_sound` from `frame_rate_mode == 2`: `0xB554` (46,420) in NTSC and `0xD998` (55,704, exact 6/5 PAL ratio) in Europe when `frame_rate_mode == 2`, versus `0x5AAA` (23,210) in NTSC and `0x6CCC` (27,852) in Europe for modes 0 and 1. Because Hi-Fi mode (`GAME_MODE_HIFI`, case 6 in `src/GTMAIN/race/arcade_session.c`) selects `frame_rate_mode == 1` (60/50 Hz), Hi-Fi receives the smaller constant (`0x5AAA` / `0x6CCC`), while modes 0 and 2 share the 30/25 Hz physics rate (`src/GTMAIN/race/race_grid_init.c`) yet take different constants because their camera and car velocity deltas use different units.

Separately, European `GTMAIN` (`src/sound/engine_sound.c`) removes Japan and North America's 200 RPM floor and live pitch/volume slew clamps while changing engine voice ADSR from `0x0003000F` to `0x0007000F`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/audio/race_audio_banks.c`, `src/GTMAIN/race/arcade_session.c`, `src/GTMAIN/race/race_grid_init.c`, `src/sound/engine_sound.c`.

## On-the-fly 4bpp BIOS Kanji downsampling and deferred-sector CD/MDEC arbitration

Rather than storing pre-rendered Kanji bitmaps on disc, `glyph_rasterize_4bpp()` (`src/GTOS/font/glyph_rasterize_4bpp.c`) reads the PlayStation BIOS's 1-bit `15×15` Kanji ROM (`Krom2RawAdd2`) on cache miss, filters 4-bit nibbles horizontally through `k_kanji_nibble_aa_lut`, blends scanlines vertically with a 3-of-4 phase filter into `12×12` 4bpp anti-aliased tiles, and indexes them in a radix-bit binary trie (`glyph_cache_lookup()` in `src/common/graphics/glyph_cache_lookup.c`) before uploading to VRAM.

During FMV playback in `GTEND`, when MDEC is actively decoding (`MdecSlice.state == 0`), `movie_cd_ready_hook()` (`src/GTEND/movie/movie.c`) sets held-sector bit 3 (`flags |= 8`) instead of pulling the CD sector immediately, allowing `mdec_slice_next()` (`src/GTEND/movie/mdec_slice_stop.c`) to drain the held sector between 16-pixel column uploads. `GTEND` stages all 16 columns in an 80 KiB contiguous array (`g_gtend_movie_slice_buf`) rather than `GTOS`'s 2-slice ping-pong buffer. In `src/GTEND/ending/ending.c`, `frame_loop_run()` also flips its `GPUSTAT` bit-31 interlace field-parity lock between Japan (`0 -> 1`) and North America/Europe (`1 -> 0`) and widens its Root Counter 2 post-VBlank draw delay from `0x1838` (NTSC) to `0x4E20` (PAL).

Basis: source, runtime (`GTEND` streaming & credits)
Builds: japan; usa; europe
Proof: `src/GTOS/font/glyph_rasterize_4bpp.c`, `src/common/graphics/glyph_cache_lookup.c`, `src/GTEND/movie/movie.c`, `src/GTEND/movie/mdec_slice_stop.c`, `src/GTEND/movie/movie_decode.c`, `src/GTEND/ending/ending.c`.
