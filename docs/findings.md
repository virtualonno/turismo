# Findings

Every finding here is a measured fact about Gran Turismo's fifteen authenticated retail executables (`SCPS-10045`, `SCUS-94194`, `SCES-00984`, five programs each) or its three retail discs, anchored directly to binary bytes, ECOFF headers, and matched source in this repository. Where pre-release demo discs are cited for comparative context, they are labeled explicitly as comparison specimens rather than matched targets.

## Sony's `3.7-unix` Runtime Library Provenance (NEWS-OS ECOFF)

Four of the libraries linked by the five Japanese executables — `LIBCARD.A`, `LIBCD.A`, `LIBETC.A`, and `LIBPRESS.A` — come from Sony's Unix (NEWS-OS) ECOFF build of Runtime Library 3.7 rather than the PC/PsyQ 3.7 or 4.1 `.LIB` archives.

Direct inspection of the four `3.7-unix` archives (`LIBCARD.A`, `LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`) establishes their build format and toolchain provenance:
- **Archive & object format:** Standard Unix `ar` archives with a big-endian symbol directory (`__________EBEL_`), containing `ecoff-biglittlemips` objects (big-endian ECOFF file headers with `f_magic = 0x0162` (`MIPSELMAGIC`) wrapping little-endian MIPS I machine code).
- **Version stamp `vstamp = 0x020b` (2.11):** Every member across all four archives (`18` members in `LIBCARD.A`, `26` in `LIBCD.A`, `8` in `LIBETC.A`, `7` in `LIBPRESS.A`) carries optional-header / symbol-header `vstamp = 0x020b`, matching Sony NEWS-OS MIPS compiler/assembler tools v2.11 (staged under NEWS-OS 4.2.1R).
- **Compiler split between libraries:** `LIBETC`, `LIBCD`, and `LIBPRESS` match GNU C 2.6.0 (`-O2 -G0 -mmips-as -fsigned-char -mhard-float`) assembled by Sony NEWS-OS MIPS `as` v2.11 (which performs basic-block `lui` scheduling distinct from both `ASPSX` and GNU `as`). By contrast, `LIBCARD` (`INIT` carries the unreferenced static `__ps_libinfo__`) exhibits Sony NEWS-OS MIPS native `cc` v2.11 stack-frame conventions rather than GCC's.
- **Library `$Id:` version stamps in Japan vs the West:**
  - `LIBCD:BIOS`: All five Japanese unpacked executables embed **`$Id: bios.c,v 1.81 1996/12/16 06:24:14 makoto Exp $`** with library ID words **`0x0c047350, 0x003799da`**, whereas all ten North American and European executables embed 4.2's `$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp $` (`0x21047350, 0x004237ad`). This is `LIBCD`'s BIOS interface source revision, not a console BIOS or Japanese disc revision.
  - `LIBETC:INTR`: Japan embeds `$Id: intr.c,v 1.74 1996/12/04 07:30:16 makoto Exp $` (without the 1997 copyright banner), whereas North America and Europe embed `$Id: intr.c,v 1.76 1997/02/12 12:45:05 makoto Exp $` with `"Library Programs (c) 1993-1997 Sony Computer Entertainment Inc., All Rights Reserved."`.

Proof: Sony `3.7-unix` archives `LIBCARD.A` (`346ab99e...`), `LIBCD.A` (`bf610269...`), `LIBETC.A` (`dd7cee27...`), `LIBPRESS.A` (`cf06c00d...`), `src/lib/cd/bios.c`, `src/lib/etc/intr.c`, `src/lib/card/init.c`, `src/lib/etc/intr_vb.c`.

## In-House SGI IDO C 7.1 Sound Driver in the Own-Code Region

