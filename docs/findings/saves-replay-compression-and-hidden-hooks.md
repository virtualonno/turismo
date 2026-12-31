---
schema: monograph.findings.v1
slug: saves-replay-compression-and-hidden-hooks
title: Save EDC flaws, replay RLE limits, and hidden developer hooks
kind: mechanics
status: evidenced
basis: [source, build-diff]
builds: [japan, usa, europe]
order: 70
---

# Save EDC flaws, replay RLE limits, and hidden developer hooks

Every persistent structure in Gran Turismo — cross-executable `GtosSpuState` in SPU RAM, `*GT` career saves, `*CS` car settings, `*RT` replay headers, and individual replay payloads — relies on one duplicated 32-bit checksum (`calc_edc()` / `state_checksum()` / `compute_state_checksum()` / `gtos_state_checksum()`) whose lower 16-bit CRC-16 loop contains a non-linear bitwise-OR defect (`crc |= (b >> 7) & 1` *after* `crc ^= 0x11021`). Because `0x11021` sets bit 0 whenever the shifted MSB is `1`, half of all incoming data bits are silently swallowed by the CRC-16 half, causing adjacent strings such as `"GT01"` (`0xBBA6A597`) and `"GT00"` (`0xBAA5A597`) to collide identically on low-16 `0xA597`. Compounding that flaw, `replay_header_verify_edc()` zeroes `header->edc` before verification and restores it only on success, permanently clobbering the stored word on any failed check.

Reading the matched Memory Card drivers, replay stream codec, and UI/race control loops across all fifteen retail executables (`BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` in Japan, North America, and Europe) further documents four asynchronous `LIBCARD` FSM edge cases, an unzeroed garage compaction tail (`garage_remove_car()`) and 3 unreset `owned_parts` bytes (`0x425` vs. `0x428` in `save_state_reset()`), the exact zero-margin `8183 + 9 = 8192`-byte replay buffer bound (`45.47 s` active-analog ceiling at 60 Hz Hi-Fi) plus an off-by-one final-frame playback drop in `input_stream_play()`, a stripped developer license/event bypass (`force = 0` that still calls `get_pad_state(0)`), five live RAM debug flags alongside seven unused bytes, a dead replay-angle camera branch truncated to `unsigned char`, seven Japan-only no-op split hooks, a European Options BGM loop-counter clobber bug (`i = font_text_width_spaced(...)`), an uncalled-function inventory across all five programs, and a direct source proof refuting rumored retail cheat-code sequences.

## Summary of findings

| Subsystem | Proven behavior | Scope |
| --- | --- | --- |
| 32-bit EDC non-linear OR defect | `crc |= (b >> 7) & 1` runs *after* `crc ^= 0x11021`, swallowing ~50% of message bits (`"GT01"` `0xBBA6A597` and `"GT00"` `0xBAA5A597` collide on `0xA597`). | All builds (all 5 EXEs) |
| Destructive `replay_header_verify_edc()` | Clears `header->edc = 0` before hashing and writes back the saved value only on equality, leaving `0` in RAM on mismatch. | All builds (`GTOS`, `GTMAIN`) |
| 11-state `LIBCARD` FSM & nibble priority | Dual-nibble `HwCARD`/`SwCARD` events decode with strict priority `ERROR > TIMOUT > NEW > IOE > BUSY`, with four edge cases across double-poll, `EvSpNEW`, `mc_close_file()`, and raw-sector drains. | All builds (`GTOS`, `GTMENU`, `GTMAIN`) |
| Garage compaction & `owned_parts` tail | `garage_remove_car()` leaves a stale copy of the removed last car past `count - 1`; `save_state_reset()` zeroes only `0x425` of `0x428` `owned_parts` bytes (leaving 3 trailing bytes uncleared). | All builds (`GTMENU`) |
| Replay RLE buffer & final-frame drop | Runs span `1–9` B; `n >= 8184` guarantees `8183 + 9 = 8192` exact fit (`45.47 s` ceiling for 3 B/frame 60 Hz analog driving); `input_stream_play()` decrements before checking `0`, dropping frame `L - 1`. | All builds (`GTMAIN`) |
| Stripped `force = 0` bypass & cheat rumors | `dispatch_race_command()` still calls `get_pad_state(0)` before `force = 0`, proving stripped debug bypasses; zero retail cheat-code scanners exist in any of the 15 EXEs. | All builds |
| Dead camera, JP split hooks & EU BGM bug | `(unsigned char)(buttons & 0x100)` kills `camera_update_replay_angle()`; JP retains 7 no-op split hooks; EU `option_draw_page()` clobbers `i` with `font_text_width_spaced()`, measuring only BGM item 0. | All / JP / EU |

