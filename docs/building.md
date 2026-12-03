# Building and Verification

Gran Turismo's fifteen unpacked retail executables (five programs across Japan, North America, and Europe) are reproduced by a hybrid Unix/MIPS reconstruction toolchain combining GNU C 2.7.2 (`CC1PSX.EXE`) and GNU `as` 2.8.1, SGI IDO C 7.1 for the in-house sound driver, GNU C 2.6.0 / 2.7.2 and Sony NEWS-OS MIPS compiler/assembler tools v2.11 (staged under NEWS-OS 4.2.1R) for Sony Runtime Library modules, `ASMPSX` 2.42, and a 4-byte-aligned MIPS ECOFF GNU `ld` 2.9.1 layout hypothesis. No retail disc images, executables, Sony SDK archives, or third-party compilers are committed to this repository; every staged input and output image is pinned by SHA-256 ([build-identities.md](build-identities.md)).

All fifteen unpacked builds (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across Japan, North America, and Europe) relink byte for byte (`0` differing bytes). Fourteen deterministic headless PlayStation runtime scenarios compare rebuilt executables side by side against the retail discs across all five programs (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`), supplemented by a relocated `BOOT` `splash_update` shiftability proof ([below](#headless-playstation-runtime-verification)). Standalone local verification is driven by `build.sh` against the SHA-256 digests declared in `config/gt/builds.tsv`, `config/gt/tools.tsv`, `config/gt/headers.sha256`, `config/gt/libraries.tsv`, and `config/gt/assets.tsv`. CI (`.github/workflows/verify.yml`, triggered on pushes to `main`/`master` and manual dispatch; skipped on forks) stages and uploads the three committed regional `objdiff` match reports under `config/gt/reports/` (`SCPS_100.45.json`, `SCUS_941.94.json`, `SCES_009.84.json`, covering all fifteen executables) exported from verified local builds; it does not compile, relink, or compare executables in CI.

## Reconstruction Inputs vs Historical Inference

Matching a binary fixes the emitted instruction bytes, section offsets, and relocations; it does not by itself identify a unique historic workstation binary or prove that no other period build of the same compiler family could emit identical output. The table below separates what this build uses, what byte-level evidence it reproduces, and what remains an inference:

| Reconstruction Input | Observable Byte Consequence | Historical Inference |
| --- | --- | --- |
| `CC1PSX.EXE` (`cygnus-2.7.2-970404 SN32.3.7.0004`) at two-zone `-mhard-float` (`-O1 -fschedule-insns -fschedule-insns2` baseline and `-O2` zone) with `-G0 -mmips-as -fsigned-char` | Matches game and mini-CRT codegen, signed `char` loads, and empty `.sdata`/`.sbss` across all 15 EXEs; `-mhard-float` sets GCC 2.7.2's Unix MIPS integer register budget (`n_non_fixed_regs = 60`, `loop.c` hoisting threshold 61 vs 29, `cse.c:2663` `find_best_addr`) without adding an FPU to the PlayStation. | Consistent with FSF Unix MIPS GNU C 2.7.2 defaults; does not prove Polyphony ran this Win32 `CC1PSX.EXE` binary. |
| `gnu-as-2.8.1` (unpadded sections, reorder mode) | Reproduces branch-delay global store folding (`lui $at` + `sw` in `jr $ra` delay slot), checked integer divides (`break 7` / `break 6`), and unpadded game object `.text` sizes. | Reproduces Unix MIPS reorder-mode assembler behaviour; exact original assembler build is not uniquely identified. |
| SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) | Reproduces the `20` deduplicated strict ANSI C89 sound-driver code units in `src/sound/` (`or`-based moves, C89 register allocation, and 16-byte-padded `.text` objects). | Consistent with an SGI IRIX IDO 7.1 C cross-build of the audio library. |
| GNU C 2.6.0 + NEWS-OS MIPS `as` 2.11 (`vstamp = 0x020b`) and NEWS-OS MIPS `cc` 2.11 (staged under NEWS-OS 4.2.1R) | Reproduces Japan's `3.7-unix` ECOFF libraries (`LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`, JP `GTEND` `LIBGPU`, and `LIBCARD.A`) including NEWS `as` `lui` scheduling and `LIBCARD`'s native `cc` stack frames. | Matches Sony's shipped NEWS-OS `3.7-unix` archives directly (`vstamp = 0x020b` in ECOFF headers). |
| Patched GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`, `mipsidtl`) | Aligns ECOFF input sections to 4 bytes while keeping `COMMON` blocks 16-byte aligned, preserving the first Sony library boundary (avoiding stock binutils' `+4`-byte shift in JP `BOOT`), Europe `GTMAIN`'s `12 mod 16` sound start, first-reference library extraction, and BFD 32-bit `COMMON` hash order. | Layout-reproducing hypothesis: GNU `ld` 2.8.1 produces identical loaded images, so neither uniquely identifies the 1996–1997 Sony/Cygnus Unix linker binary. |
| Ten `config/gt/*.LNK` command files | Supply the exact per-executable object and archive link order. | Order records only — not evidence that retail Gran Turismo was linked with `PSYLINK`. |

## Build Pipeline Overview

Every executable is built from its logical program directory (`src/BOOT/` `42` `.c`, `src/GTOS/` `330` `.c`, `src/GTMENU/` `254` `.c`, `src/GTMAIN/` `515` `.c`, `src/GTEND/` `78` `.c`, each with its own internal header `src/BOOT/boot_internal.h`, `src/GTOS/gtos_internal.h`, `src/GTMENU/gtmenu_internal.h`, `src/GTMAIN/gtmain_internal.h`, `src/GTEND/gtend_internal.h`), shared cross-program units (`src/common/` `66` `.c` including the `5` shared `heap_*.c` units, with authoritative headers under `include/` including `include/gt_crt.h`), the deduplicated in-house sound driver (`src/sound/`, `23` `.c` + `8` `.s`), shared startup (`src/start.s` and `src/crt_start.c`), Polyphony mini-CRT (`src/crt/`, `4` `.c` + `5` `.s`), and reconstructed Sony PsyQ Runtime Library modules (`src/lib/`, `46` `.c` + `60` `.s`), totaling `1,359` `.c` files (`1,313` non-library + `46` in `src/lib/`):

1. **Preprocess** C units with `CPPPSX.EXE` (`cygnus-2.7.2-970404 SN32.3.7.0004`) against Runtime Library 4.1 headers (`config/gt/headers.sha256`), defining `VERSION_US` + `VERSION_WEST` for North America, `VERSION_EU` + `VERSION_WEST` + `REGION_PAL` for Europe, or neither for Japan. Reconstructed `src/lib/` units additionally receive their per-archive `SDK_RELEASE` (`370`, `410`, `420`, or `421` — selecting release-specific code such as `src/lib/api/c114.s` and `src/lib/gpu/sys.c`), and Japan's build adds `LIBPAD_PRE42` and `LIBSPU_JP_ID`.
2. **Compile game and mini-CRT C units** with GNU C 2.7.2 (`CC1PSX.EXE`, default baseline `-O1 -fschedule-insns -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char`, plus the `-O2 -mhard-float` zone and minimal exception recipes summarised below). Stage-specific exception: `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`) compiles at `-O2 -G0 -fsigned-char` and assembles with `aspsx-2.67-win32` (divide checks enabled) rather than `gnu-as-2.8.1`.
3. **Assemble compiled game C units and all 24 non-library `.s` code units** with GNU `as` 2.8.1 (`gnu-as-2.8.1`, unpadded sections). This covers the 19 handwritten MIPS code units (2 GTE lens-flare renderers, 8 shared CPU-side SPU voice-driver units in `src/sound/`, 4 mini-CRT string routines, 3 `matrix_shift_left` fallthrough stubs, `src/start.s`, and `src/crt/_exit.s`) and the 5 mixed `libgcc.a` + mini-CRT exit carriers ([assembly.md](assembly.md)).
4. **Compile the 20 in-house sound-driver C code units in `src/sound/`** (paired with `3` shared constant table `.c` units) with SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`), linked across `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`.
5. **Assemble the 11 extracted binary asset/font `.s` wrappers** (`src/BOOT/splash_data.s`, `src/GTEND/gtend_data_3*.s`, `src/GTMAIN/gtmain_fonts.s`, `src/GTMENU/gtmenu_fonts.s`, `src/GTMENU/gtmenu_graphic_west.s`, `src/GTOS/gtos_fonts_*.s`, `src/GTOS/gtos_post_font3_*.s`, `src/GTOS/gtos_title_jp.s`) and `ASMPSX`-syntax SDK assembly units with `ASMPSX.EXE` (`2.42`). `GTEND` credits text (`src/GTEND/gtend_data_0.c`–`gtend_data_5.c`) and all twenty-three structured data tables are compiled ANSI C89 `.c` units.
6. **Build linked Sony Runtime Library modules** from `src/lib/` (`46` `.c` + `60` `.s` units):
   - `4.1` / `4.2` / `4.2-patches` / `3.7` PC C modules compile with `gcc-2.7.2-sony-lib-4x` and assemble with `unix-mips-as-reorder`.
   - Japan's `3.7-unix` ECOFF libraries (`LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`, and Japan `GTEND`'s `LIBGPU`) compile with GNU C 2.6.0 (`gcc-2.6.0-sony-news`) and assemble with Sony NEWS-OS MIPS `as` v2.11 (`newsos-as-2.11`).
   - Stage-specific exception: Japan's `3.7-unix` `LIBCARD.A` (`src/lib/card/card.c`, `init.c`) compiles directly with Sony NEWS-OS MIPS native `cc` v2.11 (`newsos-cc-2.11`, staged under NEWS-OS 4.2.1R) rather than passing through `CPPPSX.EXE` + GCC.
   - Every linked SDK module across all fifteen executables is built from source in `src/lib/` ([Sony Runtime Library Mix](#sony-runtime-library-mix)).
7. **Link** using the patched GNU `ld` 2.9.1 MIPS ECOFF layout hypothesis (`ecoff-align4`, emulation `mipsidtl`) in the order declared by each executable's `.LNK` command file.
8. **Verify the unpacked PS-X EXE** by comparing the linked output bytes against the authenticated unpacked file and checking its SHA-256 against `config/gt/builds.tsv` and [build-identities.md](build-identities.md), and separately **repack** with the `PSLZ` encoder configuration to verify the packed disc file SHA-256.
9. **Verify at runtime** on a headless PlayStation machine against the authenticated retail disc and retail executable.

### Verifying with `build.sh`

In the public repository, `build.sh` drives the build and SHA-256 verification directly from the tables under `config/gt/`:

```sh
sh build.sh --help
```

`sh build.sh --help` prints all required kit roots, optional `PSYQ_ROOTS`/`LIB_DIR`, `GNU_AS`, external library tool command variables, `ORIG_DIR` (for extracted assets), runners (`WIN32_RUNNER`, `CC_RUNNER`), `--build-dir DIR`, `--report DIR`, and optional `[PROGRAM...]` filters (matching program names, executable names, or regional build names). Every tool, SDK header, extracted asset, and linked output is verified by SHA-256; a clean run prints `Verified 15 executable(s) cleanly.` (or `Verified <N> executable(s) cleanly.` for a filtered run) and exits non-zero on any mismatch.

## The tools

All digests match `config/gt/tools.tsv`. Rows marked `not in PC PsyQ kit` with `-` hashes identify reconstruction tool personalities (Sony Unix tools or assembler/compiler configurations not shipped in the Win32 PsyQ kits; staged NEWS-OS MIPS v2.11 binaries themselves carry pinned hashes locally):

| Role | Tool | Version / Personality | Kit / Status | SHA-256 |
| --- | --- | --- | --- | --- |
| Preprocessor (game & 4.x/3.7 PC C units) | `CPPPSX.EXE` | `cygnus-2.7.2-970404 SN32.3.7.0004` | `psyq-4.1` | `2eef12fc06c6f02844e2679d3fb42dab88886b84a1a7ca1fb01cc713c466c78d` |
| Compiler (game & mini-CRT) | `CC1PSX.EXE` | `cygnus-2.7.2-970404 SN32.3.7.0004` | `psyq-4.1` | `17b0d9dc6a80b2aaec90f912bb442321ec8bc5cecaf7071f5bd187e1d6525d49` |
| Assembler (game, mini-CRT & 24 `.s` code units) | `gnu-as-2.8.1` | GNU MIPS `as` 2.8.1 (unpadded sections) | `not in PC PsyQ kit` | `-` |
| Compiler (in-house sound driver) | SGI IDO `cc` | IDO 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) | `ido` | `b4e1567a86ef8bf909ba5cc46052525255c22756fba187d30a6ac04daa12ec4c` |
| Assembler (asset/font `.s` wrappers & SDK `.s`) | `ASMPSX.EXE` | `2.42` | `psyq-4.1` | `48dbf425831d4c7d7086e12ce6ab92c92770ebbea4d2939e0d0f8e8b2abfd74f` |
| GTE macro post-processor (SDK objects using GTE macros) | `DMPSX.EXE` | `3.03` | `psyq-4.1` | `d651d94d7a346d8e723436ce3264a5d3c29f52eb0874e8e4927811c38e8936a9` |
| Assembler (`src/crt/libgcc2.c`) | `aspsx-2.67-win32` | `ASPSX` 2.67 personality | `not in PC PsyQ kit` | `-` |
| Linker (layout hypothesis) | `ld.exe` | GNU `ld` `2.9.1` MIPS ECOFF (`ecoff-align4`) | `gnu-ld-2.9.1-ecoff-align4` | `dde2f1c1c93dae8282eb875c12e8c634e737c0d3f61210656b696969115ab9aa` |
| Compiler (Sony 4.x / 3.7 PC library source) | `gcc-2.7.2-sony-lib-4x` | Sony Unix GCC 2.7.2 personality | `not in PC PsyQ kit` | `-` |
| Assembler (Sony 4.x / 3.7 PC library source) | `unix-mips-as-reorder` | Sony Unix MIPS `as` reorder personality | `not in PC PsyQ kit` | `-` |
| Compiler (Sony `3.7-unix` GCC libs) | `gcc-2.6.0-sony-news` | Sony NEWS-OS GCC 2.6.0 personality | `not in PC PsyQ kit` | `-` |
| Assembler (Sony `3.7-unix` GCC libs) | `newsos-as-2.11` | NEWS-OS MIPS `as` v2.11 (under NEWS-OS 4.2.1R) | `not in PC PsyQ kit` | `-` |
| Compiler (Sony `3.7-unix` `LIBCARD`) | `newsos-cc-2.11` | NEWS-OS MIPS `cc` v2.11 (under NEWS-OS 4.2.1R) | `not in PC PsyQ kit` | `-` |

## Game C Compiler and Per-Unit Recipes

The game's C code and Polyphony's mini-CRT follow a unified **two-zone Unix MIPS `-mhard-float` GNU C 2.7.2 model** (`-G0 -mmips-as -fsigned-char`). `-G0` suppresses all `$gp`-relative small-data references so `.sdata` and `.sbss` stay empty in all fifteen executables, even though the linker still writes a nonzero `gp0 = ceil16(_fbss) + 0x8000` into each PS-X EXE header. Passing `-mhard-float` by default restores FSF Unix MIPS GCC 2.7.2's integer register-budget constants (`n_non_fixed_regs = 60` instead of `CC1PSX.EXE`'s `-msoft-float` `29`, raising `loop.c`'s invariant-hoisting threshold from `29` to `61` and matching `cse.c:2663` `find_best_addr` — affecting integer register allocation only, as the PlayStation CPU has no hardware FPU).

Alongside the default `-O1` scheduled `-mhard-float` baseline and secondary `-O2 -mhard-float` zone, minimal scoped exception recipes cover post-reload-only scheduling, `-fforce-addr`, `-frerun-cse-after-loop`, and `-msoft-float`-sensitive units:

| Recipe | Flags | Observed Role / Mechanism |
| --- | --- | --- |
| **Default (`o1_s_nr_hf`)** | `-O1 -fschedule-insns -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char` | Primary baseline covering the vast majority of `BOOT`, `GTEND`, `GTMENU`, `src/common/`, and non-UI `GTMAIN`/`GTOS` units. |
| **`o2_hf`** | `-O2 -mhard-float -G0 -mmips-as -fsigned-char` | Secondary `-O2` zone covering the UI layer, MDEC decoders, `src/crt_start.c`, mini-CRT (`crt_getcwd.c`, `crt_strlcpy.c`), and remaining `-O2` units (`263` units). |
| **`o1_s2_hf`** | `-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char` | Post-reload scheduling only (`18` units: frustum culling, `clip_poly_*`, `course_block_matrix.c`, `draw_rect_outline.c`, etc.). |
| **`o1_s_nr_hf_fa`** | `-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char` | Minimal `-fforce-addr` exceptions on the `-O1` baseline (`23` units). |
| **`o2_hf_fa`** | `-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char` | Minimal `-fforce-addr` exceptions on the `-O2` zone (`18` `GTMAIN`/`GTOS` units). |
| **`o2_hf_fa_nr`** | `-O2 -mhard-float -fforce-addr -fno-rerun-cse-after-loop -G0 -mmips-as -fsigned-char` | `-O2 -mhard-float -fforce-addr` without post-loop CSE rerun (`5` units). |
| **`o1_sched`** | `-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as` | Remaining `-frerun-cse-after-loop` units (`17` units). |
| **`o1_s_nr_sf`** | `-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char` | Soft-float-sensitive renderers and units awaiting C refactoring off `-msoft-float` (`13` units). |
| **`o2_sf_orig`** | `-O2 -G0 -mmips-as -fsigned-char` | Minimal `-O2` soft-float exceptions (`4` units). |
| **`o1_s_nr_sf_fa`** | `-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as` | Single soft-float `-fforce-addr` exception (`src/GTMENU/load_background_image.c`). |
| **`libgcc2`** | `-O2 -G0 -fsigned-char` (assembled with `aspsx-2.67-win32`, divide checks enabled) | `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`). |

Key byte-deciding compiler, assembler, and hardware-operation habits:
- **Global stores in return delay slots:** Under `-mmips-as`, GNU `as` 2.8.1 expands `sw $v0, sym` into `lui $at, %hi(sym)` before `jr $ra` and places `sw $v0, %lo(sym)($at)` in the return delay slot when `sym` is defined earlier in the same translation unit.
- **Checked integer divides:** Variable `a / b` expands via the assembler `div`/`divu` macro into `bnez` + `break 7` (divide-by-zero) and signed `0x80000000 / -1` overflow guard (`break 6`).
- **Truncating signed fixed-point shifts:** `include/gt_phys_math.h` captures GCC 2.7.2's signed division-by-power-of-two bias (`if (p < 0) p += 4095; p >> 12`).
- **Hardware-operation headers (`include/gte_inline.h`, `include/psx_hw.h`):** C units issue PlayStation COP2/GTE commands (padded `GTE_*()` vs bare `GTE_*_B()` forms), 24-bit ordering-table splices (`GT_ADD_PRIM` / `ADD_PRIM`), live `$31` reads (`PSX_GET_RETURN_ADDRESS`), BIOS `A0:43` selector setup (`PSX_SET_BIOS_CALL_A0_43`), overlapped HI/LO hardware divide/multiply (`MIPS_DIV_START`/`MIPS_MULT`/`MIPS_MFLO`/`MIPS_MFHI`), and unaligned word accessors (`PSX_LOAD_UNALIGNED32*`/`PSX_STORE_UNALIGNED32`/`PSX_LWR`/`PSX_LWL`/`PSX_SWR`/`PSX_SWL`) through these reconstruction headers ([assembly.md](assembly.md#c-with-hardware-operations)).

## SGI IDO C 7.1 Sound Driver

Every executable except `BOOT` links a deduplicated in-house 24-voice SPU sound driver from `src/sound/` inside its own-code region — immediately before Sony's Runtime Library in `GTOS`, `GTMAIN`, and `GTEND`, and ahead of `GTMENU`'s remaining game units (`GTMENU` audio ends at `0x8002F968` JP / `0x800304CC` US / `0x800304E4` EU, whereas Sony's library starts at `0x80040C9C` / `0x80041A3C` / `0x80041A50`). Across the four programs, `src/sound/` holds **23** shared C units (`20` strict ANSI C89 code modules compiled with SGI IDO C 7.1 `-non_shared -G 0 -O2 -mips1 -EL` plus `3` lookup-table C units `voice_pitch_table.c`, `voice_pan_table.c`, and `seq_velocity_table.c`), paired with **8** handwritten CPU-side MIPS assembly voice-driver units (`voice_alloc.s`, `voice_start.s`, `voice_key_off.s`, `voice_release.s`, `voice_set_pitch.s`, `voice_set_priority.s`, `voice_set_reverb.s`, `voice_set_volume.s`; [assembly.md](assembly.md#cpu-side-mips-spu-voice-driver-units)). `GTEND` links the 24-voice core and `"INST"` bank loader without the `"SEQG"` sequencer.

| Program | Japan Span | North America Span | Europe Span |
| --- | --- | --- | --- |
| `GTOS` | `0x8003ACA0`–`0x8003C8F4` | `0x8003BF7C`–`0x8003DC20` | `0x8003C144`–`0x8003DDE8` |
| `GTMENU` | `0x8002DCE8`–`0x8002F968` | `0x8002E7FC`–`0x800304CC` | `0x8002E814`–`0x800304E4` |
| `GTMAIN` | `0x8007CF48`–`0x8007F208` | `0x8007D708`–`0x8007F9C8` | `0x8007D61C`–`0x8007F80C` |
| `GTEND` | `0x8001673C`–`0x8001723C` | `0x80016840`–`0x80017340` | `0x8001683C`–`0x8001733C` |

## Linker Hypothesis: GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`)

