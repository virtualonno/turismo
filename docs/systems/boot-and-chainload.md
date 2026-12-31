# Boot and chain-loading

Every retail Gran Turismo executable loads at `0x80010000`, enters at its own startup at `0x80010000`, and overwrites itself in place when switching to another program. No game loader remains resident in main RAM between executables; low RAM (`0x80000000`–`0x8000FFFF`) holds only PlayStation BIOS kernel state. To carry player progress across a full main-RAM overwrite, the outgoing program DMAs a checksummed `0xB3C0`-byte `GtosSpuState` block into SPU audio RAM (`[0x2000, 0xD3BF]` inclusive) and launches the next `PSLZ`-packed executable through a 256-byte stack-copied BIOS `A(0x43)` (`Exec`) trampoline. (For how this five-program split evolved from earlier pre-release demos, see [../history.md](../history.md).)

## Startup sequence

All fifteen retail executables share the same two-unit startup sequence linked first in `.text` at `0x80010000`:

1. `_start` (`src/start.s`, `0x80010000`–`0x8001004B`): hand-written MIPS assembly saves the caller's `$s0`–`$s7` into `g_boot_saved_regs[8]`, `$sp` into `g_boot_saved_sp`, and `$ra` into `g_boot_saved_ra`. If `g_crt_stack_top` (`src/crt/state.c` / `src/crt/state_boot.c`, initialized to 0) is nonzero, it switches `$sp` to that address; otherwise it preserves `0x801FFF00` supplied by `SYSTEM.CNF` or the outgoing launcher (unpacked PS-X EXE headers leave stack fields zero). It then jumps to `_crt_start`.
2. `_crt_return` (`src/start.s`, `0x8001004C`–`0x8001008B`): restores `$ra`, `$sp`, and `$s0`–`$s7` from the save block, moves `$a0` into `$v0`, and returns to `$ra`.
3. `_crt_start` (`src/crt_start.c`, starting at `0x8001008C`, exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`): records linker section extents (`programTextSize = etext - _ftext`, `programDataSize = edata - _fdata`, `programBssSize = end - _fbss`) alongside `_ftext`, `_fdata`, and `_fbss`, and stores `argc` and `argv` into `g_crt_main_argc` and `g_crt_main_argv`. It then zeroes `.bss` and `COMMON` downward in 32-bit words with `while (p >= (long *)_fbss) *--p = 0;`, so the final iteration at `p == _fbss` zeroes `_fbss - 4` (the last word of `.data`). In Japan, `g_crt_main_argc` and `g_crt_main_argv` lie in `.bss`, so that loop erases the saved global copies immediately after storing them (`_crt_start` still passes its own parameters to `main(argc, argv)`); North America and Europe initialize both globals to 0 so they live in `.data`. `_crt_start` next calls `crt_runtime_init` (`src/GTMAIN/crt/crt_runtime_init.c`, declared in `include/gt_crt.h`: `heap_init` in `src/common/memory/heap_init_region.c`, `crt_env_init`, and `crt_init_hook_noop`), calls `main(argc, argv)` (whose compiler prologue calls `__main` -> `__do_global_ctors` in `src/crt/ctors.c`), and passes the return code to `crt_exit` (`src/crt/exit.c`: `__do_global_dtors` -> `_crt_exit` in `src/crt/_exit.s`, BIOS `A(0x06)`).

## Boot program

The PlayStation BIOS launches `BOOT` (`SCPS_100.45`, `SCUS_941.94`, or `SCES_009.84`) from `SYSTEM.CNF` (`TCB = 4`, `EVENT = 10`, `STACK = 801fff00`). Its `main` (`src/BOOT/system/main.c`) runs a seven-stage sequence:

1. Hardware startup: calls `ResetCallback`, `CdInit`, initializes controllers (`src/BOOT/input/pad_vsync.c`: `PadInitDirect` and `PadStartCom`), initializes the GPU (`ResetGraph(3)`) and GTE (`InitGeom`), and installs the VSync callback.
2. Initial `GtosSpuState` creation: zeroes the `0xB3C0`-byte state block, stamps its regional integer magic (`0x47544F53` `"GTOS"`, LE bytes `53 4F 54 47`, in Japan; `0x47546F73` `"GTos"`, LE bytes `73 6F 54 47`, in North America and Europe), sets `view_scale = 3809` and `view_volume = 214`, writes regional defaults (Japan: `jp_arcade_laps = 1`, `jp_sim_laps = 1`; North America: `view_position = 2`, `arcade_laps = 1`, `sim_laps = 1`, `handicap = 1`, `sim_handicap = 1`, `music_volume = 255`, `sfx_volume = 255`, `selected_language = 6`, `speed_unit = 1`; Europe: the same Western counts and volumes with `view_position = 0`, `selected_language = 6`, and `speed_unit` left zero), populates `bindings[0]` and `bindings[1]` via `init_pad_bindings`, and fills default leaderboard and record tables (`src/BOOT/system/default_records.c`, `src/BOOT/system/gold_silver_entries.c`).
3. Asynchronous `GTOS.EXE` preload: starts an asynchronous CD-ROM read of `"gtos.exe"` directly into free main RAM beginning at `end` (immediately above `BOOT`'s `.bss`) via `src/BOOT/system/shuffle.c`.
4. Boot splash presentation (`src/BOOT/splash/splash.c`): configures display buffers and ordering tables, decompresses the embedded `@(#)GT-ZIP` splash images (`src/BOOT/splash/splash_data.s`) through `src/common/cd/gtzip_unpack.c` and `src/common/cd/gtzip_decompress.c`, and runs `splash_draw`, `splash_update`, and `splash_is_done` while `GTOS.EXE` streams from disc. In Western builds, `show_boot_splash` calls `show_region_screen`: Europe displays the 19,876-byte warning splash (`k_boot_splash_eu_warning_gtzip`) for 150 PAL VBlanks (3 seconds) while polling `cd_load_poll`, clears VRAM over 3 VBlanks, and selects PAL display mode 38 (vs 6 in North America and 5 in Japan); North America keeps the same 19,876-byte blob in `.data` (`BOOT_US`), but its `show_region_screen` body is empty.
5. CD transfer barrier: waits until the asynchronous `GTOS.EXE` read completes (`src/BOOT/cd/cd_load_store.c`).
6. SPU-RAM state handoff (`src/BOOT/cd/cd_load_store.c`): calls `SpuInit`, converts elapsed VSync ticks to seconds (`ticks / 50` in Europe, `ticks / 60` in Japan and North America) and adds them to record offset `+0x40` (payload `+0x3C`), computes the 32-bit EDC over half-open `[0, offsetof(checksum))` (`src/BOOT/input/pad_vsync.c`, recurrence in [../formats.md](../formats.md#shared-32-bit-edc-recurrence-srcbootinputpad_vsyncc)), silences all 24 SPU voice volume registers (`0x1F801C00 + i * 16`), sets the SPU transfer address to `0x2000` in DMA mode, writes all `0xB3C0` bytes (`[0x2000, 0xD3BF]` inclusive, including trailing pad) via `SpuWrite`, waits for `SpuIsTransferCompleted(1)`, and calls `SpuQuit`.
7. Teardown and stack-trampoline `Exec` (`src/BOOT/system/start_program.c`, `src/common/cd/exec_image.c`): stops controllers (`pad_shutdown`), VSync hooks, and `StopCallback`, enters a critical section (`EnterCriticalSection`), flushes caches (`FlushCache`), copies 256 bytes starting at `exec_image` (whose own routine extent in JP `BOOT` is 132 bytes, so the copy also captures adjacent bytes) into a local stack buffer (`int code[64]`), and invokes that stack copy with `(load_buf, 0x801FFF00)`. Running from the stack so it can overwrite `0x80010000`, the trampoline copies `struct XF_HDR` from `load_buf`, copies `head.exec.t_size` bytes from `load_buf + 0x800` onto `head.exec.t_addr` (`0x80010000`), sets `head.exec.s_addr = 0x801FFF00` and `s_size = 0`, and calls BIOS `A(0x43)` (`Exec(&head.exec, 1, 0)`).

### Boot splash stage table

`src/BOOT/splash/splash.c` defines `splash_draw`, `splash_update`, `splash_is_done`, and their 4-element stage table in one translation unit:

```c
static int k_boot_splash_stage_sentinel[4] = {
    0,
    (int)draw_splash_page0,
    (int)draw_splash_page1,
    0,
};
```

Keeping all three routines and `k_boot_splash_stage_sentinel[4]` together lets `splash_draw` read `(k_boot_splash_stage_sentinel[idx], k_boot_splash_stage_sentinel[idx + 1])` across the leading zero sentinel while `splash_is_done` tests `(k_boot_splash_stage_sentinel + 1)[g_boot_splash_stage_idx] == 0`, with no cross-unit `.data` adjacency dependency.

### Two independent transfers across a mode switch

Executable replacement and state persistence travel over separate hardware paths with separate failure semantics:

```timing
v1
title "Dual-path mode switch: Main RAM executable replacement vs SPU RAM GtosSpuState persistence"
unit=stage
lane "Main RAM + CD-ROM (Exec)"
lane "SPU RAM [0x2000..0xD3BF]"
span "Main RAM + CD-ROM (Exec)" range=0..2 label="Stage packed next EXE (BOOT @ end; GTMAIN @ ghost_tail)" fill=light
span "SPU RAM [0x2000..0xD3BF]" range=1..2 label="Stamp magic + 32-bit EDC, SpuWrite 0xB3C0 B" fill=solid
span "Main RAM + CD-ROM (Exec)" range=2..4 label="256 B stack trampoline copies body -> 0x80010000, BIOS A(0x43)" fill=solid
span "SPU RAM [0x2000..0xD3BF]" range=2..5 label="Persists intact across Main RAM overwrite" fill=light
span "Main RAM + CD-ROM (Exec)" range=4..5 label="PSLZ unpacks backward -> _start -> clears .bss" fill=white
span "SPU RAM [0x2000..0xD3BF]" range=5..6 label="gtosInit SpuRead + verify magic & EDC (reset on mismatch)" fill=solid
span "SPU RAM [0x2000..0xD3BF]" range=6..7 label="Overwritten by INST/ENGN banks during play" fill=hatch
```

## Five-program handoff reference

Every executable in the chain enforces the same SPU-RAM persistence contract (`include/system/gtos_state.h`, `0xB3C0` bytes at SPU RAM `0x2000`) and copies 256 bytes starting at its position-independent BIOS `A(0x43)` trampoline onto the stack before overwriting `0x80010000`:

| Program | Entry (`main`) | SPU state load | SPU state save | Stack launcher -> BIOS `A(0x43)` stub | Outgoing targets |
| --- | --- | --- | --- | --- | --- |
| `BOOT` | `src/BOOT/system/main.c` (`main`) | *(creates initial state)* | `src/BOOT/cd/cd_load_store.c` (`store_gtos_state`) | `start_program` (`src/BOOT/system/start_program.c`) -> `exec_image` (`src/common/cd/exec_image.c`) | `gtos.exe` |
| `GTOS` | `src/GTOS/system/main.c` (`main`) | `src/GTOS/system/system_data_init.c` (`gtosInit`) | `src/GTOS/audio/spu_state_save.c` (`gtosExit`) | `exec_boot_image` -> `exec_image` (`src/common/cd/exec_image.c`) | `gtmain.exe`, `gtmenu.exe`, `gtend.exe`, and `gtos.exe` *(self-edge in US/EU via `src/GTOS/system/stop_system.c`)* |
| `GTMENU` | `src/GTMENU/system/main.c` (`main`) | `src/GTMENU/audio/gtmenu_spu_state_load.c` (`gtmenu_spu_state_load`) | `src/GTMENU/audio/gtmenu_spu_state_save.c` (`gtmenu_spu_state_save`) | `exec_overlay_image` -> `exec_image` (`src/common/cd/exec_image.c`) | `gtos.exe`, `gtmain.exe` (`src/GTMENU/system/main.c` / `src/GTMENU/system/gtmenu_exit_to_exe_west.c`) |
| `GTMAIN` | `src/GTMAIN/system/gtmain_entry.c` (`main` -> `gtmain_run_main` in `src/GTMAIN/system/gtmain_shutdown.c`) | `src/GTMAIN/audio/spu_read_gtos_state.c` (`spu_read_gtos_state`) | `src/GTMAIN/audio/spu_write_gtos_state.c` (`spu_write_gtos_state`) | `exec_overlay_from_stack` -> `exec_image` (`src/common/cd/exec_image.c`) | `gtos.exe`, `gtmenu.exe`, `gtend.exe` (`src/GTMAIN/race/gt_mode_session.c`, `src/GTMAIN/race/gt_event_record.c`, `src/GTMAIN/race/arcade_finish.c`, `src/GTMAIN/system/gtmain_shutdown.c`) |
| `GTEND` | `src/GTEND/ending/main.c` (`main`) | `src/GTEND/ending/credits_layout_build.c` (`gtosInit`) | `src/GTEND/ending/gtos_state_save.c` (`gtos_state_save`) | `psx_exe_launch` -> `exec_image` (`src/common/cd/exec_image.c`) | `gtos.exe` (`src/GTEND/ending/exec_gtos.c`) |

For the 2 MiB main-RAM memory map, best-fit `HeapBlock` allocator, and Scratchpad multiplexing inside each loaded executable, see [memory-and-mini-crt.md](memory-and-mini-crt.md); for `PSLZ` decompression and disc layout, see [compression-and-volume-layout.md](compression-and-volume-layout.md); for relocation shiftability proof on `src/BOOT/splash/splash.c`, see [../findings/compiler-forensics-and-shiftability.md](../findings/compiler-forensics-and-shiftability.md).

Proof: `src/start.s`, `src/crt_start.c`, `src/BOOT/system/main.c`, `src/BOOT/system/start_program.c`, `src/BOOT/cd/cd_load_store.c`, `src/BOOT/input/pad_vsync.c`, `src/BOOT/splash/splash.c`, `src/common/cd/exec_image.c`, `include/system/gtos_state.h`, `src/GTOS/system/stop_system.c`, `src/GTMENU/system/main.c`, `src/GTMAIN/system/gtmain_shutdown.c`, `src/GTEND/ending/exec_gtos.c`.