## Custom 32-bit EDC checksum, bit-swallowing collision, and destructive verification

### Putting `crc |= (b >> 7) & 1` after `crc ^= 0x11021` swallows half of all message bits and lets `"GT01"` collide with `"GT00"`

All five executables link identical copies of the same 32-bit checksum routine (`state_checksum()` in `src/BOOT/input/pad_vsync.c`, `calc_edc()` in `src/GTOS/memcard/mc_io.c` and `src/GTMAIN/save/mc_driver_core.c`, `compute_state_checksum()` in `src/GTMENU/save/mc_driver.c`, and `gtos_state_checksum()` in `src/GTEND/system/vsync_dispatch.c`). Seeding `sum = 0xAAAA` and `crc = 0x3770`, each byte updates `sum` in the upper 16 bits (`sum += b; sum ^= b << 8;`) and shifts eight MSB-first bits through polynomial `0x11021` in the lower 16 bits:

```c
for (j = 0; j < 8; j++) {
    crc <<= 1;
    if (crc & 0x10000) {
        crc ^= 0x11021;
    }
    crc |= (b >> 7) & 1;
    b <<= 1;
}
```

Because bit 0 of `0x11021` is `1`, every iteration where `crc & 0x10000` fires leaves bit 0 of `crc` set to `1`. The subsequent `crc |= (b >> 7) & 1` therefore evaluates `1 | 1 = 1` and `1 | 0 = 1` identically — **completely erasing the incoming message bit** on ~50% of all bit steps (whenever the prior CRC MSB was `1`). Only the upper 16-bit add-and-XOR accumulator `sum` distinguishes two payloads whose differing bits fall on `crc & 0x10000` steps.

Constructed byte-by-byte trace (verified directly against `calc_edc()` on the 4-byte ASCII inputs `"GT01"` and `"GT00"`):

| Byte step | Input byte | `"GT01"` `sum` (hi 16) | `"GT01"` `crc` (lo 16) | `"GT00"` `sum` (hi 16) | `"GT00"` `crc` (lo 16) | Bit-step note |
| ---: | --- | --- | --- | --- | --- | --- |
| Init | — | `0xAAAA` | `0x3770` | `0xAAAA` | `0x3770` | Fixed seeds (`0xAAAA`, `0x3770`) |
| `0` | `'G'` (`0x47`) | `0xEDF1` | `0x36F7` | `0xEDF1` | `0x36F7` | Identical prefix |
| `1` | `'T'` (`0x54`) | `0xBA45` | `0xA1D5` | `0xBA45` | `0xA1D5` | Identical prefix |
| `2` | `'0'` (`0x30`) | `0x8A75` | `0x70DB` | `0x8A75` | `0x70DB` | Identical prefix |
| `3` | `'1'` (`0x31`) vs. `'0'` (`0x30`) | `0xBBA6` | **`0xA597`** | `0xBAA5` | **`0xA597`** | On bit `j = 7`, `crc & 0x10000` fires -> `crc ^= 0x11021` sets bit 0 to `1`, swallowing LSB `1` vs. `0` |
| **Final** | — | **`0xBBA6A597`** | (`lo = 0xA597`) | **`0xBAA5A597`** | (`lo = 0xA597`) | **Exact low-16 CRC-16 collision** |

Across the five programs, this single checksum protects five distinct binary structures:

| Structure | File / transfer medium | Covered byte span | Checksum word offset | Verification quirk |
| --- | --- | --- | --- | --- |
| `GtosSpuState` | SPU RAM `0x2000..0xD3BF` (`Exec` handoff) | `[0, 0xB394)` JP / `[0, 0xB398)` West | `+0xB394` JP / `+0xB398` West | Trailing pad transferred, not hashed; mismatch zeroes state and restores magic. |
| `GarageSave` (`*GT`) | 5-block Memory Card career save | `[0, 0x6BA4)` | `+0x6BA4` | Packed with 1-based `GarageCar::code++` before hashing (`save_pack_buffer()`). |
| `SettingData` (`*CS`) | 2-block Memory Card car settings | `[0, 0x3860)` | `+0x3860` | Covers `0x200` `SC` header plus all `120 × 116` B `SettingEntry` slots. |
| `ReplayFileHeader` (`*RT`) | Replay file header (`0x1780` B = 47 sectors) | `[0, 0x1780)` with `+0x1708` zeroed | `+0x1708` | **Destructive verify:** `replay_header_verify_edc()` leaves `header->edc = 0` on failure! |
| `ReplayDirEntry` payload | Variable 128-byte replay sectors (`blocks << 7`) | `[0, blocks * 128)` | `ReplayDirEntry::edc` | Checked in `load_replay()` and `replay_archive_load_by_name()`. |

In both `src/GTMAIN/replay/replay_edc.c` and `src/GTOS/replay/replay_dir.c`, `replay_header_verify_edc()` saves `edc = header->edc`, overwrites `header->edc = 0`, hashes all `sizeof(ReplayFileHeader)` (`0x1780`) bytes, and restores `header->edc = edc` exclusively inside the `if (edc == calc_edc(...))` branch. Any failed verification leaves `header->edc` overwritten with `0` in the caller's RAM buffer.

Basis: source
Builds: japan; usa; europe
Proof: `src/BOOT/input/pad_vsync.c`, `state_checksum()`, `src/GTOS/memcard/mc_io.c`, `calc_edc()`, `src/GTMENU/save/mc_driver.c`, `compute_state_checksum()`, `src/GTMAIN/save/mc_driver_core.c`, `src/GTEND/system/vsync_dispatch.c`, `gtos_state_checksum()`, `src/GTMAIN/replay/replay_edc.c`, `replay_header_verify_edc()`, `src/GTOS/replay/replay_dir.c`, `src/GTMAIN/save/mc_setting_load.c`, `setting_update_edc()`, `setting_verify_edc()`, `src/GTOS/replay/load_replay.c`, `load_replay()`, `src/GTOS/replay/replay_archive_load.c`, `replay_archive_load_by_name()`.

## Eleven-state `LIBCARD` FSM, event priority, and garage packing leftovers

### Dual-nibble BIOS event decoding enforces `ERROR > TIMOUT > NEW > IOE > BUSY` across 11 states with four edge cases

`GTOS` (`src/GTOS/memcard/mc_io.c`), `GTMENU` (`src/GTMENU/save/mc_driver.c`), and `GTMAIN` (`src/GTMAIN/save/mc_driver_core.c`) run identical 11-state non-blocking Memory Card state machines (`MC_STATE_IDLE = 0` through `MC_STATE_SECTOR_WRITE = 10`). `mc_open_events()` (`src/GTMAIN/system/vsync_system.c`) binds eight PlayStation BIOS interrupt callbacks into one 16-bit flag word (`HwCARD` in low nibble `0x0F`, `SwCARD` in high nibble `0xF0`):

```bitfield
v1
word bits=8 endian=little title="g_gtmain_mc_event_flags dual-nibble BIOS event mask (src/GTMAIN/system/vsync_system.c)"
field name="Hw IOE" bits=0..0 role=flag fill=white
field name="Hw ERR" bits=1..1 role=flag fill=solid
field name="Hw TMO" bits=2..2 role=flag fill=light
field name="Hw NEW" bits=3..3 role=flag fill=hatch
field name="Sw IOE" bits=4..4 role=flag fill=white
field name="Sw ERR" bits=5..5 role=flag fill=solid
field name="Sw TMO" bits=6..6 role=flag fill=light
field name="Sw NEW" bits=7..7 role=flag fill=hatch
```

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> CARD_INFO : _card_info (Sw 0xF0)
    CARD_INFO --> CARD_CLEAR : EvSpNEW (Sw)
    CARD_INFO --> CARD_LOAD : EvSpIOE & loaded==0
    CARD_INFO --> IDLE : EvSpIOE & loaded==1 / ERR / TMO
    CARD_CLEAR --> CARD_LOAD : EvSpIOE (Hw) & loaded==0
    CARD_LOAD --> IDLE : EvSpIOE (loaded=1) / ERR / TMO / NEW->ABORT(5)
    IDLE --> FILE_READ : open 0x8001 + read (Sw 0xF0)
    IDLE --> FILE_WRITE : open 0x8002 + write (Sw 0xF0)
    FILE_READ --> IDLE : auto close(fd) on non-BUSY
    FILE_WRITE --> IDLE : auto close(fd) on non-BUSY
    IDLE --> ERASE : erase (Hw 0x0F)
    IDLE --> FORMAT : format (Hw 0x0F)
    IDLE --> RENAME : rename (Hw 0x0F)
    IDLE --> SECTOR_READ : _card_read (Hw 0x0F)
    IDLE --> SECTOR_WRITE : _card_write (Hw 0x0F)
    ERASE --> IDLE
    FORMAT --> IDLE
    RENAME --> IDLE
    SECTOR_READ --> IDLE
    SECTOR_WRITE --> IDLE
