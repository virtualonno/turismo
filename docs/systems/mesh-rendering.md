# 3D Mesh Rendering and Environment Mapping

**Question answered:** How does `GTMAIN` turn a track sector's visibility list and active cars into GTE-transformed PlayStation GPU packets linked into the ordering table?  
**Inputs:** `COURSE.DAT` visibility lists and meshes, `CAR.DAT` body/wheel/shadow geometry, camera matrices, and 1 KiB Scratchpad data (`0x1F800000`).  
**Observable result:** Double-buffered ordering-table packet chains (`g_gtmain_race_ot_buf_0`/`1` and `g_gtmain_race_prim_pool_0`/`1`) built on the CPU and later traversed by the PlayStation GPU via `DrawOTag`.

Rather than calling Sony's `LIBGTE` C wrappers or post-processing with `DMPSX`, Polyphony drives the PlayStation Geometry Transformation Engine (COP2) directly from GNU C 2.7.2 via reconstruction hardware-operation headers (`include/gte_inline.h`, `include/psx_hw.h`, `include/gt_render.h`, `include/gt_mesh_render.h`) and two handwritten `.s` lens-flare renderers (`src/GTMAIN/draw_course_light_flares.s`, `src/GTMAIN/draw_object_light_flares.s`), staging per-tick scratch **data** (never executable code) in the 1 KiB Scratchpad RAM at `0x1F800000`.

## Worked Trace: Course Visibility Entry → Ordering-Table Packet

Following one road block inside `draw_course_blocks` (`src/GTMAIN/course_blocks_draw.c:150-196, 264ff`):

1. **Read visibility entry:** From `g_gtmain_track_nodes_ptr->block[g_gtmain_active_vis_block_idx]`, read a 16-bit entry `e` from `blk->vis`.
2. **Separate kind and index:** `kind = e >> 14` (2-bit draw class) and `index = e & 0x3FFF` (14-bit block index).
3. **Accumulate object mask before culling:** OR the block's object-visibility bits into the 32-bit trackside object mask **before** testing whether the block's bounding box survives frustum culling.
4. **Frustum reject / clip classification (`frustum_cull_points`, `src/GTMAIN/frustum_cull_points.c`):** Transform the 8 corners of `CourseBox` (`box[0]` for main view, `box[1]` for mirror). Nonzero low-word AND bits (`r & 0x1F`) trivially reject the block; zero high-word OR bits (`(r >> 16) & 0x3F == 0`) route to the unclipped list (`list[0]`), nonzero OR bits route to the clipped list (`list[1]`), and distant `kind == 3` blocks route to `list[2]` — each bucket bounded to **64 entries**.
5. **Dispatch per-polygon packet emission:**
   - `list[0]` -> `draw_course_block` (`src/GTMAIN/course_block_draw.c`).
   - `list[1]` -> `draw_course_block_clipped` (`src/GTMAIN/course_block_draw_clipped.c`), performing 3D camera-space backface culling (`CLIP_BACKFACE_TEST`) and near/frustum polygon clipping (`clip_poly_*`).
   - `list[2]` (`kind == 3` distant blocks) -> ordinarily calls `draw_course_block_lod` (`src/GTMAIN/course_block_lod_draw.c`, emitting light flares only), **except** under telephoto replay zoom (`replay_mode == 1 && H >= 0x183`), where `draw_course_blocks` promotes `list[2]` to full `draw_course_block` geometry.
6. **Splice packet into OT (`GT_ADD_PRIM` / `ADD_PRIM`, `include/gt_render.h:9ff`):** The CPU builds each GPU packet in `g_gtmain_race_prim_pool_*` and splices it into an ordering-table slot using three unaligned left-word instructions (`lwl` / `swl` at byte offset `+2` with `(unsigned int)pkt << 8`). Because PlayStation OT tags pack a 24-bit next pointer in bytes `+0..+2` and the packet's word-count length byte in byte `+3`, operating at `+2` links the 24-bit pointer while preserving the upper length byte undisturbed for the GPU's subsequent OT traversal.

## Frame Architecture, Ordering Tables, and Double Buffering

