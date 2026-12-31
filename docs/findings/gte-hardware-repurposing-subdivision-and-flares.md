---
schema: monograph.findings.v1
slug: gte-hardware-repurposing-subdivision-and-flares
title: GTE hardware repurposing, adaptive subdivision, and lens flares
kind: mechanics
status: evidenced
basis: [source]
builds: [japan, usa, europe]
order: 80
---

# GTE hardware repurposing, adaptive subdivision, and lens flares

Polyphony's PlayStation geometry engine treats Sony's COP2 Geometry Transformation Engine (GTE) not as a fixed-function diffuse-lighting accelerator, but as a programmable 3×3 fixed-point vector coprocessor whose Light Matrix (`LLM`, `$8..$12`), Color Matrix (`LCM`, `$16..$20`), Background Color (`BK`, `$13..$15`), Depth-Cueing (`DPCS` / `DQA` / `DQB`), Perspective Transform (`RTPS` / `RTPT`), and Outer Product (`OP0`) instructions drive five non-standard graphics and physics passes. Across `GTOS`, `GTMENU`, and `GTMAIN`, the engine never uses the GTE's normal-color diffuse lighting pipeline (`NCS` / `NCDS` / `NCCS`) for car bodies or trackside lamps; instead, those matrix slots execute 4-plane view-frustum culling (`frustum_cull_points()`), 2D swept car-corner wall raycasting (`intersect_course_walls()`), view-space spherical reflection UV synthesis (`car_body_render()` and `model_draw_unclipped()`), screen-space hexagonal lens-flare rotation (`draw_course_light_flares` and `draw_object_light_flares`), and quad-fan surface sector classification (`interpolate_surface_height()`).

Three low-level engineering choices stand out across the matched C and MIPS assembly sources in `src/common/math/`, `src/GTOS/cars/`, and `src/GTMAIN/`: `WallProbe` intentionally stores its second endpoint in reversed `(lz1, lx1)` halfword order so writing one 32-bit word `m1` into both `$1` and `$2` (and `$9` and `$10`) packs `(lx1, lz1)` straight into row 1 of `RT` and `LLM` without shifts; `model_draw_unclipped()`'s scratchpad quad subdivider triggers recursion on the **triangle-area skew** `|area1 - area2| >= 2048` rather than raw screen area (leaving affine rectangles unsplit while subdividing foreshortened trapezoids and inserting crack-filler `POLY_FT3` triangles by clearing bit 27 of the `POLY_FT4` command word); and `draw_course_blocks()` automatically promotes distant flare-only `kind == 3` blocks (`draw_course_block_lod()`) back to full road geometry whenever `replay_mode == 1 && H >= 0x183` (`387`), preventing telephoto replay zoom lenses from exposing floating lamp flares over empty space.

