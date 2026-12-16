# Constructs the original's bytes need

Some routines in this source keep C constructs or compiler constraints that ordinary C would not
write, such as `int unused[4];` in `src/BOOT/splash.c` (`show_region_screen()`) to
preserve an empty US stub's 16-byte stack frame. Each entry below stays because tested plainer
forms compiled to different bytes under the pinned compiler (a negative result about what
was tried, not proof that no plainer C exists). Keep three categories distinct: an empty compiler
barrier emits no CPU instruction, a literal `nop` emits a real instruction substituting for
ordinary scheduling, and hardware COP2/GTE and R3000A instructions (`include/gte_inline.h`, `include/psx_intrinsics.h`)
have hardware effects rather than existing to constrain the compiler. The first list records entries with an
established cause; the second keeps entries whose cause is not yet established.

256 source constructs (259 expanded sites) in 80 routines and scopes: 83 whose cause is established and 173 (176 expanded) whose cause is not.

## What the original has, and why

The original's frame keeps room for a local that no instruction touches: the source declares the local and does not use it. (19)

- `src/BOOT/splash.c`, `show_region_screen`: `int unused[4];`
  This unused local gives the routine its 16-byte stack frame.
- `src/GTMAIN/car_engines.c`, `init_car_engine`: `int unused[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTMAIN/course_fog_lut.c`, `build_course_fog_lut`: `char unused[8];`
  GCC allocates the unused automatic array during expand and rounds the local area to eight bytes.