- **Display state (`DispState g_gtmain_disp_state`, `include/disp_state.h`):** Manages paired `DISPENV`/`DRAWENV` descriptors (`disp[2]`, `draw[2]`), `front`/`back` buffer indices, display-mask state (`disp_mask`), and VSync wait policy (`vsync`). `video_flip_alias` (`src/GTMAIN/video_reset.c`) swaps buffers and applies environments; `video_draw_ot_alias` (`src/GTMAIN/video_draw_ot.c`) submits either the front or back ordering table for GPU DMA traversal (distinct from CPU packet building).
- **Regional video mode table (`k_gtmain_video_mode_table`, `src/GTMAIN/gtmain_post_font_data.c`):** Japan carries 7 modes; North America and Europe expand the table to 8 entries by inserting a `640×256` PAL mode at index 5 (shifting `640×480` interlaced from index 5 to index 6).
- **Double-buffered OT and primitive pools (`init_race_buffers`, `src/GTMAIN/race_buffers.c`; `init_race_display`, `src/GTMAIN/race_display.c`):**
  - Two `0x20C8`-word (`33,568` B each) ordering-table buffers (`g_gtmain_race_ot_buf_0`, `g_gtmain_race_ot_buf_1`) partitioned across five prioritized `OtNode` layers:
    - `g_gtmain_ot_node_prio1_overlay` (priority `1`, length `1`) and `g_gtmain_ot_node_prio2_hud` (priority `2`, length `2`) — front HUD/overlays
    - `g_gtmain_ot_node_prio4_mirror` (priority `4`, length `0x1062` = `4,194`) — rear-view mirror 3D pass (`g_gtmain_ot_cur_prio4_mirror`)
    - `g_gtmain_ot_node_prio5_world` (priority `5`, length `0x1060` = `4,192`) — main 3D race viewport (`g_gtmain_ot_cur_prio5_world`, 4,096 depth slots plus margins)
    - `g_gtmain_ot_node_prio6_bg` (priority `6`, length `2`) — skybox/backdrop (`g_gtmain_ot_cur_prio6_bg`)
  - Two `0x20000`-byte (`128 KiB` each) primitive packet buffers (`g_gtmain_race_prim_pool_0`, `g_gtmain_race_prim_pool_1`), allocated linearly through bump pointer `g_gtmain_prim_alloc_ptr`.
