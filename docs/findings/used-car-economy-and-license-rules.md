---
schema: monograph.findings.v1
slug: used-car-economy-and-license-rules
title: Used-car economy, parts bytecode, and license test rules
kind: mechanics
status: evidenced
basis: [source, build-diff]
builds: [japan, usa, europe]
order: 60
---

# Used-car economy, parts bytecode, and license test rules

Gran Turismo's Simulation Mode economy and license exams contain zero hidden randomness in dealership stock, zero hidden mileage wear on used cars, and strictly deterministic rules that diverge sharply from community folklore. The used-car lot rotates across 60 static ten-day snapshots (`(game_day_get() % 600) / 10`), but because `save_state_reset()` starts every new career on `game_day = 1`, the opening lot window lasts only 9 days (`days 1–9`) before every subsequent window lasts 10 days. Used cars store only a 4-byte `{ price_thousands, (color << 9) | car_db_idx }` entry and zero mileage: `GarageCar` carries no odometer at all, only a Q12 surface-dirt scalar (`dirt`) that washes back to zero for 5,000 yen (50 Cr.). Selling any car pays 50% of its recorded base purchase price with zero equity for fitted tuning parts, plus a hidden 10% manufacturer bonus (60% total) when sold back to its own maker's used-car lot.

Inside the tuning shop and race loader, `apply_part_commands()` rebuilds `CarSpec` through a 32-bit bytecode interpreter dispatched across 23 slots in strict alphabetical table order (`13 SPEC` through `35 TURBINE`), applying sequential truncating integer multiplications `(u16 * mult) / 100` that make torque tuning non-commutative (`261.33 -> 259` vs. `260` reversed), executing `PART_CMDS_TIRES` twice with four dead `PART_COPY_NOP` words, skipping the empty `19 COMPRES` table, and omitting `PART_BRAKE_CONTROLLER` inside `parts_mark_traded_owned()` even though `car_fitted_parts_value()` charges full price for it on Memory Card trades. In license exams, `race_ctrl_check_car()` treats curbs (`surface == 1`) as legal track while aborting on 4 wheels off-track (`surface >= 2`) or 1 wheel off-track inside a braking box, applies an octant norm to wall impacts that creates a `5.7%` directional failure anisotropy (`90.00 km/h` axis-aligned vs. `84.85 km/h` at 45°), and implements A-7's skidpad oval by spawning a hidden invisible dummy car in slot 1 (`ctrl_mode = 4`) as the oval's coordinate origin.

