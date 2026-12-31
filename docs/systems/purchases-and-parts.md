# Dealership purchases, tuning parts, settings, and Memory Card

Gran Turismo separates its shop economy, tuning database, runtime physics records, and Memory Card storage into four distinct layers: yen-scale prices stored as hundreds in `GtosSpuState`, a 39-table `CARINF.DAT` parts database applied to `CarSpec` via 32-bit `apply_part_commands()` bytecode, deterministic 32-bit EDC checks on every save, setting, and replay record, and an asynchronous `bu%d%d:%s` BIOS Memory Card state machine.

```mermaid
flowchart LR
    DB["CARINF.DAT (39 tables: SPEC + 20 tuning categories, 1-based table_row())"]
    CMD["apply_part_commands(): 32-bit bytecode (COPY / SCALE_U8 / SCALE_U16) onto CarSpec"]
    PREV["prepare_shop_part_preview(): car_before vs car_after -> compute_car_dyno_and_gears() (West PS -> HP *1000/1014)"]
    BUY["buy_part() & part_install_purchased(): Weight Reduction 1->2->3, NA vs Turbo exclusion, JP Racing Mod stage-3 gate"]
    OWN["Debit credits (__divdi3(money, 100)), mark g_gtmenu_owned_parts_bitfield, update 96 B GarageCar"]
    SAVE["save_pack_buf.c: stage copy -> 1-based garage IDs -> 32-bit EDC -> bu%d%d:%s Memory Card"]

    DB --> CMD --> PREV --> BUY --> OWN --> SAVE
```

## Save round-trip: payload EDC to accepted Memory Card copy

A Memory Card save is not a raw dump of SPU RAM. On save (`src/GTMENU/garage_save.h`, `save_pack_buf.c`, `save_checksum_ok.c`), `GTMENU` copies the live garage payload into a staging buffer, increments every owned car's 0-based ID back to 1-based storage format in the copy, and computes the 32-bit EDC over `[0, 0x6BA4)` using the bit recurrence in `src/BOOT/input/pad_vsync.c` ([../formats.md](../formats.md#shared-32-bit-edc-recurrence-srcbootinputpad_vsyncc)). On load (`src/GTOS/cd/game_data_pack.c`), `game_data_unpack` reads the 5-block `*GT` file, recomputes the EDC over `[0, 0x6BA4)`, and copies all `0x6BA8` bytes into RAM only if the recomputed word matches `+0x6BA4`.

Car settings (`*CS`, `src/GTOS/save/setting_delete_slot.c`, `src/GTMAIN/save/mc_setting_load.c`) place 120 slots of 116 bytes starting at `+0x200` and store their EDC at `+0x3860` covering `[0, 0x3860)`. Replay headers (`*RT`, `src/GTMAIN/replay/replay_edc.c`) zero their EDC word at `+0x1708` while hashing `0x1780` bytes. All three EDCs are deterministic corruption checks, not encryption or authentication.

## Yen-scale economy and regional display split

Prices across all three regions use yen-scale units while the saved player balance counts hundreds. A 5,000-unit operation such as Car Wash deducts 50 from stored credits, and `src/GTMENU/system/main.c` clamps the stored balance (`credits_get`) to 2,000,000,000 units (200,000,000,000 yen-scale units). Every transaction expands stored credits by `* 100` in 64-bit `long long` math, adds or subtracts the yen-scale price, and divides back by 100 (`__divdi3(money, 100)`) before storing.

Display scaling splits at print time (`font_print_amount` in `src/GTMENU/font/menu_font.c`): Japan prints yen-scale values directly (`"%Ld"`), whereas North America and Europe (`GT_LOCALE_WEST`) divide by 100 (`amount / 100`) on output, displaying 5,000 as 50 Cr and 1,000,000 as 10,000 Cr without altering price tables.

## Car purchase and used-car resale

