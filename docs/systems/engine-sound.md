# Engine Sound Playback and Race Audio Mixing

**Question answered:** How does `GTMAIN` load `"ENGN"` sample banks into SPU RAM, crossfade engine sample bands across RPM changes without clicks, and mix per-car engine, turbo, tire-screech, and collision layers with Doppler shift and stereo pan?  
**Inputs:** `SOUND.DAT` `"ENGN"` banks, per-car runtime specs (`g_gtmain_car_specs`), camera distance/velocity, and live per-tick car RPM/spool/slip state.  
**Observable result:** Continuous sample-playback pitch and stereo volume updates on allocated SPU voices (this is dynamic pitch/gain sample playback on hardware SPU voices, not oscillator synthesis).

## Worked Trace: Bank → RAM → SPU → Surviving SPU Voice

1. **Bank ID lookup & full-set reload (`load_car_banks`, `src/GTMAIN/car_banks.c`):** Inside each `386`-byte *runtime* car spec in `g_gtmain_car_specs` (distinct from the on-disc `CARINF.DAT` `SPEC` stride), `CarBankIds` reads two halfword bank IDs at **`+0x176` (`bank0`)** and **`+0x180` (`bank1`)** (`10` bytes apart, with `8` intervening bytes). In 1P modes, `load_car_banks` selects `3` banks (Player 1 `bank0`, Player 1 `bank1`, plus shared rival bank `id = 54`); in 2P Battle (`GAME_MODE_2P_BATTLE`), it selects `4` banks (Player 1 and Player 2 pairs). If **any** required ID differs from `g_gtmain_car_engine_loaded_ids[i]`, `load_car_banks` reloads the **entire selected set** sequentially from `SOUND.DAT` at archive index `id + 3`.
2. **Staging, relocation, and alignment (`load_engine_audio_bank`, `src/GTMAIN/eng_bank_load.c:26-32`; `engine_bank_relocate`, `src/GTMAIN/engine_sound.c`):** Each bank is staged in the race primitive pool, its header is copied into `g_gtmain_car_engine_inst_buf` on a **4-byte-aligned** main-RAM offset, `engine_bank_relocate` verifies magic `0x4E474E45` (`"ENGN"`) and relocates live pointers in both the staged and copied views, and sample data is DMA-uploaded to SPU RAM starting at **`0x2C800`** on **16-byte SPU byte boundaries** (`spu_addr` is later converted to **8-byte SPU voice units** via `spu_addr >> 3`).
3. **RPM band transition → surviving SPU voice (`engine_sound_update`, `src/GTMAIN/engine_sound.c`):** Suppose a single car's first engine layer currently plays band `1` on `ch[0]` (`cur_idx = 1`) and nothing on `ch[1]` (`cur_idx = -1`), and rising RPM enters the gap between band `1` and band `2`. Band selection assigns `ch[0].idx = 1, ch[1].idx = 2`. Next tick, RPM crosses into band `2` alone (`ch[0].idx = 2, ch[1].idx = -1`): because band `2` is already live on `ch[1]` (`ch[0].idx == ch[1].cur_idx`), the swap loop exchanges `ch[0].idx` and `ch[1].idx` (`ch[0].idx = -1, ch[1].idx = 2`). Band `1` on `ch[0]` keys off and detaches, while band `2` **survives uninterrupted on `ch[1]`**, receiving in-place `voice_set_pitch` / `voice_set_volume` updates (with `limit = 1` on NTSC live voices vs `limit = 0` when starting a new voice at `engine_sound.c:227-228`).

## Two-Voice Crossfader (`src/GTMAIN/engine_sound.c`)

Each car carries two engine-layer state blocks (`eng1` at `car + 0x848` and `eng2` at `car + 0x870` — first and second engine layers; attributing them to intake vs exhaust is an acoustic interpretation, not a string stored in `"ENGN"` headers). In `engine_sound_update`, each layer is viewed as **`struct EngineUpdateState`** pointing to **`struct EngineUpdateEntry`** sample bands (`div`, `min`, `max`, `vol`, `mul`, `spu_addr`), while the pitch and volume helpers use matching local views (`struct EnginePitchState`, `struct EngineVolumeState`). Each group drives **up to two SPU voices** (`ch[0]` and `ch[1]`) across an RPM gap:

1. **RPM clamping & band selection (`engine_sound_update`):**
   - Japan and North America clamp `rpm` to at least `200`; Europe omits the floor.
   - Walks `s->eng[0..s->count-1]`:
     - **Inside a band (`rpm >= cur->min && rpm <= cur->max`):** Selects one sample on `ch[0]` (`ch[0].idx = i`, `ch[1].idx = -1`).
     - **In the gap between bands (`rpm > prev->max && rpm < cur->min`):** Assigns the lower band (`i - 1`) to `ch[0]` and upper band (`i`) to `ch[1]` so both sound across the overlap.
2. **Continuity swap:** If either newly chosen band already matches the *other* slot's `cur_idx`, swaps `ch[0].idx` and `ch[1].idx` so the live SPU voice keeps playing without a redundant key-off/key-on.
3. **Pitch & quantized sine crossfade (`engine_sound_set_pitch`, `engine_sound_set_volume`):**
   - Pitch: `x = (((e->mul * rpm) / e->div) * s->gain) >> 12` (clamped `>= 1`).
   - Volume: Inside a band gap, computes linear Q14 blend position `ratio` between `other->max` and `e->min` (or `other->min` and `e->max`), then shapes it through the quantized sine table **`(gt_sin_tbl[((ratio << 10) >> 14) & 0xFFF] * 0x3FFF) >> 12`** — approximating constant power **before** scaling by per-sample `e->vol` and stereo `(s->vol_l, s->vol_r)`.
4. **SPU dispatch:** Surviving voices update in place (`voice_set_pitch`, `voice_set_volume`); switched slots call `voice_key_off` + `voice_release`, compute `ssa = spu_addr >> 3`, set `rev = 1`, `length = 0`, and launch via `voice_play` with ADSR **`0x0003000F`** (Japan/USA) or **`0x0007000F`** (Europe). In 1P modes, `init_car_engines` (`src/GTMAIN/car_engines.c`) stops `eng0` on AI cars and runs only `eng1` on shared bank `2` (`id = 54`) to conserve voices; 2P Battle enables reverb on both players' pairs (`init_car_engine` in `src/GTMAIN/engine_reverb.c`).

### Regional Crossfader Differences (`VERSION_EU` vs Japan/USA)

| Behaviour | Japan & North America | Europe (`VERSION_EU`) |
| --- | --- | --- |
| Minimum RPM clamp | `if (rpm < 200) rpm = 200` | None |
| Pitch helper & live slew clamp | `engine_sound_set_pitch(s, i, rpm, limit)` — clamps live (`limit = 1`) pitch to `[cur / 2, cur * 2]` per tick; `limit = 0` for new voices | 3 arguments `(s, i, rpm)` — slew clamp removed |
| Volume helper & live slew clamp | `engine_sound_set_volume(s, i, rpm, limit)` — clamps live (`limit = 1`) stereo delta to `±4096` per tick; `limit = 0` for new voices | 3 arguments `(s, i, rpm)` — slew clamp removed |
| Fixed voice ADSR word | `0x0003000F` | `0x0007000F` |

## Five-Layer Per-Car Race Audio Mixer (`src/GTMAIN/car_audio_update.c`)

Every race tick, `update_all_car_audio` (`src/GTMAIN/all_car_audio_update.c`) walks the camera-distance-sorted car list `g_gtmain_car_render_sort_head` (built during `draw_race_cars` via `sort_car_by_camera_distance`, `src/GTMAIN/car_camera_sort.c`) and calls `update_car_audio(0x1F800000, car, idx, prio)` with **`prio` starting at `8` and incrementing by `+5` per car** (`8, 13, 18, 23, ...`), so closer cars outrank distant cars in the 24-voice SPU pool:

### Distance Attenuation, Doppler Scaling, and Stereo Panning

- **Inverse-distance volume (`sort_car_by_camera_distance`, `src/GTMAIN/car_camera_sort.c`):** Computes `scale = num / ((dist >> 16) + 1)` clamped to `0x4000`, using `num = 0x80000` for player cars and all cars during replays, vs `num = 0x18000` (silenced to `0` below `0x400`) for AI cars during live racing.
- **Doppler equation (`update_car_audio`, `src/GTMAIN/car_audio_update.c:102-145`):** For AI cars and replay cameras (`!is_player || replay == 1`), projects car velocity `v_car` and camera velocity `v_cam` onto the normalized camera-to-car vector and computes:
  ```c
  pitch = ((c_sound + v_cam) << 12) / (c_sound + v_car);
  ```
  The constant `c_sound` branches strictly on `frame_rate_mode == 2`:
  - **Japan / North America (NTSC):** **`0xB554`** (`46,420`) when `frame_rate_mode == 2`; **`0x5AAA`** (`23,210`) otherwise (`frame_rate_mode == 0` or `1`).
  - **Europe (PAL, `VERSION_EU`):** **`0xD998`** (`55,704`, exact `6/5` ratio) when `frame_rate_mode == 2`; **`0x6CCC`** (`27,852`) otherwise (`frame_rate_mode == 0` or `1`).
  - **Mode attribution note:** Hi-Fi mode (`GAME_MODE_HIFI`, case `6` in `src/GTMAIN/arcade_session.c:205-208`) selects **`frame_rate_mode = 1`** (60/50 Hz physics in `race_state_init.c`), so Hi-Fi takes the *smaller* constant (`0x5AAA` / `0x6CCC`). Modes `0` and `2` share the 30/25 Hz physics rate yet branch differently here, reflecting the scaling of `v_car`/`v_cam` deltas rather than a one-to-one Hz legend.
