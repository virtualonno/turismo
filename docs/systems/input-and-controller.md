# Input and controller

Every Gran Turismo executable polls PlayStation controllers directly through two 64-byte `LIBPAD` receive buffers covering up to 8 multitap slots, decodes digital, DualShock, and Namco neGcon packets into `PadState` and `GTMAIN` `PlayerPad` structures, drives vibration actuators from `LIBPAD` protocol states, and runs per-button `KeyRepeat` auto-repeat timers.

## Regional `LIBPAD` split

Controller library code is one of the sharpest binary splits between the Japanese and Western builds:

| Build | `LIBPAD` source | Details |
| --- | --- | --- |
| Japan (`SCPS-10045`, all 5 EXEs) | Unarchived pre-4.2 `LIBPAD` (`src/lib/libpad/padmain.c`) | Stamp `0x1a0c7350` / `0x1041ac0a`; 9,264 B `.text`, 32 B `.rdata`, 112 B `.data`, 688 B `.bss`, 48 B common. All 2,316 instructions are identical (relocations masked) across all five executables. Exports `PadInitDirect`, `PadChkVsync`, `PadStartCom`, `PadStopCom`, `PadChkMtap`, `PadGetState`, `PadInfoMode`, `PadInfoAct`, `PadInfoComb`, `PadSetActAlign`, `PadSetMainMode`, and `PadSetAct`. |
| North America and Europe (all 10 EXEs) | Sony Runtime Library `4.2-patches` `LIBPAD.LIB` (`eb41454b...`) | Seven C modules in `src/lib/libpad/` (`padportd.c`, `padentry.c`, `padmain.c`, `padseqd.c`, `padcmd.c`, `waitrc2.c`, `padif.c`), linked at the head of every executable's Sony library block. |

In `src/lib/libpad/padcmd.c`, the Western `4.2-patches` command state machine interrogates controller capabilities (`0x45` query mode, `0x4C` mode list, `0x46` actuator descriptor, `0x47`/`0x4B` actuator combinations), switches analog/digital mode (`0x44` via `_padSetMainMode`), and writes the 6-byte actuator alignment map (`0x4D` via `_padSetActAlign`).

## 8-port multitap-aware direct polling

Three addressing layers stay separate across the input code: physical controller port and multitap slot (Port 1 slots A–D, Port 2 slots A–D), `LIBPAD` port number (`0x00..0x03` for Port 1, `0x10..0x13` for Port 2), and game player assignment (Player 1 on logical slot 0 / port `0x00`; Player 2 on logical slot 4 / port `0x10`).

Every executable initializes `LIBPAD` with two 64-byte receive buffers (128 bytes total) via `PadInitDirect(buf, buf + 64)` and starts background VSync communication with `PadStartCom` (`src/BOOT/input/pad_vsync.c`, `src/common/input/pad_init_direct.c`, `src/GTMENU/input/vsync_mgr_init.c`, `src/GTEND/system/pad_vsync_init.c`). On each tick, `pad_poll_all` (`src/GTMENU/input/pad_poll_all.c`) copies all 128 bytes from the live `LIBPAD` receive buffer into a latched working copy (`g_gtmenu_pad_latched_buf`), scans all 8 logical slots (`0..3` on Port 1, `4..7` on Port 2) via `pad_scan_ports`, computes the connection-change bitmask `diff = mask ^ cur`, records each connected device byte in `types[8]`, and tallies connected device families in `counts[16]`. `pad_get_raw_buf` (`src/GTMENU/input/pad_raw.c`) selects Port 1 (`+0`) or Port 2 (`+64`) via `(idx >> 2) << 6` and, when the port header's high nibble equals `0x80` (Multitap), indexes sub-slot `((idx & 3) << 3) + 2` (8 bytes per sub-port after the 2-byte Multitap header).

## Default bindings

On first boot, `init_pad_bindings` (`src/BOOT/system/shuffle.c`) populates each player's 41-byte `PadBindings` record (`bindings[0]` and `bindings[1]` inside `GtosSpuState`, guarded by byte `0 == 0` and then stamped `1`) with three controller-family presets:

