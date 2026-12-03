# Assembly Units and Hardware Operations

This document inventories every assembly source file in the repository and separates two questions that a file suffix alone cannot answer:

- **Representation / Basis** — what this reconstruction places in `.s` (and which assembler turns it into object code).
- **Historical attribution** — what binary evidence supports how the original routine was produced.

An assembly file proves only that this reconstruction assembles those instructions. Stronger attributions require structural evidence: a cross-unit fallthrough boundary, register-save entry conventions that C cannot emit, lock-free MIPS register discipline, direct COP2/GTE frame scheduling, or a match against a shipped library or compiler runtime. Failing to reproduce a routine in C alone never proves the original author wrote assembly.

Two concrete examples explain why neither file extension nor unit count should be read mechanically:
- **Why `.s` does not mean handwritten code:** `src/BOOT/splash_data.s` contains zero instructions (`.data` asset includes only), whereas `src/crt/exit.s` is a mixed carrier combining mini-CRT `crt_exit` and runtime data with prebuilt GNU `libgcc.a` routines (`__do_global_dtors`, `__do_global_ctors`, `__main`) that GNU originally wrote in C.
- **Why a file boundary matters:** `src/GTMAIN/gtmain_matrix_shift_left.s` is a single 4-byte instruction (`sub $6, $0, $6`) with no return, placed in `GTMAIN.LNK` immediately before `src/GTMAIN/gtmain_matrix_shift.c` so execution falls straight through into `gtmain_matrix_shift_right` — a cross-unit boundary ANSI C cannot express.

## Summary of `.s` Files in the Tree

Counting each source unit once (regional releases appear in the `Program(s)` column rather than multiplying the count; **units** and **exported routine entries** are listed separately where one file exports two routines):

| Category | Units | Assembler | Contains `.text`? | Role |
| --- | ---: | --- | --- | --- |
| `GTMAIN` GTE lens-flare renderers | 2 | GNU `as` 2.8.1 | Yes | Whole-routine GTE projection + additive flare packet builders |
| CPU-side MIPS SPU voice-driver units | 24 *(26 exported entries)* | GNU `as` 2.8.1 | Yes | Main-CPU MIPS routines managing the 24-slot voice pool (`GTEND` 3 units / 4 entries, `GTMAIN` 9 units / 10 entries, `GTMENU` 6 units, `GTOS` 6 units) |
| Mini-CRT word-aligned string routines | 4 | GNU `as` 2.8.1 | Yes | Word-loading `strcmp`, `strcpy`, `strlen`, `strrchr` shared by all five programs |
| `matrix_shift_left` fallthrough entries | 3 | GNU `as` 2.8.1 | Yes | Single-instruction `sub $6, $0, $6` falling into `matrix_shift_right` |
| Program entry and BIOS exit contracts | 2 | GNU `as` 2.8.1 | Yes | `src/start.s` (`_start`, `_crt_return`) and `src/crt/_exit.s` (BIOS `A0:06`) |
| Mixed prebuilt `libgcc.a` + mini-CRT exit units | 5 | GNU `as` 2.8.1 | Yes | `crt_exit`, mini-CRT state, and prebuilt GNU `libgcc.a` `__do_global_dtors` / `__do_global_ctors` / `__main` |
| **Total non-library `.s` code units** | **40** | | | |
| Sony PsyQ Runtime Library `.s` units (`src/lib/`) | 60 | `ASMPSX` / Unix `as` | Yes (59) / Data (1) | SDK assembly units (`api` 35, `card` 11, `c2` 10, `gte` 2, `press` 1, `spu` 1); not game assembly |
| Extracted binary asset and font `.s` wrappers | 11 | `ASMPSX` 2.42 | No (`.data` only) | Pure data wrappers including extracted `content/*.inc` blobs and kerning pointer tables |

All twenty-three structured data tables (trigonometry and inverse-trig tables, screen descriptors, sound pitch/pan tables, procedural wheel meshes, Huffman tables, and Japanese string banks) are compiled ANSI C89 `.c` units rather than `.s` files.

---

## `GTMAIN` GTE Hexagonal Lens-Flare Renderers

