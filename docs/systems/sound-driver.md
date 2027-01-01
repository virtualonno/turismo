# Sound driver

Gran Turismo does not use Sony's `LIBSND` voice or sequence manager for runtime audio. Instead, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND` link an in-house 24-voice PlayStation SPU driver (`src/sound/`) reconstructed with SGI IDO C 7.1 (`-non_shared -G 0 -O2 -mips1 -EL`) alongside 8 hand-written CPU-side MIPS assembly voice routines. Only `BOOT` omits this driver, using `LIBSPU` solely to transfer `GtosSpuState` to SPU RAM before `Exec`.

## 24-voice allocator and priority-8 stealing walkthrough (`voice_alloc`)

`voice_alloc(unsigned char prio)` (`src/sound/voice_alloc.s`; 348 bytes in JP `GTEND` and `GTMAIN`) runs a two-pass round-robin scan over `g_sound_voice_state.voices[24]` starting at `(last_voice + 1) % 24`. Pass 1 probes all 24 slots for `lock == 0 && active == 0`, writes `lock = 1`, re-checks `active == 0` (catching a VSync expiry race), records `v->prio = prio`, updates `last_voice`, and returns the claimed slot index.

If all 24 slots are busy, Pass 2 scans for stealable slots (`lock == 0`, `active == 1` — skipping `active == 2` reserved slots — and `v->prio >= req_prio`, where lower numeric `prio` means higher priority), immediately claiming any slot whose `active` dropped to `0` mid-scan. Between `.Lsteal_cmp` and `.Lsteal_replace` (identical across all 12 audio-enabled executables), the allocator compares `cand.prio != best_prio`, `cand.keyon_or_trig < best`, and `cand.age > best_age`, yet **all three conditional branches jump to `.Lsteal_replace` and the final fallthrough executes `nop` directly into `.Lsteal_replace`** instead of branching to `.Lsteal_unlock`:

- **Concrete priority-8 trace:** Suppose a caller requests priority `8` (`$a0 = 8`) when all 24 voices are active, and Pass 2 encounters unlocked active voices with priorities **`4`, `12`, and `10`** in scan order:
  1. Voice with priority `4`: `sltu $at, $t2, $a0` (`4 < 8`) succeeds -> branches to `.Lsteal_unlock` (protected higher-priority voice is skipped).
  2. Voice with priority `12`: `12 >= 8`, `$t6 == 0` -> `.Lsteal_best` records slot `12` as the initial candidate (`$t9 = 12`).
  3. Voice with priority `10`: `10 >= 8`, enters `.Lsteal_cmp` -> `bne $t2, $t9, .Lsteal_replace` (`10 != 12`) branches straight to `.Lsteal_replace` (and even if priorities had tied with worse keyon/age, falling through the `nop` still hits `.Lsteal_replace`), unlocking slot `12` (`sb $0, 4($t6)`) and overwriting the candidate with slot `10`.
- **Result:** Priority protection (`v->prio >= req_prio`) still holds, but among stealable voices `voice_alloc` always steals the **last** eligible slot in round-robin traversal order (`10`) rather than the lowest-priority (`12`) or oldest voice. On committing the steal (`.Lcommit_steal`), it writes `-1` back through the victim's non-null `handle`, zeroes `v->handle`, sets `lock = 1` and `stop = 1`, updates `last_voice`, and returns the slot (or `-1` if no voice had `prio >= req_prio`).

## Hardware interface, voice pool, and ISR/main-loop locking

```mermaid
flowchart TD
    subgraph IDOC["SGI IDO C 7.1 Shared Modules (src/sound/*.c: 20 code units + 3 .rdata tables)"]
        direction LR
        INST["INST banks & SFX: inst_bank_relocate, spu_dma_upload, voice_play, voice_note_to_pitch, voice_pan_volume"]
        SEQG["SEQG 16-track sequencer (GTOS/GTMENU/GTMAIN): seq_update -> seq_step_tracks -> seq_note_on (25 GtosSeqSlot)"]
        ENGN["ENGN RPM band crossfader (GTMAIN): engine_sound_update (EngineSoundState ch[0..1], continuity slot swap, engine_sound_set_pitch & gt_sin_tbl equal-power engine_sound_set_volume)"]
    end

    subgraph ASM["8 Hand-Written CPU-Side MIPS Assembly Voice Units (src/sound/voice_*.s)"]
        direction LR
        ALLOC["voice_alloc.s (two-pass round-robin + .Lsteal_cmp/.Lsteal_replace) & voice_start.s"]
        SETTERS["Owner-checked setters: voice_set_pitch.s, voice_set_volume.s, voice_key_off.s, voice_release.s, voice_set_priority.s, voice_set_reverb.s"]
    end

    POOL["g_sound_voice_state.voices[24] (24 x 40 B struct Voice): lock-free ISR protocol (lock=0 free, lock=1 handle check, lock=2 write in progress)"]
    VSYNC["VSync ISR: sound_update -> sound_flush_voices (skip lock==2, expire envx==0 or elapsed > timer, build 24-bit koff / dirty / kon / rev masks)"]
    HW["PS1 SPU MMIO (0x1F801C00) & Reverb Regs (0x1F801DC0): ordered koff -> dirty pitch/vol/ADSR/SSA -> kon -> eon flush"]
    RAM[("512 KiB SPU RAM (0x00000 - 0x7FFFF): INST 0x01010..0x2C7FF, ENGN 0x2C800..reverb, hardware reverb work area")]

    INST --> ASM
    SEQG --> ASM
    ENGN -->|"surviving voice in-place update or key_off/release + voice_play"| ASM
    ALLOC -->|"lock = 1 / 2"| POOL
    SETTERS -->|"lock = 1 -> verify handle -> lock = 2"| POOL
    POOL --> VSYNC --> HW
    RAM -.->|"ADPCM sample DMA & playback"| HW
```

