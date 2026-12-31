# Kept compiler constructs

Some routines in this source keep C constructs or compiler constraints that ordinary C would not
write — for example, `int unused[4];` in `src/BOOT/splash/splash.c` (`show_region_screen`) to
preserve an empty US stub's 16-byte stack frame. Each entry below stays because tested plainer
forms compiled to different bytes under the pinned compiler (which is a negative result about what
was tried, not a proof that no plainer C exists). Keep three categories distinct: an empty compiler
barrier emits no CPU instruction, a literal `nop` emits a real instruction substituting for
ordinary scheduling, and hardware COP2/GTE and R3000A instructions (`include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`)
have hardware effects and are not compiler scheduling constraints. The register and scheduling inventory distinguishes source sites from macro expansions.

## What the original has, and why

The original's frame keeps room for a local that no instruction touches: the source declares the local and does not use it. (20)

- `src/BOOT/splash/splash.c`, `show_region_screen`: `int unused[4];`
  This unused local gives the routine its 16-byte stack frame.
- `src/GTMAIN/physics/car_engines.c`, `init_car_engine`: `int unused[2];`
  Retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B.
- `src/GTMAIN/course/course_fog_lut.c`, `build_course_fog_lut`: `char unused[8];`
  Retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B.
- `src/GTMAIN/course/course_objects_draw.c`, `draw_course_objects`: `char unused[8];`
  Retail binary allocates 8 B untouched stack slot in the 40-byte frame.
- `src/GTMAIN/physics/engine_torque_curve.c`, `engine_sample_dyno`: `int unused[2];`
  Nothing reads it; without it the frame is 8 bytes smaller.
- `src/GTMAIN/hud/meter_point_rotate.c`, `rotate_meter_point`: `short v[2];`
  GCC 2.7.2 assigns the unused two-halfword automatic array a stack slot during RTL expansion without emitting body instructions, preserving the original 8-byte stack frame layout.
- `src/GTMAIN/race/race_grid_init.c`, `place_car_on_grid`: `int stack_pad[2];`
  Preserves the 48-byte stack frame without a volatile scalar.
- `src/GTMAIN/pit/setup_part_dispatch.c`, `setup_load_gear_ratios`: `int pad[2];`
  GCC 2.7.2 reserves a frame slot for the existing unused aggregate local; it remains a frame-layout stand-in pending recovery of the original locals.
- `src/GTMAIN/tuning/tune_icon_menu_reset.c`, `setup_row_gears_draw`: `SetupRowBounds unused;`
  GCC allocates the unused local aggregate during declaration expansion without emitting instructions for it; removing it gives an 88-byte frame instead of 96.
- `src/GTMENU/shop/garage_unpack_ids.c`, `garage_pack_car_ids`: `int frame_slots[2];`
  Retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B.
- `src/GTMENU/font/upload_kanji_vram.c`, `upload_kanji_vram`: `int pad[2];`
  GCC 2.7.2 assigns the unused automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra frame bytes.
- `src/GTOS/arcade/battle_2p_init_player_cars.c`, `battle_2p_update_player`: `int pad_sp[2];`
  Retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B.
- `src/GTOS/cars/car_code_index.c`, `car_code_index`: `int frame_slot[2];`
  Retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B.
- `src/GTOS/course/course_and_machine_eu.c`, `course_index`: `int stack_slot[2];`
  Retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B.
- `src/GTOS/course/course_index.c`, `course_index`: `int stack_slots[2];`
  Retail binary allocates 8 B untouched stack slot; removing shrinks frame by 8 B.
- `src/GTOS/tuning/gtmain_tune_apply.c`, `tune_group_refresh_labels`: `char scratch[8];`
  GCC 2.7.2 assigns the unused eight-byte automatic array scratch[8] a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/tuning/part_mask.c`, `part_mask`: `char scratch[8];`
  With the landed guarded cursor loop and no scratch array, the default recipe matches every body instruction; only the 56-byte frame adjustment and save/restore offsets differ from the original 64-byte frame.
- `src/GTOS/tuning/tune_group_refresh_labels.c`, `tune_group_refresh_labels`: `char scratch[8];`
  GCC 2.7.2 assigns the unused eight-byte automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/common/math/camera_build_horiz_planes.c`, `camera_build_horiz_planes`: `int frame_pad[6];`
  Retail binary allocates 24 B untouched stack frame slot.