These two whole MIPS rendering routines save and restore GTE control state, drive COP2 directly with `c2` coprocessor instructions, and splice a 13-packet (`392`-byte) additive flare chain into the ordering table (`DR_TPAGE` `0xE1000220` with `DFE=1, ABR=1` additive blending, six `POLY_G4` quads with opcode `0x3B`, and six `POLY_G3` triangles with opcode `0x33`). They are not C functions wrapping a single projection macro.

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMAIN/draw_course_light_flares.s` (`draw_course_light_flares`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1); no C body | Handwritten MIPS/GTE routine | Saves GTE `H` (`$26`), `OFX`/`OFY` (`$24`–`$25`), `TR` (`$5`–`$7`), and `R11`–`R33` (`$0`–`$4`) into scratch context `+208..+248`; issues `RTPS` (`c2 0x180001`), `LCV1` (`c2 0x4ce012`), `DPCS` (`c2 0x780010`), `GPF12` (`c2 0x198003d`), and four `RTPT` (`c2 0x280030`) calls over 12 hexagonal vertices scaled by `3547/4096` (`≈ √3/2`) with `OFX`/`OFY` temporarily pointed at each lamp's screen center; writes 392 B of linked GPU packets directly and restores GTE state on exit. |
| `src/GTMAIN/draw_object_light_flares.s` (`draw_object_light_flares`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1); no C body | Handwritten MIPS/GTE routine | Identical GTE state save/setup/restore and 392 B (`DR_TPAGE` + 6 `POLY_G4` + 6 `POLY_G3`) packet builder as `draw_course_light_flares`, specialized for trackside object contexts (`ctx+864` per-object scale shift, `ctx+924` OT base, `ctx+928` primitive pointer). |

---

## CPU-Side MIPS SPU Voice-Driver Units

These **24 assembly units (26 exported routine entries)** execute on the **main MIPS R3000A CPU** to allocate, start, update, release, key off, and silence slots in the driver's 24-slot × 40-byte voice pool in main RAM. They do **not** run on the PlayStation SPU, are not one routine per hardware voice, and are distinct from the **59** SGI IDO C 7.1 sound-driver C file paths (`9` `GTEND`, `16` `GTMAIN`, `18` `GTMENU`, `16` `GTOS`) that drive sequencing, sample relocation, and the VSync hardware register flush ([systems/sound-driver.md](systems/sound-driver.md)).

Twenty-two of these twenty-four `.s` units are frameless leaf routines whose register idiom (indexing `slot * 40` via `$1`, using `$24`/`$25` directly, and coordinating with the VSync tick routine through the lock byte at `+4`) is evidence of hand-written assembly rather than recovered original source files or author spellings. The remaining two units (`src/GTEND/sound_stop_all.s` and `src/GTMAIN/sound_stop_all.s`) each export **two** adjacent routines and allocate 24- and 32-byte frames around `jal` calls to silence all 24 slots and flush the driver.

### `GTEND` (3 units, 4 exported entries)

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTEND/voice_alloc.s` (`voice_alloc`) | `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless two-pass round-robin allocator over `g_gtend_spu_voice_mgr` using `$1` for `slot * 40`, `nor $r, $0, $0` for `-1`, direct `$13`–`$15`/`$24`–`$25` temporaries, and the lock-byte protocol (`+4 = 1`); carries the shared `.L_voice_alloc_steal_cmp` / `.L_voice_alloc_steal_replace` tie-breaker fallthrough. |
| `src/GTEND/voice_start.s` (`voice_start`) | `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless staging routine raising write lock (`+4 = 2`), copying pitch/volume/SSA/ADSR/handle/timer/reverb fields into the 40-byte slot, setting `dirty = 7` and `trig = 1`, and releasing `+4 = 0` in the `jr $31` delay slot. |
| `src/GTEND/sound_stop_all.s` (`sound_stop_all_if_init_gtend`, `sound_stop_all_voices_gtend`) | `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routines (2 entries) | Two adjacent routines: `sound_stop_all_if_init_gtend` allocates a 24-byte frame, checks `g_gtend_spu_driver_ready`, and calls `sound_stop_all_voices_gtend` via `jal`; the worker allocates a 32-byte frame, pauses `g_gtend_spu_driver_ready`, loops 24 times advancing by 40 bytes over `g_gtend_spu_voices` (setting `dirty` `+5 = 2` and `stop` `+7 = 1`, clearing `+8`, `+6`, `+4`, and `+0`, and detaching non-null owner handles with `*handle = -1`), flushes via `jal sound_driver_update_gtend`, and restores `g_gtend_spu_driver_ready` in the `jr $31` delay slot. |

### `GTMAIN` (9 units, 10 exported entries)

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMAIN/gtmain_voice_alloc.s` (`gtmain_voice_alloc`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless two-pass round-robin allocator and `.L_voice_alloc_steal_cmp` / `.L_voice_alloc_steal_replace` tie-breaker sequence as `src/GTEND/voice_alloc.s`, targeting `g_gtmain_spu_driver_state`. |
| `src/GTMAIN/gtmain_voice_start.s` (`gtmain_voice_start`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless 40-byte slot stager under lock `+4 = 2` on `g_gtmain_spu_voice_pool`, identical instruction pattern to `src/GTEND/voice_start.s`. |
| `src/GTMAIN/sound_stop_all.s` (`sound_stop_all_if_initialized`, `sound_stop_all`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routines (2 entries) | Two adjacent routines: `sound_stop_all_if_initialized` allocates a 24-byte frame, checks `sound_initialized`, and calls `sound_stop_all` via `jal`; the worker allocates a 32-byte frame, pauses `sound_initialized`, loops 24 times advancing by 40 bytes over `g_gtmain_spu_voice_pool` (setting `dirty` `+5 = 2` and `stop` `+7 = 1`, clearing `+8`, `+6`, `+4`, and `+0`, and detaching non-null owner handles with `*handle = -1`), flushes via `jal sound_flush_voices`, and restores `sound_initialized` in the `jr $31` delay slot. |
| `src/GTMAIN/voice_key_off.s` (`voice_key_off`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked key-off: returns on `*handle < 0`, locks `+4 = 1`, verifies `slot+20 == handle`, sets `stop = 1` (`+7`) under `+4 = 2`, and restores saved `+4` in the `jr $31` delay slot. |
| `src/GTMAIN/voice_release.s` (`voice_release`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked detach: verifies `slot+20 == handle`, zeroes `slot+20`, sets `active = 1`, writes `-1` to `*handle`, and restores `+4` in the return delay slot. |
| `src/GTMAIN/voice_set_pitch.s` (`voice_set_pitch`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked pitch setter: computes `slot * 40` via `$1`, verifies `slot+20 == handle` under `+4 = 1`, raises `+4 = 2`, stores halfword pitch (`+12`), sets `dirty |= 1` (`+5`), and restores saved `+4` in the `jr $31` delay slot. |
| `src/GTMAIN/voice_set_priority.s` (`voice_set_priority`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked priority setter (`+3`) following the identical lock/verify/restore pattern on `g_gtmain_spu_voice_pool`. |
| `src/GTMAIN/voice_set_reverb.s` (`voice_set_reverb`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked reverb-enable setter (`+36`) setting the driver's reverb-dirty flag under lock `+4 = 2` on `g_gtmain_spu_voice_pool`. |
| `src/GTMAIN/voice_set_volume.s` (`voice_set_volume`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked stereo volume setter loading `vol_l`/`vol_r`, storing `+8`/`+10` under `+4 = 2`, setting `dirty |= 2`, and restoring `+4` in the return delay slot. |

### `GTMENU` (6 units, 6 exported entries)

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMENU/gtmenu_voice_alloc.s` (`gtmenu_voice_alloc`) | `GTMENU` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless two-pass allocator and steal fallthrough sequence targeting `g_gtmenu_spu_voice_state`. |
| `src/GTMENU/gtmenu_voice_start.s` (`gtmenu_voice_start`) | `GTMENU` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless `+4 = 2` voice-slot staging sequence targeting `g_gtmenu_spu_voices`. |
| `src/GTMENU/gtmenu_voice_key_off.s` (`gtmenu_voice_key_off`) | `GTMENU` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked key-off sequence targeting `g_gtmenu_spu_voices`. |
| `src/GTMENU/gtmenu_voice_release.s` (`gtmenu_voice_release`) | `GTMENU` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked handle detach sequence targeting `g_gtmenu_spu_voices`. |
| `src/GTMENU/gtmenu_voice_set_pitch.s` (`gtmenu_voice_set_pitch`) | `GTMENU` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked pitch setter targeting `g_gtmenu_spu_voices`. |
| `src/GTMENU/gtmenu_voice_set_volume.s` (`gtmenu_voice_set_volume`) | `GTMENU` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked stereo volume setter targeting `g_gtmenu_spu_voices`. |

### `GTOS` (6 units, 6 exported entries)

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTOS/gtos_voice_alloc.s` (`gtos_voice_alloc`) | `GTOS` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless two-pass allocator and steal fallthrough sequence targeting `gtos_voice_pool`. |
| `src/GTOS/gtos_voice_start.s` (`gtos_voice_start`) | `GTOS` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless `+4 = 2` voice-slot staging sequence targeting `g_gtos_spu_voices`. |
| `src/GTOS/gtos_voice_key_off.s` (`gtos_voice_key_off`) | `GTOS` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked key-off sequence targeting `g_gtos_spu_voices`. |
| `src/GTOS/gtos_voice_release.s` (`gtos_voice_release`) | `GTOS` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked handle detach sequence targeting `g_gtos_spu_voices`. |
| `src/GTOS/gtos_voice_set_pitch.s` (`gtos_voice_set_pitch`) | `GTOS` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked pitch setter targeting `g_gtos_spu_voices`. |
| `src/GTOS/gtos_voice_set_volume.s` (`gtos_voice_set_volume`) | `GTOS` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Same frameless owner-checked stereo volume setter targeting `g_gtos_spu_voices`. |

---

## Mini-CRT Word-Aligned String Routines

A standard C library signature does not imply a C implementation. These four routines are shared by all five programs in every release and use hand-scheduled, alignment-aware MIPS word-loading loops. By contrast, `src/GTMAIN/crt_memset.c` (`crt_memset`) is **compiled ANSI C89** using `PSX_SWR` / `PSX_SWL` from `include/psx_hw.h`.

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMAIN/crt_strcmp.s` (`strcmp`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Masks pre-start bytes with `sllv`/`nor`/`or`, branches on `(s1 - s2) & 3` to select aligned `lw` vs unaligned `lwl`/`lwr` for `s2`, compares all 4 byte lanes per word via `0xff`/`0xff00`/`0x00ff0000`/`0xff000000` masks, and derives `±1` via `sllv`/`sra 31`/`ori 1`. |
| `src/GTMAIN/crt_strcpy.s` (`crt_strcpy`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Aligns `src` down to 4 bytes, dispatches on `src & 3` into an unrolled 4-lane byte-extract (`srl`/`andi`/`sb`) loop with branch-delay destination increments, reloading full words via `lw` and returning `dst` in the `jr $31` delay slot. |
| `src/GTMAIN/crt_strlen.s` (`crt_strlen`, `strlen`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Aligns `s` down with `and $7, $4, -4`, masks pre-start lanes non-zero via `sllv`/`nor`/`or`, tests four byte lanes per word with lane masks in `$9`/`$8`, and returns directly from each lane with `addiu $2, $6, 0..3` in the `jr $31` delay slot. |
| `src/GTMAIN/crt_strrchr.s` (`crt_strrchr`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Aligns `s` down to 4 bytes, replicates target byte `c` into all four byte lanes (`$5`, `$11`, `$10`, `$9`), jumps by `s & 3` into a 4-lane word scan recording the latest match pointer in `$7`, and returns `$7` in the `jr $31` delay slot. |

---

## `matrix_shift_left` Negative-Shift Fallthrough Entries

Each of these three units consists of a **single 4-byte MIPS instruction** — `sub $6, $0, $6` — with no branch, jump, or `jr $31`. In the linker command files (`config/gt/GTMAIN*.LNK`, `GTMENU*.LNK`, `GTOS*.LNK`), each object is placed immediately before the corresponding `*_matrix_shift_right` unit, so calling `matrix_shift_left(dst, src, shift)` negates `$a2` (`$6`) and falls straight through into the first instruction of `matrix_shift_right(dst, src, -shift)`.

```mips
matrix_shift_left:
	sub	$6, $0, $6
```

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMAIN/gtmain_matrix_shift_left.s` (`gtmain_matrix_shift_left`) | `GTMAIN` (JP, US, EU) | 1-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten assembly entry falling through into C `gtmain_matrix_shift_right` | Single `sub $6, $0, $6` with no call or return, placed immediately before `src/GTMAIN/gtmain_matrix_shift.c` in `GTMAIN.LNK` and `GTMAIN_US.LNK`; C cannot emit a frameless 4-byte fallthrough entry across translation units. |
| `src/GTMENU/matrix_shift_left.s` (`matrix_shift_left`) | `GTMENU` (JP, US, EU) | 1-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten assembly entry falling through into C `matrix_shift_right` | Single `sub $6, $0, $6` with no call or return, placed immediately before `src/GTMENU/matrix_shift_right.c` in `GTMENU.LNK` and `GTMENU_US.LNK`. |
| `src/GTOS/matrix_shift_left.s` (`matrix_shift_left`) | `GTOS` (JP, US, EU) | 1-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten assembly entry falling through into C `matrix_shift_right` | Single `sub $6, $0, $6` with no call or return, placed immediately before `src/GTOS/matrix_shift_right.c` in `GTOS.LNK` and `GTOS_US.LNK`. |

---

## Program Entry and BIOS Exit Contracts

Every executable starts at `0x80010000` in `src/start.s`, which handles the low-level register and stack contract before jumping to the pure ANSI C89 initializer `_crt_start` in `src/crt_start.c` (which records section bounds, clears `.bss`, runs `crt_runtime_init()`, invokes `main(argc, argv)`, and calls `crt_exit`). Separating `src/start.s` from `src/crt_start.c` keeps the assembly entry contract distinct from the compiled C startup.

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/start.s` (`_start`, `_crt_return`; `.data`: `g_boot_saved_sp`, `g_boot_saved_ra`, `g_boot_saved_regs[8]`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | MIPS assembly entry/return unit (GNU `as` 2.8.1, `0x80010000`–`0x8001008C`, plus 40 B saved-register state) | Handwritten CRT startup assembly (`crt0`) | Saves caller `$s0`–`$s7`, `$sp`, and `$ra` into fixed `.data` globals, optionally switches `$sp` to `g_crt_stack_top`, and jumps directly to `_crt_start` (`src/crt_start.c`); `_crt_return` restores caller registers and returns `$a0` in `$v0`. No C compiler can save/switch caller `$sp` and `$s0`–`$s7` across program entry. |
| `src/crt/_exit.s` (`_crt_exit`; `.comm __DTOR_LIST__, 4`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | 4-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten PlayStation BIOS call stub | Loads function selector `6` into `$9` (`$t1`), loads BIOS `A0` vector `0xA0` into `$2`, and jumps to `$2` (`jr $2; nop`) — the standard PlayStation BIOS `A(0x06)` kernel call convention. |

---

## Mixed Prebuilt `libgcc.a` and Mini-CRT Exit Units

These five units are **mixed carriers** assembled with GNU `as` 2.8.1. Each carries two historically distinct pieces together to preserve the original `.text`/`.data`/`.bss`/`.comm` layout of each executable:

1. **Mini-CRT `crt_exit` and runtime globals:** `crt_exit(status)` calls `__do_global_dtors()` then `_crt_exit(status)`; in `BOOT`, `GTEND`, `GTMENU`, and `GTOS`, the same object also defines mini-CRT `.rdata`/`.data`/`.bss` state (`g_crt_stack_top`, `errno`, `g_crt_heap_cur`/`end`/`buf`, `_crt_buf_size`, `k_gtmain_crt_pow10_u64_table`, `g_gtmain_crt_atexit_initialized`, `g_gtmain_sprintf_cursor`, `g_crt_cwd_buf`). In `GTMAIN`, those globals live in compiled mini-CRT C units (`src/GTMAIN/crt_*.c`), so `src/GTMAIN/gtmain_exit.s` holds only `.bss` `s_initialized`, `.comm __CTOR_LIST__`, and the four `.text` routines.
2. **Prebuilt GNU `libgcc.a` routines (`__do_global_dtors`, `__do_global_ctors`, `__main`):** These three exported functions implement GCC 2.7.2's standard C++ / global constructor-destructor runtime (`__DTOR_LIST__` forward walk, `__CTOR_LIST__` sentinel/length-counted reverse walk, and one-shot `s_initialized` guard invoked from `main`'s compiler-emitted prologue). GNU originally compiled them from C into a prebuilt `libgcc.a` archive shipped with the compiler; representing them in `.s` reproduces the prebuilt instruction bytes and shared `s_initialized`/`__CTOR_LIST__` placement without claiming GNU authored them in assembly.

*(Note: `src/crt/libgcc2.c` separately reconstructs `__negdi2` and `__udivmoddi4` in C compiled under the `libgcc2` recipe for `GTMENU` and `GTMAIN`.)*

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/crt/exit.s` (`crt_exit`, `__do_global_dtors`, `__do_global_ctors`, `__main`, plus `BOOT` mini-CRT `.rdata`/`.data`) | `BOOT` (JP, US, EU) | Assembly carrier (GNU `as` 2.8.1) | Mixed: mini-CRT `crt_exit` & state + prebuilt GNU `libgcc.a` (`__do_global_ctors` / `__do_global_dtors` / `__main`, originally C) | Standard GCC 2.7.2 `__CTOR_LIST__` / `__DTOR_LIST__` traversal and `s_initialized` one-shot guard in `__main`, identical instruction stream across all 5 executables; grouped with `BOOT` mini-CRT globals for exact `.data`/`.bss`/`.comm` placement. |
| `src/crt/exit_gtend.s` (`crt_exit`, `__do_global_dtors`, `__do_global_ctors`, `__main`, plus `GTEND` mini-CRT `.rdata`/`.data`) | `GTEND` (JP, US, EU) | Assembly carrier (GNU `as` 2.8.1) | Mixed: mini-CRT `crt_exit` & state + prebuilt GNU `libgcc.a` (`__do_global_ctors` / `__do_global_dtors` / `__main`, originally C) | Identical `.text` routines to `src/crt/exit.s`; carries `GTEND`'s mini-CRT globals including `k_gtmain_crt_pow10_u64_table`. |
| `src/crt/exit_gtmenu.s` (`crt_exit`, `__do_global_dtors`, `__do_global_ctors`, `__main`, plus `GTMENU` mini-CRT `.data`/`.bss`) | `GTMENU` (JP, US, EU) | Assembly carrier (GNU `as` 2.8.1) | Mixed: mini-CRT `crt_exit` & state + prebuilt GNU `libgcc.a` (`__do_global_ctors` / `__do_global_dtors` / `__main`, originally C) | Identical `.text` routines to `src/crt/exit.s`; carries `GTMENU`'s mini-CRT globals including `k_gtmain_crt_pow10_u64_table` and `g_gtmain_sprintf_cursor`. |
| `src/crt/exit_gtos.s` (`crt_exit`, `__do_global_dtors`, `__do_global_ctors`, `__main`, plus `GTOS` mini-CRT `.rdata`/`.data`/`.bss`) | `GTOS` (JP, US, EU) | Assembly carrier (GNU `as` 2.8.1) | Mixed: mini-CRT `crt_exit` & state + prebuilt GNU `libgcc.a` (`__do_global_ctors` / `__do_global_dtors` / `__main`, originally C) | Identical `.text` routines to `src/crt/exit.s`; carries `GTOS`'s mini-CRT globals including `g_crt_cwd_buf`, `k_gtmain_crt_pow10_u64_table`, and `g_gtmain_sprintf_cursor`. |
| `src/GTMAIN/gtmain_exit.s` (`crt_exit`, `__do_global_dtors`, `__do_global_ctors`, `__main`) | `GTMAIN` (JP, US, EU) | Assembly carrier (GNU `as` 2.8.1) | Mixed: mini-CRT `crt_exit` + prebuilt GNU `libgcc.a` (`__do_global_ctors` / `__do_global_dtors` / `__main`, originally C) | Identical `.text` routines plus `s_initialized` (`.bss`) and `__CTOR_LIST__` (`.comm`); `GTMAIN`'s other mini-CRT globals are defined in its compiled C units. |

---

## Sony PsyQ Runtime Library Assembly Units

Separately from the 40 non-library code units above, `src/lib/` contains **60 Sony PsyQ Runtime Library `.s` units** alongside 46 SDK `.c` units. These are **SDK assembly units** matching Sony's shipped Runtime Library archives — not game assembly. Complete per-build archive SHA-256 digests and release mappings live in [build-identities.md](build-identities.md#runtime-library-archives-linked-module-baselines) and `config/gt/libraries.tsv`.

| Directory | `.s` units | Member list | Releases | Contents & Evidence |
| --- | ---: | --- | --- | --- |
| `src/lib/api/` | 35 | [src/lib/api/LIBAPI.LST](../src/lib/api/LIBAPI.LST) | `4.1` (JP), `4.2` (US, EU) | PlayStation BIOS `A0`/`B0`/`C0` kernel call stubs (`a07.s`–`a91.s`, `c68.s`, `c73.s`, `c114.s`, `l02.s`, `l03.s`, `l10.s`), `chclrpad.s`, and `patch.s` (`_patch_pad`). Byte-verified against `LIBAPI.LIB`. |
| `src/lib/card/` | 11 | [src/lib/card/LIBCARD.LST](../src/lib/card/LIBCARD.LST) | `3.7-unix` (JP), `4.2` (US, EU) | BIOS Memory Card call stubs (`a74.s`–`a80.s`, `c112.s`, `c171.s`, `c172.s`), `end.s`, and `patch.s`. Byte-verified against `LIBCARD.A` / `LIBCARD.LIB`. |
| `src/lib/c2/` | 10 | [src/lib/c2/LIBC.LST](../src/lib/c2/LIBC.LST) | `3.7` (JP), `4.2` (US, EU) | BIOS C-library kernel call stubs (`a63.s`, `c19.s`, `c23.s`, `c24.s`, `c36.s`, `c38.s`–`c40.s`, `c42.s`, `c63.s`). Byte-verified against `LIBC.LIB`. |
| `src/lib/gte/` | 2 | [src/lib/gte/LIBGTE.LST](../src/lib/gte/LIBGTE.LST) | `3.7` (JP), `4.2` (US, EU) | `msc00.s` (`InitGeom` / GTE register setup) and `patchgte.s` (`_patch_gte` exception handler patch). Byte-verified against `LIBGTE.LIB`. |
| `src/lib/press/` | 1 | [src/lib/press/LIBPRESS.LST](../src/lib/press/LIBPRESS.LST) | `3.7-unix` (JP), `4.2` (US, EU) | `vlc_c.s` (`DecDCTvlc` / `DecDCTvlc2` MDEC Huffman bitstream decoder). Byte-verified against `LIBPRESS.A` / `LIBPRESS.LIB`. |
| `src/lib/spu/` | 1 | [src/lib/spu/LIBSPU.LST](../src/lib/spu/LIBSPU.LST) | `4.2` (JP, US, EU) | `s_rmp0.s` (`_spu_rev_startaddr` reverb work-area base-address table; `.data` only). Byte-verified against `LIBSPU.LIB`. |

---

## Extracted Binary Asset and Font `.s` Wrappers

An assembly file that emits only data directives, extracted binary includes, or pointer tables is **not** a handwritten code routine. The eleven `.s` files below contain zero `.text` instructions and are assembled by `ASMPSX` 2.42 solely to include extracted binary assets (`config/gt/assets.tsv`, generated under `content/*.inc` from the reader's own retail executables) and adjacent font kerning pointer tables:

| Path | Program(s) | Role |
| --- | --- | --- |
| `src/BOOT/splash_data.s` | `BOOT` (JP, US, EU) | Wraps the 5 extracted `@(#)GT-ZIP` boot splash blobs (`content/boot_splash_*.inc`). |
| `src/GTEND/gtend_data_3.s` | `GTEND` (US, EU) | Wraps 5 extracted US/EU credits graphics and font glyph blobs (`content/gtend_*.inc`), font kerning tables, and adjacent CD/display scalars. |
| `src/GTEND/gtend_data_3_jp.s` | `GTEND` (JP) | Wraps 6 extracted Japanese credits graphics and font glyph blobs (`content/gtend_*_jp.inc`), font kerning tables, and adjacent CD/display scalars. |
| `src/GTMAIN/gtmain_fonts.s` | `GTMAIN` (JP, US, EU) | Includes regional `content/gtend_font*.inc` and `gtend_credits_gfx*.inc` blobs with font metric/kerning pointer tables. |
| `src/GTMENU/gtmenu_fonts.s` | `GTMENU` (JP, US, EU) | Wraps 12 extracted regional menu font glyph/atlas blobs (`content/gtmenu_*.inc`) and font kerning pointer tables. |
| `src/GTMENU/gtmenu_graphic_west.s` | `GTMENU` (US, EU) | 6-line wrapper for the extracted 1,232-byte US/EU `@(#)GT-ZIP` graphic blob (`content/gtmenu_graphic_west.inc`). |
| `src/GTOS/gtos_fonts_jp.s` | `GTOS` (JP) | Includes the 4 Japanese `content/gtend_font*_jp.inc` blobs and kerning pointer tables. |
| `src/GTOS/gtos_fonts_us.s` | `GTOS` (US, EU) | Includes the 4 Western `content/gtend_font*.inc` blobs and kerning pointer tables. |
| `src/GTOS/gtos_post_font3_jp.s` | `GTOS` (JP) | Includes `content/gtend_credits_gfx_jp.inc` and `content/gtend_credits_gfx_jp_tail.inc` plus 4 adjacent CD-XA scalars. |
| `src/GTOS/gtos_post_font3_us.s` | `GTOS` (US, EU) | Includes `content/gtend_credits_gfx.inc` plus `k_kanji_nibble_aa_lut` and 7 adjacent CD-XA/ISO scalars. |
| `src/GTOS/gtos_title_jp.s` | `GTOS` (JP) | Wraps the 16 extracted Japanese MDEC title background and button `.BS` frame blobs (`content/gtos_title_*_jp.inc`). |

---

## C with Hardware Operations

Compiled C units access PlayStation coprocessor and MIPS R3000A instructions that ANSI C89 cannot express directly through three shared reconstruction headers. These are **reconstruction headers**, not claims to Polys Entertainment's original header or macro names:

- **`include/gte_inline.h`** (also pulled in by `include/gt_render.h`):
  - **COP2/GTE command macros** (`GTE_RTPS`, `GTE_RTPT`, `GTE_NCLIP`, `GTE_DPCS`, `GTE_DPCT`, `GTE_OP0`, `GTE_SQR0`, `GTE_GPF12`, `GTE_RTV0`, `GTE_LCV0`, `GTE_LCV1`, `GTE_LLIR`, `GTE_LLV0`, `GTE_LLV1`, `GTE_LLV0BK`–`GTE_LLV2BK`, and unshifted `sf=0` MVMVA variants) are provided in two distinct forms:
    - Padded `GTE_*()` macros prefix two leading `nop`s inside one `asm` statement (`"nop; nop; c2 ..."`).
    - Bare `GTE_*_B()` macros emit the bare `c2` instruction when surrounding instructions supply the COP2 hazard spacing.
  - **24-bit GPU ordering-table splice:** `GT_ADD_PRIM(ot, p)` links a word-aligned GPU packet into an ordering-table entry in a single `asm` template (`lwl`/`swl` at byte offset `+2` preserving each tag's upper length byte). `include/gt_render.h` provides the three-statement `ADD_PRIM(ot, p)` variant where GCC interleaves packet setup with the load, alongside `GTE_LWC2`/`SWC2`/`MFC2`/`LOAD_V*` and split `LWL_OFF`/`LWR_OFF`/`SWL_OFF` helpers.
- **`include/psx_hw.h`**:
  - **Memory-mapped hardware registers (plain C addresses and structs):** interrupt controller (`0x1F801070`), SIO0/SIO1 (`0x1F801040`/`0x1F801050`), DMA channels (`0x1F801080`–`0x1F8010F4`), root counters (`0x1F801100`–`0x1F801128`), CD-ROM (`0x1F801800`), GPU (`0x1F801810`), MDEC (`0x1F801820`), and SPU voice/control registers (`0x1F801C00`–`0x1F801DFF`).
  - **Instruction wrappers (inline MIPS R3000A / BIOS operations):**
    - `PSX_GET_RETURN_ADDRESS(dst)` — reads live `$31` (`$ra`) for diagnostic `printf`s (such as custom `__divdi3` divide-by-zero reporting and missing-file logs).
    - `PSX_SET_BIOS_CALL(id)` / `PSX_SET_BIOS_CALL_A0_43()` — loads the BIOS table function selector into `$9` (`$t1`) ahead of a function-pointer jump to `0xA0` (used by the stack-copied `Exec` trampolines).
    - `MIPS_DIV_START(a, b)`, `MIPS_MULT(a, b)`, `MIPS_MFLO(q)`, `MIPS_MFHI(h)` — asynchronous signed 32-bit HI/LO division/multiplication overlapped with CPU or GTE work (`div $0, a, b` suppresses GNU `as`'s divide-by-zero trap expansion).
    - `PSX_LOAD_UNALIGNED32*`, `PSX_STORE_UNALIGNED32`, `PSX_LWR`, `PSX_LWL`, `PSX_SWR`, `PSX_SWL` — little-endian unaligned 32-bit word load/store primitives used by `src/common/gtzip_decompress.c` (`include/common_gtzip_decompress.inl`), `src/GTMAIN/crt_memset.c`, and packet builders.