`carinfo_buy_car` (`src/GTMENU/shop/carinfo_overlay.c`) reads the active `CarInfoBuyOffer` (`carinfo_item`), taking `car->price` when nonzero (used cars and special offers) or falling back to `car->spec->price` (`+0x184` in `CarInfoBuySpec`). Both failure checks run before any debit: returning 2 immediately if `money < price`, or returning 3 without deducting funds if `garage_add_car(car, color) != 0` (such as a full garage). Only after `garage_add_car` succeeds does it subtract `price`, store `__divdi3(money, 100)`, and auto-select the new slot (returning 1) if no car was previously selected (`garage_get_current_car() < 0`), otherwise returning 0.

`used_sell_car` (`src/GTMENU/ui/title_timeout.c`) looks up the car's base value via `garage_get_car_price` (`src/GTMENU/widgets/item_list.c`) and pays 50% (`value >> 1`), plus a 10% manufacturer bonus (`value / 10`, totaling 60%) when sold at its own maker's used-car dealer (`car_matches_maker(car, g_gtmenu_used_sell_dealer_id)`). It clamps the updated balance to 2,000,000,000 stored units, removes the car, and resets the active selection to `-1`.

## Tuning part database, bytecode application, and installation rules

Three indexing quantities stay separate in `CARINF.DAT` (`include/parts/part_table.h`, full 39-entry `@(#)` disc tag table in [../formats.md](../formats.md#car-and-parts-database-carinfdat)): the zero-based directory index (`0..38` selecting one of 39 tables in `struct DbHdr`: 13 = `SPEC`, 14 = `ADJUST`, 15–35 = tuning categories, 36–38 = `TIRECMP`/`TIRESIZ`/`COLOR`), the one-based part ID within a table (`table_row` reads `db + directory[table].off + 0x18 + (id - 1) * stride`), and the per-table row stride (`Tab.stride` at `+0x14`), which shrinks by 4 bytes in the West on twelve of the twenty tuning tables.

### Twenty tuning categories and regional record strides (`src/GTMENU/part_type.h`, `src/GTMENU/cars/car_filter.c`)

`car_fitted_parts_value(CarParts *car)` (`src/GTMENU/cars/car_filter.c`) sums fitted aftermarket value across 20 tuning categories (`PartType` `0x0F`–`0x23`, skipping index `0x13` `COMPRES`, which has 0 rows on all three retail discs):

| Table index | Disc `@(#)` tag | `PartType` | `CarParts` slot | JP / West row stride (B) | Permanent (`check_upgrade`) |
| ---: | --- | --- | --- | --- | --- |
| `0x0F` (15) | `BALANCE` | `PART_ENGINE_BALANCE` | `part_04` | 32 / 32 | Yes |
| `0x10` (16) | `BRAKE` | `PART_BRAKES` | `part_06` | 24 / 24 | No |
| `0x11` (17) | `BRKCTRL` | `PART_BRAKE_CONTROLLER` | `part_08` | 28 / 28 | No |
| `0x12` (18) | `CLUTCH` | `PART_CLUTCH` | `part_0a` | 28 → 24 (-4) | No |
| `0x14` (20) | `COMPUTE` | `PART_ROM_TUNING` | `part_0e` | 36 → 32 (-4) | No |
| `0x15` (21) | `DISPLAC` | `PART_DISPLACEMENT_INCREASE` | `part_10` | 32 / 32 | Yes |
| `0x16` (22) | `FLYWHEL` | `PART_FLYWHEEL` | `part_12` | 24 → 20 (-4) | No |
| `0x17` (23) | `GEAR` | `PART_TRANSMISSION` | `part_14` | 72 → 68 (-4) | No |
| `0x18` (24) | `INCOOL` | `PART_INTERCOOLER` | `part_16` | 36 → 32 (-4) | No |
| `0x19` (25) | `LWEIGHT` | `PART_WEIGHT_REDUCTION` | `part_18` | 20 / 20 | Yes (staged 1 -> 2 -> 3) |
| `0x1A` (26) | `MUFFLER` | `PART_MUFFLER` | `part_1a` | 40 → 36 (-4) | No |
| `0x1B` (27) | `NATUNE` | `PART_NA_TUNING` | `part_1c` | 36 / 36 | No (excludes `0x23`) |
| `0x1C` (28) | `POLISH` | `PART_PORT_POLISH` | `part_1e` | 32 / 32 | Yes |
| `0x1D` (29) | `PRPSHFT` | `PART_DRIVE_SHAFT` | `part_20` | 24 → 20 (-4) | No |
| `0x1E` (30) | `RACING` | `PART_RACING_MODIFICATION` | `part_22` | 32 / 32 | Yes (clears `0x19`) |
| `0x1F` (31) | `STABILZ` | `PART_FRONT_STABILIZER` | `part_24` | 24 → 20 (-4) | No |
| `0x20` (32) | `STABILZ` | `PART_REAR_STABILIZER` | `part_26` | 24 → 20 (-4) | No |
| `0x21` (33) | `SUSPENS` | `PART_SUSPENSION` | `part_28` | 76 → 72 (-4) | No |
| `0x22` (34) | `TIRE` | `PART_TIRES` | `part_2a` | 24 → 20 (-4) | No |
| `0x23` (35) | `TURBINE` | `PART_TURBINE` | `part_2c` | 60 → 56 (-4) | No (excludes `0x1B`) |

### Applying part rows to a runtime spec (`include/parts/apply_part_commands.inc`)

A `CARINF.DAT` part row is not directly structured like `CarSpec`. To construct a runtime `CarSpec`, `build_tuned_car_spec` copies the base `SPEC` row and executes a table of packed 32-bit descriptors through `apply_part_commands(car, row, cmds, db)` (`include/parts/part_table.h`, `include/parts/car_parts_cmd.h`, `include/parts/apply_part_commands.inc`). Bits 31–24 select the opcode (1 = `PART_CMD_COPY` from part row into `CarSpec`, 2 = `PART_CMD_SCALE_U8`/`PART_CMD_SCALE_U16` multiplying an existing field by `*(unsigned char *)(row + src) / 100`, 0 = `PART_CMD_END`); bits 23–20 select copy width (0 = 1 B, 1 = 2 B, 2 = 4 B, 3–8 = 6–19 B blocks, 9/10 = tire compound/load subtables) or scale width (0 = 1 B, 1 = 2 B); bits 19–10 hold the 10-bit source offset in the part row; and bits 9–0 hold the 10-bit destination offset in `CarSpec`.

### Filtering, dyno preview, mutual exclusions, and regional rules

`prepare_shop_part_preview` (`src/GTMENU/shop/car_power_calc.c`) maps 45 shop item IDs (`0x01`–`0x31`) into `(part_type, stage)`, finds a matching `(car_id, stage)` row with `price != 0` (plus `flag != 0xFF` for Brake Controller `0x11` and ROM Tuning `0x14`), copies the 96-byte (`0x60`) garage record into `car_before` and `car_after`, applies the candidate part via `set_part_settings`, and runs `build_tuned_car_spec` and `compute_car_dyno_and_gears` on both. On the confirmation screen (`confirm_draw` in `src/GTMENU/widgets/confirm_dialog.c`), North America and Europe convert metric PS to HP via `v * 1000 / 1014`.

NA Tuning (`0x1b`, `part_1c`) and Turbine (`0x23`, `part_2c`) are mutually exclusive: selecting either zeroes the opposite slot in `car_after`. Purchased removable parts set bit `id & 7` of byte `id >> 3` inside a per-category bitfield in `g_gtmenu_owned_parts_bitfield` (`car_part_slot_ptr` in `src/GTMENU/shop/car_part_lookup.c`, offsets `0x0000`–`0x03D2` from `PART_BITMAP_OFFSETS` in `include/parts/part_row_layout.h`), preventing duplicate purchases.

`buy_part` (`src/GTMENU/shop/racing_mod_shop.c`) and `part_install_purchased` (`src/GTMENU/shop/part_install.c`) enforce Weight Reduction staging (`0x19`): Stage 2 requires Stage 1 (`-2` -> `buy_part` code 4), Stage 3 requires Stage 2 (`-3` -> code 5), and any stage is refused after Racing Modification (`-5` -> code 7). In Japan (`!GT_LOCALE_WEST`), purchasing Racing Modification (`0x1e`) also requires Weight Reduction Stage 3 (`part_weight_stage(car[0x0c] - 1) < 3` returns `-4`, opening `NEED-LIGHTWEIGHT.HTM`); North America and Europe omit that gate. In all regions, installing Racing Modification packs the livery color into the top 4 bits of `car[0]` (`(car[0] & 0xFFF) | (color << 12)`) and clears `car[0x0c] = 0`.

## Car setting storage (`SettingData`)

Saved car setups use `struct SettingData` (`include/tuning/setting.h`, `0x3864` = 14,436 bytes, 2 Memory Card blocks): a `0x200`-byte PlayStation `SC` header and icon block at `+0x0000`, 120 × 116-byte `SettingEntry` slots (`SETTING_SLOTS = 120`: `char name[18]`, `char data[96]`, `short used`) spanning 13,920 bytes from `+0x0200`, and `int edc` at `+0x3860` verified over `[0, 0x3860)` by `setting_update_edc()` and `setting_verify_edc()` (`src/GTMAIN/save/mc_setting_load.c`). `setting_store_slot()` (`src/GTMAIN/save/mc_setting_ops.c`) copies the 96-byte setup and name into `entries[slot]` and sets `used = 1`; deleting a slot (`mc_setting_delete()`) compacts all later entries down by one index.

## PlayStation Memory Card file layer (`bu%d%d:%s`)

Payload EDC checks stay separate from BIOS block allocation. `GTMENU` (`src/GTMENU/save/mc_driver.c`), `GTMAIN` (`src/GTMAIN/save/mc_driver_core.c`), and `GTOS` (`include/memcard/memory_card_state.h`, `src/GTOS/memcard/mc_screen_gtos.c`, `src/GTOS/memcard/mc_file_setup.inc`) share an asynchronous BIOS/`LIBCARD` driver formatting paths as `"bu%d%d:%s"` from port `(chan >> 4) & 1` and multitap slot `chan & 3` (`mc_format_path_gtmenu`).

| Save type | `mode` | BIOS block allocation | Japan (`SCPS-10045`) | USA (`SCUS-94194`) | Europe (`SCES-00984`) |
| --- | ---: | --- | --- | --- | --- |
| Game data | 0 | Fixed 5 blocks | `BISCPS-10045GT` | `BASCUS-94194GT` | `BESCES-00984GT` |
| Car settings | 2 | Fixed 2 blocks | `BISCPS-10045CS` | `BASCUS-94194CS` | `BESCES-00984CS` |
| Replay / ghost | 1 | Variable (`GTMAIN` `mc_select_replay_blocks()` offers `2..max_blocks`; `GTOS` `src/GTOS/memcard/mc_screen_gtos.c` seeds `blocks = 0` on loads and `1` on save setup) | `BISCPS-10045RT` | `BASCUS-94194RT` | `BESCES-00984RT` |

Western save titles are stored as EUC-JP full-width ASCII (`ＧＴ　ｇａｍｅ　ｄａｔａ`, `ＧＴ　ｓｅｔｔｉｎｇ　ｄａｔａ`, `ＧＴ　ｒｅｐｌａｙ　ｄａｔａ` in `src/GTOS/memcard/mc_screen_gtos.c`) and converted to Shift-JIS through `jis_to_sjis` (`src/common/memory/jis_to_sjis.c`). Raw directory scans read sectors 1–15 as `McDirFrame` (`include/memcard/mc_dir_frame.h`: `state = 0x51` for a file's initial block, `size`, linked `next` ending at `-1`, and `name[22]`). `mc_step_state` and `mc_poll_state_gtmain` poll hardware (`0x0F`) and software (`0xF0`) BIOS `EvSpIOE`, `EvSpERROR`, `EvSpTIMOUT`, and `EvSpNEW` events across 11 states (0 idle -> `_card_info`, 1 info, 2 `_card_clear` on card swap, 3 `_card_load`, 4 `erase`, 5 `format`, 6 async `read` in 128-byte sectors `a3 << 7` with `O_NOWAIT | O_RDONLY` = `0x8001`, 7 `rename`, 8 async `write` with `0x8002`, 9 `_card_read`, 10 `_card_write`), auto-closing the file descriptor on completion.

## On-screen naming keyboards

Both `GTOS` (`src/GTOS/ui/keyboard_grid.c`, `src/common/graphics/keyboard_draw.c`) and `GTMAIN` (`include/input/keyboard.h`, `src/GTMAIN/ui/keyboard_ui.c`, `src/GTMAIN/results/speed_test_result.c`) run the same `KbState` 95-character printable ASCII grid (`keyboard_grid_char(col, row)` = `(row << 4) + col + 32` across rows 0–5 spanning `0x20` space through `0x7E` `~`, with row 6 holding `KEYBOARD_DONE_ROW` `"END"`). When `KbState.width != 0` (setting names: 17 chars / 256 px; replay titles: 31 chars / 256 px; record names: 11 chars / 128 px), the widget enforces both character limit and proportional pixel width (`font_string_width`), with L1/R1 (`0x400`/`0x800`) caret movement, Square (`0x8000`) backspace, Circle/Cross (`0x6000`) insert, Triangle (`0x1000`) cancel (`-2`), and Start (`0x08`) confirm (0). When `width == 0`, `keyboard_draw_field_fixed` draws fixed character boxes, disables Triangle cancel, and jumps the cursor to `(col = 7, row = 6)` once `len >= max_len`.

`keyboard_draw` (`src/common/graphics/keyboard_draw.c`) reads `"END"` from `.data` (`k_osk_end_key_str`) in Japan and from `MESSAGES.DAT` in North America and Europe. In Japanese `GTMENU`, `draw_kanji_text` (`src/GTMENU/font/draw_kanji_text.c`) masks EUC-JP to JIS (`code & 0x7F7F`), converts via `jis_to_sjis`, and draws each 12×12 or 16×16 glyph twice (`y` and `y + 1`) to damp interlaced flicker.

For the 11-state asynchronous `bu%d%d:%s` Memory Card driver and EDC round-trip, see [memory-card-and-saves.md](memory-card-and-saves.md); for deterministic 600-day used-car rotation and the 108-byte `garage_add_car_entry()` template spill on slot 99, see [arcade-and-simulation-progression.md](arcade-and-simulation-progression.md) and [../findings/rng-and-prize-cars.md](../findings/rng-and-prize-cars.md).

Proof: `src/GTMENU/shop/carinfo_overlay.c`, `src/GTMENU/shop/car_power_calc.c`, `src/GTMENU/shop/part_install.c`, `src/GTMENU/shop/racing_mod_shop.c`, `src/GTMENU/shop/car_part_lookup.c`, `src/GTMENU/cars/car_filter.c`, `src/GTMENU/font/menu_font.c`, `src/GTMENU/widgets/confirm_dialog.c`, `include/parts/part_table.h`, `include/parts/apply_part_commands.inc`, `include/tuning/setting.h`, `src/GTOS/memcard/mc_screen_gtos.c`, `src/common/graphics/keyboard_draw.c`.