```

States `CARD_INFO`, `CARD_LOAD`, `FILE_READ`, and `FILE_WRITE` mask `events & 0xF0` (`SwCARD`); states `CARD_CLEAR`, `ERASE`, `FORMAT`, `RENAME`, `SECTOR_READ`, and `SECTOR_WRITE` mask `events & 0x0F` (`HwCARD`). Both feed `mc_decode_event_status()` (`src/common/input/mc_decode_event_status.c`), which tests bits in fixed priority order: `0x22` (`ERROR` -> `2`) > `0x44` (`TIMOUT` -> `3`) > `0x88` (`NEW` -> `4`) > `0x11` (`IOE` -> `1`) > `0` (`BUSY`). Four non-obvious edge cases govern transitions:

1. **Same-tick double-poll on `CARD_LOAD`:** `mc_step()` (`mc_poll_state_gtmenu()` in `GTMENU`) immediately re-invokes its inner poll when `state == MC_STATE_CARD_LOAD && last_status == MC_STATUS_OK`, allowing a fast BIOS `_card_load` completion to settle back to `IDLE` within one frame instead of stalling an extra VSync.
2. **State-gated `EvSpNEW` recovery:** Receiving `MC_STATUS_NEW_CARD` (`4`) triggers BIOS `_card_clear` only in `MC_STATE_CARD_INFO`. In any other active state (such as a card swap mid-read, mid-write, or during `CARD_LOAD`), the FSM aborts to `IDLE` and rewrites status from `4` to `5` (`MC_STATUS_NEW_CARD_ABORT` / `MC_IO_STAT_UNFORMATTED`).
3. **`mc_close_file()` state overwrite before status dispatch:** When `FILE_READ` (`6`) or `FILE_WRITE` (`8`) finishes (`status != MC_STATUS_BUSY`), `state = mc_close_file()` closes the file descriptor and sets `state = 0` *before* `switch (status)` executes. Because `0 != MC_STATE_CARD_LOAD`, completing a file operation with `card_loaded_flag == 0` automatically chains into BIOS `_card_load` rather than stopping at `IDLE`.
4. **Undrained raw-sector events and silent `open()` failures:** Unlike `mc_start_format()`, `mc_start_erase()`, `mc_start_rename()`, `mc_start_read()`, and `mc_start_write()`, neither `mc_start_read_sector()` nor `mc_start_write_sector()` drains `g_gtmain_mc_event_flags` before issuing BIOS `_card_read` or `_card_write`, leaving them exposed to stale low-nibble `HwCARD` flags. Separately, if `open()` returns `-1` inside `mc_start_read()`/`mc_start_write()`, the function resets `state = MC_STATE_IDLE` without updating `g_gtmain_mc_last_status`, leaving the prior status code intact.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/save/mc_driver_core.c`, `mc_step()`, `mc_close_file()`, `mc_start_format()`, `mc_start_erase()`, `mc_start_rename()`, `mc_start_read()`, `mc_start_read_sector()`, `mc_start_write()`, `mc_start_write_sector()`, `src/GTMENU/save/mc_driver.c`, `mc_poll_state_gtmenu()`, `src/GTOS/memcard/mc_io.c`, `src/common/input/mc_decode_event_status.c`, `mc_decode_event_status()`, `src/GTMAIN/system/vsync_system.c`, `mc_open_events()`.

### 1-based garage ID packing coexists with an unzeroed compaction tail and three unreset `owned_parts` bytes