All equations, bytecode encodings, tables, and regional differences below are code-read from the matched C sources in `src/GTMENU/`, `src/GTMAIN/`, and `include/` across Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`).

## Summary of findings

| Subject | Proven behavior | Scope |
| --- | --- | --- |
| Used-car calendar & opening window | Deterministic `(game_day_get() % 600) / 10` over 60 snapshots in `MENU_RAW.ARC` entry 4; new games start on day `1`, giving cycle 0 a 9-day opening window (`days 1–9`) and 10 days thereafter. | All builds |
| Used-car mileage / engine wear lore | False: `UsedCar` holds 4 bytes (`price`, `(color << 9) | id`) and `GarageCar` stores only Q12 cosmetic `dirt` (reset by Car Wash), with zero odometer or wear field. | All builds |
| Resale & same-maker trade-in bonus | `used_sell_car()` pays `value >> 1` (50%) plus `value / 10` (60% total) if sold at the car's own manufacturer dealership; fitted aftermarket parts add `0` to resale value. | All builds |
| Credit cap & Western `/100` scaling | Stored balance caps at `2,000,000,000` units (`200,000,000,000` yen-scale); West divides prices by `100` only at display time (`font_print_amount()`, `used_sell_draw_price()`). | JP vs. US, EU |
| Sequential `u16` torque truncation | `apply_part_commands()` truncates `(u16 * mult) / 100` in alphabetical slot order (`15 BALANCE` .. `35 TURBINE`), turning exact `261.33` into `259` (vs. `260` reversed). | All builds |
| `PART_CMDS_TIRES` redundancy & dead NOPs | `PART_CMDS_TIRES` invokes `PART_COPY_TIRE_COMPOUND` (20 ops, including 4 dead `PART_COPY_NOP`s) and `PART_COPY_TIRE_LOAD` (6 ops) twice each on identical offsets. | All builds |
| Traded-car `PART_BRAKE_CONTROLLER` omission | `car_fitted_parts_value()` charges full price for `PART_BRAKE_CONTROLLER`, yet `parts_mark_traded_owned()` omits it from its 19 `MARK_OWNED` macros. | All builds |
| License off-track & curb legality | `car_count_offtrack_wheels()` counts `surface >= 2`; curbs (`surface == 1`) are legal. Driving requires 4 wheels off-track to fail; `STOP_ZONE` fails on 1 wheel off-track at stop. | All builds |
| Wall-impact directional anisotropy | `car_slide_along_wall()` measures velocity loss via the octant norm (`|dx| + |dz| - min/2`), failing at `90.00 km/h` axis-aligned but `84.85 km/h` (`-5.72%`) at 45°. | All builds |
| A-7 invisible dummy car origin | `init_race_state()` spawns slot 1 (`g_gtmain_entry1_model_ptr = 0`, `ctrl_mode = 4`) on A-7 (`gv4_license`) so `car_place()` calls `oval_track_frame_set()`, anchoring the 20 m straight / 124 m oval. | All builds |

## Used-car calendar, linked-skip storage, and resale economy

### A 600-day deterministic cycle opens with a nine-day window, and six Japanese makers chain through a linked-skip list

Dealership used-car stock involves no RNG. `used_car_table_bind()` (`src/GTMENU/cars/car_db.c`) binds `MENU_RAW.ARC` entry 4 (`UsedCarLot` in `src/GTMENU/cars/used_car_lot.h`), whose header stores `cycle_count = 60` followed by 60 byte offsets `cycle_offsets[0..59]`. `used_car_cycle_index()` (`src/GTMENU/widgets/item_list.c`) maps the career day counter onto those 60 snapshots:

```math
v1
cycle: c = floor((game_day mod 600) / 10)
skip_stride: next_table = table + (count * 4 + 4)
```

Because `save_state_reset()` initializes `game_day_set(1)` (not `0`), days `1..9` all evaluate to `c = 0` — making the first used-car rotation strictly **9 days** long. Days `10..19` evaluate to `c = 1`, continuing in 10-day windows through days `590..599` (`c = 59`). On day `600`, `600 mod 600 = 0` wraps cleanly back to `c = 0`, giving days `600..609` a full 10-day cycle 0 on every subsequent 600-day revolution.

Inside each cycle block, only the six Japanese manufacturers have used-car lots, packed back-to-back as variable-length `{ int count; UsedCar cars[count]; }` sub-lists with no secondary offset directory. `used_car_find_maker()` (`src/GTMENU/cars/car_db.c`) maps the maker's leading code character to a skip index `n` (`'t'` Toyota = `0`, `'n'` Nissan = `1`, `'m'` Mitsubishi = `2`, `'h'` Honda = `3`, `'a'` Mazda = `4`, `'s'` Subaru = `5`) and walks `n` records forward via `table = (int *)((char *)table + ((*table << 2) + 4))`. Each `UsedCar` record is exactly **4 bytes** (`unsigned short price`, `unsigned short car`): `car_list_add_used()` multiplies `price` by `1,000` yen-scale units (`0` sets `not_for_sale = 1`), extracts the 9-bit `CARINF.DAT` index `car & 0x1FF`, and extracts the 7-bit paint index `car >> 9`.

```bitfield
v1
word bits=32 endian=little title="UsedCar 4-byte lot record (src/GTMENU/widgets/item_list.c)"
field name="price (thousands of yen)" bits=0..15 role=u16 fill=light
field name="car_db_idx (9b)" bits=16..24 role=index fill=white
field name="paint_color (7b)" bits=25..31 role=enum fill=solid
```

Neither `UsedCar` nor the 96-byte `GarageCar` record (`include/shop/garage_car.h`) stores an odometer, mileage count, or engine wear value. The sole wear-adjacent field in `GarageCar` is `unsigned short dirt` at offset `+0x5A` (`90`), initialized to `0` on purchase, incremented after races by `update_car_dirt_level()` (`0..4096` Q12 cosmetic sheen attenuation), and cleared straight back to `0` by `carwash_command()` (`src/GTMENU/ui/title_timeout.c`) for 5,000 yen-scale units (50 Cr. in the West). Used cars therefore arrive mechanically identical to brand-new dealership models of the same `CARINF.DAT` row.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMENU/widgets/item_list.c`, `used_car_cycle_index()`, `car_list_add_used()`, `save_state_reset()`, `src/GTMENU/cars/car_db.c`, `used_car_table_bind()`, `used_car_get_cycle()`, `used_car_find_maker()`, `src/GTMENU/cars/used_car_lot.h`, `include/shop/garage_car.h`, `src/GTMENU/ui/title_timeout.c`, `carwash_command()`.

