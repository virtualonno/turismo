# Assembly units and hardware operations

Nineteen non-library `.s` code units, 60 Sony PlayStation Programmer Tool Runtime Library `.s` units, and 11 pure-data asset wrappers ship in assembly across the tree. A `.s` suffix alone separates two distinct questions:

- Representation: what this reconstruction places in `.s` and which assembler turns it into object code.
- Historical attribution: what binary evidence shows how the original routine was produced.

An assembly file proves only that this reconstruction assembles those instructions. Stronger attributions require structural evidence: a cross-unit fallthrough boundary, register-save entry conventions that C cannot emit, lock-free MIPS register discipline, direct COP2/GTE frame scheduling, or a match against a shipped library or compiler runtime. Failing to reproduce a routine in C alone never proves the original author wrote assembly.

Two concrete examples explain why neither file extension nor unit count should be read mechanically: `src/BOOT/splash/splash_data.s` contains zero instructions (`.data` asset includes only), whereas the five former mixed CRT/constructor exit carriers now compile from C under `src/crt/` (`src/crt/exit.c`, `src/crt/ctors.c`, and runtime state units). Conversely, `src/GTMAIN/math/gtmain_matrix_shift_left.s` is a single 4-byte instruction (`sub $6, $0, $6`) with no return, placed in `GTMAIN.LNK` immediately before `src/GTMAIN/math/matrix_vector.c` so execution falls directly into `matrix_shift_right`, a cross-unit boundary ANSI C cannot express.

## Checking register contracts

The assembly contract audit derives 170 routine instances across all 15 programs from
18 source files. All 170 have headers, with no contradictions. This is not a contract check
of every `.s` file: the BIOS tail jump in `src/crt/_exit.s`, the 60 library units and the
11 data wrappers are outside that result.

The checker reports 150 O32 deviations, all in `src/start.s`. In each program `_start` changes
`$sp`, and `_crt_return` restores `$sp` and `$s0`–`$s7` from the saved caller context rather
than preserving the values at entry to `_crt_return`. The two entries implement one save/restore
pair, not two independent C calls.

## Summary of `.s` files in the tree

Counting each source unit once (regional releases appear in the Program(s) column rather than multiplying the count; units and exported routine entries are listed separately where one file exports two routines):

| Category | Units | Assembler | Contains `.text`? | Role |
| --- | ---: | --- | --- | --- |
| `GTMAIN` GTE lens-flare renderers | 2 | GNU `as` 2.8.1 | Yes | Whole-routine GTE projection + additive flare packet builders |
| CPU-side MIPS SPU voice-driver units | 8 | GNU `as` 2.8.1 | Yes | Shared main-CPU MIPS routines in `src/sound/` managing the 24-slot voice pool (`GTEND` links 2, `GTOS` 6, `GTMENU` 6, `GTMAIN` 8; `voice_stop_all` is compiled C in `src/sound/voice_stop_all.c`) |
| Mini-CRT word-aligned string routines | 4 | GNU `as` 2.8.1 | Yes | Word-loading `strcmp`, `strcpy`, `strlen`, `strrchr` shared by all five programs |
| `matrix_shift_left` fallthrough entries | 3 | GNU `as` 2.8.1 | Yes | Single-instruction `sub $6, $0, $6` falling into `matrix_shift_right` |
| Program entry and BIOS exit contracts | 2 | GNU `as` 2.8.1 | Yes | `src/start.s` (`_start`, `_crt_return`) and `src/crt/_exit.s` (BIOS `A0:06`) |
| **Total non-library `.s` code units** | **19** | | | |
| Sony Runtime Library `.s` units (`src/lib/`) | 60 | `ASMPSX` / Unix `as` | Yes (59) / Data (1) | SDK assembly units (`api` 35, `card` 11, `c2` 10, `gte` 2, `press` 1, `spu` 1); not game assembly |
| Extracted binary asset and font `.s` wrappers | 11 | `ASMPSX` 2.42 | No (`.data` only) | Pure data wrappers including extracted `content/*.inc` blobs and kerning pointer tables |

All twenty-three structured data tables (trigonometry and inverse-trig tables, screen descriptors, sound pitch/pan tables, procedural wheel meshes, Huffman tables, and Japanese string banks) are compiled ANSI C89 `.c` units rather than `.s` files.

