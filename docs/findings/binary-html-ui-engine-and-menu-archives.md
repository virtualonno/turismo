---
schema: monograph.findings.v1
slug: binary-html-ui-engine-and-menu-archives
title: Binary-HTML UI engine, directional navigation, and menu archives
kind: mechanics
status: evidenced
basis: [source, build-diff, retail-media]
builds: [japan, usa, europe]
order: 90
---

# Binary-HTML UI engine, directional navigation, and menu archives

Gran Turismo's entire Simulation Mode interface (`GTMENU.EXE`) is an embedded PlayStation web browser executing pre-tokenized binary HTML documents (`MENU_RAW.ARC` entry 5, indexed by entry 0's newline list of `1,045` Japanese / `1,043` Western page names) over a `640×480` NTSC (`640×512` PAL) interlaced framebuffer. At page load, `load_menu_page()` (`src/GTMENU/graphics/flush_menu_frames.c`) skips a 16-byte header and interprets 23 explicit non-text HTML opcodes (with bit 7 marking closing tags), an inline text opcode (`0x42`), and single-byte formatting tags into a heap-allocated `PageNode` / `PageCell` DOM, binding `<MAP>`/`<AREA>` hotspots to both screen links and native C widgets while `g_gtmenu_html_page_table` dispatches `651` named screen rows (`650` unique case-folded names because `gtf-special-112.htm` repeats).

Direct inspection of the matched `GTMENU` and CD-archive sources surfaces four concrete architectural mechanisms and five shipped defects: directional navigation (`cursor_navigate_dir_gtmenu()`) ranks `<AREA>` rectangles across an 8-way Q12 keypad cone by `cos²(theta) / dist` (`((0x1000000 / dist) * ((dot * dot) >> 12)) >> 12`) and eases the pointer via `(old * 2 + dst) / 3` with an explicit stall-snap; interlaced cursor rendering preserves the single shared 640-wide framebuffer through `17 × 32×1` field-aligned VRAM-to-VRAM `MoveImage` (`0x80000000`) packets (`340` B per save, `680` B per field cycle) spliced in reverse LIFO ordering-table order; Western `MENU_IMG.ARC` expands `4.84×` (`25.07 MB -> 121.24 MB`) by nesting six `1,043`-member language sub-archives inside an outer 6-entry `@(#)GT-ARC`; and `archive_read_header()` (`src/common/cd/archive_read_header.c`) copies the full TOC size from its 2,048-byte stack buffer *before* checking `size <= 2048`, over-reading **`11,744` bytes** past `sector[2048]` (`11,264` B = `11.00 KiB` past the end of 2 MiB RAM, wrapping into `0x80000000..0x80002BFF`) in Japan and **`10,484` bytes** past `sector[2048]` on every Western inner-archive open.

All opcodes, table anomalies, fixed-point traces, GPU packet layouts, and regional archive sizes below are code-read from the matched sources in `src/GTMENU/` and `src/common/cd/` across Japan (`SCPS-10045`), North America (`SCUS-94194`), and Europe (`SCES-00984`).

## Summary of findings

| Subsystem | Proven behavior | Scope |
| --- | --- | --- |
| Binary-HTML bytecode VM | `load_menu_page()` skips `0x10` B and decodes 23 explicit tag opcodes (`c & 0x7F`, bit 7 = close), inline string `0x42` (1-or-2 B big-endian varint length), and default 1-byte tags into `PageNode`/`PageCell` lists. | All builds |
| 651-row dispatch table & parser defects | `g_gtmenu_html_page_table[652]` duplicates `gtf-special-112.htm` (rows 32/33), assigns `id = 87` to all three `CHEVROLET-{NEW,NEW2,SPECIAL}.HTM` rows, calls `gtmenu_strcasecmp(name, NULL)` on misses, omits sentinel checks in `page_id_to_subkind()`/`page_id_to_maker_id()`, and `parse_tag_anchor()` calls `heap_free()` on stack arrays `b1`/`b2`. | All builds |
| 4.12 directional `<AREA>` cone navigation | `cursor_navigate_dir_gtmenu()` scores candidate centers in `[-90°, +90°]` via `((0x1000000 / dist) * ((dot * dot) >> 12)) >> 12`; `cursor_snap_nearest_rect()` uses octant norm; `cursor_update_glide()` eases `(old * 2 + dst) / 3` with an explicit stall-snap. | All builds |
| Interlaced 17-packet `MoveImage` cursor | `draw_cursor()` reads `GPU_STATUS_ADDR` bit 31 (`^ 1`) and links sprite -> save -> widgets -> restore in LIFO OT order; `cursor_save_bg()`/`cursor_restore_bg()` emit `1 × 32×32` (`20` B) progressive or `17 × 32×1` (`340` B, spanning 34 lines) per interlace field via 3-instruction `LWL_OFF`/`SWL_OFF` splices. | All builds |
| Nested 6-language `MENU_IMG.ARC` | Flat `flags = 0x8001` (`1,148` entries, `25,069,888` B) in JP vs. 2-level nested `flags = 0x0001` (`count = 6`, `88` B outer TOC) wrapping six `1,043`-entry inner archives (`121,237,504` B US / `121,239,552` B EU; index `0` US, `1..5` EU). | JP vs. US, EU |
| 11 KiB RAM-end wraparound bug | Self-allocating `archive_read_header()` runs `crt_memcpy(buf, sec, size)` before `if (size <= 2048)`: JP (`13,792` B) over-reads `11,744` B past `sector[2048]` (`11,264` B past `0x80200000` into `0x80000000..0x80002BFF`); West inner (`12,532` B) over-reads `10,484` B before `cd_read_sync()` overwrites `[2048..size)`. | All builds (confirmed at runtime) |