- `src/GTMAIN/course_objects_draw.c`, `draw_course_objects`: `char unused[8];`
  GCC 2.7.2 assigns the unused eight-byte automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTMAIN/engine_torque_curve.c`, `engine_sample_dyno`: `int unused[2];`
  Nothing reads it; without it the frame is 8 bytes smaller.
- `src/GTMAIN/meter_point_rotate.c`, `rotate_meter_point`: `short v[2];`
  GCC 2.7.2 assigns the unused two-halfword automatic array a stack slot during RTL expansion without emitting body instructions, preserving the original 8-byte stack frame layout.
- `src/GTMAIN/race_grid_init.c`, `place_car_on_grid`: `int stack_pad[2];`
  Preserves the 48-byte stack frame without a volatile scalar.
- `src/GTMAIN/setup_part_dispatch.c`, `setup_load_gear_ratios`: `int pad[2];`
  GCC 2.7.2 reserves a frame slot for the existing unused aggregate local; it remains a frame-layout stand-in pending recovery of the original locals.
- `src/GTMAIN/tune_icon_menu_reset.c`, `setup_row_gears_draw`: `SetupRowBounds unused;`
  GCC allocates the unused local aggregate during declaration expansion without emitting instructions for it; removing it gives an 88-byte frame instead of 96.
- `src/GTMENU/garage_unpack_ids.c`, `garage_pack_car_ids`: `int frame_slots[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTMENU/upload_kanji_vram.c`, `upload_kanji_vram`: `int pad[2];`
  GCC 2.7.2 assigns the unused automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra frame bytes.
- `src/GTOS/battle_2p_init_player_cars.c`, `battle_2p_update_player`: `int pad_sp[2];`
  GCC 2.7.2 assigns the unused automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra frame bytes.
- `src/GTOS/car_code_index.c`, `car_code_index`: `int frame_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/course_and_machine_eu.c`, `course_index`: `int stack_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/course_index.c`, `course_index`: `int stack_slots[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/part_mask.c`, `part_mask`: `char scratch[8];`
  With the landed guarded cursor loop and no scratch array, the default recipe matches every body instruction; only the 56-byte frame adjustment and save/restore offsets differ from the original 64-byte frame.
- `src/GTOS/tune_group_refresh_labels.c`, `tune_group_refresh_labels`: `char scratch[8];`
  GCC 2.7.2 assigns the unused eight-byte automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/common/camera_build_horiz_planes.c`, `camera_build_horiz_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra frame bytes.
- `src/common/camera_build_horiz_planes.c`, `camera_build_vert_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra frame bytes.

Both arms of a test are the same statements: the compiler keeps one copy of them and the test before it. (3)

- `src/GTMAIN/car_proximity.c`, `car_update_proximity`: `if (dy < dz) { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; } else { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; }`
  An extra assignment keeps the distance temporary from looking single-set to the first instruction scheduler so the large constant load is not hoisted to the top of the block.
- `src/GTMAIN/tire_slip_physics.c`, `car_calc_drivetrain`: `if (lat > 0) {`
  Keeping both identical lateral-acceleration arms preserves the original branch layout and register schedule in GCC 2.7.2 where collapsing the test alters the emitted instructions.
- `src/GTMENU/menu_font_draw_char.c`, `menu_font_draw_amount_char`: `if (mode == 0) { if (ch == ',') advance = 10; else advance = font->pitch - 2; } else { if (ch == ',') advance = 10; else advance = font->pitch - 2; }`
  Keeping both identical branches on mode == 0 preserves the original font-identifier load and branch layout that GCC 2.7.2 at -O1 does not collapse across separate nested conditionals.

A loop that runs once whose body alone compiles differently; kept because the target bytes require the loop structure, without claiming whether the original source wrote the loop explicitly or expanded a macro. (5)

- `src/GTMAIN/course_blocks_draw.c`, `draw_course_blocks`: `do { m11 = w->m.m[1][1]; m12 = w->m.m[1][2]; c0 = w->m.m[2][0]; } while (0);`
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMENU/cursor_move.c`, `cursor_snap_nearest_rect`: `do { dx = x - cx; } while (0);`
  Wrapping the horizontal distance subtraction in a single-iteration do-while block preserves loop-note scheduling and register liveness across the loop so GCC 2.7.2 emits the original order and register allocation without either inline-assembly barrier.
- `src/GTMENU/kanji_vram_cache.c`, `init_kanji_vram_cache`: `do { tb->cache.tex.half.clut = ((short)cx >> 4) | (cy << 6); } while (0);`
  One-pass block keeps the CLUT halfword store ordered after the cy load.
- `src/common/copy_camera.c`, `copy_camera`: `do { ctx->near_z = w0; ctx->far_z = w1; } while (0);`
  Wrapping the near_z and far_z stores in a single-iteration do-while block introduces a loop-note boundary so GCC 2.7.2 schedules both center-coordinate shifts and stores in the original order without an inline-assembly barrier.
- `src/common/frustum_cull_points.c`, `frustum_cull_points`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.

A jump the original takes where every loop and conditional tried compiles differently. (1)

- `src/GTOS/clear_information.c`, `clear_info_draw_course_card`: `goto nextColumn;`
  Backward goto nextColumn inside a single-iteration do-while(0) keeps loop weighting active for register allocation while preventing the loop optimizer from hoisting per-column fade and sprite base calculations.

A statement or declaration that leaves no instruction of its own but decides which registers hold the routine's values or the order of its instructions. (16)

- `src/GTMAIN/course_block_draw_clipped.c`, `draw_course_block_clipped`: `int flg;`; `unsigned int uv0;`
  Explicit flg and uv0 locals preserve register lifetimes while the remaining empty and tied asm barriers prevent GCC 2.7.2 loop hoisting and sched2 reordering across GTE saves in the clipped course passes.
- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `volatile long *lt;`
  Qualifying the translation pointer as volatile keeps the translation loads and matrix preparation in their original order across the geometry coprocessor transfers.
- `src/GTMAIN/license_records_update.c`, `draw_license_test_records`: `int half;`; `int indent;`
  The layout temporaries indent and half are referenced in another regional build arm of this shared routine.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `*(volatile unsigned char *)&pkt[7]`; `*(volatile unsigned int *)&q->rgb3`
  The remaining empty and tied asm barriers preserve out_base allocation priority over plane and stop GCC 2.7.2 backward sched2 from hoisting shift-and-byte-store chains ahead of pkt and rgb packet writes.
- `src/GTOS/model_draw_clipped.c`, `model_draw_clipped`: `int j;`; `int n_near;` (2 places); `int sw;` (2 places)
  Pass-scoped locals and the remaining tied and empty memory barriers prevent GCC 2.7.2 backward sched2 from hoisting address calculations and flag loads ahead of dependent ctx packet stores in clipped model passes.
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `unsigned int cur_w0;`
  Keeping volatile word accesses on ctx, cp, and poly together with cur_w0 and sh_p1 ordering fences preserves intact 32-bit vertex and packet transfers in the original sequence.
- `src/common/clip_poly_flat.c`, `clip_poly_flat`: `*(volatile unsigned int *)&q->rgb`; `*(volatile unsigned int *)&q->sxy1`
  Keeping volatile word stores on q->rgb and q->sxy1 alongside the clipping fences preserves intact 32-bit packet writes and the original polygon clipping sequence.
- `src/common/spu_set_transfer_mode.c`, `spu_set_transfer_mode`: `if ((unsigned int)mode >= 2) { trans_mode = 0; }`
  Repeating the unsigned range check keeps the comparison predicate live across basic blocks until jump2 folds it, letting GCC 2.7.2 global-alloc preserve the original register assignments.

A test or loop the compiler removes whose presence still shapes the code around it. (7)

- `src/GTMAIN/menu_stack_push.c`, `menu_step_slide_transition`: `if (runner->slide_x < 0) { runner->slide = MENU_SCREEN_SLIDE_NONE; }`
  GCC 2.7.2 jump2 cross-jumps the horizontal and vertical slide-reset tails onto one shared store, so removing or making the horizontal test unconditional alters the branch to that shared tail.
- `src/GTMAIN/race_grid_init.c`, `init_race_state`: `if (!session) { session = (unsigned char *)g_gtmain_session_settings; }`; `if (!slot_p) { slot_p = &((RacePlayers *)g_gtmain_player_car_records)->player[0].ctrl_idx; }`; `if (!slot_p) { slot_p = &((RacePlayers *)g_gtmain_player_car_records)->player[1].ctrl_idx; }`
  Redundant null-checks on the non-null session and player-record base pointers keep GCC 2.7.2 from folding their field accesses into separate absolute symbol addresses; jump optimization deletes the impossible branches.
- `src/GTMAIN/spu_set_cd_audio_enable.c`, `spu_set_cd_audio_enable`: `do { en = en != 0; } while (0);`
  Normalizing en inside a single-iteration do-while block separates the SPU base-register initialization from the register load so GCC 2.7.2 keeps the base pointer in a register instead of folding an absolute address, eliminating the inline-assembly barrier.
- `src/GTOS/menu_pulse_accent_rgb.c`, `menu_slide_step`: `if (menu->slide_x < 0) { menu->slide = MENU_SCREEN_SLIDE_NONE; }`
  GCC 2.7.2 jump2 cross-jumps the horizontal and vertical slide-reset tails onto one shared store, so removing or making the horizontal test unconditional alters the branch to that shared tail.
- `src/common/spu_set_cd_enable.c`, `spu_set_cd_enable`: `do { en = en != 0; } while (0);`
  Normalizing en inside a single-iteration do-while block separates the SPU base-register initialization from the register load so GCC 2.7.2 keeps the base pointer in a register instead of folding an absolute address, eliminating the inline-assembly barrier.

A declaration nothing uses whose presence still changes how the compiler lays out the routine. (1)

- `src/GTOS/fixed_sqrt.c`, `fixed_sqrt`: `int scratch[2];`
  GCC 2.7.2 reserves eight local stack bytes for the unused automatic array during RTL expansion, keeping the original stack-adjustment delay slots instead of folding the leaf routine frameless.

An operation and its inverse that compute nothing, which the original's code still reflects. (12)

- `src/GTMAIN/render_shadow_mesh.c`, `car_shadow_render`: `*(volatile int *)&mesh->bbox_max`; `*(volatile int *)&mesh->bbox_min`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around GTE waits.
- `src/GTMENU/draw_car_3d.c`, `draw_car_body_3d`: `*(volatile int *)&model->bbox_max`; `*(volatile int *)&model->bbox_min`
  Reading the bounding-box corners as volatile 32-bit words keeps each coordinate pair loaded in one word rather than split halfwords.
- `src/GTOS/car_body_render.c`, `car_body_render`: `*(volatile int *)&model->bbox_max`; `*(volatile int *)&model->bbox_min`
  Reading the bounding-box corners as volatile 32-bit words keeps each coordinate pair loaded in one word rather than split halfwords.
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `*(volatile int *)&mesh->bbox_max`; `*(volatile int *)&mesh->bbox_min`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around GTE waits.
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `*(void * volatile *)&ctx->sub_head`; `*(volatile unsigned int *)&cp->w.rgb0`; `*(volatile unsigned int *)&cp->w.uv2`; `*(volatile unsigned int *)&ctx->sub_rgb0`
  Keeping volatile word accesses on ctx, cp, and poly together with cur_w0 and sh_p1 ordering fences preserves intact 32-bit vertex and packet transfers in the original sequence.

A declaration or form the original's code needs: each plainer one tried compiles differently. (19)

- `src/GTEND/stream_dat_locate.c`, `stream_dat_select_movie`: `clip = (MovieClip *)(movie * (int)sizeof(MovieClip) + (int)((SystemDat *)g_system_dat_buf)->movie_clips);`
  Offset + base integer add keeps clip in $a0.
- `src/GTMAIN/course_blocks_draw.c`, `draw_course_blocks`: `do {` (2 places)
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMAIN/race_camera.c`, `camera_place_car_angle`: `do {` (2 places)
  Preserves GCC 2.7.2 register priority so fov stays in $s1 ahead of car_yaw.
- `src/GTMAIN/setting_slider_reset.c`, `setting_slider_row_draw`: `label = *(char **)meter;`
  Through the record the label load falls behind the rect stores and the bytes differ.
- `src/GTMAIN/tune_part_list.inc`, at file scope: `asm(".extern " XSTR(g_gtmain_menu_work_area) ", 1644")`
  Emitting a file-scope .extern size directive for g_gtmain_menu_work_area before the routine prevents GNU assembler GP-relaxation fragments from inserting a load-delay nop after the byte load.
- `src/GTMENU/menu_font_draw_char.c`, `menu_font_set_color`: `__asm__ ("swl %1, 0(%2)" : "=m"(*((unsigned char *)&g_gtmenu_ascii_font_color + offsetof(CVECTOR, b))) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_ascii_font_color + offsetof(CVECTOR, b)));`
  Swl at byte 2 writes bytes 0..2, the colour, and leaves the primitive code in byte 3; no C form found emits it.
- `src/GTMENU/page_init.c`, `page_widget_alloc`: `*(PageWidgetBox *)&widget->x = *box;`
  Copying a halfword-aligned RECT gives four halfword moves, not these two words.
- `src/GTOS/clip_poly_ft.c`, `clip_poly_ft`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`; `{`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_gt`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/frame_loop.c`, `frame_loop_exec`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes GCC 2.7.2 jump optimization to copy the exit test below the loop body.
- `src/GTOS/pad_act_update_port.c`, `pad_act_poll_all`: `int bufs;`
  As a pointer, the sum puts the base first in the addu.
- `src/common/clip_poly_flat.c`, `clip_poly_flat`: `__asm__ volatile ("ctc2 %0, $10" : : "r"(w1), "r"(v1));`; `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Balance global-alloc priority so v1 beats ctx ($a3 vs $t0).
- `src/lib/cd/sys.c`, at file scope: `extern u_char CD_status;`
  Declaring extern u_char CD_status causes the PSX SDK 3.7 compiler to emit an unsigned byte load matching the retail library object, whereas the signed int definition emits a word load.
- `src/lib/libpad/padcmd.c`, `_padLoadActInfo`: `if ((*(int (*)(void))_padFuncChkEng)() != 0)`
  The call passes no argument; passing pad compiles differently.

## Kept with the cause not established

Each construct below is in the source because the original's bytes need it: every plainer form tried compiles differently, and why the compiler needs this one is not established. It stays as written until its cause is found. (1)

- `src/GTMENU/carinfo_overlay.c`, at file scope: `void carinfo_draw(int ot);`
  The definition takes unsigned short; that prototype compiles differently here.

An explicit register pin (`__asm__` register specifier on a declaration) that forces register allocation rather than letting the compiler choose. (17 across 8 files: 16 compiler-steering pins across 7 files plus 1 BIOS `A(0x43)` trampoline pin in `src/common/exec_image.c`)

- `src/GTMAIN/ai_drive_race.c`, `ai_drive_race`: `register int dist_sq __asm__("$21");`; `register int spd0 __asm__("$18");`; `register int spd1 __asm__("$17");`
  Explicit register pins on dist_sq, spd0, and spd1 prevent GCC 2.7.2 global-alloc from reassigning saved registers under peak pressure in the AI steering and braking branches.
- `src/GTMAIN/ai_drive_race.c`, `ai_sample_lookahead`: `register int dx __asm__("$5");`; `register int dy __asm__("$4");`
  Global-alloc priority puts ay/min in $a0/$a1 before dx/dy without pins.
- `src/GTMAIN/car_camera_sort.inc` (included into `src/GTMAIN/championship_standings_draw.c`), `sort_car_by_camera_distance`: `register int dx __asm__("$4");`
  Pinning dx to $4 preserves GCC 2.7.2 register allocation across the camera-distance calculation after removing the dz pin.
- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `register CourseBlockSubdivVert *p0 __asm__("$6") = stk[0];`; `register unsigned int gt3_tag __asm__("$23") = 0x09000000;`; `register unsigned int s01 __asm__("$3");`
  Explicit register pins on p0, gt3_tag, and s01 preserve GCC 2.7.2 reload and global-alloc assignments under peak 24-GPR pressure, and the remaining tied and empty asm barriers prevent loop-invariant hoisting and sched2 load-ALU reordering across GTE transfers.
- `src/GTMAIN/scene_mesh_draw.c`, `subdiv_ft3`: `register SceneSubVert *p1 __asm__("$8") = stk[1];`
  Pinning p1 to $8 preserves GCC 2.7.2 register assignment in the subdivided flat-textured triangle helper.
- `src/GTMAIN/scene_mesh_draw.c`, `subdiv_ft4`: `register unsigned int s01 __asm__("$3");`
  Pinning s01 to $3 preserves GCC 2.7.2 register assignment in the subdivided flat-textured quad helper.
- `src/GTMAIN/scene_mesh_draw.c`, `draw_scene_mesh`: `register unsigned int cur_hdr __asm__("$3");`
  Pinning cur_hdr to $3 preserves packet-header allocation across passes, while the remaining tied and empty asm barriers stop GCC 2.7.2 loop-invariant hoisting and preserve instruction scheduling around GTE transfers.
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `register int nf_val __asm__("$23") = *(int *)&nofog_spill;`; `register int rtpt_flag __asm__("$17");`
  Explicit register pins on rtpt_flag and nf_val and the remaining tied and empty asm barriers preserve load order and register assignment across clipped scene mesh passes around GTE vertex saves.
- `src/GTMENU/kanji_vram_cache.c`, `init_kanji_vram_cache`: `register KanjiVramCacheBuf *tb __asm__("$6");`
- `src/common/draw_rect_outline.c`, `draw_rect_outline`: `register int y0 __asm__("$4") = w0 >> 16;`
  Pinning y0 to $4 preserves GCC 2.7.2 register allocation across the packed coordinate unpack and LINE_F2 vertex stores.
- `src/common/exec_image.c`, `exec_image`: `register int (*bios)(struct EXEC *, int, int) __asm__("$10");`
  Pinning bios to $10 implements the PlayStation BIOS A(0x43) vector dispatch convention ($t2 = 0xa0, $t1 = 0x43) inside the stack-copied Exec trampoline while main RAM is overwritten.

An empty inline assembly barrier or tied-operand steering shim that emits no instruction of its own and exists only to constrain the compiler. (155 source occurrences / 158 expanded sites across 22 files)

- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `__asm__ volatile ("" : "=r"(clut) : "0"(clut));`; `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(hd_cp) : "0"(hd_cp));`; `__asm__ volatile ("" : "=r"(pass_i6) : "0"(pass_i6));`; `__asm__ volatile ("" : "=r"(q) : "0"(q));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));`
- `src/GTMAIN/course_block_draw_clipped.c`, `draw_course_block_clipped`: `__asm__ ("" : "=r"(near_or_height) : "0"(near_or_height));`; `__asm__ ("" : "=r"(near_z) : "0"(near_z));`; `__asm__ ("" : "=r"(pass_count_flg) : "0"(pass_count_flg));`; `__asm__ ("" : "=r"(pass_flg_near_z) : "0"(pass_flg_near_z));`; `__asm__ ("" : : : "$23");`; `__asm__ volatile ("" : "=r"(ath) : "0"(ath));` (2 places); `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(idx) : "0"(idx));` (4 places); `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (4 places); `__asm__ volatile ("" : : : "memory");`; `__asm__ volatile ("");` (4 places)
- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `__asm__ ("" : "=r"(k4) : "0"(k4), "r"(k5));`; `__asm__ ("" : "=r"(lm) : "0"(lm), "r"(s));`; `__asm__ ("" : "=r"(q1) : "0"(q1), "r"(k2));`; `__asm__ ("" : : "r"(b0), "r"(b1));`; `__asm__ ("" : : "r"(l0), "r"(l1), "r"(l1), "r"(l1));`; `__asm__ volatile ("");`
  Same backward sched2 priority inversion on row 1.
- `src/GTMAIN/prize_screens.c`, `prize_result_init`: `__asm__("" : "=r"(menu) : "0"(&g_gtmain_prize_credit_screen));`
  An empty tied inline-assembly barrier on menu prevents GCC 2.7.2 CSE from collapsing base-plus-offset loads on g_gtmain_prize_credit_screen into direct symbol addresses.
- `src/GTMAIN/race_car_models_load.inc` (included into `src/GTMAIN/championship_standings_draw.c`), `load_race_car_models`: `__asm__("" : : "r"(q));`
  The input-only empty asm on q keeps the advanced pointer live across the call so GCC 2.7.2 combine does not fold the page advance into the argument copy.
- `src/GTMAIN/race_car_models_load.inc` (included into `src/GTMAIN/championship_standings_draw.c`), `tint_car_palette`: `__asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]));`
  Tied empty asm on the load temp (output texel, inputs '0'(texel) and 'r'(&s[x])) blocks cse.c's set-swap and combine's load-into-copy merge.
- `src/GTMAIN/race_cars_step.c`, `update_car_render_pose`: `__asm__ volatile ("" : "=r"(z_off) : "0"(z_off));`
  Block sched2 from hoisting m[1] ahead of -axle_midpoint_offset across the 3-cycle load-use delay.
- `src/GTMAIN/render_shadow_mesh.c`, `car_shadow_render`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
- `src/GTMAIN/scene_mesh_draw.c`, `subdiv_ft3`: `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));`; `__asm__ volatile ("" : "=r"(leaf_words) : "0"(leaf_words));`
- `src/GTMAIN/scene_mesh_draw.c`, `subdiv_ft4`: `__asm__ volatile ("" : "=r"(sot) : "0"(sot));`; `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(area) : "0"(area));`
- `src/GTMAIN/scene_mesh_draw.c`, `draw_scene_mesh`: `__asm__ volatile ("" : "=r"(pkt_len) : "0"(pkt_len));` (3 places); `__asm__ volatile ("");` (8 places)
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `subdiv_ft4_clipped`: `__asm__ volatile ("" : : : "memory");`
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `__asm__ volatile ("" : "=r"(first_vertex_offset) : "0"(first_vertex_offset));`; `__asm__ volatile ("" : "=r"(flg) : "0"(flg));`; `__asm__ volatile ("" : "=r"(ot_shared) : "0"(ot_shared));` (3 places); `__asm__ volatile ("" : "=r"(pass_flg) : "0"(pass_flg));`; `__asm__ volatile ("" : "=r"(pass_r14) : "0"(pass_r14));` (2 places); `__asm__ volatile ("" : "=r"(spkt) : "0"(spkt));`; `__asm__ volatile ("" : "=r"(vert_byte_off) : "0"(vert_byte_off));`; `__asm__ volatile ("" : "=r"(vertex_offset) : "0"(vertex_offset));` (2 places); `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (4 places)
- `src/GTMAIN/sky_draw_mesh.c`, `draw_sky_mesh`: `__asm__ volatile ("" : : "r"(0));` (1 source definition inside `SKY_QUAD_LOOP`, expanded at 4 call sites)
  Zero-input barriers inside SKY_QUAD_LOOP preserve the four dead zero moves across quad passes where plain loop-boundary rewrites drop them.
