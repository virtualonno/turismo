# Turismo

A matching decompilation and disassembly of **Gran Turismo** (*グランツーリスモ*, Polys Entertainment / Sony Computer Entertainment, 1997–1998, PlayStation / PS1) in C and MIPS assembly. One shared source tree builds all three retail releases: Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`), five chain-loaded PlayStation executables each (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`, fifteen retail binaries total), with every linked Sony PlayStation Programmer Tool Runtime Library module reconstructed from source in `src/lib/`.

The full monograph — 22 subsystem architecture chapters, binary format plates, 9 investigative dossiers, and build verification appendices — is published as a static reference at [virtualonno.github.io/turismo](https://virtualonno.github.io/turismo/).

![Matching progress](https://github.com/virtualonno/turismo/blob/pages/assets/progress.png?raw=true)

![Naming progress](https://github.com/virtualonno/turismo/blob/pages/assets/naming.png?raw=true)

## Builds

Each of the three retail releases ships on one single-track MODE2/2352 CD-ROM (`GRAN_TURISMO`, with all 22 JP or 26 US/EU files directly in the ISO 9660 root directory — no `GT.VOL` virtual volume) carrying a boot executable (`SCPS_100.45`, `SCUS_941.94`, or `SCES_009.84`) plus `GTOS.EXE`, `GTMENU.EXE`, `GTMAIN.EXE`, and `GTEND.EXE`. Every executable sits on disc packed with Polyphony's self-extracting backward LZ77 wrapper (`PSLZ`) and is matched in its unpacked PS-X EXE form at load address `0x80010000`, while one greedy backward `PSLZ` encoder configuration reproduces all fifteen packed disc files byte for byte. As a quick disc-identity check, an unpacked Japanese `GTMAIN.EXE` is 636,928 bytes with SHA-256 `8a7f3a90fa13d1afb4a040d5fdb3c2e49dfb54a507189e17b2f0f6e0d4800c8c` (distinct from the 348,160-byte packed disc file).

| Release | Serial | Video & languages | ISO executable timestamps | ISO files / `.bin` size | Runtime Library stack |
| --- | --- | --- | --- | ---: | --- |
| Japan | `SCPS-10045` | NTSC 60/30 Hz (JP) | 28 November 1997 | 22 / 544.5 MB | 3.7, `3.7-unix` NEWS-OS ECOFF, 4.1, 4.2, pre-4.2 `LIBPAD`, custom 4-entry `LIBGPU:SYS` (`GTEND` on 3.7 `LIBGPU`) |
| Europe | `SCES-00984` | PAL 50/25 Hz (En/Fr/De/Es/It) | 14 April 1998 | 26 / 690.2 MB | Unified 4.2 + `4.2-patches` `LIBPAD` + custom 4-entry `LIBGPU:SYS` across all 5 EXEs |
| North America | `SCUS-94194` | NTSC 60/30 Hz (En) | 15 April 1998 | 26 / 693.7 MB | Unified 4.2 + `4.2-patches` `LIBPAD` + custom 4-entry `LIBGPU:SYS` across all 5 EXEs |

| Program | Role | Routines (JP / US / EU) | Unpacked size (JP / US / EU) | Packed disc size (JP / US / EU) |
| --- | --- | ---: | ---: | ---: |
| `BOOT` | Hardware init, `@(#)GT-ZIP` splashes, async preload & handoff to `GTOS` | 380 / 390 / 390 | 142 / 162 / 164 KiB | 118 / 138 / 140 KiB |
| `GTOS` | Title screen, Arcade/Sim shell, options, Memory Card, opening movie | 1,059 / 1,089 / 1,090 | 510 / 408 / 410 KiB | 380 / 218 / 220 KiB |
| `GTMENU` | Dealerships, garage, tuning shops, showroom turntable, binary-HTML UI | 1,225 / 1,250 / 1,250 | 384 / 440 / 440 KiB | 216 / 248 / 248 KiB |
| `GTMAIN` | Race engine, COP2/GTE 3D renderer, 5-pass physics, AI, pits, replays | 1,702 / 1,717 / 1,717 | 622 / 658 / 656 KiB | 340 / 338 / 338 KiB |
| `GTEND` | Ending MDEC movie, Root Counter 2 interlaced credits, return to `GTOS` | 561 / 531 / 531 | 136 / 204 / 204 KiB | 80 / 106 / 106 KiB |

Complete SHA-256 digests for all three retail discs, all fifteen packed and unpacked executables, and all linked Sony Runtime Library baseline archives live in [docs/build-identities.md](docs/build-identities.md) and [config/gt/builds.tsv](config/gt/builds.tsv); pinned kit header hashes live in [config/gt/headers.sha256](config/gt/headers.sha256).

## State

- **Byte-exact reproduction.** All fifteen unpacked PS-X executables (five programs across Japan, North America, and Europe; 14,882 / 14,882 exact routines — 9,967 own + 4,915 library, 100.00% of own code, 2,599.3 KiB) link byte for byte from this source tree with no prebuilt game or Sony Runtime Library object files. Twelve `.bss` container units (`src/common/audio/sound_bss.c`, `src/GTEND/audio/gtend_spu_bss.c`, `src/GTOS/system/gtos_bss_hi.c`, `src/GTMENU/system/gtmenu_bss*.c`, `src/GTMAIN/system/gtmain_bss*.c`) and two explicit 4-byte `.data` alignment pad words preserve GNU `ld`'s 4,051-bucket `COMMON` and `.bss` layout ([docs/building.md](docs/building.md)).
- **Relocation shiftability.** All fifteen executables (`15/15`) are certified shiftable across `+0x100` and `+0x1000` section shifts under GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`), proving freedom from hidden cross-unit layout assumptions ([docs/findings/compiler-forensics-and-shiftability.md](docs/findings/compiler-forensics-and-shiftability.md)).
- **Lockstep runtime verification.** Twenty-two deterministic lockstep execution scenarios (`24,812` compared steps across `24,719` declared schedule frames and `19/19` retail disc files) verify rebuilt executables side by side against retail images inside a deterministic PlayStation emulator across all five programs (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, `GTEND`) and all three regions (`japan`, `usa`, and PAL 50 Hz `europe`) ([docs/runtime-verification.md](docs/runtime-verification.md)).
- **Source composition.** Game logic, Polyphony's self-contained mini-CRT (`src/crt/`, `src/common/memory/heap_*.c`), and the deduplicated SGI IDO C 7.1 sound driver (`src/sound/`) are written in period 1997 C (GNU89 C — ANSI C89 plus GNU C 2.7.2 extensions — for game and mini-CRT units, strict ANSI C89 for `src/sound/`), with no compiled-C `.s` units remaining and no modern-compiler version conditionals in `src/` or `include/`. Regional variation uses the orthogonal `0`/`1` predicates in `include/gt_config.h` with zero split-construct `#ifdef`s, alongside zero unnamed routines, structs, or weak placeholder names, zero raw pointer dereferences, and typed domain headers with no ad-hoc cross-file `extern` declarations. Nineteen hand-written MIPS assembly code units remain alongside the hardware-operation headers (`include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, pure-MMIO `include/hw/psx_hw.h`, `include/graphics/gt_render.h`); exhaustive individual trial compilation under the pinned GCC 2.7.2 recipes audited all 202 retained GCC 2.7.2 scheduling and allocation constraint sites (157 empty inline-assembly barriers, 15 bare `do { ... } while (0)` blocks, 18 non-MMIO `volatile` casts, and 12 register pins) with 0/202 removable, plus 3 GCC 2.7.2 `addu` operand-swap integer-offset pointer casts (down from 14 via typed indexing and call-site `static __inline__` helpers). Complete inventories and measured counts live in [docs/assembly.md](docs/assembly.md), [docs/kept-constructs.md](docs/kept-constructs.md), and [docs/program-map.md](docs/program-map.md#source-tree-overview).
- **Vendor / runtime libraries.** Every linked Sony PlayStation Programmer Tool Runtime Library module across releases 3.7, `3.7-unix` (Sony NEWS-OS MIPS v2.11 ECOFF), 4.1, 4.2, and `4.2-patches`, together with Japan's unarchived pre-4.2 `LIBPAD` and the custom 4-entry-queue `LIBGPU:SYS` (`$Id: sys.c,v 1.135`, saving 5,760 B of RAM per executable), is reconstructed from source in `src/lib/` ([docs/building.md](docs/building.md#sony-runtime-library-mix)).
- **Non-source inputs.** Forty-nine embedded graphics, credits, texture, and bitmap-font blobs declared in [config/gt/assets.tsv](config/gt/assets.tsv) are extracted locally from the reader's own retail executables; none are committed ([docs/building.md](docs/building.md#extracted-binary-content)).
- **What matching means here.** A routine or executable matches when the pinned period tools turn this source into the retail bytes. That is a claim about output bytes, not literal recovery of original source text: where the compiler does not uniquely decide a construct, the source is a reconstruction, and descriptive names are chosen here ([docs/names.md](docs/names.md), [docs/kept-constructs.md](docs/kept-constructs.md)).
- **Scope.** Only the fifteen executables are rebuilt; external disc archives (`CAR.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MENU_RAW.ARC`, `CARINF.DAT`, `SOUND.DAT`, `MUSIC.DAT`, `STREAM.DAT`, and companion containers) stay on retail media and are documented in [docs/formats.md](docs/formats.md).

## Source composition and verification

| Dimension | Measured status | Reference |
| --- | --- | --- |
| Byte-exact executables | `15 / 15` unpacked PS-X EXEs (`14,882 / 14,882` exact routines: `9,967` own + `4,915` library) and `15 / 15` `PSLZ`-packed disc files | [docs/build-identities.md](docs/build-identities.md) |
| Relocation shiftability | `15 / 15` executables rebased cleanly at `+0x100` and `+0x1000` under GNU `ld` 2.9.1 (`ecoff-align4`) | [docs/runtime-verification.md](docs/runtime-verification.md) |
| Lockstep runtime execution | `22 / 22` deterministic emulator scenarios equal (`24,812` compared steps, `19 / 19` disc files, `0` unimplemented calls) | [docs/runtime-verification.md](docs/runtime-verification.md) |
| Source & assembly units | `1,100` non-library `.c` + `46` library `.c`; `19` non-library `.s` code units + `11` data wrappers + `60` library `.s` | [docs/program-map.md](docs/program-map.md#source-tree-overview), [docs/assembly.md](docs/assembly.md) |
| Retained GCC 2.7.2 floor | `202` audited sites (`157` empty asm barriers, `15` bare `do { ... } while (0)`, `18` non-MMIO `volatile` casts, `12` register pins; `0/202` removable) + `3` `addu`-order offset casts | [docs/kept-constructs.md](docs/kept-constructs.md) |

## Architecture

Gran Turismo packs a fixed-point vehicle simulator, a five-pass COP2/GTE 3D renderer, a binary-HTML menu engine, a custom MDEC movie player, and a 24-voice SPU sound driver into 2 MiB of PlayStation main RAM and 512 KiB of SPU RAM through five tightly orchestrated layers:

- **Self-replacing five-program chain & SPU-RAM persistence:** No game loader stays resident across mode switches. Before overwriting `0x80010000`, each executable stamps its regional magic (`"GTOS"` JP / `"GTos"` West) and custom 32-bit EDC on `GtosSpuState` (`0xB3C0` B), DMAs it into SPU audio RAM `[0x2000, 0xD3BF]`, stages the next `PSLZ`-packed executable, and jumps into a 256-byte stack-copied BIOS `A(0x43)` (`Exec`) trampoline ([docs/systems/boot-and-chainload.md](docs/systems/boot-and-chainload.md), [docs/systems/memory-and-mini-crt.md](docs/systems/memory-and-mini-crt.md)).
- **Five-pass Scratchpad-multiplexed fixed-point race physics:** `GTMAIN` steps up to six cars in `Q12`/`Q16` SI fixed-point math (`include/math/gt_phys_math.h`), time-multiplexing the 1 KiB Scratchpad (`0x1F800000`) across `PhysScratch`, 4 × `WallProbe` GTE raycasts, 24 × `ContactSample` road queries, `SpadSusp` 6-regime dampers, and `RenderCtx` adaptive quad subdivision. `step_car_dynamics()` pairs two axle half-steps around a mid-step traction refresh with dual-turbo spool lag, slipstream wake geometry, hidden default ABS and 2WD-only TCS, and per-car catch-up timestep warping ([docs/systems/vehicle-dynamics.md](docs/systems/vehicle-dynamics.md), [docs/systems/drivetrain-and-wheels.md](docs/systems/drivetrain-and-wheels.md), [docs/systems/collision-and-surfaces.md](docs/systems/collision-and-surfaces.md), [docs/systems/ai-and-racing-lines.md](docs/systems/ai-and-racing-lines.md)).
- **Five non-standard GTE passes & 24-bit ordering tables:** Direct COP2/GTE sequences (`include/hw/gte_inline.h`, `include/graphics/gt_render.h`) perform 8-corner frustum culling in the Light/Color matrices, view-space car reflection UV generation, hardware 2D wall raycasting (`intersect_course_walls()`), 13-packet hexagonal additive light flares (`draw_course_light_flares.s`), and `LZCS`/`LZCR` dynamic world scaling and MDEC Huffman decoding, feeding 3-instruction `lwl`/`swl` ordering-table splices and a live `110×32` rear-view mirror pass ([docs/systems/gte-and-gpu-pipeline.md](docs/systems/gte-and-gpu-pipeline.md), [docs/systems/mesh-rendering.md](docs/systems/mesh-rendering.md), [docs/systems/camera-and-hud.md](docs/systems/camera-and-hud.md)).
- **Pre-tokenized binary HTML UI & 39-table parts bytecode:** Simulation Mode screens in `GTMENU` are compiled binary HTML pages inside `MENU_RAW.ARC` entry 5 (1,045 JP / 1,043 West page names) dispatched through `g_gtmenu_html_page_table` (651 named rows), with `<MAP>`/`<AREA>` cone-scored navigation and 17 per-field `32×1` `MoveImage` cursor packets; tuning shops apply 39-table `CARINF.DAT` records onto `CarSpec` via packed 32-bit `apply_part_commands()` bytecode ([docs/systems/menus-and-garage.md](docs/systems/menus-and-garage.md), [docs/systems/purchases-and-parts.md](docs/systems/purchases-and-parts.md), [docs/systems/memory-card-and-saves.md](docs/systems/memory-card-and-saves.md)).
- **SGI IDO C 7.1 24-voice sound driver & regional PAL port:** `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` link a deduplicated 24-voice SPU driver from `src/sound/` (23 C units reconstructed with SGI IDO C 7.1 + 8 hand-written MIPS assembly voice routines) supporting lock-free VSync flushing, `"INST"` bank relocation, 16-track `"SEQG"` sequencing, and two-voice `"ENGN"` RPM crossfading, alongside decoupled NTSC `1/3 ms` vs PAL `1 ms` clocks and 6-language nested `MENU_IMG.ARC` packages ([docs/systems/sound-driver.md](docs/systems/sound-driver.md), [docs/systems/engine-sound.md](docs/systems/engine-sound.md), [docs/systems/regional-and-pal-timing.md](docs/systems/regional-and-pal-timing.md)).

## Highlighted findings

| Area | Proven retail behavior | Dossier / source |
| --- | --- | --- |
| Four-toolchain build | Game/mini-CRT on GCC 2.7.2 (`-mhard-float` integer register budget `60`), `src/sound/` on SGI IDO C 7.1 (`12 mod 16` EU link proof), Japan `3.7-unix` on NEWS-OS v2.11 (`vstamp = 0x020b`), 4.x libs on Sony GCC 2.7.2 | [docs/findings/compiler-forensics-and-shiftability.md](docs/findings/compiler-forensics-and-shiftability.md) |
| Regional splits | Western Arcade `1.25×` `START_GTOS` base `dt` scale (which also alters collision momentum), decoupled PAL 50/25 Hz timing & `6/5` Doppler/camera ratios, 6-language nested `MENU_IMG.ARC`, removed Racing Mod weight gate, EU slew-clamp removal | [docs/findings/regional-revisions.md](docs/findings/regional-revisions.md) |
| RNG & progression | Shared `17s + 17` LCG, `RCNT2` vs 4-read `timer_seed_west()`, 22-event prize table, Endurance/max-credit `prize_result_menu()` skips, self-tightening license Gold/Silver leaderboards, 1-in-500 qualifying `interval == 0` trap, 108 B `garage_add_car_entry()` spill on slot 99 | [docs/findings/rng-and-prize-cars.md](docs/findings/rng-and-prize-cars.md) |
| Retail bugs & GTE tricks | Twin negative right-shift bugs (`update_car_audio()`, `camera_update()`), dead `(unsigned char)(buttons & 0x100)` replay-angle branch, 11 KiB RAM-end over-read in `archive_read_header()`, hardware GTE 2D wall raycasting in `intersect_course_walls()`, `voice_alloc` tie-breaker fallthrough | [docs/findings.md](docs/findings.md) |
| GT Hi-Fi 60/50 Hz | Unchanged 320×240p resolution, zero shader `frame_rate_mode` branches, independent Arcade vs. GT unlocks, 33,552 B unused mirror OT RAM, PAL `-32.96 ms/min` Q16 drift, and Western Arcade Hi-Fi `1.25×` physics vs. `1.00×` clock | [docs/findings/gt-hifi-60fps-architecture.md](docs/findings/gt-hifi-60fps-architecture.md) |
| AI & vehicle dynamics | 88-event catch-up inventory (13 pure events, 1 `SPEED_OFFSET`, 0 `SPEED_SCALE`), Mode 0 `22.19%` collision-mass distortion, `-75%` drag/downforce slipstream, OOB `assist_gains[5..6]` into `12805`, and EU-only AT `hold_shift` lock | [docs/findings/ai-catchup-and-vehicle-dynamics.md](docs/findings/ai-catchup-and-vehicle-dynamics.md) |
| Economy & licenses | 600-day used-car cycle (9-day opener, zero mileage), 50%/60% resale, non-commutative `apply_part_commands()` torque truncation, traded `PART_BRAKE_CONTROLLER` omission, `5.7%` octant wall-impact anisotropy, and A-7 dummy car | [docs/findings/used-car-economy-and-license-rules.md](docs/findings/used-car-economy-and-license-rules.md) |
| Saves, replays & hooks | `calc_edc()` 50%-bit-swallowing OR bug (`"GT01"`/`"GT00"` `0xA597` collision), destructive `replay_header_verify_edc()`, zero-margin `8183 + 9 = 8192` RLE replay (`45.47 s` 60 Hz ceiling) + final-frame drop, `force = 0` bypass, and EU BGM clobber bug | [docs/findings/saves-replay-compression-and-hidden-hooks.md](docs/findings/saves-replay-compression-and-hidden-hooks.md) |
| GTE repurposing & flares | `LLM`/`LCM` 4-plane frustum culling, swapped `(lz1, lx1)` `RT`/`LLM` 2D wall raycasting, `GTE_LLV0BK`–`GTE_LLV2BK` reflections, FT4 `|area1 - area2| >= 2048` skew subdivision, 392 B 13-packet `OFX`/`OFY` hexagonal flares, and `H >= 0x183` telephoto LOD promotion | [docs/findings/gte-hardware-repurposing-subdivision-and-flares.md](docs/findings/gte-hardware-repurposing-subdivision-and-flares.md) |
| Binary-HTML UI & archives | 23-opcode binary-HTML VM, 651-row dispatch table defects (duplicate `gtf-special-112.htm`, stack `heap_free` in `<A>`), Q12 `cos²(theta) / dist` cone navigation, 17-packet `32×1` interlaced `MoveImage` cursor, nested 6-language `MENU_IMG.ARC`, and 11 KiB RAM-end wraparound bug | [docs/findings/binary-html-ui-engine-and-menu-archives.md](docs/findings/binary-html-ui-engine-and-menu-archives.md) |

## The build

No original program files, vendor SDK archives, or third-party compilers are committed to this repository. Reproducing all fifteen unpacked executables uses pinned codegen-equivalent reconstruction tools matching Polys Entertainment's 1997 Unix/MIPS build environment: Unix MIPS GNU C 2.7.2 (reproduced via codegen-equivalent Win32 `CC1PSX.EXE` from SN Systems' PsyQ 4.1 kit, not a claim that Polys Entertainment ran the Win32 binary) and GNU `as` 2.8.1 (`ecoff-align4`), SGI IDO C 7.1, GNU C 2.6.0 / 2.7.2 and Sony NEWS-OS MIPS v2.11 tools staged under NEWS-OS 4.2.1R, `ASMPSX` 2.42 / `ASPSX` 2.67, and patched GNU `ld` 2.9.1 MIPS ECOFF (`ecoff-align4`). Build inputs, per-unit compiler recipes, link command files, and expected SHA-256 digests live under `config/gt/` ([docs/building.md](docs/building.md)).

### Verifying with `build.sh`

With the pinned period tools, runners (`WIN32_RUNNER` on non-Windows hosts, `CC_RUNNER` for SGI IDO C 7.1, and external library tool commands where required), and your own retail executables:

```sh
sh build.sh --help
```

`sh build.sh --help` lists every kit variable, host GNU tool variable, external tool variable, runner, and program selector (`[PROGRAM...]`). `build.sh` discovers host-built GNU `as` and GNU `ld` 2.9.1 MIPS ECOFF portably (buildable from upstream `binutils-2.9.1` via `config/gt/tools/build-gnu-ld-ecoff.sh` and `config/gt/tools/patches/` with no fixed private `ld.exe` hash), compiles its zero-dependency ISO C99 helper (`config/gt/build_tool.c`, no `rustc` required) to stamp unpacked PS-X EXE `PSLZ` header words, verifies all fifteen unpacked PS-X EXE SHA-256 digests against `config/gt/builds.tsv`, and — when `PSLZ_DONOR` or `ORIG_DIR` supplies a retail `PSLZ` executable — packs and SHA-256-verifies all fifteen retail disc `PSLZ` executables against `config/gt/containers.tsv` ([docs/build-identities.md](docs/build-identities.md#packed-executables-on-disc-pslz)). A full verification run ends with `Verified 15 executable(s) cleanly.` (plus `Verified 15 packed container(s) cleanly.` when a retail `PSLZ` donor is provided) and exits non-zero on any input or output SHA-256 mismatch.

`.github/workflows/verify.yml` runs on pushes to `main`/`master` and manual dispatch (skipping on forks) to stage and upload the three committed regional `objdiff` match reports under `config/gt/reports/` (`SCPS_100.45.json`, `SCUS_941.94.json`, `SCES_009.84.json`) exported from verified local builds; it does not compile or relink in CI.

## Layout

| Path | Holds |
| --- | --- |
| `src/` | Shared startup (`src/start.s`, `src/crt_start.c`), Polyphony mini-CRT (`src/crt/`, 14 units), 73 shared cross-program C units across 6 domain subfolders (`src/common/`), in-house 24-voice SPU sound driver (`src/sound/`, 31 units), and per-program domain subfolders plus local headers under `src/BOOT/` (5 subdirs, 34 units), `src/GTOS/` (16 subdirs, 277 units), `src/GTMENU/` (13 subdirs, 206 units), `src/GTMAIN/` (24 subdirs, 422 units), and `src/GTEND/` (5 subdirs, 71 units). |
| `src/lib/` | Reconstructed Sony PlayStation Programmer Tool Runtime Library modules across 12 subdirectories (`api`, `c2`, `card`, `cd`, `etc`, `gpu`, `gte`, `libpad`, `libsn`, `press`, `snd`, `spu`; 46 `.c` + 60 `.s` units, 106 total). |
| `include/` | 119 shared `.h` headers (8 root headers — `bss_layout.h`, `gt_config.h`, `gt_crt.h`, `gt_errno.h`, `gt_offsetof.h`, `gt_race_manifests.h`, `gt_ui_manifests.h`, `region.h` — plus 111 headers across 24 domain subdirectories: `audio`, `camera`, `car`, `cd`, `course`, `ending`, `font`, `graphics`, `hw`, `input`, `math`, `memcard`, `menu`, `movie`, `parts`, `physics`, `race`, `render`, `replay`, `screens`, `shop`, `system`, `tuning`, `ui`, alongside `arcade/` holding 1 `.inc`) and 57 shared `.inc` fragments. |
| `config/gt/` | Ten linker command files (`*.LNK`), build, container, tool, flag, library, and asset tables, kit header hashes, the ISO C99 `build_tool.c` helper, `tools/build-gnu-ld-ecoff.sh` + patches, and committed regional match reports under `reports/`. |
| `build.sh` | Standalone POSIX verification driver generated from `config/gt/` tables. |
| `docs/` | Reference chapters, 22 subsystem guides (`docs/systems/`), and 9 deep investigative dossiers (`docs/findings/`). |
| `assets/` | Redrawn PC-98 style pixel-art regional covers; live progress and naming images live on the `pages` branch. |

Where regional builds differ, C source tests the `0`/`1` capability predicates in `include/gt_config.h` (`GT_LOCALE_JP`, `GT_LOCALE_US`, `GT_LOCALE_EU`, `GT_LOCALE_WEST`, `GT_VIDEO_PAL`, `GT_VIDEO_NTSC`, `GT_PROG_GTOS`, `GT_PROG_GTEND`), derived from `VERSION_US`, `VERSION_EU`, and `REGION_PAL` (with Japan `SCPS-10045` as default baseline). Under `src/lib/`, SDK release differences are gated by `SDK_RELEASE` (370, 410, 420, 421) plus `LIBPAD_PRE42` and `LIBSPU_JP_ID` ([docs/systems/regional-and-pal-timing.md](docs/systems/regional-and-pal-timing.md), [docs/history.md](docs/history.md)).

## Documents

### Core reference and investigative dossiers

- [Online documentation](https://virtualonno.github.io/turismo/): complete published monograph with vector diagrams, MathML equations, and progress plates.
- [docs/program-map.md](docs/program-map.md): five-program chain, per-build memory maps across all 15 EXEs, source tree inventory, and subsystem index.
- [docs/findings.md](docs/findings.md): measured binary, toolchain, rendering, audio, gameplay, and retail-bug findings across all 15 executables.
- [docs/findings/regional-revisions.md](docs/findings/regional-revisions.md): deep regional revision dossier (`SCPS-10045` JP vs `SCUS-94194` US vs `SCES-00984` EU).
- [docs/findings/rng-and-prize-cars.md](docs/findings/rng-and-prize-cars.md): PRNG (`17s + 17`), hardware timer seeding, complete 22-event prize-car table, 24 license targets, and used-car forensics.
- [docs/findings/compiler-forensics-and-shiftability.md](docs/findings/compiler-forensics-and-shiftability.md): four-toolchain fingerprints, 4-byte ECOFF linker proof, `PSLZ` encoder forensics, relocation shiftability, and latent UB inventory.
- [docs/findings/gt-hifi-60fps-architecture.md](docs/findings/gt-hifi-60fps-architecture.md): GT Hi-Fi 60/50 Hz architecture, independent unlock paths, six budget cuts, unused mirror OT RAM, PAL Q16 drift, and Western `1.25×` Arcade anomaly.
- [docs/findings/ai-catchup-and-vehicle-dynamics.md](docs/findings/ai-catchup-and-vehicle-dynamics.md): 3-mode AI catch-up and 88-event inventory, collision-mass distortion, 8-zone radar, spin-recovery FSM, slipstream wake, 8-surface table, and nine vehicle dynamics bugs.
- [docs/findings/used-car-economy-and-license-rules.md](docs/findings/used-car-economy-and-license-rules.md): 600-day used-car cycle, resale bonus, 32-bit `apply_part_commands()` bytecode forensics, license test rules, `5.7%` wall-impact anisotropy, and A-7's invisible dummy car.
- [docs/findings/saves-replay-compression-and-hidden-hooks.md](docs/findings/saves-replay-compression-and-hidden-hooks.md): `calc_edc()` non-linear OR collision, 11-state `LIBCARD` FSM, delta-masked RLE replay limits, stripped `force = 0` bypass, EU BGM bug, and uncalled-function inventory.
- [docs/findings/gte-hardware-repurposing-subdivision-and-flares.md](docs/findings/gte-hardware-repurposing-subdivision-and-flares.md): Five non-standard COP2/GTE hardware passes — 4-plane frustum culling, 2D swept wall raycasting, reflection mapping & adaptive scratchpad subdivision, 392 B 13-packet hexagonal lens flares, and telephoto replay LOD promotion plus culling HUD.
- [docs/findings/binary-html-ui-engine-and-menu-archives.md](docs/findings/binary-html-ui-engine-and-menu-archives.md): Binary-HTML bytecode VM, 651-row dispatch table defects, Q12 directional `<AREA>` cone navigation and stall-snap glide, 17-packet interlaced `MoveImage` cursor backing store, nested 6-language `MENU_IMG.ARC`, and 11 KiB RAM-end wraparound bug.
- [docs/history.md](docs/history.md): release chronology, disc/library convergence, and cross-region behavioral deltas.
- [docs/formats.md](docs/formats.md): `PSLZ`, `@(#)GT-ZIP`, `@(#)GT-ARC`, `GtosSpuState`, `SYSTEM.DAT`, `CARINF.DAT`, binary HTML, `STREAM.DAT`, `UsedCarLot`, and Memory Card formats.

### Subsystem architecture guides (`docs/systems/`, 22 chapters)

#### Core runtime, memory, I/O, compression, timing, and input

- [docs/systems/boot-and-chainload.md](docs/systems/boot-and-chainload.md): `0x80010000` startup, `GtosSpuState` SPU-RAM persistence, and 256 B stack-trampoline `Exec` handoffs.
- [docs/systems/memory-and-mini-crt.md](docs/systems/memory-and-mini-crt.md): 2 MiB main-RAM map, strict best-fit `HeapBlock` allocator, constructors/destructors, and 1 KiB Scratchpad multiplexing.
- [docs/systems/disc-and-streaming.md](docs/systems/disc-and-streaming.md): interrupt-driven ISO 9660 directory walks, `@(#)GT-ARC` streaming, CD-XA `MUSIC.DAT`, and `STREAM.DAT` movies.
- [docs/systems/compression-and-volume-layout.md](docs/systems/compression-and-volume-layout.md): shared LZ77 grammar across `PSLZ`, `@(#)GT-ZIP`, and 32 KiB stack-ring LZSS, plus retail disc layouts.
- [docs/systems/regional-and-pal-timing.md](docs/systems/regional-and-pal-timing.md): `gt_config.h` orthogonal predicates, decoupled PAL 50/25 Hz timing, `6/5` scaling, and territory unit splits.
- [docs/systems/input-and-controller.md](docs/systems/input-and-controller.md): pre-4.2 JP vs `4.2-patches` `LIBPAD`, 8-slot multitap polling, neGcon synthesis, DualShock actuators, and auto-repeat.

#### Audio synthesis and race sound mixing

- [docs/systems/sound-driver.md](docs/systems/sound-driver.md): deduplicated SGI IDO C 7.1 24-voice SPU driver, lock-free VSync flushing, `"INST"` relocation, and `"SEQG"` sequencer.
- [docs/systems/engine-sound.md](docs/systems/engine-sound.md): `"ENGN"` sample banks, two-voice equal-power RPM crossfading, five-layer race mixing, and Doppler scaling.

#### Race engine, physics, AI, and 3D rendering (`GTMAIN`)

- [docs/systems/gte-and-gpu-pipeline.md](docs/systems/gte-and-gpu-pipeline.md): five non-standard GTE passes, 3-instruction `lwl`/`swl` OT splices, `OtNode` priorities, and 4-entry `LIBGPU:SYS`.
- [docs/systems/mesh-rendering.md](docs/systems/mesh-rendering.md): course visibility masks, adaptive quad subdivision, car LODs and reflection mapping, light flares, and Kanji glyph caching.
- [docs/systems/camera-and-hud.md](docs/systems/camera-and-hud.md): driver/intro/orbit/trackside cameras, live `110×32` rear-view mirror, procedural tachometer, thermal tire bars, and HUD banners.
- [docs/systems/vehicle-dynamics.md](docs/systems/vehicle-dynamics.md): Scratchpad-multiplexed 5-pass fixed-point physics, two-half-step axles, aerodynamics, 6-regime dampers, and tire wear.
- [docs/systems/drivetrain-and-wheels.md](docs/systems/drivetrain-and-wheels.md): tire-radius geometry, torque curves, dual-turbo spool lag, AWD splits, hidden ABS/TCS, and gearbox rules.
- [docs/systems/collision-and-surfaces.md](docs/systems/collision-and-surfaces.md): COP2/GTE 2D wall raycasting (`intersect_course_walls()`), car-to-car impulses, push-out, and 8-material surface tables.
- [docs/systems/course-and-pits.md](docs/systems/course-and-pits.md): `TrackNode` sectors, continuous `Q16` lap distance, analytical lines, and lap-seam-safe pit-stop state machine.
- [docs/systems/ai-and-racing-lines.md](docs/systems/ai-and-racing-lines.md): lookahead sampling, banked-corner braking, 8-zone proximity radar, spin recovery, and 3-mode catch-up warping.
- [docs/systems/race-flow-and-replay.md](docs/systems/race-flow-and-replay.md): seven race modes, 1/3 ms NTSC vs 1 ms PAL clocks, license abort rules, and delta-masked RLE replay streams.

#### Shell, dealerships, Memory Card, progression, and ending (`GTOS`, `GTMENU`, `GTEND`)

- [docs/systems/menus-and-garage.md](docs/systems/menus-and-garage.md): `GTOS` shell flow, binary HTML page parser, `<AREA>` hit testing, interlaced `MoveImage` cursor, and 3D showroom turntable.
- [docs/systems/purchases-and-parts.md](docs/systems/purchases-and-parts.md): yen-scale economy, 20 `CARINF.DAT` tuning categories, `apply_part_commands()` bytecode, and on-screen naming keyboards.
- [docs/systems/memory-card-and-saves.md](docs/systems/memory-card-and-saves.md): 11-state asynchronous `bu%d%d:%s` BIOS/`LIBCARD` FSM, 1-based garage packing, custom 32-bit EDC, and `SettingData` compaction.
- [docs/systems/arcade-and-simulation-progression.md](docs/systems/arcade-and-simulation-progression.md): 8×3 Arcade unlock matrix (`gtend.exe` & GT Hi-Fi gates), 24 license tests, 22-event championship table, and 600-day used-car cycle.
- [docs/systems/ending-and-video.md](docs/systems/ending-and-video.md): `GTEND` cold-boot guard, Root Counter 2 interlaced draws, deferred-sector CD/MDEC arbitration, and regional credits pacing.

### Build, verification, and provenance appendices

- [docs/building.md](docs/building.md): toolchain, per-unit compiler recipes, Sony Runtime Library mix, extracted assets, and `build.sh` verification.
- [docs/runtime-verification.md](docs/runtime-verification.md): 22-scenario deterministic PlayStation emulator lockstep proof (`24,812` steps), uniform-origin relocation shiftability (`15/15`), and explicit verification boundaries.
- [docs/build-identities.md](docs/build-identities.md): complete SHA-256 registry for retail discs, packed and unpacked executables, and Runtime Library archives.
- [docs/assembly.md](docs/assembly.md): complete inventory and register-contract provenance of every assembly unit and hardware-operation header.
- [docs/kept-constructs.md](docs/kept-constructs.md): C constructs and compiler constraints retained because the retail bytes require them.
- [docs/names.md](docs/names.md): proven original names, library provenance, comparative demo vocabulary, and descriptive naming conventions.

## Licence

Original software: **Gran Turismo** © 1997 Sony Computer Entertainment, developed by Polys Entertainment (later Polyphony Digital). No retail disc images, executables, Sony SDK archives, or compiler binaries are in this repository; the cover images in `assets/` are redrawn PC-98 style pixel art, not scans or downsampled photographs of retail box art.

The material authored here (reconstructed source text, names, comments, documentation, and build configuration) is licensed under both the Viral Public License ([LICENSE-VPL](LICENSE-VPL)) and the Source Seppuku License ([LICENSE-SSL](LICENSE-SSL)). That grant covers only what is authored here; the original software and Sony's PlayStation SDK remain their respective owners'.