## Binary-HTML bytecode VM and 651-row page dispatch

### `load_menu_page()` compiles tokenized HTML streams into a `PageNode` DOM and maps `<AREA>` tags onto hotspots or native C widgets

At startup (`gtmenu_load_resources()` in `src/GTMENU/ui/menu_resources.c` for JP/EU; `gtmenu_load_files()` in `src/GTMENU/cd/load_files.c` for US), `GTMENU` loads `MENU_RAW.ARC` wholly into RAM and extracts six sub-resources via `init_menu_resource_archive()`, `menu_img_open()`, and `menu_seq_init()`:

| `MENU_RAW.ARC` entry | Header offset | Consumer routine | Contents |
| ---: | ---: | --- | --- |
| `0` | `+0x10` | `init_menu_resource_archive()` | Newline-delimited HTML page-name index (`1,045` JP / `1,043` US and EU names; capacity `1,200` pointers in `MenuResourceNames`) |
| `1` | `+0x1C` | `menu_img_open()` | Newline-delimited `MENU_IMG.ARC` member index (starting with `gt.ins`; capacity `1,200`) |
| `2` | `+0x28` | `menu_seq_init()` | Menu BGM sequence-name list (capacity `30` pointers in `g_gtmenu_seq_name_index`) |
| `3` | `+0x34` | `menu_seq_init()` | Embedded `@(#)GT-ARC` of menu sequence payloads (`menu_seq_find()`) |
| `4` | `+0x40` | `used_car_table_bind()` | 60-cycle deterministic used-car dealership inventory |
| `5` | `+0x4C` | `init_menu_resource_archive()` | Embedded `@(#)GT-ARC` of compressed binary-HTML pages (`load_menu_resource_by_name()` decompresses into `g_gtmenu_html_decomp_buf`) |

When navigating to a screen, `load_menu_page(char *page_name)` (`src/GTMENU/graphics/flush_menu_frames.c`) drains two video frames (`flush_menu_frames()`), tears down existing widgets, hit rects, anchors, link groups, and DOM nodes, decompresses the page via `load_menu_resource_by_name()`, advances `p += 0x10` past the 16-byte page header, and interprets bytes until a `0x00` terminator. Each opcode byte encodes an open/close flag in bit 7 (`0x80`) and a 7-bit tag identifier in bits `6..0` (`c & 0x7F`):

```bitfield
v1
word bits=16 endian=big title="Binary-HTML tag opcode byte (left) and 1-or-2 B read_length() varint header (right)"
field name="close" bits=15..15 role=flag fill=solid
field name="7-bit tag ID (0x01..0x4A)" bits=8..14 role=enum fill=light
field name="ext" bits=7..7 role=flag fill=hatch
field name="len[6:0] (or hi 7 bits of 15b len)" bits=0..6 role=u8 fill=white
```

The interpreter switch covers **23 explicit non-text tag handlers** (`PAGE_TAG_ANCHOR = 0x01`, `AREA = 0x05`, `BASEFONT = 0x09`, `BODY = 0x0D`, `BR = 0x0E`, `CAPTION = 0x0F`, `DIV = 0x17`, `DL = 0x18`, `FONT = 0x1B`, `HEADING = 0x1C`, `FRAMESET = 0x1E`, `HR = 0x27`, `IMG = 0x29`, `MAP = 0x2F`, `OL = 0x33`, `SKIP_BYTE = 0x34`, `PARAGRAPH = 0x35`, `LIST_ITEM = 0x3A`, `TABLE = 0x40`, `TD = 0x41`, `TH = 0x44`, `TR = 0x46`, `UL = 0x49`), **1 inline text case** (`PAGE_TAG_TEXT = 0x42`, reading a length-prefixed string via `read_page_string()` into a 4,096-byte stack buffer `buf[4096]`), and a **default 1-byte tag path** (`append_page_tag_node()`, handling styling tags such as `BOLD = 0x07`, `CENTER = 0x10`, `H1..H6 = 0x1F..0x24`, `ITALIC = 0x28`, `STRONG = 0x3D`, `UNDERLINE = 0x48`, and `VAR = 0x4A` defined in `src/GTMENU/page_node.h`).

Interactive buttons and native scrolling lists both enter through `<MAP>` (`0x2F`, calling `add_link_area_group()` in `src/GTMENU/pages/page_tag_table_parse.c`) and `<AREA>` (`0x05`, `parse_tag_area()` in `src/GTMENU/pages/page_tag_parse.c`):