- `src/GTMAIN/tex_table_load_tims.c`, `tex_table_load_tims`: `__asm__ ("" : : "r" (name), "r" (i * 20));`
  The input-only empty barrier keeps both name and the 20-byte stride live across the pointer arithmetic so GCC 2.7.2 preserves the original loop induction register assignment and add order.
- `src/GTMAIN/tune_icon_menu_reset.c`, `setup_page_draw`: `__asm__ ("" : "=r"(y) : "0"(y) : "memory");`
  The tied memory barrier on y prevents GCC 2.7.2 CSE and sched2 from hoisting or folding the y coordinate addition across the border rectangle stores.
- `src/GTMENU/confirm_dialog.c`, `confirm_draw`: `__asm__ volatile ("");`
  Identical draw arms keep the same conversions and calls; the compiled conditional disappears, but removing it changes conversion register allocation and the height copy.
- `src/GTMENU/kanji_vram_cache.c`, `init_kanji_vram_cache`: `__asm__("" : "=r"(data) : "0"(data), "r"(cx));`; `__asm__("" : "=r"(tb_arg) : "0"(tb_arg));`
- `src/GTMENU/vs_screen.c`, `vs_read_card`: `__asm__("");`
  The empty barrier in the corrupt-save branch prevents GCC 2.7.2 jump2 from cross-jumping the error state and code assignments with sibling error arms.
