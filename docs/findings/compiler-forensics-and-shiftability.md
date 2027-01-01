---
schema: monograph.findings.v1
slug: compiler-forensics-and-shiftability
title: Compiler forensics, linker alignment, and shiftability
kind: toolchain
status: evidenced
basis: [source, build-diff, toolchain, retail-media]
builds: [japan, usa, europe]
order: 30
---

# Compiler forensics, linker alignment, and shiftability

Reproducing all fifteen unpacked Gran Turismo executables (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across Japan, North America, and Europe) plus their fifteen `PSLZ`-packed disc files exposes a multi-vendor 1997 Unix/MIPS build pipeline: Unix MIPS GNU C 2.7.2 (reproduced here via codegen-equivalent Win32 `CC1PSX.EXE` from SN Systems' PsyQ 4.1 kit, not evidence that Polys Entertainment ran the Win32 binary) for game and mini-CRT code, SGI IDO C 7.1 for the in-house 24-voice sound driver, Sony NEWS-OS MIPS v2.11 tools (`gcc` 2.6.0 + `as` 2.11 and native `cc` 2.11) for Japan's `3.7-unix` ECOFF libraries, Cygnus/Sony GCC 2.7.2 for 4.x libraries, and a 4-byte-aligned MIPS ECOFF GNU `ld` 2.9.1 linker.

This dossier consolidates the binary compiler fingerprints, linker alignment proofs, relocation shiftability witnesses, authentic inline-helper patterns versus retained GCC 2.7.2 scheduling and allocation constraints, and latent undefined-behavior defects surfaced across the matched tree. Tool hashes and per-unit flag tables live in [../building.md](../building.md) and [../build-identities.md](../build-identities.md).

## Four-toolchain fingerprint matrix across fifteen executables

| Toolchain family | Linked scope | Concrete binary fingerprints | Matching build recipe |
| --- | --- | --- | --- |
| GNU C 2.7.2 + GNU `as` 2.8.1 (`ecoff-align4`) | Game units + Polyphony mini-CRT across all 15 EXEs | `-G0` empty `.sdata`/`.sbss`; signed `char` loads; `loop.c` invariant threshold 61 (`-mhard-float`); return-delay global store `lui $at` + `sw`; checked divides (`break 7` / `break 6`) | `CC1PSX.EXE` (`o1_s_nr_hf` baseline, `o2_hf` UI/CRT zone, scoped `-fforce-addr`/`-fno-strength-reduce`) + `gnu-as-2.8.1-ecoff-align4` |
| SGI IDO C 7.1 | 20 deduplicated sound-driver `.c` units (`src/sound/`, 12 EXEs excluding `BOOT`) | `or`-based register moves (`or dst, src, $0`), strict ANSI C89 register allocation, 16-byte-padded `.text` ELF32 objects linked on 4-byte boundaries (`12 mod 16` in EU `GTMAIN`) | SGI IDO `cc` 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) linked raw as ELF32 by `gnu-ld` |
| Sony NEWS-OS MIPS v2.11 (`gcc` 2.6.0 + `as` 2.11; native `cc` 2.11) | Japan `3.7-unix` archives (`LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`, JP `GTEND` `LIBGPU`, `LIBCARD.A`) | Big-endian `ar` symbol directory `__________EBEL_`; `ecoff-biglittlemips` (`f_magic = 0x0162`), `vstamp = 0x020b` (2.11); NEWS `as` basic-block `lui` scheduling; native `cc` stack frames in `LIBCARD.A` | `gcc-2.6.0-sony-news` + `newsos-as-2.11`; `newsos-cc-2.11` for `LIBCARD.A` |
| Cygnus/Sony GCC 2.7.2 + Unix MIPS `as` | Sony Runtime Library 4.1, 4.2, `4.2-patches`, custom 4-entry `LIBGPU:SYS`, pre-4.2 JP `LIBPAD` | Divide-by-zero traps enabled; `$Id: sys.c,v 1.135` (`GPU_QUE_SIZE = 4`, 384 B `_que`); `$Id: bios.c,v 1.86` (West) vs `v 1.81` (JP) | `gcc-2.7.2-sony-lib-4x` + `unix-mips-as-reorder` |

## Compiler and linker binary proofs

### Passing `-mhard-float` controls GCC 2.7.2's integer register budget on a no-FPU PlayStation