```bytefield
v1
bytes 12 endian=little title="Compiled <AREA> (0x05) AREA_RECT stream record (src/GTMENU/pages/page_tag_parse.c)"
field name="op=0x05" offset=0 size=1 value="AREA" fill=solid
field name="shape" offset=1 size=1 value="1=RECT, 2=CIRC" fill=light
field name="dummy" offset=2 size=2 value="s16" fill=hatch
field name="x0 (or r)" offset=4 size=2 value="s16" fill=white
field name="y0 (or cx)" offset=6 size=2 value="s16 (+16 EU)" fill=white
field name="x1 (or cy)" offset=8 size=2 value="s16" fill=white
field name="y1" offset=10 size=2 value="s16 (+16 EU)" fill=white
```

For `AREA_CIRCLE` (`shape == 2`), `parse_tag_area()` reads three 16-bit values into `(coords.s[2], coords.s[3], coords.s[0])` = `(cx, cy, radius)`, matching `link_area_hit()` (`src/GTMENU/pages/page_link_rects.c`), which tests `radius * radius >= dx * dx + dy * dy`; `AREA_POLY` (`shape == 3`) is an unimplemented break stub. On European builds (`GT_LOCALE_EU`), `AREA_ADJUST_PAL_Y` adds `+16` (`PAL_Y_OFFSET`) to both `coords.s[1]` and `coords.s[3]` so 480-line NTSC hotspot coordinates center inside the 512-line PAL framebuffer. After decoding the trailing `href` string, `parse_tag_area()` branches three ways:

1. **`"BP*"` back-page shortcut:** Any `href` beginning with `'B'`, `'P'` registers the Triangle/Cancel back destination via `set_back_page(href)` and emits no hotspot.
2. **Standard hyperlink (`id == 0x38`):** When `page_widget_type_from_name(href)` (`src/GTMENU/pages/page_init.c`) returns `0x38` (no native widget match), `append_link_area(href, shape, &coords)` appends a regular clickable area. (On Western US builds with `g_gtmenu_lang_unit_mode == 0`, an `href` beginning with `"cc"` other than `"cchdegn"` returns `56 = 0x38` early.)
3. **Native widget instantiation:** Any other widget ID calls `page_widgets_append(id, rect)` (`rect = { x0, y0, x1 - x0, y1 - y0 }`), and dealership/parts lists (`id ∈ {1..10, 14}`) synthesize a `"LIST_MODE1"` link area while garage lists (`id == 11`, `PAGE_WIDGET_GARAGE`) synthesize `"LIST_MODE2"`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMENU/graphics/flush_menu_frames.c`, `load_menu_page()`, `src/GTMENU/page_node.h`, `src/GTMENU/pages/page_tag_parse.c`, `parse_tag_area()`, `src/GTMENU/pages/page_tag_table_parse.c`, `parse_tag_map()`, `read_page_string()`, `src/GTMENU/pages/page_link_rects.c`, `link_area_hit()`, `src/GTMENU/pages/page_init.c`, `page_widget_type_from_name()`, `page_build_hit_rects()`.

### `g_gtmenu_html_page_table` and the page parser ship four concrete lookup and memory defects

Mapping HTML filenames onto native C screen handlers via `g_gtmenu_html_page_table[652]` (`src/GTMENU/pages/page_table_lookup.c`, 651 named `{ name, id, a, b }` rows plus one `{ 0, -1, 0, 0 }` sentinel) reveals four verifiable bugs preserved in all three retail builds:

1. **Duplicate `gtf-special-112.htm` shadow row:** Row 32 is `{ "gtf-special-112.htm", 32, 56, 0 }` and row 33 is `{ "gtf-special-112.htm", 32, 0, 0 }`. Because `page_resolve_name()`, `page_id_to_name()`, `page_id_to_subkind()`, and `page_id_to_maker_id()` all scan linearly from index `0` and return the first match, row 33 is completely unreachable — leaving `650` unique case-folded names across the `651` named rows.
2. **Triple-aliased `CHEVROLET` page ID (`87`):** Rows 86–89 assign `id = 87` to all three of `"CHEVROLET-NEW.HTM"`, `"CHEVROLET-NEW2.HTM"`, and `"CHEVROLET-SPECIAL.HTM"`, leaving `CARINFO_PAGE_CHEVROLET_NEW2 = 88` and `CARINFO_PAGE_CHEVROLET_SPECIAL = 89` absent from the table. Consequently, calling `page_open_carinfo(87)` from Chevrolet's special-model showroom always hits `case CARINFO_PAGE_CHEVROLET_NEW:` and opens `"CHEVROLET-NEW-INFO.HTM"` instead of `"CHEVROLET-SPECIAL.HTM"`.
3. **Null-pointer `gtmenu_strcasecmp()` and unterminated `page_id_to_subkind()` / `page_id_to_maker_id()` scans:** Inside `page_resolve_name()`, `while (p != 0)` refreshes `p = g_gtmenu_html_page_table[i].name;` *inside* the loop body before passing `p` to `gtmenu_strcasecmp(name, p)` (`src/GTMENU/system/gtmenu_strcasecmp.c`, which dereferences `*str2++` with no null check). Any filename not in the table reaches row 651 (`p = 0`) and compares against physical address `0x00000000` before exiting with `res = 0`. Worse, `page_resolve_name()` also checks `g_gtmenu_nameentry_page_name` and `"used_confirm.htm"` twice, then unconditionally calls `page_id_to_subkind(res)` and `page_id_to_maker_id(res)` — both written as `for (i = 0; ; i++)` with **zero sentinel check** (unlike `page_id_to_name()`, which checks `id >= 0`). For `res = 0` or any hardcoded special page ID (`655` `"TITLE.HTM"`, `656` `"GAMEMODE.HTM"`, `657` `NAMEENTRY`, `658` confirm dialogs), both loops walk past the end of `g_gtmenu_html_page_table` into subsequent `.data` until an 8-byte-strided halfword happens to equal `res`.
4. **Latent stack-pointer `heap_free()` in `parse_tag_anchor()`:** Inside `src/GTMENU/pages/page_tag_parse.c`, `parse_tag_anchor()` declares stack buffers `char b1[64]; char b2[64];`, populates them with `read_page_string()`, calls `append_page_anchor(doc, 0, b1, b2)`, and then calls **`heap_free(b1); heap_free(b2);`**. Because `GTMENU` links `src/common/memory/heap_free.c` — which unconditionally treats `((HeapBlock *)ptr) - 1` as a doubly linked heap header and clears bit 0 of `blk->flag` while walking `blk->prev` and `blk->next` — executing an opening `<A>` (`0x01`) tag would immediately corrupt the stack and crash. Retail Simulation Mode pages avoid the defect solely because every interactive link uses `<MAP>`/`<AREA>` rather than `<A>`.

Basis: source, build-diff
Builds: japan; usa; europe
Proof: `src/GTMENU/graphics/flush_menu_frames.c`, `load_menu_page()`, `src/GTMENU/page_node.h`, `src/GTMENU/pages/page_table_lookup.c`, `g_gtmenu_html_page_table`, `page_resolve_name()`, `page_id_to_name()`, `page_id_to_subkind()`, `page_id_to_maker_id()`, `page_open_carinfo()`, `src/GTMENU/pages/page_tag_parse.c`, `parse_tag_anchor()`, `parse_tag_area()`, `src/GTMENU/pages/page_tag_table_parse.c`, `parse_tag_map()`, `read_page_string()`, `src/GTMENU/pages/page_link_rects.c`, `link_area_hit()`, `src/GTMENU/pages/page_init.c`, `page_widget_type_from_name()`, `page_build_hit_rects()`, `src/GTMENU/system/gtmenu_strcasecmp.c`, `src/common/memory/heap_free.c`.

## 4.12 fixed-point directional `<AREA>` cone navigation and exponential cursor glide

### `cursor_navigate_dir_gtmenu()` scores targets by `cos²(theta) / dist`, while `cursor_update_glide()` snaps out of integer division stalls

Unlike console menus organized into rigid row/column grids, Simulation Mode screens place arbitrary `<AREA>` rectangles anywhere across a `640×480` bitmap (`page_build_hit_rects()` collects up to `50` 8-byte `NavRect` boxes inside `NavRectList`, `src/GTMENU/nav_rect.h`). Navigating them with a D-pad or shoulder buttons passes through three routines in `src/GTMENU/widgets/cursor_rects.c` and `src/GTMENU/widgets/cursor_move.c`:

1. **9-way keypad direction encoding (`pad_buttons_to_dir9()`):** Combines the 4 D-pad bits (`0x10` Up, `0x40` Down, `0x80` Left, `0x20` Right) through `k_gtmenu_dpad_to_dir_table[16]` into numeric-keypad directions `1..9` (`5` = neutral). If D-pad resolves to neutral `5`, a second lookup `k_gtmenu_shoulder_to_dir_table[16]` maps single shoulder taps directly onto diagonals (`L1 = 7` NW, `L2 = 1` SW, `R1 = 9` NE, `R2 = 3` SE).
2. **Q12 directional cone scoring (`cursor_navigate_dir_gtmenu()`):** Indexes `k_gtmenu_nav_dir_vectors[10][2]`, whose cardinals hold `±4096` and diagonals hold `±2896` (`2896 / 4096 = 0.707031 ≈ 1 / √2 = 0.707107`). For every `NavRect` that does *not* currently enclose `(cur_x, cur_y)` (tested via unsigned underflow `(unsigned)(cur_x - rx) >= (unsigned)rw || (unsigned)(cur_y - ry) >= (unsigned)rh`), it computes the vector `(dx, dy)` to the rect's center, exact truncating Euclidean distance `dist = fixed_sqrt(dx * dx + dy * dy, 0)` (`src/GTOS/math/fixed_sqrt.c`), Q12 unit direction `(nx, ny) = ((dx << 12) / dist, (dy << 12) / dist)`, and cosine `dot = ((dx_dir * nx) >> 12) + ((dy_dir * ny) >> 12)`. Candidates behind the input (`dot < 0`) are discarded; forward candidates square `dot` inside a single-iteration loop (`for (j = 1; j < 2; j++) dot = (dot * dot) >> 12;`, revealing a configurable cone-exponent loop left at `p = 2`) and maximize:

```math
v1
cone_score: score = floor(frac(floor(frac(0x1000000, dist)) * floor(frac(dot * dot, 4096)), 4096))
snap_octant: d_oct = abs(dx) + abs(dy) - floor(frac(min(abs(dx), abs(dy)), 2))
glide_step: x_next = floor(frac(2 * x_old + x_dst, 3))
```

If any candidate achieves `score > 0`, `cursor_move_to_rect(best_idx)` sets `g_gtmenu_cursor_gliding = 1` and targets the winning rectangle's center. If no rectangle lies in the forward hemisphere (`res < 0`), the cursor enters free-nudge mode, stepping `(dir[0] * 16) >> 12`, `(dir[1] * 16) >> 12` (`±16` px cardinals, `+11` / `-12` px diagonals due to arithmetic right shift of `±46,336`). By contrast, `cursor_snap_nearest_rect(x, y)` — used when initializing or restoring cursor focus — avoids `fixed_sqrt()` and picks the minimum 2D octant norm `dx + dy - (min >> 1)` under initial cap `0x10000`.

Constructed numerical trace (evaluated directly from `cursor_navigate_dir_gtmenu(6)` pressing Right `dir = (+4096, 0)` from cursor `(160, 200)` against three candidate `<AREA>` centers):

| Candidate `<AREA>` | Center `(x, y)` | `(dx, dy)` | Angle off Right | `dist` (`fixed_sqrt`) | `dot` (Q12) | `(dot * dot) >> 12` | `0x1000000 / dist` | Final `score` | Selection |
| --- | --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| Target A (closer, angled) | `(240, 240)` | `(+80, +40)` | `26.57°` | `89` | `3,681` | `3,308` | `188,508` | `152,242` | Runner-up |
| **Target B (23.6% farther, aligned)** | `(270, 205)` | `(+110, +5)` | `2.60°` | `110` | `4,096` | `4,096` | `152,520` | **`152,520`** | **Winner** |
| Target C (diagonal) | `(260, 290)` | `(+100, +90)` | `41.99°` | `134` | `3,056` | `2,280` | `125,203` | `69,693` | Rejected |

Because `cos²(26.57°) ≈ 0.808` penalizes off-axis offset strongly, aligned Target B beats closer Target A despite being 21 pixels farther away.

3. **Exponential glide and directional stall-snap (`cursor_update_glide()`):** While `g_gtmenu_cursor_gliding != 0`, `send_pad_event()` (`src/GTMENU/pages/page_cursor_draw.c`) locks out further D-pad navigation until `(cur_x, cur_y)` arrives at `(target_x, target_y)`, advancing each tick by `nx = (oldx * 2 + dstx) / 3`. Because C integer division truncates toward zero, moving in the positive direction stalls 2 pixels short (`(2 * 128 + 130) / 3 = 386 / 3 = 128 == oldx`). `cursor_update_glide()` explicitly detects `if (oldx == nx) cur_x = dstx;` (and identically for `y`), snapping straight onto the target. Moving in the negative direction never stalls because truncation toward zero moves *toward* the smaller coordinate:

- **Rightward glide (`100 -> 130`, 9 frames with stall-snap):** `100 -> 110 -> 116 -> 120 -> 123 -> 125 -> 126 -> 127 -> 128 ->` **stall (`nx = 128`) -> snap `130`**.
- **Leftward glide (`130 -> 100`, 8 frames, no stall):** `130 -> 120 -> 113 -> 108 -> 105 -> 103 -> 102 -> 101 -> 100`.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMENU/widgets/cursor_move.c`, `cursor_navigate_dir_gtmenu()`, `k_gtmenu_nav_dir_vectors`, `cursor_snap_nearest_rect()`, `cursor_update_glide()`, `cursor_move_to_rect()`, `cursor_hit_test_rects()`, `src/GTMENU/widgets/cursor_rects.c`, `pad_buttons_to_dir9()`, `k_gtmenu_dpad_to_dir_table`, `k_gtmenu_shoulder_to_dir_table`, `src/GTMENU/widgets/cursor_snap.c`, `cursor_snap_to_rect()`, `src/GTMENU/nav_rect.h`, `src/GTOS/math/fixed_sqrt.c`, `fixed_sqrt()`.