### Selling a car pays 50% base or 60% at its own maker's dealership with zero equity for aftermarket parts

When selling a garage car through any used-car dealership (`used_sell_draw_price()` and `used_sell_car()` in `src/GTMENU/ui/title_timeout.c`), the payout depends solely on `value = garage_get_car_price(slot)` (the recorded purchase price stored in `GtosSpuState::car_prices[slot]`, or `0` for prize cars that carry a zero price entry and are blocked from sale by `value != 0`) and whether `car_matches_maker(car, g_gtmenu_used_sell_dealer_id)` succeeds:

```math
v1
sell_base: payout_other = floor(value / 2)
sell_same_maker: payout_maker = floor(value / 2) + floor(value / 10)
credit_clamp: credits_next = floor(min(credits * 100 + payout, 200000000000) / 100)
```

`car_matches_maker()` (`src/GTMENU/cars/car_filter.c`) checks the car's leading code byte against all ten manufacturer IDs (`'t'=1`, `'n'=2`, `'a'=3`, `'s'=4`, `'m'=5`, `'h'=6`, `'l'=7`, `'c'=8`, `'v'=9`, `'d'=10`), so selling a Nissan at Nissan's used-car lot pays **60%** (`value >> 1` + `value / 10`) instead of **50%**. Neither `used_sell_draw_price()` nor `used_sell_car()` calls `car_fitted_parts_value()` — every aftermarket part fitted to a sold car yields **zero** resale credit. By contrast, Memory Card vehicle trades (`trade_select_car()` and `trade_buy_car()` in `src/GTMENU/ui/trade_screen.c`) charge the buyer `trade_garage_get_price(idx) + car_fitted_parts_value(car)` (100% of car base price plus 100% of fitted parts).