- Digital (`default_digital_bindings`, 9 bytes at `+1`): `{ 10, 11, 7, 14, 15, 12, 9, 8, 13 }`.
- Namco neGcon (`k_boot_default_negcon_bindings`, 16 bytes at `+10`): `{ 10, 11, 16, 17, 18, 12, 4, 6, 13, -128, 8, 64, 16, -64, 16, -64 }` (button assignments plus analog deadzone and range calibration for twist steering and the I, II, and L analog buttons).
- Dual Analog / DualShock (`k_boot_default_analog_bindings`, 15 bytes at `+26`): `{ 10, 11, 18, 14, 15, 12, 9, 8, 13, 0, -1, 0, -1, 14, 15 }`.

## Packet decoding, neGcon synthesis, and race controls

### Raw packet decoding (`pad_decode_packet`, `src/BOOT/input/pad_vsync.c`)

```bytefield
v1
bytes 8 endian=little title="PlayStation LIBPAD receive packet (struct PadPacket in include/input/player_pad.h)"
field name="status (0=OK)" offset=0 size=1 type="u8 flag" fill=light
field name="type (hi nibble)" offset=1 size=1 type="u8 flag" fill=solid
field name="buttons (active-low u16)" offset=2 size=2 type="u16 mask"
field name="analog[0] (twist/LX)" offset=4 size=1 type="u8" fill=light
field name="analog[1] (I / LY)" offset=5 size=1 type="u8" fill=light
field name="analog[2] (II / RX)" offset=6 size=1 type="u8" fill=light
field name="analog[3] (L / RY)" offset=7 size=1 type="u8" fill=light
```

`pad_decode_packet(PadState *pad, PadPacket *packet)` decodes `struct PadPacket { u8 status; u8 type; u16 buttons; u8 analog[4]; }`:

1. Disconnect check: if `packet == 0 || packet->status != 0`, clears button state (`pad_buttons_clear`) and forces `btn = 0`.
2. Digital buttons: inverts the active-low 16-bit halfword (`raw = ~packet->buttons`).
3. Western unsupported-peripheral filter (`GT_LOCALE_WEST`): inspects `packet->type & 0xF0` and treats `PAD_TYPE_MOUSE` (`0x10`), `PAD_TYPE_JUSTIFIER` (`0x30`), and `PAD_TYPE_GUNCON` (`0x60`) as disconnected. Japan does not filter those three device nibbles.
4. neGcon (`PAD_TYPE_NEGCON = 0x20`) menu-button synthesis (all three regions): compares analog bytes `packet->analog[1]` (I button), `packet->analog[2]` (II button), and `packet->analog[3]` (L shoulder) against threshold `0x68` (104), ORing bits `0x4000` (Cross), `0x8000` (Square), and `0x0400` (L1) into `btn` so menus work without separate neGcon handlers.

### Race control decoding and Japan's analog-brake bug (`src/GTMAIN/race/race_cars_step.c`)

```bitfield
v1
word bits=8 endian=little title="PlayerPad.analog capability flags (include/input/player_pad.h)"
field name="steer" bits=0..0 role=flag fill=light
field name="throttle (JP tests for brake too!)" bits=1..1 role=flag fill=solid
field name="brake (West tests independently)" bits=2..2 role=flag fill=light
field name="neGcon (0x20)" bits=3..3 role=flag fill=light
field name="unused" bits=4..7 role=reserved fill=hatch
```

In `GTMAIN`, `PlayerPad` (`include/input/player_pad.h`) holds mapped `buttons`, `analog` capability flags (bit 0 = analog steer, bit 1 = analog throttle, bit 2 = analog brake, bit 3 = neGcon `0x20`), `steer`, `throttle`, and `brake`. `decode_car_controls` (`src/GTMAIN/race/race_cars_step.c`) records or replays ticks through `struct InputStream` (`src/GTMAIN/input_stream.h`), converts 4-bit quantized pedals (0–15) into 4.12 fixed point through `k_gtmain_replay_throttle_lut[16]` (`0x0000, 0x0111, ..., 0x1000`), and scales analog steering by `-(pad->steer << 6)`.