## `GTMAIN` GTE hexagonal lens-flare renderers

These two whole MIPS rendering routines save and restore GTE control state, drive COP2 directly with `c2` coprocessor instructions, and splice a 13-packet (392-byte) additive flare chain into the ordering table (`DR_TPAGE` `0xE1000220` with `DFE=1, ABR=1` additive blending, six `POLY_G4` quads with opcode `0x3B`, and six `POLY_G3` triangles with opcode `0x33`). They are not C functions wrapping a single projection macro.

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMAIN/render/draw_course_light_flares.s` (`draw_course_light_flares`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1); no C body | Handwritten MIPS/GTE routine | Saves GTE `H` (`$26`), `OFX`/`OFY` (`$24`–`$25`), `TR` (`$5`–`$7`), and `R11`–`R33` (`$0`–`$4`) into scratch context `+208..+248`; issues named `.equ` GTE commands `GTE_RTPS` (`0x180001`), `GTE_MVMVA_LCM_V1_SF1` (`0x4ce012`), `GTE_DPCS` (`0x780010`), `GTE_GPF12` (`0x198003d`), and four `GTE_RTPT` (`0x280030`) calls over 12 hexagonal vertices scaled by `3547/4096` (`≈ √3/2`) with `OFX`/`OFY` temporarily pointed at each lamp's screen center; writes 392 B of linked GPU packets directly and restores GTE state on exit. |
| `src/GTMAIN/render/draw_object_light_flares.s` (`draw_object_light_flares`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1); no C body | Handwritten MIPS/GTE routine | Identical GTE state save/setup/restore and 392 B (`DR_TPAGE` + 6 `POLY_G4` + 6 `POLY_G3`) packet builder as `draw_course_light_flares`, specialized for trackside object contexts (`ctx+864` per-object scale shift, `ctx+924` OT base, `ctx+928` primitive pointer). |

## CPU-side MIPS SPU voice-driver units

These 8 shared assembly units under `src/sound/` execute on the main MIPS R3000A CPU to allocate, start, update, release, and key off slots in the driver's 24-slot × 40-byte voice pool in main RAM. They do not run on the PlayStation SPU, are not one routine per hardware voice, and are distinct from the 23 shared C units in `src/sound/` (20 strict ANSI C89 code modules reconstructed with SGI IDO C 7.1, including `src/sound/voice_stop_all.c`, plus 3 lookup-table C units) that drive sequencing, sample relocation, and the VSync hardware register flush ([systems/sound-driver.md](systems/sound-driver.md)).

All eight `.s` units are frameless leaf routines whose register idiom (indexing `slot * 40` via `$1`, using `$24`/`$25` directly, and coordinating with the VSync tick routine through the lock byte at `+4`) is evidence of hand-written assembly rather than recovered original source files or author spellings. Each executable links only the subset of voice-driver routines it calls (`GTEND`: 2; `GTOS`: 6; `GTMENU`: 6; `GTMAIN`: 8).

| Path and symbol | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/sound/voice_alloc.s` (`voice_alloc`) | `GTEND`, `GTOS`, `GTMENU`, `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless two-pass round-robin allocator over the 24-slot voice pool using `$1` for `slot * 40`, `nor $r, $0, $0` for `-1`, direct `$13`–`$15`/`$24`–`$25` temporaries, and the lock-byte protocol (`+4 = 1`); carries the shared `.Lsteal_cmp` / `.Lsteal_replace` tie-breaker fallthrough. |
| `src/sound/voice_start.s` (`voice_start`) | `GTEND`, `GTOS`, `GTMENU`, `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless staging routine raising write lock (`+4 = 2`), copying pitch/volume/SSA/ADSR/handle/timer/reverb fields into the 40-byte slot, setting `dirty = 7` and `trig = 1`, and releasing `+4 = 0` in the `jr $31` delay slot. |
| `src/sound/voice_key_off.s` (`voice_key_off`) | `GTOS`, `GTMENU`, `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked key-off: returns on `*handle < 0`, locks `+4 = 1`, verifies `slot+20 == handle`, sets `stop = 1` (`+7`) under `+4 = 2`, and restores saved `+4` in the `jr $31` delay slot. |
| `src/sound/voice_release.s` (`voice_release`) | `GTOS`, `GTMENU`, `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked detach: verifies `slot+20 == handle`, zeroes `slot+20`, sets `active = 1`, writes `-1` to `*handle`, and restores `+4` in the return delay slot. |
| `src/sound/voice_set_pitch.s` (`voice_set_pitch`) | `GTOS`, `GTMENU`, `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked pitch setter: computes `slot * 40` via `$1`, verifies `slot+20 == handle` under `+4 = 1`, raises `+4 = 2`, stores halfword pitch (`+12`), sets `dirty |= 1` (`+5`), and restores saved `+4` in the `jr $31` delay slot. |
| `src/sound/voice_set_volume.s` (`voice_set_volume`) | `GTOS`, `GTMENU`, `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked stereo volume setter loading `vol_l`/`vol_r`, storing `+8`/`+10` under `+4 = 2`, setting `dirty |= 2`, and restoring `+4` in the return delay slot. |
| `src/sound/voice_set_priority.s` (`voice_set_priority`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked priority setter (`+3`) following the identical lock/verify/restore pattern on the voice pool. |
| `src/sound/voice_set_reverb.s` (`voice_set_reverb`) | `GTMAIN` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1) | Handwritten CPU-side MIPS driver routine | Frameless owner-checked reverb-enable setter (`+36`) setting the driver's reverb-dirty flag under lock `+4 = 2`. |