- **Near-field stereo pan softening (`update_car_audio`, lines `147-162`):** Rotates the camera-to-car vector into camera space, normalizes its horizontal `(x, z)` projection, scales `dx` linearly by `(dist >> 3) / 4096` whenever `dist <= 0x7FFF`, and maps `(dx >> 5) + 64` to `[0, 127]`.

### Camera-Mode Mix Matrix and Auxiliary Vehicle Sounds

`car->view_mode` rebalances the three primary mix buses (`vol1` = first engine layer `eng1`, `vol2` = second engine layer `eng2`, `vol3` = turbo whine):

| `view_mode` | Perspective | `eng1` (layer 1) | `eng2` (layer 2) | `vol3` (turbo) |
| --- | --- | ---: | ---: | ---: |
| `0` | External / replay / rival | `1228 / 4096` (~30%) | `2457 / 4096` (~60%) | `737 / 4096` (~18%) |
| `1` | Chase camera | `1720 / 4096` (~42%) | `2211 / 4096` (~54%) | `1720 / 4096` (~42%) |
| `2` | Bumper / hood camera | `2457 / 4096` (~60%) | `1228 / 4096` (~30%) | `2457 / 4096` (~60%) |

From these buses, `update_car_audio` drives up to five sound layers per car (`g_gtmain_sfx_entry_table` holds the 20-byte `SoundEntry` SFX table):
1. **First engine layer (`eng1`, `prio + 1`, player cars only):** Driven by `car->f4e` (`CarPhys.rpm`) and `vol1`.
2. **Second engine layer (`eng2`, `prio`, all cars):** Driven by `car->f4e` RPM and `vol2`.
3. **Twin-turbo spool whine (`car_voice_update`, `src/GTMAIN/car_voice_update.c`, SFX ID `24`, `prio + 2`, player cars only):** Driven by `car->f58` (`spool_peak = max(spool[0], spool[1])` from `car_engine_torque`, `src/GTMAIN/car_engine_torque.c`). Pitch scales as `((spool << 12) / 6144) * doppler >> 12`, and volume ramps linearly with `t_pitch` below unity (`0x1000`).
4. **Surface-aware tire screech (`car_voice_update`, SFX ID `21`, `prio + 4`, players and replays):** Driven by `car->f8ae = (sum of wheel[0..3].skid_volume) * 32` (`update_car_render_pose`, `src/GTMAIN/car_render_pose.c`), where `WheelPhys.skid_volume` (`src/GTMAIN/car_update_telemetry.c`) thresholds paved-surface lateral/longitudinal slip at `>= 96` and zeroes screech on surfaces `2..5`. Scaled by `(car->f8ae * ((vol * 3072) >> 12)) / 0x4000`.
5. **Collision impact (`play_sfx_pan` / `play_sfx_pan_west`, SFX ID `13`, `prio + 3`, live racing only):** Fires on the tick a car-to-car or wall impact sets `phys.timer_22 == frame_rate` (`src/GTMAIN/car_collisions.c`), with volume scaled by `min(phys.impact << 3, 0x1000)`.

### Regional Master Volume Change

In Japan, `g_gtmain_sfx_volume_setting` acts as a boolean SFX mute flag (`0` = enabled, nonzero = muted) in `car_voice_update` and `play_sfx_pan`. In North America and Europe, `g_gtmain_sfx_volume_setting` becomes an 8-bit volume level (`0` = muted, `1..255` scaled by `(g_gtmain_sfx_volume_setting + 1) / 256` in `car_voice_update`), paired with master car/SFX gain `g_sfx_master_volume` in `update_car_audio` and `sfx_play_entry` (`src/GTMAIN/sfx_play_entry.c`).
