# Program map

Gran Turismo splits across five PlayStation executables per regional disc (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`). Every unpacked executable loads at `0x80010000`, enters at its own startup (`src/start.s` then `src/crt_start.c`), and never stays resident in main RAM: moving between modes DMAs the `0xB3C0`-byte `GtosSpuState` record into SPU audio RAM (`0x2000`) and overwrites `0x80010000` through a 256-byte stack-copied BIOS `A(0x43)` (`Exec`) trampoline.

## The five-executable chain

Solid arrows show executable launches (`Exec`); dotted arrows show `GtosSpuState` DMA transfers through SPU RAM (`0x2000`).

```mermaid
flowchart TD
    CNF["SYSTEM.CNF<br/>(STACK = 0x801FFF00)"] --> BOOT["BOOT<br/>SCPS_100.45 / SCUS_941.94 / SCES_009.84<br/>HW init, @(#)GT-ZIP splashes, async GTOS preload"]
    BOOT -->|"gtos.exe"| GTOS["GTOS.EXE<br/>Shell: title, Arcade/Sim hub, options, memory card, movies"]
    GTOS -->|"gtos.exe (US/EU)"| GTOS
    GTOS -->|"gtmenu.exe"| GTMENU["GTMENU.EXE<br/>Dealerships, garage, tuning, car & course select"]
    GTMENU -->|"gtos.exe"| GTOS
    GTMENU -->|"gtmain.exe"| GTMAIN["GTMAIN.EXE<br/>Race engine: 3D GTE renderer, physics, AI, pits, replays"]
    GTOS -->|"gtmain.exe"| GTMAIN
    GTMAIN -->|"gtos.exe"| GTOS
    GTMAIN -->|"gtmenu.exe"| GTMENU
    GTMAIN -->|"gtend.exe (ending unlocked)"| GTEND["GTEND.EXE<br/>Ending movies, staff credits"]
    GTOS -->|"gtend.exe"| GTEND
    GTEND -->|"gtos.exe (also immediately if state[+0x6BF4] == 0)"| GTOS

    SPU[("SPU RAM @ 0x2000<br/>GtosSpuState (0xB3C0 bytes)<br/>magic + payload + 32-bit checksum")]
    BOOT -.->|"SpuWrite"| SPU
    GTOS <-.->|"SpuRead / SpuWrite"| SPU
    GTMENU <-.->|"SpuRead / SpuWrite"| SPU
    GTMAIN <-.->|"SpuRead / SpuWrite"| SPU
    GTEND <-.->|"SpuRead / SpuWrite"| SPU
```

Direct chain-load call sites across the five programs:

- `BOOT` (`src/BOOT/main.c`): preloads `"gtos.exe"` at `end` (immediately above `BOOT`'s `.bss`) and hands off through `start_program()` (`src/BOOT/start_program.c`) into `exec_image()` (`src/common/exec_image.c`).
- `GTOS` (`src/GTOS/stop_system.c`): dispatches `"gtmain.exe"`, `"gtmenu.exe"`, `"gtend.exe"`, and `"gtos.exe"` (US/EU) through `gtosExit()` (`src/GTOS/spu_state_save.c`) and `exec_boot_image()` (`src/common/exec_image.c`).
- `GTMENU` (`src/GTMENU/main.c`, `src/GTMENU/gtmenu_exit_to_exe_west.c`): selects `"gtos.exe"` or `"gtmain.exe"` (`flags & 2`) and launches through `exec_overlay_image()` (`src/common/exec_image.c`).
- `GTMAIN` (`src/GTMAIN/gt_mode_session.c`, `src/GTMAIN/gt_event_record.c`, `src/GTMAIN/arcade_finish.c`, `src/GTMAIN/gtmain_shutdown.c`): selects `"gtos.exe"`, `"gtmenu.exe"`, or `"gtend.exe"`, stages the packed file inside `g_gtmain_replay_ghost_header_tail + 0x8078` (JP) or `+0x9078` (US/EU), and launches through `exec_overlay_from_stack()` (`src/common/exec_image.c`).
- `GTEND` (`src/GTEND/exec_gtos.c`): resets the CRT heap, loads `"gtos.exe"`, writes updated `GtosSpuState` to SPU RAM, stops controllers and audio, and launches `GTOS.EXE` through `psx_exe_launch()` (`src/common/exec_image.c`).

Step-by-step startup and chain-load walkthrough: [systems/boot-and-chainload.md](systems/boot-and-chainload.md).

## Memory map across all fifteen executables

Every unpacked executable loads at `0x80010000` with entry `0x80010000` and zero stack fields in its PS-X EXE header; the initial stack pointer `0x801FFF00` comes from `SYSTEM.CNF` or the outgoing launcher. On disc, BIOS `Exec` starts the packed file's `PSLZ` stub, which relocates itself above the unpacked end, expands the unpacked body backward onto `0x80010000`, and jumps to `_start`. Sections follow GNU `ld` MIPS ECOFF order:

1. `.text`: startup (`0x80010000`–`0x8001008C`) and C init (`src/crt_start.c`, starting at `0x8001008C`, exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`), followed by the program's C and assembly units, the SGI IDO C 7.1 sound driver (all programs except `BOOT`, placed before Sony's library in `GTOS`, `GTMAIN`, and `GTEND`, and ahead of `GTMENU`'s remaining game code), Sony's Runtime Library (starting with `LIBPAD`), and Polyphony's mini-CRT (`src/crt/` and shared helpers).
2. `.rdata` and `.data`: packed directly after `.text` (`_fdata = ceil16(.data_start)`).
3. `.bss` and `COMMON`: cleared to zero in RAM at startup by `src/crt_start.c` from `end` down to `_fbss` (not stored on disc). `.sdata` and `.sbss` are empty in all 15 builds, while the PS-X EXE header still sets `gp0 = ceil16(_fbss) + 0x8000`.

