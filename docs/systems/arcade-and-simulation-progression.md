# Arcade unlocks, license progression, and championship events

Gran Turismo splits progression state across two distinct halves of `GtosSpuState` (`include/system/gtos_state.h`): Arcade Mode's 8-track × 3-difficulty bitflag matrix (`g_gtmain_arcade_records_bss + 0x8FC`, unlocking bonus tracks, bonus manufacturers, the Arcade ending movie, and GT Hi-Fi 60/50 Hz mode) and Simulation (GT) Mode's 24-test license leaderboards, 22-event championship/endurance/spot-race table, 600-day deterministic used-car calendar, and 100-car garage.

## Arcade Mode unlock matrix

Inside `g_gtmain_arcade_progress_records` (aliased as `g_gtmain_arcade_records_bss` in `GTOS`), offset `+0x8FC` (2,300 bytes) stores an `unsigned char flags[8][4]` matrix indexed by `[course_idx 0..7][class_idx 0..2]` (Classes A, B, and C, plus 1 pad byte per track). Winning an Arcade race in 1st place (`g_gtmain_player_finish_rank == 0` in `arcade_race_result()`, `src/GTMAIN/race/arcade_finish.c`) sets one difficulty bit from `save->shift`:

- **Easy (`shift == 0`):** `flags[course][class] |= 1` (bit 0).
- **Normal (`shift == 1`):** `flags[course][class] |= 2` (bit 1).
- **Hard (`shift == 2`):** `flags[course][class] |= 4` (bit 2).

Every Arcade unlock check reads directly from this 8×3 matrix:

| Unlock gate | Function & source | Exact bit condition | Effect |
| --- | --- | --- | --- |
| Tracks 0–3 (`idx < 4`) | `arcade_entry_unlocked()` (`include/arcade/arcade_entry_unlocked.inc`) | Always returns `1` | Open from cold boot |
| Bonus tracks 4–7 (`idx = 4..7`) | `arcade_entry_unlocked()` (`base + 2284`, i.e., `flags[idx - 4][0..2]`) | All 3 classes (`0..2`) of track `idx - 4` have `flags != 0` (any difficulty) | Unlocks paired bonus track |
| Bonus makers 8–11 (`idx = 8..11`) | `arcade_bonus_maker_count()` (`src/GTOS/arcade/arcade_bonus_makers.c`) | Sums `arcade_entry_unlocked(8..11)` checking `flags[4..7][0..2] != 0` | Unlocks up to 4 bonus Arcade manufacturers |
| Arcade Ending Movie (`gtend.exe`) | `arcade_ending_unlocked()` / `all_arcade_tracks_cleared_normal()` | Every entry in `flags[0..7][0..2]` has value `>= 2` (Normal or Hard cleared on all 8 tracks × 3 classes) | First transition from `0` to `1` in `arcade_race_result()` sets `next_exe = "gtend.exe"` |
| GT Hi-Fi Mode (`GAME_MODE_HIFI`) | `arcade_hifi_unlocked()` / `all_arcade_tracks_cleared_hard()` | Every entry in `flags[0..7][0..2]` has value `>= 4` (Hard cleared on all 8 tracks × 3 classes) | Unlocks 60 Hz NTSC / 50 Hz PAL `hifi_shortway`, `hifi_highway`, and `hifi_outbahn` |

## Simulation Mode license tests

Simulation Mode gates championship tiers behind three 8-test license groups (`B`, `A`, and `IA`, 24 tests total in `src/GTMAIN/license/gtmain_license_tests.inc`). Each attempt inside `run_gt_mode_session()` (`src/GTMAIN/race/gt_mode_session.c`) increments `g_gtmain_game_day_counter++` even if aborted or failed.