Every credit transaction operates in 64-bit yen-scale units (`credits_get() * 100`), clamps at `200,000,000,000LL` (`2,000,000,000` stored units — 200 billion yen in Japan or 2 billion Cr. in the West), and divides back by `100` via `__divdi3()`. North America and Europe (`GT_LOCALE_WEST`) divide yen-scale prices by `100` solely at display time (`total /= 100` in `used_sell_draw_price()`, `amount / 100` in `font_print_amount()`), leaving every `CARINF.DAT` price and `GtosSpuState` balance unit unchanged across all three regions.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMENU/ui/title_timeout.c`, `used_sell_draw_price()`, `used_sell_car()`, `src/GTMENU/cars/car_filter.c`, `car_matches_maker()`, `car_fitted_parts_value()`, `src/GTMENU/ui/trade_screen.c`, `trade_select_car()`, `trade_buy_car()`, `src/GTMENU/font/menu_font.c`, `font_print_amount()`.

## Parts bytecode interpreter, alphabetical dispatch, and shop defects

### `apply_part_commands()` executes 32-bit bytecode across 23 alphabetical slots, making torque scaling non-commutative

Whenever `GTMENU` previews dyno horsepower (`build_tuned_car_spec()` in `src/GTMENU/shop/car_parts_apply.c`) or `GTMAIN` loads a race car (`build_car_spec_from_parts()` in `src/GTMAIN/cars/build_car_spec_from_parts.c`), the engine walks the 23 contiguous `unsigned short` selection slots at the head of `TuneCar` (`car_id`, `adjustment`, and `parts[0..20]`) in the fixed alphabetical order of `CARINF.DAT` tables `13` through `35` (`SPEC`, `ADJUST`, `BALANCE`, `BRAKE`, `BRKCTRL`, `CLUTCH`, `COMPRES`, `COMPUTE`, `DISPLAC`, `FLYWHEL`, `GEAR`, `INCOOL`, `LWEIGHT`, `MUFFLER`, `NATUNE`, `POLISH`, `PRPSHFT`, `RACING`, `STABILZ` F/R, `SUSPENS`, `TIRE`, `TURBINE`). Each active slot executes a null-terminated sequence of 32-bit bytecode words in `apply_part_commands()` (`include/parts/apply_part_commands.inc`, `include/parts/car_parts_cmd.h`):

```bitfield
v1
word bits=32 endian=little title="apply_part_commands() 32-bit bytecode descriptor (include/parts/car_parts_cmd.h)"
field name="dst offset (CarSpec)" bits=0..9 role=offset fill=white
field name="src offset (part row)" bits=10..19 role=offset fill=light
field name="size / subtable" bits=20..23 role=enum fill=solid enum={0:u8, 1:u16, 2:u32, 3:6B, 4:NOP, 5:12B, 6:13B, 7:17B, 8:19B, 9:TIRECMP, 10:TIRESIZ}
field name="opcode" bits=24..31 role=enum fill=hatch enum={0:END, 1:COPY, 2:SCALE_PCT}
```

```mermaid
flowchart LR
    T13["13 SPEC\ncopy_car_spec()"] --> T15["15 BALANCE\n+rpm_delta, scale u16 torque"]
    T15 --> T19["19 COMPRES\n0 rows in retail (skipped)"]
    T19 --> T20["20 COMPUTE\nscale u16 torque"]
    T20 --> T21["21 DISPLAC\nscale u16 torque"]
    T21 --> T24["24 INCOOL\nscale u16 torque"]
    T24 --> T26["26 MUFFLER\nexhaust_bank_id, scale u16"]
    T26 --> T27["27 NATUNE\n+rpm_delta, scale u16"]
    T27 --> T28["28 POLISH\nscale u16 torque"]
    T28 --> T35["35 TURBINE\nwastegate, boost, scale u16"]
