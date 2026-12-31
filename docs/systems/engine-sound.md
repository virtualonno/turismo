# Engine sound playback and race audio mixing

`GTMAIN` plays engine audio by dynamically pitching and crossfading ADPCM sample bands loaded from `SOUND.DAT` `"ENGN"` banks onto PlayStation SPU voices, rather than synthesizing oscillators. Every race tick, it sorts active cars by camera distance and mixes up to five audio layers per car (two engine layers, twin-turbo whine, tire screech, and collision impacts) with inverse-distance attenuation, Doppler pitch shift, and stereo panning.

## From `SOUND.DAT` bank to a surviving SPU voice

Inside each 386-byte runtime car spec in `g_gtmain_car_specs` (distinct from on-disc `CARINF.DAT` `SPEC` stride), `CarBankIds` reads two halfword bank IDs at `+0x176` (`engine`, corresponding to `CarSpec::engine_bank_id`) and `+0x180` (`exhaust`, corresponding to `CarSpec::exhaust_bank_id`, 10 bytes apart). In 1P modes, `load_car_banks()` (`src/GTMAIN/audio/race_audio_banks.c`) selects 3 banks (Player 1 `engine`, Player 1 `exhaust`, and shared rival bank 54); in 2P Battle (`GAME_MODE_2P_BATTLE`), it selects 4 banks (both players' pairs). If any required ID differs from `g_gtmain_car_engine_loaded_ids[i]`, `load_car_banks()` reloads the full selected set sequentially from `SOUND.DAT` at archive index `id + 3`.

`load_engine_audio_bank` stages each bank in the race primitive pool and copies its header into `g_gtmain_car_engine_inst_buf` on a 4-byte-aligned main-RAM offset. `engine_bank_relocate` (`src/sound/engine_sound.c`) checks magic `0x4E474E45` (`"ENGN"`) and relocates pointers in both the staged and copied views; sample data DMAs to SPU RAM starting at `0x2C800` on 16-byte boundaries (`spu_addr` is later shifted by `>> 3` into 8-byte SPU address units).

To avoid clicks across RPM transitions, `engine_sound_update` (`src/sound/engine_sound.c`) swaps slots before keying voices on or off. Suppose a car's first engine layer currently plays band 1 on `ch[0]` (`cur_idx = 1`) and nothing on `ch[1]` (`cur_idx = -1`). As rising RPM enters the gap between bands 1 and 2, band selection assigns `ch[0].idx = 1` and `ch[1].idx = 2`. On the tick RPM crosses into band 2 alone (`ch[0].idx = 2, ch[1].idx = -1`), band 2 is already sounding on `ch[1]` (`ch[0].idx == ch[1].cur_idx`), so the continuity swap exchanges the two slots (`ch[0].idx = -1, ch[1].idx = 2`). Band 1 on `ch[0]` keys off and detaches, while band 2 stays live on `ch[1]` and takes in-place `voice_set_pitch` and `voice_set_volume` updates (passing `limit = 1` on NTSC live voices vs `limit = 0` when starting a new voice).

## Two-voice crossfader

```mermaid
flowchart LR
    SCAN["engine_sound_update(EngineSoundState): RPM floor (≥ 200 JP/US), scan EngineSampleEntry bands [min..max] vs inter-band gaps"]
    SWAP["Continuity swap: if ch[0].idx == ch[1].cur_idx or ch[1].idx == ch[0].cur_idx, swap ch[0].idx and ch[1].idx so active SPU voice stays live"]
    LIVE{"Slot idx == cur_idx and handle ≥ 0?"}
    UPD["Surviving voice: engine_sound_set_pitch & gt_sin_tbl equal-power engine_sound_set_volume (JP/US slew clamps) → voice_set_pitch / voice_set_volume"]
    REP["Changed slot: voice_key_off + voice_release → ssa = spu_addr / 8, ADSR 0x0003000F (JP/US) / 0x0007000F (EU) → voice_play"]

    SCAN --> SWAP --> LIVE
    LIVE -->|"Yes"| UPD
    LIVE -->|"No"| REP
```

Each car holds two engine-layer state blocks (`eng1` at `car + 0x848` and `eng2` at `car + 0x870`; `"ENGN"` headers carry no text labels identifying them as intake vs exhaust). `engine_sound_update`, `engine_sound_set_pitch`, and `engine_sound_set_volume` read each block as `struct EngineSoundState` (`include/audio/gt_sound.h`) pointing to `struct EngineSampleEntry` bands (`div`, `min`, `max`, `vol`, `mul`, `spu_addr`). Each layer drives up to two SPU voices (`ch[0]`, `ch[1]`):

1. RPM floor and band scan: Japan and North America clamp `rpm` to at least 200; Europe omits the floor. Walking `s->eng[0..s->count-1]`, an RPM inside a band (`rpm >= cur->min && rpm <= cur->max`) assigns that single band to `ch[0]` (`ch[1].idx = -1`), while an RPM inside a gap (`rpm > prev->max && rpm < cur->min`) assigns the lower band (`i - 1`) to `ch[0]` and the upper band (`i`) to `ch[1]`.
2. Continuity swap: if either newly chosen band matches the opposite slot's `cur_idx`, the routine swaps `ch[0].idx` and `ch[1].idx` so the live SPU voice keeps playing uninterrupted.
3. Pitch and quantized sine crossfade (`engine_sound_set_pitch`, `engine_sound_set_volume`): pitch computes `x = (((e->mul * rpm) / e->div) * s->gain) >> 12` (clamped `>= 1`). Inside a band gap, volume computes linear `Q14` blend position `ratio` between the adjacent band bounds and shapes it through `(gt_sin_tbl[((ratio << 10) >> 14) & 0xFFF] * 0x3FFF) >> 12` (an equal-power sine curve) before scaling by `e->vol` and stereo `(s->vol_l, s->vol_r)`.
4. SPU dispatch: surviving voices update in place (`voice_set_pitch`, `voice_set_volume`); replaced slots call `voice_key_off` and `voice_release`, compute `ssa = spu_addr >> 3`, set `rev = 1` and `length = 0`, and launch via `voice_play` with ADSR `0x0003000F` (Japan and North America) or `0x0007000F` (Europe). In 1P modes, `init_car_engines` (`src/GTMAIN/physics/car_engines.c`) stops `eng0` on AI cars and runs only `eng1` on shared bank 2 (ID 54) to save SPU voices; 2P Battle enables reverb on both players' pairs (`init_car_engine`).

### Regional crossfader differences (`GT_LOCALE_EU` vs Japan and North America)

| Behaviour | Japan and North America | Europe (`GT_LOCALE_EU`) |
| --- | --- | --- |
| Minimum RPM clamp | `if (rpm < 200) rpm = 200` | None |
| Pitch helper and live slew clamp | `engine_sound_set_pitch(s, i, rpm, limit)`: clamps live (`limit = 1`) pitch to `[cur / 2, cur * 2]` per tick; `limit = 0` for new voices | 3 arguments `(s, i, rpm)`: slew clamp removed |
| Volume helper and live slew clamp | `engine_sound_set_volume(s, i, rpm, limit)`: clamps live (`limit = 1`) stereo delta to ±4096 per tick; `limit = 0` for new voices | 3 arguments `(s, i, rpm)`: slew clamp removed |
| Fixed voice ADSR word | `0x0003000F` | `0x0007000F` |

## Five-layer per-car race audio mixer

Each race tick, `update_all_car_audio` walks the camera-distance-sorted list `g_gtmain_car_render_sort_head` (populated during `draw_race_cars` by `sort_car_by_camera_distance` in `src/GTMAIN/hud/car_camera_sort.inc`) and calls `update_car_audio(0x1F800000, car, idx, prio)` with `prio` starting at 8 and increasing by 5 per car (8, 13, 18, 23, ...), so closer cars hold higher priority in the 24-voice pool.

### Distance attenuation, Doppler scaling, and stereo panning

`sort_car_by_camera_distance` computes inverse-distance gain `scale = num / ((dist >> 16) + 1)` clamped to `0x4000`, using `num = 0x80000` for player cars and all cars during replays, vs `num = 0x18000` (silenced to 0 below `0x400`) for AI cars during live racing.

For AI cars and replay cameras (`!is_player || replay == 1`), `update_car_audio` projects car velocity `v_car` and camera velocity `v_cam` onto the normalized camera-to-car vector and computes:

```c
pitch = ((c_sound + v_cam) << 12) / (c_sound + v_car);
```

The constant `c_sound` branches strictly on `frame_rate_mode == 2`: in NTSC (Japan and North America), `0xB554` (46,420) for mode 2 and `0x5AAA` (23,210) for modes 0 and 1; in PAL (Europe), `0xD998` (55,704, exact 6/5 scaling) for mode 2 and `0x6CCC` (27,852) for modes 0 and 1. Because Hi-Fi mode (`GAME_MODE_HIFI`, case 6 in `src/GTMAIN/race/arcade_session.c`) selects `frame_rate_mode = 1` (60/50 Hz physics in `src/GTMAIN/race/race_grid_init.c`), Hi-Fi takes the smaller constant (`0x5AAA` / `0x6CCC`), while modes 0 and 2 share 30/25 Hz physics yet branch differently because of the scaling of `v_car` and `v_cam` deltas. For stereo panning, `update_car_audio` rotates the camera-to-car vector into camera space, normalizes its horizontal `(x, z)` projection, softens `dx` linearly by `(dist >> 3) / 4096` whenever `dist <= 0x7FFF`, and maps `(dx >> 5) + 64` into `[0, 127]`.

### Camera-mode mix matrix and auxiliary vehicle sounds

`car->camera_visibility` (`AUDIO_VIEW_EXTERNAL = 0`, `AUDIO_VIEW_CHASE = 1`, `AUDIO_VIEW_COCKPIT = 2`) rebalances the three primary mix buses (`player_eng_vol` for `eng1`, `main_eng_vol` for `eng2`, and `whine_vol` for turbo whine):

| `camera_visibility` | Perspective | `eng1` (layer 1) | `eng2` (layer 2) | `whine_vol` (turbo) |
| --- | --- | ---: | ---: | ---: |
| 0 (`AUDIO_VIEW_EXTERNAL`) | External / replay / rival | 1,228 / 4,096 (~30%) | 2,457 / 4,096 (~60%) | 737 / 4,096 (~18%) |
| 1 (`AUDIO_VIEW_CHASE`) | Chase camera | 1,720 / 4,096 (~42%) | 2,211 / 4,096 (~54%) | 1,720 / 4,096 (~42%) |
| 2 (`AUDIO_VIEW_COCKPIT`) | Bumper / hood camera | 2,457 / 4,096 (~60%) | 1,228 / 4,096 (~30%) | 2,457 / 4,096 (~60%) |

From these buses and the 20-byte `SoundEntry` table (`g_gtmain_sfx_entry_table`), `update_car_audio()` drives up to five sound layers per car:

1. First engine layer (`eng1`, `prio + 1`, player cars only): driven by `car->phys.rpm` and `player_eng_vol`.
2. Second engine layer (`eng2`, `prio`, all cars): driven by `car->phys.rpm` and `main_eng_vol`.
3. Twin-turbo spool whine (`car_voice_update()` in `src/GTMAIN/physics/car_engines.c`, SFX ID 24, `prio + 2`, player cars only): driven by `car->phys.spool_peak` (`max(spool[0], spool[1])` from `car_engine_torque()`). Pitch scales as `((car->phys.spool_peak << 12) / 6144) * doppler >> 12`, and volume ramps linearly with `t_pitch` below unity (`0x1000`).
4. Surface-aware tire screech (`car_voice_update()`, SFX ID 21, `prio + 4`, players and replays): driven by `car->skid_volume_sum = (sum of wheel[0..3].skid_volume) * 32` (`update_car_render_pose()` in `src/GTMAIN/race/race_cars_step.c`), where `WheelPhys.skid_volume` (`src/GTMAIN/physics/car_collision.c`) thresholds paved-surface slip at `>= 96` and zeroes screech on surfaces 2–5. Scaled by `(car->skid_volume_sum * ((vol * 3072) >> 12)) / 0x4000`.
5. Collision impact (`play_sfx_pan()`, SFX ID 13, `prio + 3`, live racing only): fires on the tick an impact sets `car->phys.impact_timer == frame_rate` (`src/GTMAIN/physics/car_collision.c`), with volume `min(car->phys.impact << 3, 0x1000)`.

### Regional master volume change

In Japan, `g_gtmain_sfx_volume_setting` acts as a boolean mute flag (0 = enabled, nonzero = muted) in `car_voice_update()` and `play_sfx_pan()`. In North America and Europe, it becomes an 8-bit level (0 = muted, 1–255 scaled by `(g_gtmain_sfx_volume_setting + 1) / 256` in `car_voice_update()`), paired with master gain `g_sfx_master_volume` in `update_car_audio()` and `sfx_play_entry()` (`src/GTMAIN/audio/sfx_play_entry.c`).

Proof: `src/sound/engine_sound.c`, `include/audio/gt_sound.h`, `src/GTMAIN/audio/race_audio_banks.c`, `src/GTMAIN/audio/sfx_play_entry.c`, `src/GTMAIN/physics/car_engines.c`, `src/GTMAIN/race/race_cars_step.c`, `src/GTMAIN/physics/car_collision.c`, `src/GTMAIN/hud/car_camera_sort.inc`.
