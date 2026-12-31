# Formats

Gran Turismo's disc containers, compression streams, persistent SPU state, and Memory Card records are documented below directly from the matched source across all fifteen executables and the three retail disc images (`SCPS-10045`, `SCUS-94194`, and `SCES-00984`). None of the three discs carries a `GT.VOL` container; all files sit directly in the ISO 9660 root directory.

## Self-extracting executable wrapper (`PSLZ`)

All 15 retail executables on disc are PS-X EXEs (`0x800`-byte header plus body) wrapped in an in-place backward LZ77 self-extractor. Decoding all fifteen disc files reproduces the fifteen matched unpacked executables byte for byte (retaining the untouched prefix where the backward source and destination pointers meet), and the matched encoder configuration repacks all fifteen to their retail disc SHA-256 digests ([findings.md](findings.md#self-extracting-pslz-executable-packer)).

### Layout in the packed executable

| Region | Offset / location | Size | Contents |
| --- | --- | --- | --- |
| PS-X EXE header | File `0x000`–`0x7FF` | `0x800` B | `pc0` points to the decompression stub; `t_addr = 0x80010000`; `t_size` covers compressed body + descriptor + stub including 2,048-byte sector rounding; `d_addr` names the end of that rounded loaded body and `d_size` gives the trailing zero-padding byte count (for JP `BOOT`: `t_addr = 0x80010000`, `t_size = 0x1D000`, `d_addr = 0x8002D000`, `d_size = 0x3B8`, with the stub ending at `0x8002CAD8 + 0x170 = 0x8002CC48` exclusive and `0x3B8` bytes of padding to `0x8002D000`). |
| Compressed body | `0x80010000`..`packed_last` | Variable | Backward LZ77 stream (descriptor word 3 points at the last actual stream byte before 4-byte word padding). |
| `PSLZ` descriptor | `pc0 - 0x1C` | `0x1C` B (7 words) | Header read by the stub (table below). |
| Unpacker stub | `pc0` | `0x170` B (92 words) | 2 words loading the descriptor pointer (`lui $a0` / `ori $a0`) plus 90 fixed MIPS I words. |

### Seven-word `PSLZ` descriptor (little-endian)

```bytefield
v1
bytes 28 endian=little title="PSLZ 7-word self-extractor descriptor at pc0 - 0x1C (SCPS_100.45 example)"
field name="magic 'PSLZ'" offset=0 size=4 value="0x5A4C5350" fill=solid
field name="unpacked_last" offset=4 size=4 value="0x80032FFF" fill=light
field name="unpacked_size" offset=8 size=4 value="0x00023000" fill=white
field name="packed_last" offset=12 size=4 value="0x8002CAB9" fill=light
field name="reloc_dst" offset=16 size=4 value="0x80033000" fill=white
field name="copy_bytes" offset=20 size=4 value="0x0000018C" fill=light
field name="entry_pc0" offset=24 size=4 value="0x80010000" fill=solid
```

Verified from retail `SCPS_100.45` (`pc0 = 0x8002CAD8`, descriptor at `0x8002CABC`):

| Word | Offset | Field | Example (`SCPS_100.45`) |
| ---: | ---: | --- | --- |
| 0 | `+0x00` | Literal ASCII `"PSLZ"` (`50 53 4C 5A`) | `0x5A4C5350` |
| 1 | `+0x04` | Unpacked last byte address | `0x80032FFF` |
| 2 | `+0x08` | Unpacked body size (`t_size`) | `0x00023000` |
| 3 | `+0x0C` | Packed stream last actual byte address (before word padding) | `0x8002CAB9` |
| 4 | `+0x10` | Relocation target for descriptor + stub (unpacked end) | `0x80033000` |
| 5 | `+0x14` | Bytes copied for descriptor + stub | `0x0000018C` |
| 6 | `+0x18` | Unpacked entry point (`pc0`) | `0x80010000` |

### Stream encoding (backward LZ77)

The stub copies itself (`0x18C` bytes) to the unpacked end (word 4), then reads backward from word 3 while writing backward from word 1 until `src >= dst`, leaving the already-in-place prefix below `dst` untouched. Each flag byte governs up to 8 tokens, LSB first: a `0` bit copies one literal byte downward, and a `1` bit reads a match with `length = byte0 + 3` (3–258 bytes) and distance `(byte1 & 0x7F) + 1` (1–128) when `(byte1 & 0x80) == 0`, or `(((byte1 & 0x7F) << 8) | byte2) + 1` (1–32,768) when bit 7 is set, copying `length` bytes downward from `dst + distance` into `dst`. When expansion ends, the stub calls BIOS `A(0x44)` (`FlushCache`) and jumps to word 6 (`0x80010000`).

## Compressed asset header (`@(#)GT-ZIP`)

Embedded boot splash images (`src/BOOT/splash/splash_data.s`) and in-memory compressed assets use Polyphony's forward LZ77 container, read by `src/common/cd/gtzip_unpack.c` and decompressed by `src/common/cd/gtzip_decompress.c` using unaligned word accessors from `include/hw/psx_intrinsics.h`.

### Header (16 bytes)

Verified from extracted asset `boot_splash_main` (linked at `k_boot_splash_main_gtzip`, `0x8001DD98` in Japan `SCPS_100.45`):

| Offset | Size | Field | Example (`boot_splash_main`) |
| ---: | ---: | --- | --- |
| `+0x00` | 12 B | Magic string (NUL-padded) | `"@(#)GT-ZIP\0\0"` |
| `+0x0C` | 4 B | Uncompressed byte length (little-endian `u32`) | `0x00025840` (153,664 B) |
| `+0x10` | Variable | Forward LZ77 bitstream | Payload passed to `src/common/cd/gtzip_decompress.c` |

### Forward LZ77 stream (`src/common/cd/gtzip_decompress.c`)

The forward stream mirrors `PSLZ`'s token encoding: each flag byte carries 8 tokens LSB first (`0` = literal, `1` = match), with `len = byte0 + 3` and `dist = (byte1 & 0x7F) + 1` when bit 7 of `byte1` is clear or `(((byte1 & 0x7F) << 8) | byte2) + 1` otherwise. Copies run forward from `dst - dist`, using an unaligned 4-byte `lwr`/`lwl` + `swr`/`swl` fast loop when `dist >= 4` and `len >= 4` and falling back to a byte loop for short distances or tails. The decoder bounds output to the caller's length and expects well-formed input with in-range backward distances; it is not a defensive parser for untrusted streams.

### Streaming ring-buffer LZSS (`src/common/cd/cd_read_lz_stream.c`)

Compressed `@(#)GT-ARC` entries use the same forward LZ77 token format without a `@(#)GT-ZIP` header (lengths come from the archive directory). `cd_read_lz_stream()` buffers 16 × 2,048 bytes (32 KiB) of compressed input in a stack ring (`unsigned char ring[16][2048]`), starting at sector `offset >> 11` and intra-sector byte `offset & 0x7FF`, while previously written bytes in destination RAM supply the match history.

## Persistent cross-executable state (`GtosSpuState`)

Declared in `include/system/gtos_state.h`, `GtosSpuState` crosses every executable transition through PlayStation SPU RAM across `[0x2000, 0xD3BF]` inclusive (`0xB3C0` = 46,016 bytes on all three builds; `src/BOOT/cd/cd_load_store.c`, `src/GTEND/ending/credits_layout_build.c`, `src/GTEND/ending/gtos_state_save.c`). All offsets below are measured from the base of `GtosSpuState`:

| Offset (JP) | Offset (US / EU) | Size | Field |
| --- | --- | ---: | --- |
| `+0x0000` | `+0x0000` | 4 B | `magic` (little-endian `u32` integer mnemonic): `0x47544F53` (`"GTOS"`, LE bytes `53 4F 54 47`) in Japan; `0x47546F73` (`"GTos"`, LE bytes `73 6F 54 47`) in North America and Europe. Stored as an integer constant, unlike literal on-disc ASCII `"PSLZ"`. |
| `+0x0004` | `+0x0004` | `0xB390` B (JP) / `0xB394` B (US/EU) | `data`: game progress, garage, records, options, and handoff state (elapsed seconds at record `+0x0040` = payload `+0x3C`, ending trigger byte at record `+0x6BF4`, controller blocks `bindings[0]`/`bindings[1]` initialized in `src/BOOT/system/main.c`). |
| `+0xB394` | `+0xB398` | 4 B | `checksum`: 32-bit EDC computed over half-open `[0, offsetof(checksum))` (`0xB394` B JP / `0xB398` B US and EU; `src/BOOT/input/pad_vsync.c`). |
| `+0xB398` | `+0xB39C` | `0x28` B (JP) / `0x24` B (US/EU) | `pad`: trailing bytes rounding the SPU DMA to `0xB3C0` bytes; not covered by the EDC and not required to be zero. |

On load (`src/GTEND/ending/credits_layout_build.c`), if either `state->magic != GTOS_STATE_MAGIC` or `state->checksum != expected`, the loader zeroes all `0xB3C0` bytes and immediately reinstates `state->magic = GTOS_STATE_MAGIC`.

### Shared 32-bit EDC recurrence (`src/BOOT/input/pad_vsync.c`)

`GtosSpuState`, Memory Card game saves, car settings (`SettingData`), and replay headers share one deterministic 32-bit corruption check (`state_checksum()` / `calc_edc()`), seeded with `sum = 0xAAAA` and `crc = 0x3770`:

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

Each bit step shifts `crc` left, XORs polynomial `0x11021` on carry out of bit 16, and then ORs the next data bit into bit 0, so standard library CRC-CCITT presets do not match without reproducing this exact recurrence.

## Custom MDEC bitstream frame (`src/GTEND/movie/mdec_decode_bitstream.c`)

`GTEND` decodes custom video frames into PlayStation MDEC RLE blocks using the GTE's `LZCS`/`LZCR` leading-zero count hardware registers (`mtc2 $30`, `mfc2 $31`).

Each frame opens with a 10-byte header of five 16-bit unsigned words: `in_hdr[0..1]` copy verbatim to `out[0..1]` (`out[0] << 2` sets the output byte budget padded with `0xFE00` end-of-block words); `in_hdr[2..3]` give pixel width and height (`blocks = ((w + 15) >> 4) * ((h + 15) >> 4) * 6`, six 8×8 blocks per 16×16 macroblock); and `in_hdr[4]` gives the compressed byte length of the split DC coefficient payload starting at `in_hdr + 5`. The DC stream expands via forward LZ77 (`src/common/cd/gtzip_decompress.c`) into a stack buffer of `blocks * 2` bytes stored planar (`blocks` high bytes followed by `blocks` low bytes). Immediately following the DC payload, the AC stream holds variable-length codes indexed through GTE `LZCS` into a 64-word-per-leading-zero table, emitting `0xFE00` EOB markers and 16-bit escaped coefficients when `lz == 5`.

## The files

All three retail discs are single-track MODE2/2352 CD-ROMs with volume ID `GRAN_TURISMO` and every file in the root directory (22 JP / 26 US / 26 EU files). In Mode 2 XA tracks, each physical sector is 2,352 bytes: 16 bytes of sync/address/mode header leave a 2,336-byte sector body, an 8-byte duplicated XA subheader follows, and user data is 2,048 bytes in Form 1 (video and data sectors, submode bit `0x20` clear) or 2,324 bytes in Form 2 (XA audio sectors, submode bit `0x20` set).

| File | Japan size | USA size | Europe size | Role / format notes |
| --- | ---: | ---: | ---: | --- |
| `SYSTEM.CNF` | 68 B | 68 B | 68 B | PlayStation boot descriptor (`BOOT`, `TCB=4`, `EVENT=10`, `STACK=801fff00`). |
| `SCPS_100.45` / `SCUS_941.94` / `SCES_009.84` | 120,832 B | 141,312 B | 143,360 B | Packed `PSLZ` boot executable (`BOOT`). |
| `GTOS.EXE` | 389,120 B | 223,232 B | 225,280 B | Packed `PSLZ` system shell (`GTOS`). |
| `GTMENU.EXE` | 221,184 B | 253,952 B | 253,952 B | Packed `PSLZ` menus and dealerships (`GTMENU`). |
| `GTMAIN.EXE` | 348,160 B | 346,112 B | 346,112 B | Packed `PSLZ` race engine (`GTMAIN`). |
| `GTEND.EXE` | 81,920 B | 108,544 B | 108,544 B | Packed `PSLZ` ending and credits (`GTEND`). |
| `SYSTEM.DAT` | 14,568 B | 14,768 B | 14,832 B | `@(#)GTENV` system configuration and directory table. |
| `REPLAY.DAT` | 122,880 B | 122,880 B | 120,848 B | Built-in attract/demo replay data. |
| `CAR.DAT` | 16,046,080 B | 16,379,904 B | 16,379,904 B | Simulation car models, textures, and parameters. |
| `CARCADE.DAT` | 911,360 B | 919,552 B | 919,552 B | Arcade mode car data (identical SHA-256 on USA and Europe). |
| `CARINF.DAT` | 136,839 B | 135,319 B | 135,382 B | Bare forward-LZ77 compressed car and tuning database (39 tables expanded). |
| `COURSE.DAT` | 23,998,464 B | 23,969,792 B | 23,969,792 B | Race course geometry, textures, and track tables (identical SHA-256 on USA and Europe). |
| `BG.DAT` | 204,800 B | 204,800 B | 204,800 B | Sky/background assets (byte-identical across all 3 regions). |
| `GAMEMENU.DAT` | 281,247 B | 281,247 B | 281,247 B | In-game menu assets (byte-identical across all 3 regions). |
| `PITMENU.DAT` | 52,304 B | 42,165 B | 42,165 B | Pit-stop menu graphics (identical SHA-256 on USA and Europe). |
| `ARCADE.DAT` | 183,906 B | 241,272 B | 241,136 B | Arcade mode UI assets. |
| `ARCADE2.DAT` | 132,080 B | 197,658 B | 197,655 B | Secondary arcade UI assets. |
| `MENU_IMG.ARC` | 25,069,888 B | 121,237,504 B | 121,239,552 B | Menu image archive: flat 1,148-member `@(#)GT-ARC` in JP; 6 nested `@(#)GT-ARC` sub-archives (1,043 members each) in US and EU. |
| `MENU_RAW.ARC` | 521,584 B | 294,076 B | 294,076 B | Menu directory container holding name lists (entries 0 and 1) and the compressed binary HTML page archive (entry 5); identical SHA-256 on US and EU. |
| `SOUND.DAT` | 13,469,696 B | 13,426,688 B | 13,426,688 B | SPU sound effect and engine sample banks (identical SHA-256 on USA and Europe). |
| `MUSIC.DAT` | 176,498,816 B | 182,787,328 B | 179,376,768 B | Interleaved CD-XA Form 2 audio streams (submode `0x64`, 2,324-byte Form 2 user data inside 2,336-byte Mode 2 bodies: 75,556 JP / 78,248 US / 76,788 EU sectors). |
| `STREAM.DAT` | 269,994,880 B | 270,006,560 B | 270,006,560 B | Interleaved FMV streams: Form 1 video sectors (2,048 B = 32 B header + 2,016 B MDEC data, submode `0x48`) interleaved with Form 2 XA audio sectors (115,580 JP / 115,585 US and EU sectors; US and EU byte-identical). |
| `GAMEFONT.DAT` | — | 23,077 B | 23,077 B | Western externalized font glyphs (identical SHA-256 on USA and Europe). |
| `MESSAGES.DAT` | — | 135,168 B | 135,168 B | Western localized text strings (identical SHA-256 on USA and Europe). |
| `TITLE.DAT` | — | 326,984 B | 326,984 B | Western title screen assets (identical SHA-256 on USA and Europe). |
| `MEASURE.QA` | — | 27,648,000 B | 27,648,000 B | Outer-edge QA/padding file on Western discs (identical SHA-256 on USA and Europe). |

## Universal archive container (`@(#)GT-ARC`)

`CAR.DAT`, `CARCADE.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MENU_RAW.ARC`, `ARCADE.DAT`, and `ARCADE2.DAT` use the `@(#)GT-ARC` container (`src/common/cd/archive_read_header.c`, `src/common/cd/archive_read_entry.c`, `src/GTMENU/ui/menu_img_open.c`, `src/GTOS/carcade.h`):

### Header (16 bytes) and entry table

| Offset | Size | Field | Description |
| ---: | ---: | --- | --- |
| `+0x00` | 12 B | `tag` | Observed ASCII tag `"@(#)GT-ARC\0\0"` (not checked at runtime by every reader; see `include/cd/archive.h`). |
| `+0x0C` | 2 B | `flags` | Bit 15 (`0x8000`, `ARCHIVE_COMPRESSED`): set means forward-LZ77 entries read via `cd_read_lz_stream()`; clear means sector-aligned entries read via `cd_read_sync()` (Western outer `MENU_IMG.ARC` carries `flags = 0x0001`). |
| `+0x0E` | 2 B | `count` | Number of `ArchiveEntry` records (`header_bytes = count * 12 + 16`). |
| `+0x10` | `12 × count` | `entries[]` | Array of `{ u32 offset, u32 comp_size, u32 size }`. `offset` is relative to the archive base LBA (`base_lba + offset / 2048` for uncompressed entries; `base_lba * 2048 + offset` byte offset for LZ entries). |

### Two separate lookups and `UsedCarLot`: `MENU_RAW.ARC` and `MENU_IMG.ARC`

`GTMENU` maintains two distinct name-to-index catalogs plus the deterministic 600-day used-car database inside `MENU_RAW.ARC` (`src/GTMENU/ui/menu_resource_archive.c`, `src/GTMENU/ui/menu_img_open.c`, `src/GTMENU/widgets/item_list.c`, `src/GTMENU/cars/used_car_lot.h`):

```bytefield
v1
bytes 88 endian=little title="MENU_RAW.ARC header & directory entries 0..5 in RAM (g_gtmenu_raw_arc_base, 12 B per ArchiveEntry)"
field name="tag '@(#)GT-ARC'" offset=0 size=12 fill=solid
field name="flags" offset=12 size=2 type="u16 flag" fill=light
field name="count" offset=14 size=2 type="u16 count" fill=light
field name="entry[0]: HTML page names (1,045 JP / 1,043 West)" offset=16 size=12 fill=white
field name="entry[1]: MENU_IMG.ARC names ('gt.ins'...)" offset=28 size=12 fill=light
field name="entry[2..3]: menu data tables" offset=40 size=24 fill=hatch
field name="entry[4]: UsedCarLot (60 cycles x 6 JP makers)" offset=64 size=12 fill=white
field name="entry[5]: compressed binary HTML pages" offset=76 size=12 fill=solid
```

HTML pages (such as `LOADSAVE.HTM`) resolve through `MENU_RAW.ARC` entry 0 (`+0x10`) and decompress from `MENU_RAW.ARC` entry 5 (`+0x4C`), never from `MENU_IMG.ARC`. Menu images and resources (such as `gt.ins` or `system.tim`) resolve through entry 1 (`+0x1C`) into `MENU_IMG.ARC`. Used cars index entry 4 deterministically via `used_car_cycle_index() = (game_day_get() % 600) / 10` (`src/GTMENU/widgets/item_list.c`). In Japan (25,069,888 B), `MENU_IMG.ARC` is a flat `@(#)GT-ARC` (`01 80 7c 04` at `+0x0C`: `flags = 0x8001`, 1,148 members). In North America (121,237,504 B) and Europe (121,239,552 B), the outer header (`01 00 06 00` at `+0x0C`: `flags = 0x0001`, `count = 6`) holds six inner `@(#)GT-ARC` archives of 1,043 members each (index 0 for North America and indices 1–5 for Europe's five languages); `menu_img_open()` seeks to `(arc->entries[index].offset >> 11) + base_lba` and reads the selected inner header.

## System environment file (`SYSTEM.DAT` / `@(#)GTENV`)

`load_system_dat()` and `system_dat_load()` (`src/common/cd/load_system_dat.c`, `src/GTEND/ending/credits_layout_build.c`) load `SYSTEM.DAT` (14,568 B JP, 14,768 B US, 14,832 B EU) into a 16 KiB buffer (`g_system_dat_buf`):

| Offset | Size | Field (`SystemDat`) | Description |
| ---: | ---: | --- | --- |
| `+0x00` | 12 B | `id[12]` | `"@(#)GTENV\0"` + 16-bit version `0x0001`. |
| `+0x0C` | 10 B | `course_count`, `car_count`, `extra_u16_count`, `music_count`, `movie_count` (`5 × s16`) | Sub-table record counts (`car_count` = 338 JP / 344 US and EU). |
| `+0x16` | 2 B | `after_movie_count_padding` | Alignment padding. |
| `+0x18` | 48 B | 12 runtime pointer slots | Fixed up sequentially in place starting at 4-byte-aligned offset `0x48` (each sub-table aligns up to 4 bytes; on-disc bytes in these slots are overwritten at load time): `course_codes` (`course_count` length-prefixed strings), `course_info` (`course_count × 16` B), `course_names`, `car_codes` (`car_count × 6 + 32` B), `car_colors` (`car_count` pair records), `car_names`, `extra_u16_table` (`extra_u16_count × 2` B; comparative pre-release demo `SYSTEM.ENV` links this 40-entry table to `arcade.car.list`), `music_codes`, `music_tracks` (`music_count × 8` B), `music_titles`, `movie_clips` (`movie_count × 8` B, `(offset, sectors)` pairs in `STREAM.DAT`), and `env_strings` (NUL-terminated `KEY=VALUE` strings queried by `crt_getenv()`). |

## Car and parts database (`CARINF.DAT`)

On disc, `CARINF.DAT` starts directly with a bare forward-LZ77 compressed stream (no `@(#)GT-ARC` or `@(#)GT-ZIP` header at offset 0). Decompressing the retail files yields 515,508 B (JP), 483,804 B (US), and 483,828 B (EU).

The expanded buffer begins with a 16-byte `struct DbHdr` (`include/parts/part_table.h`) followed by a directory of 39 active 12-byte `DbEnt` slots (`0..38`, with room for 40 slots; table byte offset at `+0x00`). Each sub-table opens with a `0x18`-byte `struct Tab` (`+0x0E` = `u16 count`, `+0x10` = target pointer to `PackedText`, `+0x14` = `int stride`) followed at `+0x18` by 1-based fixed-stride rows. `table_row()` (`src/common/memory/table_row.c`) computes `db + directory[table].off + 0x18 + (id - 1) * stride`.

Direct inspection of the expanded retail archives yields all 39 `@(#)` table tags (omitting the `"@(#)"` prefix) and exact row strides:

| Retail directory index | Disc `@(#)` tags in index order | Row strides in bytes (JP → West where different) |
| --- | --- | --- |
| 0–12 | `EQUIP` presets (13 tables) | 108 |
| 13, 14 | `SPEC`, `ADJUST` | 448 → 424; 20 |
| 15–19 | `BALANCE`, `BRAKE`, `BRKCTRL`, `CLUTCH`, `COMPRES` | 32, 24, 28, 28 → 24, 24 |
| 20–25 | `COMPUTE`, `DISPLAC`, `FLYWHEL`, `GEAR`, `INCOOL`, `LWEIGHT` | 36 → 32, 32, 24 → 20, 72 → 68, 36 → 32, 20 |
| 26–30 | `MUFFLER`, `NATUNE`, `POLISH`, `PRPSHFT`, `RACING` | 40 → 36, 36, 32, 24 → 20, 32 |
| 31–35 | `STABILZ`, `STABILZ`, `SUSPENS`, `TIRE`, `TURBINE` | 24 → 20, 24 → 20, 76 → 72, 24 → 20, 60 → 56 |
| 36–38 | `TIRECMP`, `TIRESIZ`, `COLOR` | 200, 8, 84 |

Three structural details separate retail `CARINF.DAT` from naïve assumptions:

- `SPEC` (index 13) holds 175 rows in Japan and 178 rows in North America and Europe, distinct from `SYSTEM.DAT`'s `car_count` (338 JP / 344 US and EU).
- Index 19 (`0x13`, `COMPRES`) exists in the directory with stride 24 but holds 0 rows on all three retail discs. In unmatched comparison demo specimens, an earlier `COMPRES` table held 113 rows at stride 36 linked to saved-car offset `+0x0C` (and `ADJUST` to `+0x02`), so table indices should be matched by `@(#)` tag rather than transferred from demos by index alone.
- Twelve tuning categories (indices 18, 20, 22, 23, 24, 26, 29, 31, 32, 33, 34, and 35) drop one trailing 4-byte word in the West (`int tail[2]` vs Japan's `int tail[3]`). Unmatched March 1998 demos still carry Japan's 448-byte `SPEC` stride.

## Pre-tokenized binary HTML pages (`*.HTM` in `MENU_RAW.ARC` entry 5)

`load_menu_page()` (`src/GTMENU/graphics/flush_menu_frames.c`) and `parse_tag_*` (`src/GTMENU/pages/page_tag_parse.c`..`src/GTMENU/pages/page_tag_table_parse.c`) skip a `0x10`-byte header and walk tokens until `0x00`. Each opcode byte encodes `closing = (byte & 0x80) != 0` and `tag_id = byte & 0x7F`, dispatching 23 explicit non-text opcode cases (`0x01` `<A>`, `0x05` `<AREA>`, `0x09` `<BASEFONT>`, `0x0D` `<BODY>`, `0x0E` `<BR>`, `0x0F` `<CAPTION>`, `0x17` `<DIV>`, `0x18` `<DL>`, `0x1B` `<FONT>`, `0x1C` `<H*>`, `0x1E` `<FRAMESET>`, `0x27` `<HR>`, `0x29` `<IMG>`, `0x2F` `<MAP>`, `0x33` `<OL>`, `0x34` skip-byte, `0x35` `<P>`, `0x3A` `<LI>`, `0x40` `<TABLE>`, `0x41` `<TD>`, `0x44` `<TH>`, `0x46` `<TR>`, `0x49` `<UL>`), inline text opcode `0x42` (`read_page_string()`), and a default 1-byte node path for any other tag byte.

Tag payloads are tag-specific rather than uniform. Most opening tags carry an 8-bit or 16-bit attribute presence bitmask followed by only present attributes (little-endian `s16`, 24-bit RGB `read_u24_le()`, or length-prefixed strings), but `<AREA>` (`0x05`, `src/GTMENU/pages/page_tag_parse.c`) uses no attribute mask and reads five fields in fixed order:

1. 8-bit opcode (`0x05`),
2. 8-bit `shape` (`1` = `AREA_RECT`, `2` = `AREA_CIRCLE`),
3. dummy `s16` (read and discarded),
4. geometry: four `s16`s `(left, top, right, bottom)` in `coords.s[0..3]` for `AREA_RECT`, or three `s16`s `(cx, cy, radius)` in `coords.s[2]`, `coords.s[3]`, `coords.s[0]` for `AREA_CIRCLE`,
5. length-prefixed `href` string (`read_page_string()`).

## Car assets (`CAR.DAT`), course header (`COURSE.DAT`), and movie sectors (`STREAM.DAT`)

- `CAR.DAT` (`src/GTMENU/cars/car_file_slots.c`, `car_file_set_base.c`): inside its `@(#)GT-ARC` container, each car occupies two consecutive entries. `2 * (id + car_file_base)` holds `CarTexFile` (32-byte header, two 32-byte metadata blocks `blk0`/`blk1`, raw pixel data at `+0x60`, and consecutive `0x200`-byte CLUT palettes starting at `+0x8060`, one per paint color), and `2 * (id + car_file_base) + 1` holds the 3D body, wheel, and shadow geometry. `car_file_base` is `0` for stock cars and `car_count` for Racing Modification bodies.
- `COURSE.DAT` (`CourseData` in `src/GTMAIN/course_data.h`, fixed up in place by `course_set_pointers()` in `src/GTMAIN/course/course_sectors.c`): `+0x10` `nodes` (`TrackNodes`), `+0x14` `models` (`ModelTable`), `+0x18` `camera_events` (`CameraEventList`), `+0x1C` `gap_point_count`, `+0x20` `gap_points[8]`, `+0x40` `grid_origin[3]`, `+0x4C` `grid_angle` (4096 = 360°), `+0x50` `grid_pos[16][3]`, and `+0x110` `objects[33]` (first 32 visibility-masked, index 32 always drawn).
- `STREAM.DAT` (`MovieSectorHeader`, `src/GTOS/graphics/movie_ring.c`, `src/GTEND/movie/movie_ring.c`): video chunks sit in Mode 2 Form 1 sectors (submode `0x48`, Form 2 bit `0x20` clear) interleaved with Form 2 XA audio sectors. Each Form 1 sector carries an 8-byte XA subheader followed by 2,048 bytes of user data: a 32-byte `MovieSectorHeader` (`u16 magic = 0x0160`, `u16 type = 0x5349` `"IS"`, `u16 sector`, `u16 sectors`, `u32 frame`, `unsigned char pad_0[4]`, `u32 last_frame` masked with `0x3FFFFFFF`, `unsigned char pad_1[12]`; mirrored by `StrHdr` in `src/GTEND/movie/movie_ring.c`) and 504 words (2,016 B) of custom MDEC frame data (the CD reader pulls 10 words covering subheader + header, then 504 words of video).

```bitfield
v1
word bits=32 endian=little title="CARINF.DAT 32-bit part application bytecode (include/parts/apply_part_commands.inc)"
field name="dst_offset (CarSpec, 10-bit)" bits=0..9 role=addr fill=light
field name="src_offset (part row, 10-bit)" bits=10..19 role=addr fill=white
field name="width / subtable code" bits=20..23 role=count fill=light
field name="opcode (0=END, 1=COPY, 2=SCALE)" bits=24..31 role=flag fill=solid
```

## Memory Card save, setting, and replay formats

The Memory Card file is not a raw dump of SPU RAM, and every EDC below is a deterministic corruption check rather than encryption or authentication:

- Directory frame (`McDirFrame`, `include/memcard/mc_dir_frame.h`): card sectors 1–15 describe blocks 1–15 (`state = 0x51` for a file's initial block, `int size`, `short next` chain ending at `-1`, `char name[22]`).
- Garage save (`*GT`, 5 blocks: `BISCPS-10045GT`, `BASCUS-94194GT`, `BESCES-00984GT`): on save (`src/GTMENU/garage_save.h`, `save_pack_buf.c`, `save_checksum_ok.c`), `GTMENU` copies the live payload, increments each owned car code back to 1-based storage in the copy, and computes the 32-bit EDC. On load (`src/GTOS/cd/game_data_pack.c`), `GTOS` accepts the record only if the word at `+0x6BA4` matches the EDC over `[0, 0x6BA4)` and only then copies `0x6BA8` bytes into RAM.
- Car settings (`*CS`, 2 blocks, `struct SettingData`, `include/tuning/setting.h`): `0x3864` (14,436) bytes total: `0x200`-byte PlayStation `SC` header/icon, 120 × 116-byte `SettingEntry` slots at `+0x0200` (`char name[18]`, `char data[96]`, `short used`), and the 4-byte `edc` at `+0x3860` covering `[0, 0x3860)` (`setting_update_edc()`, `setting_verify_edc()`).
- Replay / ghost (`*RT`, variable blocks, `src/GTMAIN/replay/replay_edc.c`, `src/GTMAIN/input_stream.h`): the `0x1780`-byte replay header zeroes its EDC field at `+0x1708` while computing the EDC over `0x1780` bytes (verifying header integrity, not necessarily trailing input-stream payload frames). Following the header, `struct InputStream` stores delta-masked RLE controller frames (header bits 3–6 flag `{ pad_flags, buttons, steer, pedals }` with 4-bit throttle/brake nibbles; bits 0–2 plus an optional bit-7 1-to-4-byte prefix code encode repeat count; see [systems/race-flow-and-replay.md](systems/race-flow-and-replay.md)).

## Verification boundary

Header offsets, pointer fixups, decompression bitstreams, EDC ranges, and parser dispatch rules are verified directly from matched C and assembly across all fifteen executables. File sizes, cross-region file identities, `PSLZ` unpacking, `MENU_IMG.ARC` outer/inner counts, `STREAM.DAT` / `MUSIC.DAT` XA submodes, and the expanded 39-entry `CARINF.DAT` tag and stride tables are verified directly against the three retail disc images. Sub-record schemas inside `SOUND.DAT`, `BG.DAT`, `GAMEMENU.DAT`, `PITMENU.DAT`, `TITLE.DAT`, `GAMEFONT.DAT`, and `MESSAGES.DAT` remain documented at the container level above.
