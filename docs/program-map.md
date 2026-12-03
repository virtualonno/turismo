# Program Map

Gran Turismo is split into five separate PlayStation executables per regional disc (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`). Every unpacked executable loads at `0x80010000`, enters at its own startup (`src/start.s` -> `src/crt_start.c`), and never stays resident in main RAM: moving between major modes DMAs the `0xB3C0`-byte `GtosSpuState` record into SPU audio RAM (`0x2000`) and overwrites `0x80010000` through a stack-copied BIOS `A(0x43)` (`Exec`) trampoline (copying 256 bytes starting at the trampoline routine onto the stack).

## The Five-Executable Chain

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

Direct chain-load call sites across all five executables:
- **`BOOT` (`src/BOOT/main.c`):** preloads `"gtos.exe"` at `end` (immediately above `BOOT`'s `.bss`) and hands off through `start_program` (`src/BOOT/start_program.c`) -> `exec_image` (`src/common/exec_image.c`).
- **`GTOS` (`src/GTOS/stop_system.c`):** dispatches `"gtmain.exe"`, `"gtmenu.exe"`, `"gtend.exe"`, and `"gtos.exe"` (US/EU) through `spu_state_save` (`src/GTOS/spu_state_save.c`) -> `exec_boot_image` (`src/common/exec_image.c`).
- **`GTMENU` (`src/GTMENU/main.c`, `src/GTMENU/gtmenu_exit_to_exe_west.c`):** selects `"gtos.exe"` or `"gtmain.exe"` (`flags & 2`) and launches via `exec_overlay_image` (`src/common/exec_image.c`).
- **`GTMAIN` (`src/GTMAIN/session.c`, `src/GTMAIN/race_prize_award.c`, `src/GTMAIN/arcade_finish.c`, `src/GTMAIN/gtmain_shutdown.c`):** selects `"gtos.exe"`, `"gtmenu.exe"`, or `"gtend.exe"`, stages the packed file inside `g_gtmain_replay_ghost_header_tail + 0x8078` (JP) / `+0x9078` (US/EU), and launches via `exec_overlay_from_stack` (`src/common/exec_image.c`).
- **`GTEND` (`src/GTEND/exec_gtos.c`):** resets the CRT heap, loads `"gtos.exe"`, saves updated `GtosSpuState` to SPU RAM, stops controllers and audio, and executes `GTOS.EXE` via `psx_exe_launch` (`src/common/exec_image.c`).

Full step-by-step startup and chain-load walkthrough: [systems/boot-and-chainload.md](systems/boot-and-chainload.md).

## Memory Map Across All Fifteen Executables

Every unpacked executable loads at `0x80010000` with entry `0x80010000` and zero stack fields in its unpacked PS-X EXE header; the initial stack pointer `0x801FFF00` is supplied by `SYSTEM.CNF` or the outgoing program's launcher. On disc, BIOS `Exec` starts the packed file's `PSLZ` stub, which relocates itself above the unpacked end, expands the unpacked body backward onto `0x80010000`, and jumps to `_start`. Sections lie in GNU `ld` MIPS ECOFF order:

1. **`.text`**: startup (`0x80010000`–`0x8001008C`) and C init (`src/crt_start.c` starting at `0x8001008C`, exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`), followed by the program's own C/assembly units, the SGI IDO 7.1 sound driver (all programs except `BOOT`; immediately before Sony's library in `GTOS`, `GTMAIN`, and `GTEND`, and ahead of `GTMENU`'s remaining game code), Sony's Runtime Library (starting with `LIBPAD`), and Polyphony's mini-CRT (`src/crt/` and shared helpers).
2. **`.rdata` and `.data`**: packed directly after `.text` (`_fdata = ceil16(.data_start)`).
3. **`.bss` and `COMMON`**: cleared to zero in RAM at startup by `src/crt_start.c` from `end` down to `_fbss` (not read from disc); `.sdata` and `.sbss` are empty in all 15 builds, and header `gp0 = ceil16(_fbss) + 0x8000`.

*Worked interval (Japan `BOOT`):* The unpacked file is `145,408` bytes (`0x23800`) = `0x800`-byte PS-X EXE header + `0x23000`-byte padded body loaded at `[0x80010000, 0x80033000)`. Code runs through `etext = 0x8001D5CC`, `.rdata`/`.data` run through `_fbss = 0x800328BC`, and `.bss`/`COMMON` (`[0x800328BC, 0x8007B0B0)`) are cleared in RAM at boot rather than stored on disc.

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