## Mini-CRT word-aligned string routines

A standard C library signature does not imply a C implementation. These four routines are shared by all five programs in every release and use hand-scheduled, alignment-aware MIPS word-loading loops. By contrast, `src/GTMAIN/crt/crt_memset.c` (`crt_memset`) is compiled ANSI C89 using `PSX_SWR` / `PSX_SWL` from `include/hw/psx_intrinsics.h`.

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMAIN/crt/crt_strcmp.s` (`strcmp`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Masks pre-start bytes with `sllv`/`nor`/`or`, branches on `(s1 - s2) & 3` to select aligned `lw` vs unaligned `lwl`/`lwr` for `s2`, compares all 4 byte lanes per word via `0xff`/`0xff00`/`0x00ff0000`/`0xff000000` masks, and derives `±1` via `sllv`/`sra 31`/`ori 1`. |
| `src/GTMAIN/crt/crt_strcpy.s` (`crt_strcpy`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Aligns `src` down to 4 bytes, dispatches on `src & 3` into an unrolled 4-lane byte-extract (`srl`/`andi`/`sb`) loop with branch-delay destination increments, reloading full words via `lw` and returning `dst` in the `jr $31` delay slot. |
| `src/GTMAIN/crt/crt_strlen.s` (`crt_strlen`, `strlen`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Aligns `s` down with `and $7, $4, -4`, masks pre-start lanes non-zero via `sllv`/`nor`/`or`, tests four byte lanes per word with lane masks in `$9`/`$8`, and returns directly from each lane with `addiu $2, $6, 0..3` in the `jr $31` delay slot. |
| `src/GTMAIN/crt/crt_strrchr.s` (`crt_strrchr`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | Whole MIPS assembly unit (GNU `as` 2.8.1, `.set nomacro`) | Handwritten mini-CRT MIPS routine | Aligns `s` down to 4 bytes, replicates target byte `c` into all four byte lanes (`$5`, `$11`, `$10`, `$9`), jumps by `s & 3` into a 4-lane word scan recording the latest match pointer in `$7`, and returns `$7` in the `jr $31` delay slot. |

## `matrix_shift_left` negative-shift fallthrough entries

Each of these three units consists of a single 4-byte MIPS instruction (`sub $6, $0, $6`) with no branch, jump, or `jr $31`. In the linker command files (`config/gt/GTMAIN*.LNK`, `GTMENU*.LNK`, `GTOS*.LNK`), each object is placed immediately before the corresponding `*_matrix_shift_right` unit, so calling `matrix_shift_left(dst, src, shift)` negates `$a2` (`$6`) and falls straight through into the first instruction of `matrix_shift_right(dst, src, -shift)`.

```mips
matrix_shift_left:
	sub	$6, $0, $6
