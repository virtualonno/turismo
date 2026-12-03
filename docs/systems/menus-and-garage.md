# Shell Menus, Dealerships, and the Binary HTML UI Engine

**Question answered:** How does `GTMENU` resolve a page filename into parsed binary HTML, convert `<MAP>`/`<AREA>` hotspots and widgets into clickable targets, glide an interlaced cursor over static VRAM without comb artifacts, and drive the 3D showroom turntable?  
**Inputs:** `MENU_RAW.ARC` (entry 0 page names + entry 5 compressed pages; entry 1 image names), `MENU_IMG.ARC`, `GtosSpuState`, and player D-pad/button inputs.  
**Observable result:** Parsed `PageNode`/`PageCell` layouts, active `LinkArea` hit boxes and widgets, interlaced VRAM cursor rendering, and garage/dealership navigation.

Gran Turismo splits its user interface across two standalone executables: `GTOS.EXE` owns the top-level title screen, opening movie, Arcade Mode shell, options, replays, and memory-card management, while `GTMENU.EXE` runs Gran Turismo (Simulation) Mode — dealerships, garage management, tuning shops, license tests, car wash, machine tests, and event entry — on top of a pre-tokenized binary HTML page engine.

## Worked Trace: Page Filename → Hit Test → Command Dispatch

1. **Filename lookup (`src/GTMENU/menu_resource_archive.c`):** `GTMENU` builds two separate name catalogs from `MENU_RAW.ARC`: directory `+0x10` (entry 0, newline list of **`1,045` JP / `1,043` US / `1,043` EU** distinct retail page names) indexes **`+0x4C` (entry 5, the compressed HTML page archive)**, while directory `+0x1C` (entry 1, starting with `gt.ins`) separately indexes `MENU_IMG.ARC`. Calling `load_menu_page("LOADSAVE.HTM")` looks up the page index in entry 0 and decompresses the matching entry from entry 5 into `g_gtmenu_html_decomp_buf`.
2. **Dispatch table vs page catalog (`page_table_lookup.c`):** `g_gtmenu_html_page_table` holds **`651` named lookup rows plus one `{0, -1, 0, 0}` terminator** (`650` distinct case-folded names, as `gtf-special-112.htm` repeats) — a handler dispatch table, not a complete catalog of the `1,045`/`1,043` retail page files.
3. **Token parse (`src/GTMENU/flush_menu_frames.c`):** Skips the `0x10`-byte header and walks tokens until `0x00`, dispatching **23 explicit non-text opcode cases** (including skip-byte `0x34`) with bit 7 (`0x80`) marking closing tags, **plus** inline text `0x42`, **plus** a default 1-byte node path, building a `PageNode` / `PageCell` tree.
4. **Hotspots, back links, and native widgets (`src/GTMENU/page_tag_parse.c`):** For each `<AREA>` (`0x05`), reads `(opcode, shape, dummy s16, rect/circle coords, href)`. An `href` starting with `"BP"` registers the Triangle/Cancel back page (`set_back_page`) rather than a hotspot; otherwise `page_widget_type_from_name(href)` either appends a normal `LinkArea` (`id == 0x38`) or creates a native widget (`page_widgets_append`) and **synthesizes** `"LIST_MODE1"` / `"LIST_MODE2"` link areas in the parser from widget IDs (not literal authored URLs).
5. **Hit test & dispatch (`src/GTMENU/page_nodes.c`, `src/GTMENU/page_link_rects.c`):** On button press, `page_link_hit_test` checks text anchor rectangles first, then walks `LinkAreaGroup` lists testing `AREA_RECT` box inclusion or `AREA_CIRCLE` squared distance, and hands the winning `href` to the screen's command handler.

## Top-Level Shell and Regional Boot Flow (`GTOS.EXE`)

`gtos_main_loop` (`src/GTOS/title_screen.c`) orchestrates transitions between the title screen (`title_screen_run`, `src/GTOS/title_screen.c`), Arcade Mode (`arcade_mode_run`), Simulation Mode, replay theater (`replay_screen`), and options (`option_screen_run`), launching the next executable through `exec_program` (`src/GTOS/stop_system.c`: slot `0`/`2` = `gtmain.exe`, `1` = `gtmenu.exe`, `3` = `gtend.exe`, plus `4` = `gtos.exe` in North America and Europe).