On Memory Card save, `save_pack_buffer()` (`src/GTMENU/save/save_pack_buf.c`) copies `0x6BA8` bytes of live state into a staging buffer, increments `save->cars[i].code++` for `i = 0..save->count - 1` (converting 0-based `GTMENU` indices to 1-based card IDs), and signs `[0, 0x6BA4)`. On load, `save_unpack_car_ids()` (`src/GTMENU/save/save_state_access.c`) decrements `save->cars[i].code--` across `0..save->count - 1`. Two silent buffer leftovers ride along inside every saved `*GT` image:

- **Unzeroed garage compaction tail:** When selling a car, `garage_remove_car()` (`src/GTMENU/widgets/item_list.c`) shifts `cars[index + 1 .. count - 1]` and `prices[index + 1 .. count - 1]` down by one slot and decrements `state->garage.count--`, **without zeroing the vacated `cars[count - 1]` or `prices[count - 1]` slot**. Because `save_pack_buffer()` copies the entire `GarageSave` struct including inactive slots `count..99`, stale ghost records of previously sold cars persist verbatim on the Memory Card until overwritten by future purchases (and never have their `code` incremented or decremented since loops bound by `save->count`).
- **Three unreset `owned_parts` bytes:** `GtosSpuState::owned_parts` and `GarageSave::owned_parts` are `0x428` (`1,064`) bytes wide (`include/system/gtos_state.h`, `src/GTMENU/garage_save.h`), yet `save_state_reset()` (`src/GTMENU/widgets/item_list.c`) clears `crt_memset(save->owned_parts, 0, 0x425)` — omitting the final **3 bytes** (`+0x425..+0x427`).

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMENU/save/save_pack_buf.c`, `save_pack_buffer()`, `src/GTMENU/save/save_state_access.c`, `save_unpack_car_ids()`, `src/GTMENU/widgets/item_list.c`, `garage_remove_car()`, `save_state_reset()`, `include/system/gtos_state.h`, `src/GTMENU/garage_save.h`.

## Delta-masked RLE replay wire format, zero-margin buffer proof, and final-frame drop

### Replay frames pack into 1–9 byte delta-RLE packets with an exact `8183 + 9 = 8192` buffer ceiling and drop the last frame on playback

Gran Turismo stores replays deterministically as initial race headers plus compressed 4-byte controller frames (`pad_flags`, `buttons`, `steer`, and packed 4-bit `throttle | (brake << 4)` in `pedals`) inside `struct InputStream` (`src/GTMAIN/input_stream.h`, `src/GTMAIN/input/input_stream.c`). `reset_car_buffer()` clears `0x2018` (`8,216`) bytes: a 23-byte header (`length`, `remaining`, `repeat`, `ended`, `offset`, `size`, `flags`, `pad_flags`, `buttons`, `steer`, `pedals`) followed by an `8,192`-byte compressed payload buffer `data[0..8191]`.

Each emitted run in `input_stream_put_run()` starts with a 1-byte header whose bits `3..6` flag which of the four pad bytes changed since the previous run, bits `0..2` store the low 3 bits of `repeat`, and bit `7` (`0x80`) flags an extended 1-to-4-byte prefix-coded upper repeat count (`repeat >> 3`):

```bytefield
v1
bytes 9 endian=big title="Worst-case 9-byte InputStream delta-RLE packet (src/GTMAIN/input/input_stream.c)"
field name="header" offset=0 size=1 value="0xF8|r[2:0]" fill=solid
field name="pad_flags" offset=1 size=1 value="bit 3" fill=light
field name="buttons" offset=2 size=1 value="bit 4" fill=light
field name="steer" offset=3 size=1 value="bit 5" fill=light
field name="pedals" offset=4 size=1 value="bit 6" fill=light
field name="ext repeat (1-4 B, prefix 0/10/110/111)" offset=5 size=4 value="repeat >> 3" fill=hatch
```

Extended repeat upper values `q = repeat >> 3` use UTF-8-style prefix tags (`1 B`: `0xxxxxxx` for `q < 0x80`; `2 B`: `10xxxxxx xxxxxxxx` for `q < 0x4000`; `3 B`: `110xxxxx ...` for `q < 0x200000`; `4 B`: `111xxxxx ...` for `q >= 0x200000`), so a single packet spans anywhere from **1 byte** (header only, `repeat <= 7` with zero changed fields) to **9 bytes** (header + all 4 pad bytes + 4-byte extended repeat).

Constructed wire trace (evaluated from `input_stream_record()` and `input_stream_put_run()` across 13 frames of driving):

- **Frames `0..9` (initial full state held 10 frames, `repeat = 9`):** `analog = 0x06`, `buttons = 0x00`, `steer = 0x80`, `pedals = 0x0F` (full throttle). Frame 0 seeds `flags = 0x78` (all 4 fields). Frames `1..9` match, incrementing `repeat` to `9` (`low3 = 1`, `q = 9 >> 3 = 1 < 0x80` -> 1 extended byte `0x01`). Emitted when frame 10 changes: **6 bytes** `[F9, 06, 00, 80, 0F, 01]`.
- **Frame `10` (slight steer to `0x84`, held 1 frame, `repeat = 0`):** Only `steer` changed (`bit 5 = 0x20`). Emitted on frame 11: **2 bytes** `[20, 84]`.
- **Frame `11` (steer `0x88` + half brake `0x80`, `repeat = 0`):** `steer` + `pedals` changed (`0x20 | 0x40 = 0x60`). Emitted on frame 12: **3 bytes** `[60, 88, 80]`.

Two exact bounds follow directly from `input_stream.c`:

1. **Zero-margin `8183 + 9 = 8192` buffer safety and `45.47 s` 60 Hz active-analog ceiling:** At the end of `input_stream_put_run()`, `if (n >= 8184) stream->ended = 1;` halts recording. If the previous packet finished at `n = 8183` (the largest offset that keeps `ended == 0`), the next worst-case 9-byte packet writes bytes `8183..8191`, reaching `8183 + 9 = 8192` with **zero bytes of spare headroom** inside the `8,192`-byte buffer. Under continuous analog driving where both `steer` and `pedals` vary every frame (`3` bytes/frame `[60, steer, pedals]`), the buffer reaches `8,184` bytes in `8184 / 3 = 2,728` frames — capping 60 Hz NTSC Hi-Fi active-analog recordings at `2728 / 60 =` **`45.47 s`** (`54.56 s` at 50 Hz PAL Hi-Fi, `90.93 s` at 30 Hz NTSC).
2. **Off-by-one final-frame drop on playback:** `reset_car_buffer(buf, 1)` sets `buf->remaining = buf->length` (`L`). On every playback call, `input_stream_play()` decrements `remaining--` *before* testing `if (remaining == 0) { stream->ended = 1; stream->repeat = 0; return; }`. Consequently, call `1` decrements `remaining` to `L - 1` and emits frame `0`; call `L - 1` decrements `remaining` to `1` and emits frame `L - 2`; and call `L` decrements `remaining` to `0` and **returns immediately without decoding or writing frame `L - 1`**. Every replay playback executes `L - 1` frames and drops the final recorded frame.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/input_stream.h`, `src/GTMAIN/input/input_stream.c`, `reset_car_buffer()`, `input_stream_put_run()`, `input_stream_record()`, `input_stream_play()`, `input_stream_finish()`.