All opcodes, register assignments, scratchpad offsets, packet byte counts, and equations below are code-read from the matched sources across Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`).

## Summary of findings

| GTE pass | Repurposed COP2 hardware | Key mechanism and constants | Source scope |
| --- | --- | --- | --- |
| 4-plane frustum culling | `LLM` (`$8..$12`), `LCM` (`$16..$20`), `RTPS`, `GTE_LLIR` (`0x4BE012`), `GTE_LCV1` (`0x4CE012`) | Pipelined next-vertex `V0` prefetch overlapping `LLIR`/`LCV1`/`RTPS`; packs `(and_mask | screen_and) | (or_mask << 16)` with padded 3D planes + exact pixel bounds. | `GTOS`, `GTMENU`, `GTMAIN` |
| 2D swept wall raycasting | `RT` (`$0..$4`), `LLM` (`$8..$12`), `GTE_OP_RTV0_SF0` (`0x406012`), `GTE_OP_LLV1_SF0` (`0x42E012`) | Packs 4 swept car corners (`SCRATCH_WALL_PROBES` at `0x1F800004`) via swapped `(lz1, lx1)` words; cross-product sign tests, Q12 hit fraction `t`, and `(hx, hz) -> (hz, -hx)` tangent rotation. | `GTMAIN` |
| Reflection mapping & adaptive subdivision | `LLM` (`$8..$12`), `RBK`/`GBK` (`$13..$14`), `GTE_LLV0BK`–`GTE_LLV2BK` (`0x4A2012`/`0x4AA012`/`0x4B2012`), `RTPT`, `NCLIP` | View-space car orientation `>> 6` maps 10-bit normal indices to `(u, v)` around `(64, 64)`; FT3 (`>= 800`, `1152`) and FT4 (`>= 1568`, `|area1 - area2| >= 2048`, max depth `5`) subdivide inside the 1 KiB scratchpad with T-junction seam triangles. | `GTOS`, `GTMENU`, `GTMAIN` |
| Hexagonal lens-flare pipeline | `RTPS`, `MVMVA_LCM_V1_SF1` (`0x4CE012`), `DPCS` (`0x780010`), `GPF12` (`0x198003D`), `OFX`/`OFY`, `4 × RTPT` | Redirects `OFX`/`OFY` to each lamp's projected center and rotates `3547/4096` (`≈ √3/2`) hexagons via 4 `RTPT` calls to splice `1 DR_TPAGE (0xE1000220) + 6 POLY_G4 + 6 POLY_G3 = 392 B`. | `GTMAIN` |
| Telephoto replay LOD, `OP0` quads & culling HUD | `LLM` (`0x4A6012`), `OP0` (`0x170000C`), `H` (`ctx->frame`) | Promotes distant `kind == 3` flare-only blocks to full `draw_course_block()` when `replay_mode == 1 && H >= 0x183`; `interpolate_surface_height()` classifies road quads with `4 × OP0`; `g_gtmain_dbg_course_stats_flag` draws `"V:%2d C:%2d L:%2d B:%2d M:%08X"`. | `GTMAIN` |

## Light and Color matrix 4-plane frustum culling

### `frustum_cull_points()` packs four padded side planes into `LLM`/`LCM` and overlaps `RTPS`, `LLIR`, and `LCV1` with next-vertex `V0` prefetch

Every 3D bounding box in `GTOS`, `GTMENU`, and `GTMAIN` — car hulls (`car_body_render()` / `draw_car_body_3d()`), course blocks (`draw_course_blocks()`), and trackside props (`draw_course_object_list()`) — runs through one shared 8-point frustum tester: `frustum_cull_points(FrustumView *view, FrustumPoint *pts, int count)` in `src/common/math/frustum_cull_points.c`. Rather than projecting bounding-box corners on the CPU and testing four slope inequalities per vertex, `camera_build_horiz_planes()` and `camera_build_vert_planes()` (`src/common/math/camera_build_horiz_planes.c`) precompute unit Q12 inward-pointing normals for all four padded viewport planes and store them directly in `CameraView::light_mat[5]` and `CameraView::color_mat[5]`:

| GTE matrix & registers | Row | Stored 3D plane normal (Q12) | Sign test on view-space `(vx, vy, vz)` | Outcode bit |
| --- | --- | --- | --- | --- |
| `LLM` (`$8..$12`) | Row 0 (Left) | `(+vy0, 0, -vx0)` from `vec2_normalize_q12()` on `(x0 - cx - margin_x, H)` | `IR1 < 0` outside left | `0x02` (bit 1) |
| `LLM` (`$8..$12`) | Row 1 (Right) | `(-vy1, 0, +vx1)` from `vec2_normalize_q12()` on `(x1 - cx + margin_x, H)` | `IR2 < 0` outside right | `0x04` (bit 2) |
| `LLM` (`$8..$12`) | Row 2 (+Z) | `(0, 0, +4096)` | Pass-through `+vz` | — |
| `LCM` (`$16..$20`) | Row 0 (Top) | `(0, +vy0, -vx0)` from `vec2_normalize_q12()` on `(y0 - cy - margin_y, H)` | `IR1 < 0` outside top | `0x08` (bit 3) |
| `LCM` (`$16..$20`) | Row 1 (Bottom) | `(0, -vy1, +vx1)` from `vec2_normalize_q12()` on `(y1 - cy + margin_y, H)` | `IR2 < 0` outside bottom | `0x10` (bit 4) |
| `LCM` (`$16..$20`) | Row 2 (-Z) | `(0, 0, -4096)` | Pass-through `-vz` | — |

Before invoking `frustum_cull_points()`, each renderer calls `gte_load_clip_planes()` (`include/hw/gte_load_clip_planes.inc`) to stream `RenderCtx::light_mat[0..4]` into COP2 control registers `$8..$12` and `RenderCtx::color_mat[0..4]` into `$16..$20`. `frustum_cull_points()` primes vertex `0` with `GTE_LOAD_V0(pts)` and `GTE_RTPS()` (`0x180001`), then executes a tightly interlocked loop where every GTE instruction's latency hides CPU outcode extraction and next-vertex prefetching:

```timing
v1
title "Pipelined COP2 / CPU overlap for vertex i inside frustum_cull_points() (src/common/math/frustum_cull_points.c)"
unit "stage"
lane "GTE COP2 pipeline"
lane "R3000A CPU work"
span "GTE COP2 pipeline" range=0..3 label="RTPS(i): view IR1..3 + SXY2" fill=solid
span "R3000A CPU work" range=0..3 label="Prefetch pts[i+1], read FLAG/IR/SXY2" fill=white
span "GTE COP2 pipeline" range=3..6 label="GTE_LLIR (0x4BE012): LLM * IR" fill=light
span "R3000A CPU work" range=3..6 label="Pack (vx,vy,vz)->V1 & next->V0" fill=white
span "GTE COP2 pipeline" range=6..9 label="GTE_LCV1 (0x4CE012): LCM * V1" fill=light
span "R3000A CPU work" range=6..9 label="Extract near(0x01), L(0x02), R(0x04), FLAG(0x20)" fill=white
span "GTE COP2 pipeline" range=9..12 label="RTPS(i+1) on prefetched V0" fill=solid
span "R3000A CPU work" range=9..12 label="Extract T(0x08), B(0x10) & exact pixel scode" fill=hatch
```

1. **Direct `IR` input without register move:** Immediately after reading `(vx, vy, vz)` from `IR1..IR3` (`$9..$11`), `GTE_LLIR()` (`c2 0x4BE012`: `MVMVA` with `sf=1, mx=LLM, v=IR, cv=None, lm=0`) evaluates the left and right plane dot products straight from the GTE's internal `IR` register. Because `LLIR` overwrites `IR1..IR3`, the CPU packs the saved `(vx, vy, vz)` into `V1` (`$2`, `$3`) during `LLIR` and loads `pts[1]` into `V0` (`$0`, `$1`) before issuing `GTE_LCV1()` (`c2 0x4CE012`: `MVMVA` with `sf=1, mx=LCM, v=V1, cv=None, lm=0`) for top and bottom planes.
2. **Dual outcode tracks (padded 3D vs. exact 2D viewport):** Because `camera_build_horiz_planes()` and `camera_build_vert_planes()` expand the 3D frustum planes outward by `(margin_x, margin_y)` (`48×32` px in `GTMAIN` races, `64×64` px in car previews), a bounding box that lies wholly outside the visible screen but inside the safety margin would survive `and_mask`. `frustum_cull_points()` therefore extracts signed `(sx, sy)` from `SXY2` (`$14`) and builds a parallel exact-screen outcode `scode` (`sx < 0 -> 0x02`, `sx >= screen_w -> 0x04`, `sy < 0 -> 0x08`, `sy >= screen_h -> 0x10`), forcing `scode = 0` whenever `FLAG < 0` (bit 31 set, meaning `SXY2` saturated or overflowed during perspective division).
3. **Packed 32-bit return value and scratchpad prefetch tail:** The function returns `(and_mask | screen_and) | (or_mask << 16)`. Callers trivially reject the object if `(ret & 0x1F) != 0` — deliberately masking out bit 5 (`0x20`, GTE overflow) so an object straddling the camera plane with overflowed corners is never falsely culled — and select the fast unclipped renderer if `((ret >> 16) & 0x3F) == 0` (all 8 corners strictly inside the padded 3D frustum with zero GTE overflow), falling back to the clipped drawer otherwise. Because `next_xy = pts[1].xy; next_z = pts[1].z;` executes before `count--`, the final iteration reads 8 bytes past `pts[count - 1]`; this is benign across all callers because every `bbox[8]` / `corner[8]` array lives inside the 1 KiB PlayStation scratchpad (`0x1F800000..0x1F8003FF`) followed by initialized scratch fields.

```bitfield
v1
word bits=32 endian=little title="frustum_cull_points() 32-bit return mask (and_mask | screen_and) | (or_mask << 16)"
field name="near" bits=0..0 role=flag fill=solid
field name="L" bits=1..1 role=flag fill=light
field name="R" bits=2..2 role=flag fill=light
field name="T" bits=3..3 role=flag fill=light
field name="B" bits=4..4 role=flag fill=light
field name="ovf" bits=5..5 role=flag fill=hatch
field name="unused (0)" bits=6..15 role=pad fill=white
field name="or_near" bits=16..16 role=flag fill=solid
field name="or_L" bits=17..17 role=flag fill=light
field name="or_R" bits=18..18 role=flag fill=light
field name="or_T" bits=19..19 role=flag fill=light
field name="or_B" bits=20..20 role=flag fill=light
field name="or_ovf" bits=21..21 role=flag fill=hatch
field name="unused (0)" bits=22..31 role=pad fill=white
```

Basis: source
Builds: japan; usa; europe
Proof: `src/common/math/frustum_cull_points.c`, `frustum_cull_points()`, `src/common/math/camera_build_horiz_planes.c`, `camera_build_horiz_planes()`, `camera_build_vert_planes()`, `include/hw/gte_load_clip_planes.inc`, `gte_load_clip_planes()`, `include/camera/camera_view.h`, `FrustumView`, `FrustumPoint`, `include/hw/gte_inline.h`.

## Hardware GTE 2D swept wall raycasting

### `intersect_course_walls()` packs swapped `(lz1, lx1)` probes into `RT` and `LLM` to evaluate 2D segment crossings with `MVMVA`

Every physics tick in `GTMAIN`, `car_probe_wall_hits()` (`src/GTMAIN/physics/car_suspension.c`) copies each vehicle's four swept body corners — from previous tick `(x0, z0)` to current tick `(x1, z1)`, shifted `<< 4` into Q16 meters — into `SCRATCH_WALL_PROBES` at scratchpad address `0x1F800004` (`PSX_SCRATCHPAD_ADDR + sizeof(int)`), and calls `probe_track_walls(car->course_sector, SCRATCH_WALL_PROBES)` (`src/GTMAIN/course/course_sectors.c`). `probe_track_walls()` initializes all four `probes[0..3].dist = 4096` (`1.0` in Q12, representing no hit) and runs `intersect_course_walls()` against three sectors: `node`, `node->next`, and `node->prev`.

Inside `intersect_course_walls()`, the CPU first translates all four corner segments relative to the sector's 20-bit cell origin `(bx, bz) = (map->x & ~0xFFFFF, map->z & ~0xFFFFF)` and shifts `>> 8` into signed 16-bit Q8 meters (`1/256 m` resolution), clamping `dx = dz = 0` if any coordinate overflows `[-32767, +32767]`. It then zeroes `V0.z` (`$1`), `V1.z` (`$3`), `RT33` (`$4`), and `L33` (`$12`) once via `GTE_MTC2_2_CTC2_2_SAME_PUSH(1, 3, 4, 12, 0)`.

The cleverest register-packing trick in the entire physics engine governs `WallProbe`'s trailing 12 bytes (`include/course/wall_probe.h`):

| `WallProbe` field | Offset | Packed 32-bit word | Loaded into COP2 control registers | Resulting 3×3 matrix slots |
| --- | ---: | --- | --- | --- |
| `short lx0; short lz0;` | `+0x20` | `m0 = (lx0 & 0xFFFF) | (lz0 << 16)` | `CTC2($0, m0)` | `RT11 = lx0`, `RT12 = lz0` |
| `short lz1; short lx1;` | `+0x24` | `m1 = (lz1 & 0xFFFF) | (lx1 << 16)` | `CTC2($1, m1)`, `CTC2($2, m1)`, `CTC2($9, m1)`, `CTC2($10, m1)` | `RT13 = lz1`, **`RT21 = lx1`**, **`RT22 = lz1`**, `RT23 = lx1` (and identically **`L21 = lx1`**, **`L22 = lz1`**) |
| `short neg_dz; short dx;` | `+0x28` | `*(unsigned int *)&cur->neg_dz` | `LWC2($2, ...)` (`VXY1`) | `V1 = (-dz, +dx, 0)` (ray perpendicular) |

Because COP2 packs nine 16-bit matrix entries sequentially across five 32-bit registers (`$0 = [m11, m12]`, `$1 = [m13, m21]`, `$2 = [m22, m23]`, `$3 = [m31, m32]`, `$4 = [m33, 0]`), row 1 (`m21, m22`) straddles the high half of `$1` and the low half of `$2`. By storing `lz1` *before* `lx1` in `WallProbe`, one unshifted 32-bit load `m1` written to `$1` and `$2` (and `$9` and `$10`) puts `lx1` into `RT21`/`L21` and `lz1` into `RT22`/`L22`, while the stray copies in `RT13`/`RT23`/`L13`/`L23` multiply against `V0.z = V1.z = 0` and vanish identically.

For each wall edge `CourseWallEdge { unsigned int verts; unsigned int dir; }` — where `verts` packs 16-bit vertex indices `(w0_idx, w1_idx)` into `map->verts` and `dir` packs the Q12 unit **wall normal** `(nx, nz)` — the loop loads `V0 = (nx, nz, 0)`, `RT31_RT32 = (wx0, wz0)` (`$3`), `L11_L12 = (wx0, wz0)` (`$8`), and `L31_L32 = (wx1, wz1)` (`$11`), then fires two zero-shift `MVMVA` instructions per car corner:

```math
v1
rt_mac1: m1 = (lx0 * nx + lz0 * nz) - (wx0 * nx + wz0 * nz)
rt_mac2: m2 = (lx1 * nx + lz1 * nz) - (wx0 * nx + wz0 * nz)
plane_hit: hit_plane = (m1 xor m2) < 0
llm_d1: d1 = (wx0 * (-dz) + wz0 * dx) - (lx1 * (-dz) + lz1 * dx)
llm_d3: d3 = (wx1 * (-dz) + wz1 * dx) - (lx1 * (-dz) + lz1 * dx)
ray_hit: hit_seg = (d1 xor d3) < 0
hit_frac: t = floor(frac(m1 * 4096, m1 - m2))
```

1. **Plane straddle (`GTE_OP_RTV0_SF0 = 0x406012`, `sf=0, mx=RT, v=V0, cv=None`):** Subtracting `MAC3` from `MAC1` and `MAC2` (using trapping `sub`) yields signed distances `m1 = (P0 - W0) · n` and `m2 = (P1 - W0) · n`. Testing `(m1 ^ m2) < 0` detects opposite signs in one XOR instruction (two corners on opposite sides of the infinite wall line).
2. **Segment bounds (`GTE_OP_LLV1_SF0 = 0x42E012`, `sf=0, mx=LLM, v=V1, cv=None`):** Fired unconditionally in the delay shadow of the `m1 ^ m2` check so `MAC1..MAC3` are ready if the branch succeeds. Subtracting `MAC2` yields 2D cross products `d1 = (W0 - P1) × (P1 - P0)` and `d3 = (W1 - P1) × (P1 - P0)`; `(d1 ^ d3) < 0` confirms the wall endpoints `W0` and `W1` straddle the car corner's trajectory.
3. **Q12 hit fraction and normal-to-tangent rotation:** Because `m1` and `m2` have opposite signs, `denom = m1 - m2` is strictly nonzero and `t = ((long long)m1 * 4096) / denom` lies in `[0, 4095]`. Whenever `t < cur->dist`, the routine records `cur->dist = t`, stores `V0` (`edge->dir = (nx, nz)`) back out of COP2 via `GTE_SWC2_RAW(0, cur->hit_x)`, and rotates it 90° clockwise `(hx, hz) -> (hz, -hx)` into the unit **wall tangent** `(tx, tz)`. `car_probe_wall_hits()` copies the earliest corner's `(hit_x, hit_z)` into `car->hit_normal[0..1]`, which `car_slide_along_wall()` (`src/GTMAIN/physics/car_collision.c`) dots directly with `(vx, vz)` to project velocity along the barrier, while positional separation rotates it back `(-hit_normal[1], +hit_normal[0]) = (nx, nz)` to push the car clear of the wall.

Constructed numerical trace (evaluated directly from `intersect_course_walls()` for a 45° wall `W0 = (1000, 500)`, `W1 = (1400, 900)`, Q12 normal `dir = (-2896, +2896)`, and a corner sweeping from `P0 = (1100, 800)` to `P1 = (1300, 600)`, so `dx = 200`, `neg_dz = 200`):

| Stage | COP2 command & inputs | Hardware outputs (`MAC1`, `MAC2`, `MAC3`) | CPU evaluation & result |
| --- | --- | --- | --- |
| `1. Plane test` | `GTE_OP_RTV0_SF0` (`0x406012`), `V0 = (-2896, 2896, 0)` | `(-868800, -2027200, -1448000)` | `m1 = +579200`, `m2 = -579200`; `m1 ^ m2 < 0` (straddles wall), `denom = 1158400` |
| `2. Span test` | `GTE_OP_LLV1_SF0` (`0x42E012`), `V1 = (200, 200, 0)` | `(300000, 380000, 460000)` | `d1 = -80000`, `d3 = +80000`; `d1 ^ d3 < 0` (within wall endpoints) |
| `3. Hit & tangent` | `GTE_SWC2_RAW(0, cur->hit_x)` -> `(hz, -hx)` | `t = floor(579200 * 4096 / 1158400)` | `t = 2048` (`0.5000` midpoint), tangent `(+2896, +2896)` |

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/course/course_sectors.c`, `probe_track_walls()`, `intersect_course_walls()`, `CourseWallEdge`, `WallIntersectCourseMap`, `include/course/wall_probe.h`, `WallProbe`, `src/GTMAIN/physics/car_suspension.c`, `car_probe_wall_hits()`, `SCRATCH_WALL_PROBES`, `src/GTMAIN/physics/car_collision.c`, `car_slide_along_wall()`.