- `src/common/math/camera_build_horiz_planes.c`, `camera_build_vert_planes`: `int frame_pad[6];`
  Retail binary allocates 24 B untouched stack frame slot.

Both arms of a test are the same statements: the compiler keeps one copy of them and the test before it. (3)

- `src/GTMAIN/physics/car_proximity.c`, `car_update_proximity`: `if (dy < dz) { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; } else { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; }`
  An extra assignment keeps the distance temporary from looking single-set to the first instruction scheduler so the large constant load is not hoisted to the top of the block.
- `src/GTMAIN/physics/tire_slip_physics.c`, `car_calc_drivetrain`: `if (lat > 0) {`
  Keeping both identical lateral-acceleration arms preserves the original branch layout and register schedule in GCC 2.7.2 where collapsing the test alters the emitted instructions.
- `src/GTMENU/font/menu_font_draw_char.c`, `menu_font_draw_amount_char`: `if (mode == 0) { if (ch == ',') advance = 10; else advance = font->pitch - 2; } else { if (ch == ',') advance = 10; else advance = font->pitch - 2; }`
  Keeping both identical branches on mode == 0 preserves the original font-identifier load and branch layout that GCC 2.7.2 at -O1 does not collapse across separate nested conditionals.

A loop that runs once whose body alone compiles differently; kept because the target bytes require the loop structure, without claiming whether the original source wrote the loop explicitly or expanded a macro. (4)