## Interlaced 17-packet `MoveImage` cursor backing store and LIFO OT splicing

### `cursor_save_bg()` and `cursor_restore_bg()` emit 17 field-aligned `32×1` VRAM blits spanning 34 scanlines to avoid interlaced cursor smears

PlayStation VRAM is `1,024 × 512` 16-bit pixels (`1 MiB`). Because `GTMENU`'s high-resolution interlaced display (`640×480` NTSC / `640×512` PAL) occupies the entire left `640`-pixel width of VRAM, no second full-screen back buffer exists for double buffering; off-screen columns `640..1023` hold background TIM textures, Kanji glyph caches, icon atlases, and CLUTs (`init_menu_config()` in `src/GTMENU/ui/menu_resource_archive.c`). Redrawing an entire 640×480 MDEC/TIM screen every field to erase a moving `32×32` cursor sprite is impossible, so `GTMENU` saves and restores the framebuffer pixels beneath the cursor inside VRAM using `DrMovePrim` GP0 VRAM-to-VRAM `MoveImage` (`0x80000000`) commands (`src/GTMENU/pages/page_nodes.c`).

Every frame, `menu_dispatch_frame()` (`src/GTMENU/ui/menu_pad_ctrl.c`) invokes `draw_cursor(ot, x, y, visible, 1)` (`src/GTMENU/pages/page_cursor_draw.c`), which reads `GPU_STATUS_ADDR` (`0x1F801814`) bit 31 and flips it (`field = ((*(volatile unsigned int *)GPU_STATUS_ADDR) >> 31) ^ 1`) to target the currently non-displayed interlace field (`0` even vs. `1` odd), tracking independent `saved_x[2]` / `saved_y[2]` coordinates per field. Because PlayStation ordering-table entries execute **LIFO** (the last packet spliced into `ot` sits at the head and executes first on the GPU), `draw_cursor()` links its four operations in strict reverse execution order:

```mermaid
flowchart LR
    subgraph CPU["CPU LIFO splice order into ot (draw_cursor)"]
        direction LR
        C1["1. draw_pulsing_sprite(x, y)"] --> C2["2. cursor_save_bg (17 x 32x1)"]
        C2 --> C3["3. page_widgets_draw + bg tiles"]
        C3 --> C4["4. cursor_restore_bg (17 x 32x1)"]
    end
    subgraph GPU["PlayStation GPU GP0 execution order (head -> tail)"]
        direction LR
        G1["1. Restore old field bg (erase)"] --> G2["2. Draw widgets & bg tiles"]
        G2 --> G3["3. Save clean new field bg"]
        G3 --> G4["4. Draw pulsing cursor sprite"]
    end
    CPU -.->|"LIFO head-insertion reverses order"| GPU
```

Inside `cursor_save_bg()` and `cursor_restore_bg()` (`src/GTMENU/pages/page_nodes.c`), progressive mode (`field < 0`) emits a single 20-byte `DrMovePrim` copying a `32×32` rectangle, whereas interlaced mode (`field ∈ {0, 1}`) loops `for (i = 0; i < 34; i += 2)`, emitting **17** `DrMovePrim` packets (`17 × 20 = 340` B per save or restore, **`680` B** combined per field):

```bytefield
v1
bytes 20 endian=little title="20-byte DrMovePrim GP0 MoveImage packet (src/GTMENU/gtmenu_internal.h, page_nodes.c)"
field name="ot_link (24b via LWL/SWL +2)" offset=0 size=3 value="next_prim" fill=hatch
field name="len" offset=3 size=1 value="4" fill=solid
field name="GP0 code" offset=4 size=4 value="0x80000000" fill=solid
field name="src x0" offset=8 size=2 value="x / bak_x" fill=light
field name="src y0" offset=10 size=2 value="(y&-2)+i+f" fill=light
field name="dst x1" offset=12 size=2 value="bak_x / x" fill=white
field name="dst y1" offset=14 size=2 value="bak_y+i+f" fill=white
field name="w" offset=16 size=2 value="32" fill=white
field name="h" offset=18 size=2 value="1 (or 32)" fill=white
```

Two hardware-level subtleties govern those 17 packets:

1. **Why 17 scanlines (`i = 0..32` step `2`) instead of 16:** A `32`-pixel-tall cursor placed at an *odd* screen row `y = 2k + 1` spans rows `[2k + 1 .. 2k + 32]` — covering `16` odd rows (`2k + 1 .. 2k + 31`) and **`17` even-aligned stride slots** when starting from `y & -2 = 2k` (`2k, 2k + 2, ..., 2k + 32`, whose last row `2k + 32` is the bottom line of the sprite!). Stopping at `i < 32` (`16` packets) would miss row `2k + 32` whenever `y` is odd and leave a permanent 1-scanline horizontal smear on the even field. Stepping `i = 0..32` (`17` scanlines per field = `34` interlaced rows total) covers every possible odd or even `y` without branching.
2. **Zero-mask 3-instruction `LWL_OFF` / `SWL_OFF` OT splicing:** Rather than reading, masking `& 0x00FFFFFF`, ORing `(len << 24)`, and storing 32-bit tags, every `DrMovePrim` links into `ot` with three MIPS unaligned-word instructions (`sh = (unsigned int)p << 8; LWL_OFF(prev, ot, 2); SWL_OFF(sh, ot, 2); SWL_OFF(prev, p, 2);`) targeting byte offset `+2` of each little-endian tag word, swapping bytes `0..2` cleanly while leaving the packet length byte (`p->len = 4`) at byte `3` intact.

