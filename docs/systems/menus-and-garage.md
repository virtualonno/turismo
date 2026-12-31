# Shell menus, dealerships, and the binary HTML UI engine

Gran Turismo divides its user interface across two executables. `GTOS.EXE` owns the title screen, opening movie, Arcade Mode shell, options, replay theater, and Memory Card management; `GTMENU.EXE` drives Gran Turismo (Simulation) Mode (dealerships, garage, tuning shops, license tests, car wash, machine tests, and event entry) on a pre-tokenized binary HTML page engine rendered into interlaced VRAM under a gliding cursor.

## From page filename to hit test and command dispatch

```mermaid
flowchart TD
    ARC["MENU_RAW.ARC (@(#)GT-ARC): entry 0 page names (1,045 JP / 1,043 West) into g_gtmenu_html_name_index + entry 5 compressed HTML archive"]
    TBL["g_gtmenu_html_page_table (651 named rows + terminator): maps page filename to native C screen handler ID"]
    DECOMP["load_menu_resource_by_name() → decompress_archive_entry() into g_gtmenu_html_decomp_buf"]
    PARSE["load_menu_page(): skip 0x10-byte header, walk tokens until 0x00 (bit 7 = 0x80 close; c & 0x7F dispatches 23 tag opcodes + 0x42 text + default 1-byte node)"]
    DOM["DOM tree: singly linked PageNode list + nested PageCell table containers (PAGE_PARSE_IN_CELL = 0x200)"]
    MAP["MAP (0x2F) & AREA (0x05) via parse_tag_map / parse_tag_area: AREA_RECT or AREA_CIRCLE (EU y + 16)"]
    BACK["href prefix BP → set_back_page() (Triangle/Cancel back target, no hotspot)"]
    HOTSPOT["page_widget_type_from_name == 0x38 → append LinkArea into LinkAreaGroup"]
    WIDGET["native widget ID → page_widgets_append() + synthesized LIST_MODE1 / LIST_MODE2 LinkArea"]
    HIT["page_link_hit_test() & link_area_hit(): test g_gtmenu_page_link_rects first, then LinkAreaGroup lists → screen command handler"]

    subgraph CURSOR["Interlaced VRAM Cursor Overlay (no page redraw per VBlank)"]
        direction LR
        NAV["cursor_navigate_dir_gtmenu(): 8-way Q12 vectors k_gtmenu_nav_dir_vectors[10][2]"]
        GLIDE["cursor_update_glide(): (old * 2 + dst) / 3 exponential glide"]
        DRAW["draw_cursor(): GPU_STATUS_ADDR bit 31 field → cursor_restore_bg / cursor_save_bg emit 17 32×1 MoveImage (0x80000000) packets per field (or 1 32×32 non-interlaced)"]
        NAV --> GLIDE --> DRAW
    end

    ARC --> DECOMP --> PARSE
    TBL -.->|"native handler & widget dispatch"| PARSE
    PARSE --> DOM --> HIT
    PARSE --> MAP
    MAP -->|"BP*"| BACK
    MAP -->|"id == 0x38"| HOTSPOT --> HIT
    MAP -->|"widget ID"| WIDGET --> HIT
    HIT <-->|"focus rects & confirm click"| CURSOR
```