- `src/GTOS/arcade_mode.c`, `arcade_load_assets`: `__asm__ volatile ("" : "=r"(table_base) : "0"(table_base));`
  The tied volatile inline-assembly barrier on table_base prevents GCC 2.7.2 CSE from folding the Western configuration base address into absolute loads.
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
- `src/GTOS/clip_poly_ft.c`, `clip_poly_ft`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (9 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (3 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_gt`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (5 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/model_draw_clipped.c`, `model_draw_clipped`: `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));` (2 places); `__asm__ volatile ("" : : : "memory");` (9 places); `__asm__ volatile ("" : : : "memory", "$23");` (3 places); `__asm__ volatile ("");`
  Pass-scoped locals and the remaining tied and empty memory barriers prevent GCC 2.7.2 backward sched2 from hoisting address calculations and flag loads ahead of dependent ctx packet stores in clipped model passes.
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `__asm__ volatile ("" : "=r"(sh_p1) : "0"(sh_p1));` (2 places); `__asm__ volatile ("" : : : "memory");` (15 places)
  Keeping volatile word accesses on ctx, cp, and poly together with cur_w0 and sh_p1 ordering fences preserves intact 32-bit vertex and packet transfers in the original sequence.
- `src/common/clip_poly_flat.c`, `clip_poly_flat`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (2 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