```

When opcode `2` (`PART_CMD_SCALE_U16`) runs on the 16 `unsigned short` torque bins (`CarSpec` offsets `0x13E..0x15C`), `apply_part_commands()` evaluates `*(unsigned short *)dst = (unsigned int)(*(unsigned short *)dst * mult) / 100;` with unsigned integer truncation after every single part. Because truncation fires at each stage rather than once at the end, percentage multipliers are **non-commutative** and systematically lose torque relative to exact multiplication.

Constructed numerical trace (evaluated directly from `apply_part_commands()` for a base torque bin of `210` with four percentage upgrades applied in alphabetical slot order: `15 BALANCE = 102%`, `20 COMPUTE = 103%`, `28 POLISH = 103%`, `35 TURBINE = 115%`):

| Stage | Slot & multiplier | Exact real value | Retail alphabetical (`102 -> 103 -> 103 -> 115`) | Reversed order (`115 -> 103 -> 103 -> 102`) |
| ---: | --- | ---: | ---: | ---: |
| `0` | `13 SPEC` base | `210.0000` | `210` | `210` |
| `1` | Stage 1 | `214.2000` / `241.5000` | `floor(210 * 102 / 100) = 214` | `floor(210 * 115 / 100) = 241` |
| `2` | Stage 2 | `220.6260` / `248.7450` | `floor(214 * 103 / 100) = 220` | `floor(241 * 103 / 100) = 248` |
| `3` | Stage 3 | `227.2448` / `256.2074` | `floor(220 * 103 / 100) = 226` | `floor(248 * 103 / 100) = 255` |
| `4` | Stage 4 | **`261.3315`** | `floor(226 * 115 / 100) =` **`259`** | `floor(255 * 102 / 100) =` **`260`** |

Four truncations drop exact `261.33` down to **`259`** (`-2.33` units lost), while merely reversing the order of the identical four multipliers yields **`260`** (`259 != 260`).

Basis: source
Builds: japan; usa; europe
Proof: `include/parts/apply_part_commands.inc`, `apply_part_commands()`, `include/parts/car_parts_cmd.h`, `src/GTMENU/shop/car_parts_apply.c`, `build_tuned_car_spec()`, `src/GTMAIN/cars/build_car_spec_from_parts.c`, `build_car_spec_from_parts()`, `include/tuning/car_setup.h`.

### `PART_CMDS_TIRES` executes twice with four dead NOPs, `19 COMPRES` is empty, and traded cars drop Brake Controller ownership

Four concrete quirks live across the tuning tables and shop installation code:

1. **Double execution of `PART_CMDS_TIRES` and four dead `PART_COPY_NOP` words:** `PART_CMDS_TIRES` (`include/parts/car_parts_cmd.h`) contains two identical `PART_COPY_TIRE_COMPOUND` instructions reading `src = 0` (`dst = 0x086`, then `dst = 0x087`) followed by two identical `PART_COPY_TIRE_LOAD` instructions reading `src = 2` (`dst = 0x06A`, then `dst = 0x06B`). Inside `apply_part_commands()`, `PART_COPY_TIRE_COMPOUND` and `PART_COPY_TIRE_LOAD` ignore the outer `dst` completely and recursively run `PART_CMDS_TIRE_COMPOUND` (20 commands covering *both* front and rear axles) and `PART_CMDS_TIRE_LOAD` (6 commands covering *both* axles) from table `36` (`TIRECMP`) and table `37` (`TIRESIZ`). Every tire build therefore runs all 26 copy commands twice in a row. In addition, `PART_CMDS_TIRE_COMPOUND` retains four dead `PART_COPY_NOP` (`size = 4`, `len = 0`) descriptors (`src=2 -> 0x11A`, `src=11 -> 0x12C`, `src=102 -> 0x123`, `src=111 -> 0x135`).
2. **Empty `19 COMPRES` slot:** Table `19` (`PART_TABLE_COMPRESSION` / `PART_COMPRESSION`) remains wired into `k_gtmenu_part_dispatch_table`, `k_gtmain_part_dispatch_table`, `GarageCar::compression`, and `put_on_part()`, yet contains 0 rows in retail `CARINF.DAT` and is explicitly stubbed (`break;`) in `gtmain_part_fits_car()` and `part_list_populate()` (`src/GTMENU/widgets/item_list.c`).
3. **Japan-only Racing Modification Weight Stage 3 gate:** Inside `part_install_purchased()` (`src/GTMENU/shop/part_install.c`), `#if GT_LOCALE_JP` tests `if (part_weight_stage((short)(car->parts[TUNE_SLOT_WEIGHT_RED] - 1)) < 3) return -4;`, rejecting Racing Modification (`NEED-LIGHTWEIGHT.HTM`) until Weight Reduction Stage 3 is installed. North America and Europe compile out that check and also swap the order of clearing `car->parts[TUNE_SLOT_WEIGHT_RED] = 0` relative to `set_part_settings()`.
4. **Traded-car `PART_BRAKE_CONTROLLER` ownership omission:** When buying a tuned car from a second Memory Card (`trade_buy_car()` in `src/GTMENU/ui/trade_screen.c`), `car_fitted_parts_value()` (`src/GTMENU/cars/car_filter.c`) includes `car->brake_controller` in the buyer's purchase price (`PART_BRAKE_CONTROLLER`, table 17), and `trade_buy_car()` copies the full 96-byte `GarageCar` (preserving the installed Brake Balance Controller). However, `parts_mark_traded_owned()` immediately beneath executes only 19 `MARK_OWNED` invocations, completely omitting `PART_BRAKE_CONTROLLER`. If the buyer later unequips or inspects Brake Balance Controller ownership in `g_gtmenu_owned_parts_bitfield`, the paid-for controller is not marked owned.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `include/parts/car_parts_cmd.h`, `PART_CMDS_TIRES`, `PART_CMDS_TIRE_COMPOUND`, `PART_CMDS_TIRE_LOAD`, `include/parts/apply_part_commands.inc`, `apply_part_commands()`, `src/GTMENU/widgets/item_list.c`, `part_list_populate()`, `src/GTMENU/shop/part_install.c`, `part_install_purchased()`, `src/GTMENU/cars/car_filter.c`, `car_fitted_parts_value()`, `parts_mark_traded_owned()`, `src/GTMENU/ui/trade_screen.c`, `trade_buy_car()`.