1. Filename lookup (`src/GTMENU/ui/menu_resource_archive.c`): `GTMENU` builds two separate name catalogs from `MENU_RAW.ARC`. Directory `+0x10` (entry 0, a newline list of 1,045 JP / 1,043 US and EU page names) indexes `+0x4C` (entry 5, the compressed HTML page archive), while directory `+0x1C` (entry 1, starting with `gt.ins`) indexes `MENU_IMG.ARC`. Calling `load_menu_page("LOADSAVE.HTM")` resolves the page index in entry 0 and decompresses entry 5 into `g_gtmenu_html_decomp_buf`.
2. Dispatch table vs page catalog (`src/GTMENU/pages/page_table_lookup.c`): `g_gtmenu_html_page_table` holds 651 named lookup rows plus one `{0, -1, 0, 0}` terminator (650 distinct case-folded names because `gtf-special-112.htm` repeats). It maps pages that need native C handlers, rather than cataloging all 1,045/1,043 retail page files.
3. Bytecode parse (`src/GTMENU/graphics/flush_menu_frames.c`): `load_menu_page` skips the `0x10`-byte header and walks tokens until `0x00`, dispatching 23 explicit non-text opcode cases (including skip-byte `0x34`) with bit 7 (`0x80`) marking closing tags, inline text `0x42`, and a default 1-byte node path, building a `PageNode` and `PageCell` tree.
4. Hotspots, back links, and native widgets (`src/GTMENU/pages/page_tag_parse.c`): for each `<AREA>` (`0x05`), `parse_tag_area` reads `(opcode, shape, dummy s16, rect/circle coords, href)`. An `href` starting with `"BP"` registers the Triangle/Cancel back page (`set_back_page`) without adding a hotspot; otherwise `page_widget_type_from_name(href)` either appends a normal `LinkArea` (`id == 0x38`) or creates a native widget (`page_widgets_append`) and synthesizes `"LIST_MODE1"` or `"LIST_MODE2"` link areas from widget IDs rather than literal URLs.
5. Hit test and dispatch (`src/GTMENU/pages/page_nodes.c`, `src/GTMENU/pages/page_link_rects.c`): on button press, `page_link_hit_test` checks text anchor rectangles first, then walks `LinkAreaGroup` lists testing `AREA_RECT` box inclusion or `AREA_CIRCLE` squared distance, and hands the matched `href` to the screen's command handler.

## Top-level shell and regional boot flow (`GTOS.EXE`)

`gtos_main_loop` (`src/GTOS/screens/title_screen.c`) runs transitions among the title screen (`title_screen_run`), Arcade Mode (`arcade_mode_run`), Simulation Mode, replay theater (`replay_screen`), and options (`option_screen_run`), launching the next executable through `exec_program` (`src/GTOS/system/stop_system.c`: slot 0 or 2 = `gtmain.exe`, 1 = `gtmenu.exe`, 3 = `gtend.exe`, and 4 = `gtos.exe` in North America and Europe).

On first boot in North America and Europe (`selected_language == 6` / `REGION_MODE == 6` sentinel in `GtosSpuState`), `GTOS` enters `language_select(skip_language)` (`src/GTOS/memcard/auto_load_step_west.c`). North America (`GT_LOCALE_US`) sets `REGION_MODE = 0` and passes `skip_language = 1`, running only the automatic Memory Card load screen (`auto_load_update` / `auto_load_draw`); Europe (`GT_LOCALE_EU`) sets `REGION_MODE = 1` and passes `skip_language = 0`, presenting both auto-load and a 5-language picker (`language_select_update`, cycling 1–5 for English, French, German, Spanish, and Italian).

At the title screen (`src/GTOS/screens/title_screen.c`), Japan waits 15 seconds (`15 * 60` VBlanks) before launching an attract replay (`start_demo`). North America (`30 * 60`) and Europe (`30 * 50`, scaled for 50 Hz PAL) wait 30 seconds, run `start_demo`, and then loop into `play_opening_movie`. Four shared records carry shell state across these screens:

- `MenuList` (`src/GTOS/menu_list.h`, `g_gtos_machine_select_list`): item `count`, active `selected`, `width`/`height`, string pointer `items`, `flags`, and 12-tick slide-animation state (`previous`, `direction` using `MENU_SLIDE_LEFT`/`RIGHT`/`UP`/`DOWN`, `timer`).
- `MenuCommand` (`src/GTOS/menu_command.h`, `g_gtos_menu_cmd`): `command`, `mode`, `selection`, per-player `maker[2]`, `model[2]`, `setting[2]` (Racing / Drift), `gear[2]` (AT / MT), and `course` passed into race launches.
- `TextureSprite` (`include/graphics/texture_sprite.h`): GPU `tpage`, texture handle, and sprite dimensions.
- `Options` (`src/GTOS/screens/options.h`): `view_volume`, `course_map`, `view_position`, `chase_view`, `vibration`, `music`, `effect`, `laps`, `handicap`, and `tire_damage` (Western builds insert two extra bytes before `vibration`).

