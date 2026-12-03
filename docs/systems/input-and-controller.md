# Input and Controller

**Question answered:** How does Gran Turismo poll PlayStation controllers across up to 8 multitap slots, decode digital/analog/neGcon packets, drive vibration actuators, and time menu auto-repeat?  
**Inputs:** Two 64-byte `LIBPAD` direct-mode receive buffers, `PadGetState` / `PadInfoAct` status queries, and per-player binding blocks inside `GtosSpuState`.  
**Observable result:** Decoded `PadState` button/edge/repeat masks, `GTMAIN` `PlayerPad` steering/pedal values, and actuator packets written through `PadSetAct` / `PadSetActAlign`.

## Regional `LIBPAD` Split

Controller support is one of the sharpest binary splits between the Japanese and Western builds:

| Build | `LIBPAD` Source | Details |
| --- | --- | --- |
| **Japan (`SCPS-10045`, all 5 EXEs)** | Unarchived pre-4.2 `LIBPAD` (`src/lib/libpad/padmain.c`) | Stamp `0x1a0c7350` / `0x1041ac0a`; `9,264` B `.text`, `32` B `.rdata`, `112` B `.data`, `688` B `.bss`, `48` B common. All 2,316 instructions are identical (relocations masked) across `BOOT`, `GTOS`, `GTMENU`, `GTMAIN`, and `GTEND`. Exports `PadInitDirect`, `PadChkVsync`, `PadStartCom`, `PadStopCom`, `PadChkMtap`, `PadGetState`, `PadInfoMode`, `PadInfoAct`, `PadInfoComb`, `PadSetActAlign`, `PadSetMainMode`, and `PadSetAct`. |
| **North America & Europe (all 10 EXEs)** | Sony Runtime Library `4.2-patches` `LIBPAD.LIB` (`eb41454b...`) | Split into 7 C modules in `src/lib/libpad/` (`padportd.c`, `padentry.c`, `padmain.c`, `padseqd.c`, `padcmd.c`, `waitrc2.c`, `padif.c`). Linked at the head of every executable's Sony library block. |

In `src/lib/libpad/padcmd.c`, the Western `4.2-patches` command state machine implements controller capability interrogation (`0x45` query mode, `0x4C` mode list, `0x46` actuator descriptor, `0x47`/`0x4B` actuator combinations), analog/digital mode switching (`0x44` via `_padSetMainMode`), and 6-byte actuator alignment mapping (`0x4D` via `_padSetActAlign`).

## 8-Port Multitap-Aware Direct Polling

Keep three addressing layers distinct: **physical controller port/multitap slot** (Port 1 slots `A..D`, Port 2 slots `A..D`), **`LIBPAD` port number** (`0x00..0x03` for Port 1, `0x10..0x13` for Port 2), and **game player assignment** (Player 1 maps to logical slot `0` / `LIBPAD` port `0x00`; Player 2 maps to logical slot `4` / `LIBPAD` port `0x10`).

Every executable initializes `LIBPAD` with two 64-byte receive buffers (128 bytes total) via `PadInitDirect(buf, buf + 64)` and starts background VSync communication with `PadStartCom()` (`src/BOOT/pad_init.c`, `src/GTOS/pad_sys_init.c`, `src/GTMENU/pad_hw_init.c`, `src/GTMAIN/pad_init_direct.c`, `src/GTEND/pad_init.c`):

- **Latched 8-Port Snapshot (`pad_poll_all`, `src/GTMENU/pad_poll_all.c:24-42`):** Copies 128 bytes from the live `LIBPAD` receive buffer into a latched working buffer (`g_gtmenu_pad_latched_buf`), scans all **8 logical slots** (`0..3` on Port 1, `4..7` on Port 2) via `pad_scan_ports`, computes the connection-change bitmask `diff = mask ^ cur`, records each connected slot's device byte in `types[8]`, and tallies connected device families across `counts[16]` (a latched software copy, not a demonstrated atomic hardware transaction).
- **Multitap Packet Unpacking (`pad_get_raw_buf`, `src/GTMENU/pad_get_raw_buf.c`):** Selects Port 1 (`+0`) or Port 2 (`+64`) via `(idx >> 2) << 6`. If the port header's high nibble equals `0x80` (PlayStation Multitap), it advances into sub-slot `((idx & 3) << 3) + 2` (8 bytes per sub-port after the 2-byte Multitap header).

## Default Bindings (`src/BOOT/pad_bindings.c`)

On first boot, `init_pad_bindings` (`src/BOOT/pad_bindings.c`) populates each player's 41-byte `PadBindings` record (`bindings[0]` and `bindings[1]` inside `GtosSpuState`, guarded by byte `0 == 0`, then stamped `1`) with three controller-family presets:

- **Digital (`default_digital_bindings`, 9 bytes at `+1`):** `{ 10, 11, 7, 14, 15, 12, 9, 8, 13 }`
- **Namco neGcon (`k_boot_default_negcon_bindings`, 16 bytes at `+10`):** `{ 10, 11, 16, 17, 18, 12, 4, 6, 13, -128, 8, 64, 16, -64, 16, -64 }` (button assignments plus analog deadzone/range calibration parameters for twist steering and the I / II / L analog buttons)
- **Dual Analog / DualShock (`k_boot_default_analog_bindings`, 15 bytes at `+26`):** `{ 10, 11, 18, 14, 15, 12, 9, 8, 13, 0, -1, 0, -1, 14, 15 }`

## Packet Decoding, neGcon Synthesis, and Race Controls

### Raw Packet Decoding (`pad_decode_packet`, `src/BOOT/pad_decode_packet.c`)

`pad_decode_packet(PadState *pad, PadPacket *packet)` decodes `struct PadPacket { u8 status; u8 type; u16 buttons; u8 analog[4]; }`:

1. **Disconnect check:** If `packet == 0 || packet->status != 0`, clears button state (`pad_buttons_clear`) and forces `btn = 0`.
2. **Digital buttons:** Inverts the active-low 16-bit halfword `packet->buttons` (`raw = ~packet->buttons`).
3. **Western unsupported-peripheral filter (`#if defined(VERSION_US) || defined(VERSION_EU)`):** Inspects `packet->type & 0xF0` and treats `PAD_TYPE_MOUSE` (`0x10`), `PAD_TYPE_JUSTIFIER` (`0x30`), and `PAD_TYPE_GUNCON` (`0x60`) as disconnected. Japan does not filter those three device nibbles.
4. **neGcon (`PAD_TYPE_NEGCON = 0x20`) menu-button synthesis (all 3 regions):** Compares analog bytes `packet->analog[1]` (I button), `packet->analog[2]` (II button), and `packet->analog[3]` (L shoulder) against threshold `0x68` (`104`), ORing bits `0x4000` (Cross), `0x8000` (Square), and `0x0400` (L1) into `btn` so menus work without separate neGcon handlers.

### Race Control Decoding and Japan's Analog-Brake Bug (`src/GTMAIN/car_controls_decode.c`)

In `GTMAIN`, `PlayerPad` (`include/player_pad.h`) holds mapped `buttons`, `analog` capability flags (bit `0` = analog steer, bit `1` = analog throttle, bit `2` = analog brake, bit `3` = neGcon `0x20`), `steer`, `throttle`, and `brake`:

- `decode_car_controls` (`src/GTMAIN/car_controls_decode.c`) records or replays frames through `struct InputStream` (`src/GTMAIN/input_stream.h`), converts analog pedals from a 4-bit quantized value (`0..15`) into 4.12 fixed point via lookup table `k_gtmain_replay_throttle_lut[16]` (`0x0000, 0x0111, 0x0222, ..., 0x1000`), and scales analog steering by `-(pad->steer << 6)`.
- **Regional conditional change (`#if defined(VERSION_US) || defined(VERSION_EU)`):** In **Japan**, `decode_car_controls` tests `(flags & 2) == 0` (the analog-throttle bit) for **both** throttle and brake, coupling brake input mode to throttle input mode. **North America and Europe** test `(flags & 4) == 0` independently for the brake branch.

## Vibration Actuators (`src/GTMAIN/player_pad_update_actuators.c`, `car_vibration.c`)

Actuator polling runs through a shared 8-slot `PadMgr` (`player_pad_update_actuators` in `src/GTMAIN/player_pad_update_actuators.c`, `pad_poll_actuator` in `src/GTEND/pad_poll_actuator.c`, plus equivalent units in `GTOS` and `GTMENU`):

- **Protocol-State Dispatch (not controller model numbers):** Reads `PadGetState(port)` — states `2` and `6` are **`LIBPAD` protocol states**, not hardware model numbers (do not assume every controller carrying a marketing name exposes one fixed motor configuration):
  - `0` (`PadStateDiscon`): disconnected (`act_cnt = 0`).
  - `2` (`PadStateFindCTP1`): the routine assumes a single actuator (`act_cnt = 1`).
  - `6` (`PadStateStable`): the routine queries `PadInfoAct(port, -1, 0)` to obtain the reported actuator count, and separately retries `PadSetActAlign(port, k_gtmain_dualshock_act_align_0)` with the 6-byte alignment vector `{ 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF }` (`src/GTMAIN/mc_driver.c`) until accepted.
- **Single-Actuator Downmix vs Dual-Actuator Output:** When `slot->dirty != 0`:
  - When `act_cnt == 1`, the two-channel request `(v0, v1)` is packed into **`[64, v0 ? v0 : (v1 >= 97)]`** (`[0x40, ...]`), passing `v0` when nonzero or the `v1 >= 97` threshold otherwise.
  - When `act_cnt == 2`, `[v0, v1]` is registered with `PadSetAct(port, slot->buf, 2)`.
- **Per-Car Rumble Feed (`update_car_vibration`, `src/GTMAIN/car_vibration.c`):** During active racing (`replay_mode != 1` and vibration enabled), routes car physics vibration outputs (`vibration_on` and `vibration_level` from `car_update_feedback`) to `LIBPAD` port `0x00` (Player 1) or `0x10` (Player 2), muting both when paused (`g_gtmain_finish_phase != 0`) or via `stop_all_pad_vibration()` (`src/GTMAIN/pad_vibration_stop.c`).

## Auto-Repeat Timers (`KeyRepeat`)

Each `PadState` (`include/player_pad.h`) tracks 16 independent per-button `KeyRepeat` timers (`delay`, `repeat`, `count`), initialized from a packed 4-byte timing word:

- **`BOOT`, `GTOS`, `GTMENU`, `GTEND`:** Default `0x00000A1E` — **`30`-tick initial delay, `10`-tick repeat interval** (`src/GTOS/title_screen_run.c`, `src/GTEND/player_pad_reset.c`).
- **`GTMAIN` (`init_player_pads`, `src/GTMAIN/player_pads.c`):** Halves `g_gtmain_pad_repeat_timing` to **`15`-tick initial delay, `5`-tick repeat interval** so in-race menus step at the same cadence during 30 Hz / 25 Hz race ticks.

## Shutdown Before `Exec`

Before any executable chain-loads the next program (`src/BOOT/main.c`, `src/GTOS/exec_program.c`, `src/GTEND/exec_gtos.c`), it calls `PadStopCom()` (after waiting for all ports to reach settled states `0`, `2`, or `6` in Western builds) before `StopCallback()` so `LIBPAD`'s serial interrupt handler cannot fire while `0x80010000` is overwritten.