```

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/GTMAIN/math/gtmain_matrix_shift_left.s` (`gtmain_matrix_shift_left`) | `GTMAIN` (JP, US, EU) | 1-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten assembly entry falling through into C `matrix_shift_right` | Single `sub $6, $0, $6` with no call or return, placed immediately before `src/GTMAIN/math/matrix_vector.c` in `GTMAIN.LNK` and `GTMAIN_US.LNK`; C cannot emit a frameless 4-byte fallthrough entry across translation units. |
| `src/GTMENU/math/matrix_shift_left.s` (`matrix_shift_left`) | `GTMENU` (JP, US, EU) | 1-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten assembly entry falling through into C `matrix_shift_right` | Single `sub $6, $0, $6` with no call or return, placed immediately before `src/common/math/matrix_shift_right.c` in `GTMENU.LNK` and `GTMENU_US.LNK`. |
| `src/GTOS/math/matrix_shift_left.s` (`matrix_shift_left`) | `GTOS` (JP, US, EU) | 1-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten assembly entry falling through into C `matrix_shift_right` | Single `sub $6, $0, $6` with no call or return, placed immediately before `src/common/math/matrix_shift_right.c` in `GTOS.LNK` and `GTOS_US.LNK`. |

## Program entry and BIOS exit contracts

Every executable starts at `0x80010000` in `src/start.s`, which handles the low-level register and stack contract before jumping to the pure ANSI C89 initializer `_crt_start` in `src/crt_start.c` (which records section bounds, clears `.bss`, runs `crt_runtime_init()`, invokes `main(argc, argv)`, and calls `crt_exit`). Separating `src/start.s` from `src/crt_start.c` keeps the assembly entry contract distinct from the compiled C startup.

| Path and symbol(s) | Program(s) | Representation / Basis | Historical attribution | Evidence |
| --- | --- | --- | --- | --- |
| `src/start.s` (`_start`, `_crt_return`; `.data`: `g_boot_saved_sp`, `g_boot_saved_ra`, `g_boot_saved_regs[8]`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | MIPS assembly entry/return unit (GNU `as` 2.8.1, `0x80010000`–`0x8001008C`, plus 40 B saved-register state) | Handwritten CRT startup assembly (`crt0`) | Saves caller `$s0`–`$s7`, `$sp`, and `$ra` into fixed `.data` globals, optionally switches `$sp` to `g_crt_stack_top`, and jumps directly to `_crt_start` (`src/crt_start.c`); `_crt_return` restores caller registers and returns `$a0` in `$v0`. No C compiler can save/switch caller `$sp` and `$s0`–`$s7` across program entry. |
| `src/crt/_exit.s` (`_crt_exit`; `.comm __DTOR_LIST__, 4`) | `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND` (JP, US, EU) | 4-instruction MIPS assembly unit (GNU `as` 2.8.1) | Handwritten PlayStation BIOS call stub | Loads function selector `6` into `$9` (`$t1`), loads BIOS `A0` vector `0xA0` into `$2`, and jumps to `$2` (`jr $2; nop`), the standard PlayStation BIOS `A(0x06)` kernel call convention. |

## Mini-CRT and global constructor/destructor units (compiled C)

`crt_exit`, `__do_global_dtors`, `__do_global_ctors`, `__main`, and their per-program runtime state now compile from ANSI C under `src/crt/` (`src/crt/exit.c`, `src/crt/ctors.c`, `src/crt/ctor_pad.c`, `src/crt/guard.c`, `src/crt/guard_padding.c`, `src/crt/state.c`, `src/crt/state_boot.c`, `src/crt/atexit_state.c`, `src/crt/format_state.c`, `src/crt/sprintf_cursor.c`, `src/crt/text_tail.c`), alongside `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`) and `src/crt/heap.c` (13 `.c` units total). Only the BIOS `A(0x06)` kernel call stub `src/crt/_exit.s` remains in assembly under `src/crt/`.

## Sony PlayStation Programmer Tool Runtime Library assembly units

Separately from the 19 non-library code units above, `src/lib/` contains 60 Sony PlayStation Programmer Tool Runtime Library `.s` units alongside 46 SDK `.c` units. These are SDK assembly units matching Sony's shipped Runtime Library archives, not game assembly. Complete per-build archive SHA-256 digests and release mappings live in [build-identities.md](build-identities.md#runtime-library-archives-linked-module-baselines) and `config/gt/libraries.tsv`.

