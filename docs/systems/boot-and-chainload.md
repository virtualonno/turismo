# Boot and chain-loading

Every retail Gran Turismo executable loads at `0x80010000`, enters at its own startup at `0x80010000`, and overwrites itself in place when switching to another program. No game loader remains resident in main RAM between executables; low RAM (`0x80000000`–`0x8000FFFF`) holds only PlayStation BIOS kernel state. To carry player progress across a full main-RAM overwrite, the outgoing program DMAs a checksummed `0xB3C0`-byte `GtosSpuState` block into SPU audio RAM (`[0x2000, 0xD3BF]` inclusive) and launches the next `PSLZ`-packed executable through a 256-byte stack-copied BIOS `A(0x43)` (`Exec`) trampoline. (For how this five-program split evolved from earlier pre-release demos, see [../history.md](../history.md).)

## Startup sequence (`src/start.s` and `src/crt_start.c`)

All fifteen retail executables share the same two-unit startup sequence linked first in `.text` at `0x80010000`:

1. `_start` (`src/start.s`, `0x80010000`–`0x8001004B`): hand-written MIPS assembly saves the caller's `$s0`–`$s7` into `g_boot_saved_regs[8]`, `$sp` into `g_boot_saved_sp`, and `$ra` into `g_boot_saved_ra`. If `g_crt_stack_top` (`src/crt/state.c` / `src/crt/state_boot.c`, initialized to 0) is nonzero, it switches `$sp` to that address; otherwise it preserves `0x801FFF00` supplied by `SYSTEM.CNF` or the outgoing launcher (unpacked PS-X EXE headers leave stack fields zero). It then jumps to `_crt_start`.
2. `_crt_return` (`src/start.s`, `0x8001004C`–`0x8001008B`): restores `$ra`, `$sp`, and `$s0`–`$s7` from the save block, moves `$a0` into `$v0`, and returns to `$ra`.
3. `_crt_start` (`src/crt_start.c`, starting at `0x8001008C`, exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`): records linker section extents (`programTextSize = etext - _ftext`, `programDataSize = edata - _fdata`, `programBssSize = end - _fbss`) alongside `_ftext`, `_fdata`, and `_fbss`, and stores `argc` and `argv` into `g_crt_main_argc` and `g_crt_main_argv`. It then zeroes `.bss` and `COMMON` downward in 32-bit words with `while (p >= (long *)_fbss) *--p = 0;`, so the final iteration at `p == _fbss` zeroes `_fbss - 4` (the last word of `.data`). In Japan, `g_crt_main_argc` and `g_crt_main_argv` lie in `.bss`, so that loop erases the saved global copies immediately after storing them (`_crt_start` still passes its own parameters to `main(argc, argv)`); North America and Europe initialize both globals to 0 so they live in `.data`. `_crt_start` next calls `crt_runtime_init` (`src/GTMAIN/crt_runtime_init.c`, declared in `include/gt_crt.h`: `heap_init` in `src/common/heap_init_region.c`, `crt_env_init`, and `crt_init_hook_noop`), calls `main(argc, argv)` (whose compiler prologue calls `__main` -> `__do_global_ctors` in `src/crt/ctors.c`), and passes the return code to `crt_exit` (`src/crt/exit.c`: `__do_global_dtors` -> `_crt_exit` in `src/crt/_exit.s`, BIOS `A(0x06)`).

## Boot program (`src/BOOT/`)

The PlayStation BIOS launches `BOOT` (`SCPS_100.45`, `SCUS_941.94`, or `SCES_009.84`) from `SYSTEM.CNF` (`TCB = 4`, `EVENT = 10`, `STACK = 801fff00`). Its `main` (`src/BOOT/main.c`) runs a seven-stage sequence:

1. Hardware startup: calls `ResetCallback`, `CdInit`, initializes controllers (`src/BOOT/pad_vsync.c`: `PadInitDirect` and `PadStartCom`), initializes the GPU (`ResetGraph(3)`) and GTE (`InitGeom`), and installs the VSync callback.
2. Initial `GtosSpuState` creation: zeroes the `0xB3C0`-byte state block, stamps its regional integer magic (`0x47544F53` `"GTOS"`, LE bytes `53 4F 54 47`, in Japan; `0x47546F73` `"GTos"`, LE bytes `73 6F 54 47`, in North America and Europe), sets `view_scale = 3809` and `view_volume = 214`, writes regional defaults (Japan: `jp_arcade_laps = 1`, `jp_sim_laps = 1`; North America: `view_position = 2`, `arcade_laps = 1`, `sim_laps = 1`, `handicap = 1`, `sim_handicap = 1`, `music_volume = 255`, `sfx_volume = 255`, `selected_language = 6`, `speed_unit = 1`; Europe: the same Western counts and volumes with `view_position = 0`, `selected_language = 6`, and `speed_unit` left zero), populates `bindings[0]` and `bindings[1]` via `init_pad_bindings`, and fills default leaderboard and record tables (`src/BOOT/default_records.c`, `src/BOOT/gold_silver_entries.c`).
3. Asynchronous `GTOS.EXE` preload: starts an asynchronous CD-ROM read of `"gtos.exe"` directly into free main RAM beginning at `end` (immediately above `BOOT`'s `.bss`) via `src/BOOT/shuffle.c`.
4. Boot splash presentation (`src/BOOT/splash.c`): configures display buffers and ordering tables, decompresses the embedded `@(#)GT-ZIP` splash images (`src/BOOT/splash_data.s`) through `src/common/gtzip_unpack.c` and `src/common/gtzip_decompress.c`, and runs `splash_draw`, `splash_update`, and `splash_is_done` while `GTOS.EXE` streams from disc. In Western builds, `show_boot_splash` calls `show_region_screen`: Europe displays the 19,876-byte warning splash (`k_boot_splash_eu_warning_gtzip`) for 150 PAL VBlanks (3 seconds) while polling `cd_load_poll`, clears VRAM over 3 VBlanks, and selects PAL display mode 38 (vs 6 in North America and 5 in Japan); North America keeps the same 19,876-byte blob in `.data` (`BOOT_US`), but its `show_region_screen` body is empty.
5. CD transfer barrier: waits until the asynchronous `GTOS.EXE` read completes (`src/BOOT/cd_load_store.c`).
6. SPU-RAM state handoff (`src/BOOT/cd_load_store.c`): calls `SpuInit`, converts elapsed VSync ticks to seconds (`ticks / 50` in Europe, `ticks / 60` in Japan and North America) and adds them to record offset `+0x40` (payload `+0x3C`), computes the 32-bit EDC over half-open `[0, offsetof(checksum))` (`src/BOOT/pad_vsync.c`, recurrence in [../formats.md](../formats.md#shared-32-bit-edc-recurrence-srcbootpad_vsyncc)), silences all 24 SPU voice volume registers (`0x1F801C00 + i * 16`), sets the SPU transfer address to `0x2000` in DMA mode, writes all `0xB3C0` bytes (`[0x2000, 0xD3BF]` inclusive, including trailing pad) via `SpuWrite`, waits for `SpuIsTransferCompleted(1)`, and calls `SpuQuit`.
7. Teardown and stack-trampoline `Exec` (`src/BOOT/start_program.c`, `src/common/exec_image.c`): stops controllers (`pad_shutdown`), VSync hooks, and `StopCallback`, enters a critical section (`EnterCriticalSection`), flushes caches (`FlushCache`), copies 256 bytes starting at `exec_image` (whose own routine extent in JP `BOOT` is 132 bytes, so the copy also captures adjacent bytes) into a local stack buffer (`int code[64]`), and invokes that stack copy with `(load_buf, 0x801FFF00)`. Running from the stack so it can overwrite `0x80010000`, the trampoline copies `struct XF_HDR` from `load_buf`, copies `head.exec.t_size` bytes from `load_buf + 0x800` onto `head.exec.t_addr` (`0x80010000`), sets `head.exec.s_addr = 0x801FFF00` and `s_size = 0`, and calls BIOS `A(0x43)` (`Exec(&head.exec, 1, 0)`).

### Boot splash stage table

`src/BOOT/splash.c` defines `splash_draw`, `splash_update`, `splash_is_done`, and their 4-element stage table in one translation unit:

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

```
Executable replacement (Main RAM + CD-ROM)              State persistence (SPU RAM)
==================================================      ================================================
1. Stage packed next EXE (0x800 hdr + PSLZ body):       Outgoing main RAM GtosSpuState (0xB3C0 B)
   - BOOT stages at `end`; GTMAIN stages at               │  + elapsed seconds at +0x40
     replay_ghost_header_tail + 0x8078 (JP) /             │  + regional magic ("GTOS" / "GTos")
     + 0x9078 (US/EU); others allocate from heap.         │  + EDC over [0, offsetof(checksum))
                                                          ▼  SpuWrite DMA
2. Stack trampoline (256 B copied onto $sp):            SPU RAM [0x2000, 0xD3BF] inclusive
   - Copies body past +0x800 onto 0x80010000              │  (survives main-RAM overwrite;
   - Sets s_addr = 0x801FFF00, calls BIOS A(0x43)         │   overwritten later once audio loads)
                                                          ▼  SpuRead DMA
3. Packed PSLZ stub starts at packed pc0:               Incoming main RAM GtosSpuState
   - Relocates 0x18C B above unpacked end                 │  Verify magic AND EDC over [0, offsetof(checksum))
   - Expands backward onto 0x80010000, FlushCache         │  On mismatch: zero all 0xB3C0 B AND
   - Jumps to _start (0x80010000) -> clears .bss          │  reinstate regional magic (fresh defaults)
```

## Five-program handoff reference

Every executable in the chain enforces the same SPU-RAM persistence contract (`include/gtos_state.h`, `0xB3C0` bytes at SPU RAM `0x2000`) and copies 256 bytes starting at its position-independent BIOS `A(0x43)` trampoline onto the stack before overwriting `0x80010000`:

| Program | Entry (`main`) | SPU state load | SPU state save | Stack launcher -> BIOS `A(0x43)` stub | Outgoing targets |
| --- | --- | --- | --- | --- | --- |
| `BOOT` | `src/BOOT/main.c` (`main`) | *(creates initial state)* | `src/BOOT/cd_load_store.c` (`store_gtos_state`) | `start_program` (`src/BOOT/start_program.c`) -> `exec_image` (`src/common/exec_image.c`) | `gtos.exe` |
| `GTOS` | `src/GTOS/main.c` (`main`) | `src/GTOS/system_data_init.c` (`gtosInit`) | `src/GTOS/spu_state_save.c` (`gtosExit`) | `exec_boot_image` -> `exec_image` (`src/common/exec_image.c`) | `gtmain.exe`, `gtmenu.exe`, `gtend.exe`, and `gtos.exe` *(self-edge in US/EU via `src/GTOS/stop_system.c`)* |
| `GTMENU` | `src/GTMENU/main.c` (`main`) | `src/GTMENU/gtmenu_spu_state_load.c` (`gtmenu_spu_state_load`) | `src/GTMENU/gtmenu_spu_state_save.c` (`gtmenu_spu_state_save`) | `exec_overlay_image` -> `exec_image` (`src/common/exec_image.c`) | `gtos.exe`, `gtmain.exe` (`src/GTMENU/main.c` / `src/GTMENU/gtmenu_exit_to_exe_west.c`) |
| `GTMAIN` | `src/GTMAIN/gtmain_entry.c` (`main` -> `gtmain_run_main` in `src/GTMAIN/gtmain_shutdown.c`) | `src/GTMAIN/spu_read_gtos_state.c` (`spu_read_gtos_state`) | `src/GTMAIN/spu_write_gtos_state.c` (`spu_write_gtos_state`) | `exec_overlay_from_stack` -> `exec_image` (`src/common/exec_image.c`) | `gtos.exe`, `gtmenu.exe`, `gtend.exe` (`src/GTMAIN/gt_mode_session.c`, `src/GTMAIN/gt_event_record.c`, `src/GTMAIN/arcade_finish.c`, `src/GTMAIN/gtmain_shutdown.c`) |
| `GTEND` | `src/GTEND/main.c` (`main`) | `src/GTEND/credits_layout_build.c` (`gtosInit`) | `src/GTEND/gtos_state_save.c` (`gtos_state_save`) | `psx_exe_launch` -> `exec_image` (`src/common/exec_image.c`) | `gtos.exe` (`src/GTEND/exec_gtos.c`) |
