# Program map

Gran Turismo splits across five PlayStation executables per regional disc (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`). Every unpacked executable loads at `0x80010000`, enters at its own startup (`src/start.s` then `src/crt_start.c`), and never stays resident in main RAM: moving between modes DMAs the `0xB3C0`-byte `GtosSpuState` record into SPU audio RAM (`0x2000`) and overwrites `0x80010000` through a 256-byte stack-copied BIOS `A(0x43)` (`Exec`) trampoline.

## The five-executable chain

Solid arrows show executable launches (`Exec`); dotted arrows show `GtosSpuState` DMA transfers through SPU RAM (`0x2000`).

```mermaid
flowchart TD
    CNF["SYSTEM.CNF (STACK = 0x801FFF00)"] --> BOOT["BOOT (SCPS_100.45 / SCUS_941.94 / SCES_009.84): HW init, @(#)GT-ZIP splashes, async GTOS preload"]
    BOOT -->|"gtos.exe via exec_image"| GTOS["GTOS.EXE: title, Arcade/Sim hub, options, memory card, movies"]
    GTOS -->|"gtos.exe (US/EU)"| GTOS
    GTOS -->|"gtmenu.exe"| GTMENU["GTMENU.EXE: dealerships, garage, tuning, binary-HTML UI"]
    GTMENU -->|"gtos.exe"| GTOS
    GTMENU -->|"gtmain.exe (flags & 2)"| GTMAIN["GTMAIN.EXE: 3D GTE renderer, 5-pass physics, AI, pits, replays"]
    GTOS -->|"gtmain.exe"| GTMAIN
    GTMAIN -->|"gtos.exe"| GTOS
    GTMAIN -->|"gtmenu.exe"| GTMENU
    GTMAIN -->|"gtend.exe (ending unlocked)"| GTEND["GTEND.EXE: ending movies, staff credits"]
    GTOS -->|"gtend.exe"| GTEND
    GTEND -->|"gtos.exe (immediate if ending_mode at +0x6BF4 == 0)"| GTOS

    TRAMP["256 B stack-copied exec_image trampoline near 0x801FFF00: EnterCriticalSection, FlushCache, copy XF_HDR + body to 0x80010000, BIOS A(0x43) Exec"]
    SPU[("SPU Audio RAM @ 0x2000..0xD3BF: GtosSpuState (0xB3C0 B / 46,016 B, magic + payload + 32-bit checksum)")]

    BOOT -.->|"SpuWrite before handoff"| SPU
    GTOS <-.->|"SpuRead / SpuWrite"| SPU
    GTMENU <-.->|"SpuRead / SpuWrite"| SPU
    GTMAIN <-.->|"SpuRead / SpuWrite"| SPU
    GTEND <-.->|"SpuRead / SpuWrite"| SPU
    SPU -.->|"persists across self-replacing Exec"| TRAMP
```

Direct chain-load call sites across the five programs:

- `BOOT` (`src/BOOT/system/main.c`): preloads `"gtos.exe"` at `end` (immediately above `BOOT`'s `.bss`) and hands off through `start_program()` (`src/BOOT/system/start_program.c`) into `exec_image()` (`src/common/cd/exec_image.c`).
- `GTOS` (`src/GTOS/system/stop_system.c`): dispatches `"gtmain.exe"`, `"gtmenu.exe"`, `"gtend.exe"`, and `"gtos.exe"` (US/EU) through `gtosExit()` (`src/GTOS/audio/spu_state_save.c`) and `exec_boot_image()` (`src/common/cd/exec_image.c`).
- `GTMENU` (`src/GTMENU/system/main.c`, `src/GTMENU/system/gtmenu_exit_to_exe_west.c`): selects `"gtos.exe"` or `"gtmain.exe"` (`flags & 2`) and launches through `exec_overlay_image()` (`src/common/cd/exec_image.c`).
- `GTMAIN` (`src/GTMAIN/race/gt_mode_session.c`, `src/GTMAIN/race/gt_event_record.c`, `src/GTMAIN/race/arcade_finish.c`, `src/GTMAIN/system/gtmain_shutdown.c`): selects `"gtos.exe"`, `"gtmenu.exe"`, or `"gtend.exe"`, stages the packed file inside `g_gtmain_replay_ghost_header_tail + 0x8078` (JP) or `+0x9078` (US/EU), and launches through `exec_overlay_from_stack()` (`src/common/cd/exec_image.c`).
- `GTEND` (`src/GTEND/ending/exec_gtos.c`): resets the CRT heap, loads `"gtos.exe"`, writes updated `GtosSpuState` to SPU RAM, stops controllers and audio, and launches `GTOS.EXE` through `psx_exe_launch()` (`src/common/cd/exec_image.c`).

Step-by-step startup and chain-load walkthrough: [systems/boot-and-chainload.md](systems/boot-and-chainload.md).

## Memory map across all fifteen executables

Every unpacked executable loads at `0x80010000` with entry `0x80010000` and zero stack fields in its PS-X EXE header; the initial stack pointer `0x801FFF00` comes from `SYSTEM.CNF` or the outgoing launcher. On disc, BIOS `Exec` starts the packed file's `PSLZ` stub, which relocates itself above the unpacked end, expands the unpacked body backward onto `0x80010000`, and jumps to `_start`. Sections follow GNU `ld` MIPS ECOFF order:

1. `.text`: startup (`0x80010000`–`0x8001008C`) and C init (`src/crt_start.c`, starting at `0x8001008C`, exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`), followed by the program's C and assembly units, the SGI IDO C 7.1 sound driver (all programs except `BOOT`, placed before Sony's library in `GTOS`, `GTMAIN`, and `GTEND`, and ahead of `GTMENU`'s remaining game code), Sony's Runtime Library (starting with `LIBPAD`), and Polyphony's mini-CRT (`src/crt/` and shared helpers).
2. `.rdata` and `.data`: packed directly after `.text` (`_fdata = ceil16(.data_start)`).
3. `.bss` and `COMMON`: cleared to zero in RAM at startup by `src/crt_start.c` from `end` down to `_fbss` (not stored on disc). `.sdata` and `.sbss` are empty in all 15 builds, while the PS-X EXE header still sets `gp0 = ceil16(_fbss) + 0x8000`.

