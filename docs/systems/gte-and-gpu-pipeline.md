# GTE coprocessor pipeline and GPU ordering tables

Gran Turismo drives the PlayStation Geometry Transformation Engine (COP2) directly from GNU C 2.7.2 without `DMPSX` post-processing or Sony `LIBGTE` draw wrappers. The core mental model is two cooperating pipelines separated by a double-buffered ordering table: on the CPU side, inline COP2 sequences transform geometry and emit GPU packets sequentially into a bump-allocated 128 KiB primitive pool (`g_gpu_pkt_ptr`), splicing each packet onto the head of a depth-indexed ordering-table bucket with three unaligned left-word (`lwl`/`swl`) instructions; on the GPU side, DMA channel 2 (`DrawOTag`) walks the previous frame's completed ordering table asynchronously while the CPU builds the next frame, and DMA channel 6 (`ClearOTagR`) resets the next table at the start of each frame.

## Hardware-operation header architecture

Three headers separate hardware access from retained GCC 2.7.2 allocation and scheduling constraints ([../assembly.md](../assembly.md#c-with-hardware-operations)):

- `include/hw/psx_hw.h`: pure memory-mapped I/O addresses and bitmasks (`0x1F800000` Scratchpad, `0x1F801070` IRQ, `0x1F801080`–`0x1F8010F4` DMA, `0x1F801100`–`0x1F801128` Root Counters, `0x1F801800` CD, `0x1F801810` GPU, `0x1F801820` MDEC, `0x1F801C00`–`0x1F801DFF` SPU), containing zero inline-assembly statements.
- `include/hw/gte_inline.h` (included by `include/graphics/gt_render.h`): provides 28 COP2 command and transfer helpers in padded `GTE_*` variants (inserting two leading `nop`s inside one `.set noreorder` `asm` block for COP2 load-use hazard safety) and bare `GTE_*_B` variants when surrounding CPU loads or ALU work fill the nominal 2-cycle hazard window.
- `include/hw/psx_intrinsics.h`: wraps non-COP2 R3000A hardware primitives — overlapped `MIPS_DIV_START`/`MIPS_MULT`/`MIPS_MFLO`/`MIPS_MFHI` (issuing `div $0, a, b` to suppress GNU `as` divide-by-zero trap expansion), unaligned `PSX_LWL`/`PSX_LWR`/`PSX_SWL`/`PSX_SWR`, and 24-bit ordering-table splices (`PSX_OT_*`).

## Five non-standard uses of the PlayStation GTE

Beyond standard perspective projection (`RTPS` `0x180001`, `RTPT` `0x280030`), backface culling (`NCLIP` `0x1400006`), and depth cueing (`DPCS` `0x780010`), Gran Turismo exploits GTE matrices and counters as a general-purpose fixed-point vector coprocessor:

| Pass | GTE registers & opcodes | Mathematical operation performed | Source |
| --- | --- | --- | --- |
| 1. Frustum culling | Light Matrix `$8..$12`, Color Matrix `$16..$20`; `RTPS`, `GTE_LLIR` (`0x4be012`), `GTE_LCV1` (`0x4ce012`) | Dot-products 8 bounding-box corners against 4 side frustum planes in 2 MVMVA cycles to pack AND/OR clip outcodes (`r & 0x1F` culls, `(r >> 16) & 0x3F` selects clipped vs unclipped) | `src/common/math/frustum_cull_points.c` (`frustum_cull_points()`) |
| 2. Reflection mapping | Light Matrix `$8..$12` (view-space car orientation), BK `$13/$14` (UV origin); `GTE_LLV0BK`–`GTE_LLV2BK` (`0x4a2012`/`0x4aa012`/`0x4b2012`) | Transforms per-vertex car normals directly into reflection `(u, v)` coordinates in `IR1`/`IR2` for additive environment-map overlays | `src/GTOS/cars/car_body_render.c`, `src/GTOS/cars/model_draw_unclipped.c` |
| 3. 2D wall raycasting | Rotation Matrix `$0..$3`, Light Matrix `$8..$11`; `c2 0x406012` + `c2 0x42e012` (`MVMVA`) | Evaluates 2D cross-product signs between track wall edges and 4 swept car-corner rays simultaneously in hardware, extracting hit fraction `t` and wall normal | `src/GTMAIN/course/course_sectors.c` (`intersect_course_walls()`) |
| 4. Hexagonal light flares | Temporarily redirects `OFX`/`OFY` (`$24`/`$25`) to lamp center; `RTPS`, `LCV1`, `DPCS`, `GPF12`, 4 × `RTPT` | Projects 12 hexagonal vertices (`3547/4096 ≈ √3/2`) around each lamp center into a 13-packet (392 B) additive Gouraud halo (`DR_TPAGE 0xE1000220` + 6 `POLY_G4` + 6 `POLY_G3`) | `src/GTMAIN/render/draw_course_light_flares.s`, `src/GTMAIN/render/draw_object_light_flares.s` |
| 5. `LZCS`/`LZCR` world scaling & MDEC VLC | `mtc2 $30` (`LZCS`), `mfc2 $31` (`LZCR`) | Derives dynamic power-of-two shifts for 32-bit world coordinates to fit 16-bit `SVECTOR` inputs (`draw_course_blocks()`, `car_body_render()`); counts leading zeros for AC Huffman dispatch in `mdec_decode_bitstream()` | `src/common/math/camera_frustum.c`, `src/GTEND/movie/mdec_decode_bitstream.c` |

In addition, `select_lod()` (`src/GTMAIN/math/gte_matrix_scale.c`) overlaps CPU hardware division (`MIPS_DIV_START(0x01000000, fov_scale >> 4)`) with `GTE_SQR0` (`c2 0xa00428`, squaring `(pos[0..2] >> 14)` in `IR1..IR3`), harvesting `MIPS_MFLO` after the nominal 36-cycle hardware divide completes behind the GTE pipeline, and `draw_smoke_particles()` (`src/GTMAIN/render/smoke_billboards.c`) loads puff radius into GTE `DQA` (`$27`) before `RTPS` so `MAC0` returns perspective-scaled screen radius directly. Cycle numbers in the diagram below reflect nominal PlayStation R3000A/GTE pipeline latencies documented in hardware manuals and reflected by the retail instruction schedule, not cycle-exact silicon bus measurements (the deterministic emulator models fixed 2 cycles/instruction without GTE/HI-LO stalls; [../runtime-verification.md](../runtime-verification.md#emulator-timing-model-and-explicit-verification-boundaries)).

```timing
v1
title "Nominal overlapped MIPS HI/LO divide and GTE SQR0 execution inside select_lod() (src/GTMAIN/math/gte_matrix_scale.c)"
unit=cycles
lane "MIPS R3000A ALU / HI-LO"
lane "COP2 / GTE Pipeline"
span "MIPS R3000A ALU / HI-LO" range=0..36 label="div $0, 0x01000000, (fov>>4) (nominal 36 cyc)" fill=light
span "COP2 / GTE Pipeline" range=2..12 label="Load (pos>>14) -> IR1..IR3 + GTE_SQR0 (c2 0xa00428)" fill=solid
span "COP2 / GTE Pipeline" range=12..24 label="Read MAC1, MAC2, MAC3 & sum squared distance" fill=white
span "MIPS R3000A ALU / HI-LO" range=36..42 label="mflo scale -> ((sum * scale) >> 12) < *dist_p" fill=hatch
```

## 24-bit ordering-table splice mechanics and priority layers

Every PlayStation GPU DMA packet begins with a 32-bit tag word placing the 24-bit next-packet RAM address in bytes `0..2` and the packet word count in byte `3`:

```bitfield
v1
word bits=32 endian=little title="PlayStation GPU DMA packet header word spliced by ADD_PRIM (lwl/swl at byte +2)"
field name="next_addr[23:0] (24-bit pointer, 0xFFFFFF = end)" bits=0..23 role=addr fill=light
field name="word_count (untouched by lwl/swl at +2)" bits=24..31 role=count fill=solid
```

`ADD_PRIM(ot, p)` (`include/graphics/gt_render.h`, 50 call sites) and `PSX_OT_*` (`include/hw/psx_intrinsics.h`) splice packet `p` at the head of ordering-table slot `ot` in three unaligned left-word instructions operating at byte offset `+2`:

```c
PSX_OT_LOAD_MEM(link, ot);             /* lwl link, 2(ot) -- loads old 24-bit next pointer into top 24 bits */
SWL_OFF((unsigned int)p << 8, ot, 2);  /* swl p<<8, 2(ot) -- writes p into ot[0..2], preserves ot[3] */
SWL_OFF(link, p, 2);                   /* swl link, 2(p)  -- writes old link into p[0..2], preserves p[3] */
```

Using `lwl`/`swl` at byte `+2` eliminates mask-and-OR bitfield sequences (`& 0x00FFFFFF` / `| (len << 24)`), keeping each packet's length byte untouched in three instructions.

### Constructed example: splicing a 4-word packet onto an empty OT bucket

Suppose ordering-table slot `ot` initially contains terminator `0x00FFFFFF` (little-endian bytes `[0]=FF, [1]=FF, [2]=FF, [3]=00`) and a newly built 4-word packet `p` at `0x80012340` holds count `4` in byte 3 (`p[3] = 0x04`):

1. `_sh = (unsigned int)p << 8 = 0x01234000` (top 24 bits hold the 24-bit physical address `0x012340`).
2. `lwl _tmp, 2(ot)` loads bytes `ot[2..0]` (`FF, FF, FF`) into bits `[31:8]` of `_tmp` (`0xFFFFFF__`), ignoring `ot[3]`.
3. `swl _sh, 2(ot)` stores bits `[31:8]` of `_sh` (`01, 23, 40`) into `ot[2..0]`, changing `ot` from `0x00FFFFFF` to **`0x00012340`** while leaving `ot[3] = 0x00` untouched.
4. `swl _tmp, 2(p)` stores bits `[31:8]` of `_tmp` (`FF, FF, FF`) into `p[2..0]`, setting `p`'s tag word to **`0x04FFFFFF`** while byte 3's word count (`0x04`) survives intact.

### Prioritized `OtNode` buckets (`GTMAIN` vs `GTMENU` vs `GTEND`)

Each executable partitions its double-buffered ordering tables into prioritized `OtNode` chains drained back-to-front by `DrawOTag`:

- **`GTMAIN` (`src/GTMAIN/race/race_buffers.c`):** Two `0x20C8`-word (33,568 B) OTs (`g_gtmain_race_ot_buf_0`/`1`) and two 128 KiB (`0x20000` B) primitive pools (`g_gtmain_race_prim_pool_0`/`1`), partitioned into five `OtNode` priorities:
  - Priority 6 (`g_gtmain_ot_node_prio6_bg`, 2 slots): skybox and horizon backdrop (`ot + 1`).
  - Priority 5 (`g_gtmain_ot_node_prio5_world`, `0x1060` = 4,192 slots): main 3D race viewport (4,096 depth bins + margins).
  - Priority 4 (`g_gtmain_ot_node_prio4_mirror`, `0x1062` = 4,194 slots): `110×32` rear-view mirror 3D pass.
  - Priority 2 (`g_gtmain_ot_node_prio2_hud`, 2 slots): race HUD, tachometer, minimap, split deltas, and pause menu.
  - Priority 1 (`g_gtmain_ot_node_prio1_overlay`, 1 slot): front overlays and fade rectangles.
- **`GTMENU` (`src/GTMENU/ot_pool.h`):** Manages high-resolution interlaced `640×480` (NTSC) / `640×512` (PAL) VRAM pages alongside the 3D showroom turntable and 17 per-field `32×1` `MoveImage` cursor packets.
- **`GTEND` (`src/GTEND/ending/ending.c`):** Uses a compact 32-entry OT (`g_gtend_ot_buffer`) with double-buffered 16 KiB primitive pools (`g_gtend_gpu_packet_pool`) triggered by Root Counter 2 after VBlank.

## NTSC and PAL frame-budget orchestration

In `GTMAIN`, `run_frame_loop()` (`src/GTMAIN/video/frame_loop.c`) and `run_race_loop()` (`src/GTMAIN/race/race_frame_loop.c`) pace standard racing at half vertical refresh (`interval = 2` VBlanks: `33.33 ms` at 30 Hz NTSC / `40.00 ms` at 25 Hz PAL; Hi-Fi mode sets `interval = 1`: `16.67 ms` / `20.00 ms`), overlapping CPU physics and GTE packet generation for frame `N` with asynchronous GPU DMA2 rasterization of frame `N - 1` while VSync interrupts flush the 24-voice SPU state every field:

```timing
v1
title "GTMAIN double-buffered race frame cadence (30 Hz NTSC = 33.33 ms / 25 Hz PAL = 40.00 ms; 2 VBlanks per tick)"
unit=stage
lane "CPU / Scratchpad (0x1F800000)"
lane "DMA6 OTC & DMA2 GPU"
lane "VSync ISR (sound_update)"
span "DMA6 OTC & DMA2 GPU" range=0..1 label="DMA6 ClearOTagR (buf N)" fill=white
span "DMA6 OTC & DMA2 GPU" range=1..5 label="DMA2 DrawOTag (frame N-1 async raster)" fill=light
span "CPU / Scratchpad (0x1F800000)" range=1..3 label="race_update(): 5-pass Scratchpad physics + audio + cam" fill=solid
span "CPU / Scratchpad (0x1F800000)" range=3..5 label="draw_race_frame(): GTE/OT build + mirror + HUD" fill=light
span "CPU / Scratchpad (0x1F800000)" range=5..6 label="DrawSync(0) + wait *ticks < interval" fill=hatch
event "VSync ISR (sound_update)" at=3 label="VBlank 1: SPU koff/dirty/kon/eon" fill=solid
event "VSync ISR (sound_update)" at=6 label="VBlank 2: SPU flush + video_flip_alias" fill=solid
span "DMA6 OTC & DMA2 GPU" range=6..8 label="DMA2 DrawOTag (frame N async raster)" fill=light
```

## Custom 4-entry `LIBGPU:SYS` queue and frame-overrun abort flag

Fourteen of the fifteen retail executables link a custom Sony 4.1 `LIBGPU:SYS` (`$Id: sys.c,v 1.135 1997/09/02 13:37:26 noda Exp $`, `src/lib/gpu/sys.c`) compiled with `GPU_QUE_SIZE = 4` (`_que[4]`, 384 B) instead of Sony's standard 64-entry queue (`6,144` B), saving 5,760 B of RAM per executable; only Japanese `GTEND.EXE` retains Sony 3.7 Unix `LIBGPU` (`src/lib/gpu/sys_37.c`) with the full 64-entry queue.

Inside `GTMAIN`'s frame loop (`src/GTMAIN/video/frame_loop.c`, `src/GTMAIN/race/race_frame_loop.c`), normal execution waits on `DrawSync(0)` before flipping display buffers. Setting retail developer debug flag `g_gtmain_dbg_race_loop_flag` (`menu_panel_flags[3]` in `src/GTMAIN/cars/wheel_icon_tim.c`) nonzero skips `DrawSync(0)` and issues `ResetGraph(1)` after VSync, aborting any overrun GPU DMA list instead of dropping a frame.

For full course-block visibility sorting, adaptive quad subdivision (`subdiv_stk[25]`), car LODs, and Kanji glyph caching, see [mesh-rendering.md](mesh-rendering.md); for camera setup and HUD packet details, see [camera-and-hud.md](camera-and-hud.md).

Proof: `include/hw/psx_hw.h`, `include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, `include/graphics/gt_render.h`, `src/common/math/frustum_cull_points.c`, `src/GTMAIN/math/gte_matrix_scale.c`, `src/GTMAIN/race/race_buffers.c`, `src/GTMAIN/race/race_frame_loop.c`, `src/GTMAIN/video/frame_loop.c`, `src/GTMAIN/video/video_ot.c`, `src/lib/gpu/sys.c`, `src/lib/gpu/sys_37.c`.