Basis: source
Builds: japan; usa; europe
Proof: `src/GTMENU/pages/page_nodes.c`, `cursor_save_bg()`, `cursor_restore_bg()`, `src/GTMENU/pages/page_cursor_draw.c`, `draw_cursor()`, `store_cursor_pos()`, `src/GTMENU/ui/menu_pad_ctrl.c`, `menu_dispatch_frame()`, `src/GTMENU/gtmenu_internal.h`, `DrMovePrim`, `CursorBackupTex`, `include/graphics/gt_render.h`, `LWL_OFF`, `SWL_OFF`.

## Nested 6-language `MENU_IMG.ARC` and the 11 KiB RAM-end wraparound bug

### Western discs nest six `1,043`-member language archives inside `MENU_IMG.ARC`, expanding it `4.84×`

Every Simulation Mode backdrop (`.bs0` MDEC stills), TIM texture (`.slt`), and system icon sheet (`system.tim`) lives inside `MENU_IMG.ARC`, indexed by `MENU_RAW.ARC` entry 1 (`src/GTMENU/ui/menu_img_open.c`). Comparing `menu_img_open()` under Japan vs. `GT_LOCALE_WEST` alongside the retail disc headers shows how Polyphony localized all Western releases onto one binary format:

| Property | Japan (`SCPS-10045`) | North America (`SCUS-94194`) | Europe (`SCES-00984`) |
| --- | --- | --- | --- |
| Retail disc file size | `25,069,888` B (`23.91 MiB`) | `121,237,504` B (`115.62 MiB`) | `121,239,552` B (`115.62 MiB`) |
| Container structure | Single flat `@(#)GT-ARC` | 2-level nested `@(#)GT-ARC` (`6` inner archives) | 2-level nested `@(#)GT-ARC` (`6` inner archives) |
| Outer header `flags` / `count` / TOC size | `0x8001` (`ARCHIVE_COMPRESSED`) / `1,148` / `13,792` B (`0x35E0`) | `0x0001` (uncompressed) / `6` / `88` B (`0x58`) | `0x0001` (uncompressed) / `6` / `88` B (`0x58`) |
| Selected inner `flags` / `count` / TOC size | — (flat) | `0x8001` / `1,043` / `12,532` B (`0x30F4`) | `0x8001` / `1,043` / `12,532` B (`0x30F4`) |
| Active language index passed to `menu_img_open()` | None (0 parameters) | `index = 0` (`REGION_MODE = 0` fixed in `gtos_main_loop()`) | `index ∈ {1..5}` (EN, FR, DE, ES, IT from `g_gtmenu_lang_unit_mode`) |

Under `GT_LOCALE_WEST`, `menu_img_open(int index)` first reads the 88-byte outer TOC via `archive_read_header("menu_img.arc", &lba, 0, 0)`, stores the outer heap pointer in `image_archive.header` (never freeing those 88 bytes), converts the selected sub-archive's byte offset into CD-ROM sectors via `g_gtmenu_img_arc_base_lba = (arc->entries[index].offset >> 11) + lba`, and invokes `archive_read_header(0, &g_gtmenu_img_arc_base_lba, 0, 0)` — exploiting a `GT_LOCALE_WEST`-only `if (path != 0)` guard inside `archive_read_header()` (`src/common/cd/archive_read_header.c`) that reuses `*out_lba` directly without calling `cd_find_file()`. Subsequent `menu_img_load(name)` calls pass `g_gtmenu_img_arc_base_lba` and the inner TOC pointer into `archive_read_entry()` (`src/common/cd/archive_read_entry.c`), which checks `header->flags & ARCHIVE_COMPRESSED` (`0x8000`) to stream compressed assets via `cd_read_lz_stream(dst, (base_sector * 2048) + offset, comp_size, size)`.

Basis: source, build-diff, retail-media
Builds: japan; usa; europe
Proof: `src/GTMENU/ui/menu_img_open.c`, `menu_img_open()`, `menu_img_load()`, `src/GTMENU/ui/menu_resource_archive.c`, `init_menu_resource_archive()`, `src/common/cd/archive_read_header.c`, `archive_read_header()`, `src/common/cd/archive_read_entry.c`, `archive_read_entry()`, `src/GTOS/screens/title_screen.c`, `gtos_main_loop()`, `docs/findings.md`.

### Calling `crt_memcpy(buf, sec, size)` before `if (size <= 2048)` over-reads `11.00 KiB` past 2 MiB RAM into `0x80000000..0x80002BFF`

Every caller of `archive_read_header()` except `menu_img_open()` supplies a preallocated buffer (`buf != 0 && size != 0`). Only `menu_img_open()` invokes the self-allocating path (`buf == 0 && size == 0`) inside `src/common/cd/archive_read_header.c`:

```c
char *sec = sector;
if (cd_read_sync(sec, lba, 2048) == -1) {
    continue;
}
{
    int count = ((ArchiveHeader *)sector)->count;
    size = count * sizeof(ArchiveEntry) + 16;
}
buf = heap_alloc(size);
if (buf == 0) {
    return 0;
}
crt_memcpy(buf, sec, size);
if (size <= 2048) {
    return buf;
}
if (cd_read_sync((char *)buf + 2048, lba + 1, size - 2048) != -1) {
    return buf;
}
```

Because `sizeof(ArchiveEntry) == 12` (`include/cd/archive.h`), only archives with `count <= 169` (`169 * 12 + 16 = 2,044 <= 2,048` B; entry `169` begins at byte `2,044` and straddles the sector 0/1 boundary) fit inside the 2,048-byte stack buffer `char sector[2048]`. Writing `crt_memcpy(buf, sec, size)` instead of `crt_memcpy(buf, sec, size <= 2048 ? size : 2048)` causes `crt_memcpy()` to read `size - 2,048` bytes **past the end of `sector[2048]`** on every archive exceeding `169` entries:

- **Japan (`MENU_IMG.ARC`, `count = 1,148`):** `size = 13,792` B (`0x35E0`), over-reading **`11,744` B (`0x2DE0`)** past `sector[2048]`. Because `GTMENU` initializes its stack near the top of 2 MiB RAM (`g_gtmenu_exec_stack_top = 0x801FFF00` in `src/GTMENU/cd/cd_set_idle_callbacks.c`), `sector[0..2047]` sits at `0x801FF620..0x801FFE1F` (`480` B below `0x80200000`). The over-read marches straight through caller stack frames (`0x801FFE20..0x801FFFFF`), crosses the 2 MiB physical RAM ceiling at `0x80200000`, and reads **`11,264` B (`0x2C00` = `11.00 KiB`)** across the PlayStation's 8 MiB KSEG0 RAM mirror (`0x80000000..0x807FFFFF`), wrapping back into BIOS/kernel low RAM `0x80000000..0x80002BFF`.
- **North America & Europe (`GT_LOCALE_WEST`):** The outer TOC (`count = 6`, `size = 88` B) fits safely inside `sector[2048]`, but the immediate second call for the selected inner language archive (`count = 1,043`, `size = 12,532` B = `0x30F4`) still over-reads **`10,484` B (`0x28F4`)** past `sector[2048]` and wraps roughly `10.0 KiB` past `0x80200000` into `0x80000000..`.
- **Secondary leak on CD retry:** If the trailing `cd_read_sync((char *)buf + 2048, lba + 1, size - 2048)` returns `-1`, the `for (;;)` loop retries with `has_buf` still `0`, calling `heap_alloc(size)` again without freeing the prior `buf`.

```memory-map
v1
title "Japanese GTMENU archive_read_header() 13,792 B (0x35E0) crt_memcpy() over-read across 2 MiB RAM wrap"
region 0x801FF620..0x801FFE20 label="sector[0..2047] on stack (valid CD sector 0)" note="2,048 B" fill=light
region 0x801FFE20..0x80200000 label="Caller frames + stack head above 0x801FFF00 (over-read #1)" note="480 B" fill=hatch
region 0x80200000..0x80202C00 label="Past 2 MiB RAM -> aliases via 8 MiB mirror to 0x80000000..0x80002BFF" note="11,264 B (11.00 KiB)" fill=solid
marker at=0x801FFE20 label="End of sector[2048]; overwritten by cd_read_sync(buf+2048, lba+1, 11744)"
marker at=0x80200000 label="2 MiB physical RAM end (wraps to kernel low RAM 0x80000000)"
```

Retail PlayStation consoles survive this bug completely unnoticed for two reasons: hardware RAM aliasing maps `0x80200000..0x80202BFF` silently onto `0x80000000..0x80002BFF` with no bus exception, and the immediately following `cd_read_sync((char *)buf + 2048, lba + 1, size - 2048)` overwrites every single over-read garbage byte in `buf[2048..size)` with authentic CD-ROM TOC sectors `1..6`. Any emulator or rehosted runtime that traps reads past `0x80200000` instead of modelling the 8 MiB mirror will fault immediately on entering Simulation Mode in all three regional releases.

Basis: source, build-diff, retail-media
Builds: japan; usa; europe
Proof: `src/GTMENU/ui/menu_img_open.c`, `menu_img_open()`, `menu_img_load()`, `menu_seq_init()`, `src/GTMENU/ui/menu_resource_archive.c`, `init_menu_config()`, `init_menu_resource_archive()`, `load_menu_resource_by_name()`, `src/GTMENU/ui/menu_resources.c`, `gtmenu_load_resources()`, `src/GTMENU/cd/load_files.c`, `gtmenu_load_files()`, `src/common/cd/archive_read_header.c`, `archive_read_header()`, `src/common/cd/archive_read_entry.c`, `archive_read_entry()`, `include/cd/archive.h`, `ArchiveHeader`, `ArchiveEntry`, `src/GTMENU/cd/cd_set_idle_callbacks.c`, `g_gtmenu_exec_stack_top`, `src/GTOS/screens/title_screen.c`, `gtos_main_loop()`, `docs/findings.md`, `docs/runtime-verification.md`.
