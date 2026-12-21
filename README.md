# Turismo

A matching decompilation and disassembly of **Gran Turismo** (*グランツーリスモ*, Polys Entertainment / Sony Computer Entertainment, 1997–1998, PlayStation / PS1) in C and MIPS assembly. One shared source tree builds all three retail releases: Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`), five chain-loaded PlayStation executables each (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`), with every linked Sony PsyQ Runtime Library module reconstructed in C and MIPS assembly in `src/lib/`.

The full documentation is published as a static reference at [virtualonno.github.io/turismo](https://virtualonno.github.io/turismo/).

![Matching progress](https://github.com/virtualonno/turismo/blob/pages/assets/progress.png?raw=true)

![Naming progress](https://github.com/virtualonno/turismo/blob/pages/assets/naming.png?raw=true)

## Builds

Each of the three retail releases ships on one MODE2/2352 disc (`GRAN_TURISMO`) carrying a boot executable (`SCPS_100.45`, `SCUS_941.94`, or `SCES_009.84`) plus `GTOS.EXE`, `GTMENU.EXE`, `GTMAIN.EXE`, and `GTEND.EXE`. Every executable sits on disc packed with `PSLZ` and is matched in its unpacked PS-X EXE form at load address `0x80010000`. As a quick disc-identity check, an unpacked Japanese `GTMAIN.EXE` is 636,928 bytes with SHA-256 `8a7f3a90fa13d1afb4a040d5fdb3c2e49dfb54a507189e17b2f0f6e0d4800c8c` (distinct from the 348,160-byte packed disc file).

| Program | Role | Routines (JP / US / EU) | Size (JP / US / EU) |
| --- | --- | ---: | ---: |
| `BOOT` | Hardware init, splashes, initial handoff to `GTOS` | 380 / 390 / 390 | 142 / 162 / 164 KiB |
| `GTOS` | Shell, Arcade/Sim hub, memory card, movies | 1,059 / 1,089 / 1,090 | 510 / 408 / 410 KiB |
| `GTMENU` | Dealerships, garage, tuning, car and course select | 1,225 / 1,250 / 1,250 | 384 / 440 / 440 KiB |
| `GTMAIN` | Race engine, 3D rendering, physics, AI, replays | 1,702 / 1,717 / 1,717 | 622 / 658 / 656 KiB |
| `GTEND` | Ending sequence, credits, return to `GTOS` | 561 / 531 / 531 | 136 / 204 / 204 KiB |

Complete SHA-256 digests for all three retail discs, all fifteen packed and unpacked executables, and linked Runtime Library baseline archives live in [docs/build-identities.md](docs/build-identities.md) and [config/gt/builds.tsv](config/gt/builds.tsv); pinned kit header hashes live in [config/gt/headers.sha256](config/gt/headers.sha256).

## State

- **Reproduction.** All fifteen unpacked PS-X executables (five programs across Japan, North America, and Europe) link byte for byte from this tree with no prebuilt game or library object files. A small set of `.bss` container units and explicit alignment pads preserves GNU `ld`'s `COMMON` and `.bss` layout ([docs/building.md](docs/building.md)).
- **Source composition.** Game logic, the Polyphony mini-CRT, and the in-house SGI IDO C 7.1 sound driver are written in period 1997 C (GNU89 / PsyQ C for game and mini-CRT units, strict ANSI C89 for `src/sound/`), with no compiled-C `.s` units remaining and no modern-compiler version conditionals in `src/` or `include/`. Nineteen hand-written MIPS assembly units remain in assembly alongside the split hardware headers (`include/gte_inline.h`, `include/psx_intrinsics.h`, pure-MMIO `include/psx_hw.h`) and `include/gt_render.h`; full inventories live in [docs/assembly.md](docs/assembly.md), [docs/kept-constructs.md](docs/kept-constructs.md), and [docs/program-map.md](docs/program-map.md#source-tree-overview).
- **Vendor / runtime libraries.** Every linked Sony PsyQ Runtime Library module across releases 3.7, `3.7-unix` (NEWS-OS ECOFF), 4.1, 4.2, and `4.2-patches`, together with Japan's pre-4.2 `LIBPAD` and the custom 4-entry `LIBGPU:SYS`, is decompiled in `src/lib/` and linked from source ([docs/building.md](docs/building.md#sony-runtime-library-mix)).
- **Non-source inputs.** Forty-nine embedded graphics, credits, texture, and bitmap-font blobs declared in [config/gt/assets.tsv](config/gt/assets.tsv) are extracted from the reader's own retail executables; none are committed ([docs/building.md](docs/building.md#extracted-binary-content)).
- **What matching means here.** A routine or executable matches when the pinned period tools turn this source into the retail bytes. That is a claim about output bytes, not literal recovery of original source text: where the compiler does not uniquely decide a construct, the source is a reconstruction, and descriptive names are chosen here ([docs/names.md](docs/names.md), [docs/kept-constructs.md](docs/kept-constructs.md)).
- **Scope.** Only the fifteen executables are rebuilt; external disc archives (`CAR.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MUSIC.DAT`, `STREAM.DAT`, and related containers) remain on the retail media and are described in [docs/formats.md](docs/formats.md).

## Architecture

Gran Turismo fits a fixed-point racing simulator, a binary-HTML menu engine, and a 24-voice SPU sound driver into 2 MiB of PlayStation main RAM by splitting execution across five self-replacing executables.

- No game loader stays resident across mode switches. Before overwriting `0x80010000`, each executable DMAs a checksummed `0xB3C0`-byte `GtosSpuState` record into SPU audio RAM at `0x2000`, stages the next `PSLZ`-packed executable, and jumps into a 256-byte stack-copied BIOS `A(0x43)` (`Exec`) trampoline (`src/BOOT/cd_load_store.c`, `src/common/exec_image.c`, [docs/systems/boot-and-chainload.md](docs/systems/boot-and-chainload.md)).
- Simulation Mode screens in `GTMENU` are compiled binary HTML pages stored in `MENU_RAW.ARC` (entry 5, indexed by entry 0's newline page-name list; 1,045 JP / 1,043 US and EU names) and dispatched through `g_gtmenu_html_page_table`. `load_menu_page()` (`src/GTMENU/flush_menu_frames.c`) decodes 23 non-text tag opcodes plus inline text (`0x42`), builds `<MAP>`/`<AREA>` hotspots, and glides an interlaced cursor whose background is saved and restored per field via 17 `32×1` `MoveImage` GPU packets ([docs/systems/menus-and-garage.md](docs/systems/menus-and-garage.md)).
- `GTMAIN` steps up to six cars in `Q12`/`Q16` fixed-point math multiplexed over the 1 KiB Scratchpad RAM at `0x1F800000`. `step_car_dynamics()` (`src/GTMAIN/tire_slip_physics.c`) pairs two axle half-steps around a mid-step traction update, parabolic dual-turbo lag, swept four-corner wall probes, and a 1/3 ms NTSC (1 ms PAL) race clock ([docs/systems/vehicle-dynamics.md](docs/systems/vehicle-dynamics.md), [docs/systems/drivetrain-and-wheels.md](docs/systems/drivetrain-and-wheels.md)).
- Course blocks, clipped meshes, mirrors, and cars emit PlayStation GPU ordering-table packets directly through COP2/GTE instructions (`include/gte_inline.h`, [docs/systems/mesh-rendering.md](docs/systems/mesh-rendering.md)). `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` link a deduplicated in-house 24-voice SPU driver from `src/sound/` (23 C units compiled with SGI IDO C 7.1 and 8 hand-written MIPS assembly voice-driver units), while Japan's `3.7-unix` libraries match Sony NEWS-OS MIPS v2.11 ECOFF objects ([docs/systems/sound-driver.md](docs/systems/sound-driver.md), [docs/findings.md](docs/findings.md)).

## The build

No original program files, vendor SDK archives, or third-party compilers are in this repository. The build combines GNU C 2.7.2 and GNU `as` 2.8.1 (game and mini-CRT units), SGI IDO C 7.1 (in-house sound driver), GNU C 2.6.0 / 2.7.2 and Sony NEWS-OS MIPS v2.11 tools staged under NEWS-OS 4.2.1R (Sony Runtime Library modules), `ASMPSX` 2.42 (binary asset wrappers and SDK assembly), and a 4-byte-aligned MIPS ECOFF GNU `ld` 2.9.1 build. Build inputs, per-unit compiler recipes, link command files, and expected digests live under `config/gt/` and are explained in [docs/building.md](docs/building.md) and [docs/build-identities.md](docs/build-identities.md).

### Verifying with `build.sh`

With the pinned period tools, runners (`WIN32_RUNNER` on non-Windows hosts, `CC_RUNNER` for SGI IDO C 7.1, and external library tool commands where required), and your own retail executables:

```sh
sh build.sh --help
```

`sh build.sh --help` lists every kit variable, external tool variable, runner, and program selector (`[PROGRAM...]`). A run that reproduces all fifteen executables ends with `Verified 15 executable(s) cleanly.` (or `Verified <N> executable(s) cleanly.` when verifying a subset); any input or output whose SHA-256 differs stops the script with an error.

`.github/workflows/verify.yml` runs on pushes to `main`/`master` and manual dispatch (skipping on forks) to stage and upload the three committed regional `objdiff` match reports under `config/gt/reports/` (`SCPS_100.45.json`, `SCUS_941.94.json`, `SCES_009.84.json`) exported from verified local builds; it does not compile or relink in CI. The kits and retail executables are not in this repository, so a fork without them builds nothing.

## Layout

| Path | Holds |
| --- | --- |
| `src/` | Shared startup (`start.s`, `crt_start.c`), Polyphony mini-CRT (`src/crt/`), shared cross-program C units (`src/common/`), in-house SPU sound driver (`src/sound/`), and per-program units plus internal headers under `src/BOOT/`, `src/GTOS/`, `src/GTMENU/`, `src/GTMAIN/`, and `src/GTEND/`. |
| `src/lib/` | Decompiled Sony PsyQ Runtime Library modules (`api`, `c2`, `card`, `cd`, `etc`, `gpu`, `gte`, `libpad`, `libsn`, `press`, `snd`, `spu`). |
| `include/` | Shared program headers (`gt_config.h`, `region.h`, `gt_crt.h`, `heap.h`, `gtos_state.h`, `gte_inline.h`, `psx_intrinsics.h`, `psx_hw.h`, `gt_render.h`, `gt_phys_math.h`, `spu_voice.h`, internal library and unit-interface headers) and shared `.inc` fragments. |
| `config/gt/` | Linker command files (`*.LNK`), build, tool, library, and asset tables, header hashes, and committed match reports under `reports/`. |
| `build.sh` | Standalone POSIX verification driver generated from `config/gt/` tables. |
| `docs/` | The reader documents indexed below. |
| `assets/` | Redrawn PC-98 style pixel-art regional covers; live progress and naming images live on the `pages` branch. |

Where regional builds differ, C source tests the `0`/`1` capability predicates in `include/gt_config.h` (`GT_LOCALE_JP`, `GT_LOCALE_US`, `GT_LOCALE_EU`, `GT_LOCALE_WEST`, `GT_VIDEO_PAL`, `GT_VIDEO_NTSC`, `GT_PROG_GTOS`, `GT_PROG_GTEND`), derived from the build defines `VERSION_US`, `VERSION_EU`, and `REGION_PAL` (which the three `ASMPSX` asset wrappers also test directly); Japan (`SCPS-10045`) is the default baseline. Under `src/lib/`, SDK release differences are gated by per-archive `SDK_RELEASE` (370, 410, 420, 421) alongside Japan's `LIBPAD_PRE42` and `LIBSPU_JP_ID` ([docs/building.md](docs/building.md#build-pipeline-overview), [docs/history.md](docs/history.md)).

## Documents

- [Online documentation](https://virtualonno.github.io/turismo/): all reference chapters, subsystem guides, and progress figures rendered as a static document.
- [docs/building.md](docs/building.md): toolchain, per-unit compiler recipes, Runtime Library mix, non-source inputs, and verification.
- [docs/build-identities.md](docs/build-identities.md): complete SHA-256 registry for retail discs, packed and unpacked executables, and Sony library baseline archives.
- [docs/program-map.md](docs/program-map.md): five-program chain, per-build memory maps, and the index of all thirteen subsystem guides.
- [docs/formats.md](docs/formats.md): `PSLZ`, `@(#)GT-ZIP`, `@(#)GT-ARC`, `GtosSpuState`, `CARINF.DAT`, save files, and retail disc containers.
- [docs/names.md](docs/names.md): proven original names, library provenance, comparative demo vocabulary, and descriptive naming conventions.
- [docs/history.md](docs/history.md): verified code, timing, economy, and toolchain differences across Japan, North America, and Europe.
- [docs/kept-constructs.md](docs/kept-constructs.md): C constructs retained because the original's bytes require them.
- [docs/assembly.md](docs/assembly.md): complete inventory and provenance of every assembly unit and hardware-operation header.
- [docs/findings.md](docs/findings.md): measured binary, toolchain, rendering, audio, and gameplay findings.
- [docs/systems/](docs/systems/): thirteen subsystem guides covering the game's architecture, indexed in [docs/program-map.md](docs/program-map.md).

## Licence

Original software: **Gran Turismo** © 1997 Sony Computer Entertainment, developed by Polys Entertainment (later Polyphony Digital). No retail disc images, executables, Sony SDK archives, or compiler binaries are in this repository; the cover images in `assets/` are redrawn PC-98 style pixel art, not scans or downsampled photographs of retail box art.

The material authored here (reconstructed source text, names, comments, documentation, and build configuration) is licensed under both the Viral Public License ([LICENSE-VPL](LICENSE-VPL)) and the Source Seppuku License ([LICENSE-SSL](LICENSE-SSL)). That grant covers only what is authored here; the original software and Sony's PlayStation SDK remain their respective owners'.
