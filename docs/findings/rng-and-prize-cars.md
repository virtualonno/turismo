---
schema: monograph.findings.v1
slug: rng-and-prize-cars
title: RNG, prize cars, and progression draws
kind: mechanics
status: evidenced
basis: [source, build-diff]
builds: [japan, usa, europe]
order: 20
---

# RNG, prize cars, and progression draws

Gran Turismo 1 has no prize-car roulette wheel and no persisted RNG seed in Memory Card saves. Every randomized draw in `GTMAIN` and Western `BOOT` stems either from live hardware Root Counter 2 (`RCNT2_COUNT_ADDR` at `0x1F801120`, ticking at sysclk/8 ≈ 4.2336 MHz) or from one 32-bit linear congruential generator `lcg_next()` whose recurrence `17 * s + 17` (mod `2^32`) Polyphony carried straight forward into *Gran Turismo 3*.

Direct code reading across `src/BOOT/`, `src/GTMAIN/`, and `src/GTMENU/` maps every prize-car pool, paint draw, opponent generator, qualifying-time spread, used-car cycle, and license-threshold update, uncovering four subtle edge behaviors: a 1-in-500 zero-interval risk in `generate_qualifying_times()`, silent skipping of `prize_result_menu()` on Endurance victories and max-credit accounts, self-tightening license Gold and Silver time thresholds stored inside the live leaderboard, and a 108-byte `EQUIP` template copy into 96-byte `GarageCar` slots inside `GTMENU`.

## Randomness and reward mechanisms at a glance

| Subsystem | Entropy / RNG mechanism | Scope |
| --- | --- | --- |
| Core PRNG (`lcg_next()`) | `next = seed + (seed << 4) + 0x11` (`17 * seed + 17` mod `2^32`) | All builds (`GTMAIN`; plus `BOOT` in US/EU) |
| Race seed (`RACE_RNG_SEED()`) | Japan: single 16-bit read of `RCNT2_COUNT_ADDR` (`0x1F801120`); West: `timer_seed_west()` (4 reads XORed at shifts `0, 6, 12, 18`) | JP vs US/EU |
| Championship prize car (`award_prize()`) | Japan: `(*RCNT2_COUNT_ADDR) % count`; West: `timer_seed_west() % count` (uniform parity/residue over 1-car or 2-car tables) | All builds (seed source differs) |
| Prize car paint (`garage_add_car()`) | Fresh `RACE_RNG_SEED()`, stepped once with `lcg_next(&seed) % car_paint_count(idx)` | All builds |
| Full garage ceiling (`garage_add_car()`) | `if (count >= 100) return 0;` cleanly skips award without overwriting or setting `flags |= 2` | All builds |
| Endurance / max-credit prize screen (`award_race_prize()`) | `if (amount != 0)` skips `prize_result_menu()` even when `award_prize()` added a car (`purse[7] == 0` on all 3 Endurances) | All builds |
| All-gold license awards (`run_gt_mode_session()`) | Guaranteed `"dcphn"` (B), `"t-rdn"` (A), `"n-00n"` (IA) on `gold_before != 0xFF` -> `gold_after == 0xFF` | All builds |
| Self-tightening license medals (`evaluate_license_test_result()`) | Reads live `records[0].time` (Gold) and `records[1].time` (Silver) from the same 8-entry table `license_store_result()` inserts into | All builds |
| Opponent lineup (`pick_opponent_cars()`) | `CarPickupRandom()` enforces unique first-char maker + color group (up to 256 retries); Arcade 6th slot duplicates one of `out[0..4]` | All builds |
| Qualifying times (`generate_qualifying_times()`) | Reuses `g_gtmain_race_rng_seed`; initial `interval = lcg_next % 500` can equal `0` before `% interval` | All builds |
| Used-car lot (`used_car_cycle_index()`) | Deterministic `(game_day_get() % 600) / 10` (60 ten-day cycles from `MENU_RAW.ARC` entry 4, zero RNG) | All builds |

## Hardware timer seeding and the 17s + 17 LCG

### `lcg_next()` advances by 17s + 17 and Western builds mix four hardware counter reads