## Pre-tokenized binary HTML page engine (`GTMENU.EXE`)

Simulation Mode screens (world map `map.htm`, home `home.htm`, memory-card screens `loadsave.htm`/`load.htm`/`save.htm`/`trade.htm`, garage `GARAGE.HTM`/`GARAGE-CAR.HTM`, car wash `WASH.HTM`, machine tests `TEST.HTM`/`TEST-400.HTM`/`TEST-1000.HTM`/`TEST-MAX.HTM`, dealerships `TOYOTA.HTM`..`CHEVROLET.HTM` with `-NEW`, `-NEW2`, `-SPECIAL`, `-USED-BUY`, `-USED-SELL`, tuning shops `NISMO.HTM`, `STI-*`, `RALLIART`, and dialogs such as `"REGURATION.HTM"` in `src/GTMENU/widgets/confirm_dialog.c`) are stored as compiled binary HTML in `MENU_RAW.ARC` entry 5. (Unmatched pre-release comparison discs such as the August 1997 Test Drive demo preserve plaintext indexes, not original plaintext `.htm` source pages.)

### Bytecode parser and DOM (`src/GTMENU/graphics/flush_menu_frames.c`)

`load_menu_page(char *name)` skips the 16-byte header (`p += 0x10`) and loops until `0x00`. Bit 7 (`0x80`) flags closing tags; bits 0–6 (`c & 0x7F`) dispatch 23 explicit non-text opcode cases, inline text `0x42`, and a default 1-byte node path:

| Opcode | Handler | Role |
| ---: | --- | --- |
| `0x01` | `parse_tag_anchor` (`src/GTMENU/pages/page_tag_parse.c`) | `<A>` link anchor (`href`, `name`) |
| `0x05` | `parse_tag_area` (`src/GTMENU/pages/page_tag_parse.c`) | `<AREA>` imagemap hotspot / back-page / widget hook (`RECT` / `CIRCLE`) |
| `0x09`, `0x1B` | `parse_tag_basefont`, `parse_tag_font` | Base and inline font sizing and styling |
| `0x0D` | `parse_tag_body` (`src/GTMENU/pages/page_tags.c`) | `<BODY>` background image (`set_page_background_image`) or 24-bit `bgcolor`, text, and link colors |
| `0x0E`, `0x27`, `0x35` | `parse_tag_br`, `parse_tag_hr`, `parse_tag_paragraph` | Line breaks, horizontal rules, paragraphs |
| `0x17`, `0x1C`, `0x1E` | `parse_tag_div`, `parse_tag_heading`, `parse_tag_frameset` | Block alignment, headings, frameset layout |
| `0x18`, `0x33`, `0x3A`, `0x49` | `parse_tag_dl`, `parse_tag_ol`, `parse_tag_list_item`, `parse_tag_ul` | Definition, ordered, and unordered lists |
| `0x29` | `parse_tag_img` (`src/GTMENU/pages/page_tags.c`) | `<IMG>` sprite/image element with alignment flags (`0x08`..`0x80`) and optional `usemap` tag |
| `0x2F` | `parse_tag_map` | `<MAP>` imagemap group container |
| `0x34` | *(skip-byte case)* | Advances past one opcode payload byte |
| `0x40`, `0x41`, `0x44`, `0x46`, `0x0F` | `parse_tag_table` (`src/GTMENU/pages/page_tags.c`), `parse_tag_td`, `parse_tag_th`, `parse_tag_tr`, `parse_tag_caption` | Tables with `border`, `cellpad`, `cellspace`, up to 20 column/row `dims[20]`, and per-cell `bg_color` |
| `0x42` | `read_page_string` (`src/GTMENU/pages/page_tag_table_parse.c`) -> `append_page_text` | Length-prefixed inline text run |