- `src/GTMAIN/course/course_blocks_draw.c`, `draw_course_blocks`: `do { m11 = w->m.m[1][1]; m12 = w->m.m[1][2]; c0 = w->m.m[2][0]; } while (0);`
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMENU/widgets/cursor_move.c`, `cursor_snap_nearest_rect`: `do { dx = x - cx; } while (0);`
  Loop-note boundary preserves dx/dy allocation and branch layout under GCC 2.7.2.
- `src/common/math/copy_camera.c`, `copy_camera`: `do { ctx->near_z = w0; ctx->far_z = w1; } while (0);`
  Loop-note boundary stops GCC 2.7.2 sched1 from reordering sll ahead of near_z store.
- `src/common/math/frustum_cull_points.c`, `frustum_cull_points`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.

A jump the original takes where every loop and conditional tried compiles differently. (1)

- `src/GTOS/screens/clear_information.c`, `clear_info_draw_course_card`: `goto nextColumn;`
  Backward goto nextColumn inside a single-iteration do-while(0) keeps loop weighting active for register allocation while preventing the loop optimizer from hoisting per-column fade and sprite base calculations.

A statement or declaration that leaves no instruction of its own but decides which registers hold the routine's values or the order of its instructions. (10)

- `src/GTMAIN/course/course_block_matrix.c`, `setup_course_block_matrix`: `volatile long *lt;`
  Qualifying the translation pointer as volatile keeps the translation loads and matrix preparation in their original order across the geometry coprocessor transfers.
- `src/GTMAIN/license/license_records_update.c`, `draw_license_test_records`: `int half;`; `int indent;`
  The layout temporaries indent and half are referenced in another regional build arm of this shared routine.
- `src/GTMAIN/license/license_result.c`, `license_result_draw`: `((volatile struct LicenseResultState *)g_gtmain_quick_menu_state)->rank`; `*(volatile int *)menu_state`
  Stops GCC 2.7.2 CSE from merging symbol-relative quick_menu_state loads with menu_state ($s4).
- `src/GTOS/graphics/clip_poly_gouraud.c`, `clip_poly_g`: `*(volatile unsigned char *)&pkt[7]`; `*(volatile unsigned int *)&q->rgb3`
  The remaining empty and tied asm barriers preserve out_base allocation priority over plane and stop GCC 2.7.2 backward sched2 from hoisting shift-and-byte-store chains ahead of pkt and rgb packet writes.
- `src/common/math/clip_poly_flat.c`, `clip_poly_flat`: `*(volatile unsigned int *)&q->rgb`; `*(volatile unsigned int *)&q->sxy1`
  Keeping volatile word stores on q->rgb and q->sxy1 preserves intact 32-bit packet writes and the original polygon clipping sequence.
- `src/common/audio/spu_set_transfer_mode.c`, `spu_set_transfer_mode`: `if ((unsigned int)mode >= 2) { trans_mode = 0; }`
  Repeating the unsigned range check keeps the comparison predicate live across basic blocks until jump2 folds it, letting GCC 2.7.2 global-alloc preserve the original register assignments.

A test or loop the compiler removes whose presence still shapes the code around it. (7)

- `src/GTMAIN/menus/menu_stack_push.c`, `menu_step_slide_transition`: `if (runner->slide_x < 0) { runner->slide = MENU_SCREEN_SLIDE_NONE; }`
  GCC 2.7.2 jump2 cross-jumps the horizontal and vertical slide-reset tails onto one shared store, so removing or making the horizontal test unconditional alters the branch to that shared tail.
- `src/GTMAIN/race/race_grid_init.c`, `init_race_state`: `if (!session) { session = (unsigned char *)g_gtmain_session_settings; }` and the repeated `if (!options)` assignments of each player's `CarParts.driving` address.
  Redundant null-checks on the non-null session and player-record base pointers keep GCC 2.7.2 from folding their field accesses into separate absolute symbol addresses; jump optimization deletes the impossible branches.
- `src/GTMAIN/audio/spu_set_cd_audio_enable.c`, `spu_set_cd_audio_enable`: `do { en = en != 0; } while (0);`
  Under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns).
- `src/GTOS/ui/menu_pulse_accent_rgb.c`, `menu_slide_step`: `if (menu->slide_x < 0) { menu->slide = MENU_SCREEN_SLIDE_NONE; }`
  GCC 2.7.2 jump2 cross-jumps the horizontal and vertical slide-reset tails onto one shared store, so removing or making the horizontal test unconditional alters the branch to that shared tail.
- `src/common/audio/spu_set_cd_enable.c`, `spu_set_cd_enable`: `do { en = en != 0; } while (0);`
  Under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns).

A declaration nothing uses whose presence still changes how the compiler lays out the routine. (1)

- `src/GTOS/math/fixed_sqrt.c`, `fixed_sqrt`: `int scratch[2];`
  GCC 2.7.2 reserves eight local stack bytes for the unused automatic array during RTL expansion, keeping the original stack-adjustment delay slots instead of folding the leaf routine frameless.

An operation and its inverse that compute nothing, which the original's code still reflects. (16)

- `src/GTMAIN/hud/championship_standings_draw.c`, `load_trophy_models`: `(char *)g_gtmain_race_entries + logo - logo`
  Adding and subtracting logo in the base pointer expression for g_gtmain_race_entries prevents GCC 2.7.2 from hoisting the entries base load across clear_entries.
- `src/GTMAIN/license/license_records_update.c`, `license_records_init`: `((volatile struct RecordsTabBarItem *)cfg->items)[i]`
  Prevents GCC 2.7.2 loop strength-reduction from folding +84 into IV preheader (+3 insns).
- `src/GTMAIN/render/render_shadow_mesh.c`, `car_shadow_render`: `*(volatile int *)&mesh->bbox_max`; `*(volatile int *)&mesh->bbox_min`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around GTE waits.
- `src/GTMENU/cars/draw_car_3d.c`, `draw_car_body_3d`: `*(volatile int *)&model->bbox_max`; `*(volatile int *)&model->bbox_min`
  Reading the bounding-box corners as volatile 32-bit words keeps each coordinate pair loaded in one word rather than split halfwords.
- `src/GTOS/cars/car_body_render.c`, `car_body_render`: `((volatile GtVec3Word *)&model->bbox_max)->w`; `((volatile GtVec3Word *)&model->bbox_min)->w`
  Reading the bounding-box corners as volatile 32-bit words keeps each coordinate pair loaded in one word rather than split halfwords.
- `src/GTOS/cars/car_shadow_render.c`, `car_shadow_render`: `((volatile GtVec3Word *)&mesh->bbox_max)->w`; `((volatile GtVec3Word *)&mesh->bbox_min)->w`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around GTE waits.
- `src/GTOS/cars/model_draw_unclipped.c`, `model_draw_unclipped`: `*(void *volatile *)&ctx->sub_head`; `*(volatile unsigned int *)&cp->w.rgb0`; `*(volatile unsigned int *)&cp->w.uv2`; `*(volatile unsigned int *)&ctx->sub_rgb0`
  Volatile loads pin sub_head/sub_rgb0 ahead of stk[0..3] stores in sched2.
- `src/sound/engine_sound.c`, `engine_bank_relocate`: `*(struct EngineSampleEntry * volatile *)&b->groups[i].samples`
  Volatile read of b->groups[i].samples prevents GCC 2.7.2 CSE from reusing the non-null test load across the pointer rebase.
- `src/sound/seq_bank_relocate.c`, `seq_bank_relocate`: `*(volatile unsigned int *)&b->entries[i].tracks[j]`
  Prevents GCC 2.7.2 CSE from reusing the != 0 check load (-2 insns).

A declaration or form the original's code needs: each plainer one tried compiles differently. (28)

- `src/BOOT/cd/iso_dir.c`, `iso_dir_sector_cb`: `do {` (2 places)
  Loop-note boundary stops GCC 2.7.2 CSE/sched from merging sector walk (+7 insns).
- `src/GTEND/system/cd_read.c`, `spu_set_cd_vol_shift`: `do {`
  Under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns).
- `src/GTEND/system/dir_lookup.c`, `dir_lookup_sector_cb`: `do {` (2 places)
  Loop-note boundary stops GCC 2.7.2 CSE/sched from merging sector walk (+7 insns).
- `src/GTEND/movie/stream_dat_locate.c`, `stream_dat_select_movie`: `clip = (MovieClip *)(movie * (int)sizeof(MovieClip) + (int)((SystemDat *)g_system_dat_buf)->movie_clips);`
  Offset + base integer add keeps clip in $a0.
- `src/GTMAIN/audio/cd_xa_track.c`, `xa_set_cd_volume_shift`: `do {`
  Under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns).
- `src/GTMAIN/course/course_blocks_draw.c`, `draw_course_blocks`: `do {` (2 places)
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMAIN/cd/iso_dir_cache.c`, `iso_dir_walk_sector_cb`: `do {` (2 places)
  Loop-note boundary stops GCC 2.7.2 CSE/sched from merging sector walk (+7 insns).
- `src/GTMAIN/audio/race_audio_banks.c`, `spu_enable_audio`: `do {`
  Under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns).
- `src/GTMAIN/camera/race_camera.c`, `camera_place_car_angle`: `do {` (2 places)
  Preserves GCC 2.7.2 register priority so fov stays in $s1 ahead of car_yaw.
- `src/GTMAIN/menus/scroll_menu_height.c`, `scroll_menu_input`: `do {`
  Break-out do-while(0) preserves single-return jump threading under GCC 2.7.2 -O1.
- `src/GTMAIN/pit/setting_slider_reset.c`, `setting_slider_row_draw`: `label = *(char **)meter;`
  Through the record the label load falls behind the rect stores and the bytes differ.
- `src/GTMAIN/tuning/tune_part_list.inc`, at file scope: `asm(".extern " XSTR(TUNE_MENU_WORK_AREA) ", 1644")`
  Emitting a file-scope .extern size directive for g_gtmain_menu_work_area before the routine prevents GNU assembler GP-relaxation fragments from inserting a load-delay nop after the byte load.
- `src/GTMENU/font/menu_font_draw_char.c`, `menu_font_set_color`: `__asm__ ("swl %1, 0(%2)" : "=m"(*((unsigned char *)&g_gtmenu_ascii_font_color + offsetof(CVECTOR, b))) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_ascii_font_color + offsetof(CVECTOR, b)));`
  Swl at byte 2 writes bytes 0..2, the colour, and leaves the primitive code in byte 3; no C form found emits it.
- `src/GTMENU/pages/page_init.c`, `page_widget_alloc`: `*(PageWidgetBox *)&widget->x = *box;`
  Copying a halfword-aligned RECT gives four halfword moves, not these two words.
- `src/GTOS/screens/clear_information.c`, `clear_info_draw_course_card`: `do {`
  Loop-note wrapper preserves outer-loop register priority and frame layout under GCC 2.7.2.
- `src/GTOS/graphics/clip_poly_ft.c`, `clip_poly_ft`: `{`
  Balance global-alloc weights for new_v ($5).
- `src/GTOS/graphics/frame_loop.c`, `frame_loop_exec`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes GCC 2.7.2 jump optimization to copy the exit test below the loop body.
- `src/GTOS/cd/iso_dir_walk.c`, `iso_dir_walk_sector_cb`: `do {` (2 places)
  Loop-note boundary stops GCC 2.7.2 CSE/sched from merging sector walk (+7 insns).
- `src/GTOS/input/pad_act_update_port.c`, `pad_act_poll_all`: `int bufs;`
  As a pointer, the sum puts the base first in the addu.
- `src/GTOS/audio/spu_set_cd_volume.c`, `spu_set_cd_volume`: `do {`
  Under o2_hf (-O2), loop-note boundary blocks cse2 from folding SPU_REG_BASE+offset (+2 insns).
- `src/lib/cd/sys.c`, at file scope: `extern u_char CD_status;`
  Declaring extern u_char CD_status causes the PSX SDK 3.7 compiler to emit an unsigned byte load matching the retail library object, whereas the signed int definition emits a word load.
- `src/lib/libpad/padcmd.c`, `_padLoadActInfo`: `if ((*(int (*)(void))_padFuncChkEng)() != 0)`
  The call passes no argument; passing pad compiles differently.

## Register and scheduling constraints

The public export counts **12 register pins and 134 barriers in 25 files**. This is not a count of
MIPS instructions. A pin selects a register for a C local; an empty assembly statement constrains
allocation or scheduling without issuing an instruction. The inventory counts the `SKY_QUAD_LOOP`
definition and its four uses, as the export does. It excludes the BIOS dispatch register and the
29 memory-clobber sites listed separately below. The per-routine list also identifies included fragments at their consuming translation unit; these are not additional source sites.

These are **unresolved constraints**, not claims about the original spelling. Removing a pin or
empty statement alone changed the compiled routine. An alternative that preserves the actual
hardware operation can still work: the clipped scene renderer now issues its SXY stores through
`GTE_SWC2_V` directly. The volatile COP2 store preserves the schedule without making the preceding
depth comparison an artificial input. The nonvolatile store changed the code.

The export also distinguishes the following empty **memory clobbers** from the above debt:
one each in `src/GTMAIN/course/course_block_draw_clipped.c` and `src/GTMAIN/render/scene_mesh_draw_clipped.c`,
12 in `src/GTOS/cars/model_draw_clipped.c` (three also clobber `$23`), and 15 in
`src/GTOS/cars/model_draw_unclipped.c`. They constrain compiler motion around GTE and packet accesses;
they are not CPU memory fences. The tied `y` operand in `setup_page_draw` also has a memory clobber but is already
counted. Thus the source contains 134 − 4 macro uses + 29 = **159 empty statements** across `.c` and `.inc` files (157 in `.c` translation units excluding the 2 barriers in `src/GTMAIN/hud/race_car_models_load.inc`).

### Audited GCC 2.7.2 compiler floor

Exhaustive individual trial compilation of every remaining scheduling and allocation constraint site in `.c` translation units under the pinned GCC 2.7.2 recipes tested **212 sites** total — **157** empty inline-assembly barriers, **25** bare `do { ... } while (0);` loop-note boundaries, **18** non-MMIO `volatile` casts, and **12** register pins (excluding the mandatory PlayStation BIOS `A(0x43)` `$10` ABI binding in `src/common/cd/exec_image.c`) — confirming **0 / 212** directly removable without altering the emitted retail bytes. Separately, **2** genuine 4-byte zero `.data` gap words (`s_gtmain_west_pit_records_pad` in `src/GTMAIN/pit/gtmain_west_pit_records.c` and `s_gtmain_license_records_pad` in `src/GTMAIN/ui/gtmain_jp_strings.c`) and **14** integer-offset pointer casts (`offset + (int)base` / `offset + (unsigned long)base` across 10 files: `include/car/car_db_find_entry.inc`, `src/GTEND/movie/movie_decode.c`, `src/GTMAIN/course/course_sectors.c`, `src/GTMAIN/hud/race_car_models_load.inc`, `src/GTMAIN/physics/engine_calc_turbo_boost.c`, `src/GTMAIN/render/tex_table_load_tims.c`, `src/GTMAIN/ui/keyboard_ui.c`, `src/GTOS/arcade/arcade_mode.c`, `src/GTOS/arcade/carcade_loader_reset.c`, and `src/GTOS/ui/keyboard_grid.c`) remain empirically pinned under GCC 2.7.2 because rewriting those offset additions as typed pointer indexing swaps MIPS `addu` operand order.

## Kept with the cause not established

The following routine notes record observed differences or suspected compiler causes.
An included helper and its enclosing unit can describe the same constraint.

- `src/GTMAIN/hud/car_camera_sort.inc`, `sort_car_by_camera_distance` (inlined): `register int dx __asm__("$4")`
  GCC 2.7.2 global-alloc diverges across sort_car_by_camera_distance when dx is unpinned.
- `src/GTMAIN/input/input_stream.c`, `input_stream_put_run`: `do {`
  Break-out do-while(0) avoids +9 insn branch/register divergence under GCC 2.7.2.
- `src/GTMAIN/hud/race_car_models_load.inc`, `load_race_car_models` (inlined): `__asm__("" : : "r"(q))`
  Keeps q live across call so GCC 2.7.2 preserves callee-saved register assignment.
- `src/GTMAIN/hud/race_car_models_load.inc`, `tint_car_palette` (inlined): `__asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]))`
  Anchors &s[x] address computation and texel load ordering in GCC 2.7.2 sched2.
- `src/GTMAIN/render/scene_mesh_draw.c`, `subdiv_ft4` (inlined): `__asm__ volatile ("" : "=r"(area) : "0"(area));`; `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(sot) : "0"(sot));`; `register unsigned int s01 __asm__("$3");`
  GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order.
- `src/GTMAIN/render/scene_mesh_draw_clipped.c`, `subdiv_ft4_clipped` (inlined): `__asm__ volatile ("" : : : "memory");`
  Pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2.
- `src/GTMAIN/render/sky_draw_mesh.c`, at file scope: `SKY_QUAD_LOOP`
  Anchors z4 read ahead of post-block branch in GCC 2.7.2 sched2.

### Register pins

An explicit register pin (`__asm__` register specifier on a declaration) that forces register allocation rather than letting the compiler choose.

- `src/GTMAIN/ai/ai_drive_race.c`, `ai_drive_race`: `register int dist_sq __asm__("$21");`; `register int spd0 __asm__("$18");`; `register int spd1 __asm__("$17");`
  GCC 2.7.2 global-alloc reassigns $s5 across 45 instructions when unpinned.
- `src/GTMAIN/ai/ai_drive_race.c`, `ai_sample_lookahead`: `register int dx __asm__("$5");`; `register int dy __asm__("$4");`
  Global-alloc priority puts ay/min in $a0/$a1 before dx/dy without pins.
- `src/GTMAIN/hud/championship_standings_draw.c`, `sort_car_by_camera_distance`: `register int dx __asm__("$4");`
  Pinning dx to $4 preserves GCC 2.7.2 register allocation across the camera-distance calculation after removing the dz pin.
- `src/GTMAIN/course/course_block_draw.c`, `draw_course_block`: `register unsigned int gt3_tag __asm__("$23") = 0x09000000;`; `register unsigned int s01 __asm__("$3");`
  GCC 2.7.2 local-alloc priority puts q ahead of s01 ($v1) in the 2x2 fast-path and loop.c hoists gt3_tag to preheader when unpinned.
- `src/GTMAIN/render/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `register int nf_val __asm__("$23") = *(int *)&nofog_spill;`; `register int rtpt_flag __asm__("$17");`
  GCC 2.7.2 global-alloc reassigns $s7 across 326 insns when unpinned.
- `src/common/graphics/draw_rect_outline.c`, `draw_rect_outline`: `register int y0 __asm__("$4") = w0 >> 16;`
  GCC 2.7.2 local-alloc keeps ot in $a0 without the entry $t3 copy when $4 is unpinned.
- `src/common/cd/exec_image.c`, `exec_image`: `register int (*bios)(struct EXEC *, int, int) __asm__("$10");`
  ABI - PS1 BIOS call ABI A0(0x43) requires dispatch pointer in $t2 ($10).

### Empty assembly

An empty inline assembly barrier or tied-operand steering shim that emits no instruction of its own and exists only to constrain the compiler.

- `src/GTMAIN/hud/championship_standings_draw.c`, `load_race_car_models`: `__asm__("" : : "r"(q));`
  The input-only empty asm on q keeps the advanced pointer live across the call so GCC 2.7.2 combine does not fold the page advance into the argument copy.
- `src/GTMAIN/hud/championship_standings_draw.c`, `tint_car_palette`: `__asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]));`
  Tied empty asm on the load temp (output texel, inputs '0'(texel) and 'r'(&s[x])) blocks cse.c's set-swap and combine's load-into-copy merge.
- `src/GTMAIN/course/course_block_draw.c`, `draw_course_block`: `__asm__ volatile ("" : "=r"(clut) : "0"(clut));`; `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(hd_cp) : "0"(hd_cp));`; `__asm__ volatile ("" : "=r"(pass_i6) : "0"(pass_i6));`; `__asm__ volatile ("" : "=r"(pass_subdiv_p1_z2) : "0"(pass_subdiv_p1_z2));`; `__asm__ volatile ("" : "=r"(q) : "0"(q));`
  Prevents GCC 2.7.2 loop pass from hoisting constant packet length to preheader.
- `src/GTMAIN/course/course_block_draw_clipped.c`, `draw_course_block_clipped`: `__asm__ ("" : "=r"(near_or_height) : "0"(near_or_height));`; `__asm__ ("" : "=r"(near_z) : "0"(near_z));`; `__asm__ ("" : "=r"(pass_count_flg) : "0"(pass_count_flg));`; `__asm__ ("" : "=r"(pass_flg_near_z) : "0"(pass_flg_near_z));`; `__asm__ ("" : : : "$23");`; `__asm__ volatile ("" : "=r"(ath) : "0"(ath));` (2 places); `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(idx) : "0"(idx));` (4 places); `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (4 places); `__asm__ volatile ("" : : : "memory");`; `__asm__ volatile ("");` (4 places)
  GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order.
