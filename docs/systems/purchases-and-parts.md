# Dealership Purchases, Tuning Parts, Settings, and Memory Card

**Question answered:** How do Gran Turismo's yen-scale economy, 39-table `CARINF.DAT` tuning database, `apply_part_commands` bytecode, EDC-checked saves/settings, and asynchronous `bu%d%d:%s` Memory Card transfers work?  
**Inputs:** `CARINF.DAT`, live garage/balance records in `GtosSpuState`, and PlayStation Memory Card blocks (`bu%d%d:%s`).  
**Observable result:** Validated car/part purchases, updated runtime `CarSpec` physics records, and EDC-verified Memory Card save, setting, and replay files.

## Worked Trace: Payload EDC → Accepted Memory Card Copy

The Memory Card file is not a dump of SPU RAM. Following a garage save round-trip (`src/GTMENU/garage_save.h`, `save_pack_buf.c:11-15`, `save_checksum_ok.c`; `src/GTOS/game_data_unpack.c:11-17`):

1. **Pack and hash on save (`GTMENU`):** `GTMENU` copies the live garage payload into a staging buffer, increments every owned car's 0-based ID back to 1-based storage format in the copy, and computes the 32-bit EDC over the preceding `0x6BA4` bytes using the bit recurrence in `src/BOOT/state_checksum.c:14-21` ([../formats.md](../formats.md#shared-32-bit-edc-recurrence-srcbootstate_checksumc)).
2. **Verify before copying on load (`GTOS`):** `game_data_unpack` reads the 5-block Memory Card file (`*GT`), recomputes the EDC over `[0, 0x6BA4)`, and compares it against the stored word at **`+0x6BA4`**. Only if the words match does `GTOS` copy all **`0x6BA8`** bytes into game RAM; on mismatch the save is rejected cleanly.
3. **Settings & replays:** Car settings (`*CS`, `src/GTOS/setting_update_edc.c`) start 120 slots of 116 bytes at `+0x200` and store their EDC at **`+0x3860`** (covering `[0, 0x3860)`). Replay headers (`*RT`, `src/GTMAIN/replay_edc.c:9-29`) zero their EDC word at **`+0x1708`** while computing over **`0x1780`** bytes. All three are deterministic **corruption checks**, not encryption, authentication, or an anti-tamper secret.

## Yen-Scale Economy and Regional Display Split

Prices across all three regions use **yen-scale units**, while the saved player balance counts **hundreds**:

- **Storage and 64-bit Arithmetic:** A `5,000`-unit operation (such as Car Wash) changes the stored balance by `50`. The balance (`credits_get` / `get_player_credits_us`) is clamped in `src/GTMENU/main.c:45-53` to `2,000,000,000` stored units (`200,000,000,000` yen-scale units). Every transaction expands the stored balance by `* 100` in 64-bit `long long` arithmetic, adds or subtracts the yen-scale price, and divides back by `100` (`__divdi3(money, 100)`) before storing.
- **Regional Display Scaling (`font_print_amount`, `src/GTMENU/font_print_amount.c`):** Japan prints the yen-scale amount directly (`"%Ld"`), whereas North America and Europe (`#if defined(VERSION_US) || defined(VERSION_EU)`) divide the displayed yen-scale amount by `100` (`amount / 100`) at print time — turning `5,000` into `50` Cr and `1,000,000` into `10,000` Cr without changing price tables.

## Car Purchase and Used-Car Resale