In the tables below, **Library Start** is the start of Sony's Runtime Library region (the exclusive end of preceding program/audio code; Polyphony's own mini-CRT helpers can also follow Sony's library code, and in `GTMENU` the IDO 7.1 sound driver ends earlier at `0x8002F968` JP / `0x800304CC` US / `0x800304E4` EU).

### Japan (`SCPS-10045`)

| Program | Unpacked Size | Library Start | `.text` End (`etext`) | `.bss` Start (`_fbss`) | `.bss` End (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT` | `145,408` B (`0x23000` body) | `0x8001323C` | `0x8001D5CC` | `0x800328BC` | `0x8007B0B0` | `0x8003A8C0` |
| `GTOS` | `522,240` B (`0x7F000` body) | `0x8003C8F4` | `0x80048E64` | `0x8008EB64` | `0x801CE100` | `0x80096B70` |
| `GTMENU` | `393,216` B (`0x5F800` body) | `0x80040C9C` | `0x8004DBF0` | `0x8006F74C` | `0x8009E510` | `0x80077750` |
| `GTMAIN` | `636,928` B (`0x9B000` body) | `0x8007F208` | `0x80089E98` | `0x800AACC0` | `0x801F1C88` | `0x800B2CC0` |
| `GTEND` | `139,264` B (`0x21800` body) | `0x8001723C` | `0x800235CC` | `0x80031168` | `0x8004DA24` | `0x80039170` |

### North America (`SCUS-94194`)

| Program | Unpacked Size | Library Start | `.text` End (`etext`) | `.bss` Start (`_fbss`) | `.bss` End (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT_US` | `165,888` B (`0x28000` body) | `0x800134B0` | `0x8001E2F0` | `0x80037CD4` | `0x800A84A0` | `0x8003FCE0` |
| `GTOS_US` | `417,792` B (`0x65800` body) | `0x8003DC20` | `0x8004B2E0` | `0x800756C4` | `0x801B56C4` | `0x8007D6D0` |
| `GTMENU_US` | `450,560` B (`0x6D800` body) | `0x80041A3C` | `0x8004F850` | `0x8007D234` | `0x800ACA00` | `0x80085240` |
| `GTMAIN_US` | `673,792` B (`0xA4000` body) | `0x8007F9C8` | `0x8008B848` | `0x800B38F4` | `0x801FB724` | `0x800BB900` |
| `GTEND_US` | `208,896` B (`0x32800` body) | `0x80017340` | `0x80023840` | `0x80042378` | `0x8005D864` | `0x8004A380` |

### Europe (`SCES-00984`)

| Program | Unpacked Size | Library Start | `.text` End (`etext`) | `.bss` Start (`_fbss`) | `.bss` End (`end`) | Header `gp0` |
| --- | ---: | --- | --- | --- | --- | --- |
| `BOOT_EU` | `167,936` B (`0x28800` body) | `0x80013580` | `0x8001E3C0` | `0x8003864C` | `0x800A8E10` | `0x80040650` |
| `GTOS_EU` | `419,840` B (`0x66000` body) | `0x8003DDE8` | `0x8004B4A8` | `0x80075B3C` | `0x801B5B34` | `0x8007DB40` |
| `GTMENU_EU` | `450,560` B (`0x6D800` body) | `0x80041A50` | `0x8004F864` | `0x8007D248` | `0x800ACA10` | `0x80085250` |
| `GTMAIN_EU` | `671,744` B (`0xA3800` body) | `0x8007F80C` | `0x8008B68C` | `0x800B3744` | `0x801FB574` | `0x800BB750` |
| `GTEND_EU` | `208,896` B (`0x32800` body) | `0x8001733C` | `0x8002383C` | `0x80042374` | `0x8005D864` | `0x8004A380` |

*(Unpacked file size equals the 2,048-byte `0x800` PS-X EXE header plus the body size in parentheses.)*

## Regional Compile Guards

One source tree builds all three releases using single-define guards (detailed release comparison in [history.md](history.md)):
- **Japan (`SCPS-10045`):** unguarded default (`#else`)
- **North America (`SCUS-94194`):** `#ifdef VERSION_US`
- **Europe (`SCES-00984`):** `#ifdef VERSION_EU` (plus `#ifdef REGION_PAL` for PAL 50 Hz timing/display)
- **Shared Western code:** `#if defined(VERSION_US) || defined(VERSION_EU)` (or `#ifdef VERSION_WEST`)

## Systems

Every subsystem guide under `docs/systems/` is indexed here by the question it answers:

### Core Runtime, I/O, and Audio
- [Boot and Chain-Loading](systems/boot-and-chainload.md) — How does a program start at `0x80010000`, persist `GtosSpuState` across SPU RAM `0x2000`, and overwrite itself via a stack-copied BIOS `A(0x43)` trampoline?
- [Disc Preloading and Streaming Decompression](systems/disc-and-streaming.md) — How does the game read ISO 9660 paths asynchronously, unpack `@(#)GT-ARC` entries and nested Western `MENU_IMG.ARC` packages, and stream CD-XA audio and `STREAM.DAT` video?
- [Sound Driver](systems/sound-driver.md) — How does the deduplicated in-house 24-voice SGI IDO C 7.1 driver (`src/sound/`: `23` C units + `8` CPU-side MIPS assembly units) manage voice locking, stealing, `"INST"` banks, and `"SEQG"` sequences?
- [Engine Sound Synthesis](systems/engine-sound.md) — How does `GTMAIN` load `"ENGN"` banks, crossfade two engine layers across RPM gaps without clicks, and apply Doppler shift and stereo pan?
- [Input and Controller](systems/input-and-controller.md) — How do pre-4.2 JP and `4.2-patches` Western `LIBPAD` poll 8 multitap slots, decode neGcon/peripheral packets, drive Dual Analog/DualShock actuators, and time auto-repeat?

### Race Engine (`GTMAIN`)
- [3D Mesh Rendering and Environment Mapping](systems/mesh-rendering.md) — How does a course visibility entry or car model become COP2/GTE-transformed ordering-table packets, environment reflections, additive flares, and anti-aliased Kanji tiles?
- [Vehicle Dynamics, Suspension, Tires, and Collision](systems/vehicle-dynamics.md) — How does one corner move from wheel contact through two axle half-steps, aerodynamics/slipstream, suspension, tire wear, and swept wall/car collisions into the next tick?
- [Drivetrain, Engine, Turbo, Gears, and Wheels](systems/drivetrain-and-wheels.md) — How do sidewall dimensions, torque curves, dual-turbo lag, AWD differentials, hidden ABS/TCS, and regional gearbox rules turn throttle and steering into axle torque?
- [Course Geometry, Racing Lines, Wall Probing, and Pit Stops](systems/course-and-pits.md) — How do track sectors, continuous lap distance, analytical straight/arc lines, swept wall probes, and the pit-stop state machine coordinate around the lap seam?
- [Race Flow, AI, Rubber-Banding, Timing, and Replay Compression](systems/race-flow-and-replay.md) — How do the seven race modes dispatch, track `1/3 ms` NTSC vs `1 ms` PAL race clocks, warp per-car catch-up timesteps, and compress controller runs into deterministic replays?

### Shell, Dealerships, and Ending (`GTOS`, `GTMENU`, `GTEND`)
- [Shell Menus, Dealerships, and the Binary HTML UI Engine](systems/menus-and-garage.md) — How does a page filename resolve through `MENU_RAW.ARC` (`1,045` JP / `1,043` US & EU pages; `651` dispatch rows + terminator) into parsed binary HTML, `<AREA>` hit tests, an interlaced cursor, and the 3D showroom turntable?
- [Dealership Purchases, Tuning Parts, Settings, and Memory Card](systems/purchases-and-parts.md) — How do yen-scale prices, 20 tuning categories in `CARINF.DAT`, `apply_part_commands` bytecode, EDC-protected saves/settings, and asynchronous `bu%d%d:%s` memory-card transfers work?
- [Ending Sequence, Credits, and MDEC Video Streaming](systems/ending-and-video.md) — How does `GTEND` guard cold boots, schedule interlaced draws with Root Counter 2, arbitrate CD-to-MDEC slices, decode `LZCS`/`LZCR` bitstreams, and pace regional staff credits?

## Where to find things

| To find | Look at |
| --- | --- |
| Program startup & `.bss` clear | `src/start.s` (`0x80010000`–`0x8001008C`) and `src/crt_start.c` (starts `0x8001008C`, exclusive end `0x80010158` JP `BOOT` / `0x80010154` EU `BOOT`) |
| `GTMAIN` regional `main` entry | `src/GTMAIN/gtmain_entry.c` (`main`, dispatching JP/US/EU startup) |
| Boot sequence & `GTOS.EXE` preload | `src/BOOT/main.c`, `src/BOOT/splash.c`, `src/BOOT/shuffle.c`, `src/BOOT/cd_load_store.c` |
| Stack-trampoline BIOS `Exec` handoff | `src/BOOT/start_program.c`, `src/common/exec_image.c`, `src/GTMAIN/gtmain_shutdown.c` |
| Persistent SPU-RAM state (`GtosSpuState`) | `include/gtos_state.h`, `src/BOOT/cd_load_store.c`, `src/BOOT/pad_vsync.c`, `src/GTEND/credits_init.c`, `src/GTEND/gtos_state_save.c` |
| Forward LZ77 (`@(#)GT-ZIP`) & streaming LZSS | `src/common/gtzip_unpack.c`, `src/common/gtzip_decompress.c`, `src/common/cd_read_lz_stream.c` |
| In-house IDO 7.1 24-voice sound driver | `src/sound/sound_init.c`..`src/sound/voice_start.s`, `include/spu_voice.h`, `src/sound/engine_sound.c` |
| GTE 3D mesh, COP2 & hardware headers | `include/gte_inline.h`, `include/psx_hw.h`, `include/gt_render.h`, `include/gt_mesh_render.h`, `src/GTMAIN/course_block_draw.c`, `scene_mesh_draw.c`, `scene_mesh_draw_clipped.c` |
| Assembly units & hardware operations | [assembly.md](assembly.md) (24 non-library `.s` code units, 60 SDK `.s` units, 11 asset `.s` wrappers) |
| Suspension, collision, drivetrain & pits | `include/gt_phys_math.h`, `src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_collision.c`, `src/GTMAIN/tire_slip_physics.c`, `src/GTMAIN/car_build_transmission.c`, `src/GTMAIN/car_update_time_step.c`, `src/GTMAIN/course_line_follow.c` |
| Dealership purchases & tuning part tables | `src/GTMENU/carinfo_offer.c`, `src/GTMENU/car_power_calc.c`, `include/part_table.h` |
| GTMENU ordering-table pool | `src/GTMENU/ot_pool.h` |
| Shell menu & memory-card records | `include/memory_card_state.h` (wrapped by `src/GTOS/memory_card_state.h`), `src/GTOS/menu_list.h`, `src/GTOS/menu_command.h`, `include/texture_sprite.h` |
| Controller polling, neGcon & `LIBPAD` | `src/BOOT/pad_vsync.c`, `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c` |
| Custom 4-entry `LIBGPU:SYS` & JP `GTEND` 3.7 GPU | `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c` |
| Polyphony mini-CRT & global ctors/dtors | `include/gt_crt.h`, `include/heap.h`, `src/crt/exit.s`, `src/crt/exit_gtend.s`, `src/crt/_exit.s`, `src/GTMAIN/gtmain_exit.s`, `src/crt/heap.c`, `src/common/heap_init_region.c`..`src/common/heap_split_block.c` |
| GTE `LZCS` MDEC video decoder | `src/GTEND/mdec_decode_bitstream.c` |

## Source Tree Overview

The tree holds **`1,297`** C translation units (`1,251` non-library + `46` in `src/lib/`: `115` data-only, `600` single-function, and `582` multi-function units), `95` assembly files (`24` non-library code units, `11` `.data`-only asset wrappers, and `60` Sony Runtime Library `.s` units), `88` shared headers under `include/`, and five per-program internal headers (`src/BOOT/boot_internal.h`, `src/GTOS/gtos_internal.h`, `src/GTMENU/gtmenu_internal.h`, `src/GTMAIN/gtmain_internal.h`, `src/GTEND/gtend_internal.h`). Ninety-five units carry explicit regional suffixes (`30` `*_jp`, `18` `*_us`, `12` `*_eu`, `35` `*_west`) where layout, symbol-table, or recipe divergence makes inline `#ifdef` separation lossy, and `37` basenames repeat across programs where per-program code, symbols, or recipes differ.

| Directory | Contents |
| --- | --- |
| `src/start.s`, `src/crt_start.c` | Startup assembly (`0x80010000`–`0x8001008C`) and C init (`0x8001008C`, `1` `.c` + `1` `.s`) shared by all 15 executables. |
| `src/common/` | `68` shared `.c` units compiled once per target build and linked directly across multiple executables (the `5` shared `heap_*.c` allocator units — `heap_alloc.c`, `heap_free.c`, `heap_init_region.c` (also defining `heap_init`), `heap_merge_next.c`, `heap_split_block.c` — plus `matrix_ops.c`, `gte_matrix.c`, `exec_image.c`, `gtzip_unpack.c`, `gtzip_decompress.c`, `clip_poly_flat.c`, `gt_trig_tables.c`, `spu_set_transfer_mode.c`, `spu_set_transfer_addr.c`, `table_row.c`, and shared TIM/display/font/math/pad/memory-card/camera/XA helpers). |
| `src/sound/` | `23` shared C units (`20` SGI IDO C 7.1 code modules + `3` lookup-table C units) and `8` handwritten CPU-side MIPS assembly voice-driver units forming the deduplicated in-house 24-voice sound driver linked by `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`. |
| `include/` | `88` shared headers (`gt_crt.h`, `heap.h`, `region.h`, `gtos_state.h`, `gte_inline.h`, `psx_hw.h`, `gt_render.h`, `gt_phys_math.h`, `spu_voice.h`, and domain/library headers). |
| `src/BOOT/` | `42` `.c` units, `1` `.s` asset wrapper, and `src/BOOT/boot_internal.h`: bootloader, splash display (unified `src/BOOT/splash_draw.c`), CD loader, SPU state writer, and `start_program`. |
| `src/GTOS/` | `315` `.c` units, `6` `.s` units (`5` asset wrappers + `matrix_shift_left.s`), and `src/GTOS/gtos_internal.h`: system shell, Arcade/Sim hub, memory-card and replay screens. |
| `src/GTMENU/` | `236` `.c` units, `3` `.s` units (`2` asset wrappers + `matrix_shift_left.s`), and `src/GTMENU/gtmenu_internal.h`: binary HTML menu engine, dealerships, garage, tuning shops, and ordering-table pool. |
| `src/GTMAIN/` | `487` `.c` units, `9` `.s` units (`2` lens-flare renderers, `4` mini-CRT string routines, `gtmain_matrix_shift_left.s`, `gtmain_exit.s`, `gtmain_fonts.s`), and `src/GTMAIN/gtmain_internal.h`: race engine, 3D mesh renderer, physics, drivetrain, AI, pit logic, replays, and shared mini-CRT units. |
| `src/GTEND/` | `75` `.c` units, `2` `.s` asset wrappers, and `src/GTEND/gtend_internal.h`: ending sequence, streaming LZSS, GTE `LZCS` MDEC decoder, and credits renderer. |
| `src/crt/` | `4` `.c` + `5` `.s` units: Polyphony's mini-CRT and prebuilt `libgcc.a` exit carriers (`exit.s`, `exit_gtos.s`, `exit_gtmenu.s`, `exit_gtend.s`, `_exit.s`, `heap.c`, `libgcc2.c`, `ctor_pad.c`, `rdata_pad.c`). |
| `src/lib/` | `46` `.c` + `60` `.s` units: reconstructed Sony PsyQ Runtime Library modules (`api`, `c2`, `card`, `cd`, `etc`, `gpu`, `gte`, `libpad`, `libsn`, `press`, `snd`, `spu`). |

### Physical-Floor Accounting of Single-Function C Units

Every remaining single-function `.c` translation unit (`600` total across the repository) sits on an audited physical link, compiler-recipe, cross-program, or subsystem boundary:

| Boundary Class | Units | Mechanism |
| --- | ---: | --- |
| `.LNK` order / cross-build placement boundaries | `209` | Non-adjacent in one or more regional `.LNK` scripts, or separated by intervening data/assembly objects |
| Compile-recipe boundaries | `152` | Distinct GCC 2.7.2 optimization or flag zones (`o1_s_nr_hf` vs `o2_hf`, `-fforce-addr`, `-fschedule-insns2`, etc.) |
| Inter-subsystem boundaries | `92` | Adjacent same-recipe units belonging to distinct subsystems, deliberately kept separate for reader clarity |
| Cross-program shared units (`src/common/`, `src/sound/`) | `64` | `54` `src/common/` + `10` `src/sound/` units linked in varying orders across executables (including order-reversed `heap_split_block.c` / `heap_merge_next.c`) |
| Regional Layer 3 units (`*_jp` / `*_us` / `*_eu` / `*_west`) | `45` | Region-specific translation units with divergent link placement or recipes |
| SDK / CRT units (`src/lib/`, `src/crt_start.c`) | `13` | Sony Runtime Library archives and startup CRT |
| Verified GCC 2.7.2 / `.rdata` / `static .data` / `#include` boundaries | `13` | Experimentally confirmed codegen or section-layout shifts if merged (`GTMENU/carwash_open.c`, `GTMENU/cd_set_idle_callbacks.c`, `GTMENU/is_special_race_car.c`, `GTMAIN/menu_slide_transition.c`, `GTMAIN/tune_write_downforce.c`, `GTOS/draw_text_spaced.c`, plus `#include`-shared `lap_result.c` siblings, `GTOS/parts_check.c`, and `GTOS/tune_group_refresh_labels.c`) |
| Tentative `COMMON` storage carriers | `12` | Separate TUs required to preserve GNU `ld` 4,051-bucket `COMMON` allocation order (e.g., `BOOT/active_pad_*`, `BOOT/splash_vsync.c`, `BOOT/gold_silver_entries.c`, `BOOT/splash_fill_black.c`, `BOOT/splash_page0.c`) |