## View-space normal-to-UV reflection mapping and adaptive polygon subdivision

### `car_body_render()` loads view-space orientation into `LLM` so `GTE_LLV0BK`–`GTE_LLV2BK` synthesize glossy reflections directly into `(u, v)`

Gran Turismo's signature real-time metallic car reflections come from running a second additive-or-semi-transparent texture pass over flagged body polygons, generating sphere-map `(u, v)` coordinates entirely on COP2. Both `car_body_render()` (`src/GTOS/cars/car_body_render.c`, linked verbatim into `GTOS` and `GTMAIN`) and its `GTMENU` showroom counterpart `draw_car_body_3d()` (`src/GTMENU/cars/draw_car_3d.c`) follow the same five-step setup after `frustum_cull_points()` accepts the car's bounding box:

1. **Distance-and-dirt sheen attenuation:** Using the 3D octant distance approximation `approx_dist = ax + (ay >> 1) + (az >> 2)` (sorted `ax >= ay >= az`), `fov_scale = cam_cfg[7] << 4`, and the car's cosmetic dirt scalar `env_fade` (`0..4096` Q12, linearly reaching `4096` at `150.0 km` via `draw_car_model()` in `src/GTMAIN/hud/car_model_draw.inc`), `car_body_render()` computes a grayscale sheen brightness `level` capped at `64` (`0x40`) and packs semi-transparent GPU command words `env_rgb3 = level | 0x26000000` (`POLY_FT3` semi-transparent) and `env_rgb4 = level | 0x2E000000` (`POLY_FT4` semi-transparent).
2. **Repurposing `LLM` and `BK` for UV math:** `env_mat` already holds `cam_mat * obj_xf.mat` (the car's 3×3 orientation in view space). `car_body_render()` shifts `env_mat` right by `ctx->env_shift` (`6` in races via `reset_car_render_lighting()`, in `GTOS` previews, and in `GTMENU` showrooms — scaling Q12 unit normals down to `±64` texels), negates row 1 (`matrix_neg_y()`) whenever `ctx->flip_cull == 0` to match screen Y-down orientation, loads `(ctx->gte_off_x, ctx->gte_off_y) = (64, 64)` into GTE Background Color `RBK` (`$13`) and `GBK` (`$14`), and uploads `env_mat` into Light Matrix `LLM` (`$8..$12`).
3. **Per-polygon normal-to-UV execution:** Inside `model_draw_unclipped()` (`src/GTOS/cars/model_draw_unclipped.c`, linked into `GTOS`, `GTMENU`, and `GTMAIN`, with matching logic in `model_draw_clipped()`), every one of the eight primitive passes (`F3`, `F4`, `G3`, `G4`, `FT3`, `FT4`, `GT3`, `GT4`) tests `cur_w0 & env_mask` (`0x10000000` for main viewport cars; `0` in rear-view mirror passes via `draw_mirror_cars()`). When set, `MODEL_ENV_TRI` and `MODEL_ENV_QUAD` unpack three or four 10-bit normal indices (`w1[18:9]`, `w1[28:19]`, `w2[9:0]`, `w2[19:10]`), stream those `SVECTOR` normals into `V0`, `V1`, `V2`, and execute `GTE_LLV0BK()` (`0x4A2012`), `GTE_LLV1BK()` (`0x4AA012`), and `GTE_LLV2BK()` (`0x4B2012`) (`MVMVA` with `sf=1, mx=LLM, cv=BK, lm=0`). Reading `(IR1, IR2)` directly yields `(u, v) = (64, 64) + ((env_mat >> 6) * n) >> 12`, which is stored straight into the semi-transparent overlay packet's `u0..u3` / `v0..v3` bytes against `ctx->env_clut_tp` (e.g., `0x00267FD3` in races, `0x003F7968` in `GTMENU` showrooms).

```math
v1
sheen_q: q = floor(frac((approx_dist >> 8) * 4096, ((fov_scale >> 8) * 2560) >> 8))
sheen_lvl: level = clamp(floor(frac((80 - floor(q * 80 / 4096)) * max(4096 - env_fade, 0), 4096)), 0, 64)
env_u: u_env = RBK + floor(frac(dot(row0(env_mat >> 6), n), 4096))
env_v: v_env = GBK + floor(frac(dot(row1(env_mat >> 6), n), 4096))
ft4_skew: split_quad = (abs(area1 - area2) >= 2048) && (depth < 5)
```

Basis: source
Builds: japan; usa; europe
Proof: `src/GTOS/cars/car_body_render.c`, `car_body_render()`, `src/GTOS/cars/model_draw_unclipped.c`, `model_draw_unclipped()`, `MODEL_ENV_TRI`, `MODEL_ENV_QUAD`, `src/GTOS/cars/model_draw_clipped.c`, `model_draw_clipped()`, `src/GTMENU/cars/draw_car_3d.c`, `draw_car_body_3d()`, `src/GTMAIN/hud/car_model_draw.inc`, `draw_car_model()`, `src/GTMAIN/hud/car_render_lighting.inc`, `reset_car_render_lighting()`, `src/GTMAIN/hud/race_cars_draw.inc`, `draw_race_cars()`, `draw_mirror_cars()`.

### Adaptive scratchpad subdivision eliminates affine texture warping using FT4 trapezoid skew `|area1 - area2| >= 2048` and T-junction filler triangles

Because PlayStation GP0 rasterizes textured polygons with affine (non-perspective-correct) UV interpolation, large close-up textured car panels distort severely unless subdivided. Passes 5 (`FT3`) and 6 (`FT4`) of `model_draw_unclipped()` (mirrored in `model_draw_clipped()`) run an iterative depth-first subdivider entirely inside the 1 KiB PlayStation scratchpad (`SubVert sub_verts[36]` at `+304..+879`, `SubVert *sub_stack[25]` at `+204..+303`, and `signed char sub_idx[8]` at `+196..+203` of `ModelRenderCtx`):

| Parameter | Pass 5: `POLY_FT3` triangles | Pass 6: `POLY_FT4` quads |
| --- | --- | --- |
| Entry trigger (`small` test) | `|opz| >= 800` (single `NCLIP` area) | `|opz1| + |opz2| >= 1568` (sum of 2 `NCLIP` half-areas) |
| Recursion predicate | `|area| >= 1152` (`sub_thresh = 1152`) | `|area1 - area2| >= 2048` (`sub_thresh = 2048`) |
| Max recursion depth (`sub_max_d`) | `5` levels (`stk += 3`, `vp += 3`) | `5` levels (`stk += 4`, `vp += 5`) |
| Midpoints generated per split | 3 edge midpoints (`1 × GTE_RTPT`) | 4 edge midpoints + 1 quad center (`2 × GTE_RTPT`) |
| Crack-prevention seam geometry | Up to 3 thin `POLY_FT3` edge triangles `(va, vm, vb)` emitted whenever `NCLIP != 0` | Up to 4 thin `POLY_FT3` edge triangles `(va, vb, vm)` emitted whenever `NCLIP != 0`, converting GPU opcode via `sub_rgb1 = sub_rgb0 & 0xF7FFFFFF` (clears bit 27: `0x2C/0x2E` -> `0x24/0x26`) |
| Ordering-table splicing | Builds an inline singly linked chain `sub_head -> ... -> sub_tail`, spliced into `sub_ot` once via 3-instruction `LWL_OFF`/`SWL_OFF`/`SWL_OFF` | Identical single-splice chain insertion at loop exit |

Two details make Pass 6 especially effective on 1997 hardware. First, testing `|area1 - area2| >= 2048` across a child quad's two constituent triangles measures **perspective foreshortening directly**: any flat front-facing or orthographic parallelogram satisfies `area1 == area2` (`|area1 - area2| == 0`) and emits a single unsplit `POLY_FT4` with zero affine error, whereas a side panel receding sharply into depth produces a skewed trapezoid with large `|area1 - area2|` and recursively splits only where texture swimming would appear. Second, before recursing into child faces, both passes emit zero-width-in-3D seam-filler `POLY_FT3` triangles along every subdivided edge whenever screen-space `NCLIP != 0` (meaning subpixel rounding moved the projected edge midpoint off the parent's screen edge), closing T-junction cracks against unsubdivided neighbor polygons without needing neighbor adjacency tables.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTOS/cars/car_body_render.c`, `car_body_render()`, `src/GTOS/cars/model_draw_unclipped.c`, `model_draw_unclipped()`, `MODEL_ENV_TRI`, `MODEL_ENV_QUAD`, `src/GTOS/cars/model_draw_clipped.c`, `model_draw_clipped()`, `src/GTMENU/cars/draw_car_3d.c`, `draw_car_body_3d()`, `src/GTMAIN/hud/car_model_draw.inc`, `draw_car_model()`, `src/GTMAIN/hud/car_render_lighting.inc`, `reset_car_render_lighting()`, `src/GTMAIN/hud/race_cars_draw.inc`, `draw_race_cars()`, `draw_mirror_cars()`.

## The 392-byte 13-packet hexagonal lens-flare pipeline

### `draw_course_light_flares` and `draw_object_light_flares` redirect `OFX`/`OFY` to each lamp center and rotate `3547/4096` hexagons through four `RTPT` calls

Night circuits and tunnel lamps in `GTMAIN` emit additive 6-pointed star flares through two hand-written MIPS assembly routines: `draw_course_light_flares` (`src/GTMAIN/render/draw_course_light_flares.s`, 502 lines, called from `draw_course_block()` and `draw_course_block_lod()`) and `draw_object_light_flares` (`src/GTMAIN/render/draw_object_light_flares.s`, 514 lines, called from `draw_course_object_list()`). Each consumes an array of 20-byte flare descriptors:

| Descriptor offset | Size | Contents |
| ---: | ---: | --- |
| `+0..+5` | `6 B` | 3D flare center `(px, py, pz)` (`s16[3]`), loaded into `V0` and `LCM` row 0 |
| `+6..+7` | `2 B` | `u16` base flare radius (extracted via `srl $t4, $t4, 16`) |
| `+8..+15` | `8 B` | 3D lamp facing/cone direction `(dx, dy, dz, pad)` (`s16[4]`), loaded into `V1` |
| `+16..+19` | `4 B` | Base 24-bit RGB color word (`0x00BBGGRR`), ORed with `0x33000000` (`POLY_G3`) and `0x3B000000` (`POLY_G4`) |

Whenever `count != 0`, both routines clear a 20-byte 2D rotation scratch area (`ctx+188..+204`), preserve the live 3D camera GTE registers into `ctx+208..+248` (`H`, `OFX`, `OFY`, `TR`, and `RT11..RT33`), load the local eye vector `ctx+56..+60` into `LCM` row 2 (`$19..$20`), and program `DQA = 2048`, `DQB = 0`. Every visible flare then executes five COP2 stages before restoring `DQA = 2048`, `H`, `OFX`, `OFY`, `TR`, and `RT11..RT23` (`RT31..RT33` are never overwritten by the 2D ring pass):

1. **Center projection and inverse-depth scale (`GTE_RTPS = 0x180001`):** Projects the lamp center `(px, py, pz)` into `SXY2` (saved at `ctx+184`), view-space `(IR1, IR2, IR3)`, and depth-cue scalar `IR0`. Because `DQA = 2048` and `DQB = 0`, COP2's depth-cue hardware computes `IR0 = (2048 * H) / SZ3` — giving the flare's perspective screen scale directly without a CPU division. Any lamp with `FLAG < 0` (`bltz`) is skipped immediately.
2. **Directional cone culling (`GTE_MVMVA_LCM_V1_SF1 = 0x4CE012`):** Loads lamp position into `LCM` row 0 (`$16..$17`) alongside the preloaded local eye in `LCM` row 2 (`$19..$20`) and multiplies `LCM * V1` (`sf=1`), producing `MAC1 = pos · dir` and `MAC3 = eye · dir` in a single COP2 command. Computing `v1 = (MAC3 >> mat_shift) - MAC1` yields `(eye - pos) · dir`, scaled by `5/4` (`v1 + (v1 >> 2)`); lamps facing away from the camera (`blez v1`) are culled.
3. **3D octant distance and viewing-angle lookup:** Sorts `|IR1|, |IR2|, |IR3|` into descending `(a3, a0, v1)`, computes `dist = (a3 + (a0 >> 1) + (v1 >> 2)) * 5 / 4`, shifts both `dist` and `v1` right until `dist <= 32767`, divides `cos_theta = (v1 << 12) / dist` (`div`), and fetches `sin_theta = k_cos_from_sin_q12_table[cos_theta]` (`src/common/math/matrix_to_rot.c`). Notice the neat geometric side effect: because the 2×2 flare rotation matrix is populated as `[[cos_theta, -sin_theta], [sin_theta, cos_theta]]`, every hexagonal star rotates smoothly as the camera's viewing angle relative to the lamp cone changes!
4. **Dual `GTE_DPCS` color grading and `GTE_GPF12` radius scaling:** Two `GTE_DPCS` (`0x780010`) calls fade the base lamp RGB toward black (`FC = 0`): the first at `IR0 = 2048` (`50%`) generates the outer-ring `POLY_G3` inner-vertex color, and the second at `IR0 = 1638` (`~40%`) generates the mid-ring `POLY_G4` color (while outer perimeter vertices are stored as `0x00000000` black so additive blending vanishes smoothly at the halo edge). Meanwhile, `GTE_GPF12` (`0x198003D`) multiplies perspective scale `IR0` by base radius `IR1` (`>> 12`), modulated by `(cos_theta + 4096) / 2` to compute outer radius `R`, inner hex radius `R >> 7` (clamped `>= 1`), and vertical hex half-height `R_y = (R * 3547) >> 12` (`3547 / 4096 = 0.865967`, within `0.0067%` of `√3 / 2 = 0.866025`). The sole structural split between the two routines lives right here: `draw_course_light_flares` shifts `IR0` and radius right by `mat_shift` (`ctx+42`) and computes OT depth `IR3 >> pos_shift` (`ctx+40`, `ot` at `+948`, `pkt` at `+952`), whereas `draw_object_light_flares` applies a signed per-object scale shift from `ctx+864` (`DrawContext::depth = 20 - sh - minShift` set in `draw_course_object_list()`) shifting left or right, and computes OT depth `(IR3 << shift) >> 13` (`ot` at `+924`, `pkt` at `+928`).
5. **Screen-space `OFX`/`OFY` redirection and 4 × `GTE_RTPT` (`0x280030`):** Rather than rotating 12 flare vertices on the CPU, both routines temporarily hijack COP2 into a pure 2D screen-space rotator: `TR = (0, 0, H)`, `H = saved_H` (so perspective scale `H / SZ = H / H = 1.0` exact!), `OFX = sx << 16`, `OFY = sy << 16`, `RT[0..1] = [[cos_theta, -sin_theta, 0], [sin_theta, cos_theta, 0]]`, and `VZ0 = VZ1 = VZ2 = 0`. Four back-to-back `GTE_RTPT` calls transform all 6 outer vertices (`ctx+252..+275`) and 6 inner vertices (`ctx+276..+299`) in triples, scattering `SXY0..SXY2` directly into a pre-chained 392-byte GPU packet block spliced into the world OT with one 3-instruction `lwl`/`swl`/`swl` sequence:

```memory-map
v1
title "392-byte (0x188 B) 13-packet additive hexagonal lens-flare DMA chain (draw_course_light_flares.s)"
region 0x000..0x008 label="Pkt 0: DR_TPAGE (len=1, 0xE1000220: DFE=1, ABR=1 B+F additive)" note="8 B" fill=solid
region 0x008..0x0E0 label="Pkts 1-6: 6 x POLY_G4 inner core-to-mid sectors (len=8, code 0x3B, 36 B each)" note="216 B" fill=light
region 0x0E0..0x188 label="Pkts 7-12: 6 x POLY_G3 mid-to-black outer halo triangles (len=6, code 0x33, 28 B each)" note="168 B" fill=hatch
marker at=0x008 label="Core RGB at +12,+48,+84,+120,+156,+192; center SXY2 at +16..+196"
marker at=0x0E0 label="Mid-ring DPCS(2048) RGB at +228..+368; tail link at +366 (142($t3))"
```

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/render/draw_course_light_flares.s`, `draw_course_light_flares`, `src/GTMAIN/render/draw_object_light_flares.s`, `draw_object_light_flares`, `src/GTMAIN/course/course_block_draw.c`, `draw_course_block()`, `src/GTMAIN/course/course_block_lod_draw.c`, `draw_course_block_lod()`, `src/GTMAIN/course/course_objects_draw.c`, `draw_course_object_list()`, `src/common/math/matrix_to_rot.c`, `k_cos_from_sin_q12_table`.