Parsed elements form a singly linked `PageNode` list (`src/GTMENU/page_node.h`) carrying typed nodes (`PAGE_NODE_TEXT = 0x8000`, `PAGE_NODE_IMAGE = 0x8001`, `PAGE_NODE_TABLE = 0x8004`, `PAGE_NODE_BOX = 0x8005`, `PAGE_NODE_SPACED_BREAK = 0x803D`). Inside a table cell (`PAGE_PARSE_IN_CELL = 0x200`), nodes append to the active `PageCell` (`src/GTMENU/page_table.h`) rather than the top-level document list.

### Clickable link-area parsing and hit testing (`src/GTMENU/pages/page_link_rects.c`, `src/GTMENU/pages/page_tag_parse.c`, `src/GTMENU/pages/page_nodes.c`)

`<MAP>` and `<AREA>` populate `struct LinkAreaGroup` and `struct LinkArea` records (`src/GTMENU/link_area.h`). `parse_tag_area` reads in fixed order without an attribute bitmask: opcode byte, `u8 shape`, dummy `s16`, geometry, and length-prefixed `href`. For `AREA_RECT` (`shape == 1`), it reads four `s16`s `(left, top, right, bottom)` into `coords.s[0..3]`; under `GT_LOCALE_EU`, it adds `+16` to `coords.s[1]` and `coords.s[3]`. For `AREA_CIRCLE` (`shape == 2`), it reads three `s16`s `(cx, cy, radius)` into `coords.s[2]`, `coords.s[3]`, and `coords.s[0]`, and under `GT_LOCALE_EU` also adds `+16` to `coords.s[1]` and `coords.s[3]` (where `coords.s[3]` is `cy`). Any `href` beginning with `"BP"` calls `set_back_page(href)` and returns without creating a hotspot; when `page_widget_type_from_name(href) != 0x38`, `parse_tag_area` registers the native widget and synthesizes `"LIST_MODE1"` (widget IDs 1–10 and 14) or `"LIST_MODE2"` (widget ID 11) link areas.

`page_link_hit_test` (`src/GTMENU/pages/page_nodes.c`) and `link_area_hit` (`src/GTMENU/pages/page_link_rects.c`) test text anchor rectangles (`g_gtmenu_page_link_rects`) first, then walk `LinkAreaGroup` lists (`g_gtmenu_link_group_list`), adding each group's packed `(x | (y << 16))` origin before evaluating axis-aligned box inclusion (`AREA_RECT`) or squared-distance inclusion `dx*dx + dy*dy <= radius*radius` (`AREA_CIRCLE`).

### Cursor navigation, glide, and interlaced VRAM save/restore

`GTMENU` renders static pages into high-resolution interlaced VRAM and moves a floating cursor without redrawing the page each VBlank:

1. Directional scoring (`cursor_navigate_dir_gtmenu` in `src/GTMENU/widgets/cursor_move.c`): maps the 8 D-pad directions to 4.12 fixed-point unit vectors in `k_gtmenu_nav_dir_vectors[10][2]` (4096 cardinal, ±2896 diagonal). For every candidate hotspot outside the cursor's current box, it computes unit vector `(nx, ny)` toward the target center, filters to the forward half-plane (`dot >= 0`), and picks the maximum `score = ((0x1000000 / dist) * (dot^2 >> 12)) >> 12`. If no hotspot lies ahead, it nudges the cursor 16 pixels along `dir`.
2. Exponential glide (`cursor_update_glide`): advances `(g_gtmenu_cursor_cur_x, g_gtmenu_cursor_cur_y)` toward the target each tick via `nx = (oldx * 2 + dstx) / 3` and snaps once integer division stalls.
3. Per-field interlaced background save/restore (`draw_cursor`, `cursor_save_bg`, `cursor_restore_bg`): reads `GPU_STATUS_ADDR` bit 31 (`(status >> 31) ^ 1`) to identify the active even or odd field, keeping separate `saved_x[2]` and `saved_y[2]` per field. In interlaced mode it emits 17 `32×1` VRAM-to-VRAM `MoveImage` (`0x80000000`) GPU packets (`i = 0; i < 34; i += 2`, `y = (y & -2) + i + field`) so only the active field's scanlines are saved and restored; in non-interlaced mode (`field < 0`) it emits one `32×32` `MoveImage`.

