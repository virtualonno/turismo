# Memory Card state machine and save integrity

Gran Turismo implements an asynchronous, event-driven PlayStation Memory Card driver duplicated across `GTOS`, `GTMENU`, and `GTMAIN` (`src/GTOS/memcard/mc_screen_gtos.c`, `src/GTMENU/save/mc_driver.c`, `src/GTMAIN/save/mc_driver_core.c`, `src/GTMAIN/save/mc_state_machine.c`). Every Memory Card file (`*GT` game save, `*CS` car settings, and `*RT` replay/ghost) is completely distinct from the `0xB3C0`-byte SPU RAM `GtosSpuState` handoff block and carries an unkeyed 32-bit EDC corruption check computed by the exact same custom CRC-16 + add/XOR recurrence.

## Addressing, product codes, and BIOS block allocation

The driver formats PlayStation BIOS Memory Card paths via `mc_format_path_gtmenu()` as `"bu%d%d:%s"`, extracting physical port `(chan >> 4) & 1` (`0` or `1`) and multitap slot `chan & 3` (`0..3`) from the channel returned by `mc_port_to_channel()`.

| Save category | Mode | BIOS blocks | Japan (`SCPS-10045`) | USA (`SCUS-94194`) | Europe (`SCES-00984`) | Payload EDC coverage |
| --- | ---: | --- | --- | --- | --- | --- |
| Game data (garage, credits, records) | `0` | Fixed 5 blocks (40 KiB) | `BISCPS-10045GT` | `BASCUS-94194GT` | `BESCES-00984GT` | Word at `+0x6BA4` over `[0, 0x6BA4)` (`save_pack_buf.c`, `game_data_pack.c`) |
| Car settings (`SettingData`) | `2` | Fixed 2 blocks (16 KiB) | `BISCPS-10045CS` | `BASCUS-94194CS` | `BESCES-00984CS` | Word at `+0x3860` over `[0, 0x3860)` (`include/tuning/setting.h`, `setting_update_edc()`) |
| Replay / ghost (`InputStream`) | `1` | Variable `2..max_blocks` | `BISCPS-10045RT` | `BASCUS-94194RT` | `BESCES-00984RT` | Word at `+0x1708` zeroed while hashing `0x1780`-byte header (`src/GTMAIN/replay/replay_edc.c`) |

Even in North America and Europe, PlayStation BIOS save titles are stored as EUC-JP full-width ASCII (`ＧＴ　ｇａｍｅ　ｄａｔａ`, `ＧＴ　ｓｅｔｔｉｎｇ　ｄａｔａ`, `ＧＴ　ｒｅｐｌａｙ　ｄａｔａ` in `src/GTOS/memcard/mc_screen_gtos.c`) and converted on save into Shift-JIS via `jis_to_sjis()` (`src/common/memory/jis_to_sjis.c`) for the `0x200`-byte `SC` file header/icon block (`MC_SAVE_ICON_FLAG = 0x13` in Japan vs `0x11` in the West in `include/region.h`).

## Eleven-state asynchronous BIOS / `LIBCARD` state machine

Rather than blocking VBlank during slow 128-byte Memory Card sector transfers, `mc_step_state()` (`src/GTMENU/save/mc_driver.c`) and `mc_poll_state_gtmain()` (`src/GTMAIN/save/mc_driver_core.c`) poll both hardware (`0x0F`) and software (`0xF0`) BIOS event descriptors (`EvSpIOE`, `EvSpERROR`, `EvSpTIMOUT`, `EvSpNEW`) once per frame across eleven finite-state-machine states:

```mermaid
stateDiagram-v2
    [*] --> IDLE : state 0
    IDLE --> CARD_INFO : _card_info(chan) [state 1]
    CARD_INFO --> CARD_CLEAR : EvSpNEW / card swapped [state 2]
    CARD_INFO --> IDLE : EvSpIOE (already loaded) / error
    CARD_CLEAR --> CARD_LOAD : _card_load(chan) [state 3]
    CARD_LOAD --> IDLE : EvSpIOE (card ready, flag=1)
    IDLE --> ERASE : erase(path) [state 4]
    IDLE --> FORMAT : format(dev) [state 5]
    IDLE --> FILE_READ : read(fd, buf, n<<7) O_NOWAIT|O_RDONLY (0x8001) [state 6]
    IDLE --> RENAME : rename() [state 7]
    IDLE --> FILE_WRITE : write(fd, buf, n<<7) O_NOWAIT|O_WRONLY (0x8002) [state 8]
    IDLE --> RAW_READ : _card_read() sectors 1..15 [state 9]
    IDLE --> RAW_WRITE : _card_write() [state 10]
    ERASE --> IDLE
    FORMAT --> IDLE
    FILE_READ --> IDLE : auto-close fd
    RENAME --> IDLE
    FILE_WRITE --> IDLE : auto-close fd
    RAW_READ --> IDLE
    RAW_WRITE --> IDLE
```