For example, unpacked Japanese `BOOT` is 145,408 bytes (`0x23800`): the `0x800`-byte PS-X EXE header plus a `0x23000`-byte padded body loaded at `[0x80010000, 0x80033000)`. Code runs through `etext = 0x8001D5CC`, `.rdata`/`.data` run through `_fbss = 0x800328BC`, and `.bss`/`COMMON` span `[0x800328BC, 0x8007B0B0)` in RAM.

```mermaid
flowchart LR
    subgraph MAINRAM["PlayStation Main RAM (2 MiB: 0x80000000 - 0x801FFFFF)"]
        direction TB
        BIOS["0x80000000 - 0x8000FFFF: PlayStation BIOS kernel, exception vectors, A/B/C tables"]
        TEXT["0x80010000 (_ftext) .. etext: src/start.s + src/crt_start.c, program C/asm, SGI IDO C 7.1 sound driver (all except BOOT), Sony Runtime Library (LIBPAD first), Polyphony mini-CRT"]
        DATA["etext .. _fbss: .rdata and .data (_fdata = ceil16(.data_start))"]
        BSS["_fbss .. end: .bss and 16-byte-aligned COMMON (zeroed at boot by _crt_start)"]
        HEAP["end .. stack: dynamic heap + packed PS-X EXE staging (BOOT at end; GTMAIN at g_gtmain_replay_ghost_header_tail + 0x8078 JP / +0x9078 West)"]
        STACK["0x801FFF00: initial $sp + 256 B stack-copied exec_image() BIOS A(0x43) trampoline"]
        BIOS --- TEXT --- DATA --- BSS --- HEAP --- STACK
    end

    subgraph AUXRAM["Auxiliary Hardware RAM"]
        direction TB
        SPAD["Scratchpad RAM (0x1F800000, 1 KiB): GTMAIN PhysScratch / SpadSusp / WallProbe / RenderCtx and GTMENU ScratchCtx"]
        SPURAM[("SPU Audio RAM (0x00000 - 0x7FFFF, 512 KiB): GtosSpuState (0xB3C0 B / 46,016 B at 0x2000..0xD3BF) parked across Exec; overwritten by INST/ENGN banks during play")]
    end

    HEAP -->|"load next packed PS-X EXE"| STACK
    STACK -->|"BIOS A(0x43) Exec overwrites 0x80010000"| TEXT
    BSS <-.->|"gtosExit SpuWrite / gtosInit SpuRead"| SPURAM
```

In the tables below, Library Start is the start of Sony's Runtime Library region (the exclusive end of preceding program or audio code; Polyphony's own mini-CRT helpers can also follow Sony's library code, and in `GTMENU` the IDO 7.1 sound driver ends earlier at `0x8002F968` JP, `0x800304CC` US, and `0x800304E4` EU). Unpacked file size equals the 2,048-byte (`0x800`) PS-X EXE header plus the body size in parentheses.

### Japan (`SCPS-10045`)