## Telephoto replay LOD promotion, GTE surface-quad classification, and culling HUD

### `draw_course_blocks()` promotes flare-only `kind == 3` blocks to full geometry when `replay_mode == 1 && H >= 0x183`

Every frame, `draw_course_blocks(CourseCtx *work, unsigned int *table, int drawMode)` (`src/GTMAIN/course/course_blocks_draw.c`) walks the active course block's precomputed visibility list (`blk->vis`), splitting each 16-bit entry into a 2-bit detail tag (`kind = e >> 14`) and 14-bit block index (`e &= 0x3FFF`). After testing each block's 8-corner bounding box (`blk->box[drawMode]`) through `frustum_cull_points()`, it sorts surviving blocks into three 64-entry draw buckets:

| Bucket | Entry condition | Normal viewport (`drawMode == 0`) | Telephoto replay (`replay_mode == 1 && H >= 0x183`) | Rear-view mirror (`drawMode == 1`) |
| --- | --- | --- | --- | --- |
| `list[0][0..n0-1]` | `kind < 3`, `BLOCK_CULL_INSIDE` (`0`) | `draw_course_block(w, blk, 0)` | `draw_course_block(w, blk, 0)` | `draw_course_block(w, blk, 1)` (LOD mesh) |
| `list[1][0..n1-1]` | `kind < 3`, `BLOCK_CULL_CLIPPED` (`1`) | `draw_course_block_clipped(w, blk, 0)` | `draw_course_block_clipped(w, blk, 0)` | `draw_course_block_clipped(w, blk, 1)` |
| `list[2][0..n2-1]` | `kind == 3`, inside or clipped | `draw_course_block_lod(w, blk)` (**flares only**) | **`draw_course_block(w, blk, 0)` (full mesh)** | Skipped entirely (`if (drawMode == 0)`) |

