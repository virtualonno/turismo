# Formats

Every format described here is verified directly from matched source code, headers, and the three authenticated retail disc images across Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`). Sections are grouped by what a reader has in hand: packed executables (`PSLZ`), tagged in-memory compressed assets (`@(#)GT-ZIP`), persistent SPU state (`GtosSpuState`), CD-ROM files and `@(#)GT-ARC` archives (`SYSTEM.DAT`, `CARINF.DAT`, `MENU_RAW.ARC`/`MENU_IMG.ARC`, `CAR.DAT`, `COURSE.DAT`), streamed video/audio sectors (`STREAM.DAT`, `MUSIC.DAT`), and Memory Card saves/replays. There is no retail `GT.VOL` in any of these three disc manifests.

## Self-Extracting Executable Wrapper (`PSLZ`)

All 15 retail executables on disc are PS-X EXEs (`0x800`-byte header + body) wrapped in an in-place backward LZ77 self-extractor. Decoding all fifteen staged disc files reproduces the fifteen matched unpacked images byte for byte (retaining the already-in-place prefix when the backward source and destination pointers meet); our encoder configuration also repacks all fifteen to their retail disc SHA-256 digests ([findings.md](findings.md#self-extracting-pslz-executable-packer)).

### Layout in the Packed Executable

| Region | Offset / Location | Size | Contents |
| --- | --- | --- | --- |
| PS-X EXE header | File `0x000`–`0x7FF` | `0x800` B | `pc0` points to the decompression stub; `t_addr = 0x80010000`; `t_size` covers compressed body + descriptor + stub **including** 2,048-byte sector rounding; `d_addr` names the end of that rounded loaded body and `d_size` gives the trailing zero-padding byte count (for example, JP `BOOT`: `t_addr = 0x80010000`, `t_size = 0x1D000`, `d_addr = 0x8002D000`, `d_size = 0x3B8`, with the stub ending at `0x8002CAD8 + 0x170 = 0x8002CC48` exclusive and `0x3B8` bytes of padding to `0x8002D000`). |
| Compressed body | `0x80010000`..`packed_last` | Variable | Backward LZ77 stream (descriptor word 3 points at the last actual stream byte before 4-byte word padding). |
| `PSLZ` descriptor | `pc0 - 0x1C` | `0x1C` B (7 words) | Header read by the stub (layout below). |
| Unpacker stub | `pc0` | `0x170` B (92 words) | 2 words loading descriptor pointer (`lui $a0` / `ori $a0`) + 90 fixed MIPS I words. |

### Seven-Word `PSLZ` Descriptor (Little-Endian)

Verified from retail `SCPS_100.45` (`pc0 = 0x8002CAD8`, descriptor at `0x8002CABC`):

| Word | Offset (from descriptor) | Field | Example (`SCPS_100.45`) |
| ---: | ---: | --- | --- |
| 0 | `+0x00` | Literal ASCII `"PSLZ"` (`50 53 4C 5A`) | `0x5A4C5350` |
| 1 | `+0x04` | Unpacked last byte address | `0x80032FFF` |
| 2 | `+0x08` | Unpacked body size (`t_size`) | `0x00023000` |
| 3 | `+0x0C` | Packed stream last actual byte address (before word padding) | `0x8002CAB9` |
| 4 | `+0x10` | Relocation target for descriptor + stub (unpacked end) | `0x80033000` |
| 5 | `+0x14` | Bytes copied for descriptor + stub | `0x0000018C` |
| 6 | `+0x18` | Unpacked entry point (`pc0`) | `0x80010000` |

### Stream Encoding (Backward LZ77)

The stub copies itself (`0x18C` bytes) to the unpacked end (`word 4`), then reads backward from `word 3` while writing backward from `word 1` until `src >= dst` (retaining the untouched in-place prefix below `dst`):
- **Flag byte:** Controls up to 8 tokens, LSB first (`bit == 0` -> literal byte; `bit == 1` -> back-reference match).
- **Literal (`0`):** Copy 1 byte downward.
- **Match (`1`):**
  - Byte 0: `length = byte0 + 3` (`3..258` bytes).
  - Byte 1: if `(byte1 & 0x80) == 0`, `distance = (byte1 & 0x7F) + 1` (`1..128`); otherwise read Byte 2 and form `distance = (((byte1 & 0x7F) << 8) | byte2) + 1` (`1..32,768`).
  - Copy `length` bytes downward from `dst + distance` into `dst`.
- After decompression finishes, the stub flushes caches via BIOS `A(0x44)` (`FlushCache`) and jumps to `word 6` (`0x80010000`).

## Compressed Asset Header (`@(#)GT-ZIP`)

Embedded boot splash images (`src/BOOT/splash_data.s`) and in-memory compressed assets use Polyphony's forward LZ77 container, read by `src/common/gtzip_unpack.c` (`include/common_gtzip_unpack.inl`) and decompressed by `src/common/gtzip_decompress.c` (`include/common_gtzip_decompress.inl`, using unaligned word accessors from `include/psx_hw.h`).

### Header (16 Bytes)

Verified from extracted asset `boot_splash_main` (linked at symbol `k_boot_splash_main_gtzip`, `0x8001DD98` in Japan `SCPS_100.45`):

| Offset (from header) | Size | Field | Example (`boot_splash_main`) |
| ---: | ---: | --- | --- |
| `+0x00` | 12 B | Magic string (NUL-padded) | `"@(#)GT-ZIP\0\0"` |
| `+0x0C` | 4 B | Uncompressed byte length (little-endian `u32`) | `0x00025840` (`153,664` B) |
| `+0x10` | var | Forward LZ77 bitstream | Payload passed to `src/common/gtzip_decompress.c` (`include/common_gtzip_decompress.inl`) |

### Forward LZ77 Stream (`src/common/gtzip_decompress.c`, `include/common_gtzip_decompress.inl`)

Uses the forward mirror of `PSLZ`'s token encoding:
- **Flag byte:** 8 tokens, LSB first (`0` = literal, `1` = match).
- **Match:** `len = byte0 + 3`; `dist = (byte1 & 0x7F) + 1` if bit 7 of `byte1` is clear, else `(((byte1 & 0x7F) << 8) | byte2) + 1`. Copies forward from `dst - dist`, using an unaligned 4-byte `lwr`/`lwl` + `swr`/`swl` fast loop when `dist >= 4` and `len >= 4`, falling back to a byte loop for short distances/tails.
- **Reader contract (`src/common/gtzip_decompress.c` / `include/common_gtzip_decompress.inl`):** Bounds output to the caller's length and expects well-formed compressed input and in-range backward distances against already-written output; it is not a defensive parser for untrusted streams.

### Streaming Ring-Buffer LZSS (`src/GTEND/cd_lzss_decompress.c`, `src/GTMENU/cd_read_lz_stream.c`)

Compressed `@(#)GT-ARC` entries use the same forward LZ77 token format without a `@(#)GT-ZIP` header (sizes come from the archive directory). The streaming decoder buffers **16 × 2,048 bytes (`32 KiB`) of compressed input** in a stack ring (`unsigned char ring[16][2048]`), starting at sector `offset >> 11` and intra-sector byte `offset & 0x7FF`, while previously written bytes in destination RAM supply the LZ77 match history.

## Persistent Cross-Executable State (`GtosSpuState`)

Declared in `include/gtos_state.h` and transferred across every executable transition via PlayStation SPU RAM across byte addresses **`[0x2000, 0xD3BF]` inclusive** (`0xB3C0` = `46,016` bytes on all three builds; `src/BOOT/store_state.c`, `src/GTEND/gtos_state_load.c`, `src/GTEND/gtos_state_save.c`). All offsets below are measured from the base of the `GtosSpuState` record:

| Offset (JP) | Offset (US / EU) | Size | Field |
| --- | --- | ---: | --- |
| `+0x0000` | `+0x0000` | `4` B | `magic` (little-endian `u32` integer mnemonic): `0x47544F53` (`"GTOS"`, LE bytes `53 4F 54 47`) in Japan; `0x47546F73` (`"GTos"`, LE bytes `73 6F 54 47`) in North America and Europe — stored as an integer constant, unlike literal on-disc ASCII `"PSLZ"`. |
| `+0x0004` | `+0x0004` | `0xB390` B (JP) / `0xB394` B (US/EU) | `data`: game progress, garage, records, options, and handoff state (elapsed seconds word at record `+0x0040` = payload `+0x3C`, ending trigger byte at record `+0x6BF4`, player controller blocks `bindings[0]`/`bindings[1]` initialized in `src/BOOT/main.c`). |
| `+0xB394` | `+0xB398` | `4` B | `checksum`: 32-bit EDC computed over half-open byte range **`[0, offsetof(checksum))`** (`0xB394` B JP / `0xB398` B US & EU; `src/BOOT/state_checksum.c`). |
| `+0xB398` | `+0xB39C` | `0x28` B (JP) / `0x24` B (US/EU) | `pad`: trailing bytes transferred to and from SPU RAM to round the DMA to `0xB3C0` bytes; not covered by the EDC and not required by the loader to be zero. |

On load (`src/GTEND/gtos_state_load.c`), if either `state->magic != GTOS_STATE_MAGIC` or `state->checksum != expected`, the loader zeroes all `0xB3C0` bytes **and immediately reinstates `state->magic = GTOS_STATE_MAGIC`**.

### Shared 32-Bit EDC Recurrence (`src/BOOT/state_checksum.c`)

`GtosSpuState`, Memory Card game saves, car settings (`SettingData`), and replay headers share one deterministic 32-bit corruption check (`state_checksum` / `calc_edc` / `compute_edc_checksum`), seeded with `sum = 0xAAAA` and `crc = 0x3770`:

```c
for (i = 0; i < size; i++) {
    unsigned int b = data[i];
    sum += b;
    sum ^= b << 8;
    for (j = 0; j < 8; j++) {
        crc <<= 1;
        if (crc & 0x10000)
            crc ^= 0x11021;
        crc |= (b >> 7) & 1;
        b <<= 1;
    }
}
return (crc & 0xffff) | (sum << 16);
```

Note the exact bit recurrence: each step shifts `crc` left, conditionally XORs polynomial `0x11021` on carry out of bit 16, and then ORs the next data bit into bit 0 — so a generic library CRC-CCITT preset does not match without implementing this recurrence verbatim.

## Custom MDEC Bitstream Frame (`src/GTEND/mdec_decode_bitstream.c`)

`GTEND` decodes custom video frames into PlayStation MDEC RLE blocks using the GTE's `LZCS`/`LZCR` leading-zero count hardware registers (`mtc2 $30`, `mfc2 $31`):
- **Header (10 bytes, 5 `u16`s):**
  - `in_hdr[0..1]`: copied verbatim to `out[0..1]` (`out[0] << 2` gives the output byte budget padded with `0xFE00` end-of-block words).
  - `in_hdr[2..3]`: frame width and height in pixels; macroblock count is `((w + 15) >> 4) * ((h + 15) >> 4) * 6` (six 8×8 blocks per 16×16 macroblock).
  - `in_hdr[4]`: compressed byte length of the split DC coefficient buffer immediately following at `in_hdr + 5`.
- **DC stream:** Decompressed via forward LZ77 (`src/GTEND/lzss_decompress.c`) into a stack buffer (`blocks * 2` bytes) stored planar as `blocks` high bytes followed by `blocks` low bytes.
- **AC stream:** Variable-length Huffman/escape codes following the DC payload, decoded using GTE `LZCS` into a 64-word-per-leading-zero lookup table, emitting `0xFE00` EOB markers and 16-bit escaped coefficients when `lz == 5`.

## The files

All three retail discs are single-track MODE2/2352 CD-ROMs with root volume ID `GRAN_TURISMO` and all files placed in the root directory (22 JP / 26 US / 26 EU files, no subdirectories). For Mode 2 XA tracks, keep sector layers separate: each physical sector is `2,352` bytes, `2,336` bytes remain after the 16-byte sync/address/mode header, an `8`-byte duplicated XA subheader follows, and user data is **`2,048` bytes in Form 1** (video/data sectors, submode bit `0x20` clear) or **`2,324` bytes in Form 2** (XA audio sectors, submode bit `0x20` set).

| File | Japan Size | USA Size | Europe Size | Role / Format Notes |
| --- | ---: | ---: | ---: | --- |
| `SYSTEM.CNF` | `68` B | `68` B | `68` B | PlayStation boot descriptor (`BOOT`, `TCB=4`, `EVENT=10`, `STACK=801fff00`). |
| `SCPS_100.45` / `SCUS_941.94` / `SCES_009.84` | `120,832` B | `141,312` B | `143,360` B | Packed `PSLZ` boot executable (`BOOT`). |
| `GTOS.EXE` | `389,120` B | `223,232` B | `225,280` B | Packed `PSLZ` system shell (`GTOS`). |
| `GTMENU.EXE` | `221,184` B | `253,952` B | `253,952` B | Packed `PSLZ` menus & dealerships (`GTMENU`). |
| `GTMAIN.EXE` | `348,160` B | `346,112` B | `346,112` B | Packed `PSLZ` race engine (`GTMAIN`). |
| `GTEND.EXE` | `81,920` B | `108,544` B | `108,544` B | Packed `PSLZ` ending & credits (`GTEND`). |
| `SYSTEM.DAT` | `14,568` B | `14,768` B | `14,832` B | `@(#)GTENV` system configuration / directory table. |
| `REPLAY.DAT` | `122,880` B | `122,880` B | `120,848` B | Built-in attract/demo replay data. |
| `CAR.DAT` | `16,046,080` B | `16,379,904` B | `16,379,904` B | Simulation car models, textures, and parameters. |
| `CARCADE.DAT` | `911,360` B | `919,552` B | `919,552` B | Arcade mode car data (identical SHA-256 on USA & Europe). |
| `CARINF.DAT` | `136,839` B | `135,319` B | `135,382` B | Bare forward-LZ77 compressed car and tuning database (39 tables expanded). |
| `COURSE.DAT` | `23,998,464` B | `23,969,792` B | `23,969,792` B | Race course geometry, textures, and track tables (identical SHA-256 on USA & Europe). |
| `BG.DAT` | `204,800` B | `204,800` B | `204,800` B | Sky/background assets (byte-identical across all 3 regions). |
| `GAMEMENU.DAT` | `281,247` B | `281,247` B | `281,247` B | In-game menu assets (byte-identical across all 3 regions). |
| `PITMENU.DAT` | `52,304` B | `42,165` B | `42,165` B | Pit-stop menu graphics (identical SHA-256 on USA & Europe). |
| `ARCADE.DAT` | `183,906` B | `241,272` B | `241,136` B | Arcade mode UI assets. |
| `ARCADE2.DAT` | `132,080` B | `197,658` B | `197,655` B | Secondary arcade UI assets. |
| `MENU_IMG.ARC` | `25,069,888` B | `121,237,504` B | `121,239,552` B | Menu image archive: flat `1,148`-member `@(#)GT-ARC` in JP; `6` nested `@(#)GT-ARC` sub-archives (`1,043` members each) in US & EU. |
| `MENU_RAW.ARC` | `521,584` B | `294,076` B | `294,076` B | Menu directory container holding name lists (entries 0 & 1) and the **compressed** binary HTML page archive (entry 5); identical SHA-256 on US & EU. `"RAW"` does not mean every member is uncompressed. |
| `SOUND.DAT` | `13,469,696` B | `13,426,688` B | `13,426,688` B | SPU sound effect & engine sample banks (identical SHA-256 on USA & Europe). |
| `MUSIC.DAT` | `176,498,816` B | `182,787,328` B | `179,376,768` B | Interleaved CD-XA Form 2 audio streams (submode `0x64`, `2,324`-byte Form 2 user data inside `2,336`-byte Mode 2 sector bodies: `75,556` JP / `78,248` US / `76,788` EU sectors). |
| `STREAM.DAT` | `269,994,880` B | `270,006,560` B | `270,006,560` B | Interleaved FMV streams: Form 1 video sectors (`2,048` B = `32` B header + `2,016` B MDEC data, submode `0x48`) interleaved with Form 2 XA audio sectors (`115,580` JP / `115,585` US & EU sectors; US & EU byte-identical). |
| `GAMEFONT.DAT` | — | `23,077` B | `23,077` B | Western externalized font glyphs (identical SHA-256 on USA & Europe). |
| `MESSAGES.DAT` | — | `135,168` B | `135,168` B | Western localized text strings (identical SHA-256 on USA & Europe). |
| `TITLE.DAT` | — | `326,984` B | `326,984` B | Western title screen assets (identical SHA-256 on USA & Europe). |
| `MEASURE.QA` | — | `27,648,000` B | `27,648,000` B | Outer-edge QA/padding file on Western discs (identical SHA-256 on USA & Europe). |

## Universal Archive Container (`@(#)GT-ARC`)

Used by `CAR.DAT`, `CARCADE.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MENU_RAW.ARC`, `ARCADE.DAT`, and `ARCADE2.DAT`, verified from `src/GTMENU/cd_open_archive_header.c`, `src/GTMENU/cd_load_archive_entry.c`, `src/GTMENU/menu_img_open.c`, and `src/GTOS/carcade.h`:

### Header (16 Bytes) and Entry Table

| Offset (from archive start) | Size | Field | Description |
| ---: | ---: | --- | --- |
| `+0x00` | `12` B | `tag` | Observed ASCII tag `"@(#)GT-ARC\0\0"` (not necessarily verified at runtime by every reader; see `include/archive.h`). |
| `+0x0C` | `2` B | `flags` | Bit `15` (`0x8000`, `ARCHIVE_COMPRESSED`): **set** -> entries are forward-LZ77 streams read via `cd_read_lz_stream`; **clear** -> sector-aligned entries read via `cd_read_sectors_sync` (for example, Western outer `MENU_IMG.ARC` carries `flags = 0x0001`, bit 15 clear). |
| `+0x0E` | `2` B | `count` | Number of `ArchiveEntry` records (`header_bytes = count * 12 + 16`). |
| `+0x10` | `12 × count` | `entries[]` | Array of `{ u32 offset, u32 comp_size, u32 size }`. `offset` is relative to the archive's base LBA (`base_lba + offset / 2048` for uncompressed entries; `base_lba * 2048 + offset` byte offset for LZ entries). |

### Two Separate Lookups: `MENU_RAW.ARC` and `MENU_IMG.ARC`

`GTMENU` maintains **two separate name-to-index catalogs**, both rooted in `MENU_RAW.ARC` (`src/GTMENU/init_menu_resource_archive.c`, `src/GTMENU/load_menu_resource_by_name.c`, `src/GTMENU/menu_img_open.c`, `src/GTMENU/menu_img_load.c`):

```
MENU_RAW.ARC (loaded into RAM at g_gtmenu_raw_arc_base)
  ├── +0x10 (entry 0 offset) ──► newline page-name list (1,045 JP / 1,043 US / 1,043 EU names)
  │                              ──► indexes entry 5 at +0x4C (compressed binary HTML page archive)
  └── +0x1C (entry 1 offset) ──► newline image/resource-name list (starts with "gt.ins")
                                 ──► indexes MENU_IMG.ARC on disc
```

- **HTML pages** (such as `LOADSAVE.HTM`) are looked up in `MENU_RAW.ARC` entry 0 (`+0x10`) and decompressed from `MENU_RAW.ARC` entry 5 (`+0x4C`) — **never** from `MENU_IMG.ARC`.
- **Menu images/resources** (such as `gt.ins` or `system.tim`) are looked up in `MENU_RAW.ARC` entry 1 (`+0x1C`) and loaded from `MENU_IMG.ARC`:
  - **Japan (`25,069,888` B):** Single flat `@(#)GT-ARC` whose header bytes at `+0x0C` are `01 80 7c 04` (`flags = 0x8001`, `count = 1,148` members).
  - **North America (`121,237,504` B) & Europe (`121,239,552` B):** Two-level nested `@(#)GT-ARC` whose outer header bytes at `+0x0C` are `01 00 06 00` (`flags = 0x0001`, **`count = 6` inner archives**). Index `0` is the North American package and indices `1..5` are Europe's five language packages (five selectable languages in Europe does not mean five outer directory entries). Each of the six inner `@(#)GT-ARC` headers holds `1,043` members; `menu_img_open(index)` seeks to `(arc->entries[index].offset >> 11) + base_lba` and opens the selected inner header.

## System Environment File (`SYSTEM.DAT` / `@(#)GTENV`)

Loaded into a 16 KiB buffer (`g_system_dat_buf`) by `load_system_dat` / `system_dat_load` (`src/GTMENU/load_system_dat.c`, `src/GTMAIN/load_system_dat.c`, `src/GTEND/system_dat_load.c`). File sizes are `14,568` B (JP), `14,768` B (US), and `14,832` B (EU).

| Offset (from file start) | Size | Field (`SystemDat`) | Description |
| ---: | ---: | --- | --- |
| `+0x00` | `12` B | `id[12]` | `"@(#)GTENV\0"` + version `u16` `0x0001`. |
| `+0x0C` | `10` B | `course_count`, `car_count`, `extra_u16_count`, `music_count`, `movie_count` (`5 × s16`) | Sub-table record counts (`car_count` = `338` JP / `344` US / `344` EU). |
| `+0x16` | `2` B | `after_movie_count_padding` | Alignment padding. |
| `+0x18` | `48` B | 12 runtime pointer slots | Fixed up sequentially in place starting at 4-byte-aligned offset `0x48` (every sub-table start aligns up to 4 bytes; the on-disc slot bytes are overwritten at load time and are not valid host pointers on disc): `course_codes` (`course_count` length-prefixed strings), `course_info` (`course_count × 16` B), `course_names`, `car_codes` (`car_count × 6 + 32` B), `car_colors` (`car_count` pair records), `car_names`, `extra_u16_table` (`extra_u16_count × 2` B — comparative evidence from pre-release demo `SYSTEM.ENV` links this 40-entry table to `arcade.car.list`, though that is not an original C field name), `music_codes`, `music_tracks` (`music_count × 8` B), `music_titles`, `movie_clips` (`movie_count × 8` B, `(offset, sectors)` pairs in `STREAM.DAT`), and `env_strings` (NUL-terminated `KEY=VALUE` strings queried by `crt_getenv`). |

## Car & Parts Database (`CARINF.DAT`)

On disc, `CARINF.DAT` begins directly with a **bare forward-LZ77 compressed stream** (no literal `@(#)GT-ARC` or `@(#)GT-ZIP` header at file offset `0`). Expanding the staged retail files yields **`515,508` B (JP)**, **`483,804` B (US)**, and **`483,828` B (EU)**.

- **Expanded Database Header (`struct DbHdr`, `include/part_table.h`):** 16-byte header followed by a directory of **39 active entries** (`0..38`; `struct DbHdr` reserves space for 40 `DbEnt` 12-byte slots with table byte offset at `+0x00`).
- **Sub-Table Header (`struct Tab`, `0x18` bytes):** `+0x0E` = `u16 count`, `+0x10` = target pointer/reference to `PackedText`, `+0x14` = `int stride`, followed at `+0x18` by 1-based fixed-stride rows. `GTMAIN/table_row.c` indexes row `id` as `db + directory[table].off + 0x18 + (id - 1) * stride` (never parse target 32-bit pointers by casting a 64-bit host struct).

Direct inspection of the expanded retail archives yields all **39 disc `@(#)` table tags** (omitting the leading `"@(#)"` prefix) and exact row strides:

| Retail Directory Index (decimal) | Disc `@(#)` Tags in Index Order | Row Strides in Bytes (JP → West where different) |
| --- | --- | --- |
| `0–12` | `EQUIP` presets (13 tables) | `108` |
| `13, 14` | `SPEC`, `ADJUST` | `448 → 424`; `20` |
| `15–19` | `BALANCE`, `BRAKE`, `BRKCTRL`, `CLUTCH`, `COMPRES` | `32`, `24`, `28`, `28 → 24`, `24` |
| `20–25` | `COMPUTE`, `DISPLAC`, `FLYWHEL`, `GEAR`, `INCOOL`, `LWEIGHT` | `36 → 32`, `32`, `24 → 20`, `72 → 68`, `36 → 32`, `20` |
| `26–30` | `MUFFLER`, `NATUNE`, `POLISH`, `PRPSHFT`, `RACING` | `40 → 36`, `36`, `32`, `24 → 20`, `32` |
| `31–35` | `STABILZ`, `STABILZ`, `SUSPENS`, `TIRE`, `TURBINE` | `24 → 20`, `24 → 20`, `76 → 72`, `24 → 20`, `60 → 56` |
| `36–38` | `TIRECMP`, `TIRESIZ`, `COLOR` | `200`, `8`, `84` |

Key structural facts from the expanded tables:
- **`SPEC` row count vs `SYSTEM.DAT`:** Retail `SPEC` (index 13) holds **`175` rows in Japan** and **`178` rows in North America and Europe** — distinct from `SYSTEM.DAT`'s `car_count` (`338` JP / `344` US & EU).
- **Empty retail `COMPRES` slot:** Index 19 (`0x13`, `COMPRES`) exists in the directory with stride `24` but carries **`0` rows on all three retail discs** (a directory slot is not a retail purchasable part). In comparison demo specimens, an earlier `COMPRES` table held 113 rows at stride 36 linked to saved-car offset `+0x0C` (and `ADJUST` to `+0x02`), showing why descriptive enum labels such as `PART_TABLE_ENGINE_STAGE` and `PART_TABLE_CHASSIS` are not authoritative original names and why table indices should always be matched by disc `@(#)` tag rather than transferred from demos by number alone.
- **Twelve tuning categories shrink by 4 bytes in the West:** Indices `18, 20, 22, 23, 24, 26, 29, 31, 32, 33, 34, 35` (`0x12, 0x14, 0x16, 0x17, 0x18, 0x1A, 0x1D, 0x1F, 0x20, 0x21, 0x22, 0x23`) drop one trailing 4-byte word (`int tail[2]` vs Japan's `int tail[3]`). March 1998 pre-release demos still retain Japan's 448-byte `SPEC` stride (bounding when the shrink appeared, without dating the source edit).

## Pre-Tokenized Binary HTML Pages (`*.HTM` in `MENU_RAW.ARC` Entry 5)

Verified from `load_menu_page` (`src/GTMENU/load_menu_page.c`) and `parse_tag_*` (`src/GTMENU/parse_tag_anchor.c`..`src/GTMENU/parse_tag_list_types.c`):

- **Header:** `0x10`-byte binary header skipped before token parsing (`p += 0x10`).
- **Token Stream:** Terminated by `0x00`. Each opcode byte encodes `closing = (byte & 0x80) != 0` and `tag_id = byte & 0x7F`. `load_menu_page` dispatches **23 explicit non-text opcode cases** (`0x01` `<A>`, `0x05` `<AREA>`, `0x09` `<BASEFONT>`, `0x0D` `<BODY>`, `0x0E` `<BR>`, `0x0F` `<CAPTION>`, `0x17` `<DIV>`, `0x18` `<DL>`, `0x1B` `<FONT>`, `0x1C` `<H*>`, `0x1E` `<FRAMESET>`, `0x27` `<HR>`, `0x29` `<IMG>`, `0x2F` `<MAP>`, `0x33` `<OL>`, `0x34` skip-byte, `0x35` `<P>`, `0x3A` `<LI>`, `0x40` `<TABLE>`, `0x41` `<TD>`, `0x44` `<TH>`, `0x46` `<TR>`, `0x49` `<UL>`), **plus** inline text opcode `0x42` (`read_page_string`), **plus** a default 1-byte node path for any other opcode.
- **Tag Payloads (tag-specific, not uniform):** Many opening tags carry an 8-bit or 16-bit attribute presence bitmask followed by only present attributes (little-endian `s16`, 24-bit RGB `read_u24_le`, or length-prefixed strings), **but `<AREA>` (`0x05`, `src/GTMENU/parse_tag_area.c`) does not use an attribute mask**. Its exact binary read order is:
  1. `u8` opcode (`0x05`),
  2. `u8 shape` (`1` = `AREA_RECT`, `2` = `AREA_CIRCLE`),
  3. dummy `s16` (read and discarded),
  4. geometry: for `AREA_RECT`, four `s16`s `(left, top, right, bottom)` stored in `coords.s[0..3]`; for `AREA_CIRCLE`, three `s16`s `(cx, cy, radius)` stored in `coords.s[2], coords.s[3], coords.s[0]`,
  5. length-prefixed `href` string (`read_page_string`).

## Car Assets (`CAR.DAT`), Course Header (`COURSE.DAT`), and Movie Sectors (`STREAM.DAT`)

- **`CAR.DAT` Entry Pairs (`src/GTMENU/load_car_slots.c`, `car_file_set_base.c`):** Inside its `@(#)GT-ARC` container, each car occupies two consecutive entries: `2 * (id + car_file_base)` holds `CarTexFile` (32-byte header, two 32-byte metadata blocks `blk0`/`blk1`, raw pixel data at `+0x60`, and consecutive `0x200`-byte CLUT palettes starting at `+0x8060`, one per paint color), and `2 * (id + car_file_base) + 1` holds the 3D car body/wheel/shadow geometry. `car_file_base` is `0` for stock cars and `car_count` for Racing Modification bodies.
- **`COURSE.DAT` Header (`CourseData`, `src/GTMAIN/course_data.h`, `course_data.c`):** Fixed up in place by `course_set_pointers`: `+0x10` `nodes` (`TrackNodes`), `+0x14` `models` (`ModelTable`), `+0x18` `camera_events` (`CameraEventList`), `+0x1C` `gap_point_count`, `+0x20` `gap_points[8]`, `+0x40` `grid_origin[3]`, `+0x4C` `grid_angle` (`4096` = 360°), `+0x50` `grid_pos[16][3]`, and `+0x110` `objects[33]` (first 32 visibility-masked, index 32 always drawn).
- **`STREAM.DAT` Video Sectors (`MovieSectorHeader`, `src/GTOS/movie_ring_push_sector.c`, `src/GTEND/movie_ring_read_sector.c`):** Video chunks sit in **Mode 2 Form 1** sectors (submode `0x48`, Form 2 bit `0x20` clear), interleaved with Form 2 XA audio sectors. Each Form 1 video sector carries an `8`-byte XA subheader followed by `2,048` bytes of user data: a `32`-byte `MovieSectorHeader` (`u16 magic = 0x0160`, `u16 type = 0x5349` `"IS"`, `u16 sector`, `u16 sectors`, `u32 frame`, `u32 unk_0c`, `u32 last_frame` masked with `0x3FFFFFFF`, `u32 unk_14[3]`) and `504` words (`2,016` B) of custom MDEC frame data (`32 + 2,016 = 2,048` B; the CD reader pulls 10 words covering subheader + header, then 504 words of video).

## Memory Card Save, Setting, and Replay Formats

The Memory Card file is not a raw dump of SPU RAM:
- **Directory Frame (`McDirFrame`, `include/mc_dir_frame.h`):** Card sectors `1..15` describe blocks `1..15` (`state = 0x51` for a file's initial block, `int size`, `short next` chain ending at `-1`, `char name[22]`).
- **Garage Save (`*GT`, 5 blocks — `BISCPS-10045GT` / `BASCUS-94194GT` / `BESCES-00984GT`):** When writing a garage save (`src/GTMENU/garage_save.h`, `save_pack_buf.c`, `save_checksum_ok.c`), `GTMENU` copies the live payload, increments each owned car code in the copy, and then computes the 32-bit EDC. On load (`src/GTOS/game_data_unpack.c`), `GTOS` accepts the record only if the word at `+0x6BA4` matches the EDC of the preceding `0x6BA4` bytes, and only then copies `0x6BA8` bytes into game RAM.
- **Car Settings (`*CS`, 2 blocks — `struct SettingData`, `include/setting.h`):** Total `0x3864` (`14,436`) bytes: `0x200`-byte PlayStation `SC` header/icon, followed at `+0x0200` by `120` × `116`-byte `SettingEntry` slots (`char name[18]`, `char data[96]`, `short used`), and at `+0x3860` the 4-byte `edc` over the preceding `0x3860` bytes (`setting_update_edc` and `setting_verify_edc` in `src/GTOS/setting_update_edc.c`).
- **Replay / Ghost (`*RT`, variable blocks — `src/GTMAIN/replay_edc.c`, `input_stream.h`):** The `0x1780`-byte replay header clears its EDC field at `+0x1708` while computing the EDC over `0x1780` bytes (testing header integrity, not necessarily every trailing input-stream payload frame). Following the header, `struct InputStream` stores delta-masked RLE controller frames (header bits `3..6` flag `{ pad_flags, buttons, steer, pedals }` with 4-bit throttle/brake nibbles; bits `0..2` + optional bit-7 1-to-4-byte prefix code encode repeat count; see [systems/race-flow-and-replay.md](systems/race-flow-and-replay.md)).

All of these EDC fields are deterministic **corruption checks**, not encryption, authentication, or an anti-tamper secret.

## Verification Boundary

Two distinct layers of evidence back this document:
- **Verified from matched readers:** Header offsets, pointer fixups, decompression bitstreams, EDC ranges, and parser dispatch rules are verified directly from the matched C/assembly implementations across all fifteen executables.
- **Verified from retail disc bytes:** File sizes, cross-region file identities, `PSLZ` unpacking, `MENU_IMG.ARC` outer/inner counts, `STREAM.DAT` / `MUSIC.DAT` XA submodes, and the expanded 39-entry `CARINF.DAT` tag and stride tables are verified directly against the three staged retail disc images. Granular sub-record schemas inside `SOUND.DAT`, `BG.DAT`, `GAMEMENU.DAT`, `PITMENU.DAT`, `TITLE.DAT`, `GAMEFONT.DAT`, and `MESSAGES.DAT` remain documented at the container level above.