Every executable except `BOOT` (`GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across all three regions — 12 executables in total) links an in-house 24-voice SPU sound driver inside its own-code region: immediately before Sony's Runtime Library in `GTOS`, `GTMAIN`, and `GTEND`, and ahead of `GTMENU`'s remaining game units (`GTMENU` audio ends at `0x8002F968` JP / `0x800304CC` US / `0x800304E4` EU while Sony's library begins at `0x80040C9C` / `0x80041A3C` / `0x80041A50`). `GTEND` links the 24-voice SPU core and `"INST"` bank loader without the `"SEQG"` sequencer.

- Unlike the rest of the game (reproduced by GNU C 2.7.2), the sound driver's machine code uses `or`-based register moves, strict C89 register allocation, and SGI MIPS C instruction scheduling.
- Compiled from strict ANSI C89 source with **SGI IDO C 7.1** at `-non_shared -G 0 -O2 -mips1 -EL`, its C routines reproduce byte for byte (`src/sound/sound_init.c` through `src/sound/voice_start.s` are 100% exact and relinked across JP, US, and EU `GTEND`).
- In `GTMAIN`, the sound module links `17` IDO 7.1 C objects across Japan, North America, and Europe (alongside the `3` lookup-table objects `voice_pitch_table`, `seq_velocity_table`, and `voice_pan_table`, plus `8` `.s` voice-driver units), each IDO object with `.text` sized to a multiple of 16 bytes, yet starting at addresses `8 mod 16` (Japan and North America) and `12 mod 16` (Europe) — showing that the linker placed even ELF32 IDO objects on 4-byte boundaries (Europe's `12 mod 16` rules out both 16-byte and 8-byte alignment caps).

Proof: `src/sound/sound_init.c`, `src/sound/sound_update.c`, `config/gt/GTEND.LNK`, `config/gt/GTEND_US.LNK`, and the twelve configured spans in [building.md](building.md#sgi-ido-c-71-sound-driver).

## GNU `ld` 2.9.1 MIPS ECOFF 4-Byte Section Alignment vs Stock 16-Byte Padding

Stock GNU binutils (every release from 2.7 through 2.9.1) sets ECOFF input section alignment to 16 bytes unconditionally in BFD's `_bfd_ecoff_new_section_hook`. Linking Gran Turismo's objects with stock GNU `ld` 2.8.1 or 2.9.1 misaligns every Sony library module from the very first one (`0 of 48` modules at their original addresses in Japanese `BOOT`, shifted by `+4` bytes at the first boundary).

Changing that single alignment rule to **4 bytes** for input sections while preserving **16-byte alignment for `COMMON` blocks** (`ecoff-align4`) reproduces:
- Every library module address, `.rdata`/`.data`/`.bss` anchor, symbol definition, and linker boundary (`etext`, `_fdata`, `edata`, `_fbss`, `_gp`, `end`) across all 15 executables.
- Exact `end` addresses (for example, `0x8007B0B0` in Japanese `BOOT`, whereas forcing `COMMON` blocks to 4-byte alignment via an MRI `ALIGNMOD 4` script shifts `_que` to `0x8007AF24` and `end` to `0x8007B0A4`).
- Direct linking of raw ELF32 SGI IDO 7.1 sound objects without `objcopy -O ecoff-littlemips` (which corrupts MIPS relocations in IDO 7.1 objects).
- Both 2.8.1 and 2.9.1 produce identical loaded images across all 15 executables when built on a 32-bit host (matching the 32-bit `unsigned long` BFD symbol hash of 1997 i386/MIPS hosts), so matching loaded layouts does not uniquely identify one historical `ld` version.
- Pairing this linker with a matching 4-byte-aligned MIPS ECOFF assembler (`gnu-as-2.8.1-ecoff-align4`, aligning emitted ECOFF section tails to 4 bytes rather than 16 bytes) eliminates every manual `.rdata`/`.data` padding object and `asm(".rdata")` directive across all fifteen executables. Combined with recovering the true merged multi-function translation units — including `src/GTMAIN/championship_standings_draw.c` under GCC 2.7.2's historic `-O2 -fno-strength-reduce -fno-rerun-cse-after-loop` recipe (`o2_hf_nosr_nr` in `config/gt/flags.tsv`), where `championship_theme`'s `.align 3` switch table naturally generates Japan's exact `+4`-byte `.rdata` alignment padding at `0x8008A094` while producing `+0` bytes in North America and Europe — all 15/15 retail executables relink byte for byte with zero stand-ins and zero manual section pads.

Proof: Patched GNU `ld` 2.9.1 `ecoff-align4` (SHA-256 `dde2f1c1c93dae8282eb875c12e8c634e737c0d3f61210656b696969115ab9aa`), `gnu-as-2.8.1-ecoff-align4`, `src/GTMAIN/championship_standings_draw.c`, and 15/15 zero-stand-in byte-exact relinks across all five programs and three regions.

## Custom 4-Entry `LIBGPU:SYS` Queue and Split `GTEND` Library Version

Fourteen of the fifteen retail executables link a custom build of Sony's Runtime Library 4.1 `LIBGPU:SYS` that ships in no known retail SDK archive:
- Its RCS stamp is `$Id: sys.c,v 1.135 1997/09/02 13:37:26 noda Exp $` with library ID `gpu_id = { 0x19077350, 0x114085b3 }`.
- Instead of Sony's standard 64-entry GPU command queue (`_que[64]`, `6,144` bytes in `.bss`/common), Gran Turismo's custom `SYS` is compiled with **`GPU_QUE_SIZE = 4`** (`_que[4]`, `0x180` = `384` bytes), saving `5,760` bytes of RAM per executable (`src/lib/gpu/sys.c`).
- Every one of those fourteen executables pairs this custom 4.1-q4 `SYS` with `LIBGPU` `P00` and `P01` from Runtime Library 4.2 (which 4.1 lacked).
- **One exception:** Japanese `GTEND.EXE` alone links Sony's older **3.7 Unix `LIBGPU`** (`sys.c` v1.129 dated `1996/12/25`, with the full 64-entry `_que` common, reconstructed in `src/lib/gpu/sys_37.c` and `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c`). North American and European `GTEND.EXE` were rebuilt against the same 4.1-q4 `SYS` + 4.2 `P00`/`P01` stack as the other programs.

Proof: `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/gpu/ext_37.c`, `src/lib/gpu/prim_37.c`, `config/gt/GTEND.LNK`, `config/gt/GTEND_US.LNK`.

## Unarchived Pre-4.2 Japanese `LIBPAD` vs `4.2-patches` Western `LIBPAD`

Controller support differs at the library binary level between Japan and the Western releases:
- **Japan (all 5 executables):** Links an unarchived pre-4.2 `LIBPAD` carrying stamp `0x1a0c7350` / `0x1041ac0a` (`9,264` B `.text`, `32` B `.rdata`, `112` B `.data`, `688` B `.bss`, `48` B common). Its 2,316 instructions are byte-for-byte identical (with relocations masked) across all five Japanese executables (`src/lib/libpad/padmain.c`).
- **North America & Europe (all 10 executables):** Upgrade to Sony's `4.2-patches` `LIBPAD.LIB` (SHA-256 `eb41454b3678fdeee1065ff2c892882cdeadd1d04c9d8ad0c7a7c8ba41012fc4`), with all seven modules (`PADPORTD`, `PADENTRY`, `PADMAIN`, `PADSEQD`, `PADCMD`, `WAITRC2`, `PADIF`) linked at the head of the Sony library region.

Proof: `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c`, `src/lib/libpad/waitrc2.c`, Sony Runtime Library `4.2-patches` `LIBPAD.LIB` (`eb41454b...`).

## Self-Extracting `PSLZ` Executable Packer

All fifteen retail executables on the three discs are compressed by the same in-place backward LZ77 wrapper (`PSLZ`). Every executable carries the exact same 90-word decompression stub (after its 2-word `lui $a0` / `ori $a0` descriptor load at `pc0`), preceded by a 7-word (`0x1C`-byte) descriptor starting with ASCII `"PSLZ"` (`50 53 4C 5A`, little-endian word `0x5A4C5350`).

This encoder configuration reproduces all fifteen retail packed streams byte for byte (altering any tested parameter by ±1 breaks at least one of the 15 executables, though matching a corpus does not prove uniqueness over equivalent encoders or recover original encoder source):
- **Direction & strategy:** Greedy backward parse from the last byte of the unpacked text downward to byte 0.
- **Match bounds:** Lengths `3..258` bytes; sliding window up to `32,768` bytes (`0x8000`).
- **Distance encoding:** 1-byte distance (`0..127`) for offsets `1..128`, or 2-byte big-endian distance with top bit `0x80` set for offsets `129..32,768`. A 3-byte match is emitted **only** within the 1-byte distance (`<= 128` bytes); otherwise it falls back to a literal.
- **Hash-chain search:** Searches earlier positions sharing the next two bytes, nearest first, capping the chain at **128** candidates (reduced to **32** once a match of **8** or more bytes is found), and stopping immediately upon finding a match of **128** or more bytes; ties prefer the nearest match.
- **Header & padding:** The packed `t_size` includes 2,048-byte CD sector rounding. Compressed bytes start at `t_addr` (`0x80010000`), with descriptor word 3 pointing at the last actual stream byte before 4-byte word padding, followed by the `0x1C`-byte descriptor and `0x170`-byte stub (`0x18C` bytes total), then zero-padded to the sector boundary (`d_addr` names the end of the rounded loaded body and `d_size` holds the trailing padding byte count).

Proof: Packed vs unpacked SHA-256 tables in [build-identities.md](build-identities.md) and verified `PSLZ` header fields in retail disc files.

## Cross-Executable Persistence via SPU RAM (`0x2000`)

Because Gran Turismo's five executables overwrite main RAM starting at `0x80010000` on every mode transition via BIOS `A(0x43)` (`Exec`), persistent game state cannot safely live in main RAM across transitions. Instead, Polyphony transfers the `0xB3C0`-byte `GtosSpuState` block (`include/gtos_state.h`) into the PlayStation's 512 KiB **SPU audio RAM across `[0x2000, 0xD3BF]` inclusive**:
- Before any `Exec` handoff (`src/BOOT/cd_load_store.c`, `src/GTEND/gtos_state_save.c`), the outgoing program adds elapsed seconds to the word at record offset `+0x40` (payload offset `+0x3C`), stamps its little-endian integer magic mnemonic — `0x47544F53` (`"GTOS"`, little-endian bytes `53 4F 54 47`) in Japan; `0x47546F73` (`"GTos"`, bytes `73 6F 54 47`) in North America and Europe — computes the 32-bit EDC over `[0, offsetof(checksum))` (`src/BOOT/pad_vsync.c`), silences all 24 SPU voice volume registers (`0x1F801C00`), and DMAs all `0xB3C0` bytes (including trailing pad) into SPU RAM with `SpuWrite`.
- On startup (`src/GTEND/credits_init.c`, `src/GTMENU/gtmenu_spu_state_load.c`), the incoming program DMAs `0xB3C0` bytes back out of SPU RAM at `0x2000` via `SpuRead` and checks both magic and EDC over `[0, offsetof(checksum))` (trailing pad is transferred, not required by the verifier to be zero). On mismatch, the loader zeroes the block **and reinstates the regional magic**.

Proof: `include/gtos_state.h`, `src/BOOT/cd_load_store.c`, `src/BOOT/pad_vsync.c`, `src/GTEND/credits_init.c`, `src/GTEND/gtos_state_save.c`, `src/GTMENU/gtmenu_spu_state_load.c`, `src/GTMENU/gtmenu_spu_state_save.c`.

## `MEASURE.QA` Padding File and Localization Restructure on Western Discs

Comparing the ISO 9660 manifests of all three retail discs shows how the Western releases reorganized storage:
- North America and Europe add a `27,648,000`-byte (`26.37 MiB`) file named `MEASURE.QA` placed at the very outer edge of the disc (LBA `281,277` in USA, LBA `279,820` in Europe, identical SHA-256 `f4c77051ab98f1ac6105bc3d3f284bbb9369ddaa6a64e8a333ebc1d1e2b9c76c`, timestamp `1998-04-02T11:51:37+09:00`).
- Moving text and title resources out of `GTOS.EXE` into `GAMEFONT.DAT`, `MESSAGES.DAT`, and `TITLE.DAT` reduced unpacked `GTOS.EXE` by over `100 KiB` in the West while allowing Europe's five languages (En, Fr, De, Es, It) to share the same executable architecture.

Proof: Retail disc ISO 9660 manifests for `SCPS-10045`, `SCUS-94194`, and `SCES-00984`.

---

# Reverse-Engineering Findings in Gameplay, Rendering, Audio, and Retail Builds

## Hidden Developer Debug Flags and Telemetry HUD Left Live in `GTMAIN`

Every retail `GTMAIN.EXE` (Japan, North America, and Europe) links a 12-byte static control array `menu_panel_flags[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 }` (`src/GTMAIN/wheel_icon_tim.c`) that no retail code ever writes to, yet five of its bytes have active readers across the race engine (not all polled every frame: `+8` is sampled once at race initialization, and `+3` is passed as an argument into the race frame loop):

| Offset | Symbol | Default | Effect When Modified in RAM | Call Site |
| ---: | --- | ---: | --- | --- |
| `+0` | `g_gtmain_dbg_disable_sky_flag` | `0` | Non-zero disables sky-dome rendering in `draw_sky_mesh()`. | `src/GTMAIN/sky_draw_mesh.c` |
| `+1` | `g_gtmain_dbg_disable_track_pass` | `0` | Non-zero disables trackside course-object rendering (`draw_course_objects()`). | `src/GTMAIN/race_frame_loop.c` (`draw_race_viewport`) |
| `+3` | `g_gtmain_dbg_race_loop_flag` | `0` | Supplied to `run_frame_loop()` (`+0x24`): non-zero skips `DrawSync(0)` and issues `ResetGraph(1)` after VSync, aborting overrun GPU drawing instead of dropping frames. | `src/GTMAIN/race_frame_loop.c`, `src/GTMAIN/frame_loop.c` |
| `+4` | `g_gtmain_dbg_course_stats_flag` | `0` | Non-zero draws a live course-culling telemetry overlay in the top-left corner (`"V:%2d C:%2d L:%2d B:%2d M:%08X"` — visible blocks, clipped blocks, LOD blocks, total blocks, and visibility bitmask). | `src/GTMAIN/course_blocks_draw.c` |
| `+8` | `g_gtmain_start_countdown_enable` | `1` | Sampled at race initialization; zero skips the pre-race countdown (`start_countdown_seconds = 0`), launching every race immediately. | `src/GTMAIN/race_grid_init.c` |

In addition, all three builds of `GTMAIN.EXE` retain unreferenced `.rdata` overflow-assertion strings in the car and course renderers (`"CAROBJDRAWTMP(%d) >= 1024\n"`, `"CARCLIPSAVETMP(%d) > PFDIVWORK\n"` in `src/GTMAIN/gtmain_car_dbg_rdata.c`, and `"Error: CRSDRAWTMP(%d) >= 1024bytes\n"` in `src/GTMAIN/gtmain_crs_dbg_rdata.c`).

*Comparative demo context (comparison specimens, not matched builds):* Pre-release discs illustrate how developers used adjacent diagnostic flags during development without implying enabled retail cheats — for example, the August 1997 Test Drive demo's array slot `7` gates unrestricted course enumeration, and the November 1997 Taikenban demo exposes a packet-budget telemetry HUD. Likewise, comparative diagnostic strings in demos (such as `"CarPickupRandom"` or an unreferenced `"done(__load())"`) establish developer vocabulary without proving that those strings name exact retail linker symbols or callers.

## Uncalled Routines, Dead Code, and Developer Diagnostic Printfs

Full-tree decompilation exposes several unused routines and authentic developer diagnostics still shipped in retail binaries:

- **Uncalled static routines:** `ending_play_sound_entry()` in `src/GTEND/ending_pad_reset.c` (plays an entry from a 20-byte sound table) and `mc_set_draw_callback_gtos()` in `src/GTOS/mc_setup_current_replay_save.c` (sets `MemoryCardState::draw_func`) have zero callers in any executable.
- **Stranded Western `hex_dump` (`src/GTMAIN/hex_dump.c`, `src/GTMAIN/race_entries.c`):** In Japan, `load_race_params()` logs `"Race Paramater Number = %d %08X\n"` (sic) and dumps 32 bytes with `hex_dump()`. North America and Europe removed that call site, leaving `hex_dump()` and its static helper `hex_dump_line()` linked as dead code in both Western `GTMAIN.EXE` binaries.
- **Dormant 5-language selector in North American `GTOS.EXE` (`src/GTOS/title_screen.c`, `src/GTOS/auto_load_step_west.c`):** North America passes `skip_language = 1` from `gtos_main_loop()` to `language_select()`, bypassing the language picker, yet compiles and links the complete 5-option `language_select_update()` and `language_select_draw_us()` routines alongside Europe's identical screen.
- **Empty US `show_region_screen()` stub (`src/BOOT/region_screen.c`):** North American `BOOT` still calls `show_region_screen()` and keeps `short vram_clear_rect[4] = { 0, 0, 640, 512 };` in `.data`, even though the function body does nothing (reserving only a 16-byte stack frame).
- **Custom `__divdi3` with live return-address trap (`src/GTMENU/divdi3.c`, `src/GTMAIN/race_camera.c`):** Rather than linking stock `libgcc.a`'s `__divdi3`, Polyphony wraps `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`) with a custom `__divdi3` that checks `if (v == 0)`, reads `$31` (`$ra`), calls `printf("Division by Zero, called by %08X\n", ra)`, and returns `0`.
- **Leftover retail TTY `printf`s:** Retail executables still emit debug strings to the PlayStation TTY, including `"drug name %d <%s><%s>\n"` (drag-race 0–400m/0–1000m record entry in `src/GTMAIN/speed_test_result.c`), `"Race Paramater Number = %d %08X\n"` (JP `src/GTMAIN/race_entries.c`), `"kanji cache area : %x (size=%x)\n"` (`src/GTOS/menu_setup_ot_buffers.c`), and startup heap bounds warnings in Western `GTOS` (`src/GTOS/main.c`).

## Verified Bugs Preserved in the Matched Code

Matching the original machine code byte-for-byte surfaced real bugs present in the retail executables:

- **Off-by-one `.bss` clear and Japanese saved `argc`/`argv` wipe (`src/crt_start.c`):** Every executable's C startup routine `_crt_start` clears `.bss` downward with:
  ```c
  g_crt_main_argc = argc;
  g_crt_main_argv = argv;
  p = (long *)end;
  while (p >= (long *)_fbss) {
      *--p = 0;
  }
  ```
  1. Using `>=` instead of `>` executes one extra iteration when `p == _fbss`, zeroing the 4 bytes immediately *before* `_fbss` (the final word of `.data`).
  2. In Japan, `g_crt_main_argc` and `g_crt_main_argv` were uninitialized (`COMMON`/`.bss`), so the clear loop immediately erased those saved global copies right after storing them. `_crt_start` still ends with `crt_exit(main(argc, argv));` using its own parameter values, so `main` does not necessarily receive `(0, 0)`, but later readers of the global copies see zero. North America and Europe explicitly initialize both globals to `0` (moving them into `.data` so they survive the `.bss` clear), while keeping the `>=` off-by-one loop.
- **Unreachable `mode == 37` check in Western PAL display setup (`src/BOOT/disp_mode.c`):** `disp_set_mode(int flags)` masks `int mode = flags & 7;` at entry (restricting `mode` to `0..7`), then under `#if defined(VERSION_US) || defined(VERSION_EU)` tests `if (mode == 7 || mode == 37)` to choose `screen.y = 0x10` vs `0x18`. Because `mode` can never equal `37` (the raw `flags` value `0x20 | 5` passed by EU's `show_region_screen()`), the `mode == 37` arm is dead code and EU mode `37` always falls through to `screen.y = 0x18`.
- **Double-drawn license medal icons in Western `GTMENU` (`src/GTMENU/menu_status_widgets.c`):** When adding best-time text to the License Center summary screen, Western builds call `draw_menu_icon(ot, (short)x, (short)y, idx + 19);` inside `if (show_times) { if (grade != 0) ... }` and then draw the exact same icon a second time immediately below (`if (results[i] != 0)`).
- **Stack-buffer and 2 MiB RAM-end over-read in `archive_read_header` (`src/common/archive_read_header.c`):** When called with `buf == 0 && size == 0` (the self-allocating path used by `menu_img_open` in `src/GTMENU/menu_img_open.c`), `archive_read_header` reads the first 2,048-byte sector into `char sector[2048]` on the stack, computes `size = count * sizeof(ArchiveEntry) + 16`, allocates `size` bytes on the heap, and calls `crt_memcpy(buf, sec, size)` *before* checking `if (size <= 2048)` to load the remaining sectors from disc. When Japanese `GTMENU` opens `MENU_IMG.ARC` (`1,148` entries, `size = 0x35e0 = 13,792` B) near the top of the `0x801FFF00` stack, copying `13,792` B from `sector[2048]` over-reads `11,744` B past the 2,048-byte stack array and `11,264` B (`0x2c00`) past the end of 2 MiB main RAM (`0x80200000`), silently wrapping through the PlayStation's 8 MiB RAM mirror into `0x80000000..0x80002bff` before `cd_read_sync` overwrites bytes `[2048..13792)`.
- **Negative right-shift in `update_car_audio` Doppler calculation (`src/GTMAIN/race_audio_banks.c`):** `vector_scale_to_short` (`src/GTMAIN/vector_subtract.c`) returns a negative shift count when scaling small vectors up (such as `-13` for near-stationary car velocity at race start and `-4` during early acceleration), yet `update_car_audio` omits unary negation in the `< 0` branch (`dist = (dist >> shift1) >> 4;` and `car_speed = (car_speed >> shift2) >> 4;`). On the PlayStation's MIPS R3000A CPU, the variable shift instruction `srav` masks the shift amount modulo `32` (`-13 & 31 = 19`, `-4 & 31 = 28`), shifting small speed values right by `19` or `28` bits and collapsing `car_speed` to `0` instead of scaling it by the intended magnitude.

## Hybrid Compiler & Assembler Mix Across 15 Executables

Reproducing all 15 executables byte-exact shows that Gran Turismo combines **four distinct compiler/assembler tool recipes** across three compiler families (GCC, SGI IDO C, and Sony NEWS-OS MIPS native `cc`):

1. **Game C code — GNU C 2.7.2 (`CC1PSX.EXE`) + GNU `as` 2.8.1:** Compiled with `-G0 -mmips-as -fsigned-char` across a mix of `-O2` and `-O1 -fschedule-insns -fschedule-insns2` (with per-unit `-frerun-cse-after-loop`, `-mhard-float`, and `-fforce-addr` recipes summarised in [building.md](building.md#game-c-compiler-and-per-unit-recipes)). All 15 executables have empty `.sdata` and `.sbss` (`-G0`; no code addresses `$gp`, though the linker still sets header `gp0 = ceil16(_fbss) + 0x8000`).
2. **In-house 24-voice SPU sound driver — SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) + CPU-side MIPS assembly:** **23** deduplicated shared C units in `src/sound/` (`20` SGI IDO C 7.1 code modules plus `3` lookup-table units) compiled as raw ELF32 objects and linked directly by `gnu-ld` on 4-byte section boundaries (even where `.text` starts at `12 mod 16` in EU `GTMAIN`), paired with **8** handwritten CPU-side MIPS assembly voice-driver units ([assembly.md](assembly.md#cpu-side-mips-spu-voice-driver-units)).
3. **Sony `3.7-unix` NEWS-OS archives (Japan only):** `LIBETC.A`, `LIBCD.A`, `LIBPRESS.A`, and JP `GTEND`'s `LIBGPU` (`src/lib/gpu/ext_37.c`, `prim_37.c`, `sys_37.c`) match **GNU C 2.6.0** + **Sony NEWS-OS MIPS `as` v2.11** (`vstamp = 0x020b`, staged under NEWS-OS 4.2.1R), while `LIBCARD.A` (`src/lib/card/card.c`, `init.c`) matches **Sony NEWS-OS MIPS native `cc` v2.11** (`ccom2.11`/`uopt2.11`/`ugen2.11`/`as12.11`).
4. **Sony Runtime Library 4.1 / 4.2 / 4.2-patches:** Match **Cygnus/Sony GCC 2.7.2** (`-O2 -G0 -fsigned-char -mmips-as`, with divide-by-zero traps enabled) and Unix MIPS `as`.

## Startup, Custom Mini-CRT, and Cross-Executable Infrastructure

Because each of the five executables loads standalone at `0x80010000` with only PlayStation BIOS kernel vectors external to the overwritten program (Sony Runtime Library object code is itself linked directly into each overwritten executable), Polyphony links a compact custom C runtime and shared subsystems into every program:

- **`src/start.s` (`0x80010000`–`0x8001008C`) and `src/crt_start.c` (starts at `0x8001008C`; exclusive end `0x80010158` in JP `BOOT` / `0x80010154` in EU `BOOT`):** Hand-written entry `_start` in `src/start.s` saves caller `$s0`–`$s7`, `$sp`, and `$ra`, switches `$sp` if `g_crt_stack_top` is non-zero, and jumps to pure ANSI C89 `_crt_start` in `src/crt_start.c` (which records section extents `_ftext..etext`, `_fdata..edata`, `_fbss..end`, clears `.bss`, calls `crt_runtime_init()`, invokes `main(argc, argv)`, and passes its return value to `crt_exit` / `__do_global_dtors` / `_crt_exit`). A companion return trampoline `_crt_return` in `src/start.s` restores `$s0`–`$s7`, `$sp`, and `$ra` to return cleanly to a parent loader.
- **Custom mini-CRT and prebuilt `libgcc.a` carriers (`include/gt_crt.h`, `src/crt/`, shared `src/common/heap_*.c`, and `src/GTMAIN/crt_runtime_init.c`..`crt_getcwd.c`, 39 routines, `6,212` B per region in `GTMAIN`):** Every executable links one of five mixed exit carriers (`src/crt/exit.s`, `src/crt/exit_gtend.s`, `src/crt/exit_gtmenu.s`, `src/crt/exit_gtos.s`, `src/GTMAIN/gtmain_exit.s`) combining mini-CRT `crt_exit` and runtime state with prebuilt GNU `libgcc.a` `__main`, `__do_global_ctors`, and `__do_global_dtors` ([assembly.md](assembly.md#mixed-prebuilt-libgcca-and-mini-crt-exit-units)), plus `src/crt/_exit.s` (BIOS `A(0x06)` `_exit` stub), `src/crt/heap.c` (16 KiB `.comm` buffer) and the five shared `src/common/heap_*.c` allocator units, `crt_sprintf_gtos_alias` forwarding to `crt_vsprintf` (`src/GTMAIN/crt_sprintf.c`, `fmt_emit_hex.c`), path resolution (`path_resolve` in `src/GTMAIN/path_is_separator.c`, `crt_getcwd` in `src/GTMAIN/crt_getcwd.c`), compiled ANSI C89 `crt_memset` (`src/GTMAIN/crt_memset.c`, using `PSX_SWR`/`PSX_SWL` from `include/psx_hw.h`), and **four** handwritten word-aligned MIPS assembly string routines (`src/GTMAIN/crt_strcpy.s`, `src/GTMAIN/crt_strcmp.s`, `src/GTMAIN/crt_strlen.s`, and `src/GTMAIN/crt_strrchr.s`) alongside Sony's `LIBC` kernel stubs (`src/lib/c2/`). `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`) is linked where 64-bit integer division/negation is used (`GTMENU` and `GTMAIN`, not `BOOT`).
- **Duplicated engine infrastructure across executables:** Alongside the mini-CRT and the shared sound driver (`23` C units + `8` CPU-side MIPS `.s` voice-driver units in `src/sound/`), all five programs link matching copies of core subsystems (CD-ROM ISO 9660 directory/TOC loader, `@(#)GT-ZIP` forward LZ77 decoder, `GtosSpuState` SPU-RAM persistence & CRC-16/rolling checksum, ordering-table pools, VSync callback lists, controller polling/neGcon decoding, and stack-copied BIOS `A(0x43)` `Exec` trampolines), while `GTOS` and `GTEND` both link the GTE `LZCS`/`LZCR` MDEC video decoder and CD-XA streaming controller.

Proof: `src/start.s`, `src/crt_start.c`, `src/crt/exit.s`, `src/crt/exit_gtend.s`, `src/GTMAIN/gtmain_exit.s`, `src/crt/_exit.s`, `src/crt/heap.c`, `src/GTMAIN/crt_sprintf.c`, `config/gt/BOOT.LNK`, `config/gt/GTEND.LNK`.

## Verified Physics, AI, and Replay Mechanisms in `GTMAIN`

- **Western Start-Kind 1 (`START_GTOS`) Selects `125%` Base Scale (`src/GTMAIN/car_init.c`, `src/GTMAIN/set_catchup_base_scale.c`, `src/GTMAIN/car_physics_reset.c`, `src/GTMAIN/car_update_time_step.c`):** In North America and Europe (`#if defined(VERSION_US) || defined(VERSION_EU)`), `apply_game_mode_settings` calls `set_catchup_base_scale(125)` whenever `g_gtmain_session_settings[0] == 1` (`START_GTOS`, Arcade Mode), setting `g_gtmain_ai_handicap_global_scale = 5120` (`1.25` in `Q12`) instead of `4096` (`1.00`). `car_reset`, `catchup_params_init`, and `battle_apply_catchup` propagate that base scale into each car's timestep scale (`car->mass` in `ai_update_catchup`, `src/GTMAIN/car_update_time_step.c`), which `car_update_time_step` multiplies into `car->dt`; per-car catch-up can still alter an individual car's local scale relative to that base.
- **Rubber-Banding Scales Individual Cars' Physics Clocks (`src/GTMAIN/car_update_time_step.c`, `src/GTMAIN/battle_apply_catchup.c`, `src/GTMAIN/catchup_params_init.c`, `src/GTMAIN/step_race_physics.c`):** Gran Turismo's catch-up system in Mode 0 and 2P Battle scales each car's own physics timestep `car->dt = (scale * g_gtmain_phys_dt_fixed) / 4096` (and inversely adjusts `inv_dt`). In single-player races, AI catch-up is evaluated along a chain of adjacent cars toward the player (`±10%` default time-warp, with two additional corner-speed modes in `g_gtmain_ai_rubberband_mode`); in 2P Battle, the trailing player receives up to `+15%` (Weak) or `+20%` (Strong) local time acceleration, disabled in pit lane.
- **Hidden Built-In ABS and 2WD-Only TCS (`src/GTMAIN/course_line_follow.c`, `src/GTMAIN/car_update_time_step.c`, `src/GTMAIN/gtmain_race_setup.c`, `src/GTMAIN/car_physics_reset.c`):** Although GT1 exposes no assist toggles in its UI, both proportional ABS and 2WD-only TCS run active by default (`race_setup_defaults`). Installing a Brake Balance Controller alters the ABS pullback slope (`160 - setting`, default `70`), while `car_update_player_controls` requests `car_apply_tcs` in Reverse (`gear == 0`, still subject to `car_apply_tcs`'s clutch, RPM, zero-throttle, and 4WD early-outs).
- **Sequential Twin-Turbo Lag Simulation & Blow-Off Valve Trigger (`src/GTMAIN/engine_torque_curve.c`, `src/GTMAIN/engine_calc_turbo_boost.c`, `src/GTMAIN/car_engine_torque.c`):** GT1 simulates two independent turbocharger spool shafts (`car->spool[0..1]`) with per-stage first-order lag rates (`cfg->spool_rate[i]`) and parabolic boost curves, plus a dedicated blow-off valve audio state machine (`car->f32`) that fires when throttle drops below 50% and re-arms above 75%, alongside a rev limiter (`cfg->max_rpm`) with 500 RPM hysteresis.
- **Observed Roll-Damper Lever Asymmetry & Identical Active-AWD Branches (`src/GTMAIN/car_suspension.c`, `src/GTMAIN/car_physics_reset.c`, `src/GTMAIN/tire_slip_physics.c`):** In `update_car_suspensions` (`src/GTMAIN/car_suspension.c`, all regions), roll spring torque uses the front/rear roll lever-over-inertia constants (`roll_lever_inv_inertia_f`, `roll_lever_inv_inertia_r`), whereas roll damper torque immediately below uses the *pitch* lever-over-inertia constants (`pitch_lever_inv_inertia_f`, `pitch_lever_inv_inertia_r`) — an observed asymmetry consistent with a copy-paste hypothesis. Separately, in `car_calc_drivetrain` (`src/GTMAIN/tire_slip_physics.c`), active rear-biased AWD (`drive_type == 4`) computes `|lat_accel|` (`local_accel[1]`) and branches on `if (lat > 0)`, yet both branches execute the exact same torque-split formula.
- **Exact Slipstream Geometry: `100 km/h` Threshold, 1-Second Wake, 75% Drag & Downforce Cut (`src/GTMAIN/car_proximity.c`, `src/GTMAIN/car_aero_pose.c`, `src/GTMAIN/tire_slip_physics.c`):** Drafting activates only behind cars traveling faster than `100 km/h` (`0x1BC88` Q12 m/s), extends `1.0` second behind within the leader's half-width, and linearly scales both aerodynamic drag and downforce down to `25%` (`g_gtmain_slipstream_min_drag_q12 = 1024`) in full draft — while `car_build_physics_params` adds `10%` of combined wing downforce as induced drag.
- **NTSC `1/3 ms` vs PAL `1 ms` Sub-Frame Race Clock (`src/GTMAIN/race_progress.c`, `src/GTMAIN/lap_timing.c`, `src/GTMAIN/lap_result.c`):** In software time units, JP and US `GTMAIN` accumulate `g_gtmain_race_clock_ticks` in `1/3 ms` units (`+50` in mode 1, `+100` in modes 0/2) and divide by `3` on readout, whereas PAL (`VERSION_EU`) ticks directly in `1 ms` units (`+20` / `+40`). Both linearly interpolate sub-tick crossing times for laps, splits, and `50/100/200/400/1000 m` checkpoints.
- **Delta-Masked RLE Replay Codec with 4-Bit Pedals (`src/GTMAIN/input_stream.c`):** Replays re-simulate from compatible initial state, modes, and inputs by quantizing throttle and brake into 4-bit nibbles inside a 4-byte controller frame (`pad_flags`, `buttons`, `steer`, `pedals`), emitting only changed fields under a 4-bit mask with inline 3-bit repeat counts (`0..7`) and 1-to-4-byte prefix-coded extended runs (`input_stream_put_run` in `src/GTMAIN/input_stream.c`), marking the stream ended after a completed write reaches offset `>= 8184`.
- **Regional Gameplay Changes Across JP → US → EU:** Verified in matched C: (1) Western `car_calc_drivetrain` (`src/GTMAIN/tire_slip_physics.c`) switches clutch engagement above `10 km/h` from launch mode (`2`) to rev-matching (`3`); (2) Western `car_update_gearbox` (`src/GTMAIN/tire_slip_physics.c`) reorders neutral free-rev fixed-point multiplication, and Europe adds a `hold_shift` parameter guarding normal automatic shifts after clutch lockup (`car_select_gear` in `src/GTMAIN/car_engine_torque.c`); (3) Western `car_update_pit_state` (`src/GTMAIN/course_line_follow.c`) requires at least one worn tire before starting the 5-second pit service; (4) `engine_sample_dyno` (`src/GTMAIN/engine_torque_curve.c`) splits into three regional unit conversions (`PS` + `kgf·m` in JP, `BHP` + `kgf·m` in EU, `BHP` + `lb·ft` in US); and (5) `car_update_feedback` (`src/GTMAIN/car_collision.c`) adds `if (v < 0) v = -v;` in US/EU on front-wheel curb vibration when reversing.

## Simulation Mode Runs on a Pre-Tokenized Binary HTML Page Engine (`GTMENU.EXE`)

Gran Turismo's Simulation Mode UI is authored as compiled binary HTML pages stored inside `MENU_RAW.ARC` (entry 5, indexed by entry 0's newline page-name list of **`1,045` JP / `1,043` US / `1,043` EU** distinct retail names) and dispatched against `g_gtmenu_html_page_table` (**`651` named lookup rows plus one `{0, -1, 0, 0}` terminator**, `650` distinct case-folded names because `gtf-special-112.htm` repeats, in `src/GTMENU/page_table_lookup.c`), interpreted at runtime by `load_menu_page` (`src/GTMENU/flush_menu_frames.c`):
- Dispatches **23 explicit non-text opcode cases** (including skip-byte `0x34`) with bit 7 (`0x80`) flagging closing tags, **plus** inline string opcode `0x42` and a **default 1-byte node path** for unlisted opcodes.
- Clickable UI hotspots are `<MAP>` / `<AREA>` records (`src/GTMENU/page_tag_parse.c`, `src/GTMENU/page_link_rects.c`), navigated via 4.12 fixed-point directional cone scoring (`cursor_navigate_dir_gtmenu`, `src/GTMENU/cursor_move.c`) and an exponentially easing cursor (`cursor_update_glide`, `src/GTMENU/cursor_move.c`) whose background is saved and restored in interlaced mode via 17 per-field `32×1` VRAM-to-VRAM `MoveImage` (`0x80000000`) GPU packets (`cursor_save_bg` and `cursor_restore_bg` in `src/GTMENU/page_nodes.c`).

Proof: `src/GTMENU/page_table_lookup.c`, `src/GTMENU/menu_resource_archive.c`, `src/GTMENU/flush_menu_frames.c`, `src/GTMENU/page_tag_parse.c`, `src/GTMENU/page_link_rects.c`, `src/GTMENU/cursor_move.c`, `src/GTMENU/page_nodes.c`.

## Why `MENU_IMG.ARC` Grew Nearly 5× in North America and Europe (6 Nested Sub-Archives)

On disc, `MENU_IMG.ARC` jumps from `25,069,888` bytes in Japan to `121,237,504` bytes in North America and `121,239,552` bytes in Europe. `menu_img_open` (`src/GTMENU/menu_img_open.c`) and direct header inspection show the exact two-catalog split:
- `MENU_RAW.ARC` holds **two separate lookup structures** (`src/GTMENU/menu_resource_archive.c`, `src/GTMENU/menu_img_open.c`): directory `+0x10` (entry 0) is the page-name list paired with `+0x4C` (entry 5, the compressed HTML page archive), while directory `+0x1C` (entry 1, starting with `gt.ins`) is the image/resource-name list indexing `MENU_IMG.ARC`.
- In Japan, `MENU_IMG.ARC` is a single flat `@(#)GT-ARC` (`flags = 0x8001`, `1,148` members).
- In both North America and Europe, `MENU_IMG.ARC` is a **two-level nested `@(#)GT-ARC`** whose outer header (`flags = 0x0001`, `count = 6`) holds **six inner `@(#)GT-ARC` archives** (`1,043` members each): index `0` for North America and indices `1..5` for Europe's five language selections. `menu_img_open(index)` opens the outer header, seeks to `(arc->entries[index].offset >> 11) + base_lba`, and opens the selected inner archive — so both Western discs carry all six packages even though US `GTOS` locks `REGION_MODE = 0` (`gtos_main_loop` in `src/GTOS/title_screen.c`).

Proof: `src/GTMENU/menu_img_open.c`, `src/GTMENU/menu_resource_archive.c`, `src/common/archive_read_header.c`, `src/GTOS/title_screen.c`, retail disc headers and ISO 9660 file sizes.

## Yen-Scale Economy Printed Divided by 100, and Removed Racing-Mod Prerequisite in the West

Two verified regional logic splits show how Polyphony localized Gran Turismo's economy and progression without rewriting its underlying database:
- **Economy Scaling (`src/GTMENU/menu_font.c`):** Every car, tuning part, prize, and car wash (`5,000`) uses yen-scale units in all three builds while saved balance counts hundreds (`GtosSpuState`). In North America and Europe, `font_print_amount` divides the yen-scale amount by `100` (`amount / 100`) at display time, turning `5,000` into `50` Cr; simultaneously, `confirm_draw` (`src/GTMENU/confirm_dialog.c`) converts PS to HP via `v * 1000 / 1014`.
- **Weight Reduction Gate Removed for Racing Modification (`src/GTMENU/part_install.c`):** In Japan, `part_install_purchased` refuses Racing Modification (`0x1e`) with `-4` (`NEED-LIGHTWEIGHT.HTM`) unless Weight Reduction Stage 3 is already fitted (`part_weight_stage(car[0x0c] - 1) < 3`). North America and Europe `#if`-out that check entirely, allowing immediate Racing Modification without buying Weight Reduction Stages 1–3.

Proof: `src/GTMENU/menu_font.c`, `src/GTMENU/confirm_dialog.c`, `src/GTMENU/part_install.c`, `src/GTMENU/car_filter.c`.

## Japan's Analog-Brake Flag Bug Fixed in Western Builds (`src/GTMAIN/race_cars_step.c`)

In `GTMAIN`, `PlayerPad.analog` (`include/player_pad.h`) assigns bit `1` (`0x02`) to analog throttle and bit `2` (`0x04`) to analog brake. In Japan's `decode_car_controls` (`src/GTMAIN/race_cars_step.c`), a duplicate test checked `(flags & 2) == 0` for **both** throttle and brake, coupling brake input mode to throttle input mode. North America and Europe changed line 68 (`#if defined(VERSION_US) || defined(VERSION_EU)`) to test `(flags & 4) == 0` for the brake.

Proof: `src/GTMAIN/race_cars_step.c`, `include/player_pad.h`.

## Single-Actuator Downmix and DualShock Actuator Alignment (`src/GTMAIN/player_pad_update_actuators.c`)

Gran Turismo drives both single-actuator and dual-actuator controllers through one two-channel vibration pipeline (`player_pad_update_actuators` in `src/GTMAIN/player_pad_update_actuators.c`, `pad_poll_actuator` in `src/GTEND/pad_poll_actuator.c`), branching on `LIBPAD` **protocol states** (not controller model numbers):
- When `PadGetState(port)` reports protocol state `2` (`PadStateFindCTP1`), the routine assumes `act_cnt = 1` and downmixes `(v0, v1)` into `[64, v0 ? v0 : (v1 >= 97)]` (`[0x40, ...]`).
- When `PadGetState(port)` reports protocol state `6` (`PadStateStable`), the routine queries `PadInfoAct(port, -1, 0)` for the reported actuator count, passes `[v0, v1]` to `PadSetAct`, and separately repeats `PadSetActAlign` with the 6-byte vector `{ 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF }` (`k_gtmain_dualshock_act_align_0` in `src/GTMAIN/mc_driver_core.c`) until accepted.

Proof: `src/GTMAIN/player_pad_update_actuators.c`, `src/GTMAIN/mc_driver_core.c`, `src/GTEND/pad_poll_actuator.c`, `src/GTMAIN/race_cars_step.c`.

## Retail Voice-Stealing Tie-Breaker Fallthrough Bug (All 12 Audio Executables)

When all 24 SPU voices are busy, Pass 2 of `voice_alloc` (`src/sound/voice_alloc.s`) enforces `v->active == 1` and `v->prio >= req_prio` (lower number = higher priority), then executes three tie-breaker comparisons against the best victim (`cand.prio != best_prio`, `cand.keyon < best_keyon`, `cand.age > best_age`). However, all three conditional branches jump to `.L_voice_alloc_steal_replace`, and the final fallthrough path has a `nop` instead of skipping replacement — so **every** eligible victim unconditionally replaces the previous best candidate. Priority protection still holds, but among stealable voices, Gran Turismo's retail sound driver always steals the last eligible voice in the 24-slot round-robin scan rather than the oldest or lowest-priority voice.

Proof: `src/sound/voice_alloc.s`.

## GTE Light & Color Matrices Repurposed for Frustum Culling, Reflections, Flares, and Replay LOD

Polyphony repurposed the PlayStation GTE's Light and Color matrices far beyond standard diffuse lighting, and added camera-zoom LOD promotion in replays:

- **Four-plane frustum culling (`frustum_cull_points`, `src/GTMAIN/frustum_cull_points.c`):** Loads the four side frustum plane normals into the Light (`$8..$12`) and Color (`$16..$20`) matrices, computing left/right/top/bottom clip outcodes via `GTE_LLIR` (`c2 0x4be012`) and `GTE_LCV1` (`c2 0x4ce012`) from `include/gte_inline.h`.
- **Real-time reflection mapping (`car_body_render`, `src/GTOS/car_body_render.c`; `src/GTOS/model_draw_unclipped.c`):** Loads the view-space car orientation into the Light Matrix so the polygon drawers compute reflection `(u, v)` coordinates directly from vertex normals via `GTE_LLV0BK`–`GTE_LLV2BK` (`include/gte_inline.h`).
- **Screen-space hexagonal flares (`draw_course_light_flares`, `src/GTMAIN/draw_course_light_flares.s`; `draw_object_light_flares`, `src/GTMAIN/draw_object_light_flares.s`):** Hijacks GTE `OFX`/`OFY` to each lamp's projected screen center and uses four `RTPT` (`c2 0x280030`) calls over `3547/4096 ≈ √3/2` hexagonal geometry to emit 13-packet (`392` B) additive Gouraud flares (`1 DR_TPAGE 0xE1000220` + `6 POLY_G4` + `6 POLY_G3`).
- **Telephoto replay LOD promotion (`draw_course_blocks`, `src/GTMAIN/course_blocks_draw.c`):** Distant `kind == 3` course blocks normally render flares only (`draw_course_block_lod`), but when `replay_mode == 1 && H >= 0x183` (telephoto replay zoom), `draw_course_blocks` promotes them to full `draw_course_block` geometry to prevent pop-in under zoomed cameras.

Proof: `src/GTMAIN/frustum_cull_points.c`, `src/GTOS/car_body_render.c`, `src/GTOS/model_draw_unclipped.c`, `src/GTMAIN/draw_course_light_flares.s`, `src/GTMAIN/draw_object_light_flares.s`, `src/GTMAIN/course_blocks_draw.c`.

## Regional & Mode-Dependent Doppler Scaling (`src/GTMAIN/race_audio_banks.c`)

In `update_car_audio` (`src/GTMAIN/race_audio_banks.c`), Polyphony evaluates the Doppler ratio `((c_sound + v_cam) << 12) / (c_sound + v_car)` by switching on `frame_rate_mode == 2`:
- **NTSC (Japan & North America):** `c_sound = 0xB554` (`46,420`) when `frame_rate_mode == 2`, and `0x5AAA` (`23,210`) otherwise (modes `0` and `1`).
- **PAL (Europe, `VERSION_EU`):** `c_sound = 0xD998` (`55,704`, exact `6/5` scaling) when `frame_rate_mode == 2`, and `0x6CCC` (`27,852`) otherwise.

Because Hi-Fi mode (`GAME_MODE_HIFI`, case `6` in `arcade_session.c`) selects **`frame_rate_mode == 1`** (60/50 Hz), Hi-Fi receives the *smaller* constant (`0x5AAA` / `0x6CCC`), whereas `frame_rate_mode == 2` receives the doubled constant (`0xB554` / `0xD998`) even though modes `0` and `2` share the 30/25 Hz physics rate (`src/GTMAIN/race_grid_init.c`) — reflecting the units of the camera/car deltas rather than a one-to-one Hz legend. Separately, European `GTMAIN` (`src/sound/engine_sound.c`) removes Japan and North America's `200` RPM floor and live pitch/volume slew clamps while changing engine ADSR from `0x0003000F` to `0x0007000F`.

Proof: `src/GTMAIN/race_audio_banks.c`, `src/GTMAIN/arcade_session.c`, `src/GTMAIN/race_grid_init.c`, `src/sound/engine_sound.c`.

## Real-Time 4bpp Anti-Aliased BIOS Kanji Downsampling & Deferred-Sector CD/MDEC Protocol

Two low-level hardware pipelines manage disc footprint and slice timing in retail builds:

- **On-the-fly BIOS Kanji downsampling (`glyph_rasterize_4bpp`, `src/GTOS/glyph_rasterize_4bpp.c`; `glyph_cache_lookup`, `src/common/glyph_cache_lookup.c`):** Rather than storing pre-rendered Kanji bitmaps on disc, Gran Turismo reads the PlayStation BIOS's 1-bit `15×15` Kanji ROM (`Krom2RawAdd2`) on demand, horizontally filters 4-bit nibbles through `k_kanji_nibble_aa_lut`, vertically blends scanlines with a 3-of-4 phase filter into `12×12` 4bpp anti-aliased tiles, and indexes them in a radix-bit binary trie before flushing to VRAM.
- **Deferred-sector CD/MDEC protocol (`movie_cd_ready_hook`, `src/GTEND/movie.c`; `mdec_slice_next`, `src/GTEND/mdec_slice_stop.c`; `movie_decode_start`, `src/GTEND/movie_decode.c`):** When MDEC is actively decoding (`MdecSlice.state == 0`), `movie_cd_ready_hook` sets held-sector bit 3 (`flags |= 8`) instead of pulling immediately, letting `mdec_slice_next` drain the held sector between 16-pixel slice uploads — while `GTEND` stages all 16 slices in an `80 KiB` contiguous array (`g_gtend_movie_slice_buf`) rather than `GTOS`'s 2-slice ping-pong buffer.
- **Regional `GTEND` interlace & Root Counter 2 tuning (`src/GTEND/ending.c`):** `frame_loop_run` flips its `GPUSTAT` bit-31 interlace field-parity lock between Japan (`0 -> 1`) and North America/Europe (`1 -> 0`) and widens its Root Counter 2 post-VBlank draw delay from `0x1838` (NTSC) to `0x4E20` (PAL).

Proof: `src/GTOS/glyph_rasterize_4bpp.c`, `src/common/glyph_cache_lookup.c`, `src/GTEND/movie.c`, `src/GTEND/mdec_slice_stop.c`, `src/GTEND/movie_decode.c`, `src/GTEND/ending.c`.
