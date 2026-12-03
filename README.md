# Turismo

A matching decompilation of **Gran Turismo** (Polys Entertainment / Sony Computer Entertainment, 1997–1998, PlayStation) in C and MIPS assembly. One shared source tree targets the three authenticated retail releases — Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`), five chain-loaded PlayStation executables each (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`) — with every linked Sony PsyQ Runtime Library module decompiled in `src/lib/`.

![Matching progress](https://github.com/virtualonno/turismo/blob/pages/assets/progress.png?raw=true)

![Naming progress](https://github.com/virtualonno/turismo/blob/pages/assets/naming.png?raw=true)

## Builds

The three authenticated retail builds targeted here each ship on one MODE2/2352 disc (`GRAN_TURISMO`) carrying a boot executable (`SCPS_100.45`, `SCUS_941.94`, or `SCES_009.84`) plus `GTOS.EXE`, `GTMENU.EXE`, `GTMAIN.EXE`, and `GTEND.EXE`. Every executable is stored on disc packed with `PSLZ` and matched in its unpacked PS-X EXE form at load address `0x80010000`. For a quick disc-identity check before reading further, an unpacked Japanese `GTMAIN.EXE` must be `636,928` bytes with SHA-256 `8a7f3a90fa13d1afb4a040d5fdb3c2e49dfb54a507189e17b2f0f6e0d4800c8c` (distinct from the `348,160`-byte packed disc file).

| Program | Role | Routines (JP / US / EU) | Size (JP / US / EU) |
| --- | --- | ---: | ---: |
| `BOOT` | Hardware init, splashes, initial handoff to `GTOS` | 380 / 390 / 390 | 142 / 162 / 164 KiB |
| `GTOS` | Shell, Arcade/Sim hub, memory card, movies | 1,059 / 1,089 / 1,090 | 510 / 408 / 410 KiB |
| `GTMENU` | Dealerships, garage, tuning, car and course select | 1,225 / 1,250 / 1,250 | 384 / 440 / 440 KiB |
| `GTMAIN` | Race engine, 3D rendering, physics, AI, replays | 1,702 / 1,717 / 1,717 | 622 / 658 / 656 KiB |
| `GTEND` | Ending sequence, credits, return to `GTOS` | 561 / 531 / 531 | 136 / 204 / 204 KiB |

Complete SHA-256 digests for all three retail discs, all fifteen packed and unpacked executables, and linked Runtime Library baseline archives are recorded in [docs/build-identities.md](docs/build-identities.md) and [config/gt/builds.tsv](config/gt/builds.tsv); pinned kit header hashes are recorded in [config/gt/headers.sha256](config/gt/headers.sha256).

## State

- **Reproduction.** All fifteen unpacked PS-X executables (`4,927` JP + `4,977` US + `4,978` EU = `14,882` routine instances across the five programs) relink byte for byte (`0` differing bytes) from this tree. Fourteen deterministic headless PlayStation runtime scenarios compare rebuilt executables side by side against the retail discs across all five programs — `BOOT` (JP/US/EU, with EU PAL completing its warning screen and handoff at frame 376 of 420), rebuilt `GTOS` (JP Simulation select plus US/EU boot and auto-load entry), `GTMENU` (JP tokenized browser navigation), `GTMAIN` (JP 3D Arcade race with `482,752` GP0 polygons and driven player physics), and cold plus SPU-seeded warm `GTEND` (JP/US/EU movie decode, credits scroll, and return) — alongside a relocated `BOOT` `splash_update` shiftability proof; Western `GTOS` progression past auto-load remains gated on BIOS `_card_info(0)` `SwCARD` event delivery in the headless machine ([docs/building.md](docs/building.md#headless-playstation-runtime-verification)).
- **Source composition.** Game logic, the Polyphony mini-CRT, and the in-house SGI IDO sound driver are decompiled to C (`1,313` non-library `.c` units — `1,359` including `src/lib/`: `42` `BOOT`, `330` `GTOS`, `254` `GTMENU`, `515` `GTMAIN`, `78` `GTEND`, `66` `src/common/`, `23` `src/sound/`, `4` `src/crt/`, and `src/crt_start.c` — with zero compiled-C `.s` units remaining). Nineteen handwritten MIPS assembly units (2 GTE lens-flare renderers, 8 shared CPU-side SPU voice-driver units in `src/sound/`, 4 mini-CRT string routines, 3 `matrix_shift_left` negative-shift fallthrough entries, `src/start.s`, and `src/crt/_exit.s`) and 5 mixed prebuilt `libgcc.a` + mini-CRT exit carriers (`24` non-library `.s` code units total) remain in assembly ([docs/assembly.md](docs/assembly.md)), alongside hardware-operation headers (`include/gte_inline.h`, `include/psx_hw.h`, `include/gt_render.h`).
- **Modern-compiler audit.** All `1,207 / 1,207` selected PS1 C units across the seven active source trees (`BOOT`, `GTEND`, `GTOS`, `GTMENU`, `GTMAIN`, `common`, and `sound`, targeting the JP baseline configuration; regional-only Western units are excluded from those trees) compile individually under Clang 20 with `0` compile errors. Cross-TU verification remains work in progress: whole-program `-ast-merge` currently stops on `FileScopeAsm` in the five program trees and static analysis reports `136` cross-TU symbol/tag type disagreements across the reported trees; under the `GTMAIN` `ps1-lp64` probe, `463 / 470` units compile (`7` fail in project source). Static dependency classification (`match port` — dependency-based, not verified host execution) classifies `909` PS1 units as portable, `53` as needing a narrow seam, and `245` as platform-bound ([docs/building.md](docs/building.md#modern-compiler-soundness--portability-audit)).
- **Vendor / runtime libraries.** Every linked Sony PsyQ Runtime Library module (`46` `.c` + `60` `.s` units across releases `3.7`, `3.7-unix`, `4.1`, `4.2`, and `4.2-patches`, plus Japan's pre-4.2 `LIBPAD` and custom 4-entry `LIBGPU:SYS`) is decompiled in `src/lib/` and linked from source ([docs/building.md](docs/building.md#sony-runtime-library-mix)).
- **Non-source inputs.** Forty-nine embedded graphics, credits, texture, and bitmap-font blobs declared in [config/gt/assets.tsv](config/gt/assets.tsv) (`11` `.data`-only `.s` wrappers plus `4` C includes) are extracted from the reader's own authenticated retail executables; none are committed ([docs/building.md](docs/building.md#extracted-binary-content)).
- **What matching means here.** A routine or executable matches when the pinned period tools turn this source into the retail bytes. That is a claim about output bytes, not original source text: where the compiler does not uniquely decide a construct, the source is a reconstruction, and descriptive names are chosen here ([docs/names.md](docs/names.md), [docs/kept-constructs.md](docs/kept-constructs.md)).
- **Scope.** Only the fifteen executables are rebuilt; external disc archives (`CAR.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MUSIC.DAT`, `STREAM.DAT`, and related containers) remain on the retail media and are described in [docs/formats.md](docs/formats.md).

## Architectural Highlights

Gran Turismo fits a multi-mode racing simulator, a binary-HTML menu engine, and a custom 24-voice sound driver into 2 MiB of PlayStation RAM by splitting execution across five self-replacing executables. Three concrete reading routes through the matched source:

- **How a mode change survives overwriting RAM:** No game loader stays resident across mode switches; each program DMAs a checksummed `0xB3C0`-byte `GtosSpuState` block into SPU RAM at `0x2000`, stages the next `PSLZ`-packed executable, and overwrites `0x80010000` via a 256-byte stack-copied BIOS `A(0x43)` `Exec` trampoline (`src/BOOT/cd_load_store.c`, [docs/systems/boot-and-chainload.md](docs/systems/boot-and-chainload.md)).
- **How a page name becomes a menu:** `GTMENU` resolves page filenames against `MENU_RAW.ARC`'s newline catalog (`1,045` JP / `1,043` US / `1,043` EU distinct retail names; `651` named dispatch rows plus terminator in `g_gtmenu_html_page_table`), unpacks binary HTML bytecode — 23 explicit non-text tag cases (including skip-byte `0x34`), plus inline text `0x42` and a default 1-byte node path — and hit-tests `<MAP>`/`<AREA>` hotspots under an interlaced VRAM cursor (`src/GTMENU/flush_menu_frames.c`, [docs/systems/menus-and-garage.md](docs/systems/menus-and-garage.md)).
- **From a wheel contact to the next tick:** `GTMAIN` runs an array-of-cars multi-pass `Q12`/`Q16` fixed-point physics loop over Scratchpad RAM (`0x1F800000`) — combining two axle half-steps with a mid-step force update, parabolic twin-turbo lag, swept corner wall probes, and a drift-free `1/3 ms` NTSC (`1 ms` PAL) race clock (`step_car_dynamics` in `src/GTMAIN/tire_slip_physics.c`, [docs/systems/vehicle-dynamics.md](docs/systems/vehicle-dynamics.md)).
- **Direct COP2/GTE rendering & 24-voice IDO 7.1 sound driver:** Road blocks, clipped meshes, mirrors, and cars emit ordering-table packets directly through COP2/GTE commands ([docs/systems/mesh-rendering.md](docs/systems/mesh-rendering.md)), while `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` link a deduplicated in-house 24-voice SPU driver built from `src/sound/` (`23` shared C units — `20` SGI IDO C 7.1 code modules plus `3` lookup tables — and `8` handwritten MIPS assembly voice-driver units) alongside Japan's NEWS-OS MIPS v2.11 `3.7-unix` ECOFF libraries ([docs/systems/sound-driver.md](docs/systems/sound-driver.md), [docs/findings.md](docs/findings.md)).

## The build

No original program files, vendor SDK archives, or third-party compilers are in this repository. The reconstruction combines GNU C 2.7.2 and GNU `as` 2.8.1 (game and mini-CRT C/assembly), SGI IDO C 7.1 (in-house sound driver), GNU C 2.6.0 / 2.7.2 and Sony NEWS-OS MIPS compiler/assembler tools v2.11 staged under NEWS-OS 4.2.1R (Sony Runtime Library modules), `ASMPSX` 2.42 (binary asset wrappers and SDK assembly), and a 4-byte-aligned MIPS ECOFF GNU `ld` 2.9.1 layout hypothesis. Build inputs, per-unit compiler recipes, link command files, and expected digests are stated under `config/gt/` and explained in [docs/building.md](docs/building.md) and [docs/build-identities.md](docs/build-identities.md).

### Verifying with `build.sh`

With the pinned period tools, runners (`WIN32_RUNNER` on non-Windows hosts, `CC_RUNNER` for SGI IDO C 7.1, and external library tool commands where required), and your own authenticated retail executables:

```sh
sh build.sh --help
```

`sh build.sh --help` lists every kit variable, external tool variable, runner, and program selector (`[PROGRAM...]`). A run that reproduces all fifteen executables ends with `Verified 15 executable(s) cleanly.` (or `Verified <N> executable(s) cleanly.` when verifying a subset); any input or output whose SHA-256 differs stops the script with an error.

`.github/workflows/verify.yml` runs on pushes to `main`/`master` and manual dispatch (skipping on forks) to stage and upload the three committed regional `objdiff` match reports under `config/gt/reports/` (`SCPS_100.45.json`, `SCUS_941.94.json`, `SCES_009.84.json`) exported from verified local builds; it does not compile or relink in CI. The kits and the retail executables are not in this repository; a fork without them builds nothing.

## Layout

| Path | Holds |
| --- | --- |
| `src/` | Shared startup (`start.s`, `crt_start.c`), Polyphony mini-CRT (`src/crt/`, `4` `.c` + `5` `.s`), shared cross-program C units (`src/common/`, `66` `.c` files including the `5` shared `heap_*.c` units), deduplicated in-house sound driver (`src/sound/`, `23` `.c` + `8` `.s`), and per-program C/assembly units plus internal headers under `src/BOOT/` (`42` `.c`, `boot_internal.h`), `src/GTOS/` (`330` `.c`, `gtos_internal.h`), `src/GTMENU/` (`254` `.c`, `gtmenu_internal.h`), `src/GTMAIN/` (`515` `.c`, `gtmain_internal.h`), and `src/GTEND/` (`78` `.c`, `gtend_internal.h`). |
| `src/lib/` | Decompiled Sony PsyQ Runtime Library modules (`46` `.c` + `60` `.s` units). |
| `include/` | Shared program headers (`88` `.h` files including `gt_crt.h`, `heap.h`, `region.h`, `gtos_state.h`, `gte_inline.h`, `psx_hw.h`, `gt_render.h`, `gt_phys_math.h`, `spu_voice.h`, and internal library headers). |
| `config/gt/` | Linker command files (`*.LNK`), build/tool/library/asset tables, header hashes, and committed match reports under `reports/`. |
| `build.sh` | Standalone POSIX verification driver generated from `config/gt/` tables. |
| `docs/` | The reader documents indexed below. |
| `assets/` | Reduced regional box-art thumbnails; live progress and naming images live on the `pages` branch. |

Where the regional builds differ, the source uses `#ifdef VERSION_US` (North America), `#ifdef VERSION_EU` / `#ifdef REGION_PAL` (Europe / PAL 50 Hz), and `#ifdef VERSION_WEST` (shared North America & Europe); Japan (`SCPS-10045`) is the unguarded baseline. Under `src/lib/`, SDK release differences are gated by per-archive `SDK_RELEASE` (`370`, `410`, `420`, `421`) alongside Japan's two build-level library defines `LIBPAD_PRE42` and `LIBSPU_JP_ID` ([docs/building.md](docs/building.md#build-pipeline-overview), [docs/history.md](docs/history.md)).

## Documents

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

Original software: **Gran Turismo** © 1997 Sony Computer Entertainment, developed by Polys Entertainment (later Polyphony Digital). No retail disc images, executables, Sony SDK archives, or compiler binaries are in this repository; the covers in `assets/` are reduced box-art thumbnails.

The material authored here — reconstructed source text, names, comments, documentation, and build configuration — is licensed under both the Viral Public License ([LICENSE-VPL](LICENSE-VPL)) and the Source Seppuku License ([LICENSE-SSL](LICENSE-SSL)). That grant covers only what is authored here; the original software and Sony's PlayStation SDK remain their respective owners'.