- `src/GTMAIN/course/course_block_matrix.c`, `setup_course_block_matrix`: `__asm__ ("" : "=r"(k4) : "0"(k4), "r"(k5));`; `__asm__ ("" : "=r"(lm) : "0"(lm), "r"(s));`; `__asm__ ("" : "=r"(q1) : "0"(q1), "r"(k2));`; `__asm__ ("" : : "r"(b0), "r"(b1));`; `__asm__ ("" : : "r"(l0), "r"(l1), "r"(l1), "r"(l1));`; `__asm__ volatile ("");`
  Same backward sched2 priority inversion on row 1.
- `src/GTMAIN/results/prize_screens.c`, `prize_result_init`: `__asm__("" : "=r"(menu) : "0"(&g_gtmain_prize_credit_screen));`
  Stops GCC 2.7.2 CSE from folding &g_gtmain_prize_credit_screen into direct offsets.
- `src/GTMAIN/race/race_cars_step.c`, `update_car_render_pose`: `__asm__ volatile ("" : "=r"(z_off) : "0"(z_off));`
  Block sched2 from hoisting m[1] ahead of -axle_midpoint_offset across the 3-cycle load-use delay.
- `src/GTMAIN/render/render_shadow_mesh.c`, `car_shadow_render`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
  Anchors vertex pointer live ahead of loop entry in GCC 2.7.2 reg-alloc/sched2.