The driver writes PlayStation SPU hardware registers directly at `0x1F801C00` (`src/sound/sound_init.c`, `src/sound/sound_update.c`). `sound_init()` calls `SpuInit`, sets master stereo volume (`mvol_l`/`mvol_r`) to `0x3FFF`, selects DMA transfer mode (`spu_set_transfer_mode(0)`), zeroes the 24-voice pool, seeds `last_voice = 23` so the first round-robin allocation checks voice `0`, and initializes the tick rate to 60 Hz (`scale = (rate << 8) / 60`).

Each of the 24 voice slots is a 40-byte `struct Voice` / `struct SpuVoice` (`include/audio/spu_voice.h`) holding `active`, `playing`, `keyon`, `prio`, `lock`, a `dirty` bitmask (bit 0 = pitch, bit 1 = stereo volume, bit 2 = `adsr1`/`adsr2`/`ssa`), `trig` (pending key-on), `stop` (pending key-off), stereo volumes (`vol_l`, `vol_r`), hardware `pitch`, sample start address `ssa`, `adsr1`/`adsr2`, caller back-pointer `signed char *handle`, `age`, `timer`, `elapsed`, and reverb enable `rev`.

Main-loop mutations coordinate with the VSync interrupt handler through the per-slot `lock` byte without `EnterCriticalSection`:

- `lock == 0`: unlocked.
- `lock == 1`: allocator and ownership guard set by `voice_alloc` and the assembly voice setters (`voice_set_pitch.s`, `voice_key_off.s`, `voice_release.s`, `voice_set_volume.s`, `voice_set_reverb.s`, `voice_set_priority.s`) while verifying `v->handle == caller_handle` so a stolen or expired slot cannot be modified through a stale handle.
- `lock == 2`: set by the main-loop mutator (`voice_start` and the setters) to instruct VSync `sound_update()` to skip that slot while multi-field updates are in flight so the ISR never flushes half-written parameters.

## Per-VBlank batched SPU flush

Installed on the VSync callback chain, `sound_update()` (`src/sound/sound_update.c`) batches all 24 voices into ordered register writes:

1. Envelope and duration expiry: for each voice with `lock != 2`, if `playing != 0 && trig == 0`, reads `spu->v[i].envx`. If `envx == 0` or `elapsed > timer`, marks the voice stopped and writes `*v->handle = -1` (when `active == 1`).
2. 24-bit mask accumulation: builds `koff_mask` (`stop != 0`, or active `keyon` retriggered by `trig != 0`), `dirty_mask` (`dirty != 0`), and `kon_mask` (`trig != 0`), incrementing `age` and advancing `elapsed += spu->v[i].pitch` on timed voices (`timer != 0`).
3. Hardware flush: writes `koff_lo`/`koff_hi` if `koff_mask != 0`; walks set bits of `dirty_mask` to flush `pitch` (`d & 1`), `vol_l`/`vol_r` masked with `0x7FFF` (`d & 2`), and `adsr1`/`adsr2`/`ssa` (`d & 4`); writes `kon_lo`/`kon_hi` if `kon_mask != 0`; and when reverb-dirty is set, rebuilds the 24-bit reverb mask from `v->rev` and writes `eon_lo`/`eon_hi`.

`spu_set_reverb_mode()` (`src/sound/spu_reverb_mode.c`, `include/audio/spu_reverb.h`) mutes `rvol_l`/`rvol_r`, clears bit 7 of SPU control (`0x1F801DAA`), loads the preset base address (`k_*_spu_reverb_base_addr[m]`), copies all 32 reverb registers (`dAPF1..vRIN`) to `0x1F801DC0`, re-enables reverb writes, and returns the reserved SPU RAM size `(0x10000 - base) << 3`. Modes 7 (Echo) and 8 (Delay) recompute tap offsets dynamically from variadic `delay` (and `feedback` for mode 7) arguments.