```mermaid
flowchart TD
    BOOT["BOOT init_default_records(): seed records[0] = G.T.GOLD, records[1] = G.T.SILVER in SaveRecords.license_records[3][8][8]"]
    RUN["run_race_loop() -> race_ctrl_check_car(): abort on 4 wheels off-track (code 4), wall impact > 0x400 (code 5), or overshoot (code 3)"]
    EVAL["evaluate_license_test_result(): cur <= records[0] -> Gold (3); <= records[1] -> Silver (2); <= test->time_limit -> Bronze (1); else Fail (0)"]
    STORE["license_store_result(): update best rank, insert cur into records[0..7] if time < records[i].time (tightening future Gold/Silver!)"]
    MASK{"license_group_completion_masks(): gold_before != 0xFF and gold_after == 0xFF?"}
    PRIZE["garage_add_car(g_gtmain_special_demo_car_codes[event_index]): B=dcphn, A=t-rdn, IA=n-00n"]
    MENU["license_result_menu(): JP skips screen on medal < 0; West skips screen on medal <= 0"]

    BOOT --> RUN --> EVAL --> STORE --> MASK
    MASK -->|"Yes (flags |= 2)"| PRIZE --> MENU
    MASK -->|"No"| MENU
```

- **Four license test modes (`src/GTMAIN/race/race_progress.c`):** Mode 1 (0–400/1000 m acceleration and braking box, verifying rear corner past `target`, front corner short of `limit`, speed `< 0x472` = 1.0 km/h with 0 off-track wheels, plus sub-tick stop credit), Mode 2 (single sector split), Mode 3 (full lap), and Mode 4 (analytical stadium oval via `oval_track_distance()`, lap length `0x7C0000`).
- **Mutable Gold/Silver thresholds:** Because `evaluate_license_test_result()` reads `records[0].time` and `records[1].time` directly from the same 8-entry leaderboard that `license_store_result()` inserts new records into, beating `"G.T.GOLD"` makes the player's own record the new Gold target and demotes `"G.T.GOLD"` to Silver on subsequent attempts ([../findings/rng-and-prize-cars.md](../findings/rng-and-prize-cars.md#earning-a-gold-license-time-tightens-future-gold-and-silver-thresholds-on-that-test)).
- **All-gold prize cars:** Completing all 8 Golds (`0xFF` mask) in B, A, or IA License awards `"dcphn"`, `"t-rdn"`, or `"n-00n"` once on the `!= 0xFF` -> `== 0xFF` transition.
- **Regional timing and menu differences:** Western builds lengthen B-3 (+1.0 s), IA-4 (+1.0 s bronze / +1.2 s silver), and IA-7 (+3.0 s bronze / +2.3 s silver), and change `license_result_menu()` from `if (medal < 0)` to `if (medal <= 0)`, skipping the `"FAILED"` screen on `medal == 0`.

## Championship, Endurance, and Spot Race lifecycle

`g_gtmain_champ_event_table[22]` (`src/GTMAIN/race/gt_event_record.c`) defines all 22 Simulation Mode events (`GtLeagueEvent` `0..21`):

- **Four GT League tiers (`0..3`):** Sunday Cup (3 × 2 laps), Clubman Cup (3 × 2), GT Cup (4 × 3), and GT World Cup (6 × 3). Winning GT World Cup (`event == 3`, `place == 0`) with Sunday, Clubman, and GT Cup already won (`(state->best.word & 0xFFFFFF) == 0x10101`) sets `next_exe = "gtend.exe"`.
- **Ten Special Events (`4..9`, `15..18`):** Tuned Cup, Normal Cup (5 × 5 laps each), Lightweight, FF, FR, 4WD, Mega Speed (3 × 2 laps each), and US vs JP, UK vs JP, UK vs US (5 × 3 laps each). All ten award from 2-car 50/50 pools in `g_gtmain_champ_prize_car_table[48]`.
- **Five Spot Races (`10..14`):** Single 2-lap races drawing from the Arcade Class A/B/C opponent pools with zero prize cars (`prize_cars = 0`) and `purse[7] = 0`.
- **Three Endurance Races (`19..21`):** Grand Valley 300 km (60 laps, `"t-plr"`), SSR11 All-Night I (30 laps, `"n-15r"`), and SSR11 All-Night II (30 laps, `"n-33n"`). All three pay their credit purse via `award_race_credits()` (`purse[1]`) and have `purse[7] == 0`, causing `award_race_prize()` to add the guaranteed prize car to the garage while skipping `prize_result_menu()`.