In Japan, `decode_car_controls` tests `(flags & 2) == 0` (the analog-throttle bit) for both throttle and brake, coupling brake input mode to throttle input mode. North America and Europe (`GT_LOCALE_WEST`) test `(flags & 4) == 0` independently for the brake branch ([../findings/regional-revisions.md](../findings/regional-revisions.md#western-driving-code-decouples-steering-from-mph-separates-analog-brake-flags-and-refines-clutch-gearbox-and-pit-rules)).

## Vibration actuators

Actuator polling runs through a shared 8-slot `PadMgr` (`player_pad_update_actuators` in `src/GTMAIN/input/player_pad_update_actuators.c`, `pad_poll_actuator` in `src/GTEND/system/pad_poll_actuator.c`, and matching units in `GTOS` and `GTMENU`). Dispatch branches on `PadGetState(port)` protocol states rather than controller model numbers:

- State 0 (`PadStateDiscon`): disconnected (`act_cnt = 0`).
- State 2 (`PadStateFindCTP1`): assumes a single actuator (`act_cnt = 1`). When `slot->dirty != 0`, packs the two-channel request `(v0, v1)` into `[64, v0 ? v0 : (v1 >= 97)]` (`[0x40, ...]`).
- State 6 (`PadStateStable`): queries `PadInfoAct(port, -1, 0)` for the actuator count, retries `PadSetActAlign(port, k_gtmain_dualshock_act_align_0)` with `{ 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF }` (`src/GTMAIN/save/mc_driver_core.c`) until accepted, and when `act_cnt == 2` and `slot->dirty != 0`, writes `[v0, v1]` via `PadSetAct(port, slot->buf, 2)`.

During active racing (`replay_mode != 1` and vibration enabled), `update_car_vibration` (`src/GTMAIN/race/race_cars_step.c`) routes `vibration_on` and `vibration_level` from `car_update_feedback` to `LIBPAD` port `0x00` (Player 1) or `0x10` (Player 2), muting both when paused (`g_gtmain_finish_phase != 0`) or through `stop_all_pad_vibration` (`src/GTMAIN/input/pad_vibration_stop.c`).

## Auto-repeat timers (`KeyRepeat`) and `Exec` shutdown

Each `PadState` (`include/input/player_pad.h`) tracks 16 independent per-button `KeyRepeat` timers (`delay`, `repeat`, `count`) initialized from a packed 4-byte timing word. `BOOT`, `GTOS`, `GTMENU`, and `GTEND` default to `0x00000A1E` (30-tick initial delay, 10-tick repeat interval; `src/GTOS/screens/title_screen.c`, `src/GTEND/system/pad_driver.c`). `GTMAIN` (`init_player_pads` in `src/GTMAIN/input/player_pad_axes_reset.c`) halves `g_key_repeat_default` to a 15-tick initial delay and 5-tick repeat interval so in-race menus step at the same wall-clock cadence during 30 Hz / 25 Hz race ticks.

Before any executable chain-loads the next program (`src/BOOT/system/main.c`, `src/GTOS/system/stop_system.c`, `src/GTEND/ending/exec_gtos.c`), it calls `PadStopCom` (after waiting for all ports to reach settled states 0, 2, or 6 in Western builds) ahead of `StopCallback` so `LIBPAD`'s serial interrupt handler cannot fire while `0x80010000` is overwritten.

Proof: `src/lib/libpad/padmain.c`, `src/lib/libpad/padcmd.c`, `src/GTMENU/input/pad_poll_all.c` (`pad_poll_all`), `src/GTMENU/input/pad_raw.c` (`pad_get_raw_buf`), `src/BOOT/system/shuffle.c` (`init_pad_bindings`), `src/BOOT/input/pad_vsync.c` (`pad_decode_packet`), `include/input/player_pad.h`, `src/GTMAIN/race/race_cars_step.c` (`decode_car_controls`, `update_car_vibration`), `src/GTMAIN/input/player_pad_update_actuators.c` (`player_pad_update_actuators`), `src/GTMAIN/input/player_pad_axes_reset.c` (`init_player_pads`).