## Hidden developer hooks, regional bugs, uncalled routines, and rumored cheats

### `dispatch_race_command()` retains a stripped `force = 0` bypass, `GTMAIN` ships five live RAM debug flags, and EU Options clobbers its BGM loop counter

Inspecting input dispatch, RAM flags, and dead branches across all fifteen retail binaries isolates every genuine developer hook and shipped UI defect while ruling out rumored cheat codes:

1. **Stripped license/event bypass (`force = 0`) still polling pad 0:** At entry to `dispatch_race_command()` (`src/GTMENU/ui/menu_command_dispatch.c`), the function invokes `get_pad_state(0);` (discarding its return value), immediately sets `force = 0;`, and then guards every B/A/IA license exam and championship eligibility test with `if (err == 0 || force != 0)`. During development, a controller check populated `force` to bypass license and car restrictions; in retail, the pad bit test was replaced with `force = 0` while leaving both the `get_pad_state(0)` call and every `|| force != 0` branch intact.
2. **Five live debug flags plus seven unused bytes in `GTMAIN`:** `src/GTMAIN/cars/wheel_icon_tim.c` links 12 contiguous static bytes in `.data` (`{ 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 }`): five active readers (`+0` `g_gtmain_dbg_disable_sky_flag`, `+1` `g_gtmain_dbg_disable_track_pass`, `+3` `g_gtmain_dbg_race_loop_flag` aborting GPU overruns via `ResetGraph(1)`, `+4` `g_gtmain_dbg_course_stats_flag` enabling the `"V:%2d C:%2d L:%2d B:%2d M:%08X"` culling HUD, and `+8` `g_gtmain_start_countdown_enable = 1`) interleaved with seven unread bytes (`+2`, `+5`, `+6`, `+7`, `+9`, `+10`, `+11`).