- `src/GTMAIN/render/scene_mesh_draw.c`, `draw_scene_mesh`: `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(pass_subdiv_p1) : "0"(pass_subdiv_p1));`; `__asm__ volatile ("" : "=r"(pkt_len) : "0"(pkt_len));` (3 places); `__asm__ volatile ("" : "=r"(rgb0) : "0"(rgb0));`; `__asm__ volatile ("");` (8 places)
  Prevents GCC 2.7.2 loop pass from hoisting constant packet length to preheader.
- `src/GTMAIN/render/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `__asm__ volatile ("" : "=r"(first_vertex_offset) : "0"(first_vertex_offset));`; `__asm__ volatile ("" : "=r"(flg) : "0"(flg));`; `__asm__ volatile ("" : "=r"(ot_shared) : "0"(ot_shared));` (3 places); `__asm__ volatile ("" : "=r"(pass_flg) : "0"(pass_flg));`; `__asm__ volatile ("" : "=r"(pass_r14) : "0"(pass_r14));` (2 places); `__asm__ volatile ("" : "=r"(spkt) : "0"(spkt));`; `__asm__ volatile ("" : "=r"(vert_byte_off) : "0"(vert_byte_off));`; `__asm__ volatile ("" : "=r"(vertex_offset) : "0"(vertex_offset));` (2 places); `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (4 places)
  GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order.