- **Startup Auto-Load and European Language Select (`src/GTOS/language_select_enter.c`, `src/GTOS/language_select_update_eu.c`):** On first boot in North America and Europe (`selected_language == 6` / `REGION_MODE == 6` sentinel in `GtosSpuState`), `GTOS` enters `language_select(skip_language)`:
  - **North America (`VERSION_US`):** Sets `REGION_MODE = 0` and passes `skip_language = 1`, running only the automatic memory-card load screen (`auto_load_update` / `auto_load_draw`).
  - **Europe (`VERSION_EU`):** Sets `REGION_MODE = 1` and passes `skip_language = 0`, presenting both auto-load and a 5-language selector (`language_select_update`, cycling indices `1..5` with D-pad Up/Down for English, French, German, Spanish, and Italian).
- **Title-Screen Attract Timeout (`src/GTOS/title_screen.c`):** Japan runs a 15-second timeout (`15 * 60` VBlanks) before launching an attract demo replay (`start_demo`). North America (`30 * 60`) and Europe (`30 * 50`, scaled for 50 Hz PAL) wait 30 seconds, run `start_demo()`, and then loop into `play_opening_movie()`.
- **Shared Shell Records:**
  - **`MenuList` (`src/GTOS/menu_list.h`, `g_gtos_machine_select_list`):** Holds item `count`, active `selected`, dimensions `width`/`height`, string pointer `items`, state `flags`, and 12-tick directional slide-animation state (`previous`, `direction` using `MENU_SLIDE_LEFT`/`RIGHT`/`UP`/`DOWN`, `timer`).
  - **`MenuCommand` (`src/GTOS/menu_command.h`, `g_gtos_menu_cmd`):** Carries `command`, `mode`, `selection`, per-player `maker[2]`, `model[2]`, `setting[2]` (Racing / Drift), `gear[2]` (AT / MT), and `course` across shell-to-race handoffs.
  - **`TextureSprite` (`include/texture_sprite.h`):** Pairs a GPU `tpage` and texture handle with sprite dimensions.
  - **`Options` (`src/GTOS/options.h`):** Stores `view_volume`, `course_map`, `view_position`, `chase_view`, `vibration`, `music`, `effect`, `laps`, `handicap`, and `tire_damage` (Western builds insert two extra bytes before `vibration`).

## Pre-Tokenized Binary HTML Page Engine (`GTMENU.EXE`)

Simulation Mode screens — world map (`map.htm`), home (`home.htm`), memory-card screens (`loadsave.htm`, `load.htm`, `save.htm`, `trade.htm`), garage (`GARAGE.HTM`, `GARAGE-CAR.HTM`), car wash (`WASH.HTM`), machine tests (`TEST.HTM`, `TEST-400.HTM`, `TEST-1000.HTM`, `TEST-MAX.HTM`), dealerships (`TOYOTA.HTM`..`CHEVROLET.HTM` with `-NEW`, `-NEW2`, `-SPECIAL`, `-USED-BUY`, `-USED-SELL`), manufacturer tuning shops (`NISMO.HTM`, `STI-*`, **`RALLIART`**), and dialogs (`"REGURATION.HTM"` in `src/GTMENU/confirm_dialog.c`) — are stored as compiled binary HTML inside `MENU_RAW.ARC` entry 5 (`1,045` JP / `1,043` US / `1,043` EU distinct retail names; pre-release comparison discs such as the August 1997 Test Drive demo preserve plaintext *indexes*, not original plaintext `.htm` source pages).

### Bytecode Parser and DOM (`src/GTMENU/flush_menu_frames.c`)

`load_menu_page(char *name)` skips the 16-byte page header (`p += 0x10`) and loops until `0x00`. Bit 7 (`0x80`) marks closing tags (`</...>`); bits `0..6` (`c & 0x7F`) dispatch **23 explicit non-text opcode cases** (including skip-byte `0x34`), inline string `0x42`, and a default 1-byte node path for any other tag byte:

| Opcode | Handler | Role |
| ---: | --- | --- |
| `0x01` | `parse_tag_anchor` (`src/GTMENU/page_tag_parse.c`) | `<A>` link anchor (`href`, `name`) |
| `0x05` | `parse_tag_area` (`src/GTMENU/page_tag_parse.c`) | `<AREA>` imagemap hotspot / back-page / widget hook (`RECT` / `CIRCLE`) |
| `0x09`, `0x1B` | `parse_tag_basefont`, `parse_tag_font` | Base and inline font sizing/styling |
| `0x0D` | `parse_tag_body` (`parse_tag_body.c`) | `<BODY>` background image (`set_page_background_image`) or 24-bit `bgcolor` / text / link colors |
| `0x0E`, `0x27`, `0x35` | `parse_tag_br`, `parse_tag_hr`, `parse_tag_paragraph` | Line breaks, horizontal rules, paragraphs |
| `0x17`, `0x1C`, `0x1E` | `parse_tag_div`, `parse_tag_heading`, `parse_tag_frameset` | Block alignment, headings, frameset layout |
| `0x18`, `0x33`, `0x3A`, `0x49` | `parse_tag_dl`, `parse_tag_ol`, `parse_tag_list_item`, `parse_tag_ul` | Definition, ordered, and unordered lists |
| `0x29` | `parse_tag_img` (`src/GTMENU/parse_tag_br.c`) | `<IMG>` sprite/image element with alignment flags (`0x08`..`0x80`) and optional `usemap` tag |
| `0x2F` | `parse_tag_map` | `<MAP>` imagemap group container |
| `0x34` | *(skip-byte case)* | Advances past one opcode payload byte |
| `0x40`, `0x41`, `0x44`, `0x46`, `0x0F` | `parse_tag_table` (`parse_tag_table.c`), `parse_tag_td`, `parse_tag_th`, `parse_tag_tr`, `parse_tag_caption` | Tables with `border`, `cellpad`, `cellspace`, up to 20 column/row `dims[20]`, and per-cell `bg_color` |
| `0x42` | `read_page_string` (`src/GTMENU/page_tag_table_parse.c`) -> `append_page_text` | Length-prefixed inline text run |

Parsed elements form a singly linked `PageNode` list (`src/GTMENU/page_node.h`) carrying typed nodes (`PAGE_NODE_TEXT = 0x8000`, `PAGE_NODE_IMAGE = 0x8001`, `PAGE_NODE_TABLE = 0x8004`, `PAGE_NODE_BOX = 0x8005`, `PAGE_NODE_SPACED_BREAK = 0x803D`). While inside a table cell (`PAGE_PARSE_IN_CELL = 0x200`), parsed nodes append into the active `PageCell` (`src/GTMENU/page_table.h`) rather than the top-level document list.

### Clickable Link-Area Parsing and Hit Testing (`src/GTMENU/page_link_rects.c`, `src/GTMENU/page_tag_parse.c`, `src/GTMENU/page_nodes.c`)

`<MAP>` / `<AREA>` tags populate `struct LinkAreaGroup` and `struct LinkArea` records (`src/GTMENU/link_area.h`):

- **`parse_tag_area` (`src/GTMENU/page_tag_parse.c`):** Reads in fixed order: opcode byte, `u8 shape`, **dummy `s16`**, then geometry, then length-prefixed `href`:
  - `AREA_RECT` (`shape == 1`): reads four `s16`s `(left, top, right, bottom)` into `coords.s[0..3]`. Under `#ifdef VERSION_EU`, shifts both Y coordinates (`coords.s[1] += 16; coords.s[3] += 16;`).
  - `AREA_CIRCLE` (`shape == 2`): reads three `s16`s `(cx, cy, radius)` into **`coords.s[2]`, `coords.s[3]`, `coords.s[0]`**. Under `#ifdef VERSION_EU`, the code adds `+16` to `coords.s[1]` and `coords.s[3]`, where **`coords.s[3]` (`cy`)** is the meaningful centre-Y adjustment (circles have only one Y coordinate).
  - **Back-page hook:** An `href` beginning with `"BP"` registers the Triangle/Cancel destination via `set_back_page(href)` and returns without creating a clickable hotspot.
  - **Parser-synthesized widget bindings:** When `page_widget_type_from_name(href) != 0x38`, `parse_tag_area` registers the native widget and synthesizes `"LIST_MODE1"` (widget IDs `1..10, 14`) or `"LIST_MODE2"` (widget ID `11`) link areas automatically.
- **`page_link_hit_test` (`src/GTMENU/page_nodes.c`) & `link_area_hit` (`src/GTMENU/page_link_rects.c`):** Tests text anchor rectangles (`g_gtmenu_page_link_rects`) first, then walks `LinkAreaGroup` lists (`g_gtmenu_link_group_list`), adding each group's packed `(x | (y << 16))` origin before evaluating axis-aligned box inclusion (`AREA_RECT`) or squared-distance test `dx*dx + dy*dy <= radius*radius` (`AREA_CIRCLE`, comparing against `coords.s[2], coords.s[3], coords.s[0]`).

### Cursor Navigation, Glide, and Interlaced VRAM Save/Restore

`GTMENU` renders its static HTML page into high-resolution interlaced VRAM and moves a floating pointer over it without redrawing the page every VBlank:

1. **Directional Scoring (`cursor_navigate_dir_gtmenu`, `src/GTMENU/cursor_move.c`):** Maps the 8 D-pad directions to 4.12 fixed-point unit vectors in `k_gtmenu_nav_dir_vectors[10][2]` (`4096` cardinal, `±2896` diagonal). For every candidate hotspot outside the cursor's current rectangle, computes unit vector `(nx, ny)` toward the target's center, filters to the forward half-plane (`dot >= 0`), and picks the maximum `score = ((0x1000000 / dist) * (dot^2 >> 12)) >> 12`. If no hotspot lies ahead, nudges the cursor 16 pixels along `dir`.
2. **Exponential Glide (`cursor_update_glide`, `src/GTMENU/cursor_move.c`):** Steps `(g_gtmenu_cursor_cur_x, g_gtmenu_cursor_cur_y)` toward `(g_gtmenu_cursor_target_x, g_gtmenu_cursor_target_y)` each tick via `nx = (oldx * 2 + dstx) / 3` and snaps once integer division stalls.
3. **Per-Field Interlaced Background Save/Restore (`draw_cursor`, `cursor_save_bg`, `cursor_restore_bg`):**
   - Reads bit 31 of `GPU_STATUS_ADDR` (`(status >> 31) ^ 1`) to identify the active even/odd interlaced field, keeping separate `saved_x[2]` and `saved_y[2]` coordinates per field.
   - Emits **17 individual `32×1` VRAM-to-VRAM `MoveImage` (`0x80000000`) GPU packets** (`i = 0; i < 34; i += 2`, `y = (y & -2) + i + field`) directly into the ordering table so only the active field's scanlines are saved and restored (in non-interlaced mode `field < 0`, emits a single `32×32` `MoveImage`).

## Garage 1-Based Car ID Packing and Balance Clamp (`src/GTMENU/garage_unpack_ids.c`, `src/GTMENU/main.c`)

Inside persistent `GtosSpuState` and Memory Card saves, garage slots store **1-based** car IDs (reserving `0` for an empty slot). In `src/GTMENU/main.c:41-60`:

- On entry (when `game_day_get() != 0`), `garage_unpack_car_ids()` (`src/GTMENU/garage_unpack_ids.c`) decrements every owned garage car's leading `unsigned short` ID so `GTMENU` indexes 0-based runtime tables directly. Immediately after that call, **`main.c:45-53`** clamps the stored balance to `2,000,000,000` units (`credits_set`).
- Because the live garage array is 0-based while `GTMENU` runs, copying the in-memory car list straight to a save without re-packing would shift every car's identity by `-1` (which is why `save_pack_buf.c` increments car codes in a temporary copy before computing the save EDC, and `main.c:60` calls `garage_pack_car_ids()` before saving `GtosSpuState` and exiting to `gtos.exe` or `gtmain.exe`).

## 3D Showroom Car Turntable and Car Wash (`src/GTMENU/car_preview.c`, `car_preview_draw.c`, `carwash_draw.c`)

Dealership car previews (`src/GTMENU/carinfo_overlay.c`), garage inspection, and the car wash (`carwash_event` in `carwash_draw.c`) share `GTMENU`'s real-time 3D turntable renderer:

- **Scratchpad 3D Context & Procedural Turntable (`car_preview_draw`, `src/GTMENU/car_preview_draw.c`):** Places its active `ScratchCtx` data in Scratchpad RAM at `0x1F800000`. Builds the camera frustum at yaw `g_gtmenu_showroom_car_yaw + 2048` and pitch `g_gtmenu_showroom_cam_pitch` (default `-96`), draws `draw_car_body_3d`, `draw_car_wheels_3d`, and `car_shadow_render` using the selected color slot's CLUT/TPage (`g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx]`), then sets up a static camera (`yaw = 0`) and projects a **64-slice semi-transparent Gouraud circular turntable disc** (`i = 64..4096` in steps of 64, radius `2867/4096`, center `#404040` fading to `#000000` with `emit_tpage_prim(ot_disc, 544)`) via inline GTE `LZCS`/`LZCR` normalization and `RTPS` (`c2 0x180001`).
- **Car Wash (`carwash_command`, `carwash_event`):** Charges `5,000` yen-scale units (`50` stored balance units; printed as `50` Cr in US/EU), clears car dirt, accelerates turntable spin from `5` to `400` for `carwash_frames = 225` ticks, plays `menu_play_sfx(7)` every 22 ticks, and linearly steps `g_gtmenu_carwash_dirt_level` downward via `car_preview_set_dirt`.

## Related Pages

- `GTMENU` ordering tables: [`OtPool`](../../src/GTMENU/ot_pool.h) splits two GPU ordering tables into matching priority slices linked by `OtNode`.
- Dealership purchases, tuning parts, `SettingData`, Memory Card I/O, and on-screen keyboards: [purchases-and-parts.md](purchases-and-parts.md).
- Controller polling, actuators, and auto-repeat: [input-and-controller.md](input-and-controller.md).