- **4-entry `LIBGPU:SYS` queue (`src/lib/gpu/sys.c`):** Fourteen of fifteen retail executables link a custom `LIBGPU:SYS` compiled with `GPU_QUE_SIZE = 4` (`384` B `_que[4]` instead of Sony's stock `64`-entry `6,144` B queue), freeing `5,760` B of RAM per executable ([../findings.md](../findings.md#custom-4-entry-libgpusys-queue-and-split-gtend-library-version)).

## Viewport Pass Order, Frustum Culling, and Dynamic Shift Scaling

`draw_race_viewport` (`src/GTMAIN/rear_view_mirror_draw.c`) stages its scratch render data at `0x1F800000`:

1. Loads camera frustum (`set_camera`, `camera_set_frustum` in `src/GTMAIN/camera_frustum.c`, using GTE `LZCS`/`LZCR` to compute `scale_log2 = 31 - lz`) and programs GTE `H` (`$26`), `OFX` (`$24`), and `OFY` (`$25`).
2. Draws the sky (`draw_sky`), course blocks (`draw_course_blocks`), trackside objects (`draw_course_objects`), race cars (`draw_race_cars`), smoke particles (`draw_smoke_particles`), split-screen HUD/scissor area if applicable, and — when in forward bumper view with mirror enabled — the rear-view mirror (`draw_rear_view_mirror`, `src/GTMAIN/rear_view_mirror_draw.c`, rendering a `110×32` flipped-Z viewport into `g_gtmain_ot_cur_prio4_mirror` via `draw_sky_backdrop`, `draw_course_blocks(..., 1)`, and `draw_mirror_cars`).

### GTE-Accelerated Frustum Culling (`frustum_cull_points`, `src/GTMAIN/frustum_cull_points.c`)

Polyphony loads the four side frustum plane normals into the GTE's **Light Matrix** (`$8..$12`) and **Color Matrix** (`$16..$20`):
- Each corner transforms via `GTE_RTPS` (`c2 0x180001`), multiplies against the Light Matrix (`GTE_LLIR`, `c2 0x4be012`) for left/right plane signs and against the Color Matrix (`GTE_LCV1`, `c2 0x4ce012`) for top/bottom plane signs (`include/gte_inline.h`), alongside near-Z comparison (`z < near_z`) and GTE `FLAG` sign overflow.
- Returns a packed 32-bit clip word: low bits (`r & 0x1F`) = AND of all corner outcodes (nonzero culls); high bits (`(r >> 16) & 0x3F`) = OR of all corner outcodes plus bit 5 for GTE `FLAG` overflow (`0` takes the unclipped path, nonzero takes the clipped path).

### Dynamic Fixed-Point World Scaling (`LZCS` / `LZCR`)

Because tracks span 32-bit world coordinates while the GTE takes signed 16-bit `SVECTOR` inputs, every renderer (`draw_course_blocks`, `draw_course_objects`, `car_body_render`, `wheel_mesh_render`, `render_shadow_mesh`, `draw_smoke_particles`) ORs `|dx| | |dy| | |dz|`, feeds the result into GTE `LZCS` (`mtc2 $30`), reads `LZCR` (`mfc2 $31`), and derives power-of-two downshifts (`pos_shift` and `mat_shift`) so camera-relative translations and model-view matrices stay within GTE register precision without overflow.

## Trackside Props, Packed Geometry, Mipmapping, and Adaptive Subdivision

- **32 visibility-masked prop buckets + 1 unconditional bucket (`draw_course_objects`, `src/GTMAIN/course_objects_draw.c`):** Iterates `g_gtmain_course_data_ptr->objects[0..31]` gated by the 32-bit visibility mask accumulated by `draw_course_blocks`, plus a 33rd bucket `objects[32]` that bypasses the visibility mask (while still going through normal frustum/LOD/mesh rendering), selecting LODs via `gtmain_select_lod` and dispatching to `draw_scene_mesh` (`src/GTMAIN/scene_mesh_draw.c`, 10-bit vertex indices `0x3FF << 3`) or `draw_scene_mesh_clipped` (`src/GTMAIN/scene_mesh_draw_clipped.c`), followed by billboards (`draw_billboard_polys`, `draw_course_billboards`) and light flares (`draw_object_light_flares`, `src/GTMAIN/draw_object_light_flares.s`).
- **Telemetry counter:** Setting retail debug flag `g_gtmain_dbg_course_stats_flag` draws `"V:%2d C:%2d L:%2d B:%2d M:%08X"` (visible, clipped, LOD, total visibility-list blocks, and 32-bit object mask).
- **Bit-packed vertex and normal indices:** Car and course-block descriptors pack three 9-bit vertex indices (scaled by 8 bytes per `SVECTOR` in `src/GTOS/model_draw_unclipped.c` and `src/GTMAIN/course_block_draw.c`) and 10-bit normal indices (`0x1FF8` masked byte offsets) into 32-bit words.
- **Screen-area mipmap switching (`TexEntry` in `src/GTMAIN/course_block_draw_clipped.c`):** For textured track quads, sums `|opz1| + |opz2|` (twice the projected quad area from GTE `NCLIP`) against `te->area_thresh` to select `te->hi[0..2]` vs `te->lo[0..2]` UVs/CLUT/TPAGE.
- **Adaptive quad subdivision:** Whenever a textured quad exceeds GPU coordinate span (`> 1023` px wide or `> 511` px tall) or projected area reaches `>= 1568`, an inline stack-based subdivision loop (`subdiv_stk[25]`, `subdiv_v[38]`, `subdiv_max_depth = 5`, `subdiv_thresh = 2048`) runs using Scratchpad data to curb affine texture warp.

## Car LOD Selection, Environment Mapping, Wheels, and Shadows

`draw_race_cars` (`src/GTMAIN/race_cars_draw.c:43-85`) iterates linearly across the **`CarSlot` slot array** (`g_gtmain_car_slots`), inserting each active car into the camera-distance linked list `g_gtmain_car_render_sort_head` via `sort_car_by_camera_distance` (`src/GTMAIN/car_camera_sort.c`) as it goes, and immediately invoking `draw_car_model` (`src/GTMAIN/car_model_draw.c`) for every non-bumper-camera car — it does **not** traverse the sorted list to submit every car body (the audio mixer `update_all_car_audio` *does* traverse `g_gtmain_car_render_sort_head` to prioritize closer cars). In `draw_mirror_cars` (`src/GTMAIN/mirror_cars_draw.c`), mirror cars are capped at distance `<= 0x95FFFF` and forced to `mode = 2`.

- **Ghost-car flicker guard (`draw_race_cars`):** Cars with `car->driver == 3` (ghost/replay cars) alternate visibility on odd/even ticks via `g_gtmain_race_display_frame`; North America and Europe also suppress rendering during countdown (`g_gtmain_us_countdown_secs` / `g_gtmain_eu_countdown_secs`) or when `g_gtmain_ghost_visibility_flag != 0`.
- **Overlapped CPU/GTE LOD selector (`gtmain_select_lod` / `select_lod`, `src/GTMAIN/gtmain_select_lod.c:6-52`):** Starts an unchecked MIPS divide via `MIPS_DIV_START(0x01000000, fov_scale >> 4)` (`include/psx_hw.h`) overlapped with `GTE_SQR0` (`c2 0xa00428`, squaring `(pos[0..2] >> 14)` in `IR1..IR3`), reads `MIPS_MFLO(scale)`, computes `sum = ((MAC1 + MAC2 + MAC3) * scale) >> 12`, and walks `ModelLodTable` returning the first entry whose threshold is **strictly greater** than `sum` (`sum < *dist_p`), or `-1` to cull.
- **Car body and real-time reflection mapping (`car_body_render`, `src/GTOS/car_body_render.c`; `model_draw_unclipped`, `src/GTOS/model_draw_unclipped.c`; `model_draw_clipped`, `src/GTOS/model_draw_clipped.c`):**
  - Selects LOD via `select_lod` (overridden by `force_lod`: `1 -> LOD 0`, `2 -> LOD 2` for mirrors), computes a distance-and-tunnel faded reflection intensity (`level` clamped to `[0, 64]`, packed into `env_rgb3 = level | 0x26000000` and `env_rgb4 = level | 0x2E000000`), and loads the view-space orientation matrix (`ms->env_mat`) into the GTE Light Matrix (`$8..$12`) with texture offsets in `$13`/`$14`.
  - Inside `model_draw_unclipped` and `model_draw_clipped`, each vertex normal multiplies through the Light Matrix via `GTE_LLV0BK`–`GTE_LLV2BK` (`c2 0x4a2012`, `c2 0x4aa012`, `c2 0x4b2012` in `include/gte_inline.h`); the resulting `IR1`/`IR2` coordinates (`mfc2 $9`, `mfc2 $10`) become the semi-transparent reflection polygon's `(u, v)` texture coordinates.
  - Supports dynamic brake/tail-light palette swapping via `car_emit_clut_swap` (`draw_car_model` lines 111–114) and three color/livery offset modes (`location + 0 / +256 / +512`).
- **Four-wheel LOD & steering (`draw_car_model` + `wheel_mesh_render`, `src/GTOS/wheel_mesh_render.c`):**
  - Computes FOV-normalized octagonal distance `x = (max + mid/2 + min/4) * 12 / info->scale` and selects one of **five** wheel mesh detail levels (`k_wheel_lod_mesh_table[0..4]`) across cutoffs `0x40000`, `0x80000`, `0x100000`, `0x200000` (culled above `0x3FFFFF`).
  - Builds each corner's orientation from front steering `-in->steer` (`0` on rear wheels), camber/toe heading `in->heading[0..1]`, ±90° left/right flip (`±1024`), and spin `in->visual.angles[i].angle`, then renders via `wheel_mesh_render`.
- **Under-car shadow (`render_shadow_mesh`, `src/GTMAIN/render_shadow_mesh.c`):** Drawn only for the two highest body LODs (`(unsigned int)result < 2`) using `in->farPlacement` (ground-projected pose), frustum-culled and clipped through `clip_poly_flat`.

## Hexagonal Additive Light Flares, Tire Smoke, and Skybox

- **6-sided additive Gouraud headlight/lamp flares (`draw_course_light_flares`, `src/GTMAIN/draw_course_light_flares.s`; `draw_object_light_flares`, `src/GTMAIN/draw_object_light_flares.s`):**
  - Executed at the tail of every course block (`mesh->n_extra2`) and course object (`mesh->count66`) for 20-byte directional lamp descriptors, written in GNU `as` `c2` coprocessor assembly.
  - Projects the lamp position with `RTPS` (`c2 0x180001`), tests its facing vector against view direction via `LCV1` (`c2 0x4ce012`, culling back-facing lamps with `blez`), scales angular intensity via `k_gtmain_cos_from_sin_q12_table`, and depth-cues core brightness via `DPCS` (`c2 0x780010`) and `GPF12` (`c2 0x198003d`).
  - Hijacks GTE `OFX`/`OFY` to the lamp's projected screen center and runs four `RTPT` (`c2 0x280030`) calls over 12 hexagonal vertices constructed with `3547/4096 ≈ √3/2` (60° symmetry) to emit a **13-packet, 392-byte linked chain** per flare (`1 DR_TPAGE 0xE1000220` additive blend + `6 POLY_G4 0x3B` halo quads + `6 POLY_G3 0x33` core fan triangles).
- **128-slot bitmask smoke particle system (`src/GTMAIN/smoke_particles_update.c`, `smoke_particle_alloc.c`, `smoke_particles_draw.c`):**
  - Active particles are tracked in a 4-word (`128`-bit) bitmask `g_gtmain_flare_alloc_bitmap[4]` indexing 32-byte records in `g_gtmain_flare_pool`.
  - `update_smoke_particles` rises each puff by `+0x444` per race tick, expands its radius (`phase += step`), and fades `remaining -= decrement` until `< 0`.
  - `draw_smoke_particles` skips particles beyond `0x3FFFFF` octagonal distance, loads the particle radius into GTE `DQA` (`ctc2 dqa, $27`) before `RTPS` so the GTE computes perspective screen size in `MAC0` (`size = MAC0 >> (shift + 8)`, culled if `>= 256`), and emits semi-transparent textured quads (`code = 0x2E`) into the 4,096-entry OT.
- **Two-pass skybox (`src/GTMAIN/sky_draw_mesh.c`, `src/GTMAIN/sky_model.h`, `src/GTMAIN/load_sky.c`):**
  - `@(#)GT-SKY` (`SkyModel`) stores two sky/ground `fill_colors[2]`, shared `SVECTOR` vertices (12-bit offsets `0xFFF << 3`), and two pre-built GPU packet streams (`lists[2]`) covering all 8 polygon types (`F3..GT4`).
  - `draw_sky_backdrop` clips the screen rectangle against the projected horizon line in 2D (`clip_box_plane_2d`) across 16 corner-mask cases, filling sky and ground with flat triangles/quads in OT slot `ot + 1`.
  - `draw_sky_mesh` transforms sky dome/horizon geometry with zero translation (`gte_set_translation(ctx, 0)`), writing screen coordinates straight into pre-built packet templates (`pkt = q + 8`) or falling back to `clip_poly_flat`/`g`/`ft`/`gt` on near-plane clip.

## Real-Time Anti-Aliased Kanji and Menu Glyph Cache

Menu strings and Japanese Shift-JIS text use an on-demand VRAM glyph cache (`src/GTMAIN/glyph_cache_init.c`, `glyph_cache_kanji.c`, `glyph_cache_lookup.c`, `glyph_cache_flush.c`, `kanji_enable.c`, `glyph_cache_draw_kanji_us.c`):
- **Radix-bit binary trie lookup (`glyph_cache_lookup`, `src/GTMAIN/glyph_cache_lookup.c`):** Looks up 16-bit character codes by branching on successive bits (`key & bit; bit <<= 1`) of `GlyphNode` entries, allocating `16×16`-aligned tile coordinates on cache miss.
- **On-the-fly 4bpp anti-aliased Kanji downsampling (`glyph_rasterize_4bpp`, `src/GTOS/glyph_rasterize_4bpp.c`):** On a miss, `glyph_cache_draw_kanji` fetches the PlayStation BIOS's 1-bit `15×15` ROM bitmap via `Krom2RawAdd2(code)` (with JIS-to-SJIS conversion in `jis_to_sjis`, `src/GTMAIN/glyph_cache_kanji.c`). `glyph_rasterize_4bpp` filters each 4-bit horizontal nibble through the 16-entry `k_kanji_nibble_aa_lut` (`k_gtmain_kanji_nibble_aa_lut` in `src/GTMAIN/gtmain_post_font_data.c`) and blends consecutive scanlines with a 3-of-4 phase filter (`phase = 2, 1, 0, 3`, saturating `16 -> 15`) to produce `12×12` 4bpp anti-aliased glyphs (6 bytes/row).
- **Batched VRAM upload (`glyph_cache_flush`, `src/GTMAIN/glyph_cache_flush.c`):** Syncs the GPU (`DrawSync(0)`), uploads the dirty RAM atlas into VRAM (`kanji_cache_rect = {0x180, 0x80, 0x40, 0x80}`), and resets the cache tree; `glyph_cache_draw_kanji` emits `12×12` `POLY_FT4` quads (`0x2C`, with `u + 12`, `v + 12`) straight into the ordering table.

*Boundary:* This page covers the matched GTE/GPU mesh, effect, skybox, and glyph rendering pipelines across `GTMAIN` and shared `GTOS` units. Entry and header layouts for `COURSE.DAT` and `CAR.DAT` live in [../formats.md](../formats.md).
