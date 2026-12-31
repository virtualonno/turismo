# Memory layout and the Polyphony mini-CRT

Because each of Gran Turismo's five retail executables overwrites main RAM from `0x80010000` on every mode transition, every executable links Polyphony's self-contained mini-CRT (`src/start.s`, `src/crt_start.c`, `src/crt/`, `src/common/memory/heap_*.c`, and shared string/formatting helpers) rather than relying on a resident kernel or Sony's stock `libsn` startup. This chapter documents the PlayStation's 2 MiB main-RAM partitioning, the `HeapBlock` best-fit allocator, global constructor/destructor lists, custom `__divdi3()` diagnostics, and the 1 KiB Scratchpad multiplexing discipline.

## PlayStation 2 MiB main-RAM partition

Every unpacked PS-X EXE loads at `0x80010000` with zero stack fields in its header; the initial stack pointer `0x801FFF00` comes from `SYSTEM.CNF` (`TCB=4`, `EVENT=10`, `STACK=801fff00`) or the outgoing launcher's `Exec` argument.

```memory-map
v1
title="PlayStation 2 MiB Main RAM layout during GTMAIN execution (Japan SCPS-10045)"
region address=0x80000000..0x80010000 label="PS1 BIOS kernel & A/B/C vectors" note="64 KiB resident" fill=hatch
region address=0x80010000..0x80089E98 label=".text (startup, game, IDO sound, Sony libs, mini-CRT)" note="487.6 KiB" fill=light
region address=0x80089E98..0x800AACC0 label=".rdata + .data" note="131.5 KiB" fill=solid
region address=0x800AACC0..0x801F1C88 label=".bss + 16 B COMMON (zeroed at startup)" note="1,308 KiB" fill=light
region address=0x801F1C88..0x801FBF00 label="Dynamic heap (end .. g_boot_saved_sp - g_crt_heap_buf)" note="40.6 KiB" fill=white
region address=0x801FBF00..0x80200000 label="Stack reserve (0x4000 B) + 256 B Exec trampoline" note="16.25 KiB" fill=hatch
marker at=0x80010000 label="_start / _ftext"
marker at=0x8007F208 label="LIBPAD start"
marker at=0x801FFF00 label="initial $sp"
```