```memory-map
v1
title "12-byte GTMAIN developer debug flag block (src/GTMAIN/cars/wheel_icon_tim.c)"
region 0x00..0x01 label="+0 g_gtmain_dbg_disable_sky_flag (0)" note="active" fill=solid
region 0x01..0x02 label="+1 g_gtmain_dbg_disable_track_pass (0)" note="active" fill=solid
region 0x02..0x03 label="+2 reserved (0)" note="unused" fill=hatch
region 0x03..0x04 label="+3 g_gtmain_dbg_race_loop_flag (0)" note="active" fill=solid
region 0x04..0x05 label="+4 g_gtmain_dbg_course_stats_flag (0)" note="active" fill=solid
region 0x05..0x08 label="+5..+7 test-drive flags (0, 0, 0)" note="3 B unused" fill=hatch
region 0x08..0x09 label="+8 g_gtmain_start_countdown_enable (1)" note="active" fill=light
region 0x09..0x0C label="+9..+11 tail flags (0, 0, 0)" note="3 B unused" fill=hatch
```

3. **Dead replay-angle camera branch:** In `camera_update_driver()` (`src/GTMAIN/camera/race_camera.c`), `mode = (unsigned char)(buttons & 0x100);` truncates bit 8 (`0x100`, L2 look-back) into an 8-bit `unsigned char`, which is unconditionally `0`. Thus `if (!mode)` always runs and `else { camera_update_replay_angle((char *)cam); }` is dead across all three regions.
4. **Seven Japan-only no-op split callbacks:** `src/GTMAIN/race/race_on_lead_car_noop.c` defines seven empty stub routines compiled and called solely in Japan (`#if GT_LOCALE_JP` / `#else` in `src/GTMAIN/race/race_progress.c`): five inside the split-gap flush (`race_on_lead_car_noop()`, `race_on_trailing_car_noop()`, `race_on_gap_ahead_noop()`, `race_on_last_car_noop()`, `race_on_gap_behind_noop()`), plus `race_on_sector_delta_noop()` and `race_on_lap_split_noop()`. North America and Europe strip all seven call sites.
5. **European Options BGM loop-variable clobber bug:** Inside `option_draw_page()` (`src/GTOS/screens/option_screen_update.c`, `#if GT_LOCALE_EU`, `case 5` BGM selector), the centering loop overwrites its own loop index `i` with the pixel width returned by `font_text_width_spaced()`:

```c
width = 0;
for (i = 0; i < 10; i++) {
    i = font_text_width_spaced(1, ((struct LanguageOption *)g_gtos_opt_bgm_menu_eu.items)[i].label, 0);
    if (width < i)
        width = i;
}
```