## Instrument bank relocation (`"INST"`) and pitch/pan math

`InstBank` (`include/audio/inst_bank.h`, `src/sound/inst_bank_relocate.c`, magic `0x54534E49` `"INST"`) holds 20-byte `Sample` descriptors (`spu_off = spu_addr >> 3`, `vol`, `base_note`, `adsr1`, `prio`, `pan`, `rev`, `[min_note, max_note]` keysplit, asymmetric `bend_down`/`bend_up`, `adsr2_and_len`) and multi-layer `Prog` tables. `inst_bank_relocate(b, spu_addr)` patches main-RAM pointers by `delta = (u32)b - b->base` and shifts each sample's `spu_off` by `(spu_addr - b->spu_base) >> 3`. `spu_dma_upload()` (`src/sound/spu_dma_upload.c`) and `gtend_load_inst_bank()` (`src/GTEND/audio/inst_bank_load.c`) read the entry from `SOUND.DAT`, copy header and tables into permanent RAM, relocate both copies, and DMA `spu_data_size` bytes to `bank->spu_base` via `SpuWrite` and `SpuIsTransferCompleted(1)`.

Notes carry 8 fractional bits per semitone (3,072 = 1 octave). `voice_note_to_pitch()` (`src/sound/voice_note_to_pitch.c`) folds `note - base` into `[0, 3071]` tracking `oct`, looks up the 384-entry table `voice_pitch_table[diff >> 3]` (32 steps/semitone), and shifts by `oct`. `voice_pan_volume()` (`src/sound/voice_pan_volume.c`) computes stereo gain from a 128-entry pan curve (`L = tbl[127 - pan] * vol >> 14`, `R = tbl[pan] * vol >> 14`).

## Custom 16-track `"SEQG"` sequencer (`GTOS`, `GTMENU`, `GTMAIN`)

Menu and dealership background music (separate from CD-XA race tracks, and omitted from `GTEND`) runs on the custom `"SEQG"` sequencer (`include/audio/sequence_bank.h`, `include/audio/sequencer.h`, `src/sound/seq_update.c`, `src/sound/seq_play.c`). `SeqBank` (magic `0x47514553` `"SEQG"`) holds `SeqHdr` entries with `vol`, `tempo`, and 16 track pointers relocated by `seq_bank_relocate()` (`src/sound/seq_bank_relocate.c`).

`seq_update()` walks a linked list of active `GtosSequence` instances, advancing each by `step = 480000000 / rate` (480 PPQN in microseconds) against `tempo`, with Bresenham linear faders (`GtosSeqFade`) per sequence and master, and 25 `struct GtosSeqSlot` software note-tracking slots (distinct from the 24 hardware SPU voices) driving note gate-off, live pitch bend `(bend * range) >> 5`, and live volume/pan updates. Track bytecode (`seq_step_tracks()`) uses 7-bit variable-length delta times (`0x80` continuation bit):

- `0x80..0xFF`: note-on (`note = cmd & 0x7F`, `vel`, variable-length `dur`), triggering all matching `[min_note, max_note]` sample layers in `Prog` (`seq_note_on()`).
- `0x40..0x7F`: 14-bit signed pitch bend (`-8192..+8191`).
- `0x20..0x3F`: compact 5-bit loop start (1–32 repeats; 4-level stack `loop_ptr[4]`/`loop_cnt[4]`).
- `0x00`: end of track; `0x01`: 8-bit loop start (255 = infinite); `0x02`: loop end; `0x03`: program change; `0x04`: curved track volume (`seq_velocity_table[*p++]`); `0x05`: track pan; `0x06`: 24-bit tempo change.

North America and Europe add `seq_set_master_volume()` (`src/sound/seq_set_master_volume.c`) and global SFX scaling `g_sfx_master_volume` in `sound_entry_play()` (`src/GTEND/audio/xa_ctrl.c`) and `sfx_play_entry()` (`src/GTMAIN/audio/sfx_play_entry.c`).

## Reference: SPU RAM map, archive composition, and linked code spans

### SPU audio RAM map across address and time (512 KiB: `0x00000`–`0x7FFFF`)

SPU RAM is time-multiplexed between program transitions and live gameplay: the handoff block at `[0x02000, 0x0D3BF]` overlaps the runtime sample region and is overwritten once audio banks load.