Each round steps through `setup_championship_stage()` across three phases (`CHAMP_STAGE_QUALIFY` 1-lap solo qualifying -> `generate_qualifying_times()` -> `award_race_credits(0)` pole bonus; `CHAMP_STAGE_FINAL` 6-car race -> `store_race_record(1)` -> `award_race_credits(1)`; and `CHAMP_STAGE_PIT_MENU` free-practice/tuning). On series completion, `award_race_prize()` awards `purse[7]` (clamped at 2,000,000,000 stored units), invokes `award_prize()` (`*RCNT2_COUNT_ADDR % count` in Japan vs `timer_seed_west() % count` in West -> `garage_add_car()`), and updates `state->best.places[idx]`.

### Persistent event-record slot mapping (`RaceResults::records[64]`)

`current_gt_event_record()` (`src/GTMAIN/race/gt_event_record.c`) maps each `(event_kind, round_index)` pair into a fixed 64-slot `RaceRecord` array (each holding three `RecordEntry` rows: `[0]` best lap, `[1]` qualifying, `[2]` final race):

| Event range (`GtLeagueEvent`) | `RaceResults::records[]` slots | Track count / note |
| --- | --- | --- |
| `0` Sunday / `1` Clubman / `2` GT / `3` GT World Cup | `0..2`, `3..5`, `6..9`, `10..15` | 3 + 3 + 4 + 6 rounds |
| `4` Tuned / `5` Normal / `7` FF / `8` FR / `6` Lightweight / `9` 4WD | `16..20`, `21..25`, `26..28`, `29..31`, `32..34`, `35..37` | 5 + 5 + 3 + 3 + 3 + 3 rounds |
| `10`–`14` Spot Races 1–5 | `38..42` (`event_kind + 28`) | 5 single-race events |
| `15` Mega Speed / `16` US-JP / `17` UK-JP / `18` UK-US | `43..45`, `46..50`, `51..55`, `56..60` | 3 + 5 + 5 + 5 rounds |
| `19` GV300 / `20` SSR11 I / `21` SSR11 II Endurances | `61`, `62`, `63` | 3 endurance records |

### Course table mapping (`k_gtmain_course_name_table[22]` and Hi-Fi variants)

`src/GTMAIN/race/gt_mode_session.c` maps course indices `0..20` (`k_gtmain_course_name_table`) across the 10 forward circuits (`testline`, `mini`, `short`, `shortway`, `mountain`, `autumn`, `test_in2`, `highway`, `circuit`, `outbahn`), their 10 reverse counterparts (`rev_*`), and Test Course (`speed`), while `k_gtmain_hifi_course_name_table[7]` maps the three GT Hi-Fi 60/50 Hz night tracks (`hifi_shortway`, `hifi_highway`, `hifi_outbahn`, repeated twice for forward/reverse slots).

## Calendar days, used-car cycle, and garage capacity

Every race, license test, or machine test advances `game_day`, which drives the deterministic 600-day used-car rotation in `GTMENU`: `used_car_cycle_index()` (`src/GTMENU/widgets/item_list.c`) evaluates `(game_day_get() % 600) / 10` across 60 ten-day snapshots stored in `MENU_RAW.ARC` entry 4. Both `GTMAIN`'s `garage_add_car()` and `GTMENU`'s `garage_add_car_entry()` enforce a strict 100-car garage ceiling (`if (count >= 100)`), declining new cars cleanly rather than overwriting existing slots.

For exact prize-car pools, PRNG equations, and the 108-byte `garage_add_car_entry()` spill on slot 99, see [../findings/rng-and-prize-cars.md](../findings/rng-and-prize-cars.md); for tuning shops and part installation rules, see [purchases-and-parts.md](purchases-and-parts.md).

Proof: `include/arcade/arcade_entry_unlocked.inc` (`arcade_entry_unlocked`), `src/GTOS/arcade/arcade_bonus_makers.c` (`arcade_bonus_maker_count`), `src/GTMAIN/race/arcade_finish.c` (`arcade_race_result`), `src/GTMAIN/license/license_briefing.c`, `src/GTMAIN/license/license_record.c` (`evaluate_license_test_result`), `src/GTMAIN/license/license_records_update.c` (`license_store_result`), `src/GTMAIN/race/gt_event_record.c` (`g_gtmain_champ_event_table`, `current_gt_event_record`), `src/GTMAIN/race/championship_session.c` (`setup_championship_stage`, `award_race_prize`), `src/GTMENU/widgets/item_list.c` (`used_car_cycle_index`).