## Garage 1-based car ID packing and balance clamp

Inside persistent `GtosSpuState` and Memory Card saves, garage slots store 1-based car IDs (reserving 0 for an empty slot). On `GTMENU` startup (`src/GTMENU/system/main.c`), when `game_day_get() != 0`, `garage_unpack_car_ids` (`src/GTMENU/shop/garage_unpack_ids.c`) decrements every owned garage car's leading `unsigned short` ID so `GTMENU` indexes 0-based runtime tables directly, and `main` immediately clamps stored credits (`credits_set`) to 2,000,000,000 stored units. Because live garage IDs are 0-based while `GTMENU` runs, `save_pack_buf.c` increments car codes in a temporary copy before hashing a Memory Card save, and `main` calls `garage_pack_car_ids` before writing `GtosSpuState` and exiting to `gtos.exe` or `gtmain.exe`.

## 3D showroom turntable and car wash

Dealership previews (`src/GTMENU/shop/carinfo_overlay.c`), garage inspection (`src/GTMENU/cars/car_preview.c`), and the car wash (`carwash_event` in `src/GTMENU/ui/title_timeout.c`) share `GTMENU`'s 3D turntable renderer. `car_preview_draw` (`src/GTMENU/cars/car_preview_draw.c`) stages `ScratchCtx` in Scratchpad RAM at `0x1F800000`, sets the camera frustum at yaw `g_gtmenu_showroom_car_yaw + 2048` and pitch `g_gtmenu_showroom_cam_pitch` (default `-96`), draws `draw_car_body_3d`, `draw_car_wheels_3d`, and `car_shadow_render` using the selected color slot's CLUT and TPage (`g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx]`), then switches to a static camera (`yaw = 0`) and projects a 64-slice semi-transparent Gouraud turntable disc (`i = 64..4096` step 64, radius `2867/4096`, center `#404040` fading to `#000000` with `emit_tpage_prim(ot_disc, 544)`) through inline GTE `LZCS`/`LZCR` normalization and `RTPS` (`c2 0x180001`).

The car wash (`carwash_command`, `carwash_event`) charges 5,000 yen-scale units (50 stored balance units; displayed as 50 Cr in the West), clears car dirt, accelerates turntable spin from 5 to 400 over 225 ticks (`carwash_frames`), triggers `menu_play_sfx(7)` every 22 ticks, and steps `g_gtmenu_carwash_dirt_level` down via `car_preview_set_dirt`.

For `GTMENU`'s ordering-table slices see `src/GTMENU/ot_pool.h`; for dealership purchases, tuning parts, `SettingData`, Memory Card I/O, and naming keyboards see [purchases-and-parts.md](purchases-and-parts.md); for controller polling and auto-repeat see [input-and-controller.md](input-and-controller.md).

Proof: `src/GTOS/screens/title_screen.c` (`gtos_main_loop`), `src/GTOS/memcard/auto_load_step_west.c` (`language_select`), `src/GTMENU/ui/menu_resource_archive.c`, `src/GTMENU/pages/page_table_lookup.c` (`g_gtmenu_html_page_table`), `src/GTMENU/graphics/flush_menu_frames.c` (`load_menu_page`), `src/GTMENU/pages/page_tag_parse.c` (`parse_tag_area`), `src/GTMENU/pages/page_nodes.c` (`page_link_hit_test`), `src/GTMENU/widgets/cursor_move.c` (`cursor_navigate_dir_gtmenu`, `draw_cursor`), `src/GTMENU/shop/garage_unpack_ids.c` (`garage_unpack_car_ids`), `src/GTMENU/cars/car_preview_draw.c` (`car_preview_draw`), `src/GTMENU/ui/title_timeout.c` (`carwash_event`).