Section anchors follow GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`) conventions across all fifteen binaries ([../program-map.md](../program-map.md#memory-map-across-all-fifteen-executables)):

- `_ftext` = `0x80010000` (`src/start.s`, followed by `src/crt_start.c` at `0x8001008C`), running through `etext`.
- `.rdata` and `.data` pack on 4-byte boundaries directly after `etext`, with `_fdata = ceil16(.data_start)` and `edata = _fbss`.
- `.bss` and 16-byte-aligned `COMMON` symbols span `[_fbss, end)`. `.sdata` and `.sbss` are empty in all fifteen executables (`-G0`), while the PS-X EXE header still records `gp0 = ceil16(_fbss) + 0x8000`.
- Per-program dynamic headroom above `end` varies sharply by executable role: Japanese `BOOT` leaves ~1.52 MiB free above `0x8007B0B0` to preload `GTOS.EXE` at `end`, whereas Japanese `GTMAIN` extends static `.bss` to `0x801F1C88` (Western `GTMAIN_US` to `0x801FB724`), leaving only ~41 KiB (JP) / ~2 KiB (US) between `end` and the 16 KiB stack reserve because race ordering tables, primitive pools, and car slots live in static `.bss`.

## Startup, `.bss` clear, constructors, and exit

1. **Register save and stack setup (`src/start.s`):** `_start` (`0x80010000`–`0x8001004B`) saves `$s0`–`$s7` into `g_boot_saved_regs[8]`, `$sp` into `g_boot_saved_sp`, and `$ra` into `g_boot_saved_ra`. If `g_crt_stack_top` (`src/crt/state.c` or `src/crt/state_boot.c`) is nonzero, it switches `$sp`; otherwise `$sp` remains `0x801FFF00`. `_crt_return` (`0x8001004C`–`0x8001008B`) reverses that save to return `$a0` in `$v0` to a parent loader.
2. **Off-by-one `.bss` clear (`src/crt_start.c`):** `_crt_start()` records section bounds, saves `argc` and `argv` into `g_crt_main_argc` and `g_crt_main_argv`, and clears `.bss` downward with `while (p >= (long *)_fbss) *--p = 0;`. Because `>=` runs one extra iteration at `p == _fbss`, `_fbss - 4` (the last word of `.data`) is overwritten with zero in all fifteen executables; in Japan, `g_crt_main_argc` and `g_crt_main_argv` also sit in `.bss` and get zeroed immediately after being written, whereas North America and Europe initialize both to `0` so they stay in `.data`.
3. **Runtime init, constructors, and teardown:** `_crt_start()` invokes `crt_runtime_init()` (`src/GTMAIN/crt/crt_runtime_init.c`: calls `heap_init()`, `crt_env_init()`, and `crt_init_hook_noop()`), calls `main(argc, argv)` (whose GCC 2.7.2 prologue calls `__main()` -> `__do_global_ctors()` in `src/crt/ctors.c`, walking `__CTOR_LIST__` in reverse order), and passes the exit code to `crt_exit()` (`src/crt/exit.c`: walks `__DTOR_LIST__` forward in `__do_global_dtors()`, then jumps to `_crt_exit` in `src/crt/_exit.s`, which loads `$9 = 6` and invokes PlayStation BIOS `A(0x06)`).

Storage ownership across the mini-CRT is controlled by two compile predicates in `include/gt_config.h`: `GT_CRT_OWNS_BUF_SIZE` (`GT_PROG_GTOS || GT_PROG_GTEND`) and `GT_CRT_OWNS_HEAP_RESERVE` (`!GT_PROG_GTEND`), while `src/crt/heap.c` provides the shared 16 KiB `g_system_dat_buf[16384]` buffer.

## Best-fit `HeapBlock` allocator

Every program's dynamic heap uses a doubly linked, address-ordered list of 16-byte-aligned `HeapBlock` headers (`include/system/heap.h`), whose field names match the comparative Taikenban `GTMENU` diagnostic `"HeapBlock %08X: prev = %08X, next = %08X, size = %08X, flag = %08X\n"`:

```bytefield
v1
bytes 16 endian=little title="HeapBlock allocator header (include/system/heap.h, 16 bytes preceding each 16-byte-aligned payload)"
field name="prev (HeapBlock *)" offset=0 size=4 fill=light
field name="next (HeapBlock *)" offset=4 size=4 fill=light
field name="size (payload bytes)" offset=8 size=4 type="u32"
field name="flag (bit 0 = in use)" offset=12 size=4 type="u32 flag" fill=solid
```

- **Region setup (`heap_init()` / `heap_init_region()` in `src/common/memory/heap_init_region.c`):** Computes `start = (((unsigned int)(end + 15)) & ~15) | 0x80000000` and `top = ((g_boot_saved_sp - g_crt_heap_buf) & ~15) | 0x80000000` (reserving `g_crt_heap_buf` = `0x4000` = 16 KiB below the initial stack pointer), zeroes the entire region with `crt_memset()`, and seeds one free `HeapBlock` spanning `size - 16` bytes at `g_crt_heap_end`.
- **Strict best-fit selection (`heap_alloc()` in `src/common/memory/heap_alloc.c`):** Rounds `size` up to 16 bytes (`aligned = (size + 15) & ~15`), walks the list from `g_crt_heap_end`, and selects the smallest free block with `!(blk->flag & 1) && blk->size >= aligned` using a **strict `<`** tie-breaker (`best == 0 || blk->size < best->size`), so the earliest matching free block wins exact size ties.
- **Splitting (`heap_split_block()` in `src/common/memory/heap_split_block.c`):** Splits only when `blk->size >= size + 32` (requiring room for a 16-byte header plus at least a 16-byte remainder payload), initializing the new trailing `HeapBlock` at `(char *)blk + size + 16`.
- **Bidirectional coalescing (`heap_free()` and `heap_merge_next()` in `src/common/memory/heap_free.c`, `src/common/memory/heap_merge_next.c`):** Clears `blk->flag &= ~1`, walks backward through all contiguous free `prev` blocks to the run start, and repeatedly calls `heap_merge_next(blk)` (`blk->size += next->size + 16`) across every contiguous free `next` block. Notice that in several executables `heap_split_block.c` and `heap_merge_next.c` link in reversed object order, which is why each stays its own translation unit under `src/common/`.

### Worked `HeapBlock` split and coalesce trace

Suppose `heap_init_region()` creates one free block `B0` at `0x80080000` with `size = 0x1000` (4,096 B payload, `flag = 0`):

1. `heap_alloc(0x100)` aligns to `0x100`, verifies `0x1000 >= 0x100 + 32`, and splits `B0` into `B0` (`size = 0x100`, `flag = 1`, payload `0x80080010`) and trailing free block `B1` at `0x80080110` (`size = 0x1000 - 0x100 - 16 = 0x0EF0`, `flag = 0`).
2. `heap_alloc(0x100)` splits `B1` into `B1` (`size = 0x100`, `flag = 1`) and `B2` (`size = 0x0DE0`, `flag = 0`).
3. Calling `heap_free(B0 + 1)` marks `B0` free (`B1` is still in use, so no merge). A later `heap_alloc(0xF0)` rounds up to `0x100`: `B0` (`0x100`) beats `B2` (`0x0DE0`) under strict best-fit `<`, reusing `B0` without splitting because `0x100 < 0x100 + 32`.
4. Freeing `B1` when both `B0` and `B2` are free walks `p = blk->prev` back to `B0` and executes `heap_merge_next()` twice (`0x100 + 16 + 0x100 + 16 + 0x0DE0 = 0x1000`), restoring the original single free block.

## Mini-CRT strings, environment, and custom `__divdi3()`

Alongside the heap, Polyphony links its own C runtime helpers rather than relying on Sony's BIOS `LIBC` wrappers for hot paths:

- **Word-aligned MIPS string routines (`src/GTMAIN/crt/crt_strcmp.s`, `crt_strcpy.s`, `crt_strlen.s`, `crt_strrchr.s`):** Four hand-written `.s` units shared by all five programs align pointers down to 4 bytes, mask pre-start byte lanes, and scan four bytes per word ([../assembly.md](../assembly.md#mini-crt-word-aligned-string-routines)). `crt_memset()` (`src/GTMAIN/crt/crt_memset.c`) compiles from ANSI C89 using `PSX_SWR`/`PSX_SWL` unaligned store intrinsics (`include/hw/psx_intrinsics.h`).
- **Formatted printing and environment (`src/GTMAIN/crt/crt_sprintf.c`, `crt_getenv.c`, `crt_getenv_csv_field.c`, `src/crt/format_state.c`, `sprintf_cursor.c`):** Implements `crt_vsprintf()` and `crt_sprintf_gtos_alias()`, plus `crt_getenv()` querying `KEY=VALUE` pairs inside `SYSTEM.DAT`'s `env_strings` block.
- **64-bit integer arithmetic and `$ra` divide-by-zero trap (`src/crt/libgcc2.c`, `src/GTMENU/math/divdi3.c`, `src/GTMAIN/camera/race_camera.c`):** `GTMENU` and `GTMAIN` link `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`, assembled with `aspsx-2.67-win32`) together with a custom `__divdi3()` wrapper that checks `if (v == 0)`, reads live `$31` via `PSX_GET_RETURN_ADDRESS`, logs `"Division by Zero, called by %08X\n"`, and returns `0` instead of trapping.

## Time-multiplexed 1 KiB Scratchpad RAM (`0x1F800000`)

The PlayStation's 1 KiB fast on-chip Scratchpad (`0x1F800000`–`0x1F8003FF`) holds zero persistent state across frame phases; each pass overlays its own working structure at `0x1F800000` ([vehicle-dynamics.md](vehicle-dynamics.md#multi-pass-tick-order-and-1-kib-scratchpad-multiplexing)):

| Active owner | Struct / layout | Footprint | Source |
| --- | --- | ---: | --- |
| `GTMAIN` Pass 1 (`step_car_dynamics()`) | `PhysScratch` (`step_time` + 6 × 84 B `CarScratch` + 6 × 4 B `CarCtrlScratch`) | 532 B | `src/GTMAIN/car_physics.h`, `tire_slip_physics.c` |
| `GTMAIN` Pass 2 (`update_car_collisions()`) | 4 × `WallProbe` at `0x1F800004` + `SCRATCH_STEP_DELTA` at `0x1F8000B4` | ~220 B | `src/GTMAIN/physics/car_suspension.c`, `car_collision.c` |
| `GTMAIN` Pass 3 (`probe_wheel_surfaces()`) | `WHEEL_QUERY_SCRATCHPAD` (24 × `ContactSample` at `0x1F800004`) | ~964 B | `src/GTMAIN/physics/wheel_contacts.c` |
| `GTMAIN` Pass 4 (`update_car_suspensions()`) | `SpadSusp` (`dt` + 6 × 56 B `SpadCar`) | 340 B | `src/GTMAIN/physics/car_suspension.c` |
| `GTMAIN` 3D rendering (`draw_race_viewport()`) | `RenderCtx` + adaptive quad subdivision stack (`subdiv_stk[25]`, `subdiv_v[38]`) | ~1,024 B | `src/GTMAIN/race/race_frame_loop.c`, `course_block_draw_clipped.c` |
| `GTMENU` showroom (`car_preview_draw()`) | `ScratchCtx` for turntable and 3D preview | ~512 B | `src/GTMENU/cars/car_preview_draw.c` |

For how executables replace each other at `0x80010000` while preserving `GtosSpuState` across SPU RAM `0x2000`, see [boot-and-chainload.md](boot-and-chainload.md).

Proof: `src/start.s` (`_start`, `_crt_return`), `src/crt_start.c` (`_crt_start`), `src/crt/ctors.c` (`__do_global_ctors`), `src/crt/exit.c` (`crt_exit`), `include/system/heap.h`, `src/common/memory/heap_init_region.c` (`heap_init_region`), `src/common/memory/heap_alloc.c` (`heap_alloc`), `src/common/memory/heap_split_block.c` (`heap_split_block`), `src/common/memory/heap_free.c` (`heap_free`), `src/common/memory/heap_merge_next.c` (`heap_merge_next`), `src/GTMENU/math/divdi3.c` (`__divdi3`).