Both `src/GTMAIN/cars/car_paint_colors.c` (all builds) and `src/BOOT/system/lcg_next.c` (Western `BOOT`) implement the exact same 32-bit LCG:

```math
v1
state: s_next = (17 * s_k + 17) % 2^32
jp_seed: seed_jp = u16(RCNT2_COUNT_ADDR)
west_seed: seed_west = xor(xor(xor(c0, c1 << 6), c2 << 12), c3 << 18)
```

In Japan, `RACE_RNG_SEED()` reads the 16-bit hardware Root Counter 2 (`0x1F801120`) once, yielding a 16-bit seed `[0, 65535]`. In North America and Europe, `timer_seed_west()` (`src/BOOT/system/timer_seed.c`, also linked into Western `GTMAIN`) reads `*(volatile unsigned short *)RCNT2_COUNT_ADDR` four consecutive times (`c0`, `c1`, `c2`, `c3`), XORing shifted samples at offsets `0`, `6`, `12`, and `18` bits to populate a 32-bit seed (bits 0–31 covered, with upper bits `32..33` truncated by 32-bit `unsigned int` shift).

```bitfield
v1
word bits=32 endian=little title="timer_seed_west(): four consecutive 16-bit RCNT2_COUNT_ADDR reads XOR-mixed"
field name="c0[5:0]" bits=0..5 role=count
field name="c0 ^ c1" bits=6..11 role=flag fill=light
field name="c0 ^ c1 ^ c2" bits=12..15 role=flag fill=solid
field name="c1 ^ c2" bits=16..17 role=flag fill=light
field name="c1 ^ c2 ^ c3" bits=18..21 role=flag fill=solid
field name="c2 ^ c3" bits=22..27 role=flag fill=light
field name="c3[13:10]" bits=28..31 role=count
```

Western `BOOT` (`src/BOOT/system/default_records.c`, `src/BOOT/system/random_order.c`) uses this generator at cold boot inside `init_gtos_state_tables()` to initialize two 10-element music shuffle permutations (`shuffle_0` and `shuffle_1` inside `GtosSpuState`) via `init_shuffle()` -> `fill_random_order()` (Fisher–Yates style sequential drawing seeded from `timer_seed_west()`). In Japan, `BOOT` omits those shuffle tables and `src/GTMAIN/math/shuffle_fill_order.c` seeds `fill_random_order()` from a single `RCNT2_COUNT_ADDR` read.

Because `lcg_next()` has odd multiplier `17 ≡ 1 (mod 4)` and odd increment `17`, it satisfies the Hull–Dobell conditions for a full period of `2^32`, but its low bits have short periods (bit 0 strictly alternates `0, 1, 0, 1, ...` on every call, and `s mod 4` cycles through all four residues with period 4). Starting from example seed `0x00001234`:

| Step `k` | `lcg_next(&seed)` (`hex`) | Bit 0 (`mod 2`) | Low 2 bits (`mod 4`) | `mod 500` |
| ---: | --- | ---: | ---: | ---: |
| 0 (seed) | `0x00001234` | `0` | `0` | `160` |
| 1 | `0x00013585` | `1` | `1` | `237` |
| 2 | `0x00148DE6` | `0` | `2` | `46` |
| 3 | `0x015D6C57` | `1` | `3` | `299` |
| 4 | `0x173431D8` | `0` | `0` | `100` |
| 5 | `0x8A774F69` | `1` | `1` | `421` |
| 6 | `0x31EC460A` | `0` | `2` | `10` |