| Address span (inclusive) | Size | Active phase | Occupant and notes |
| --- | --- | --- | --- |
| `0x00000`–`0x0100F` | 4 KiB | Always | PlayStation SPU capture and dummy loop area (hardware/SDK reserved) |
| `0x02000`–`0x0D3BF` | `0xB3C0` B (45 KiB) | Across `Exec` handoffs only | `GtosSpuState` written before `Exec` and read at startup; overwritten by audio samples during play |
| `0x01010`–`0x2C7FF` | Dynamic | Live play | `"INST"` SFX and `"SEQG"` instrument sample banks from `SOUND.DAT` |
| `0x2C800`–reverb | Dynamic | Live race (`GTMAIN`) | `"ENGN"` per-car engine banks (3 in 1P, 4 in 2P), uploaded on 16-byte boundaries (`src/GTMAIN/audio/race_audio_banks.c`) |
| `reverb_base`–`0x7FFFF` | `(0x10000 - base) << 3` | Live play | Hardware SPU reverb work area selected by `spu_set_reverb_mode()` |

### Feature matrix and SGI IDO C 7.1 archive composition

Across the four audio-capable executables, `src/sound/` holds 23 shared C units (20 strict ANSI C89 code modules reconstructed with SGI IDO C 7.1 plus 3 lookup-table units: `voice_pitch_table.c`, `voice_pan_table.c`, and `seq_velocity_table.c`) and 8 hand-written CPU-side MIPS assembly voice-driver units (`voice_alloc.s`, `voice_start.s`, `voice_key_off.s`, `voice_release.s`, `voice_set_pitch.s`, `voice_set_priority.s`, `voice_set_reverb.s`, `voice_set_volume.s`; [../assembly.md](../assembly.md#cpu-side-mips-spu-voice-driver-units)). Patched GNU `ld` 2.9.1 links the raw ELF32 IDO 7.1 objects directly alongside the game's ECOFF objects on 4-byte boundaries (even though IDO pads each object's `.text` to 16 bytes, `GTMAIN`'s sound region begins at `8 mod 16` in Japan and North America and `12 mod 16` in Europe).

| Program | 24-voice SPU core and `"INST"` relocator | 16-track `"SEQG"` sequencer (25 software slots) | Two-layer `"ENGN"` RPM crossfader | Linked `src/sound/` units (C / `.s`) |
| --- | :---: | :---: | :---: | --- |
| `GTEND` | Yes | No | No | 12 C / 2 `.s` |
| `GTOS` | Yes | Yes | No | 22 C / 6 `.s` |
| `GTMENU` | Yes | Yes | No | 21 C (22 US/EU) / 6 `.s` |
| `GTMAIN` | Yes | Yes | Yes ([engine-sound.md](engine-sound.md)) | 20 C / 8 `.s` |

### Code spans across programs and Sony library boundaries

| Program | Japan | North America | Europe | Placement relative to Sony library |
| --- | --- | --- | --- | --- |
| `GTOS` | `0x8003ACA0`–`0x8003C8F4` | `0x8003BF7C`–`0x8003DC20` | `0x8003C144`–`0x8003DDE8` | Immediately before `LIBPAD` |
| `GTMENU` | `0x8002DCE8`–`0x8002F968` | `0x8002E7FC`–`0x800304CC` | `0x8002E814`–`0x800304E4` | Inside own-code region (library starts `0x80040C9C` / `0x80041A3C` / `0x80041A50`) |
| `GTMAIN` | `0x8007CF48`–`0x8007F208` | `0x8007D708`–`0x8007F9C8` | `0x8007D61C`–`0x8007F80C` | Immediately before `LIBPAD` |
| `GTEND` | `0x8001673C`–`0x8001723C` | `0x80016840`–`0x80017340` | `0x8001683C`–`0x8001733C` | Immediately before `LIBPAD` (core only, no `"SEQG"`) |

Sample bank uploads, reverb setup, and `GtosSpuState` SPU transfers rely on Sony's `LIBSPU` (`src/lib/spu/`, Runtime Library 4.2 across all regions with Japan's distinct `spu_id` stamp `0x19117350`/`0x314050c3` in `s_ini.c`). `LIBSND` is omitted everywhere except a 16-byte `LIBSND:VM_VIB` stub in `GTEND` (`src/lib/snd/vm/vm_vib.c`). Race background music (`MUSIC.DAT`) streams through CD-XA Form 2 hardware mixing (`start_race_sound()` and `play_xa_track()` in `src/GTMAIN/audio/play_xa_track.c`) while SPU voices play engines, turbo, tires, and impacts.

Proof: `src/sound/voice_alloc.s`, `src/sound/voice_start.s`, `src/sound/sound_init.c`, `src/sound/sound_update.c`, `src/sound/spu_reverb_mode.c`, `src/sound/inst_bank_relocate.c`, `src/sound/spu_dma_upload.c`, `src/sound/voice_note_to_pitch.c`, `src/sound/voice_pan_volume.c`, `src/sound/seq_update.c`, `src/sound/seq_play.c`, `src/sound/seq_bank_relocate.c`, `include/audio/spu_voice.h`, `include/audio/inst_bank.h`, `include/audio/sequence_bank.h`.