| Directory | `.s` units | Member list | Releases | Contents & Evidence |
| --- | ---: | --- | --- | --- |
| `src/lib/api/` | 35 | [src/lib/api/LIBAPI.LST](../src/lib/api/LIBAPI.LST) | 4.1 (JP), 4.2 (US, EU) | PlayStation BIOS `A0`/`B0`/`C0` kernel call stubs (`a07.s`–`a91.s`, `c68.s`, `c73.s`, `c114.s`, `l02.s`, `l03.s`, `l10.s`), `chclrpad.s`, and `patch.s` (`_patch_pad`). Byte-verified against `LIBAPI.LIB`. |
| `src/lib/card/` | 11 | [src/lib/card/LIBCARD.LST](../src/lib/card/LIBCARD.LST) | `3.7-unix` (JP), 4.2 (US, EU) | BIOS Memory Card call stubs (`a74.s`–`a80.s`, `c112.s`, `c171.s`, `c172.s`), `end.s`, and `patch.s`. Byte-verified against `LIBCARD.A` / `LIBCARD.LIB`. |
| `src/lib/c2/` | 10 | [src/lib/c2/LIBC.LST](../src/lib/c2/LIBC.LST) | 3.7 (JP), 4.2 (US, EU) | BIOS C-library kernel call stubs (`a63.s`, `c19.s`, `c23.s`, `c24.s`, `c36.s`, `c38.s`–`c40.s`, `c42.s`, `c63.s`). Byte-verified against `LIBC.LIB`. |
| `src/lib/gte/` | 2 | [src/lib/gte/LIBGTE.LST](../src/lib/gte/LIBGTE.LST) | 3.7 (JP), 4.2 (US, EU) | `msc00.s` (`InitGeom` / GTE register setup) and `patchgte.s` (`_patch_gte` exception handler patch). Byte-verified against `LIBGTE.LIB`. |
| `src/lib/press/` | 1 | [src/lib/press/LIBPRESS.LST](../src/lib/press/LIBPRESS.LST) | `3.7-unix` (JP), 4.2 (US, EU) | `vlc_c.s` (`DecDCTvlc` / `DecDCTvlc2` MDEC Huffman bitstream decoder). Byte-verified against `LIBPRESS.A` / `LIBPRESS.LIB`. |
| `src/lib/spu/` | 1 | [src/lib/spu/LIBSPU.LST](../src/lib/spu/LIBSPU.LST) | 4.2 (JP, US, EU) | `s_rmp0.s` (`_spu_rev_startaddr` reverb work-area base-address table; `.data` only). Byte-verified against `LIBSPU.LIB`. |

## Extracted binary asset and font `.s` wrappers