Any modulus that is a power of two (such as `car_paint_count(idx) == 2, 4, 8`) therefore inherits low-bit regularity whenever the same seed advances across multiple calls, whereas `award_prize()` bypasses `lcg_next()` altogether and takes the raw hardware timer modulo `count`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/BOOT/system/lcg_next.c`, `src/BOOT/system/timer_seed.c`, `timer_seed_west()`, `src/BOOT/system/default_records.c`, `init_gtos_state_tables()`, `src/BOOT/system/random_order.c`, `fill_random_order()`, `src/GTMAIN/cars/car_paint_colors.c`, `lcg_next()`, `src/GTMAIN/math/shuffle_fill_order.c`.

## Championship prize-car pools, purses, and silent screen skips

### Complete 22-event table: ten 50/50 prize pools, six guaranteed awards, and six prize-free events

`g_gtmain_champ_event_table[22]` (`src/GTMAIN/race/gt_event_record.c`) pairs each Simulation Mode championship, endurance, and spot race with its course list, 9-entry `purse` (`purse[0]` = qualifying pole bonus, `purse[1..6]` = 1st–6th single-race payouts, `purse[7]` = series overall winner bonus, all in stored credits = `yen / 100` in West), lap count, opponent roster, and pointer into the 48-slot NUL-delimited `g_gtmain_champ_prize_car_table[48]` (`src/GTMAIN/race/gtmain_race_tables.c`):

| Event (`GtLeagueEvent`) | Races × Laps | Pole / 1st / Series Bonus (`purse[0]` / `[1]` / `[7]`) | Prize-car pool (`g_gtmain_champ_prize_car_table`) | Draw odds |
| --- | ---: | ---: | --- | --- |
| `0` Sunday Cup | 3 × 2 | 1,500 / 3,000 / 15,000 | `"a-emn"` (slot 34) | 100% |
| `1` Clubman Cup | 3 × 2 | 2,500 / 7,000 / 20,000 | `"c-30n"` (slot 36) | 100% |
| `2` GT Cup | 4 × 3 | 5,000 / 10,000 / 25,000 | `"t-hvr"` (slot 38) | 100% |
| `3` GT World Cup | 6 × 3 | 10,000 / 20,000 / 50,000 | *(none — slot 40 is `0`; triggers `gtend.exe`)* | — |
| `4` Tuned Cup | 5 × 5 | 10,000 / 50,000 / 100,000 | `"t-pnn"`, `"s-pbn"` (slots 16–17) | 50% / 50% |
| `5` Normal Cup | 5 × 5 | 10,000 / 50,000 / 100,000 | `"n-32n"`, `"t-ron"` (slots 13–14) | 50% / 50% |
| `6` Lightweight Cup | 3 × 2 | 2,000 / 5,000 / 10,000 | `"a-ian"`, `"h-vrn"` (slots 19–20) | 50% / 50% |
| `7` FF Challenge | 3 × 2 | 1,500 / 5,000 / 10,000 | `"t-eln"`, `"h-rxn"` (slots 4–5) | 50% / 50% |
| `8` FR Challenge | 3 × 2 | 1,500 / 5,000 / 10,000 | `"n-18n"`, `"n-13n"` (slots 7–8) | 50% / 50% |
| `9` 4WD Challenge | 3 × 2 | 1,500 / 5,000 / 10,000 | `"s-v4n"`, `"m-nnn"` (slots 10–11) | 50% / 50% |
| `10`–`14` Spot Races 1–5 | 1 × 2 | 500 / 1,000 / 0 | *(null pointer)* | — |
| `15` Mega Speed Cup | 3 × 2 | 5,000 / 15,000 / 30,000 | `"t-oan"`, `"l-7cn"` (slots 31–32) | 50% / 50% |
| `16` US vs JP | 5 × 3 | 3,000 / 10,000 / 20,000 | `"m-tor"`, `"d-pgr"` (slots 22–23) | 50% / 50% |
| `17` UK vs JP | 5 × 3 | 3,000 / 10,000 / 20,000 | `"h-err"`, `"v-rbr"` (slots 25–26) | 50% / 50% |
| `18` UK vs US | 5 × 3 | 3,000 / 10,000 / 20,000 | `"a-a7r"`, `"d-phr"` (slots 28–29) | 50% / 50% |
| `19` Grand Valley 300 km | 1 × 60 | 20,000 / 300,000 / 0 | `"t-plr"` (slot 41) | 100% |
| `20` SSR11 All-Night I | 1 × 30 | 20,000 / 150,000 / 0 | `"n-15r"` (slot 43) | 100% |
| `21` SSR11 All-Night II | 1 × 30 | 20,000 / 150,000 / 0 | `"n-33n"` (slot 45) | 100% |

Every prize car added by `award_prize()` passes through `garage_add_car()` (`src/GTMAIN/ai/opponent_lineup.c`):

1. Draws a fresh `seed = RACE_RNG_SEED()` and picks paint index `n = (unsigned int)lcg_next(&seed) % car_paint_count(find_car_index_by_code(name))`.
2. Checks `if (count >= 100) return 0;` — a full 100-car garage declines the award without overwriting existing cars.
3. Loads `CARINF.DAT`, locates the `EQUIP` preset template row (`ents[0]`, 108-byte stride), copies **96 bytes** (`sizeof(GarageCar)`) into `g->records[count]`, ORs `n << 12` into `flags`, stores `cars[code & 0xfff].id` in `g->ids[count]`, increments `g->count`, and returns `1`.

Winning the GT World Cup (`event == 3`, `place == 0`) with Sunday, Clubman, and GT Cup already won (`(state->best.word & 0xffffff) == 0x10101`) sets `next_exe = (int)"gtend.exe"`.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/gt_event_record.c`, `g_gtmain_champ_event_table`, `award_prize()`, `award_race_prize()`, `src/GTMAIN/race/gtmain_race_tables.c`, `g_gtmain_champ_prize_car_table`, `src/GTMAIN/ai/opponent_lineup.c`, `garage_add_car()`.

