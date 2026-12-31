# Compression codecs and retail disc layout

Gran Turismo stores its three retail releases (`SCPS-10045`, `SCUS-94194`, `SCES-00984`) on single-track MODE2/2352 CD-ROMs with all 22 (Japan) or 26 (North America and Europe) files directly in the ISO 9660 root directory — unlike *Gran Turismo 2* and *Gran Turismo 3*, there is no `GT.VOL` virtual filesystem. Across those files, Polyphony reuses one core LZ77 token format in three operational variants (`PSLZ` backward self-extractors, `@(#)GT-ZIP` in-memory assets, and streaming 32 KiB ring-buffered `@(#)GT-ARC` entries) alongside a GTE `LZCS`-accelerated MDEC bitstream codec and Mode 2 Form 1 / Form 2 XA interleaving.

## One LZ77 token grammar across three decoders

All executable packing (`PSLZ`), embedded splash/UI blobs (`@(#)GT-ZIP`), bare `CARINF.DAT`, and compressed `@(#)GT-ARC` members share the same byte-aligned flag-and-token grammar, differing only in direction (backward vs forward), container header, and input buffering:

```bitfield
v1
word bits=24 endian=little title="Shared LZ77 match token (flag bit = 1): short (2 B, dist 1..128) vs long (3 B, dist 1..32,768)"
field name="len_raw (len = byte0 + 3)" bits=0..7 role=count
field name="dist_lo / dist_hi[6:0]" bits=8..14 role=count fill=light
field name="long_flag (0=1 B, 1=2 B)" bits=15..15 role=flag fill=solid
field name="dist_lo (present iff long_flag=1)" bits=16..23 role=count fill=hatch
```

Each flag byte governs up to 8 tokens LSB first (`bit 0` to `bit 7`):

- **`flag_bit == 0` (literal):** copies one raw byte.
- **`flag_bit == 1` (back-reference match):** `len = byte0 + 3` (`3..258` bytes). If `(byte1 & 0x80) == 0`, `dist = (byte1 & 0x7F) + 1` (`1..128`); if bit 7 is set, a third byte supplies the low 8 bits for `dist = (((byte1 & 0x7F) << 8) | byte2) + 1` (`1..32,768`).

### Variant 1: Backward self-extracting `PSLZ` executables