An assembly file that emits only data directives, extracted binary includes, or pointer tables is not a handwritten code routine. The eleven `.s` files below contain zero `.text` instructions and are assembled by `ASMPSX` 2.42 solely to include extracted binary assets (`config/gt/assets.tsv`, generated under `content/*.inc` from the reader's own retail executables) and adjacent font kerning pointer tables:

| Path | Program(s) | Role |
| --- | --- | --- |
| `src/BOOT/splash/splash_data.s` | `BOOT` (JP, US, EU) | Wraps the 5 extracted `@(#)GT-ZIP` boot splash blobs (`content/boot_splash_*.inc`). |
| `src/GTEND/ending/gtend_data_3.s` | `GTEND` (US, EU) | Wraps 5 extracted US/EU credits graphics and font glyph blobs (`content/gtend_*.inc`), font kerning tables, and adjacent CD/display scalars. |
| `src/GTEND/ending/gtend_data_3_jp.s` | `GTEND` (JP) | Wraps 6 extracted Japanese credits graphics and font glyph blobs (`content/gtend_*_jp.inc`), font kerning tables, and adjacent CD/display scalars. |
| `src/GTMAIN/font/gtmain_fonts.s` | `GTMAIN` (JP, US, EU) | Includes regional `content/gtend_font*.inc` and `gtend_credits_gfx*.inc` blobs with font metric/kerning pointer tables. |
| `src/GTMENU/font/gtmenu_fonts.s` | `GTMENU` (JP, US, EU) | Wraps 12 extracted regional menu font glyph/atlas blobs (`content/gtmenu_*.inc`) and font kerning pointer tables. |
| `src/GTMENU/graphics/gtmenu_graphic_west.s` | `GTMENU` (US, EU) | 6-line wrapper for the extracted 1,232-byte US/EU `@(#)GT-ZIP` graphic blob (`content/gtmenu_graphic_west.inc`). |
| `src/GTOS/font/gtos_fonts_jp.s` | `GTOS` (JP) | Includes the 4 Japanese `content/gtend_font*_jp.inc` blobs and kerning pointer tables. |
| `src/GTOS/font/gtos_fonts_us.s` | `GTOS` (US, EU) | Includes the 4 Western `content/gtend_font*.inc` blobs and kerning pointer tables. |
| `src/GTOS/font/gtos_post_font3_jp.s` | `GTOS` (JP) | Includes `content/gtend_credits_gfx_jp.inc` and `content/gtend_credits_gfx_jp_tail.inc` plus 4 adjacent CD-XA scalars. |
| `src/GTOS/font/gtos_post_font3_us.s` | `GTOS` (US, EU) | Includes `content/gtend_credits_gfx.inc` plus `k_kanji_nibble_aa_lut` and 7 adjacent CD-XA/ISO scalars. |
| `src/GTOS/screens/gtos_title_jp.s` | `GTOS` (JP) | Wraps the 16 extracted Japanese MDEC title background and button `.BS` frame blobs (`content/gtos_title_*_jp.inc`). |

## C with hardware operations

Compiled C units access PlayStation coprocessor, memory-mapped I/O, and MIPS R3000A instructions that ANSI C89 cannot express directly through a three-header hardware split (`include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, and pure-MMIO `include/hw/psx_hw.h`), alongside the rendering-packet headers `include/graphics/gt_render.h` and `include/render/gt_mesh_render.h` (descriptive names chosen here, not claims to Polys Entertainment's original headers):

- `include/hw/gte_inline.h` (also included by `include/graphics/gt_render.h`): provides COP2/GTE command macros (`GTE_RTPS`, `GTE_RTPT`, `GTE_NCLIP`, `GTE_DPCS`, `GTE_DPCT`, `GTE_OP0`, `GTE_SQR0`, `GTE_GPF0_RAW`, `GTE_GPF12`, `GTE_GPL0_RAW`, `GTE_RTV0`, `GTE_LCV0`, `GTE_LCV1`, `GTE_LLIR`, `GTE_LLV0`, `GTE_LLV1`, `GTE_LLV0BK`–`GTE_LLV2BK`, `GTE_MVMVA`, and unshifted `sf=0` MVMVA variants) in padded `GTE_*` forms (prefixing two leading `nop`s inside one `asm` statement) and bare `GTE_*_B` forms (when surrounding instructions supply COP2 hazard spacing), plus register transfer and upload helpers (`GTE_CTC2`, `GTE_CTC2_MEM`, `GTE_CTC2_NR`, `GTE_CTC2_ZERO`, `GTE_CFC2`, `GTE_GET_CTRL`, `GTE_GET_FLAG`, `GTE_GET_SXY0`, `GTE_MTC2`, `GTE_MTC2_NR`, `GTE_MTC2_NR_MEM`, `GTE_MTC2_PLAIN`, `GTE_MFC2`, `GTE_MFC2_NR`, `GTE_LWC2_OFF_NR`, `GTE_LWC2_RAW`, `GTE_SWC2_NR`, `GTE_SWC2_RAW`, `GTE_SET_IR0`, `GTE_SET_LZCS`, `GTE_GET_LZCR`, `GTE_LOAD_MAT5`, `GTE_LOAD_VEC3`, `GTE_SET_IDENTITY_ROT`).
- `include/hw/psx_intrinsics.h`: holds MIPS R3000A, BIOS, unaligned word, and ordering-table inline-assembly wrappers:
  - `PSX_GET_RETURN_ADDRESS(dst)`: reads live `$31` (`$ra`) for diagnostic `printf`s (such as custom `__divdi3` divide-by-zero reporting and missing-file logs).
  - `PSX_SET_BIOS_CALL(id)` / `PSX_SET_BIOS_CALL_A0_43()`: loads the BIOS table function selector into `$9` (`$t1`) ahead of a function-pointer jump to `0xA0` (used by the stack-copied `Exec` trampolines).
  - `MIPS_DIV_START(a, b)`, `MIPS_MULT(a, b)`, `MIPS_MFLO(q)`, `MIPS_MFHI(h)`: asynchronous signed 32-bit HI/LO division and multiplication overlapped with CPU or GTE work (`div $0, a, b` suppresses GNU `as`'s divide-by-zero trap expansion).
  - `PSX_LOAD_UNALIGNED32*`, `PSX_STORE_UNALIGNED32`, `PSX_LWR`, `PSX_LWL`, `PSX_SWR`, `PSX_SWL`: little-endian unaligned 32-bit word load/store primitives used by `src/common/cd/gtzip_decompress.c`, `src/GTMAIN/crt/crt_memset.c`, and ISO 9660 directory readers.
  - `PSX_OT_LINK_RAW`, `PSX_OT_LOAD_MEM`, `PSX_OT_LOAD_MEM_RAW`, `PSX_OT_LOAD_TAG_NV`, `PSX_OT_STORE_MEM_NV`, `PSX_OT_STORE_TAG_NV`: 24-bit GPU ordering-table tag splices (`lwl`/`swl` at byte `+2` preserving each tag's upper length byte).
- `include/hw/psx_hw.h`: pure memory-mapped hardware register addresses, bitmasks, and structs (0 inline-assembly statements): scratchpad `0x1F800000`, interrupt controller `0x1F801070`, SIO0/SIO1 `0x1F801040`/`0x1F801050`, DMA channels `0x1F801080`–`0x1F8010F4`, root counters `0x1F801100`–`0x1F801128`, CD-ROM `0x1F801800`, GPU `0x1F801810`, MDEC `0x1F801820`, and SPU `0x1F801C00`–`0x1F801DFF`.
- `include/graphics/gt_render.h` and `include/render/gt_mesh_render.h`: provide the three-statement `ADD_PRIM(ot, p)` ordering-table splice (50 call sites across the renderers, keeping separate statements so GCC interleaves packet setup with the load), `GTE_LWC2`/`GTE_SWC2`/`GTE_SWC2_V`/`GTE_LOAD_V*`/`GTE_LWC2_V3_SAVE0`, and split `LWL_OFF`/`LWR_OFF`/`LWR_NEW`/`SWL_OFF` helpers.

Outside the 136 inline-assembly statements inside those four shared hardware headers (`include/hw/gte_inline.h` 85, `include/hw/psx_intrinsics.h` 33, `include/graphics/gt_render.h` 17, `include/render/gt_mesh_render.h` 1), the remaining header and `.inc` hardware/CPU inline-assembly statements are:

- Non-library `.c` units also contain multi-instruction GTE/COP2 sequences, ordering-table and unaligned word accesses, HI/LO multiplication (`umul_ppmm` in `src/crt/libgcc2.c`), and trapping CPU arithmetic. The [compiler constraint inventory](kept-constructs.md#register-and-scheduling-constraints) separates these operations from empty statements and fixed-register declarations across `.c` and `.inc` sources.
- **1 statement in `src/GTMAIN/course_block_types.h`** (GTE/COP2 helper macro), **12 in `include/render/shadow_render_ctx.h`** (`static inline clip_backface_test`), and **5 in `include/math/set_mv_matrix_neg_y.h`** (`static inline gt_set_mv_matrix_neg_y_inline`).
- **15 statements across 4 shared `include/` `.inc` fragments:** `include/font/font_emit_tpage.inc` (1 ordering-table link), `include/hw/gte_load_clip_planes.inc` (10), `include/math/matrix_mul_svec.inc` (2), and `include/physics/wheel_apply_matrix.inc` (2) (`include/math/matrix_mul.inc` and `include/math/matrix_scale.inc` now issue GTE operations solely through `include/hw/gte_inline.h` macros).
- **0 statements** in `include/hw/psx_hw.h` and `src/lib/`.

For how these COP2/GTE headers power frustum culling, reflection mapping, 2D wall raycasting, and 3-instruction `lwl`/`swl` ordering-table splices, see [systems/gte-and-gpu-pipeline.md](systems/gte-and-gpu-pipeline.md) and [findings/compiler-forensics-and-shiftability.md](findings/compiler-forensics-and-shiftability.md).