### Endurance wins and max-credit accounts silently skip `prize_result_menu()` even after adding a prize car

Inside `award_race_prize()` (`src/GTMAIN/race/gt_event_record.c`), credit clamping and screen dispatch run in this exact order:

```c
    if (place == 0) {
        char **prizes = event->prize_cars;
        amount = purse[7];
        flags |= 1;
        if (award_prize(prizes))
            flags |= 2;
    }
    total = credits + amount;
    if (total >= 2000000000) {
        amount += 2000000000;
        amount -= total;
        total = 2000000000;
    }
    g_gtmain_player_credits = total;
    if (amount != 0)
        prize_result_menu(1, place, amount, total, flags);
```

Two distinct scenarios drive `amount` to `0` after `award_prize(prizes)` has already added the car to the garage and set `flags |= 2`:

- **All three Endurance races (`19` GV300, `20` SSR11 I, `21` SSR11 II):** Their race purse lives in `purse[1]` (paid earlier in `award_race_credits()`), while their series bonus `purse[7]` is `0`. `award_race_prize()` adds `"t-plr"`, `"n-15r"`, or `"n-33n"` silently to the garage and never invokes `prize_result_menu()` from `award_race_prize()`.
- **Maxed-out credit balance (`2,000,000,000` stored units):** Adding any nonzero `purse[7]` exceeds `2,000,000,000`, so the clamp computes `amount = amount + 2000000000 - (2000000000 + amount) = 0`, skipping the championship bonus and prize-car reveal screen while still depositing the prize car into the garage.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/race/gt_event_record.c`, `award_race_prize()`, `award_race_credits()`, `src/GTMAIN/race/gtmain_race_tables.c`, `g_gtmain_gv300_enduro_purse`, `g_gtmain_ssr11_enduro_purses`.

## License thresholds and all-gold bonus cars

### Earning a Gold license time tightens future Gold and Silver thresholds on that test

At cold boot, `init_default_records()` (`src/BOOT/system/default_records.c`) populates slots `0` (`"G.T.GOLD"`) and `1` (`"G.T.SILVER"`) of each test's 8-entry leaderboard (`board->license_records[3][8][8]`) with `k_boot_default_record_times[3][8][2]`. During a license exam, `evaluate_license_test_result()` (`src/GTMAIN/license/license_briefing.c`) reads the Bronze cut-off from the static `LicenseTestInfo` (`test->time_limit`), but reads the Gold and Silver cut-offs **live from slots `0` and `1` of that mutable leaderboard** (`current_license_time_targets()`):

- `cur <= records[0].time` -> `medal = 3` (Gold)
- `records[0].time < cur <= records[1].time` -> `medal = 2` (Silver)
- `records[1].time < cur <= test->time_limit` -> `medal = 1` (Bronze)
- `test->time_limit < cur` -> `medal = 0`, `res = -1` (Fail)

Immediately afterward, `license_store_result()` (`src/GTMAIN/license/license_record.c`) scans `records[0..7]` for the first entry with `records[i].time == 0 || time < records[i].time` and shifts slower entries down by one slot. Consequently, once a player beats `"G.T.GOLD"` on a test, their own faster time occupies `records[0].time` and `"G.T.GOLD"` shifts down into `records[1].time`: future runs on that test must match or beat the player's personal record for Gold and beat the original Gold time merely to earn Silver (while exact ties still earn the higher medal because `evaluate_license_test_result()` tests strict `<`).

When `license_store_result()` detects `license_group_completion_masks()` transitioning the upper 16-bit all-gold mask from `!= 0xFF` to `0xFF`, it sets `flags |= 2`. `run_gt_mode_session()` (`src/GTMAIN/race/gt_mode_session.c`) then calls `garage_add_car(g_gtmain_special_demo_car_codes[SESSION->event_index])`, awarding `"dcphn"` (B License), `"t-rdn"` (A License), or `"n-00n"` (IA License) with a freshly drawn paint color (`flags |= 4` if the garage had room).

Basis: source
Builds: japan; usa; europe
Proof: `src/BOOT/system/default_records.c`, `init_default_records()`, `src/BOOT/system/gold_silver_entries.c`, `init_gold_silver_entries()`, `src/GTMAIN/license/license_briefing.c`, `evaluate_license_test_result()`, `src/GTMAIN/license/license_record.c`, `license_store_result()`, `src/GTMAIN/race/gt_mode_session.c`, `g_gtmain_special_demo_car_codes`, `run_gt_mode_session()`.

### Complete 24-test license target table (`k_boot_default_record_times` and `g_lic_tests_*`)

Every initial Gold (`records[0]`), Silver (`records[1]`), and Bronze (`test->time_limit`) target verified directly from `src/BOOT/system/default_records.c`, `include/gt_ui_manifests.h`, and `src/GTMAIN/license/gtmain_license_tests.inc`:

| Test | Mode | Car | Course | Initial Gold (`records[0]`) | Initial Silver (`records[1]`, JP -> West) | Bronze (`time_limit`, JP -> West) |
| --- | ---: | --- | --- | ---: | ---: | ---: |
| B-1 | 1 | `ademn` | `TC_lisence` | `0:34.750` | `0:35.200` | `0:36.000` |
| B-2 | 1 | `mgntn` | `TC_lisence` | `0:26.400` | `0:26.700` | `0:27.000` |
| B-3 | 2 | `hdeln` | `DF_lisence` | `0:28.150` | `0:28.500` | `0:29.000` -> **`0:30.000`** |
| B-4 | 2 | `ns15n` | `DF_lisence` | `0:24.800` | `0:25.500` | `0:26.000` |
| B-5 | 2 | `mgntn` | `DF_lisence` | `0:23.650` | `0:24.300` | `0:25.000` |
| B-6 | 2 | `mftnn` | `HSR_lisence` | `0:26.350` | `0:27.000` | `0:28.000` |
| B-7 | 2 | `ns15n` | `HSR_lisence` | `0:25.750` | `0:26.300` | `0:27.000` |
| B-8 | 3 | `amian` | `testline` | `1:19.500` | `1:20.500` | `1:22.000` |
| A-1 | 2 | `tspnn` | `DF_lisence_2` | `0:32.400` | `0:33.000` | `0:34.000` |
| A-2 | 2 | `tspnn` | `autumn_license` | `0:24.760` | `0:25.200` | `0:26.000` |
| A-3 | 2 | `afd7n` | `gv1_license` | `0:42.800` | `0:43.200` | `0:44.000` |
| A-4 | 2 | `nr34n` | `TMt_lisence` | `0:37.400` | `0:38.300` | `0:39.000` |
| A-5 | 2 | `hpnvn` | `gv2_license` | `0:30.200` | `0:30.700` | `0:32.000` |
| A-6 | 2 | `tmr2n` | `DF_lisence_3` | `0:26.150` | `0:26.500` | `0:27.000` |
| A-7 | 4 | `sipbn` | `gv4_license` | `0:29.500` | `0:31.000` | `0:33.000` |
| A-8 | 2 | `tspnn` | `gv3_license` | `1:05.600` | `1:06.000` | `1:08.000` |
| IA-1 | 3 | `vgrfn` | `testline` | `1:03.990` | `1:05.200` | `1:07.000` |
| IA-2 | 3 | `dvpgn` | `highway` | `1:26.350` | `1:27.000` | `1:30.000` |
| IA-3 | 3 | `vgrfn` | `circuit` | `1:57.880` | `1:59.900` | `2:03.000` |
| IA-4 | 3 | `dvpgn` | `test_in2` | `1:18.630` | `1:19.300` -> **`1:20.500`** | `1:23.000` -> **`1:24.000`** |
| IA-5 | 3 | `vgrfn` | `autumn` | `1:20.240` | `1:21.100` | `1:24.000` |
| IA-6 | 3 | `dvpgn` | `mountain` | `1:28.540` | `1:29.500` | `1:33.000` |
| IA-7 | 3 | `vgrfn` | `outbahn` | `2:06.330` | `2:07.700` -> **`2:10.000`** | `2:11.000` -> **`2:14.000`** |
| IA-8 | 3 | `dvpgn` | `rev_circuit` | `1:55.428` | `1:56.600` | `1:59.000` |

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/BOOT/system/default_records.c`, `init_default_records()`, `include/gt_ui_manifests.h`, `src/BOOT/system/gold_silver_entries.c`, `init_gold_silver_entries()`, `src/GTMAIN/license/gtmain_license_tests.inc`, `src/GTMAIN/license/license_briefing.c`, `evaluate_license_test_result()`, `src/GTMAIN/license/license_record.c`, `license_store_result()`, `src/GTMAIN/race/gt_mode_session.c`, `g_gtmain_special_demo_car_codes`, `run_gt_mode_session()`.

