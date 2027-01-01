# Building and verification

Gran Turismo's fifteen unpacked retail executables (five programs across Japan, North America, and Europe) are reproduced by a hybrid Unix/MIPS toolchain combining Unix MIPS GNU C 2.7.2 (reproduced here via codegen-equivalent Win32 `CC1PSX.EXE` from SN Systems' PsyQ 4.1 kit; see [Reconstruction inputs vs historical inference](#reconstruction-inputs-vs-historical-inference)) and GNU `as` 2.8.1, SGI IDO C 7.1 for the in-house sound driver, GNU C 2.6.0 / 2.7.2 and Sony NEWS-OS MIPS compiler/assembler tools v2.11 (staged under NEWS-OS 4.2.1R) for Sony PlayStation Programmer Tool Runtime Library modules, SN Systems `ASMPSX.EXE` 2.42 and `ASPSX.EXE` 2.67, and a 4-byte-aligned MIPS ECOFF GNU `ld` 2.9.1 build. No retail disc images, executables, Sony SDK archives, or third-party compilers are committed to this repository; every staged input and output image is pinned by SHA-256 ([build-identities.md](build-identities.md)).

All fifteen unpacked builds (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` across Japan, North America, and Europe) link byte for byte from source with no prebuilt game or library objects, are certified shiftable across `+0x100` and `+0x1000` section shifts (`15/15`), and pass 22 deterministic lockstep execution scenarios (`24,812` steps across `19/19` disc files). The tree retains 12 synthetic `.bss` container units (`src/common/audio/sound_bss.c`, `src/GTEND/audio/gtend_spu_bss.c`, `src/GTOS/system/gtos_bss_hi.c`, `src/GTMENU/system/gtmenu_bss*.c`, `src/GTMAIN/system/gtmain_bss*.c`) to preserve GNU `ld`'s `COMMON`/`.bss` layout plus two explicit 4-byte `.data` alignment pad words (`s_gtmain_west_pit_records_pad` in `src/GTMAIN/pit/gtmain_west_pit_records.c` and `s_gtmain_license_records_pad` in `src/GTMAIN/ui/gtmain_jp_strings.c`, alongside mini-CRT guard/constructor-list slots in `src/crt/`). Standalone local verification runs through `build.sh` against the SHA-256 digests and build recipes in `config/gt/builds.tsv`, `config/gt/containers.tsv`, `config/gt/tools.tsv`, `config/gt/flags.tsv`, `config/gt/headers.sha256`, `config/gt/libraries.tsv`, and `config/gt/assets.tsv`. CI (`.github/workflows/verify.yml`, triggered on pushes to `main`/`master` and manual dispatch; skipped on forks) stages and uploads the three committed regional `objdiff` match reports under `config/gt/reports/` (`SCPS_100.45.json`, `SCUS_941.94.json`, `SCES_009.84.json`, covering all fifteen executables) exported from verified local builds; it does not compile, relink, or compare executables in CI.

## Reconstruction inputs vs historical inference

Matching a binary fixes the emitted instruction bytes, section offsets, and relocations; it does not by itself identify a unique historic workstation binary or prove that no other period build of the same compiler family could emit identical output. The table below separates what this build uses, what byte-level evidence it reproduces, and what remains an inference:

| Reconstruction input | Observable byte consequence | Historical inference |
| --- | --- | --- |
| `CC1PSX.EXE` (`cygnus-2.7.2-970404 SN32.3.7.0004`) at two-zone `-mhard-float` (`-O1 -fschedule-insns -fschedule-insns2` baseline and `-O2` zone) with `-G0 -mmips-as -fsigned-char` | Matches game and mini-CRT codegen, signed `char` loads, and empty `.sdata`/`.sbss` across all 15 EXEs; `-mhard-float` sets GCC 2.7.2's Unix MIPS integer register budget (`n_non_fixed_regs = 60`, `loop.c` hoisting threshold 61 vs 29, `cse.c:2663` `find_best_addr`) without adding an FPU to the PlayStation. | Consistent with FSF Unix MIPS GNU C 2.7.2 defaults; does not prove Polyphony ran this Win32 `CC1PSX.EXE` binary. |
| `gnu-as-2.8.1-ecoff-align4` (4-byte ECOFF section alignment, reorder mode) | Reproduces branch-delay global store folding (`lui $at` + `sw` in `jr $ra` delay slot), checked integer divides (`break 7` / `break 6`), unpadded game object `.text` sizes, and 4-byte-aligned ECOFF `.rdata`/`.data`/`.bss` section tails without separate `.rdata`/`.data` padding objects. | Reproduces Unix MIPS reorder-mode ECOFF assembler behavior; exact original assembler build is not uniquely identified. |
| SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) | Reproduces the 20 deduplicated strict ANSI C89 sound-driver code units in `src/sound/` (`or`-based moves, C89 register allocation, and 16-byte-padded `.text` objects). | Consistent with an SGI IRIX IDO 7.1 C cross-build of the audio library. |
| GNU C 2.6.0 + NEWS-OS MIPS `as` 2.11 (`vstamp = 0x020b`) and NEWS-OS MIPS `cc` 2.11 (staged under NEWS-OS 4.2.1R) | Reproduces Japan's `3.7-unix` ECOFF libraries (`LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`, JP `GTEND` `LIBGPU`, and `LIBCARD.A`) including NEWS `as` `lui` scheduling and `LIBCARD`'s native `cc` stack frames. | Matches Sony's shipped NEWS-OS `3.7-unix` archives directly (`vstamp = 0x020b` in ECOFF headers). |
| Patched GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`, `mipsidtl`) | Aligns ECOFF input sections to 4 bytes while keeping `COMMON` blocks 16-byte aligned, preserving the first Sony library boundary (avoiding stock binutils' +4-byte shift in JP `BOOT`), Europe `GTMAIN`'s 12 mod 16 sound start, first-reference library extraction, and BFD 32-bit `COMMON` hash order. | Equivalent to GNU `ld` 2.8.1 (both produce identical loaded images), so neither uniquely identifies the 1996–1997 Sony/Cygnus Unix linker binary. |
| Ten `config/gt/*.LNK` command files | Supply the exact per-executable object and archive link order. | Order records only; not evidence that retail Gran Turismo was linked with `PSYLINK`. |

## Build pipeline overview

Every executable is built from its program directory (`src/BOOT/`, `src/GTOS/`, `src/GTMENU/`, `src/GTMAIN/`, `src/GTEND/`, each with its own `*_internal.h`), shared cross-program units (`src/common/`, with shared headers under `include/`), the deduplicated in-house sound driver (`src/sound/`, 23 `.c` + 8 `.s`), shared startup (`src/start.s` and `src/crt_start.c`), Polyphony mini-CRT (`src/crt/`, 13 `.c` + 1 `.s`), and reconstructed Sony PlayStation Programmer Tool Runtime Library modules (`src/lib/`, 46 `.c` + 60 `.s`):

1. Preprocess C units with `CPPPSX.EXE` (`cygnus-2.7.2-970404 SN32.3.7.0004`) against Sony PlayStation Programmer Tool Runtime Library 4.1 headers (`config/gt/headers.sha256`), defining `VERSION_US` + `VERSION_WEST` for North America, `VERSION_EU` + `VERSION_WEST` + `REGION_PAL` for Europe, or neither for Japan (mapped into feature predicates in `include/gt_config.h`). Reconstructed `src/lib/` units also receive their per-archive `SDK_RELEASE` (370, 410, 420, or 421, selecting release-specific code such as `src/lib/api/c114.s` and `src/lib/gpu/sys.c`), and Japan's build adds `LIBPAD_PRE42` and `LIBSPU_JP_ID`.
2. Compile game and mini-CRT C units with codegen-equivalent GNU C 2.7.2 (Win32 `CC1PSX.EXE` from SN Systems' PsyQ 4.1 kit, reproducing Polys Entertainment's Unix MIPS GNU C 2.7.2 baseline `-O1 -fschedule-insns -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char`, plus the `-O2 -mhard-float` zone and scoped exception recipes summarized below). `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`) compiles at `-O2 -G0 -fsigned-char` and assembles with `ASPSX.EXE` 2.67 (`aspsx-2.67-win32`, shipped in `psyq-4.1`, divide checks enabled) instead of `gnu-as-2.8.1-ecoff-align4`.
3. Assemble compiled game C units and all 19 non-library `.s` code units with GNU `as` 2.8.1 MIPS ECOFF (`gnu-as-2.8.1-ecoff-align4`, 4-byte section alignment). This covers all 19 hand-written MIPS code units: 2 GTE lens-flare renderers, 8 shared CPU-side SPU voice-driver units in `src/sound/`, 4 mini-CRT string routines, 3 `matrix_shift_left` fallthrough stubs, `src/start.s`, and `src/crt/_exit.s` (the former mini-CRT exit and constructor/destructor carriers now compile from C under `src/crt/`; [assembly.md](assembly.md)).
4. Compile the 20 in-house sound-driver C code units in `src/sound/` (paired with 3 shared lookup-table `.c` units) with SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`), linked across `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`.
5. Assemble the 11 extracted binary asset/font `.s` wrappers (`src/BOOT/splash/splash_data.s`, `src/GTEND/ending/gtend_data_3*.s`, `src/GTMAIN/font/gtmain_fonts.s`, `src/GTMENU/font/gtmenu_fonts.s`, `src/GTMENU/graphics/gtmenu_graphic_west.s`, `src/GTOS/font/gtos_fonts_*.s`, `src/GTOS/font/gtos_post_font3_*.s`, `src/GTOS/screens/gtos_title_jp.s`) and `ASMPSX`-syntax SDK assembly units with `ASMPSX.EXE` (2.42). `GTEND` credits text and tables (`src/GTEND/ending/credits_layout_build.c` including `gtend_credits_jp.inc`/`gtend_credits_west.inc`, `src/GTEND/ending/gtend_data_0.c`, `src/GTEND/ending/gtend_data_4.c`, `src/GTEND/ending/ending.c`, with pad actuator data folded into `src/GTEND/system/pad_vsync_init.c`) and all twenty-three structured data tables are compiled ANSI C89 `.c` units.
6. Build linked Sony Runtime Library modules from `src/lib/` (46 `.c` + 60 `.s` units):
   - 4.1 / 4.2 / 4.2-patches / 3.7 PC C modules compile with `gcc-2.7.2-sony-lib-4x` and assemble with `unix-mips-as-reorder`.
   - Japan's `3.7-unix` ECOFF libraries (`LIBCD.A`, `LIBETC.A`, `LIBPRESS.A`, and Japan `GTEND`'s `LIBGPU`) compile with GNU C 2.6.0 (`gcc-2.6.0-sony-news`) and assemble with Sony NEWS-OS MIPS `as` v2.11 (`newsos-as-2.11`).
   - Japan's `3.7-unix` `LIBCARD.A` (`src/lib/card/card.c`, `init.c`) compiles directly with Sony NEWS-OS MIPS native `cc` v2.11 (`newsos-cc-2.11`, staged under NEWS-OS 4.2.1R) rather than passing through `CPPPSX.EXE` + GCC.
   - Every linked SDK module across all fifteen executables is built from source in `src/lib/` ([Sony Runtime Library mix](#sony-runtime-library-mix)).
7. Link with patched GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`, emulation `mipsidtl`) in the order declared by each executable's `.LNK` command file.
8. Convert the linked ECOFF to an unpacked PS-X EXE, stamp the two `PSLZ` layout words at header offsets `0x08..0x0F` using the matched `PSLZ` encoder, and verify the unpacked PS-X EXE SHA-256 against `config/gt/builds.tsv` and [build-identities.md](build-identities.md). Separately, running the same `PSLZ` encoder configuration to full packed output reproduces all fifteen packed disc executables byte for byte ([build-identities.md](build-identities.md#packed-executables-on-disc-pslz)).

### Verifying with `build.sh`

In the public repository, `build.sh` drives the build and unpacked PS-X EXE SHA-256 verification directly from the tables under `config/gt/`:

```sh
sh build.sh --help
```

`sh build.sh --help` prints all required kit roots, optional `PSYQ_ROOTS`/`LIB_DIR`, portable host GNU `as`/`ld` discovery variables (`GNU_AS`, `GNU_LD_2_9_1_ECOFF_ALIGN4`), external library tool command variables, `ORIG_DIR` (for extracted assets and optional `PSLZ` stub discovery), `PSLZ_DONOR`, runners (`WIN32_RUNNER`, `CC_RUNNER`), `--build-dir DIR`, `--report DIR`, and optional `[PROGRAM...]` filters (matching program names, executable names, or regional build names). Host GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`) is discovered portably via `PATH` or explicit environment overrides without pinning a single private `ld.exe` binary hash, and can be built from upstream `binutils-2.9.1` via `config/gt/tools/build-gnu-ld-ecoff.sh` and `config/gt/tools/patches/`. After GNU `ld` links each ECOFF binary and converts it to an unpacked PS-X EXE, `build.sh` compiles and runs its zero-dependency ISO C99 helper (`config/gt/build_tool.c`, requiring only a host C compiler, never `rustc`) to compute and stamp the two `PSLZ` header layout words at offsets `0x08..0x0F`, verifies every pinned tool, SDK header, extracted asset, and unpacked PS-X EXE output against `config/gt/builds.tsv`, and — when `PSLZ_DONOR` or `ORIG_DIR` provides a retail `PSLZ` executable — packs and SHA-256-verifies all fifteen packed on-disc `PSLZ` executables against `config/gt/containers.tsv`. A clean full run prints `Verified 15 executable(s) cleanly.` (plus `Verified 15 packed container(s) cleanly.` when a retail `PSLZ` donor is provided) and exits non-zero on any mismatch.

## The tools

Pinned Win32 kit digests match `config/gt/tools.tsv`. Rows marked `not in PC PsyQ kit` with `-` hashes identify reconstruction tool personalities (Sony Unix tools or assembler/compiler configurations not shipped in SN Systems' Win32 PsyQ kits; staged NEWS-OS MIPS v2.11 binaries themselves carry pinned hashes locally):

| Role | Tool | Version / personality | Kit / status | SHA-256 |
| --- | --- | --- | --- | --- |
| Preprocessor (game & 4.x/3.7 PC C units) | `CPPPSX.EXE` | `cygnus-2.7.2-970404 SN32.3.7.0004` | `psyq-4.1` | `2eef12fc06c6f02844e2679d3fb42dab88886b84a1a7ca1fb01cc713c466c78d` |
| Compiler (game & mini-CRT) | `CC1PSX.EXE` | `cygnus-2.7.2-970404 SN32.3.7.0004` | `psyq-4.1` | `17b0d9dc6a80b2aaec90f912bb442321ec8bc5cecaf7071f5bd187e1d6525d49` |
| Assembler (game, mini-CRT & 19 `.s` code units) | `gnu-as-2.8.1-ecoff-align4` | GNU MIPS ECOFF `as` 2.8.1 (4-byte section alignment) | `not in PC PsyQ kit` | `-` |
| Compiler (in-house sound driver) | SGI IDO `cc` | IDO 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) | `ido` | `b4e1567a86ef8bf909ba5cc46052525255c22756fba187d30a6ac04daa12ec4c` |
| Assembler (asset/font `.s` wrappers & SDK `.s`) | `ASMPSX.EXE` | 2.42 | `psyq-4.1` | `48dbf425831d4c7d7086e12ce6ab92c92770ebbea4d2939e0d0f8e8b2abfd74f` |
| GTE macro post-processor (SDK objects using GTE macros) | `DMPSX.EXE` | 3.03 | `psyq-4.1` | `d651d94d7a346d8e723436ce3264a5d3c29f52eb0874e8e4927811c38e8936a9` |
| Assembler (`src/crt/libgcc2.c`) | `ASPSX.EXE` (`aspsx-2.67-win32`) | 2.67 | `psyq-4.1` | `44103a7e64432095d0795e434232aa8deabeade393063f56e00ce0d329382df7` |
| Linker (MIPS ECOFF, 4-byte section align) | `gnu-ld-2.9.1-ecoff-align4` | GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`, built from upstream `binutils-2.9.1` via `config/gt/tools/build-gnu-ld-ecoff.sh`) | host-built (`not in PC PsyQ kit`) | `-` |
| Compiler (Sony 4.x / 3.7 PC library source) | `gcc-2.7.2-sony-lib-4x` | Sony Unix GCC 2.7.2 personality | `not in PC PsyQ kit` | `-` |
| Assembler (Sony 4.x / 3.7 PC library source) | `unix-mips-as-reorder` | Sony Unix MIPS `as` reorder personality | `not in PC PsyQ kit` | `-` |
| Compiler (Sony `3.7-unix` GCC libs) | `gcc-2.6.0-sony-news` | Sony NEWS-OS GCC 2.6.0 personality | `not in PC PsyQ kit` | `-` |
| Assembler (Sony `3.7-unix` GCC libs) | `newsos-as-2.11` | NEWS-OS MIPS `as` v2.11 (under NEWS-OS 4.2.1R) | `not in PC PsyQ kit` | `-` |
| Compiler (Sony `3.7-unix` `LIBCARD`) | `newsos-cc-2.11` | NEWS-OS MIPS `cc` v2.11 (under NEWS-OS 4.2.1R) | `not in PC PsyQ kit` | `-` |

## Game C compiler and per-unit recipes

The game's C code and Polyphony's mini-CRT follow a two-zone Unix MIPS `-mhard-float` GNU C 2.7.2 model (`-G0 -mmips-as -fsigned-char`). `-G0` suppresses all `$gp`-relative small-data references so `.sdata` and `.sbss` stay empty in all fifteen executables, even though the linker still writes a nonzero `gp0 = ceil16(_fbss) + 0x8000` into each PS-X EXE header. Passing `-mhard-float` restores FSF Unix MIPS GCC 2.7.2's integer register-budget constants (`n_non_fixed_regs = 60` instead of `CC1PSX.EXE`'s `-msoft-float` 29, raising `loop.c`'s invariant-hoisting threshold from 29 to 61 and matching `cse.c:2663` `find_best_addr`, affecting integer register allocation only since the PlayStation CPU has no hardware FPU).

Alongside the default `-O1` scheduled `-mhard-float` baseline and secondary `-O2 -mhard-float` zone, scoped exception recipes cover post-reload-only scheduling, `-fforce-addr`, `-frerun-cse-after-loop`, and `-msoft-float`-sensitive units:

| Recipe | Flags | Observed role / mechanism |
| --- | --- | --- |
| Default (`o1_s_nr_hf`) | `-O1 -fschedule-insns -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char` | Primary baseline covering most of `BOOT`, `GTEND`, `GTMENU`, `src/common/`, and non-UI `GTMAIN`/`GTOS` units (including the 3D renderers). |
| `o2_hf` | `-O2 -mhard-float -G0 -mmips-as -fsigned-char` | Secondary `-O2` zone covering the UI layer, MDEC decoders, `src/crt_start.c`, mini-CRT (`crt_getcwd.c`, `crt_strlcpy.c`), and remaining `-O2` units. |
| `o1_s2_hf` | `-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char` | Post-reload scheduling only (frustum culling, `clip_poly_*`, `course_block_matrix.c`, `draw_rect_outline.c`, and related units). |
| `o1_s_nr_hf_fa` | `-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char` | Single `-fforce-addr` exception on the `-O1` baseline. |
| `o2_hf_fa` | `-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char` | Scoped `-fforce-addr` exceptions on the `-O2` zone (`GTMAIN`/`GTOS`). |
| `o2_hf_fa_nr` | `-O2 -mhard-float -fforce-addr -fno-rerun-cse-after-loop -G0 -mmips-as -fsigned-char` | `-O2 -mhard-float -fforce-addr` without post-loop CSE rerun. |
| `o2_hf_nosr_nr` | `-O2 -fno-strength-reduce -fno-rerun-cse-after-loop -mhard-float -G0 -mmips-as -fsigned-char` | Historic GCC 2.7.2 `-fno-strength-reduce` + `-fno-rerun-cse-after-loop` recipe matching the merged `src/GTMAIN/hud/championship_standings_draw.c` unit across JP, US, and EU. |
| `o2_sf_orig` | `-O2 -G0 -mmips-as -fsigned-char` | Scoped `-O2` soft-float exceptions. |
| `crt_exit` / `crt_ctors` / `crt_tail` / `crt_cursor` | `-O2 -mhard-float -G0 -mmips-as -fsigned-char` (`-O00` asflags; `-fno-schedule-insns2` for `ctors.c`; `-membedded-pic` for `text_tail.c`; IDO 7.1 for `sprintf_cursor.c`) | Pure-C mini-CRT exit, global constructors/destructors, and runtime state units under `src/crt/`. |
| `libgcc2` | `-O2 -G0 -fsigned-char` (assembled with `ASPSX.EXE` 2.67 / `aspsx-2.67-win32`, divide checks enabled) | `src/crt/libgcc2.c` (`__negdi2`, `__udivmoddi4`). |

Key byte-deciding compiler, assembler, and hardware-operation habits:

- Global stores in return delay slots: under `-mmips-as`, GNU `as` 2.8.1 expands `sw $v0, sym` into `lui $at, %hi(sym)` before `jr $ra` and places `sw $v0, %lo(sym)($at)` in the return delay slot when `sym` is defined earlier in the same translation unit.
- Checked integer divides: variable `a / b` expands via the assembler `div`/`divu` macro into `bnez` + `break 7` (divide-by-zero) and signed `0x80000000 / -1` overflow guard (`break 6`).
- Truncating signed fixed-point shifts: `include/math/gt_phys_math.h` captures GCC 2.7.2's signed division-by-power-of-two bias (`if (p < 0) p += 4095; p >> 12`).
- Hardware-operation headers (`include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, pure-MMIO `include/hw/psx_hw.h`): C units issue PlayStation COP2/GTE commands (padded `GTE_*` vs bare `GTE_*_B` forms), 24-bit ordering-table splices (`ADD_PRIM` in `include/graphics/gt_render.h`, `PSX_OT_*` in `include/hw/psx_intrinsics.h`), live `$31` reads (`PSX_GET_RETURN_ADDRESS`), BIOS `A0:43` selector setup (`PSX_SET_BIOS_CALL_A0_43`), overlapped HI/LO hardware divide/multiply (`MIPS_DIV_START`/`MIPS_MULT`/`MIPS_MFLO`/`MIPS_MFHI`), and unaligned word accessors (`PSX_LOAD_UNALIGNED32*`/`PSX_STORE_UNALIGNED32`/`PSX_LWR`/`PSX_LWL`/`PSX_SWR`/`PSX_SWL`) through these headers ([assembly.md](assembly.md#c-with-hardware-operations)).

## SGI IDO C 7.1 sound driver

Every executable except `BOOT` links a deduplicated in-house 24-voice SPU sound driver from `src/sound/` inside its own-code region, placed immediately before Sony's Runtime Library in `GTOS`, `GTMAIN`, and `GTEND`, and ahead of `GTMENU`'s remaining game units (`GTMENU` audio ends at `0x8002F968` JP / `0x800304CC` US / `0x800304E4` EU, whereas Sony's library starts at `0x80040C9C` / `0x80041A3C` / `0x80041A50`). Across the four programs, `src/sound/` holds 23 shared C units (20 strict ANSI C89 code modules reconstructed with SGI IDO C 7.1 `-non_shared -G 0 -O2 -mips1 -EL` plus 3 lookup-table C units `voice_pitch_table.c`, `voice_pan_table.c`, and `seq_velocity_table.c`), paired with 8 hand-written CPU-side MIPS assembly voice-driver units (`voice_alloc.s`, `voice_start.s`, `voice_key_off.s`, `voice_release.s`, `voice_set_pitch.s`, `voice_set_priority.s`, `voice_set_reverb.s`, `voice_set_volume.s`; [assembly.md](assembly.md#cpu-side-mips-spu-voice-driver-units)). `GTEND` links the 24-voice core and `"INST"` bank loader without the `"SEQG"` sequencer.

| Program | Japan span | North America span | Europe span |
| --- | --- | --- | --- |
| `GTOS` | `0x8003ACA0`–`0x8003C8F4` | `0x8003BF7C`–`0x8003DC20` | `0x8003C144`–`0x8003DDE8` |
| `GTMENU` | `0x8002DCE8`–`0x8002F968` | `0x8002E7FC`–`0x800304CC` | `0x8002E814`–`0x800304E4` |
| `GTMAIN` | `0x8007CF48`–`0x8007F208` | `0x8007D708`–`0x8007F9C8` | `0x8007D61C`–`0x8007F80C` |
| `GTEND` | `0x8001673C`–`0x8001723C` | `0x80016840`–`0x80017340` | `0x8001683C`–`0x8001733C` |

## Linker: GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`)

The exact 1996–1997 Sony/Cygnus Unix linker binary that linked Gran Turismo is not held. This build uses GNU `ld` 2.9.1 for MIPS ECOFF (GNU `ld` 2.8.1 produces identical loaded images, so neither identifies a unique historic `ld`) with one BFD change (`ecoff-align4`), aligning ECOFF input sections to 4 bytes instead of stock binutils' 16-byte padding while preserving 16-byte alignment for `COMMON` blocks. With its built-in `mips.sc` (`mipsidtl`) script, this reproduces:

- The first Sony library boundary without stock binutils' +4-byte shift, as well as Europe `GTMAIN`'s non-16-aligned (12 mod 16) IDO 7.1 sound start at `0x8007D61C`.
- Library extraction in first-reference order (BFD undefined-list walk), not `PSYLINK` archive order.
- `.rdata` and `.data` directly after `.text`, `_fdata = ceil16(.data_start)`, `_fbss = edata`, and header `gp0 = ceil16(_fbss) + 0x8000`.
- Each `COMMON` symbol in the 16-byte-aligned `COMMON` block of the first declaring object, ordered within each block by BFD's 32-bit `unsigned long` symbol hash (4,051 buckets).

### Link command files

Ten link command files in `config/gt/` record each executable's exact object and library order (they supply ordering only, not evidence that retail Gran Turismo was linked by `PSYLINK`):

- `BOOT.LNK` (Japan and North America `BOOT`) and `BOOT_EU.LNK` (Europe `BOOT`)
- `GTOS.LNK` (Japan `GTOS`) and `GTOS_US.LNK` (North America and Europe `GTOS`)
- `GTMENU.LNK` (Japan `GTMENU`) and `GTMENU_US.LNK` (North America and Europe `GTMENU`)
- `GTMAIN.LNK` (Japan `GTMAIN`) and `GTMAIN_US.LNK` (North America and Europe `GTMAIN`)
- `GTEND.LNK` (Japan `GTEND`, 3.7 Unix `LIBGPU`) and `GTEND_US.LNK` (North America and Europe `GTEND`, 4.1-q4 `LIBGPU:SYS` + 4.2 `P00`/`P01`)

## Sony Runtime Library mix

Complete per-build linked-module baseline archive SHA-256 digests live in [build-identities.md](build-identities.md#runtime-library-archives-linked-module-baselines) and `config/gt/libraries.tsv`.

Every linked Sony Runtime Library module across all fifteen executables is reconstructed from source in `src/lib/` (46 `.c` + 60 `.s` units); no untouched binary member of any Sony archive supplies linked bytes to the verified executables. `LIBPAD` (all 7 modules in `src/lib/libpad/`) and `GTEND`'s `LIBGPU` (`sys_37.c`/`ext_37.c`/`prim_37.c` in Japan; `sys.c`/`ext.c`/`p00.c`/`p01.c` in US/EU) link directly as individual `.obj` inputs in the `.LNK` command files. For the remaining archived libraries (`LIBAPI`, `LIBC`, `LIBCARD`, `LIBCD`, `LIBETC`, `LIBGPU`, `LIBGTE`, `LIBPRESS`, `LIBSPU`), each member listed in `src/lib/<lib>/<LIB>.LST` is compiled or assembled from source and substituted into the archive in place of the kit's member of the same name.

- Japan: `LIBAPI` 4.1; `LIBC` and `LIBGTE` 3.7; `LIBCARD`, `LIBCD` (`bios.c,v 1.81`), `LIBETC`, and `LIBPRESS` `3.7-unix` (NEWS-OS ECOFF); `LIBSPU` (built with `LIBSPU_JP_ID`) and `LIBGPU:P00`/`P01` 4.2; custom 4-entry `LIBGPU:SYS` v1.135 in 4 of 5 EXEs (`GTEND` links 3.7 Unix `SYS` v1.129 with a 64-entry queue); unarchived pre-4.2 `LIBPAD` (`src/lib/libpad/`, seven C modules built with `LIBPAD_PRE42`); `LIBSND:VM_VIB` 3.7 in `src/lib/snd/`.
- North America and Europe: Runtime Library 4.2 (`LIBCD` `bios.c,v 1.86`) across every standard library, `4.2-patches` `LIBPAD.LIB` (reconstructed in `src/lib/libpad/`), custom 4-entry `LIBGPU:SYS` across all 5 EXEs (including `GTEND`), and `LIBSND:VM_VIB` 3.7 in `src/lib/snd/`.

## Extracted binary content

Forty-nine embedded binary art, credits, texture, and font declarations in `config/gt/assets.tsv` are extracted directly from the reader's own retail executables (checked by SHA-256) rather than committed to source:

- `BOOT` (5 assets): shared `@(#)GT-ZIP` main splash (72,496 B), shared US/EU warning splash (19,876 B), and three regional secondary splashes (5,612 B JP, 3,644 B US, 5,860 B EU) included by `src/BOOT/splash/splash_data.s`.
- `GTEND` and shared font/graphics carriers (11 assets): five shared US/EU credits graphics and proportional bitmap font blobs (100,648 B total in `src/GTEND/ending/gtend_data_3.s`) and six Japanese equivalents (33,724 B total in `src/GTEND/ending/gtend_data_3_jp.s`). `src/GTMAIN/font/gtmain_fonts.s`, `src/GTOS/font/gtos_fonts_jp.s`, `src/GTOS/font/gtos_fonts_us.s`, `src/GTOS/font/gtos_post_font3_jp.s`, and `src/GTOS/font/gtos_post_font3_us.s` reuse these same extracted `gtend_font*` and `gtend_credits_gfx*` includes.
- `GTMAIN` (4 assets): one 16×16 4bpp TIM license-tier icon (288 B, `src/GTMAIN/license/license_menu_draw.c`), one `@(#)GT-ZIP` race HUD/menu panel TIM (988 B, `src/GTMAIN/menus/gtmain_menu_panel.c`), one `@(#)GT-ZIP` HUD wheel-icon TIM (132 B, `src/GTMAIN/cars/wheel_icon_tim.c`), and one `@(#)GT-ZIP` smoke-particle texture set (612 B, `gtmain_smoke_textures`, loaded by `load_smoke_textures()` in `src/GTMAIN/render/tim_image_skip_load.c`).
- `GTMENU` (13 assets): six US/EU and six Japan bitmap font metric/glyph tables and compressed atlases (`src/GTMENU/font/gtmenu_fonts.s`), plus one US/EU `@(#)GT-ZIP` graphic blob (1,232 B, `src/GTMENU/graphics/gtmenu_graphic_west.s`).
- `GTOS` Japan (16 assets): twelve MDEC 160×160 title background `.BS` tiles and four MDEC 224×40 title button `.BS` tiles (`src/GTOS/screens/gtos_title_jp.s`).

## Source dialect and declarations

The decompiled C source in `src/` and `include/` is written in period 1997 C against Sony PlayStation Programmer Tool Runtime Library headers (staged from the 4.1 kit): GNU89 C (ANSI C89 plus the GNU C 2.7.2 extensions used by the period toolchain, such as `inline`, `long long`, and statement expressions) for game and mini-CRT units, and strict ANSI C89 for the SGI IDO C 7.1 sound driver. No modern-compiler version conditionals or compatibility macros live in `src/` or `include/`. Shared structs and cross-program interfaces live under `include/` and per-program `*_internal.h` headers, with Sony Runtime Library 3.7 `LIBCD`'s historical `CD_status` `u_char`/`int` declaration pair preserved across `src/lib/cd/sys.c` and `src/lib/cd/bios.c`.

## The build as facts

The repository holds no retail disc images, executables, Sony SDK archives, or third-party compilers. Every staged input and verified output is recorded as plain tables under `config/gt/`: the ten linker command files (`BOOT.LNK`, `BOOT_EU.LNK`, `GTOS.LNK`, `GTOS_US.LNK`, `GTMENU.LNK`, `GTMENU_US.LNK`, `GTMAIN.LNK`, `GTMAIN_US.LNK`, `GTEND.LNK`, `GTEND_US.LNK`), the executable SHA-256 table (`builds.tsv`), packed `PSLZ` disc executable table (`containers.tsv`), tool hashes (`tools.tsv`), per-unit compiler flags (`flags.tsv`), kit header hashes (`headers.sha256`), per-build Runtime Library archive hashes (`libraries.tsv`), extracted binary asset recipes (`assets.tsv`), the zero-dependency ISO C99 build/packer helper (`build_tool.c`), the GNU `ld` 2.9.1 ECOFF build script and patches (`config/gt/tools/build-gnu-ld-ecoff.sh` and `config/gt/tools/patches/`), the standalone verification driver (`build.sh`), and the three committed regional `objdiff` match reports under `config/gt/reports/`.

For deep toolchain forensics (including why `-mhard-float` governs GCC 2.7.2's integer register budget, Europe `GTMAIN`'s `12 mod 16` ECOFF proof, and relocation shiftability witnesses), see [findings/compiler-forensics-and-shiftability.md](findings/compiler-forensics-and-shiftability.md); for the mini-CRT memory map, see [systems/memory-and-mini-crt.md](systems/memory-and-mini-crt.md).