## License test rules, directional impact anisotropy, and A-7's invisible dummy car

### Four license test modes enforce distinct off-track rules while legalizing curbs and interpolating sub-tick stops

`race_ctrl_init()` and `race_ctrl_check_car()` (`src/GTMAIN/race/race_progress.c`) implement all 24 license exams through four modes (`RACE_CTRL_MODE_STOP_ZONE = 1` on B-1/B-2; `RACE_CTRL_MODE_SPLIT_TIME = 2` on B-3..B-7, A-1..A-6, A-8; `RACE_CTRL_MODE_BEST_LAP = 3` on B-8 and IA-1..IA-8; and `RACE_CTRL_MODE_TARGET_LAP = 4` on A-7):

```mermaid
stateDiagram-v2
    [*] --> RACE_CTRL_RESET : race_ctrl_init(mode, car, target, limit)
    RACE_CTRL_RESET --> RACE_CTRL_RUNNING : first active check
    RACE_CTRL_RUNNING --> RACE_CTRL_ABORTED : 4 wheels off-track (4) / wall > 0x400 (5)\nSTOP_ZONE front > limit (3) or off-track stop (4)
    RACE_CTRL_RUNNING --> RACE_CTRL_FINISHED : STOP_ZONE rear >= target & speed < 0x472 & off == 0 (1)\nSPLIT_TIME gap==1 / BEST_LAP or TARGET_LAP lap > target (1)
    RACE_CTRL_ABORTED --> [*]
    RACE_CTRL_FINISHED --> [*]
```

Every tick before mode-specific checks run, `car_count_offtrack_wheels()` counts wheels with `car->w[i].surface >= 2`. Because surface `0` is asphalt and surface `1` is curb/rumble strip, **riding all four wheels onto curbs never counts as off-track**. During driving, the global check aborts only when all four wheels leave track and curbs (`offtrack == 4`, return code `4`). Inside `RC_CHK_MODE_STOP_ZONE` (B-1 and B-2), `car_corner_course_span()` measures the car's rearmost and frontmost body corners (`rear`, `front`): overshooting `front > limit` aborts immediately (code `3`), while once `rear >= target` and octant-norm speed drops below `0x472` (`1,138` Q12 m/s = `1.00 km/h`), **even a single off-track wheel (`offtrack != 0`) aborts the exam** (code `4`). If `offtrack == 0`, `race_ctrl_check_car()` credits sub-tick deceleration time (`bonus = (speed * step) / 0x472`, where `step` is `50`/`100` in 1/3 ms NTSC or `20`/`40` in 1 ms PAL) onto `g_gtmain_race_clock_ticks` before finishing so braking stops resolve finer than one video frame.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/race_progress.c`, `race_ctrl_init()`, `car_count_offtrack_wheels()`, `race_ctrl_check_car()`, `race_ctrl_abort()`, `race_ctrl_finish()`, `src/GTMAIN/license/gtmain_license_tests.inc`.

### Octant-norm wall impact creates a 5.7% directional failure anisotropy (`90.00 km/h` axis-aligned vs. `84.85 km/h` at 45°)

`race_ctrl_check_car()` aborts any license test with code `5` whenever `car->impact > 0x400` (`1,024`). When a car strikes a barrier, `car_slide_along_wall()` (`src/GTMAIN/physics/car_collision.c`) projects velocity onto the wall tangent `(tx, tz)`, computes the velocity-loss vector `(dv_x, dv_z) = (vx - vel[0], vz - vel[1])`, and approximates its Euclidean magnitude using the two-dimensional **octant norm**:

```math
v1
octant_norm: speed = abs(dv_x) + abs(dv_z) - floor(min(abs(dv_x), abs(dv_z)) / 2)
impact_val: car_impact = floor((speed * 41) / 4096)
axis_thresh: v_axis = frac(102400, 4096) * 3.6 = 90.00
diag_thresh: v_45 = v_axis * frac(2 * sqrt(2), 3) = 84.85
```