- `src/GTMAIN/render/sky_draw_mesh.c`, `draw_sky_mesh`: `__asm__ volatile ("" : : "r"(0));` (4 places)
  Zero-input barriers inside SKY_QUAD_LOOP preserve the four dead zero moves across quad passes where plain loop-boundary rewrites drop them.
- `src/GTMAIN/render/tex_table_load_tims.c`, `tex_table_load_tims`: `__asm__ ("" : : "r" (name), "r" (i * 20));`
  Keeps i * 20 live so GCC 2.7.2 preserves original IV multiply and register coloring.
- `src/GTMAIN/tuning/tune_icon_menu_reset.c`, `setup_page_draw`: `__asm__ ("" : "=r"(y) : "0"(y) : "memory");`
  Pins y live and orders border_bottom calculation after prior stores in GCC 2.7.2 sched2.
- `src/GTMENU/widgets/confirm_dialog.c`, `confirm_draw`: `__asm__ volatile ("");`
  Pins power_after call result ahead of US/EU y layout setup in GCC 2.7.2 sched2.
- `src/GTMENU/font/kanji_vram_cache.c`, `init_kanji_vram_cache`: `__asm__("" : "=r"(data), "=r"(tb) : "0"(data), "1"(tb), "r"(cx), "r"(cx), "r"(cx));`; `__asm__("" : "=r"(tb) : "0"(tb), "r"(cx), "r"(cx));`
  Pins cx load ahead of entry_pool/pixels stores in GCC 2.7.2 sched2.