Because track 0's label width exceeds `10` pixels, `i` immediately jumps past `10` on the very first iteration, terminating the loop after measuring only item `0` and mis-centering tracks `1–9` around item `0`'s width.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMENU/ui/menu_command_dispatch.c`, `dispatch_race_command()`, `src/GTMAIN/cars/wheel_icon_tim.c`, `g_gtmain_dbg_disable_sky_flag`, `g_gtmain_dbg_course_stats_flag`, `src/GTMAIN/camera/race_camera.c`, `camera_update_driver()`, `camera_update_replay_angle()`, `src/GTMAIN/race/race_on_lead_car_noop.c`, `src/GTMAIN/race/race_progress.c`, `src/GTOS/screens/option_screen_update.c`, `option_draw_page()`.

### Complete uncalled-function inventory across all five executables and source refutation of retail cheat-code rumors

Auditing static callers, callback pointers, and dispatch tables across all fifteen matched executables isolates the uncalled or empty-stub game routines retained in retail builds (defining "uncalled" as zero direct calls, zero address-taken function pointers, and zero dispatch-table slots in the noted builds):

| Executable | Routine | Source file | Regional scope & status |
| --- | --- | --- | --- |
| `BOOT` | `show_region_screen()` | `src/BOOT/splash/splash.c` | US only: called by `main()`, but body is an empty 16-byte stack stub while retaining unused `vram_clear_rect` in `.data`. |
| `GTOS` | `mc_set_draw_callback_gtos()` | `src/GTOS/memcard/mc_setup_current_replay_save.c` | All builds: zero callers; assigns `MemoryCardState::draw_func`. |
| `GTOS` | `mc_io_rename_start()` | `src/GTOS/memcard/mc_io.c` | All builds: `static`, zero callers; starts `rename()` into FSM state `7`. |
| `GTOS` | `language_select_update()`, `language_select_draw()` | `src/GTOS/memcard/auto_load_step_west.c` | US only: linked verbatim alongside EU's 5-language screen, bypassed because `gtos_main_loop()` passes `skip_language = 1`. |
| `GTMENU` | `used_car_table_get()`, `used_car_cycle_count()`, `car_db_free()` | `src/GTMENU/cars/car_db.c` | All builds: `static`, zero callers. |
| `GTMENU` | `mc_erase_file()`, `mc_rename_file()`, `mc_read_raw_sector_gtmenu()`, `mc_write_raw_sector_gtmenu()` | `src/GTMENU/save/mc_driver.c` | All builds: `static`, zero callers (only `format`, `read`, `write` file ops are invoked by `GTMENU`). |
| `GTMAIN` | `aero_speed_squared()` | `src/GTMAIN/physics/car_aero_pose.c` | All builds: `static`, zero callers (`calc_drag()` and `calc_downforce()` inline the same math). |
| `GTMAIN` | `camera_update_replay_angle()` | `src/GTMAIN/camera/race_camera.c` | All builds: guarded by unreachable `if (!mode)` after `(unsigned char)(buttons & 0x100)`. |
| `GTMAIN` | `smoke_particle_noop()`, `smoke_effect_noop()` | `src/GTMAIN/render/smoke_particle_noop.c`, `smoke_effect_noop_west.c` | JP (`static`) / West (`smoke_effect_noop()`): empty stubs with zero active effect. |
| `GTMAIN` | `hex_dump()`, `mc_start_rename()` | `src/GTMAIN/system/hex_dump.c`, `src/GTMAIN/save/mc_driver_core.c` | `hex_dump()` uncalled in US/EU (JP calls it in `load_race_params()`); `mc_start_rename()` `static` with zero callers in all builds. |
| `GTEND` | `ending_play_sound_entry()` | `src/GTEND/ending/ending_pad_reset.c` | All builds: `static`, zero callers; plays from a 20-byte sound table. |

Finally, complete source coverage across all fifteen executables refutes every community rumor of retail controller cheat codes (unlocking all cars, free credits, instant licenses, or hidden Hi-Fi via button combinations on the title screen, Arcade Mode, or Simulation Mode). Every pad reader across `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` checks only single-frame menu navigation, camera/driving controls, pause/quit actions, or Replay/Demo exit keys; zero ring buffers or multi-button cheat-sequence matchers exist anywhere in the codebase, and the sole developer bypass hook (`force` in `dispatch_race_command()`) is unconditionally compiled as `force = 0`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/BOOT/splash/splash.c`, `show_region_screen()`, `src/GTOS/memcard/mc_setup_current_replay_save.c`, `src/GTOS/memcard/mc_io.c`, `src/GTOS/memcard/auto_load_step_west.c`, `src/GTOS/screens/title_screen.c`, `src/GTMENU/cars/car_db.c`, `src/GTMENU/save/mc_driver.c`, `src/GTMENU/ui/menu_command_dispatch.c`, `dispatch_race_command()`, `src/GTMAIN/physics/car_aero_pose.c`, `src/GTMAIN/camera/race_camera.c`, `src/GTMAIN/render/smoke_particle_noop.c`, `src/GTMAIN/render/smoke_effect_noop_west.c`, `src/GTMAIN/system/hex_dump.c`, `src/GTMAIN/save/mc_driver_core.c`, `src/GTEND/ending/ending_pad_reset.c`.