Because `car_impact > 1024` requires `speed * 41 >= 1025 * 4096 = 4,198,400`, the exact integer cutoff is `speed >= 102,400` (`0x19000` Q12 m/s = `25.000 m/s` = **`90.00 km/h`**; `102,399 * 41 / 4096 = 1,024` survives while `102,400 * 41 / 4096 = 1,025` fails). For a barrier aligned with the world X or Z axis, the octant norm is exact and the test fails at `90.00 km/h` normal closing speed. For a barrier oriented at 45° to the world axes (`|dv_x| = |dv_z| = v / sqrt(2)`), the octant norm evaluates to `(3 / (2 * sqrt(2))) * v = 1.06066 * v`, overestimating true normal speed by `6.07%` and dropping the failure threshold by `1 - 2 * sqrt(2) / 3 = 5.719%` to **`84.85 km/h`**.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/physics/car_collision.c`, `car_slide_along_wall()`, `src/GTMAIN/race/race_progress.c`, `race_ctrl_check_car()`.

### License test A-7 spawns an invisible parked dummy car in slot 1 to anchor its 20-meter analytical oval

Unlike the other 23 license tests (which run on polygon track splines via `course_distance()`), A-7 (`gv4_license`, `mode = 4`, 5 laps) runs on a flat open skidpad whose lap progress is computed analytically by `oval_track_distance()` (`src/GTMAIN/physics/wheel_contacts.c`). Rather than hardcoding world coordinates for the oval's center and orientation, `init_race_state()` (`src/GTMAIN/race/race_grid_init.c`) detects A-7 specifically (`event_kind == 4 && session[car.id] == 1 && session[car.colour] == 6`) and constructs a hidden second car in slot 1:

1. Sets `g_gtmain_active_car_count = 2` and zeroes `g_gtmain_entry1_model_ptr = 0`, stripping the 3D mesh so slot 1 renders nothing.
2. In the `i == 1` initialization switch (`case GAME_MODE_LICENSE`), clears `flag_bit = 0` (excluding slot 1 from `draw_race_cars()` and live player flags) and forces `tbl_idx = -4` -> `control_mode = 4` (`CTRL_MODE_PARKED`).
3. Calls `place_car_on_grid()` to position slot 1 on the course's grid slot `1` marker, then passes `control_mode = 4` into `car_init()` -> `car_place()` (`src/GTMAIN/physics/car_physics_reset.c`).
4. Inside `car_place()`, `if (car->state == CAR_PLACE_STATE_PARKED)` invokes `oval_track_frame_set(car->pos, car->axis_x, car->axis_y)`, copying the invisible dummy car's exact position and orthonormal heading axes into `g_gtmain_oval_frame_origin`, `g_gtmain_oval_frame_axis_x`, and `g_gtmain_oval_frame_axis_y`.

Every physics tick during A-7, `car_update_progress()` (`src/GTMAIN/race/race_progress.c`) projects the player car into the invisible dummy car's local `(x, y)` frame inside `oval_track_distance()`: two parallel straight sections span `x` in `[-0xA000, +0xA000]` (`-10.0 m` to `+10.0 m`, exactly **20.0 m** between turn centers), joined by two semicircular hairpins (`atan2_long(...) * 84`, arc length `2048 * 84 / 4096 = 42.0 m` each, radius `42 / pi ≈ 13.37 m`) for a continuous analytical perimeter of `0x7C000 << 4 = 0x7C0000` (`124.0 m` in Q16 meters).

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/race_grid_init.c`, `init_race_state()`, `src/GTMAIN/physics/car_physics_reset.c`, `car_place()`, `src/GTMAIN/physics/wheel_contacts.c`, `oval_track_frame_set()`, `oval_track_distance()`, `src/GTMAIN/race/race_progress.c`, `race_ctrl_init()`, `car_update_progress()`, `src/GTMAIN/license/gtmain_license_tests.inc`, `src/GTMAIN/license/license_result_draw.c`, `init_license_test()`.