The exact 1996–1997 Sony/Cygnus Unix linker binary that linked Gran Turismo is not held. Our build uses a **layout-reproducing hypothesis build**: GNU `ld` 2.9.1 for MIPS ECOFF (GNU `ld` 2.8.1 produces identical loaded images, so neither identifies a unique historic `ld`) with one BFD change (`ecoff-align4`), aligning ECOFF input sections to **4 bytes** instead of stock binutils' 16-byte padding while preserving **16-byte alignment for `COMMON` blocks**. With its built-in `mips.sc` (`mipsidtl`) script, this reproduces:

- The first Sony library boundary without stock binutils' `+4`-byte shift, as well as Europe `GTMAIN`'s non-16-aligned (`12 mod 16`) IDO 7.1 sound start at `0x8007D61C`.
- Library extraction in **first-reference order** (BFD undefined-list walk), not `PSYLINK` archive order.
- `.rdata` and `.data` directly after `.text`, `_fdata = ceil16(.data_start)`, `_fbss = edata`, and header `gp0 = ceil16(_fbss) + 0x8000`.
- Each `COMMON` symbol in the 16-byte-aligned `COMMON` block of the first declaring object, ordered within each block by BFD's 32-bit `unsigned long` symbol hash (4,051 buckets).

### Link Command Files

