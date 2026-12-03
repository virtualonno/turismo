# Boot and Chain-Loading

**Question answered:** How does a Gran Turismo executable boot at `0x80010000`, carry player progress across a full main-RAM overwrite, and hand off control to the next packed executable?  
**Inputs:** `SYSTEM.CNF`, the outgoing program's `GtosSpuState` in main RAM, and the target packed `PSLZ` executable on disc.  
**Observable result:** A checksummed `0xB3C0`-byte state block in SPU RAM (`[0x2000, 0xD3BF]` inclusive) and a clean BIOS `A(0x43)` (`Exec`) launch of the unpacked successor at `0x80010000`.

Every authenticated retail Gran Turismo executable loads at `0x80010000`, enters at its own startup at `0x80010000`, and overwrites itself in place when transitioning to another executable. No resident game executable or loader remains in main RAM between retail programs (low RAM `0x80000000`–`0x8000FFFF` remains PlayStation BIOS kernel state; for how this five-program layout evolved from earlier pre-release demos — including the March 1998 French demo's separate SCEE bootstrap — see [../history.md](../history.md)).

## Startup Sequence (`src/start.s` and `src/crt_start.c`)

All fifteen retail executables share the same two-unit startup sequence placed first in `.text` at `0x80010000`:

1. **`_start` (`src/start.s`, `0x80010000`–`0x8001004B`):** Hand-written MIPS assembly saves the caller's `$s0`–`$s7` into `g_boot_saved_regs[8]`, `$sp` into `g_boot_saved_sp`, and `$ra` into `g_boot_saved_ra`. If the optional custom stack pointer word `g_crt_stack_top` (defined in `src/crt/exit*.s`, initialized to `0`) is nonzero, it switches `$sp` to it; otherwise it preserves `0x801FFF00` supplied by `SYSTEM.CNF` or the outgoing launcher (unpacked PS-X EXE headers carry zero stack fields). Jumps to `_crt_start`.
2. **Return stub (`_crt_return` in `src/start.s`, `0x8001004C`–`0x8001008B`):** Restores `$ra`, `$sp`, and `$s0`–`$s7` from the save block, copies `$a0` into `$v0`, and returns to `$ra`.
3. **C initializer (`_crt_start` in `src/crt_start.c`, starts at `0x8001008C`, exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`):**
   - Records linker section extents (`programTextSize = etext - _ftext`, `programDataSize = edata - _fdata`, `programBssSize = end - _fbss`) alongside `_ftext`, `_fdata`, `_fbss`, and stores `argc`/`argv` into `g_crt_main_argc` and `g_crt_main_argv`.
   - Zeroes `.bss`/`COMMON` backward in 32-bit words from `end` down to `_fbss` using `while (p >= (long *)_fbss) *--p = 0;`, so the final iteration at `p == _fbss` writes one off-by-one zero word at `_fbss - 4` (the last word of `.data`). In Japan, `g_crt_main_argc` and `g_crt_main_argv` lie in `.bss`, so that loop clears the saved global copies (though `_crt_start` still passes its own parameter `argc`/`argv` to `main(argc, argv)`); North America and Europe initialize both globals to `0` so they live in `.data` and preserve their saved copies.
   - Calls `crt_runtime_init()` (`src/GTMAIN/crt_runtime_init.c`, declared in `include/gt_crt.h`: `heap_init()` in `src/common/heap_init.c`, `crt_env_init()`, and `crt_init_hook_noop()`).
   - Calls `main(argc, argv)`, whose compiler-emitted prologue invokes `__main()` -> `__do_global_ctors()` in `src/crt/exit*.s` (`src/GTMAIN/gtmain_exit.s` in `GTMAIN`).
   - Passes `main`'s return code to `crt_exit` (`src/crt/exit*.s` / `src/GTMAIN/gtmain_exit.s`: `__do_global_dtors()` -> `_crt_exit()` in `src/crt/_exit.s`, BIOS `A(0x06)`).

## Boot Program (`src/BOOT/`)

`BOOT` (`SCPS_100.45` / `SCUS_941.94` / `SCES_009.84`) is launched by the PlayStation BIOS via `SYSTEM.CNF` (`TCB = 4`, `EVENT = 10`, `STACK = 801fff00`). Its `main` (`src/BOOT/main.c`) executes a deterministic seven-stage boot sequence:

1. **Hardware startup:** Calls `ResetCallback()`, `CdInit()`, initializes controllers (`src/BOOT/pad_init.c` -> `PadInitDirect` + `PadStartCom`), initializes the GPU (`ResetGraph(3)`), geometry coprocessor (`InitGeom()`), and installs the VSync callback (`src/BOOT/vsync_init.c`).
2. **Initial `GtosSpuState` creation:** Zeroes the `0xB3C0`-byte persistent state block, stamps its regional integer magic (`0x47544F53` `"GTOS"`, LE bytes `53 4F 54 47` in Japan; `0x47546F73` `"GTos"`, LE bytes `73 6F 54 47` in North America and Europe), sets `view_scale = 3809` and `view_volume = 214`, writes regional defaults (Japan: `jp_arcade_laps = 1`, `jp_sim_laps = 1`; North America: `view_position = 2`, `arcade_laps = 1`, `sim_laps = 1`, `handicap = 1`, `sim_handicap = 1`, `music_volume = 255`, `sfx_volume = 255`, `selected_language = 6`, `speed_unit = 1`; Europe: the same Western counts/volumes with `view_position = 0`, `selected_language = 6`, and `speed_unit` left at its zero-filled default), initializes `bindings[0]` and `bindings[1]` via `init_pad_bindings`, and populates default leaderboard/record tables (`src/BOOT/init_state_tables.c`, `src/BOOT/default_records.c`, `src/BOOT/gold_silver_entries.c`).
3. **Asynchronous `GTOS.EXE` preload:** Queues an asynchronous CD-ROM read of `"gtos.exe"` directly into free main RAM beginning at `end` (immediately above `BOOT`'s `.bss`), via `src/BOOT/cd_load_start.c`.
4. **Boot splash presentation (`src/BOOT/splash.c`, `src/BOOT/splash_draw.c`):** Configures display buffers and ordering tables, decompresses the embedded `@(#)GT-ZIP` splash images (`src/BOOT/splash_data.s`) using `src/common/gtzip_unpack.c` (`include/common_gtzip_unpack.inl`) -> `src/common/gtzip_decompress.c` (`include/common_gtzip_decompress.inl`), and runs the splash sequence while `GTOS.EXE` streams from disc (`splash_draw`, `splash_update`, and `splash_is_done` in `src/BOOT/splash_draw.c`). In Western builds, `show_boot_splash` calls `show_region_screen()` (`src/BOOT/region_screen.c`): Europe displays the 19,876-byte warning splash (`k_boot_splash_eu_warning_gtzip`) for 150 PAL VBlanks (3 seconds) while polling `cd_load_poll()`, then clears VRAM over 3 VBlanks before the main splashes and passes PAL display mode `38` (vs `6` in North America and `5` in Japan); North America retains the same 19,876-byte blob in `.data` (`BOOT_US`), but its `show_region_screen()` is an empty stub.
5. **CD transfer barrier:** Spins until the asynchronous `GTOS.EXE` read completes (`src/BOOT/cd_load_poll.c`).
6. **SPU-RAM state handoff (`src/BOOT/store_state.c`):**
   - Calls `SpuInit()`.
   - Converts elapsed VSync ticks to seconds (`ticks / 50` in Europe, `ticks / 60` in Japan and North America) and adds them to record offset `+0x40` (payload `+0x3C`).
   - Computes the 32-bit EDC over half-open `[0, offsetof(checksum))` (`src/BOOT/state_checksum.c`; exact bit recurrence in [../formats.md](../formats.md#shared-32-bit-edc-recurrence-srcbootstate_checksumc)).
   - Silences all 24 SPU voice volume registers (`0x1F801C00` + `i * 16`).
   - Sets the SPU transfer address to `0x2000`, selects DMA mode, writes all `0xB3C0` bytes (`[0x2000, 0xD3BF]` inclusive, including trailing pad) via `SpuWrite`, waits for `SpuIsTransferCompleted(1)`, and calls `SpuQuit()`.
7. **Teardown and stack-trampoline `Exec` (`src/BOOT/start_program.c`, `src/common/exec_image.c` / `include/common_exec_image.inl`):**
   - Stops controllers (`pad_shutdown`), VSync hooks, and `StopCallback()`.
   - Enters a critical section (`EnterCriticalSection()`), flushes caches (`FlushCache()`), copies **256 bytes starting at `exec_image`** (`src/common/exec_image.c` -> `include/common_exec_image.inl`, whose own routine extent in JP `BOOT` is 132 bytes, so the 256-byte copy also captures following bytes) into a local 256-byte stack buffer (`int code[64]`), and invokes that stack copy with `(load_buf, 0x801FFF00)`.
   - Running from the stack so it can overwrite `0x80010000`, the trampoline copies `struct XF_HDR` from `load_buf`, copies `head.exec.t_size` bytes from `load_buf + 0x800` onto `head.exec.t_addr` (`0x80010000`), sets `head.exec.s_addr = 0x801FFF00` and `s_size = 0`, and calls BIOS `A(0x43)` (`Exec(&head.exec, 1, 0)`).

### Boot Splash Stage Table and Shiftability Proof

`src/BOOT/splash_draw.c` owns `splash_draw`, `splash_update`, `splash_is_done`, and their shared 4-element stage table:

```c
static int k_boot_splash_stage_sentinel[4] = {
    0,
    (int)draw_splash_page0,
    (int)draw_splash_page1,
    0,
};
```

with `k_boot_splash_draw_stages` aliased to `k_boot_splash_stage_sentinel + 4` so `splash_draw` can read `(k_boot_splash_stage_sentinel[idx], k_boot_splash_stage_sentinel[idx + 1])` across the leading zero sentinel while `splash_is_done` tests `k_boot_splash_draw_stages[g_boot_splash_stage_idx] == 0`.

This layout was proven directly by a headless **shiftability test** on `BOOT` that vacated `splash_update`'s original code range `[0x8001091C, 0x80010994)` with `0xDEADC0DE` and relocated `splash_update` to `0x8001610C`:
- **Defect uncovered and eliminated:** Earlier, `k_boot_splash_stage_sentinel[1]` and `k_boot_splash_draw_stages[3]` lived in separate translation units, making `splash_draw` silently rely on adjacent `.data` placement in link order. Relocating `splash_update` broke that implicit adjacency; merging `splash_draw`, `splash_update`, and `splash_is_done` over one contiguous `k_boot_splash_stage_sentinel[4]` table in `src/BOOT/splash_draw.c` removed the cross-TU dependency while keeping every linked byte identical.
- **Measured shifted-run result:** Across all 4 positive and negative controls, the relocated build produced **`120/120` identical display frames**, identical display configuration, identical GP0 primitive counts, identical SPU writes, identical memory-card state, identical logical CD reads, and **`0` hits** in the vacated `[0x8001091C, 0x80010994)` window.
- **Harness-side shifted-plane caveats:** Two comparison artifacts remain expected under relocation: (1) the raw GP0 32-bit word hash reflects unused/ignored low address bits of shifted RAM buffers even though frames and GP0 primitive counts match identically, and (2) `printf` calls that log pointer values print relocated addresses in console output.

### Two Separate Transfers Across a Mode Switch

Executable replacement and state persistence are **two independent transfers** with different hardware paths and failure semantics:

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

## Five-Program Handoff Reference

Every executable in the chain implements the same SPU-RAM persistence contract (`include/gtos_state.h`, `0xB3C0` bytes at SPU RAM `0x2000`) and copies 256 bytes starting at its position-independent BIOS `A(0x43)` (`Exec`) trampoline onto the stack before overwriting `0x80010000`:

| Program | Entry (`main`) | SPU State Load | SPU State Save | Stack Launcher -> BIOS `A(0x43)` Stub | Outgoing Targets |
| --- | --- | --- | --- | --- | --- |
| **`BOOT`** | `src/BOOT/main.c` (`main`) | *(creates initial state)* | `src/BOOT/store_state.c` (`store_gtos_state`) | `start_program` (`src/BOOT/start_program.c`) -> `exec_image` (`src/common/exec_image.c`) | `gtos.exe` |
| **`GTOS`** | `src/GTOS/main.c` (JP), `src/GTOS/main_west.c` (US/EU) | `src/GTOS/spu_state_load.c` (`spu_state_load`) | `src/GTOS/spu_state_save.c` (`spu_state_save`) | `exec_boot_image` -> `exec_trampoline` (`src/GTOS/exec_trampoline.c`) | `gtmain.exe`, `gtmenu.exe`, `gtend.exe`, and `gtos.exe` *(self-edge in US/EU via `src/GTOS/exec_program.c`)* |
| **`GTMENU`** | `src/GTMENU/main.c` (`main`) | `src/GTMENU/gtmenu_spu_state_load.c` (`gtmenu_spu_state_load`) | `src/GTMENU/gtmenu_spu_state_save.c` (`gtmenu_spu_state_save`) | `exec_overlay_image` -> `exec_overlay_stub` (`src/GTMENU/exec_overlay_stub.c`) | `gtos.exe`, `gtmain.exe` (`src/GTMENU/main.c` / `src/GTMENU/gtmenu_exit_to_exe_west.c`) |
| **`GTMAIN`** | `src/GTMAIN/gtmain_entry_jp.c`, `src/GTMAIN/gtmain_entry_us.c` (`gtmain_entry_us` / `gtmain_entry_eu`; `main` -> `gtmain_run_main` in `src/GTMAIN/gtmain_shutdown.c`) | `src/GTMAIN/spu_read_gtos_state.c` (`spu_read_gtos_state`) | `src/GTMAIN/spu_write_gtos_state.c` (`spu_write_gtos_state`) | `exec_overlay_from_stack` -> `exec_psx_buffer` (`src/GTMAIN/exec_psx_buffer.c`) | `gtos.exe`, `gtmenu.exe`, `gtend.exe` (`src/GTMAIN/session.c`, `src/GTMAIN/race_prize_award.c`, `src/GTMAIN/arcade_race_result.c`, `src/GTMAIN/gtmain_exec_next.c`) |
| **`GTEND`** | `src/GTEND/main.c` (`main`) | `src/GTEND/gtos_state_load.c` (`gtos_state_load`) | `src/GTEND/gtos_state_save.c` (`gtos_state_save`) | `psx_exe_launch` -> `psx_exe_exec_trampoline` (`src/GTEND/psx_exe_exec_trampoline.c`) | `gtos.exe` (`src/GTEND/exec_gtos.c`) |