Even though the PlayStation R3000A has no floating-point coprocessor, compiling Gran Turismo's game C units with `-mhard-float` is required to reproduce retail integer codegen across all fifteen executables. Inside GCC 2.7.2's MIPS backend, `-mhard-float` leaves the 32 floating-point registers unfixed, raising `n_non_fixed_regs` from `29` (under `CC1PSX.EXE`'s `-msoft-float` default) to `60`. Two integer passes read that constant directly:

- **`loop.c` invariant hoisting:** the loop-invariant move threshold scales with `n_non_fixed_regs + 1` (`61` vs `29`), causing GCC 2.7.2 to hoist invariants across medium-pressure loops that `-msoft-float` refuses to hoist.
- **`cse.c:2663` (`find_best_addr`):** address-cost tie-breaking depends on the same register-budget heuristic.

Combined with two optimization zones (`o1_s_nr_hf` at `-O1 -fschedule-insns -fschedule-insns2` for the simulation, rendering, and boot core; `o2_hf` at `-O2` for the UI, MDEC decoders, and mini-CRT) and historic `-fno-strength-reduce -fno-rerun-cse-after-loop` (`o2_hf_nosr_nr` on `src/GTMAIN/hud/championship_standings_draw.c`, where `championship_result_theme()`'s `.align 3` switch table naturally emits Japan's exact +4-byte `.rdata` pad at `0x8008A094` and 0 bytes in the West), this model matches all 1,100 non-library C translation units with zero prebuilt objects.

Basis: source, toolchain, build-diff
Builds: japan; usa; europe
Proof: `config/gt/flags.tsv`, `src/GTMAIN/hud/championship_standings_draw.c`, `championship_result_theme()`, `docs/building.md`.

### Europe `GTMAIN`'s `12 mod 16` sound boundary proves 4-byte ECOFF section alignment with 16-byte `COMMON` blocks

Stock GNU binutils (2.7 through 2.9.1) hardcodes 16-byte input-section alignment inside BFD's `_bfd_ecoff_new_section_hook`, shifting Japanese `BOOT`'s very first Sony library module by `+4` bytes (0 of 48 modules at retail addresses). Three independent binary measurements establish the exact retail linker alignment contract:

1. **4-byte input sections:** In `GTMAIN`, the 17 linked SGI IDO C 7.1 sound objects each pad their own `.text` to a multiple of 16 bytes, yet their linked span starts at `0x8007CF48` (`8 mod 16`) in Japan, `0x8007D708` (`8 mod 16`) in North America, and `0x8007D61C` (`12 mod 16`) in Europe — ruling out both 16-byte and 8-byte section alignment caps.
2. **16-byte `COMMON` blocks:** Forcing `COMMON` alignment down to 4 bytes via an MRI `ALIGNMOD 4` directive shifts `_que` to `0x8007AF24` and `end` to `0x8007B0A4` in Japanese `BOOT`, missing the retail `0x8007B0B0` by 12 bytes.
3. **32-bit BFD 4,051-bucket `COMMON` hash order:** Every uninitialized global lands in the first declaring object's 16-byte-aligned `COMMON` block, sorted by BFD's 32-bit `unsigned long` hash table (4,051 buckets). Running patched GNU `ld` 2.9.1 (`ecoff-align4`, `mipsidtl`) or 2.8.1 on a 32-bit host matches every linker anchor (`etext`, `_fdata`, `edata`, `_fbss`, `_gp`, `end`) and links raw ELF32 IDO 7.1 objects without `objcopy` relocation corruption.

Basis: toolchain, build-diff
Builds: japan; usa; europe
Proof: `config/gt/tools.tsv`, `config/gt/BOOT.LNK`, `config/gt/GTMAIN.LNK`, `config/gt/GTMAIN_US.LNK`, `docs/building.md`.

### Relocation shiftability (`15/15`) caught a real cross-unit `.data` adjacency bug in `BOOT`

Matching byte-for-byte against fixed retail addresses can mask hidden layout dependencies when one translation unit indexes past a symbol into an adjacent unit's `.data` or `.bss`. All **15/15** Gran Turismo executables are certified shiftable across uniform-origin `+0x100` and `+0x1000` section shifts under GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`), proving that every main-RAM code and data reference resolves through ECOFF relocations rather than hardcoded `0x80xxxxxx` literals ([../runtime-verification.md](../runtime-verification.md#relocation-shiftability-1515-executables-at-0x100-and-0x1000)). Because uniform-origin rebasing preserves relative spacing between adjacent objects inside a section, separate per-unit padding probes were also run on `BOOT`, proving why consolidating `splash_draw()`, `splash_update()`, `splash_is_done()`, and `k_boot_splash_stage_sentinel[4]` into `src/BOOT/splash/splash.c` is structurally mandatory:

- `splash_draw()` indexes both `k_boot_splash_stage_sentinel[idx]` and `k_boot_splash_stage_sentinel[idx + 1]` across the leading zero sentinel `{ 0, (int)draw_splash_page0, (int)draw_splash_page1, 0 }`.
- `splash_is_done()` tests `(k_boot_splash_stage_sentinel + 1)[g_boot_splash_stage_idx] == 0`.
- When those elements were previously split across separate translation units, inserting padding between objects broke the cross-TU `.data` adjacency assumption; uniting them into one `static int k_boot_splash_stage_sentinel[4]` array inside `src/BOOT/splash/splash.c` made the splash state machine shift-invariant across all three regional `BOOT` builds.

Separately, three single-instruction assembly files (`src/GTMAIN/math/gtmain_matrix_shift_left.s`, `src/GTMENU/math/matrix_shift_left.s`, `src/GTOS/math/matrix_shift_left.s`, each containing only `sub $6, $0, $6` with no `jr $31`) rely explicitly on `.LNK` adjacency immediately ahead of `matrix_shift_right`, documented as an intentional linker-order contract in [../assembly.md](../assembly.md#matrix_shift_left-negative-shift-fallthrough-entries).

Basis: source, toolchain
Builds: japan; usa; europe
Proof: `src/BOOT/splash/splash.c`, `splash_draw()`, `splash_update()`, `splash_is_done()`, `src/GTMAIN/math/gtmain_matrix_shift_left.s`, `src/GTMENU/math/matrix_shift_left.s`, `src/GTOS/math/matrix_shift_left.s`.

## Retail packer and Sony library provenance

### One greedy backward `PSLZ` encoder configuration reproduces all fifteen packed disc executables

Every executable on all three discs is packed with Polyphony's self-extracting backward LZ77 stub (`PSLZ`: `0x1C`-byte 7-word descriptor at `pc0 - 0x1C` followed by a `0x170`-byte 92-word MIPS I unpacker at `pc0`). Parameter sensitivity sweeps across all fifteen retail packed binaries narrow the historical encoder to one exact greedy backward configuration (perturbing any tested bound by `±1` breaks at least one of the 15 SHA-256 digests):

- **Direction and match bounds:** greedy backward parse from the last byte of the unpacked body down to byte `0`, lengths `3..258` bytes, sliding window `1..32,768` bytes (`0x8000`).
- **Distance gating:** 1-byte distance (`0..127`) for offsets `1..128`, 2-byte big-endian distance with bit 7 set (`0x80`) for `129..32,768`; 3-byte matches are emitted only within the 1-byte distance (`<= 128` bytes), falling back to literals at longer offsets.
- **Hash-chain search:** 2-byte prefix hash chains scanned nearest-first, capped at `128` probes (`32` once a match of `>= 8` bytes is found), early-exiting on matches `>= 128` bytes, breaking length ties in favor of the nearest match.
- **Sector-rounded PS-X EXE envelope:** compressed stream begins at `0x80010000`, descriptor word 3 marks the final stream byte before 4-byte word alignment, `0x18C` bytes of descriptor + stub follow, and `t_size` rounds to 2,048-byte CD sectors (`d_addr` stores the rounded end and `d_size` the zero-padding count).

```bytefield
v1
bytes 28 endian=little title="PSLZ 7-word self-extractor descriptor (SCPS_100.45 pc0 = 0x8002CAD8)"
field name="magic 'PSLZ'" offset=0 size=4 value="0x5A4C5350" fill=solid
field name="unpacked_last" offset=4 size=4 value="0x80032FFF" fill=light
field name="unpacked_size" offset=8 size=4 value="0x00023000" fill=white
field name="packed_last" offset=12 size=4 value="0x8002CAB9" fill=light
field name="reloc_dst" offset=16 size=4 value="0x80033000" fill=white
field name="copy_bytes" offset=20 size=4 value="0x0000018C" fill=light
field name="entry_pc0" offset=24 size=4 value="0x80010000" fill=solid
```

Basis: retail-media, toolchain
Builds: japan; usa; europe
Proof: `config/gt/builds.tsv`, `docs/build-identities.md`, `docs/formats.md`, `docs/findings.md`.

### Sony's NEWS-OS `3.7-unix` archives and custom 4-entry `LIBGPU:SYS` separate Japan from the West

Inspection of the linked Sony Runtime Library modules across all fifteen binaries isolates three historical library anomalies that distinguish Japan (`SCPS-10045`) from North America (`SCUS-94194`) and Europe (`SCES-00984`):

1. **NEWS-OS ECOFF `vstamp = 0x020b` archives (`LIBCARD.A`, `LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`):** All 59 object members across these four Japanese baseline archives use Unix `ar` with big-endian symbol directory `__________EBEL_` and `ecoff-biglittlemips` (`f_magic = 0x0162`) carrying `vstamp = 0x020b` (Sony NEWS-OS MIPS tools v2.11). `LIBCD`, `LIBETC`, and `LIBPRESS` match GNU C 2.6.0 + NEWS-OS `as` v2.11 (`bios.c,v 1.81` vs Western 4.2 `v 1.86`; `intr.c,v 1.74` vs Western `v 1.76`), whereas `LIBCARD.A` matches Sony NEWS-OS native `cc` v2.11 (`src/lib/card/card.c`, `init.c`).
2. **Custom 4-entry `LIBGPU:SYS` (`GPU_QUE_SIZE = 4`) vs Japanese `GTEND`'s 3.7 `LIBGPU`:** Fourteen of the fifteen retail executables link a custom Sony 4.1 `LIBGPU:SYS` (`$Id: sys.c,v 1.135 1997/09/02 13:37:26 noda Exp $`, `gpu_id = { 0x19077350, 0x114085b3 }`, `src/lib/gpu/sys.c`) shrinking `_que` from 64 entries (`6,144` B) to 4 entries (`384` B, saving 5,760 B of RAM per executable) alongside 4.2 `P00`/`P01`. Japanese `GTEND.EXE` alone links Sony 3.7 Unix `LIBGPU` (`sys.c` v1.129 with the full 64-entry queue in `src/lib/gpu/sys_37.c`, `ext_37.c`, `prim_37.c`); Western `GTEND` upgrades to the 4-entry stack.
3. **Unarchived pre-4.2 `LIBPAD` vs `4.2-patches` `LIBPAD.LIB`:** All five Japanese binaries link identical 9,264 B `.text` (2,316 instructions, stamp `0x1a0c7350` / `0x1041ac0a`), whereas all ten Western binaries upgrade to `4.2-patches` `LIBPAD.LIB` (`eb41454b...`, seven modules in `src/lib/libpad/`).

Basis: source, toolchain, build-diff
Builds: japan; usa; europe
Proof: `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`, `src/lib/cd/bios.c`, `src/lib/etc/intr.c`, `src/lib/card/init.c`, `src/lib/libpad/padmain.c`, `config/gt/libraries.tsv`.

## Hardware idioms versus retained GCC 2.7.2 constraints

### Hardware headers and `static __inline__` helpers separate domain code from scheduling constraints

A strict boundary separates genuine PlayStation hardware operations from unresolved GCC 2.7.2 register-allocation or scheduling constraints:

- **Zero-debt hardware headers (`include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, `include/hw/psx_hw.h`, `include/graphics/gt_render.h`, `include/render/gt_mesh_render.h`):** Pure-MMIO `include/hw/psx_hw.h` holds 0 inline-assembly statements; the remaining four headers house 136 explicit COP2/GTE, BIOS `A0:43`, unaligned word (`lwl`/`lwr`/`swl`/`swr`), ordering-table (`ADD_PRIM`), and overlapped HI/LO `MIPS_DIV_START`/`MIPS_MULT` inline-assembly statements. Authentic `static __inline__` helpers (such as `CarPickupRandom()` in `src/GTMAIN/ai/opponent_qualify.c` and `award_prize()` in `src/GTMAIN/race/gt_event_record.c`) express shared domain logic without asm barriers.
- **Audited GCC 2.7.2 constraint floor:** Across `.c` translation units, the live source tree retains **202** scheduling and allocation constraint sites — **12** register pins (across `ai_drive_race.c`, `championship_standings_draw.c`, `course_block_draw.c`, `scene_mesh_draw_clipped.c`, and `draw_rect_outline.c`, separate from the 1 mandatory PlayStation BIOS `A(0x43)` ABI pin `register int (*bios)(...) __asm__("$10")` in `src/common/cd/exec_image.c`), **157** empty inline-assembly barriers (159 across `.c` + `.inc` including 2 in `src/GTMAIN/hud/race_car_models_load.inc`; 29 of which are empty `"memory"` clobbers around GTE/packet boundaries), **15** bare `do { ... } while (0);` loop-note barriers (down from 25 after replacing the 10 unaligned ISO 9660 `DirRec.lba` reads across all five directory walkers with `PSX_LOAD_UNALIGNED32_OFF`), and **18** non-MMIO `volatile` casts. Exhaustive individual trial compilation of all 202 sites under the pinned GCC 2.7.2 recipes proved **0/202** directly removable without altering retail bytes. Separately, the tree retains **12** synthetic `.bss` container units preserving GNU `ld`'s `COMMON`/`.bss` layout, **2** explicit 4-byte zero `.data` alignment pad words (`s_gtmain_west_pit_records_pad` in `src/GTMAIN/pit/gtmain_west_pit_records.c` and `s_gtmain_license_records_pad` in `src/GTMAIN/ui/gtmain_jp_strings.c`), and **3** GCC 2.7.2-pinned integer-offset pointer casts (down from 14 via typed indexing and call-site `static __inline__` helpers) where typed pointer arithmetic swaps MIPS `addu` operand order. Full per-routine rationale lives in [../kept-constructs.md](../kept-constructs.md).

Basis: source, toolchain
Builds: japan; usa; europe
Proof: `include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, `include/hw/psx_hw.h`, `src/common/cd/exec_image.c`, `exec_image()`, `src/GTMAIN/ai/opponent_qualify.c`, `docs/kept-constructs.md`.

## Latent defects and undefined behavior preserved from 1997 codegen

### Five portability and hardware-timing hazards exist in the matched retail binaries

Matching retail PlayStation bytes preserves five concrete defects that static analysis or modern optimizing compilers flag immediately:

1. **Missing `volatile` on CD interrupt spin-wait (`src/BOOT/cd/cd_io.c`, `src/GTEND/system/cd_read.c`):** Busy-wait loops polling flags mutated by `LIBCD` completion interrupts rely on GCC 2.7.2 reloading globals across loop iterations; a modern optimizing compiler without `volatile` hoists the load and turns the wait into an infinite loop.
2. **256-byte `exec_image()` stack trampoline over-copy (`src/common/cd/exec_image.c`):** Launching the next executable copies 256 bytes (`int code[64]`) starting at `exec_image` onto the stack near `0x801FFF00`. In Japanese `BOOT`, `exec_image()` itself spans 132 bytes, so the copy intentionally drags 124 trailing bytes from adjacent `.text` onto the stack (safe only because `exec_image()` executes its BIOS `A(0x43)` tail jump well before byte 132 and stays position-independent).
3. **11 KiB RAM-end over-read in `archive_read_header()` (`src/common/cd/archive_read_header.c`):** Self-allocating directory reads (`buf == 0 && size == 0`, as in `menu_img_open()`) copy `size = count * 12 + 16` bytes out of a 2,048-byte stack array `sector[2048]` before fetching the remaining sectors from CD. On Japanese `MENU_IMG.ARC` (1,148 entries, `size = 13,792` B), that copy reads 11,744 bytes past `sector[2048]` and 11,264 bytes (`0x2C00`) past the 2 MiB RAM ceiling `0x80200000`, relying on PlayStation's 8 MiB RAM mirror wrapping cleanly to `0x80000000..0x80002BFF`.
4. **Twin negative right-shift bugs (`src/GTMAIN/audio/race_audio_banks.c`, `src/GTMAIN/camera/race_camera.c`):** Both `update_car_audio()` (Doppler `dist` and `car_speed`) and `camera_update()` (camera `len` speed) call `vector_scale_to_short()`, which returns a negative shift when scaling small vectors up, yet their `else` branches execute `len >>= shift;` without negating `shift`. On MIPS R3000A, `srav` masks the shift register modulo 32 (`-13 & 31 = 19`), collapsing slow speeds to `0` instead of scaling them upward.
5. **Truncated 8-bit button mask killing replay camera angles (`src/GTMAIN/camera/race_camera.c`):** Inside `camera_update_driver()`, `mode = (unsigned char)(buttons & 0x100);` truncates bit 8 (`0x100`) to `0` in an `unsigned char`, so `if (!mode)` always holds and the `else { camera_update_replay_angle((char *)cam); }` branch is unreachable in all three retail builds.

Basis: source
Builds: japan; usa; europe
Proof: `src/BOOT/cd/cd_io.c`, `src/GTEND/system/cd_read.c`, `src/common/cd/exec_image.c`, `exec_image()`, `src/common/cd/archive_read_header.c`, `archive_read_header()`, `src/GTMAIN/audio/race_audio_banks.c`, `update_car_audio()`, `src/GTMAIN/camera/race_camera.c`, `camera_update()`, `camera_update_driver()`.