For example, unpacked Japanese `BOOT` is 145,408 bytes (`0x23800`): the `0x800`-byte PS-X EXE header plus a `0x23000`-byte padded body loaded at `[0x80010000, 0x80033000)`. Code runs through `etext = 0x8001D5CC`, `.rdata`/`.data` run through `_fbss = 0x800328BC`, and `.bss`/`COMMON` span `[0x800328BC, 0x8007B0B0)` in RAM.

```
PlayStation Main RAM (2 MiB: 0x80000000 - 0x801FFFFF)
+-------------------------+----------------------------------------------------------+
| 0x80000000 - 0x8000FFFF | PlayStation BIOS kernel, exception vectors, A/B/C tables |
+-------------------------+----------------------------------------------------------+
| 0x80010000 (_ftext)     | src/start.s (_start, _crt_return) + src/crt_start.c      |
|                         | Program C / assembly units                               |
|                         | In-house SGI IDO C 7.1 sound driver (all except BOOT)    |
|                         | Sony Runtime Library (LIBPAD first, then LIBGPU/SPU/...) |
|                         | Polyphony mini-CRT (src/crt/ and shared helpers)         |
+-------------------------+----------------------------------------------------------+
| etext .. _fbss          | .rdata and .data (_fdata = ceil16(.data_start))          |
+-------------------------+----------------------------------------------------------+
| _fbss .. end            | .bss and 16-byte-aligned COMMON blocks (zeroed at boot)  |
+-------------------------+----------------------------------------------------------+
| end .. stack            | Dynamic heap (and BOOT's CD staging buffer at `end`;     |
|                         | GTMAIN reuses replay_ghost_header_tail + 0x8078/0x9078)  |
+-------------------------+----------------------------------------------------------+
| 0x801FFF00              | Initial stack pointer ($sp; supplied by CNF / launcher)  |
|                         | 256-byte stack copy starting at BIOS A(0x43) trampoline  |
+-------------------------+----------------------------------------------------------+

Auxiliary Hardware RAM
- Scratchpad RAM (0x1F800000, 1 KiB): GTMAIN per-tick renderer, suspension & drivetrain workspace
- SPU Audio RAM  (0x00002000, 0xB3C0 B, inclusive end 0xD3BF): GtosSpuState across Exec handoffs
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

One source tree builds all fifteen executables. `include/gt_config.h` maps the command-line build defines (`VERSION_US`, `VERSION_EU`, `REGION_PAL`, `PROGRAM_GTOS`, `PROGRAM_GTEND`) into orthogonal `0`/`1` predicates tested across C source (and into timing/layout constants in `include/region.h`), while the three `ASMPSX` asset wrappers (`src/BOOT/splash_data.s`, `src/GTMAIN/gtmain_fonts.s`, `src/GTMENU/gtmenu_fonts.s`) test `VERSION_US` and `VERSION_EU` directly. Detailed per-release differences live in [history.md](history.md).

- Territory: `GT_LOCALE_JP` (Japan, default baseline), `GT_LOCALE_US` (North America), `GT_LOCALE_EU` (Europe), and `GT_LOCALE_WEST` (shared North America and Europe).
- Video standard: `GT_VIDEO_NTSC` (60/30 Hz) and `GT_VIDEO_PAL` (50/25 Hz PAL timing and display shifts).
- Program role: `GT_PROG_GTOS` and `GT_PROG_GTEND` (for shared CRT buffer ownership).

## Systems

Every subsystem guide under `docs/systems/` is indexed here by architectural layer.

### Core runtime, I/O, and audio

- [Boot and chain-loading](systems/boot-and-chainload.md): `0x80010000` startup, `GtosSpuState` persistence across SPU RAM `0x2000`, and stack-copied BIOS `A(0x43)` handoffs.
- [Disc I/O, archives, and streaming](systems/disc-and-streaming.md): asynchronous ISO 9660 directory walks, `@(#)GT-ARC` and streaming LZSS decoding, nested Western `MENU_IMG.ARC`, CD-XA music, and `STREAM.DAT` movies.
- [Sound driver](systems/sound-driver.md): the deduplicated 24-voice SGI IDO C 7.1 driver (`src/sound/`: 23 C units and 8 CPU-side MIPS assembly units), voice locking and stealing, `"INST"` bank relocation, and `"SEQG"` sequencing.
- [Engine sound playback and race audio mixing](systems/engine-sound.md): `"ENGN"` sample banks, two-voice RPM crossfading, five-layer per-car race mixing, Doppler scaling, and stereo pan.
- [Input and controller](systems/input-and-controller.md): pre-4.2 JP and `4.2-patches` Western `LIBPAD`, 8-slot multitap polling, neGcon and peripheral filtering, Dual Analog/DualShock actuators, and auto-repeat timers.

### Race engine (`GTMAIN`)

- [3D mesh rendering and environment mapping](systems/mesh-rendering.md): COP2/GTE frustum culling and packet emission, course visibility lists, adaptive quad subdivision, car LOD and reflection mapping, hexagonal light flares, and anti-aliased Kanji tiles.
- [Vehicle dynamics, suspension, tires, and collision](systems/vehicle-dynamics.md): Scratchpad-multiplexed multi-pass fixed-point physics, two-half-step axle integration, aerodynamics and slipstream, 6-regime dampers, tire wear, and swept wall/car collisions.
- [Drivetrain, engine, turbo, gears, and wheels](systems/drivetrain-and-wheels.md): sidewall-to-radius math, torque curves, dual-turbo spool lag, AWD torque splits, built-in ABS/TCS, and regional gearbox rules.
- [Course geometry, racing lines, wall probing, and pit stops](systems/course-and-pits.md): track sectors, continuous `Q16` lap distance, analytical straight-and-arc lines, swept corner wall rays, and the lap-seam-safe pit-stop state machine.
- [Race flow, AI, rubber-banding, timing, and replay compression](systems/race-flow-and-replay.md): seven race modes, 1/3 ms NTSC vs 1 ms PAL race clocks, AI cornering and per-car catch-up timesteps, and delta-masked RLE replays.

### Shell, dealerships, and ending (`GTOS`, `GTMENU`, `GTEND`)

- [Shell menus, dealerships, and the binary HTML UI engine](systems/menus-and-garage.md): `GTOS` shell flow, `MENU_RAW.ARC` page lookup and binary HTML parsing, `<AREA>` hit testing, interlaced VRAM cursor glide, and the 3D showroom turntable.
- [Dealership purchases, tuning parts, settings, and Memory Card](systems/purchases-and-parts.md): yen-scale economy, 20 tuning categories in `CARINF.DAT`, `apply_part_commands()` bytecode, EDC-verified saves and settings, `bu%d%d:%s` Memory Card I/O, and naming keyboards.
- [Ending sequence, credits, and MDEC video streaming](systems/ending-and-video.md): `GTEND` cold-boot guard, Root Counter 2 interlaced draw scheduling, deferred-sector CD/MDEC arbitration, `LZCS`/`LZCR` bitstream decoding, and regional credits pacing.

## Where to find things

| To find | Look at |
| --- | --- |
| Program startup and `.bss` clear | `src/start.s` (`0x80010000`–`0x8001008C`) and `src/crt_start.c` (starts `0x8001008C`, exclusive end `0x80010158` JP `BOOT` / `0x80010154` EU `BOOT`) |
| `GTMAIN` regional `main` entry | `src/GTMAIN/gtmain_entry.c` (`main()`, dispatching JP/US/EU startup) |
| Boot sequence and `GTOS.EXE` preload | `src/BOOT/main.c`, `src/BOOT/splash.c`, `src/BOOT/shuffle.c`, `src/BOOT/cd_load_store.c` |
| Stack-trampoline BIOS `Exec` handoff | `src/BOOT/start_program.c`, `src/common/exec_image.c`, `src/GTMAIN/gtmain_shutdown.c` |
| Persistent SPU-RAM state (`GtosSpuState`) | `include/gtos_state.h`, `src/BOOT/cd_load_store.c`, `src/BOOT/pad_vsync.c`, `src/GTEND/credits_layout_build.c`, `src/GTEND/gtos_state_save.c` |
| Forward LZ77 (`@(#)GT-ZIP`) and streaming LZSS | `src/common/gtzip_unpack.c`, `src/common/gtzip_decompress.c`, `src/common/cd_read_lz_stream.c` |
| In-house IDO 7.1 24-voice sound driver | `src/sound/sound_init.c`..`src/sound/voice_start.s`, `include/spu_voice.h`, `src/sound/engine_sound.c` |
| GTE 3D mesh, COP2, and hardware headers | `include/gte_inline.h`, `include/psx_intrinsics.h`, `include/psx_hw.h`, `include/gt_render.h`, `include/gt_mesh_render.h`, `src/GTMAIN/course_block_draw.c`, `src/GTMAIN/scene_mesh_draw.c`, `src/GTMAIN/scene_mesh_draw_clipped.c` |
| Assembly units and hardware operations | [assembly.md](assembly.md) (19 non-library `.s` code units, 60 SDK `.s` units, 11 asset `.s` wrappers) |
| Suspension, collision, drivetrain, and pits | `include/gt_phys_math.h`, `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_collision.c`, `src/GTMAIN/tire_slip_physics.c`, `src/GTMAIN/car_build_transmission.c`, `src/GTMAIN/car_update_time_step.c`, `src/GTMAIN/course_line_follow.c` |
| Dealership purchases and tuning part tables | `src/GTMENU/carinfo_overlay.c`, `src/GTMENU/car_power_calc.c`, `include/part_table.h` |
| `GTMENU` ordering-table pool | `src/GTMENU/ot_pool.h` |
| Shell menu and Memory Card records | `include/memory_card_state.h` (wrapped by `src/GTOS/memory_card_state.h`), `src/GTOS/menu_list.h`, `src/GTOS/menu_command.h`, `include/texture_sprite.h` |
| Controller polling, neGcon, and `LIBPAD` | `src/BOOT/pad_vsync.c`, `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c` |
| Custom 4-entry `LIBGPU:SYS` and JP `GTEND` 3.7 GPU | `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c` |
| Polyphony mini-CRT and global ctors/dtors | `include/gt_crt.h`, `include/heap.h`, `src/crt/exit.c`, `src/crt/ctors.c`, `src/crt/_exit.s`, `src/crt/heap.c`, `src/common/heap_init_region.c`..`src/common/heap_split_block.c` |
| GTE `LZCS` MDEC video decoder | `src/GTEND/mdec_decode_bitstream.c` |

## Source tree overview

The tree holds 1,147 C translation units (1,101 non-library plus 46 in `src/lib/`, alongside 37 per-program `.inc` fragments included into multi-function translation units), 90 assembly files (19 non-library code units, 11 `.data`-only asset wrappers, and 60 Sony Runtime Library `.s` units), 357 shared headers and 64 shared `.inc` fragments under `include/`, and five per-program internal headers (`src/BOOT/boot_internal.h`, `src/GTOS/gtos_internal.h`, `src/GTMENU/gtmenu_internal.h`, `src/GTMAIN/gtmain_internal.h`, `src/GTEND/gtend_internal.h`).

| Directory | Contents |
| --- | --- |
| `src/start.s`, `src/crt_start.c` | Startup assembly (`0x80010000`–`0x8001008C`) and C init (`0x8001008C`, 1 `.c` + 1 `.s`) shared by all 15 executables. |
| `src/common/` | 73 shared `.c` units compiled once per target build and linked across executables: the 5 `heap_*.c` allocator units (`heap_alloc.c`, `heap_free.c`, `heap_init_region.c`, `heap_merge_next.c`, `heap_split_block.c`), `matrix_ops.c`, `gte_matrix.c`, `exec_image.c`, `gtzip_unpack.c`, `gtzip_decompress.c`, `clip_poly_flat.c`, `gt_trig_tables.c`, `spu_set_transfer_mode.c`, `spu_set_transfer_addr.c`, `table_row.c`, and shared TIM, display, font, math, pad, memory-card, camera, and XA helpers. |
| `src/sound/` | 23 shared C units (20 SGI IDO C 7.1 code modules plus 3 lookup-table units) and 8 hand-written CPU-side MIPS assembly voice-driver units forming the deduplicated 24-voice sound driver linked by `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`. |
| `include/` | 357 shared headers (`gt_config.h`, `region.h`, `gt_crt.h`, `heap.h`, `gtos_state.h`, `gte_inline.h`, `psx_intrinsics.h`, `psx_hw.h`, `gt_render.h`, `gt_phys_math.h`, `spu_voice.h`, and domain/library/unit-interface headers) plus 64 shared `.inc` source fragments included into cross-program translation units. |
| `src/BOOT/` | 33 `.c` units, 1 `.s` asset wrapper, and `src/BOOT/boot_internal.h`: bootloader, splash display (`src/BOOT/splash.c`), CD/ISO loader (`cd_io.c`, `iso_dir.c`), SPU state writer, and `start_program()`. |
| `src/GTOS/` | 272 `.c` units, 6 `.s` units (5 asset wrappers plus `matrix_shift_left.s`), and `src/GTOS/gtos_internal.h`: system shell, Arcade/Sim hub, memory-card, and replay screens. |
| `src/GTMENU/` | 203 `.c` units, 3 `.s` units (2 asset wrappers plus `matrix_shift_left.s`), and `src/GTMENU/gtmenu_internal.h`: binary HTML menu engine, dealerships, garage, tuning shops, and ordering-table pool. |
| `src/GTMAIN/` | 414 `.c` units, 8 `.s` units (2 lens-flare renderers, 4 mini-CRT string routines, `gtmain_matrix_shift_left.s`, `gtmain_fonts.s`), and `src/GTMAIN/gtmain_internal.h`: race engine, 3D mesh renderer, physics, drivetrain, AI, pit logic, replays, and shared mini-CRT units. |
| `src/GTEND/` | 69 `.c` units, 2 `.s` asset wrappers, and `src/GTEND/gtend_internal.h`: ending sequence, streaming LZSS, GTE `LZCS` MDEC decoder, and credits renderer. |
| `src/crt/` | 13 `.c` + 1 `.s` units: Polyphony's mini-CRT and global constructor/destructor units (`exit.c`, `ctors.c`, `ctor_pad.c`, `guard.c`, `guard_padding.c`, `state.c`, `state_boot.c`, `atexit_state.c`, `format_state.c`, `sprintf_cursor.c`, `text_tail.c`, `heap.c`, `libgcc2.c`, and BIOS stub `_exit.s`). |
| `src/lib/` | 46 `.c` + 60 `.s` units: reconstructed Sony PsyQ Runtime Library modules (`api`, `c2`, `card`, `cd`, `etc`, `gpu`, `gte`, `libpad`, `libsn`, `press`, `snd`, `spu`). |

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
| Verified GCC 2.7.2 codegen or section-layout boundaries | Experimentally confirmed codegen or section-layout shifts if merged (`src/GTMENU/cd_set_idle_callbacks.c`, `src/GTMENU/is_special_race_car.c`, `src/GTMAIN/tune_write_downforce.c`, `src/GTOS/draw_text_spaced.c`, plus `#include`-shared `src/GTMAIN/lap_result.c` siblings, `src/GTOS/parts_check.c`, and `src/GTOS/tune_group_refresh_labels.c`). |
| `COMMON` storage carriers | Separate units required to preserve GNU `ld`'s 4,051-bucket `COMMON` allocation order (`src/BOOT/active_pad_id.c`, `src/BOOT/active_pad_reset.c`, `src/BOOT/gold_silver_entries.c`, and `src/BOOT/splash.c`). |