- **Raw directory scans (State 9):** Reading card sectors 1–15 via `_card_read()` populates `McDirFrame` (`include/memcard/mc_dir_frame.h`: `state = 0x51` marking a file's initial block, `int size`, linked `short next` chain terminated by `-1`, and `char name[22]`), allowing the game to count free blocks and enumerate `*GT`, `*CS`, and `*RT` files without opening each file descriptor.

```bytefield
v1
bytes 32 endian=little title="McDirFrame head layout (include/memcard/mc_dir_frame.h, card sectors 1..15)"
field name="state (0x51 = head)" offset=0 size=4 value="0x51" fill=solid
field name="size (bytes)" offset=4 size=4 type="u32" fill=light
field name="next (-1 = end)" offset=8 size=2 fill=white
field name="name[22] (BIOS product code, e.g. BISCPS-10045GT)" offset=10 size=22 fill=light
```

- **Asynchronous file I/O (States 6 and 8):** `mc_open_file_gtmenu()` opens the formatted `"bu%d%d:%s"` path with `O_NOWAIT | O_RDONLY` (`0x8001`) or `O_NOWAIT | O_WRONLY` (`0x8002`), transfers multiples of 128-byte Memory Card frames (`count << 7`), and automatically calls `mc_close_file()` (`close(fd)`) upon `EvSpIOE` completion or error.
- **Replay block sizing (`mc_select_replay_blocks()`):** Lets the player allocate between `2` and `max_blocks` (up to 15) blocks on card, yielding `(blocks << 6) - 47` 128-byte payload frames after the `0x1780`-byte (47-frame) replay header.

### BIOS event-mask decoding (`mc_decode_event_status()`)

Each poll cycle samples four hardware (`0x0F`) and four software (`0xF0`) PlayStation BIOS event slots, translating them into unified driver return codes:

| BIOS event | Hardware / software role | Driver transition |
| --- | --- | --- |
| `EvSpIOE` | I/O operation completed cleanly | Advance FSM (`CARD_INFO` -> `IDLE`, `CARD_LOAD` -> `loaded = 1`, `FILE_READ`/`FILE_WRITE` -> auto-close `fd`) |
| `EvSpNEW` | Newly inserted or swapped Memory Card | Enter `MC_STATE_CARD_CLEAR` (`_card_clear()`) -> `MC_STATE_CARD_LOAD` (`_card_load()`) before reading directories |
| `EvSpTIMOUT` | No card seated in selected port/slot | Clear `loaded` flag and report empty slot to UI prompts (`MC_MSG_0`..`MC_MSG_8`) |
| `EvSpERROR` | Unformatted card or transfer fault | Abort active transfer, close `fd` if open, and surface format/retry dialog |

## Garage ID packing round-trip and custom 32-bit EDC

Inside `GtosSpuState` and Memory Card `*GT` saves, owned garage slots store **1-based** car IDs (reserving `0` for empty slots). While `GTMENU` is running (`src/GTMENU/system/main.c`), `garage_unpack_car_ids()` decrements every owned car's leading `unsigned short` ID so `GTMENU` indexes 0-based `CARINF.DAT` arrays directly (`garage_pack_car_ids()` restores 1-based IDs on exit).

Therefore, saving from `GTMENU` (`src/GTMENU/save/save_pack_buf.c`, `save_checksum_ok.c`) never writes live RAM directly:

1. Copies the active `0x6BA8`-byte garage/records payload into a staging buffer.
2. Re-increments every owned car's leading ID back to 1-based storage format inside the copy.
3. Computes the 32-bit EDC (`compute_state_checksum()` / `calc_edc()` / `state_checksum()`) over `[0, 0x6BA4)` and stores it at `+0x6BA4`.

```c
sum += b;
sum ^= b << 8;
for (j = 0; j < 8; j++) {
    crc <<= 1;
    if (crc & 0x10000)
        crc ^= 0x11021;
    crc |= (b >> 7) & 1;
    b <<= 1;
}
edc = (crc & 0xffff) | (sum << 16);
```

Seeded with `sum = 0xAAAA` and `crc = 0x3770` (`src/BOOT/input/pad_vsync.c`, `src/GTMENU/save/mc_driver.c`, `src/GTMAIN/save/mc_driver_core.c`), each byte updates `sum` in the upper 16 bits and runs 8 bit steps of polynomial `0x11021` (ORing each data bit into bit 0 *after* the shift and XOR) in the lower 16 bits. On load (`src/GTOS/cd/game_data_pack.c`), `game_data_unpack()` recomputes the EDC over `[0, 0x6BA4)` and copies all `0x6BA8` bytes into live state only on an exact match.

## Western auto-load flow and `SettingData` slot compaction

- **Startup auto-load (`src/GTOS/memcard/auto_load_step_west.c`, `src/GTOS/screens/title_screen.c`):** On cold boot in North America and Europe (`selected_language == 6`), `GTOS` enters `language_select(skip_language)` (`skip_language = 1` in US, `0` in EU), running `auto_load_update()` / `auto_load_draw()` to scan Memory Card Slot 1 for an existing `*GT` save before entering the main shell.
- **Car settings layout and compaction (`include/tuning/setting.h`, `src/GTOS/save/setting_delete_slot.c`, `src/GTMAIN/save/mc_setting_load.c`):** `struct SettingData` (`0x3864` = 14,436 B) stores a `0x200`-byte PlayStation `SC` header, `120 × 116`-byte `SettingEntry` records (`char name[18]`, `char data[96]`, `short used`) from `+0x0200` to `+0x3860`, and `int edc` at `+0x3860`.

```bytefield
v1
bytes 16 endian=little title="SettingData 2-block Memory Card file layout (include/tuning/setting.h, 0x3864 B total)"
field name="SC header + icon (0x200 B)" offset=0 size=4 fill=solid
field name="entries[0..119]: 120 x 116 B SettingEntry (name[18], data[96], used)" offset=4 size=8 fill=light
field name="edc (+0x3860, over [0, 0x3860))" offset=12 size=4 value="32-bit EDC" fill=hatch
```

`setting_store_slot()` copies the 96-byte live setup and name string into `entries[slot]` and sets `used = 1`; `setting_load_slot()` restores it (logging `"====================== setting %d loaded =========================\n"`). Deleting a slot via `mc_setting_delete()` shifts all subsequent entries (`i > slot`) down by one index to keep the table packed, clears the trailing `used` flag, and refreshes `edc` with `setting_update_edc()`. Load-list rows classify each entry through `SETTING_ROW_ENABLE` (`0`), `SETTING_ROW_OTHER_CAR` (`-1`), and `SETTING_ROW_NEED_PARTS` (`-2`).

For on-screen keyboard naming (`KbState`), tuning part ownership bitmaps, and dealership economy, see [purchases-and-parts.md](purchases-and-parts.md); for `GtosSpuState` SPU-RAM transfer across `Exec`, see [boot-and-chainload.md](boot-and-chainload.md).

Proof: `src/GTOS/memcard/mc_screen_gtos.c`, `src/GTMENU/save/mc_driver.c`, `src/GTMAIN/save/mc_driver_core.c`, `src/GTMAIN/save/mc_state_machine.c`, `include/memcard/mc_dir_frame.h`, `src/BOOT/input/pad_vsync.c`, `src/GTMENU/save/save_pack_buf.c`, `src/GTOS/cd/game_data_pack.c`, `include/tuning/setting.h`, `src/GTOS/save/setting_delete_slot.c`, `src/GTMAIN/save/mc_setting_load.c`.