- `src/GTMENU/ui/vs_screen.c`, `vs_read_card`: `__asm__("");`
  Stops GCC 2.7.2 jump threading from folding corrupt-card branch into error path.
- `src/GTOS/arcade/arcade_mode.c`, `arcade_load_assets`: `__asm__ volatile ("" : "=r"(table_base) : "0"(table_base));`
  Stops GCC 2.7.2 CSE from folding CFG_BASE into symbol-relative offsets.
- `src/GTOS/cars/car_shadow_render.c`, `car_shadow_render`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
  Anchors vertex pointer live ahead of loop entry in GCC 2.7.2 reg-alloc/sched2.
- `src/GTOS/graphics/clip_poly_ft.c`, `clip_poly_ft`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("" : : "r"(0));`; `__asm__ volatile ("");` (9 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/graphics/clip_poly_gouraud.c`, `clip_poly_g`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base), "r"(out_base));`; `__asm__ volatile ("" : : "r"(0));`; `__asm__ volatile ("");` (3 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/graphics/clip_poly_gouraud.c`, `clip_poly_gt`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("" : : "r"(0));`; `__asm__ volatile ("");` (5 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/cars/model_draw_clipped.c`, `model_draw_clipped`: `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));` (2 places); `__asm__ volatile ("" : : : "memory");` (9 places); `__asm__ volatile ("" : : : "memory", "$23");` (3 places); `__asm__ volatile ("");`
  GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order.
- `src/GTOS/cars/model_draw_unclipped.c`, `model_draw_unclipped`: `__asm__ volatile ("" : "=r"(sh_p1) : "0"(sh_p1));` (2 places); `__asm__ volatile ("" : : : "memory");` (15 places)
  GCC 2.7.2 sched2 schedules ALU/move ahead of load before next GTE barrier regardless of order.
- `src/common/math/clip_poly_flat.c`, `clip_poly_flat`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("" : : "r"(0));`; `__asm__ volatile ("");` (2 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.

See [assembly.md](assembly.md) for the non-steering hardware-operation headers (`include/hw/gte_inline.h`, `include/hw/psx_intrinsics.h`, pure-MMIO `include/hw/psx_hw.h`) and [findings/compiler-forensics-and-shiftability.md](findings/compiler-forensics-and-shiftability.md) for the wider GCC 2.7.2 `-mhard-float` and linker alignment analysis.