Inside `CourseCtx`, offset `+0x20` (`ctx->frame`) aliases `RenderCtx::dist` (`include/camera/camera_view.h`), the GTE projection distance `H` updated via `camera_set_projection()` (`src/GTMAIN/camera/race_camera.c`). Standard racing cameras hold `H = 214` (`0xD6`, ~60° horizontal FOV on a 320-pixel screen, initialized from `164` in `init_camera()`), while trackside replay cameras (`CAMERA_EVENT_ZOOM` -> `camera_place_zoom()` and `CAMERA_EVENT_FIXED` -> `camera_place_fixed()` in `src/GTMAIN/camera/camera_fixed_presets.c`) dynamically zoom `H` upward as a car recedes along a straight. Once `H` reaches `0x183` (`387`, roughly `1.81×` telephoto magnification over standard chase view), `draw_course_blocks()` stops calling `draw_course_block_lod()` — which renders only `block->main_mesh.flares` (`src/GTMAIN/course/course_block_lod_draw.c`) — and promotes every distant `kind == 3` block to full `draw_course_block(w, list[2][i], 0)` geometry so long-lens replay shots never display floating track lamps against an empty horizon.

The same translation unit (`src/GTMAIN/course/course_blocks_draw.c`) houses two additional non-standard COP2 uses and a live culling HUD:

- **Camera cell-offset rotation via `LLM` (`0x4A6012`):** Immediately after culling all visible blocks, `draw_course_blocks()` copies the camera matrix `w->m` into `LLM` (`$8..$12`), loads the 20-bit cell-local camera remainder `((x - ox) >> 8, (y - oy) >> 8, (z - oz) >> 8)` into `V0`, and fires `GTE_MVMVA(0x4A6012)` (`LLM * V0`, `sf=1, cv=None`), storing `IR1..IR3` into `w->lv[0..2]` for `setup_course_block_matrix()` (`src/GTMAIN/course/course_block_matrix.c`, which itself reuses `RT`, `LLM`, and `LCM` across three chained `MVMVA` calls to compute cell-shifted block translations without 32-bit overflow).
- **Road quad-fan classification via `4 × GTE_OP0` (`0x170000C`):** Inside `interpolate_surface_height()`, whenever a road surface polygon is a quad (`w0 & 0x40000000`), the routine computes its 4-vertex centroid `ctr = (cx, cz, cy)`, loads `(x - cx)` into `RT11` (`$0`) and `(z - cz)` into `RT22` (`$2`), and fires four `GTE_OP0()` (`0x170000C`, outer product `sf=0`, computing `MAC3 = RT11 * IR2 - RT22 * IR1`) against each corner delta `(p0..p3) - ctr`. Testing `MAC3 > 0` sets bits `0..3` of `flags`, whose `switch (flags)` picks the exact triangle `(a, b, ctr)` of the 4-triangle fan containing the wheel's `(x, z)` contact point before linear height interpolation.
- **Live culling telemetry HUD:** Setting byte `+4` (`g_gtmain_dbg_course_stats_flag` in `src/GTMAIN/cars/wheel_icon_tim.c`) nonzero in RAM causes `draw_course_blocks()` to switch to `RACE_FONT_6` and draw `"V:%2d C:%2d L:%2d B:%2d M:%08X"` (`n0` unclipped visible blocks, `n1` clipped blocks, `n2` `kind == 3` LOD blocks, `count` total PVS entries, and `mask`, the ORed 32-bit `blk->flags` object-list bitmask consumed by `draw_course_objects()`) into `g_gtmain_ot_cur_prio2_hud` at `(16, 8)` for the main viewport and `(16, 16)` for the rear-view mirror pass.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMAIN/course/course_blocks_draw.c`, `draw_course_blocks()`, `interpolate_surface_height()`, `src/GTMAIN/course/course_block_lod_draw.c`, `draw_course_block_lod()`, `src/GTMAIN/course/course_block_matrix.c`, `setup_course_block_matrix()`, `src/GTMAIN/camera/race_camera.c`, `camera_set_projection()`, `init_camera()`, `src/GTMAIN/camera/camera_fixed_presets.c`, `camera_place_fixed()`, `camera_place_zoom()`, `src/GTMAIN/cars/wheel_icon_tim.c`, `g_gtmain_dbg_course_stats_flag`, `src/GTMAIN/course/course_objects_draw.c`, `draw_course_objects()`.