All fifteen executables on disc are packed in place with `PSLZ` ([../formats.md](../formats.md#self-extracting-executable-wrapper-pslz)). Each carries a 7-word (`0x1C`-byte) descriptor at `pc0 - 0x1C` beginning with ASCII `"PSLZ"` (`0x5A4C5350`) and a 92-word (`0x170`-byte) MIPS I stub at `pc0`:

1. The stub copies `0x18C` bytes (descriptor + stub) to word 4 (the exclusive unpacked end, e.g. `0x80033000` for Japanese `BOOT`) and jumps into the relocated copy.
2. Reading backward from word 3 (`packed_last`) and writing backward from word 1 (`unpacked_last`), it expands matches downward from `dst + dist` until `src >= dst`, leaving the untouched prefix below `dst` intact in place.
3. Finally, it invokes BIOS `A(0x44)` (`FlushCache`) and jumps to word 6 (`0x80010000`).

One greedy backward encoder configuration reproduces all fifteen packed disc SHA-256 digests verbatim ([../findings.md](../findings.md#self-extracting-pslz-executable-packer)): 3-byte matches are emitted only within the 1-byte distance (`<= 128` B), hash-chain probes cap at 128 candidates (32 once a `>= 8`-byte match is found) and terminate immediately at `>= 128` bytes, and `t_size` rounds up to 2,048-byte CD sectors (`d_addr` records the rounded end and `d_size` the trailing zero padding).

### Variant 2: Forward `@(#)GT-ZIP` and bare `CARINF.DAT` (`src/common/cd/gtzip_decompress.c`)

`gtzip_unpack()` (`src/common/cd/gtzip_unpack.c`) validates the 16-byte `"@(#)GT-ZIP\0\0"` header (little-endian uncompressed length at `+0x0C`) and invokes `gtzip_decompress(dst, src, rem)` (`src/common/cd/gtzip_decompress.c`). Bare `CARINF.DAT` invokes `gtzip_decompress()` directly without a header (expanding 136,839 B -> 515,508 B JP, 135,319 B -> 483,804 B US, 135,382 B -> 483,828 B EU).

Inside `gtzip_decompress()`, each token starts with an unaligned half-load (`PSX_LWR(w, src, 0)` from `include/hw/psx_intrinsics.h`), completing the 32-bit word with `PSX_LWL(w, src, 2)` only on match bits. For non-overlapping copies (`dist >= 4`), an unaligned 4-byte fast loop (`PSX_LWR`/`PSX_LWL` + `PSX_STORE_UNALIGNED32`) copies four bytes per iteration before a byte loop handles tails and short RLE-like matches (`dist < 4`).

### Variant 3: 32 KiB stack-ring streaming LZSS (`src/common/cd/cd_read_lz_stream.c`)

When an `@(#)GT-ARC` header carries bit 15 (`ARCHIVE_COMPRESSED = 0x8000`), `archive_read_entry()` (`src/common/cd/archive_read_entry.c`) decompresses directly off the CD-ROM through `cd_read_lz_stream()` (`src/common/cd/cd_read_lz_stream.c`, `include/cd/cd_read_lz_stream.inc`):

- Allocates a 32 KiB stack ring (`unsigned char ring[16][2048]`) fed by CD-ready interrupt `cd_lz_sector_cb()` (`src/GTMENU/cd/cd_search_file.c`), pausing CD streaming whenever all 16 ring slots fill.
- Starts at sector `base_sector + (entry.offset >> 11)` and intra-sector byte `entry.offset & 0x7FF`, consuming compressed bytes across sector boundaries while reading back-reference matches directly from previously written destination RAM (`dst - dist`).
- Regional recovery differs in `cd_lz_wait_sector()`: Japan returns `-1` if streaming halts with zero buffered sectors, whereas North America and Europe loop and restart streaming at `g_gtmenu_cd_cur_sector_lba`, aborting with `-1` only when lid-open (`status == 4`) is reported.

## `@(#)GT-ARC` archives and Western nested `MENU_IMG.ARC`

Seven retail disc containers (`CAR.DAT`, `CARCADE.DAT`, `COURSE.DAT`, `MENU_IMG.ARC`, `MENU_RAW.ARC`, `ARCADE.DAT`, `ARCADE2.DAT`) use the `@(#)GT-ARC` format (`include/cd/archive.h`, `src/common/cd/archive_read_header.c`): a 16-byte header (`tag[12]`, `u16 flags`, `u16 count`) followed by `count` 12-byte `{ u32 offset, u32 comp_size, u32 size }` entries (`header_bytes = count * 12 + 16`).

```mermaid
flowchart TD
    RAW["MENU_RAW.ARC (loaded in RAM at g_gtmenu_raw_arc_base)"]
    E0["Entry 0 (+0x10): newline HTML page names (1,045 JP / 1,043 West)"]
    E1["Entry 1 (+0x1C): newline image/resource names (starts with gt.ins)"]
    E4["Entry 4: UsedCarLot (60 ten-day cycles × 6 JP makers)"]
    E5["Entry 5 (+0x4C): compressed binary HTML pages (*.HTM)"]
    IMGJP["JP MENU_IMG.ARC (25.07 MB): flat @(#)GT-ARC (flags=0x8001, 1,148 members)"]
    IMGW["US/EU MENU_IMG.ARC (121.24 MB): outer @(#)GT-ARC (flags=0x0001, count=6)"]
    INNER["6 inner @(#)GT-ARC sub-archives (1,043 members each): idx 0 = US, idx 1..5 = EU En/Fr/De/Es/It"]

    RAW --> E0 --> E5
    RAW --> E1
    RAW --> E4
    E1 -->|"JP flat lookup"| IMGJP
    E1 -->|"West menu_img_open(): (entries[lang].offset >> 11) + base_lba"| IMGW --> INNER
```

Note the live self-allocating bug in `archive_read_header()` (`src/common/cd/archive_read_header.c`): when `buf == 0 && size == 0` (used by `menu_img_open()`), it reads one 2,048-byte sector into `char sector[2048]` on the stack, allocates `size = count * 12 + 16` bytes, and executes `crt_memcpy(buf, sec, size)` **before** reading sectors beyond byte 2,048. On Japanese `MENU_IMG.ARC` (1,148 entries, `size = 13,792` B), that copy over-reads 11,744 bytes past `sector[2048]` and wraps 11,264 bytes past `0x80200000` through the PlayStation's 8 MiB RAM mirror before `cd_read_sync()` overwrites bytes `[2048..13792)` ([../findings/compiler-forensics-and-shiftability.md](../findings/compiler-forensics-and-shiftability.md#five-portability-and-hardware-timing-hazards-exist-in-the-matched-retail-binaries)).

## Retail disc volume layout and regional deltas

All three discs place files in the ISO 9660 root directory (`GRAN_TURISMO`), pairing Form 1 data/video sectors (2,048 B user payload, submode bit `0x20` clear) with Form 2 CD-XA audio sectors (2,324 B user payload inside 2,336-byte Mode 2 bodies, submode bit `0x20` set):

| Storage region / file group | Japan (`SCPS-10045`, 544.5 MB) | North America (`SCUS-94194`, 693.7 MB) | Europe (`SCES-00984`, 690.2 MB) |
| --- | --- | --- | --- |
| Packed executables (5 `PSLZ` files) | 1.16 MB total (`GTOS` 389 KiB, `GTEND` 82 KiB) | 1.07 MB total (`GTOS` 223 KiB, `GTEND` 109 KiB) | 1.08 MB total (`GTOS` 225 KiB, `GTEND` 109 KiB) |
| Core data (`CAR.DAT`, `COURSE.DAT`, `SOUND.DAT`, `CARCADE.DAT`) | 54.43 MB | 54.70 MB (`CARCADE`, `COURSE`, `SOUND` identical to EU) | 54.70 MB |
| Menu containers (`MENU_IMG.ARC`, `MENU_RAW.ARC`) | 25.59 MB (flat `MENU_IMG.ARC`) | 121.53 MB (6 nested language packs) | 121.53 MB (6 nested language packs) |
| Western externalized UI (`GAMEFONT.DAT`, `MESSAGES.DAT`, `TITLE.DAT`) | Absent (compiled inside `GTOS.EXE`) | 485 KiB (byte-identical to EU) | 485 KiB (byte-identical to US) |
| Interleaved streams (`MUSIC.DAT` Form 2 + `STREAM.DAT` Form 1/2) | 446.49 MB (75,556 + 115,580 sectors) | 452.79 MB (78,248 + 115,585 sectors) | 449.38 MB (76,788 + 115,585 sectors) |
| Outer-edge `MEASURE.QA` (`f4c77051...`) | Absent | 27,648,000 B at LBA 281,277 | 27,648,000 B at LBA 279,820 |

For complete byte-level file tables, `SYSTEM.DAT` (`@(#)GTENV`) pointer fixups, and the 39-table `CARINF.DAT` schema, see [../formats.md](../formats.md); for runtime ISO 9660 directory walks and CD-XA streaming callbacks, see [disc-and-streaming.md](disc-and-streaming.md).

Proof: `src/common/cd/gtzip_unpack.c` (`gtzip_unpack`), `src/common/cd/gtzip_decompress.c` (`gtzip_decompress`), `src/common/cd/cd_read_lz_stream.c` (`cd_read_lz_stream`), `include/cd/archive.h`, `src/common/cd/archive_read_header.c` (`archive_read_header`), `src/common/cd/archive_read_entry.c` (`archive_read_entry`), `src/GTMENU/cd/cd_search_file.c` (`cd_lz_sector_cb`, `cd_lz_wait_sector`), `src/GTMENU/ui/menu_img_open.c` (`menu_img_open`).