Ten link command files in `config/gt/` record each executable's exact object and library order (they supply ordering only, not evidence that retail Gran Turismo was linked by `PSYLINK`):

- `BOOT.LNK` (Japan and North America `BOOT`) and `BOOT_EU.LNK` (Europe `BOOT`)
- `GTOS.LNK` (Japan `GTOS`) and `GTOS_US.LNK` (North America and Europe `GTOS`)
- `GTMENU.LNK` (Japan `GTMENU`) and `GTMENU_US.LNK` (North America and Europe `GTMENU`)
- `GTMAIN.LNK` (Japan `GTMAIN`) and `GTMAIN_US.LNK` (North America and Europe `GTMAIN`)
- `GTEND.LNK` (Japan `GTEND`, 3.7 Unix `LIBGPU`) and `GTEND_US.LNK` (North America and Europe `GTEND`, 4.1-q4 `LIBGPU:SYS` + 4.2 `P00`/`P01`)

## Sony Runtime Library Mix

Complete per-build linked-module baseline archive SHA-256 digests live in [build-identities.md](build-identities.md#runtime-library-archives-linked-module-baselines) and `config/gt/libraries.tsv`.

- **Source coverage vs archive containers:** Every linked Sony Runtime Library module across all fifteen executables is reconstructed from source in `src/lib/` (`46` `.c` + `60` `.s` units); no untouched binary member of any Sony archive supplies linked bytes to the verified executables.
  - `LIBPAD` (all 7 modules in `src/lib/libpad/`) and `GTEND`'s `LIBGPU` (`sys_37.c`/`ext_37.c`/`prim_37.c` in Japan; `sys.c`/`ext.c`/`p00.c`/`p01.c` in US/EU) are linked directly as individual `.obj` inputs in the `.LNK` command files.
  - For the remaining archived libraries (`LIBAPI`, `LIBC`, `LIBCARD`, `LIBCD`, `LIBETC`, `LIBGPU`, `LIBGTE`, `LIBPRESS`, `LIBSPU`), the pinned Sony archive acts as the identification baseline and archive container: each member listed in `src/lib/<lib>/<LIB>.LST` is compiled/assembled from source and substituted into the archive in place of the kit's member of the same name. Because every symbol referenced by the fifteen executables resolves to one of those source-built members, no un-replaced archive member is extracted by `ld`.
- **Japan:** `LIBAPI` `4.1`; `LIBC` and `LIBGTE` `3.7`; `LIBCARD`, `LIBCD` (`bios.c,v 1.81`), `LIBETC`, and `LIBPRESS` `3.7-unix` (NEWS-OS ECOFF); `LIBSPU` (built with `LIBSPU_JP_ID`) and `LIBGPU:P00`/`P01` `4.2`; custom 4-entry `LIBGPU:SYS` v1.135 in 4 of 5 EXEs (`GTEND` links 3.7 Unix `SYS` v1.129 with a 64-entry queue); unarchived pre-4.2 `LIBPAD` (`src/lib/libpad/`, seven C modules built with `LIBPAD_PRE42`); `LIBSND:VM_VIB` `3.7` in `src/lib/snd/`.
- **North America & Europe:** Runtime Library `4.2` (`LIBCD` `bios.c,v 1.86`) across every standard library, `4.2-patches` `LIBPAD.LIB` (reconstructed in `src/lib/libpad/`), custom 4-entry `LIBGPU:SYS` across all 5 EXEs (including `GTEND`), and `LIBSND:VM_VIB` `3.7` in `src/lib/snd/`.

## Extracted Binary Content

Forty-nine embedded binary art, credits, texture, and font declarations in `config/gt/assets.tsv` are extracted directly from the reader's own authenticated retail executables (checked by SHA-256) rather than committed to source:

- **`BOOT` (5 assets):** Shared `@(#)GT-ZIP` main splash (`72,496` B), shared US/EU warning splash (`19,876` B), and three regional secondary splashes (`5,612` B JP, `3,644` B US, `5,860` B EU) included by `src/BOOT/splash_data.s`.
- **`GTEND` & shared font/graphics carriers (11 assets):** Five shared US/EU credits graphics and proportional bitmap font blobs (`100,648` B total in `src/GTEND/gtend_data_3.s`) and six Japanese equivalents (`33,724` B total in `src/GTEND/gtend_data_3_jp.s`). `src/GTMAIN/gtmain_fonts.s`, `src/GTOS/gtos_fonts_jp.s`, `src/GTOS/gtos_fonts_us.s`, `src/GTOS/gtos_post_font3_jp.s`, and `src/GTOS/gtos_post_font3_us.s` reuse these same extracted `gtend_font*` and `gtend_credits_gfx*` includes.
- **`GTMAIN` (4 assets):** One 16×16 4bpp TIM license-tier icon (`288` B, `src/GTMAIN/license_menu_draw.c`), one `@(#)GT-ZIP` race HUD/menu panel TIM (`988` B, `src/GTMAIN/gtmain_menu_panel.c`), one `@(#)GT-ZIP` HUD wheel-icon TIM (`132` B, `src/GTMAIN/wheel_icon_tim.c`), and one `@(#)GT-ZIP` smoke-particle texture set (`612` B, `gtmain_smoke_textures`, loaded by `load_smoke_textures` in `src/GTMAIN/tim_image_skip_load.c`).
- **`GTMENU` (13 assets):** Six US/EU and six Japan bitmap font metric/glyph tables and compressed atlases (`src/GTMENU/gtmenu_fonts.s`), plus one US/EU `@(#)GT-ZIP` graphic blob (`1,232` B, `src/GTMENU/gtmenu_graphic_west.s`).
- **`GTOS` Japan (16 assets):** Twelve MDEC 160×160 title background `.BS` tiles and four MDEC 224×40 title button `.BS` tiles (`src/GTOS/gtos_title_jp.s`).

## Headless PlayStation Runtime Verification

Fourteen deterministic side-by-side headless PlayStation runtime scenarios compare rebuilt executables against the authenticated retail executables on their retail discs across **all five Gran Turismo programs** (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`), checking display frames, GPU command digests, CD-ROM read streams, SPU writes, memory-card state, and typed gameplay/handoff witnesses. Child executables (`GTOS`, `GTMENU`, `GTMAIN`) are mounted into the virtual disc through `PSLZ`-packed disc overrides so full multi-executable chains execute rebuilt code end to end. All **14/14** scenarios pass retail determinism and judge equal with zero unimplemented calls, backed by negative controls (EU `BOOT` cut off at 200 frames, wrong-region `GTOS` override, neutral race input, and a 1-bit SPU seed checksum flip) that each fail as intended.

| Scenario | Rebuilt Executable(s) | Disc | Mode | Frames | Verified Path and Witnesses |
| --- | --- | --- | --- | ---: | --- |
| `boot_jp` | `BOOT` (`SCPS_100.45`) | Japan | NTSC 60 Hz | 270 | Boot, `@(#)GT-ZIP` splashes, `GTOS.EXE` preload, `store_gtos_state` checksum (`0 → 0x1702D3AD`), `Exec` handoff into `GTOS.EXE` (`0x8006E648`), `SYSTEM.DAT` read |
| `boot_us` | `BOOT_US` (`SCUS_941.94`) | North America | NTSC 60 Hz | 264 | Boot, US splashes, `GTOS.EXE` preload, `store_gtos_state` checksum (`0 → 0x9A738486`), `Exec` handoff into `GTOS.EXE` (`0x80045E80`), `SYSTEM.DAT` read |
| `boot_eu` | `BOOT_EU` (`SCES_009.84`) | Europe | PAL 50 Hz | 420 | Boot, EU warning screen + PAL splashes, `GTOS.EXE` preload, `store_gtos_state` checksum (`0 → 0xD1745498`), `Exec` handoff into `GTOS.EXE` at **frame 376** (`0x800461C8`), `SYSTEM.DAT` read |
| `gtos_sim_jp` | `BOOT` → `GTOS` | Japan | NTSC 60 Hz | 880 | Rebuilt `GTOS.EXE` unpack & boot, skip opening movie, title cursor `0 → 2` (Simulation), confirm (`0 → 1`), `Exec` handoff into `GTMENU.EXE` (`0x800452EC`), `MENU_RAW.ARC` read |
| `gtos_boot_us` | `BOOT_US` → `GTOS_US` | North America | NTSC 60 Hz | 500 | Rebuilt `GTOS_US` through `PSLZ` unpack, `SYSTEM.DAT` / `STREAM.DAT` / `ARCADE2.DAT` reads, `init auto load.`, and `AUTO LOAD : set slot 1` |
| `gtos_boot_eu` | `BOOT_EU` → `GTOS_EU` | Europe | PAL 50 Hz | 640 | Rebuilt `GTOS_EU` through `PSLZ` unpack, `SYSTEM.DAT` / `STREAM.DAT` / `ARCADE2.DAT` reads, `init auto load.`, and `AUTO LOAD : set slot 1` |
| `gtmenu_browser_jp` | `BOOT` → `GTOS` → `GTMENU` | Japan | NTSC 60 Hz | 1,680 | Rebuilt `GTMENU.EXE` reading `MENU_RAW.ARC` / `MENU_IMG.ARC` and browsing `map.htm` → `home.htm` → `GARAGE.HTM` → `home.htm` → `map.htm` → `TOYOTA.HTM` → `TOYOTA-NEW.HTM` (page IDs `1 → 2 → 110 → 2 → 1 → 50 → 51`) |
| `gtmain_race_jp` | `BOOT` → `GTOS` → `GTMAIN` | Japan | NTSC 60 Hz | 2,080 | Rebuilt `GTMAIN.EXE` (`0x80064334`) reading `COURSE.DAT` / `CAR.DAT`, countdown `1 → 0`, race clock `0 → 100 → 200`, **`482,752` GP0 polygons**, and driven Player 1 throttle + right steering (RPM `600 → 726`, forward speed `0 → 1284`, lateral `vel.y` `0 → 651`, speedometer `0 → 1`, course distance `198,460,020 → 198,460,650`; neutral-input control fails) |
| `gtend_jp` | `GTEND` (`GTEND.EXE`) | Japan | NTSC 60 Hz | 120 | Cold-boot zeroed SPU RAM (`state[+0x6BF4] == 0`), immediate return handoff to `GTOS.EXE` (`0x8006E648`) |
| `gtend_us` | `GTEND_US` (`GTEND.EXE`) | North America | NTSC 60 Hz | 120 | Cold-boot zeroed SPU RAM (`state[+0x6BF4] == 0`), immediate return handoff to `GTOS.EXE` (`0x80045E80`) |
| `gtend_eu` | `GTEND_EU` (`GTEND.EXE`) | Europe | PAL 50 Hz | 100 | Cold-boot zeroed SPU RAM (`state[+0x6BF4] == 0`), immediate return handoff to `GTOS.EXE` (`0x800461C8`) |
| `gtend_warm_jp` | `GTEND` (`GTEND.EXE`) | Japan | NTSC 60 Hz | 630 | Seeded `0xB3C0`-byte JP SPU ending state at `0x2000`: `STREAM.DAT` playback, movie frame decode `1 → 2 → 3`, credits scroll `0 → 2`, `START` fade-out return to `GTOS.EXE` |
| `gtend_warm_us` | `GTEND_US` (`GTEND.EXE`) | North America | NTSC 60 Hz | 600 | Seeded `0xB3C0`-byte Western SPU ending state at `0x2000`: `STREAM.DAT` playback, movie frame decode `1 → 2 → 3`, credits scroll `0 → 2`, `START` fade-out return to `GTOS.EXE` |
| `gtend_warm_eu` | `GTEND_EU` (`GTEND.EXE`) | Europe | PAL 50 Hz | 410 | Seeded `0xB3C0`-byte Western SPU ending state at `0x2000`: PAL `STREAM.DAT` playback, movie frame decode `1 → 2 → 3`, credits scroll `0 → 2`, `START` fade-out return to `GTOS.EXE` |

- **Warm `GTEND` coverage & controls:** Pre-seeding SPU RAM `0x2000` with verified `0xB3C0`-byte regional ending state blocks doubles executed `GTEND` routine coverage from **`190` to `369`** routines compared with cold starts, and a 1-bit checksum flip control confirms that corrupted SPU state falls back cleanly to the immediate `GTOS.EXE` exit.
- **Western `GTOS` auto-load boundary:** During Western startup auto-load (`gtos_boot_us`, `gtos_boot_eu`), `_card_info(0)` waits on the software card event `SwCARD` (`0xF400_0001`), whereas the current headless machine delivers the hardware event `HwCARD` (`0xF000_0011`). Consequently, `gtos_boot_us` and `gtos_boot_eu` verify rebuilt `GTOS_US` and `GTOS_EU` through `PSLZ` unpack, `SYSTEM.DAT` / `STREAM.DAT` / `ARCADE2.DAT` reads, `init auto load.`, and `AUTO LOAD : set slot 1`, while progression past the Western auto-load screen remains bounded by BIOS `SwCARD` delivery in the headless harness.

### Shifted-Code Proof (`BOOT` `splash_update`)

Byte-exact relinking confirms identical bytes at original addresses, but does not by itself prove that a routine remains free of hidden address assumptions when moved. A dedicated shiftability proof on `BOOT` vacated `splash_update`'s original range `[0x8001091C, 0x80010994)` with `0xDEADC0DE` and relocated `splash_update` to `0x8001610C`:

- **Measured result:** **`120/120` identical display frames**, identical display configuration, identical GP0 primitive counts, identical SPU writes, identical memory-card state, identical logical CD reads, and **`0` vacated-range hits** across all 4 positive and negative controls.
- **Real layout dependency uncovered and fixed:** Relocating `splash_update` exposed a split-TU `.data` adjacency dependency where `src/BOOT/splash_draw.c` indexed past its 1-element `k_boot_splash_stage_sentinel` into a 3-element stage table defined in a previously separate `splash_update` translation unit. Unifying both routines and the contiguous 4-element table `k_boot_splash_stage_sentinel[4]` (with `splash_is_done` indexing `(k_boot_splash_stage_sentinel + 1)[g_boot_splash_stage_idx]`) inside `src/BOOT/splash_draw.c` eliminated that cross-TU fragility while preserving byte-exact relinking ([systems/boot-and-chainload.md](systems/boot-and-chainload.md#boot-splash-stage-table-and-shiftability-proof)).
- **Harness-side shifted-plane caveats:** Under code/data relocation, two non-functional observation artifacts remain in the headless comparison plane: (1) the raw GP0 32-bit word stream hash includes unused/ignored low address bits of shifted RAM buffers even when rendered frames and GP0 primitive counts match identically, and (2) `printf` calls that log pointer values print shifted addresses in console output.

## Modern-Compiler Soundness & Portability Audit

Alongside the pinned period toolchain, the C source tree is audited with Clang 20 across seven PS1 source trees (`BOOT`, `GTEND`, `GTOS`, `GTMENU`, `GTMAIN`, `common`, and `sound`) targeting the JP baseline configuration (regional-only Western units are excluded from those trees), plus an LP64 width/layout probe of `GTMAIN` (`ps1-lp64`):

- **Per-unit compilation:** All `1,207 / 1,207` selected PS1 translation units compile individually under Clang 20 (`0` compile errors).
- **Cross-TU & LP64 status (work in progress):** Whole-program `-ast-merge` currently stops on `FileScopeAsm` in the five program trees (for example `src/BOOT/boot_bss.c` and `src/GTMAIN/arcade_car_count.c`), and the audit still reports `136` cross-TU symbol/tag type disagreements across the reported trees; under the `GTMAIN` `ps1-lp64` probe, `463 / 470` units compile (`7` fail in project source).
- **Static dependency classification (`match port`):** Dependency classification (a static header/hazard partition, not verified host execution) categorizes `909 / 1,207` (`75.3%`) selected PS1 units as portable, `53` (`4.4%`) as requiring a narrow hardware/platform seam, and `245` (`20.3%`) as platform-bound.

## The build as facts

The repository holds no retail disc images, executables, Sony SDK archives, or third-party compilers. Every staged input and verified output is recorded as plain tables under `config/gt/`: the ten linker command files (`BOOT.LNK`, `BOOT_EU.LNK`, `GTOS.LNK`, `GTOS_US.LNK`, `GTMENU.LNK`, `GTMENU_US.LNK`, `GTMAIN.LNK`, `GTMAIN_US.LNK`, `GTEND.LNK`, `GTEND_US.LNK`), the executable SHA-256 table (`builds.tsv`), tool hashes (`tools.tsv`), kit header hashes (`headers.sha256`), per-build Runtime Library archive hashes (`libraries.tsv`), extracted binary asset recipes (`assets.tsv`), the standalone verification driver (`build.sh`), and the three committed regional `objdiff` match reports under `config/gt/reports/`.