- **Buying a Car (`carinfo_buy_car`, `src/GTMENU/carinfo_buy.c:1-51`):** Reads the active **`CarInfoBuyOffer`** (`carinfo_item`). Uses `car->price` when nonzero (used cars and special offers) or falls back to `car->spec->price` (`+0x184` in `CarInfoBuySpec`). **Both failure checks run before any debit:** returns `2` immediately if `money < price`, or returns `3` without deducting funds if `garage_add_car(car, color) != 0` (e.g. garage full). Only after `garage_add_car` succeeds does it subtract `price`, store `__divdi3(money, 100)`, and auto-select the newly appended slot (returning `1`) if no car was previously selected (`garage_get_current_car() < 0`), else returning `0`.
- **Selling a Car (`used_sell_car`, `src/GTMENU/used_sell_close.c`):** Looks up the garage slot's base value via `garage_get_car_price` (`src/GTMENU/garage_car_count.c`). Pays **50%** (`value >> 1`) by default, plus a **10% manufacturer loyalty bonus** (`value / 10`, totaling **60%**) when selling at its own manufacturer's used-car dealer (`car_matches_maker(car, g_gtmenu_used_sell_dealer_id)`). Clamps the resulting balance to `2,000,000,000` stored units, removes the car, and clears the active selection to `-1`.

## Tuning Part Database, Bytecode Application, and Installation Rules

