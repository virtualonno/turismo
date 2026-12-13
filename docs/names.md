# Names

Gran Turismo's fifteen retail executables are stripped PlayStation binaries that carry no symbol table for the game's own code or data. Every identifier in this repository falls into one of three evidence tiers — illustrated side by side by an archive export (`PadInitDirect`), a comparative developer diagnostic string (`"gtosExit ... EDC"`), and a descriptive behavioral name (`store_gtos_state`):

![Naming progress](https://github.com/virtualonno/turismo/blob/pages/assets/naming.png?raw=true)

1. **Sony Runtime Library names,** preserved directly from Sony's linked-module baseline archives (`3.7`, `3.7-unix` NEWS-OS ECOFF, `4.1`, `4.2`, and `4.2-patches`) and official kit headers (`DRAWENV`, `POLY_FT4`, `CdlModeStream`, `SpuWrite`, `PadInitDirect`, and static library symbols such as `Result`, `Com`, `dma_callbacks`).
2. **Evidence-backed strings and comparative developer vocabulary:**
   - *Embedded in the retail executables:* Literal ASCII tags (`"@(#)GT-ZIP"`, `"@(#)GTENV"`, `"PSLZ"`), integer state mnemonics (`0x47544F53` `"GTOS"` / `0x47546F73` `"GTos"`, little-endian bytes `53 4F 54 47` / `73 6F 54 47`), file names (`"gtos.exe"`, `"gtmenu.exe"`, `"gtmain.exe"`, `"gtend.exe"`, `"system.dat"`), expanded `CARINF.DAT` `@(#)` table tags (`SPEC`, `ADJUST`, `BALANCE`, etc.; [formats.md](formats.md#car--parts-database-carinfdat)), and Sony library `$Id:` strings (`sys.c,v 1.135`, `bios.c,v 1.81` in JP / `bios.c,v 1.86` in US & EU, `intr.c,v 1.74` / `1.76`).
   - *Comparative pre-release demo diagnostics (comparison specimens, not matched builds):* Cited strictly as *(build, executable, address, literal, retail counterpart)* — a diagnostic `printf` noun establishes developer domain vocabulary without proving an exact retail linker symbol:
     - **Taikenban `GTMENU` (`0x8004F90C`):** prints `"HeapBlock ... prev ... next ... size ... flag"` → retail `include/heap.h` models the identical four-word allocator header as `HeapBlk` (`prev`, `next`, `size`, `flags`, bit `0` marking in-use).
     - **August 1997 Test Drive demo:** prints `"gtosInit"` / `"gtosExit ... EDC"` → retail `GtosSpuState` SPU-RAM handoff and 32-bit EDC checks (`src/BOOT/cd_load_store.c`, `src/GTEND/credits_layout_build.c`).
     - **Taikenban demo:** prints `"LOAD-SECURE"` → retail unkeyed EDC integrity verification on save/state records (`src/GTOS/game_data_pack.c`).
     - Conversely, diagnostic strings like `"CarPickupRandom"` or an unreferenced `"done(__load())"` in a demo never prove which exact retail linker symbol or caller carried that spelling.
3. **Descriptive names chosen here.** Routines, globals, and structures understood from their implementation carry descriptive behavioral names (such as `store_gtos_state`) without claiming to be Polyphony Digital's original spelling. The naming progress page tracks every counted game routine and data symbol across the fifteen executables (using program suffixes where executables share a common link namespace); that metric does not imply that every alias, translation-unit-local view struct, or metadata record is individually named or domain-proven, and existing matching objects (especially hashed `COMMON` symbols) are never renamed purely for aesthetics.

## Linker Order and `COMMON` Symbols

Unlike SN Systems' `PSYLINK` (whose 512-bucket additive hash directly constrains global names), Gran Turismo's binaries follow GNU `ld`'s MIPS ECOFF layout:

- Each uninitialized global (`COMMON`) is placed in the 16-byte-aligned `COMMON` block of the first object file that declares it.
- Within a single object file's `COMMON` block, symbols are emitted in the walk order of BFD's 32-bit `unsigned long` hash table (4,051 buckets).

Across all fifteen relinked executables, every `COMMON` symbol lies at its exact original address (for example `BOOT`: `51`/`40`/`40` exact; `GTEND`: `75`/`64`/`64` exact). Where a common's placement depends on the BFD hash bucket rather than source declaration order alone, no original author spelling is invented to explain it; any retained placeholder or ordering constraint is recorded explicitly rather than disguised as an author name.

## Runtime Library Provenance

Modules under `src/lib/` take their exported and static symbol names from the exact Sony archive release each build links ([build-identities.md](build-identities.md#runtime-library-archives-linked-module-baselines)):

- **North America & Europe:** Runtime Library `4.2` (`LIBCD` `bios.c,v 1.86`) plus `4.2-patches` `LIBPAD.LIB` (and `3.7` `LIBSND:VM_VIB` in `GTEND`).
- **Japan:** Runtime Library `3.7` (`LIBC`, `LIBGTE`, `GTEND` `LIBSND:VM_VIB`), `3.7-unix` NEWS-OS ECOFF (`LIBCARD`, `LIBCD` `bios.c,v 1.81`, `LIBETC`, `LIBPRESS`), `4.1` (`LIBAPI`), and `4.2` (`LIBSPU`, `LIBGPU:P00`/`P01`).
- **Unarchived library exceptions:** Japan's pre-4.2 `LIBPAD` (`src/lib/libpad/`) and the custom 4-entry-queue `LIBGPU:SYS` (`src/lib/gpu/sys.c`, `$Id: sys.c,v 1.135 1997/09/02 13:37:26 noda Exp $`) keep Sony's public API spellings and static names from the adjacent `4.1`/`4.2` library objects; internal helper names or types absent from kit headers are descriptive.

## Conventions of the Descriptive Names

Descriptive names across the tree follow four rules:

- **Records and headers:** `PascalCase` structs reflecting the game's domain (`GtosSpuState`, `RaceCtrl`, `CourseLineTbl`, `MenuList`, `MenuCommand`, `OtPool`, `MemoryCardState`, `TextureSprite`); shared headers live in `include/` and program-local headers beside their units under `src/<PROGRAM>/`.
- **Constants and macros:** `UPPER_SNAKE_CASE` (`GTOS_STATE_MAGIC`, `GTOS_STATE_FRAME_RATE`, `GTE_RTPT`, `GT_ADD_PRIM`, `ADD_PRIM`, `FMUL`, plus the `PSX_*` and `MIPS_*` hardware-operation macros in `include/psx_hw.h` and `include/gte_inline.h`, which are reconstruction macro names rather than claims to original spellings).
- **No speculative domain jargon:** Unknown struct fields keep offset names (`unk_2b`, `f6bc`, `pad_04`) until callers prove their meaning. External archive containers whose interior schemas are not yet documented field by field remain identified by their ISO 9660 filenames and verified magic tags.
- **Single-tree regional consistency:** A routine present across Japan, North America, and Europe keeps one name across all three builds even when its virtual address shifts between regions.