| Program | Unpacked size | Library start | `.text` end (`etext`) | `.bss` start (`_fbss`) | `.bss` end (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT` | 145,408 B (`0x23000` body) | `0x8001323C` | `0x8001D5CC` | `0x800328BC` | `0x8007B0B0` | `0x8003A8C0` |
| `GTOS` | 522,240 B (`0x7F000` body) | `0x8003C8F4` | `0x80048E64` | `0x8008EB64` | `0x801CE100` | `0x80096B70` |
| `GTMENU` | 393,216 B (`0x5F800` body) | `0x80040C9C` | `0x8004DBF0` | `0x8006F74C` | `0x8009E510` | `0x80077750` |
| `GTMAIN` | 636,928 B (`0x9B000` body) | `0x8007F208` | `0x80089E98` | `0x800AACC0` | `0x801F1C88` | `0x800B2CC0` |
| `GTEND` | 139,264 B (`0x21800` body) | `0x8001723C` | `0x800235CC` | `0x80031168` | `0x8004DA24` | `0x80039170` |

### North America (`SCUS-94194`)

| Program | Unpacked size | Library start | `.text` end (`etext`) | `.bss` start (`_fbss`) | `.bss` end (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT_US` | 165,888 B (`0x28000` body) | `0x800134B0` | `0x8001E2F0` | `0x80037CD4` | `0x800A84A0` | `0x8003FCE0` |
| `GTOS_US` | 417,792 B (`0x65800` body) | `0x8003DC20` | `0x8004B2E0` | `0x800756C4` | `0x801B56C4` | `0x8007D6D0` |
| `GTMENU_US` | 450,560 B (`0x6D800` body) | `0x80041A3C` | `0x8004F850` | `0x8007D234` | `0x800ACA00` | `0x80085240` |
| `GTMAIN_US` | 673,792 B (`0xA4000` body) | `0x8007F9C8` | `0x8008B848` | `0x800B38F4` | `0x801FB724` | `0x800BB900` |
| `GTEND_US` | 208,896 B (`0x32800` body) | `0x80017340` | `0x80023840` | `0x80042378` | `0x8005D864` | `0x8004A380` |

### Europe (`SCES-00984`)

| Program | Unpacked size | Library start | `.text` end (`etext`) | `.bss` start (`_fbss`) | `.bss` end (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT_EU` | 167,936 B (`0x28800` body) | `0x80013580` | `0x8001E3C0` | `0x8003864C` | `0x800A8E10` | `0x80040650` |
| `GTOS_EU` | 419,840 B (`0x66000` body) | `0x8003DDE8` | `0x8004B4A8` | `0x80075B3C` | `0x801B5B34` | `0x8007DB40` |
| `GTMENU_EU` | 450,560 B (`0x6D800` body) | `0x80041A50` | `0x8004F864` | `0x8007D248` | `0x800ACA10` | `0x80085250` |
| `GTMAIN_EU` | 671,744 B (`0xA3800` body) | `0x8007F80C` | `0x8008B68C` | `0x800B3744` | `0x801FB574` | `0x800BB750` |
| `GTEND_EU` | 208,896 B (`0x32800` body) | `0x8001733C` | `0x8002383C` | `0x80042374` | `0x8005D864` | `0x8004A380` |

## Regional compile guards

One source tree builds all fifteen executables. `include/gt_config.h` maps the command-line build defines (`VERSION_US`, `VERSION_EU`, `REGION_PAL`, `PROGRAM_GTOS`, `PROGRAM_GTEND`) into orthogonal `0`/`1` predicates tested across C source (and into timing/layout constants in `include/region.h`), while the three `ASMPSX` asset wrappers (`src/BOOT/splash/splash_data.s`, `src/GTMAIN/font/gtmain_fonts.s`, `src/GTMENU/font/gtmenu_fonts.s`) test `VERSION_US` and `VERSION_EU` directly. Detailed per-release differences live in [history.md](history.md).

- Territory: `GT_LOCALE_JP` (Japan, default baseline), `GT_LOCALE_US` (North America), `GT_LOCALE_EU` (Europe), and `GT_LOCALE_WEST` (shared North America and Europe).
- Video standard: `GT_VIDEO_NTSC` (60/30 Hz) and `GT_VIDEO_PAL` (50/25 Hz PAL timing and display shifts).
- Program role: `GT_PROG_GTOS` and `GT_PROG_GTEND` (for shared CRT buffer ownership).

## Fixed-point, coordinate, and timing conventions

Every subsystem chapter uses the following shared numeric, spatial, and naming conventions verified across `include/math/gt_phys_math.h`, `include/region.h`, and `src/GTMAIN/race/race_cars_step.c`:

- **Fixed-point scales:** Physics positions, velocities, forces, and trig tables use signed **`Q12`** (`4,096 = 1.0`, so `1.0 m/s = 4,096` and `1.0 km/h ≈ 1,137.78` encoded as `1,138`); timesteps (`dt`) and longitudinal course distances use signed **`Q16`** (`65,536 = 1.0 s` or `1.0 m`). Angles span `[0, 4096)` for `360°` (`1,024 = 90°`, `2,048 = 180°`).
- **Signed shift rounding (truncation toward zero):** `FMUL`, `FMUL32` (`Q12`), `FMUL_16`, and `FMUL32_16` (`Q16`) in `include/math/gt_phys_math.h` add `+4,095` or `+65,535` to negative products before arithmetic right-shifting (`>> 12` or `>> 16`), matching GCC 2.7.2's signed division-by-power-of-two expansion. Small negative products truncate toward zero (`-1 -> 0` rather than `-1`).
- **Coordinate frames:** `CarPhys` stores physics positions and axes with **`Z` up** (`pos[0..2] = {x, y, height}`), whereas the 3D GTE renderer uses PlayStation **`Y` up** (`RenderPose`); `physics_to_render_pose()` (`src/GTMAIN/race/race_cars_step.c`) swaps `(x, z, y)` and shifts coordinates `<< 4` (`Q12 -> Q16`).
- **NTSC vs PAL clocks:** NTSC releases step 60/30 Hz (`PHYS_DT_FULL = 1,092`, `PHYS_DT_HALF = 2,184` in `Q16` s) with a `1/3 ms` race clock (`+50` / `+100` ticks, divided by `3` on readout); Europe PAL steps 50/25 Hz (`1,310` / `2,621`) with a `1 ms` race clock (`+20` / `+40` ms) and exact `6/5` camera/Doppler ratios ([systems/regional-and-pal-timing.md](systems/regional-and-pal-timing.md)).
- **Reconstructed names:** Because the fifteen retail executables are stripped, non-library C and assembly identifiers across this monograph are descriptive names chosen for this reconstruction unless anchored to a Sony library export or embedded string ([names.md](names.md)).

## Systems

Every subsystem guide under `docs/systems/` (22 chapters) and deep investigative dossier under `docs/findings/` (9 dossiers) is indexed here by architectural layer.

### Core runtime, memory, I/O, compression, and audio

- [Boot and chain-loading](systems/boot-and-chainload.md): `0x80010000` startup, `GtosSpuState` persistence across SPU RAM `0x2000`, and stack-copied BIOS `A(0x43)` handoffs.
- [Memory layout and the Polyphony mini-CRT](systems/memory-and-mini-crt.md): 2 MiB main-RAM partitioning, `HeapBlock` best-fit allocator, global ctors/dtors, custom `__divdi3()`, and 1 KiB Scratchpad multiplexing.
- [Disc I/O, archives, and streaming](systems/disc-and-streaming.md): asynchronous ISO 9660 directory walks, `@(#)GT-ARC` and streaming LZSS decoding, nested Western `MENU_IMG.ARC`, CD-XA music, and `STREAM.DAT` movies.
- [Compression codecs and retail disc layout](systems/compression-and-volume-layout.md): shared LZ77 grammar across `PSLZ`, `@(#)GT-ZIP`, and 32 KiB ring streaming, plus cross-region ISO 9660 disc storage comparison.
- [Regional capability predicates and PAL timing](systems/regional-and-pal-timing.md): `include/gt_config.h` orthogonal predicates, decoupled 50/25 Hz PAL physics/clock/display scaling, and unit conversions.
- [Sound driver](systems/sound-driver.md): the deduplicated 24-voice SGI IDO C 7.1 driver (`src/sound/`: 23 C units and 8 CPU-side MIPS assembly units), voice locking and stealing, `"INST"` bank relocation, and `"SEQG"` sequencing.
- [Engine sound playback and race audio mixing](systems/engine-sound.md): `"ENGN"` sample banks, two-voice RPM crossfading, five-layer per-car race mixing, Doppler scaling, and stereo pan.
- [Input and controller](systems/input-and-controller.md): pre-4.2 JP and `4.2-patches` Western `LIBPAD`, 8-slot multitap polling, neGcon and peripheral filtering, Dual Analog/DualShock actuators, and auto-repeat timers.

### Race engine (`GTMAIN`)

- [GTE coprocessor pipeline and GPU ordering tables](systems/gte-and-gpu-pipeline.md): five non-standard COP2/GTE passes, 3-instruction `lwl`/`swl` ordering-table splices, `OtNode` priority layers, and the custom 4-entry `LIBGPU:SYS` queue.
- [3D mesh rendering and environment mapping](systems/mesh-rendering.md): course visibility lists, adaptive quad subdivision, car LOD and reflection mapping, hexagonal light flares, and anti-aliased Kanji tiles.
- [Race cameras, rear-view mirror, and HUD rendering](systems/camera-and-hud.md): driver/intro/orbit/trackside cameras, live `110×32` rear-view mirror pass, procedural vector tachometer, thermal tire colors, and preserved camera bugs.
- [Vehicle dynamics, suspension, tires, and collision](systems/vehicle-dynamics.md): Scratchpad-multiplexed multi-pass fixed-point physics, two-half-step axle integration, aerodynamics and slipstream, 6-regime dampers, and tire wear.
- [Drivetrain, engine, turbo, gears, and wheels](systems/drivetrain-and-wheels.md): sidewall-to-radius math, torque curves, dual-turbo spool lag, AWD torque splits, built-in ABS/TCS, and regional gearbox rules.
- [GTE wall raycasting, surface contacts, and vehicle collisions](systems/collision-and-surfaces.md): hardware COP2 `MVMVA` 2D wall raycasting (`intersect_course_walls()`), car-to-car impulses, inner-box push-out, and 8-material surface tables.
- [Course geometry, racing lines, wall probing, and pit stops](systems/course-and-pits.md): track sectors, continuous `Q16` lap distance, analytical straight-and-arc lines, and the lap-seam-safe pit-stop state machine.
- [AI racing lines, proximity radar, and catch-up scaling](systems/ai-and-racing-lines.md): lookahead sampling, banked-corner braking, 8-zone proximity radar, spin recovery, and 3-mode catch-up / Western 1.25× scaling.
- [Race flow, AI, rubber-banding, timing, and replay compression](systems/race-flow-and-replay.md): seven race modes, 1/3 ms NTSC vs 1 ms PAL race clocks, license abort rules, and delta-masked RLE replays.

### Shell, dealerships, progression, and ending (`GTOS`, `GTMENU`, `GTEND`)

- [Shell menus, dealerships, and the binary HTML UI engine](systems/menus-and-garage.md): `GTOS` shell flow, `MENU_RAW.ARC` page lookup and binary HTML parsing, `<AREA>` hit testing, interlaced VRAM cursor glide, and the 3D showroom turntable.
- [Dealership purchases, tuning parts, settings, and Memory Card](systems/purchases-and-parts.md): yen-scale economy, 20 tuning categories in `CARINF.DAT`, `apply_part_commands()` bytecode, and naming keyboards.
- [Memory Card state machine and save integrity](systems/memory-card-and-saves.md): 11-state asynchronous `bu%d%d:%s` BIOS/`LIBCARD` FSM, 1-based garage ID packing, custom 32-bit EDC recurrence, and `SettingData` slot compaction.
- [Arcade unlocks, license progression, and championship events](systems/arcade-and-simulation-progression.md): 8×3 Arcade unlock matrix (`gtend.exe` and GT Hi-Fi gates), 24 license tests, 22-event championship/endurance table, and 600-day used-car cycle.
- [Ending sequence, credits, and MDEC video streaming](systems/ending-and-video.md): `GTEND` cold-boot guard, Root Counter 2 interlaced draw scheduling, deferred-sector CD/MDEC arbitration, `LZCS`/`LZCR` bitstream decoding, and regional credits pacing.

### Investigative dossiers (`docs/findings/`)

- [Regional revision deltas (JP, US, EU)](findings/regional-revisions.md): full capability matrix and source-verified code, timing, physics, audio, camera, and localization splits across `SCPS-10045`, `SCUS-94194`, and `SCES-00984`.
- [RNG, prize cars, and progression draws](findings/rng-and-prize-cars.md): `17s + 17` LCG, hardware timer seeding, 22-event prize-car table, Endurance/max-credit screen skips, self-tightening license medals, and 108-byte `garage_add_car_entry()` spill.
- [Compiler forensics, linker alignment, and shiftability](findings/compiler-forensics-and-shiftability.md): four-toolchain fingerprints, `-mhard-float` integer register budget, `12 mod 16` ECOFF alignment proof, relocation shiftability, and latent UB inventory.
- [GT Hi-Fi 60/50 Hz architecture and budget cuts](findings/gt-hifi-60fps-architecture.md): unchanged 320×240p resolution, independent unlock paths, six budget cuts (with 33,552 B unused mirror OT RAM), PAL Q16 drift, and Western Arcade Hi-Fi `1.25×` speed anomaly.
- [AI catch-up mechanics, slipstream wakes, and vehicle dynamics defects](findings/ai-catchup-and-vehicle-dynamics.md): 3-mode AI catch-up across 88 events, Mode 0 collision-mass distortion, 8-zone proximity radar, spin-recovery FSM, `-75%` slipstream wake, 8-surface table, and nine vehicle dynamics bugs.
- [Used-car economy, parts bytecode, and license test rules](findings/used-car-economy-and-license-rules.md): 600-day used-car calendar, 50%/60% resale bonus, 32-bit `apply_part_commands()` bytecode forensics, license test rules, `5.7%` octant wall-impact anisotropy, and A-7's invisible dummy car.
- [Save EDC flaws, replay RLE limits, and hidden developer hooks](findings/saves-replay-compression-and-hidden-hooks.md): `calc_edc()` non-linear OR collision, destructive `replay_header_verify_edc()`, 11-state `LIBCARD` FSM, delta-masked RLE replay limits, stripped `force = 0` bypass, EU BGM bug, and uncalled-function inventory.
- [GTE hardware repurposing, adaptive subdivision, and lens flares](findings/gte-hardware-repurposing-subdivision-and-flares.md): five non-standard COP2/GTE passes — 4-plane frustum culling, 2D wall raycasting, reflection mapping and adaptive scratchpad subdivision, 392 B 13-packet hexagonal flares, and telephoto replay LOD promotion plus culling HUD.
- [Binary-HTML UI engine, directional navigation, and menu archives](findings/binary-html-ui-engine-and-menu-archives.md): 23-opcode binary-HTML VM, 651-row dispatch table defects, Q12 directional `<AREA>` cone navigation and stall-snap glide, 17-packet interlaced `MoveImage` cursor backing store, nested 6-language `MENU_IMG.ARC`, and 11 KiB RAM-end wraparound bug.

## Where to find things

| To find | Look at |
| --- | --- |
| Program startup and `.bss` clear | `src/start.s` (`0x80010000`–`0x8001008C`) and `src/crt_start.c` (starts `0x8001008C`, exclusive end `0x80010158` JP `BOOT` / `0x80010154` EU `BOOT`) |
| `GTMAIN` regional `main` entry | `src/GTMAIN/system/gtmain_entry.c` (`main()`, dispatching JP/US/EU startup) |
| Boot sequence and `GTOS.EXE` preload | `src/BOOT/system/main.c`, `src/BOOT/splash/splash.c`, `src/BOOT/system/shuffle.c`, `src/BOOT/cd/cd_load_store.c` |
| Stack-trampoline BIOS `Exec` handoff | `src/BOOT/system/start_program.c`, `src/common/cd/exec_image.c`, `src/GTMAIN/system/gtmain_shutdown.c` |
| Persistent SPU-RAM state (`GtosSpuState`) | `include/system/gtos_state.h`, `src/BOOT/cd/cd_load_store.c`, `src/BOOT/input/pad_vsync.c`, `src/GTEND/ending/credits_layout_build.c`, `src/GTEND/ending/gtos_state_save.c` |
| Forward LZ77 (`@(#)GT-ZIP`) and streaming LZSS | `src/common/cd/gtzip_unpack.c`, `src/common/cd/gtzip_decompress.c`, `src/common/cd/cd_read_lz_stream.c` |
| In-house IDO 7.1 24-voice sound driver | `src/sound/sound_init.c`..`src/sound/voice_start.s`, `include/audio/spu_voice.h`, `src/sound/engine_sound.c` |
| GTE 3D mesh, COP2, and hardware headers | `include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, `include/hw/psx_hw.h`, `include/graphics/gt_render.h`, `include/render/gt_mesh_render.h`, `src/GTMAIN/course/course_block_draw.c`, `src/GTMAIN/render/scene_mesh_draw.c`, `src/GTMAIN/render/scene_mesh_draw_clipped.c` |
| Assembly units and hardware operations | [assembly.md](assembly.md) (19 non-library `.s` code units, 60 SDK `.s` units, 11 asset `.s` wrappers) |
| Suspension, collision, drivetrain, and pits | `include/math/gt_phys_math.h`, `src/GTMAIN/physics/car_suspension.c`, `src/GTMAIN/physics/car_collision.c`, `src/GTMAIN/physics/tire_slip_physics.c`, `src/GTMAIN/physics/car_build_transmission.c`, `src/GTMAIN/physics/car_update_time_step.c`, `src/GTMAIN/ai/course_line_follow.c` |
| Dealership purchases and tuning part tables | `src/GTMENU/shop/carinfo_overlay.c`, `src/GTMENU/shop/car_power_calc.c`, `include/parts/part_table.h` |
| `GTMENU` ordering-table pool | `src/GTMENU/ot_pool.h` |
| Shell menu and Memory Card records | `include/memcard/memory_card_state.h` (wrapped by `src/GTOS/memcard/memory_card_state.h`), `src/GTOS/menu_list.h`, `src/GTOS/menu_command.h`, `include/graphics/texture_sprite.h` |
| Controller polling, neGcon, and `LIBPAD` | `src/BOOT/input/pad_vsync.c`, `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c` |
| Custom 4-entry `LIBGPU:SYS` and JP `GTEND` 3.7 GPU | `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c` |
| Polyphony mini-CRT and global ctors/dtors | `include/gt_crt.h`, `include/system/heap.h`, `src/crt/exit.c`, `src/crt/ctors.c`, `src/crt/_exit.s`, `src/crt/heap.c`, `src/common/memory/heap_init_region.c`..`src/common/memory/heap_split_block.c` |
| GTE `LZCS` MDEC video decoder | `src/GTEND/movie/mdec_decode_bitstream.c` |

## Source tree overview

The tree holds 1,146 C translation units (1,100 non-library plus 46 in `src/lib/`, alongside 40 per-program `.inc` fragments included into multi-function translation units), 90 assembly files (19 non-library code units, 11 `.data`-only asset wrappers, and 60 Sony Runtime Library `.s` units), 119 shared `.h` headers (8 root headers plus 111 headers across 24 domain subdirectories, alongside `include/arcade/` holding 1 `.inc`) and 57 shared `.inc` fragments under `include/`, and 161 local/subsystem/library `.h` headers under `src/` (including the five per-program internal headers `src/BOOT/boot_internal.h`, `src/GTOS/gtos_internal.h`, `src/GTMENU/gtmenu_internal.h`, `src/GTMAIN/gtmain_internal.h`, and `src/GTEND/gtend_internal.h`).

| Directory | Contents |
| --- | --- |
| `src/start.s`, `src/crt_start.c` | Startup assembly (`0x80010000`–`0x8001008C`) and C init (`0x8001008C`, 1 `.c` + 1 `.s`) shared by all 15 executables. |
| `src/common/` | 73 shared `.c` units (plus 2 local `.h`) organized into 6 domain subfolders (`audio`, `cd`, `graphics`, `input`, `math`, `memory`), compiled once per target build and linked across executables: the 5 `src/common/memory/heap_*.c` allocator units (`heap_alloc.c`, `heap_free.c`, `heap_init_region.c`, `heap_merge_next.c`, `heap_split_block.c`), `matrix_ops.c`, `gte_matrix.c`, `exec_image.c`, `gtzip_unpack.c`, `gtzip_decompress.c`, `clip_poly_flat.c`, `gt_trig_tables.c`, `spu_set_transfer_mode.c`, `spu_set_transfer_addr.c`, `table_row.c`, and shared TIM, display, font, math, pad, memory-card, camera, and XA helpers. |
| `src/sound/` | 23 shared `.c` units (20 SGI IDO C 7.1 code modules plus 3 lookup-table units) and 8 hand-written CPU-side MIPS assembly voice-driver units (31 units total) forming the deduplicated 24-voice sound driver linked by `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`. |
| `include/` | 119 shared `.h` headers (8 root headers: `bss_layout.h`, `gt_config.h`, `gt_crt.h`, `gt_errno.h`, `gt_offsetof.h`, `gt_race_manifests.h`, `gt_ui_manifests.h`, `region.h`; plus 111 headers across 24 domain subdirectories, alongside `include/arcade/` holding 1 `.inc`) and 57 shared `.inc` source fragments included into cross-program translation units. |
| `src/BOOT/` | 33 `.c` + 1 `.s` asset wrapper (34 units, 7 local `.h` including `src/BOOT/boot_internal.h`) across 5 domain subfolders (`cd`, `graphics`, `input`, `splash`, `system`): bootloader, splash display (`src/BOOT/splash/splash.c`), CD/ISO loader (`cd_io.c`, `iso_dir.c`), SPU state writer, and `start_program()`. |
| `src/GTOS/` | 271 `.c` + 6 `.s` units (277 units: 5 asset wrappers plus `src/GTOS/math/matrix_shift_left.s`; 9 `.inc`, 20 local `.h` including `src/GTOS/gtos_internal.h`) across 16 domain subfolders (`arcade`, `audio`, `cars`, `cd`, `course`, `font`, `graphics`, `input`, `math`, `memcard`, `replay`, `save`, `screens`, `system`, `tuning`, `ui`): system shell, Arcade/Sim hub, memory-card, and replay screens. |
| `src/GTMENU/` | 203 `.c` + 3 `.s` units (206 units: 2 asset wrappers plus `src/GTMENU/math/matrix_shift_left.s`; 46 local `.h` including `src/GTMENU/gtmenu_internal.h`) across 13 domain subfolders (`audio`, `cars`, `cd`, `font`, `graphics`, `input`, `math`, `pages`, `save`, `shop`, `system`, `ui`, `widgets`): binary HTML menu engine, dealerships, garage, tuning shops, and ordering-table pool. |
| `src/GTMAIN/` | 414 `.c` + 8 `.s` units (422 units: 2 lens-flare renderers, 4 mini-CRT string routines, `gtmain_matrix_shift_left.s`, `gtmain_fonts.s`; 29 `.inc`, 71 local `.h` including `src/GTMAIN/gtmain_internal.h`) across 24 domain subfolders (`ai`, `audio`, `camera`, `cars`, `cd`, `course`, `crt`, `font`, `hud`, `input`, `license`, `math`, `menus`, `physics`, `pit`, `race`, `render`, `replay`, `results`, `save`, `system`, `tuning`, `ui`, `video`): race engine, 3D mesh renderer, physics, drivetrain, AI, pit logic, replays, and shared mini-CRT units. |
| `src/GTEND/` | 69 `.c` + 2 `.s` asset wrappers (71 units; 2 `.inc`, 9 local `.h` including `src/GTEND/gtend_internal.h`) across 5 domain subfolders (`audio`, `ending`, `graphics`, `movie`, `system`): ending sequence, streaming LZSS, GTE `LZCS` MDEC decoder, and credits renderer. |
| `src/crt/` | 13 `.c` + 1 `.s` units (14 units total): Polyphony's mini-CRT and global constructor/destructor units (`exit.c`, `ctors.c`, `ctor_pad.c`, `guard.c`, `guard_padding.c`, `state.c`, `state_boot.c`, `atexit_state.c`, `format_state.c`, `sprintf_cursor.c`, `text_tail.c`, `heap.c`, `libgcc2.c`, and BIOS stub `_exit.s`). |
| `src/lib/` | 46 `.c` + 60 `.s` units (106 units, plus 6 library-internal `.h`) across 12 subdirectories (`api`, `c2`, `card`, `cd`, `etc`, `gpu`, `gte`, `libpad`, `libsn`, `press`, `snd`, `spu`): reconstructed Sony PlayStation Programmer Tool Runtime Library modules. |

### Shared header domain layout (`include/`)

Shared headers in `include/` are partitioned into 8 root headers (`bss_layout.h`, `gt_config.h`, `gt_crt.h`, `gt_errno.h`, `gt_offsetof.h`, `gt_race_manifests.h`, `gt_ui_manifests.h`, `region.h`) and 25 domain subdirectories (24 containing `.h` headers plus `include/arcade/` containing 1 `.inc`) totaling 119 `.h` headers and 57 `.inc` source fragments:

| Domain folder | `.h` | `.inc` | Scope |
| --- | ---: | ---: | --- |
| `include/hw/` | 7 | 2 | COP2/GTE macros (`include/hw/gte_inline.h`), MIPS/BIOS/OT intrinsics (`include/hw/psx_intrinsics.h`), pure-MMIO registers (`include/hw/psx_hw.h`) |
| `include/audio/` | 10 | 1 | 24-voice SPU driver (`include/audio/spu_voice.h`), engine sound, sequence/bank descriptors |
| `include/graphics/` | 10 | 2 | Ordering-table helpers (`include/graphics/gt_render.h`), TIM/sprite types (`include/graphics/texture_sprite.h`), display setup |
| `include/render/` | 8 | 0 | Mesh/shadow rendering contexts (`include/render/gt_mesh_render.h`, `include/render/shadow_render_ctx.h`) |
| `include/memcard/` | 8 | 4 | Memory Card FSM (`include/memcard/memory_card_state.h`), save records, icon/EDC helpers |
| `include/car/` | 6 | 4 | Car database entries, visual/spec descriptors, garage records |
| `include/input/`, `parts/`, `race/`, `screens/` | 22 | 1 | Controller state (`include/input/` 6 `.h`), tuning tables (`include/parts/` 5 `.h`, 1 `.inc`), race control (`include/race/` 6 `.h`), shared screen descriptors (`include/screens/` 5 `.h`) |
| `include/math/` | 5 | 12 | Fixed-point physics math (`include/math/gt_phys_math.h`), GTE matrix/vector and trig fragments |
| `include/cd/`, `font/`, `physics/`, `system/`, `tuning/`, `ui/` | 24 | 28 | CD/archive I/O (`include/cd/` 4 `.h`, 2 `.inc`), fonts (`include/font/` 4 `.h`, 4 `.inc`), physics (`include/physics/` 4 `.h`, 2 `.inc`), core runtime/SPU state (`include/system/` 4 `.h`: `include/system/gtos_state.h`, `include/system/heap.h`), tuning (`include/tuning/` 4 `.h`, 10 `.inc`), UI widgets (`include/ui/` 4 `.h`, 10 `.inc`) |
| `include/movie/`, `replay/` | 5 | 2 | MDEC video streaming (`include/movie/` 3 `.h`, 1 `.inc`), replay framing (`include/replay/` 2 `.h`, 1 `.inc`) |
| `include/course/`, `menu/`, `camera/`, `ending/`, `shop/`, `arcade/` | 6 | 1 | Track geometry (`include/course/` 1 `.h`), menu types (`include/menu/` 2 `.h`), camera (`include/camera/` 1 `.h`), ending (`include/ending/` 1 `.h`), shop (`include/shop/` 1 `.h`), arcade fragment (`include/arcade/` 1 `.inc`) |

### Translation-unit boundary classes

Remaining single-function `.c` translation units sit on physical link, compiler-recipe, cross-program, or subsystem boundaries rather than unmerged stubs:

| Boundary class | Mechanism |
| --- | --- |
| `.LNK` order and cross-build placement boundaries | Non-adjacent in one or more regional `.LNK` scripts, or separated by intervening data or assembly objects. |
| Compile-recipe boundaries | Distinct GCC 2.7.2 optimization or flag zones (`o1_s_nr_hf` vs `o2_hf`, `-fforce-addr`, `-fschedule-insns2`). |
| Inter-subsystem boundaries | Adjacent same-recipe units belonging to distinct subsystems, kept separate for readability. |
| Cross-program shared units (`src/common/`, `src/sound/`) | Shared units linked in varying orders across executables (including order-reversed `heap_split_block.c` and `heap_merge_next.c`). |
| Region-specific units (`*_jp` / `*_us` / `*_eu` / `*_west`) | Region-specific translation units with divergent link placement or recipes. |
| SDK and CRT units (`src/lib/`, `src/crt_start.c`) | Sony Runtime Library archives and startup CRT. |
| Verified GCC 2.7.2 codegen or section-layout boundaries | Experimentally confirmed codegen or section-layout shifts if merged (`src/GTMENU/cd/cd_set_idle_callbacks.c`, `src/GTMENU/cars/is_special_race_car.c`, `src/GTMAIN/tuning/tune_write_downforce.c`, `src/GTOS/font/draw_text_spaced.c`, plus `#include`-shared `src/GTMAIN/results/lap_result.c` siblings, `src/GTOS/tuning/parts_check.c`, and `src/GTOS/tuning/tune_group_refresh_labels.c`). |
| `COMMON` storage carriers | Separate units required to preserve GNU `ld`'s 4,051-bucket `COMMON` allocation order (`src/BOOT/input/active_pad_id.c`, `src/BOOT/input/active_pad_reset.c`, `src/BOOT/system/gold_silver_entries.c`, and `src/BOOT/splash/splash.c`). |