Keep three indexing quantities distinct in `CARINF.DAT` (`include/part_table.h`, full 39-entry `@(#)` disc tag and stride table in [../formats.md](../formats.md#car--parts-database-carinfdat)):
- **Directory index (zero-based, `0..38`):** Selects one of the 39 expanded tables in `struct DbHdr` (table `13` = `SPEC`, `14` = `ADJUST`, `15..35` = tuning categories, `36..38` = `TIRECMP`/`TIRESIZ`/`COLOR`).
- **Part ID (one-based):** Rows inside each table are numbered from `1` (`table_row` reads `db + directory[table].off + 0x18 + (id - 1) * stride`).
- **Class-dependent row stride (`Tab.stride` at `+0x14`):** Varies per category and shrinks by 4 bytes in the West on twelve of the twenty tuning tables.

### 20 Tuning Categories and Regional Record Stride (`src/GTMENU/part_type.h`, `car_parts_value.c`)

`car_fitted_parts_value(CarParts *car)` (`src/GTMENU/car_parts_value.c`) sums fitted aftermarket value across **20 tuning categories** (`PartType` enum `0x0F`–`0x23`, skipping index `0x13` = `COMPRES`, which has `0` rows on all three retail discs):

| Table Index | Disc `@(#)` Tag | `PartType` | `CarParts` Slot | JP / West Row Stride (B) | Permanent (`check_upgrade`) |
| ---: | --- | --- | --- | --- | --- |
| `0x0F` (15) | `BALANCE` | `PART_ENGINE_BALANCE` | `part_04` | `32` / `32` | Yes |
| `0x10` (16) | `BRAKE` | `PART_BRAKES` | `part_06` | `24` / `24` | No |
| `0x11` (17) | `BRKCTRL` | `PART_BRAKE_CONTROLLER` | `part_08` | `28` / `28` | No |
| `0x12` (18) | `CLUTCH` | `PART_CLUTCH` | `part_0a` | `28` → `24` (`-4`) | No |
| `0x14` (20) | `COMPUTE` | `PART_ROM_TUNING` | `part_0e` | `36` → `32` (`-4`) | No |
| `0x15` (21) | `DISPLAC` | `PART_DISPLACEMENT_INCREASE` | `part_10` | `32` / `32` | Yes |
| `0x16` (22) | `FLYWHEL` | `PART_FLYWHEEL` | `part_12` | `24` → `20` (`-4`) | No |
| `0x17` (23) | `GEAR` | `PART_TRANSMISSION` | `part_14` | `72` → `68` (`-4`) | No |
| `0x18` (24) | `INCOOL` | `PART_INTERCOOLER` | `part_16` | `36` → `32` (`-4`) | No |
| `0x19` (25) | `LWEIGHT` | `PART_WEIGHT_REDUCTION` | `part_18` | `20` / `20` | Yes (staged 1 -> 2 -> 3) |
| `0x1A` (26) | `MUFFLER` | `PART_MUFFLER` | `part_1a` | `40` → `36` (`-4`) | No |
| `0x1B` (27) | `NATUNE` | `PART_NA_TUNING` | `part_1c` | `36` / `36` | No (excludes `0x23`) |
| `0x1C` (28) | `POLISH` | `PART_PORT_POLISH` | `part_1e` | `32` / `32` | Yes |
| `0x1D` (29) | `PRPSHFT` | `PART_DRIVE_SHAFT` | `part_20` | `24` → `20` (`-4`) | No |
| `0x1E` (30) | `RACING` | `PART_RACING_MODIFICATION` | `part_22` | `32` / `32` | Yes (clears `0x19`) |
| `0x1F` (31) | `STABILZ` | `PART_FRONT_STABILIZER` | `part_24` | `24` → `20` (`-4`) | No |
| `0x20` (32) | `STABILZ` | `PART_REAR_STABILIZER` | `part_26` | `24` → `20` (`-4`) | No |
| `0x21` (33) | `SUSPENS` | `PART_SUSPENSION` | `part_28` | `76` → `72` (`-4`) | No |
| `0x22` (34) | `TIRE` | `PART_TIRES` | `part_2a` | `24` → `20` (`-4`) | No |
| `0x23` (35) | `TURBINE` | `PART_TURBINE` | `part_2c` | `60` → `56` (`-4`) | No (excludes `0x1B`) |

### Applying Part Rows to a Runtime Spec (`apply_part_commands`, `include/part_table.h:25-40`)

**The shop database row is not the physics spec.** To build a car's runtime `CarSpec`, `build_tuned_car_spec` copies the base `SPEC` row and executes a table of packed 32-bit commands via `apply_part_commands(car, row, cmds, db)`:
- **Bits `31..24` (opcode):** `1` = copy field(s) from the part row into `CarSpec` (`PART_CMD_COPY`); `2` = percentage-scale an existing `CarSpec` `u8`/`u16` by `*(u8 *)(row + src) / 100` (`PART_CMD_SCALE_U8` / `PART_CMD_SCALE_U16`); `0` = `PART_CMD_END`.
- **Bits `23..20` (size / sub-op):** Selects copy width (`0: u8`, `1: u16`, `2: u32`, `3..8: 6–19 B` blocks, `9/10`: tire compound/load subtables) or scale width (`0: u8`, `1: u16`).
- **Bits `19..10` (10-bit source offset)** and **bits `9..0` (10-bit destination offset):** Locate the source byte inside the `CARINF.DAT` part row and the target byte inside the runtime `CarSpec`.

### Filtering, Dyno Preview, Mutual Exclusions, and Regional Rules

`prepare_shop_part_preview` (`src/GTMENU/prepare_shop_part_preview.c`), `buy_part` (`src/GTMENU/buy_part.c`), and `part_install_purchased` (`src/GTMENU/part_install.c`) enforce part eligibility and ownership:

- **Real-Time Before/After Dyno Simulation:** `prepare_shop_part_preview` maps 45 shop item IDs (`0x01`–`0x31`) into `(part_type, stage)`, searches the category table for a matching `(car_id, stage)` row with `price != 0` (plus `flag != 0xFF` for Brake Controller `0x11` and ROM Tuning `0x14`), copies the 96-byte (`0x60`) garage record into `car_before` and `car_after`, applies the candidate part via `set_part_settings`, and runs `build_tuned_car_spec` + `compute_car_dyno_and_gears` on both. On the confirmation screen (`confirm_draw`, `src/GTMENU/confirm_draw.c`), North America and Europe convert metric PS to HP using `v * 1000 / 1014`.
- **Mutually Exclusive Categories (`0x1B` vs `0x23`):** Selecting `PART_NA_TUNING` (`0x1b`, `part_1c`) explicitly zeroes `car_after.part_2c = 0` (`PART_TURBINE`), and selecting `PART_TURBINE` (`0x23`, `part_2c`) explicitly zeroes `car_after.part_1c = 0` (`PART_NA_TUNING`).
- **Global Owned-Parts Bitset (`car_part_slot_ptr`, `src/GTMENU/car_part_slot_ptr.c`):** Purchased parts set bit `id & 7` of byte `id >> 3` inside a per-category bitfield in `g_gtmenu_owned_parts_bitfield` (byte offsets `0x0000`–`0x03D2` stored in `k_gtmenu_part_owned_bit_tables`), preventing duplicate purchases of removable parts.
- **Weight Reduction Staging and Japan-Only Racing Modification Gate (`src/GTMENU/part_install.c`):**
  - Weight Reduction (`0x19`) must be bought sequentially: Stage 2 requires Stage 1 (`-2` -> `buy_part` code `4`), Stage 3 requires Stage 2 (`-3` -> code `5`), and any stage is refused after Racing Modification (`-5` -> code `7`).
  - **Regional gameplay change (`#if !defined(VERSION_US) && !defined(VERSION_EU)`):** In **Japan**, purchasing Racing Modification (`0x1e`) checks `part_weight_stage(car[0x0c] - 1) < 3` and refuses with `-4` (opening `NEED-LIGHTWEIGHT.HTM`) unless Weight Reduction Stage 3 is installed. **North America and Europe omit that check**, letting players buy Racing Modification directly. In all regions, installing Racing Modification packs the livery color into the top 4 bits of `car[0]` (`(car[0] & 0xFFF) | (color << 12)`) and clears the Weight Reduction slot `car[0x0c] = 0`.

## Car Setting Storage (`SettingData`, `include/setting.h`)

Saved car tuning setups use `struct SettingData` (`0x3864` = `14,436` bytes, 2 Memory Card blocks):
- `+0x0000` (`0x200` B): Memory Card `SC` header and icon block.
- `+0x0200` (`120 × 116` = `13,920` B): `entries[120]` (`SETTING_SLOTS = 120`), each a `struct SettingEntry` containing `char name[18]` (up to 17 characters + NUL), `char data[96]` (96-byte car setting snapshot), and `short used` (`1` = occupied, `0` = empty).
- `+0x3860` (`4` B): `int edc`, updated/verified over `[0, 0x3860)` by `setting_update_edc` / `setting_verify_edc`.
- **Slot Management:** `setting_store_slot` copies the 96-byte setup and name into `entries[slot]` and sets `used = 1`; deleting a slot (`setting_delete_slot`, `mc_setting_delete`) compacts all subsequent entries down by one index.

## PlayStation Memory Card File Layer (`bu%d%d:%s`)

Keep **payload EDC verification** separate from **BIOS Memory Card block allocation**. `GTMENU` (`src/GTMENU/mc_driver.c`), `GTMAIN` (`src/GTMAIN/mc_driver.c`), and `GTOS` (`include/memory_card_state.h`, `mc_setup_west.c`, `mc_game_data_setup.c`, `mc_setting_setup.c`) share an asynchronous BIOS/`LIBCARD` state machine:

- **Device Paths:** `mc_format_path_gtmenu` formats `"bu%d%d:%s"` from the active channel `(chan >> 4) & 1` (Memory Card port 0/1) and `chan & 3` (multitap sub-slot 0..3).
- **Regional Filenames and Block Allocation:**

| Save Type | `mode` | BIOS Block Allocation | Japan (`SCPS-10045`) | USA (`SCUS-94194`) | Europe (`SCES-00984`) |
| --- | ---: | --- | --- | --- | --- |
| Game Data | `0` | Fixed `5` blocks | `BISCPS-10045GT` | `BASCUS-94194GT` | `BESCES-00984GT` |
| Car Settings | `2` | Fixed `2` blocks | `BISCPS-10045CS` | `BASCUS-94194CS` | `BESCES-00984CS` |
| Replay / Ghost | `1` | Variable (`GTMAIN` `mc_select_replay_blocks` offers `2..max_blocks`; `GTOS` `mc_setup_west.c:68,96,117` seeds `blocks = 0` on loads and `1` on save setup — not one invariant size) | `BISCPS-10045RT` | `BASCUS-94194RT` | `BESCES-00984RT` |

- **Header Titles & Directory Frames:** Western save titles are stored as EUC-JP full-width ASCII (`ＧＴ　ｇａｍｅ　ｄａｔａ`, `ＧＴ　ｓｅｔｔｉｎｇ　ｄａｔａ`, `ＧＴ　ｒｅｐｌａｙ　ｄａｔａ` in `src/GTOS/mc_setup_west.c`) and converted to Shift-JIS via `jis_to_sjis` (`src/GTMAIN/glyph_cache_kanji.c`). Raw directory inspection reads sectors `1..15` as `McDirFrame` (`include/mc_dir_frame.h`: `state = 0x51` for a file's first block, `size`, linked `next` block ending at `-1`, and `name[22]`).
- **Async State Machine (`mc_step_state` / `mc_poll_state_gtmain`):** Polls hardware (`0x0F`) and software (`0xF0`) BIOS `EvSpIOE`/`EvSpERROR`/`EvSpTIMOUT`/`EvSpNEW` events across 11 states (`0` idle -> `_card_info`, `1` info, `2` `_card_clear` on newly inserted card, `3` `_card_load`, `4` `erase`, `5` `format`, `6` async `read` in 128-byte sectors `a3 << 7` with `O_NOWAIT | O_RDONLY` = `0x8001`, `7` `rename`, `8` async `write` with `0x8002`, `9` `_card_read`, `10` `_card_write`), auto-closing the file descriptor upon read/write completion.

## On-Screen Naming Keyboards (Japan vs West)

Both `GTOS` (`src/GTOS/keyboard_grid_char.c`, `keyboard_input_update.c`, `keyboard_draw.c`, `keyboard_draw_west.c`) and `GTMAIN` (`include/keyboard.h`, `src/GTMAIN/keyboard_input.c`, `name_entry.c`) implement the same `KbState` ASCII naming grid across all three regions:

- **95-Character Printable ASCII Grid:** `keyboard_grid_char(col, row)` computes `(row << 4) + col + 32` across 6 rows (`0..5`, 16 columns on rows `0..4` and 15 columns on row `5`, spanning `0x20` space through `0x7E` `~`), followed by row `6` (`KEYBOARD_DONE_ROW`, `"END"`).
- **Two Editing Modes (`KbState.width`):**
  - **Pixel-bounded variable text (`width != 0`):** Used for car setting names (`max_len = 17`, `width = 256`), replay titles (`max_len = 31`, `width = 256`), and race/license/drag record names (`max_len = 11`, `width = 128`). Enforces both character limit and rendered proportional pixel width (`font_string_width`), supports L1/R1 (`0x400`/`0x800`) caret movement, Square (`0x8000`) backspace, Circle/Cross (`0x6000`) insert, Triangle (`0x1000`) cancel (`-2`), and Start (`0x08`) confirm (`0`).
  - **Fixed-slot entry (`width == 0`):** Draws individual character boxes (`keyboard_draw_field_fixed`), disables Triangle cancel, and auto-jumps the cursor to `(col = 7, row = 6)` (`END`) once `len >= max_len`.
- **Regional Differences:** Japan's `keyboard_draw` (`src/GTOS/keyboard_draw.c`) reads the `"END"` button label from compiled-in `.data` (`k_gtmain_ui_end_label`), whereas North America and Europe split into `keyboard_draw_us` / `keyboard_draw_eu` (`src/GTOS/keyboard_draw_west.c`) loading localized labels from `MESSAGES.DAT` (`g_gtos_us_osk_end_key_str` in US, `g_gtos_eu_osk_end_key_str` in EU). Separately, Japanese `GTMENU` renders 12×12 and 16×16 Kanji strings in `draw_kanji_text` (`src/GTMENU/draw_kanji_text.c`) by masking EUC-JP to JIS (`code & 0x7F7F`), converting via `jis_to_sjis`, and drawing each glyph twice (`y` and `y + 1`) to reduce interlaced flicker.