## Opponent generation, qualifying seed reuse, and used-car cycles

### Opponent picking guarantees unique manufacturers and colors up to 256 retries, while Arcade slot 5 duplicates an earlier rival

`generate_opponent_lineup()` (`src/GTMAIN/ai/opponent_qualify.c`) acquires `seed = RACE_RNG_SEED()` during live racing (or reuses `g_gtmain_race_rng_seed` during replays) and passes `rng_state` sequentially through `pick_opponent_cars()` and `pick_opponent_car_colors()`:

- **Manufacturer uniqueness (`pick_opponent_cars()`):** Caps the unique draw loop at `n = (count < 6) ? count : 5`. For each slot `0..n-1`, it steps `lcg_next(rng)` once before looping up to `256` retries via `static __inline__ CarPickupRandom(rng, size)` (`(unsigned int)lcg_next(rng) % size`), rejecting any car whose manufacturer prefix (`*list[index]`) matches the player's car prefix or any previously picked rival's prefix, or whose car index collides. After filling `0..n-1`, if `count > 5` (such as `setup_arcade_opponents()` in `src/GTMAIN/ai/arcade_opponents.c` passing `count = 6` for a 6-car field), slot `5` copies `out[CarPickupRandom(rng, 5)]`, duplicating one of the first five rivals before the first `n` slots are selection-sorted by ascending original table index.
- **Color-group uniqueness (`pick_opponent_car_colors()`):** For each picked rival with `>= 2` paint entries, draws `CarPickupRandom(rng, size)` up to `256` times, rejecting `'-'` entries, the player's color group, and any already-used `car_color_group(raw)`.
- **Qualifying seed reuse and 1-in-500 zero-interval hazard (`generate_qualifying_times()`):** `pack_opponent_entries()` stores the **initial** `seed` (before opponent picking) into `g_gtmain_race_rng_seed`. After a championship qualifying lap, `generate_qualifying_times(base_time)` reseeds a local LCG from that saved `g_gtmain_race_rng_seed` and computes:

```c
interval = (unsigned int)lcg_next(state) % 500;
for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
    car = (CarSlot *)g_gtmain_car_slots + i;
    if (!(car->flags & 1)) {
        car->finish_time = base_time + (unsigned int)lcg_next(state) % interval;
        if (!(count++ & 1)) {
            base_time += interval;
            interval = (unsigned int)lcg_next(state) % 1000 + 250;
        }
    }
}
```

Subsequent pairs add `+ 250` so `interval` stays in `[250, 1249]` ms, but the very first `interval` lacks a `+ 1` or `+ 250` floor. Because `gcd(17, 500) = 1`, `17 * (s + 1) ≡ 0 (mod 500)` holds for every initial seed congruent to `499 (mod 500)` — for example, `seed = 0x01F3` (`499`) yields `lcg_next(&seed) = 8,500` (`0x00002134`) and `8500 % 500 == 0`. Across Japan's 16-bit hardware counter (`[0, 65535]`), exactly 131 timer residues (`499, 999, 1499, ..., 65499`) drive `interval = 0`, causing the first AI slot's `% interval` to hit MIPS `break 7` (divide-by-zero trap).

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/ai/opponent_qualify.c`, `CarPickupRandom`, `pick_opponent_cars()`, `pick_opponent_car_colors()`, `pack_opponent_entries()`, `generate_opponent_lineup()`, `generate_qualifying_times()`, `src/GTMAIN/ai/arcade_opponents.c`, `setup_arcade_opponents()`.

### The used-car lot rotates deterministically on a 600-day cycle and `GTMENU` copies 108 bytes into 96-byte garage slots

Dealership used-car inventories involve zero randomness (`src/GTMENU/widgets/item_list.c`, `src/GTMENU/cars/used_car_lot.h`):

- **60-cycle rotation (`used_car_cycle_index()`):** Computes `(game_day_get() % 600) / 10` (`day % 0x258 / 0xa`), indexing 60 ten-day snapshots stored inside `MENU_RAW.ARC` entry 4 (`used_car_table_bind()`, `used_car_get_cycle()`, `used_car_find_maker()`). Each snapshot covers the six Japanese manufacturers (`'t'`, `'n'`, `'m'`, `'h'`, `'a'`, `'s'`), storing 4-byte `{ u16 price_thousands, u16 (color << 9) | car_db_idx }` entries. `save_state_reset()` starts every new game at `10,000` stored credits (`0x2710` = ¥1,000,000 / 10,000 Cr.) and `game_day = 1` (cycle 0).
- **12-byte template spill on dealership purchases (`garage_add_car_entry()`):** Whereas `GTMAIN`'s `garage_add_car()` copies exactly 96 bytes from the 108-byte `EQUIP` preset row into `GarageCar[count]`, `GTMENU`'s `garage_add_car_entry()` zeroes 96 bytes and then executes `crt_memcpy(record, templates + template_index * 108, 108)`. Because `GaragePlayerState::records` has a 96-byte stride (`char records[100][96]`), every dealership purchase overwrites the first 12 bytes of `records[index + 1]` — harmless for slots `0..98` (which are empty and later cleared on purchase), but on the 100th car (`index == 99`) those trailing 12 bytes spill directly past `garage[99]` into the start of `owned_parts[0x428]` inside `GtosSpuState` before `parts_mark_car_owned(record)` runs!

```bytefield
v1
bytes 16 endian=little title="garage_add_car_entry() 108-byte EQUIP copy overflowing 96-byte GarageCar[99]"
field name="garage[99] bytes 0..95 (valid GarageCar)" offset=0 size=8 fill=light
field name="12-byte spill -> owned_parts[0..11]" offset=8 size=4 value="+96..+107" fill=hatch
field name="owned_parts[12..0x427]" offset=12 size=4 fill=white
```

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMENU/widgets/item_list.c`, `used_car_cycle_index()`, `car_list_add_used()`, `save_state_reset()`, `garage_add_car_entry()`, `src/GTMENU/cars/used_car_lot.h`, `include/system/gtos_state.h`, `src/GTMAIN/ai/opponent_lineup.c`, `garage_add_car()`.
