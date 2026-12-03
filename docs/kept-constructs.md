# Constructs the original's bytes need

Some routines in this source keep C constructs or compiler constraints that ordinary C would not
write — for example, `int unused[4];` in `src/BOOT/region_screen.c` (`show_region_screen`) to
preserve an empty US stub's 16-byte stack frame. Each entry below stays because tested plainer
forms compiled to different bytes under the pinned compiler (which is a negative result about what
was tried, not a proof that no plainer C exists). Keep three categories distinct: an empty compiler
barrier emits no CPU instruction, a literal `nop` emits a real instruction substituting for
ordinary scheduling, and hardware COP2/GTE instructions (`include/gte_inline.h`, `include/psx_hw.h`)
have hardware effects and are not compiler-steering debt. The first list records entries with an
established cause; the second keeps entries whose cause is not yet established.

428 constructs in 124 routines: 48 whose cause is established and 380 whose cause is not.

## What the original has, and why

The original's frame keeps room for a local that no instruction touches: the source declares the local and does not use it. (19)

- `src/BOOT/region_screen.c`, `show_region_screen`: `int unused[4];`
  GCC 2.7.2 assigns the unused four-word automatic array a stack slot during RTL expansion without emitting body instructions, giving the empty US stub its original 16-byte stack frame.
- `src/GTMAIN/camera_build_horiz_planes.c`, `camera_build_horiz_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused six-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra 24 bytes of stack frame.
- `src/GTMAIN/camera_build_horiz_planes.c`, `camera_build_vert_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused six-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra 24 bytes of stack frame.
- `src/GTMAIN/car_grid_place.c`, `place_car_on_grid`: `int stack_pad[2];`
  An unused volatile integer local reserves the original 4-byte stack frame slot at sp+16 without emitting code.
- `src/GTMAIN/course_fog_lut.c`, `build_course_fog_lut`: `char unused[8];`
  GCC allocates the unused automatic array during expand and rounds the local area to eight bytes.
- `src/GTMAIN/engine_reverb.c`, `init_car_engine`: `int unused[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTMAIN/engine_torque_curve.c`, `engine_sample_dyno`: `int unused[2];`
  Keeping the pad array and single-pass power loop preserves the original layout and order.
- `src/GTMAIN/meter_point_rotate.c`, `rotate_meter_point`: `short v[2];`
  GCC 2.7.2 assigns the unused two-halfword automatic array a stack slot during RTL expansion without emitting body instructions, preserving the original 8-byte stack frame layout.
- `src/GTMAIN/setup_brake.c`, `setup_load_gear_ratios`: `int pad[2];`
  GCC 2.7.2 reserves a frame slot for the existing unused aggregate local; it remains a frame-layout stand-in pending recovery of the original locals.
- `src/GTMAIN/setup_row_gears_draw.c`, `setup_row_gears_draw`: `SetupRowBounds unused;`
  GCC allocates the unused local aggregate during declaration expansion without emitting instructions for it; removing it gives an 88-byte frame instead of 96.
- `src/GTMENU/camera_build_horiz_planes.c`, `camera_build_horiz_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused six-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra 24 bytes of stack frame.
- `src/GTMENU/camera_build_horiz_planes.c`, `camera_build_vert_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused six-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra 24 bytes of stack frame.
- `src/GTMENU/garage_pack_ids.c`, `garage_pack_car_ids`: `int frame_slots[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/car_code_index.c`, `car_code_index`: `int frame_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/car_code_index_eu.c`, `car_code_index`: `int stack_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/course_and_machine_eu.c`, `course_index`: `int stack_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/course_index.c`, `course_index`: `int stack_slots[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/part_mask.c`, `part_mask`: `char scratch[8];`
  With the landed guarded cursor loop and no scratch array, the default recipe matches every body instruction; only the 56-byte frame adjustment and save/restore offsets differ from the original 64-byte frame.
- `src/GTOS/tune_group_refresh_labels.c`, `tune_group_refresh_labels`: `char scratch[8];`
  GCC 2.7.2 assigns an unused eight-byte automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.

Both arms of a test are the same statements: the compiler keeps one copy of them and the test before it. (3)

- `src/GTMAIN/car_drivetrain.c`, `car_calc_drivetrain`: `if (lat > 0) {`
  Keeping both identical lateral-acceleration arms preserves the original branch layout and register schedule in GCC 2.7.2 where collapsing the test alters the emitted instructions.
- `src/GTMAIN/car_proximity.c`, `car_update_proximity`: `if (dy < dz) { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; } else { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; }`
  An extra assignment keeps the distance temporary from looking single-set to the first instruction scheduler so the large constant load is not hoisted to the top of the block.
- `src/GTMENU/menu_font_draw_amount_char.c`, `menu_font_draw_amount_char`: `if (mode == 0) { if (ch == ',') advance = 10; else advance = font->height - 2; } else { if (ch == ',') advance = 10; else advance = font->height - 2; }`
  Keeping both identical branches on mode == 0 preserves the original font-identifier load and branch layout that GCC 2.7.2 at -O1 does not collapse across separate nested conditionals.

One source serves every build: a construct that compiles to nothing in one build does work in another. (3)

- `src/GTMAIN/license_records_update.c`, `draw_license_test_records`: `int half;`; `int indent;`
  The layout temporaries indent and half are referenced in another regional build arm of this shared routine.
- `src/GTMAIN/prize_and_champion_screens.c`, `prize_result_init`: `char *title;`
  Empty tied inline-assembly barriers on the menu and Western title pointers prevent address folding from collapsing a base-plus-offset load into a direct symbol address.

A loop that runs once whose body alone compiles differently; kept because the target bytes require the loop structure, without claiming whether the original source wrote the loop explicitly or expanded a macro. (2)

- `src/GTMAIN/course_blocks_draw.c`, `draw_course_blocks`: `do { m11 = w->m.m[1][1]; m12 = w->m.m[1][2]; c0 = w->m.m[2][0]; } while (0);`
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMAIN/draw_record_row.c`, `draw_record_row`: `do { font_print_string(ot, maximum, y + 12, name); } while (0);`
  A single-iteration do-while wrapper around the name-render call preserves loop-depth weighting at global register allocation even though the constant-false backedge emits no instructions.

A jump the original takes where every loop and conditional tried compiles differently. (1)

- `src/GTOS/clear_info_course_card.c`, `clear_info_draw_course_card`: `goto nextColumn;`
  Backward goto nextColumn inside a single-iteration do-while(0) keeps loop weighting active for register allocation while preventing the loop optimizer from hoisting per-column fade and sprite base calculations.

A statement or declaration that leaves no instruction of its own but decides which registers hold the routine's values or the order of its instructions. (2)

- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `volatile long *lt;`
  Qualifying the translation pointer as volatile prevents GCC 2.7.2 sched2 from hoisting loads across preceding GTE coprocessor instructions, while the tied, volatile, and dead-input empty asm barriers preserve the original sched2 instruction order and local-alloc register weights.
- `src/GTMENU/carinfo_more_open_jp.c`, `carinfo_more_open_jp`: `volatile int *handler = &g_gtmenu_active_event_handler;`
  Routing the event-handler update through a volatile int pointer stops GCC 2.7.2 CSE from folding the access into separate %hi/%lo symbol references and changing the store sequence.

A test or loop the compiler removes whose presence still shapes the code around it. (1)

- `src/GTMAIN/camera_chase_intro.c`, `camera_update_driver`: `if (view) { view = result; }`
  In the landed Western path the guard on v6 assigns its existing value back to an otherwise dead local.

An operation and its inverse that compute nothing, which the original's code still reflects. (4)

- `src/GTMAIN/render_shadow_mesh.c`, `render_shadow_mesh`: `*(volatile int *)&mesh->bbox_max`; `*(volatile int *)&mesh->bbox_min`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around geometry coprocessor waits.
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `*(volatile int *)&mesh->bbox_max`; `*(volatile int *)&mesh->bbox_min`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around geometry coprocessor waits.

A declaration or form the original's code needs: each plainer one tried compiles differently. (13)

- `src/GTMAIN/camera_chase_intro.c`, `camera_place_car_angle`: `do {` (2 places)
  Both single-iteration do-while wrappers increase loop-depth reference weights during dataflow analysis so register allocation keeps the original register assignments and addition instruction.
- `src/GTMAIN/course_blocks_draw.c`, `draw_course_blocks`: `do {` (2 places)
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMAIN/race_car_models_load.c`, `load_race_car_models`: `s = (unsigned char *)(((unsigned)g_gtmain_session_settings + n) - n);`
  Adding and subtracting n prevents CSE from folding s + 10098/10102 into a constant symbol relocation.
- `src/GTMAIN/setting_slider_reset.c`, `setting_slider_row_draw`: `label = *(char **)meter;`
  Reading the label through a raw pointer cast keeps the label load scheduled ahead of the meter rectangle stores; reading the struct field lets the scheduler sink the load after those stores.
- `src/GTMENU/menu_font_set_color.c`, `menu_font_set_color`: `__asm__ ("swl %1, 0(%2)" : "=m"(((unsigned char *)&g_gtmenu_ascii_font_color)[2]) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_ascii_font_color + 2));`
  Inline unaligned store-word-left assembly writes the three colour bytes while leaving the primitive command byte untouched; no plain C expression emits that single partial-word store.
- `src/GTMENU/page_widget_alloc.c`, `page_widget_alloc`: `*(PageWidgetBox *)&widget->x = *box;`
  Copying through a word-aligned box record emits two 32-bit word moves; copying a halfword-aligned rectangle emits four 16-bit halfword moves.
- `src/GTMENU/part_row_matches_id.c`, `part_row_get_name_ref`: `return table_row(table, id, db) + *(unsigned char *)((int)&k_gtmenu_part_text_off_biased + table);`
  Adding the table index to the biased table address emits a direct symbol reference; subtracting the base index inside a plain subscript relocates against the read-only section instead.
- `src/GTOS/frame_loop_vsync_cb.c`, `frame_loop_exec`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes the jump pass to copy the exit test below the loop body.
- `src/GTOS/pad_act_poll_all.c`, `pad_act_poll_all`: `int bufs;`
  Holding the buffer base in an integer local preserves the retail register operand order in the emitted addition; a pointer variable places the base first.
- `src/GTOS/pad_update.c`, `gtos_pad_update`: `if ((one << slot) & present) {`
  GCC 2.7.2 recognizes memcpy with a constant 128-byte length and expands an inline block-move loop; the address-spelled helper keeps the call.
- `src/lib/libpad/padcmd.c`, `_padLoadActInfo`: `if ((*(int (*)(void))_padFuncChkEng)() != 0)`
  Calling _padFuncChkEng with no argument through an int (*)(void) cast reproduces the original Sony 4.2-patches LIBPAD call sequence, whereas a prototyped call passing pad compiles differently under the LIBPAD build flags.

## Kept with the cause not established

Each construct below is in the source because the original's bytes need it: every plainer form tried compiles differently, and why the compiler needs this one is not established. It stays as written until its cause is found. (118)

- `src/GTEND/stream_dat_locate.c`, `stream_dat_select_movie`: `clip = (MovieClip *)(movie * (int)sizeof(MovieClip) + (int)((SystemDat *)g_system_dat_buf)->movie_clips);`
  Offset + base integer add keeps clip in $a0.
- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `*(volatile unsigned int *)&p->rgb0` (2 places)
- `src/GTMAIN/course_block_draw_clipped.c`, `draw_course_block_clipped`: `*(volatile unsigned int *)&poly->rgb0` (2 places); `int flg;`; `unsigned int uv0;`
- `src/GTMAIN/course_objects_draw.c`, `draw_course_objects`: `char unused[8];`
  All non-frame rows match with the plain body; the original reserves eight additional stack bytes with no accesses.
- `src/GTMAIN/frustum_cull_points.c`, `frustum_cull_points`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.
- `src/GTMAIN/menu_slide_transition.c`, `menu_step_slide_transition`: `if (runner->slide_x < 0) { runner->slide = MENU_SCREEN_SLIDE_NONE; }`
- `src/GTMAIN/name_entry_init.c`, at file scope: `asm("\t.globl g_gtmain_speed_test_result_title_ptr\ng_gtmain_speed_test_result_title_ptr = speed_test_results_screen + 4\n");`
  speed_test_result_init stores the title through this scalar alias; through the field, GCC holds the field's address in a register across both stores.
- `src/GTMAIN/race_state_init.c`, `init_race_state`: `event_kind = *(unsigned char *)&g_gtmain_active_event_kind;`
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `*(volatile unsigned int *)&(((ScenePolyGT3 *)pass_r10)->rgb0)`; `*(volatile unsigned int *)&(poly->rgb[0])`
- `src/GTMAIN/sky_draw_mesh.c`, `draw_sky_mesh`: `COPY_UV3(c, pkt->uv0, pkt->uv1, pkt->uv2);, clip_poly_ft);`
- `src/GTMAIN/tune_part_list_init.c`, at file scope: `asm(".extern " XSTR(g_gtmain_menu_work_area) ", 1644");`
- `src/GTMENU/carinfo_event.c`, at file scope: `void car_preview_rotate_yaw(int);`
  The definition takes unsigned short; that prototype compiles differently here.
- `src/GTMENU/clip_and_light_poly.c`, `clip_poly_flat`: `*(volatile unsigned int *)&q->rgb`; `*(volatile unsigned int *)&q->sxy1`; `__asm__ volatile ("ctc2 %0, $10" : : "r"(w1), "r"(sh_v1_head));`; `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Balance global-alloc priority so v1 beats ctx ($a3 vs $t0).
- `src/GTMENU/draw_car_3d.c`, `draw_car_body_3d`: `*(volatile int *)&model->bbox_max`; `*(volatile int *)&model->bbox_min`; `*(volatile int *)&p1->cam_trans[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[2]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[4]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[6]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[8]`; `*(volatile unsigned int *)&p1->mv_mat[0]`; `*(volatile unsigned int *)&p1->mv_mat[2]`; `*(volatile unsigned int *)&p1->mv_mat[4]`; `*(volatile unsigned int *)&p1->mv_mat[6]`; `*(volatile unsigned int *)&p1->mv_mat[8]`
- `src/GTMENU/frustum_test_bbox.c`, `frustum_test_bbox_3d`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.
- `src/GTMENU/input_init.c`, `init_input`: `*(volatile unsigned short *)&r.h`; `*(volatile unsigned short *)&r.w`
  GCC 2.7.2 .rtl/.cse dumps show that plain reads of the inset width and height are initially emitted, then CSE removes both stack halfword loads and reuses the pre-store values.
- `src/GTMENU/upload_kanji_vram.c`, `upload_kanji_vram`: `int pad[2];`
- `src/GTOS/battle_2p_init_player_cars.c`, `battle_2p_update_player`: `int pad_sp[2];`
- `src/GTOS/camera_calc_h_planes.c`, `camera_calc_h_planes`: `int pad[6];`
- `src/GTOS/camera_calc_v_planes.c`, `camera_calc_v_planes`: `int pad[6];`
- `src/GTOS/car_body_render.c`, `car_body_render`: `*(volatile int *)&model->bbox_max`; `*(volatile int *)&model->bbox_min`; `*(volatile int *)&p1->cam_trans[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[2]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[4]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[6]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[8]`; `*(volatile unsigned int *)&p1->mv_mat[0]`; `*(volatile unsigned int *)&p1->mv_mat[2]`; `*(volatile unsigned int *)&p1->mv_mat[4]`; `*(volatile unsigned int *)&p1->mv_mat[6]`; `*(volatile unsigned int *)&p1->mv_mat[8]`
- `src/GTOS/clear_info_course_card.c`, `clear_information_draw`: `do { table = ot; } while (0);`
  Cc1 loop dump recognizes the single-iteration table copy as phony; it adds loop weighting to the ordering-table reference without covering the rectangle-address computation.
- `src/GTOS/clip_poly_flat.c`, `clip_poly_flat`: `*(volatile unsigned int *)&q->rgb`; `*(volatile unsigned int *)&q->sxy1`; `__asm__ volatile ("ctc2 %0, $10" : : "r"(w1), "r"(sh_v1_head));`; `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Balance global-alloc priority so v1 beats ctx ($a3 vs $t0).
- `src/GTOS/clip_poly_ft.c`, `clip_poly_ft`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`; `{`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `*(volatile unsigned char *)&pkt[7]`; `*(volatile unsigned int *)&q->rgb3`; `*(volatile unsigned int *)&va->rgb.w`; `*(volatile unsigned int *)&va->sxy`; `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_gt`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/fixed_sqrt.c`, `fixed_sqrt`: `int scratch[2];`
  GCC 2.7.2 reserves eight local bytes for the unused automatic array during RTL expansion.
- `src/GTOS/frustum_test_points.c`, `frustum_test_points`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.
- `src/GTOS/menu_pulse_accent_rgb.c`, `menu_slide_step`: `if (menu->slide_x < 0) { menu->slide = MENU_SCREEN_SLIDE_NONE; }`
- `src/GTOS/model_draw_clipped.c`, `model_draw_clipped`: `ENV_PASS_QUAD(ot_off_shared, ctx, f4_pkt, ot_e, sh_17_ptr, sh_25, flag, sh_24, poly_w0, v0, v1, v2, f4_restore, ;, ;);`; `ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ot_e, poly, sh_25, flag, sh_24, sh_quad_w0, v0, v1, v2, g4_restore, ;, ;);`; `ENV_PASS_QUAD(ot_off_shared, ctx, quad_pkt, ot_e, sh_12_poly, sh_25, sh_gt4flag_rgb, sh_24, sh_quad_w0, v0, v1, v2, gt4_restore, ;, ;);`; `ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, (unsigned int *)sh_17_ptr, poly, sh_24, flag, count, w0, f3_restore, ;, ;);`; `ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ot, ((ModelPolyGT3 *)sh_17_ptr), sh_25, flag, sh_24, w0, gt3_restore, ;, ;);`; `ENV_PASS_TRI(sz2, pass_all_and, ctx, tri_pkt, ot, poly, sh_25, flag, sh_24, w0, g3_restore, ;, ;);`; `int j;`; `int n_near;` (2 places); `int sw;` (2 places)
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `*(void * volatile *)&ctx->sub_head`; `*(volatile unsigned char *)&vp[1].tex.b.u`; `*(volatile unsigned char *)&vp[1].tex.b.v`; `*(volatile unsigned char *)&vp[4].tex.b.u`; `*(volatile unsigned char *)&vp[4].tex.b.v`; `*(volatile unsigned int *)&cp->w.rgb0`; `*(volatile unsigned int *)&cp->w.uv2`; `*(volatile unsigned int *)&ctx->sub_rgb0`; `*(volatile unsigned int *)&poly->nidx0`; `*(volatile unsigned int *)&poly->nidx1`; `*(volatile unsigned int *)&v3->w.xy` (4 places); `*(volatile unsigned int *)&v3->w.zp` (4 places); `GTE_SAVE_V012(ctx->sub_verts[3].pos, ctx->sub_verts[2].pos, ctx->sub_verts[0].pos);`; `GTE_SWC2_V(13, ctx->sub_verts[0].sxy);`; `GTE_SWC2_V(20, ((PolyG4Pkt *)pkt)->w.rgb1);`; `ModelVert *v1;`; `c2 = &vp[0];`; `ctx->pkt = (unsigned char *)sh_p2;`; `if ((unsigned short)(int)pass_v2 != 0) {`; `if (count != 0) {`; `int small;`; `prev &= 3;`; `sh_p2 = (void *)((PolyGT4Pkt *)sh_p2 + 1);`; `unsigned int cur_w0;`; `unsigned int env_mask = ctx->env_mask;`; `unsigned int ot_next;`; `}`; `} else {`
- `src/common/spu_set_transfer_mode.c`, `spu_set_transfer_mode`: `if ((unsigned int)mode >= 2) { trans_mode = 0; }`
- `src/lib/cd/bios.c`, `set_intr` (inlined): `static inline void set_intr(int i, u_char intr)`
- `src/lib/cd/sys.c`, at file scope: `extern u_char CD_status;`

An explicit register pin (`__asm__` register specifier on a declaration) that forces register allocation rather than letting the compiler choose. (32)

- `src/BOOT/active_pad_find.c`, `active_pad_find`: `register unsigned int id __asm__("$3") = packet[1];`; `register unsigned int type __asm__("$2") = id & 0xf0;`
- `src/GTEND/mdec_slice_next.c`, `mdec_slice_next`: `register char *next_base __asm__("$2");`; `register int left __asm__("$16") = m->slices_left - 1;`; `register int next __asm__("$2") = left - 1;`; `register int off __asm__("$5") = left * 0x1400;`
- `src/GTMAIN/ai_drive_race.c`, `ai_drive_race`: `register int dist_sq __asm__("$21");`; `register int over_spd __asm__("$2") = car->speed > spd0;`; `register int spd0 __asm__("$18");`; `register int spd1 __asm__("$17");`
- `src/GTMAIN/ai_sample_lookahead.c`, `ai_sample_lookahead`: `register int dx __asm__("$5");`; `register int dy __asm__("$4");`
  Pinning the coordinate deltas to explicit argument registers preserves the retail register assignment across the lookahead computation.
- `src/GTMAIN/car_camera_sort.c`, `sort_car_by_camera_distance`: `register int dx __asm__("$4");`; `register int dz __asm__("$6");`
  Inline division assembly emits the raw unchecked hardware divide without the divide-by-zero guard macro, and the explicit two-part address load keeps the retail list-head materialization.
- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `register SubdivVert *p0 __asm__("$6") = stk[0];`; `register unsigned int gt3_tag __asm__("$23") = 0x09000000;`; `register unsigned int s01 __asm__("$3");`
- `src/GTMAIN/scene_mesh_draw.c`, `draw_scene_mesh`: `register unsigned int cur_hdr __asm__("$3");`
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `register int nf_val __asm__("$23") = nofog_spill;`; `register int rtpt_flag __asm__("$17");`
- `src/GTMAIN/scroll_menu_input.c`, `scroll_menu_input`: `register unsigned char current __asm__("$16") = m->selected;`
  Pinning the menu and key-state pointers to explicit saved registers preserves the retail register assignment across the input handler.
- `src/GTMAIN/update_wheel_contacts.c`, `update_wheel_contacts`: `register int amp __asm__("$2") = wheel->ripple_amp;`
  Pinned register locals and direct query access preserve the register assignment and load placement around the wheel ripple division, though the exact original source form is still open.
- `src/GTMENU/cursor_save_bg.c`, `cursor_restore_bg`: `register MovePrim *q __asm__("$4");` (2 places)
- `src/GTMENU/cursor_save_bg.c`, `cursor_save_bg`: `register CursorBackupSprtPrim *q __asm__("$4");` (2 places)
- `src/GTMENU/init_kanji_vram_cache.c`, `init_kanji_vram_cache`: `register KanjiVramCacheBuf *tb __asm__("$6");`; `register unsigned short cx __asm__("$2");`
- `src/GTOS/arcade_mode.c`, `arcade_load_assets`: `register TextureSprite *spr __asm__("$16");`
- `src/GTOS/machine_select_update.c`, `machine_select_update`: `register signed char *p_c __asm__("$16") = g_gtos_car_sel_color_idx;`; `register signed char *p_tr __asm__("$16") = &g_gtos_car_sel_img_slot;`
- `src/GTOS/scroll_menu_reset.c`, `scroll_menu_poll`: `register unsigned char cur __asm__("$16") = m->selected;`

An empty inline assembly barrier or tied-operand steering shim that emits no instruction of its own and exists only to constrain the compiler. (228)

- `src/BOOT/iso_dir.c`, `iso_dir_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
  Orders independent global stores in GCC 2.7.2.
- `src/GTEND/cd_idle_sync_callback.c`, `spu_set_cd_vol_shift`: `__asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));`
- `src/GTEND/dir_lookup.c`, `dir_lookup_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
- `src/GTEND/mdec_slice_next.c`, `mdec_slice_next`: `__asm__("" : "=r"(next) : "0"(next));`
- `src/GTEND/spu_set_cd_enable.c`, `spu_set_cd_enable`: `__asm__("" : "=r"(spu) : "0"((unsigned short *)0x1f801c00));`
- `src/GTMAIN/atan2_short.c`, `atan2_short`: `__asm__("" : "=r"(oct) : "0"(oct));`
- `src/GTMAIN/car_render_pose.c`, `update_car_render_pose`: `__asm__ volatile ("" : "=r"(z_off) : "0"(z_off));`
  Block sched2 from hoisting m[1] ahead of -c418 across the 3-cycle load-use delay.
- `src/GTMAIN/car_update_body_pose.c`, `car_update_body_pose`: `__asm__ volatile ("");`
  Empty asm volatile after z_r = dr >> 12 is a sched1 barrier.
- `src/GTMAIN/cd_default_sync_cb.c`, `xa_set_cd_volume_shift`: `__asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));`
- `src/GTMAIN/copy_camera.c`, `copy_camera`: `__asm__("" : : : "memory");`
- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `__asm__ volatile ("" : "=r"(clut) : "0"(clut));`; `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(hd_cp) : "0"(hd_cp));`; `__asm__ volatile ("" : "=r"(pass_i6) : "0"(pass_i6));`; `__asm__ volatile ("" : "=r"(pass_subdiv_depth) : "0"(pass_subdiv_depth));`; `__asm__ volatile ("" : "=r"(pass_uv0_8) : "0"(pass_uv0_8));`; `__asm__ volatile ("" : "=r"(q) : "0"(q));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));`; `__asm__ volatile ("" : : : "memory");` (3 places)
- `src/GTMAIN/course_block_draw_clipped.c`, `draw_course_block_clipped`: `__asm__ ("" : "=r"(near_z) : "0"(near_z));`; `__asm__ ("" : "=r"(pass_count_flg) : "0"(pass_count_flg));`; `__asm__ ("" : "=r"(pass_flg_near_z) : "0"(pass_flg_near_z));`; `__asm__ ("" : "=r"(pass_ft4_nz_scr_h) : "0"(pass_ft4_nz_scr_h));`; `__asm__ volatile ("" : "=r"(ath) : "0"(ath));` (3 places); `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(idx) : "0"(idx));` (4 places); `__asm__ volatile ("" : "=r"(mask) : "0"(mask));`; `__asm__ volatile ("" : "=r"(near_z) : "0"(near_z));`; `__asm__ volatile ("" : "=r"(p), "=r"(srgb) : "0"(p), "1"(srgb));`; `__asm__ volatile ("" : "=r"(pass_ft3_flg_tpage) : "0"(pass_ft3_flg_tpage));`; `__asm__ volatile ("" : "=r"(tpage_hi) : "0"(tpage_hi));`; `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (2 places); `__asm__ volatile ("" : "=r"(verts_shared_p) : "0"(verts_shared_p));` (2 places); `__asm__ volatile ("" : : : "$23");`; `__asm__ volatile ("" : : : "memory");` (3 places); `__asm__ volatile ("");` (4 places)
- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `__asm__ ("" : "=r"(k4) : "0"(k4), "r"(k5));`; `__asm__ ("" : "=r"(lm) : "0"(lm), "r"(s));`; `__asm__ ("" : "=r"(q1) : "0"(q1), "r"(k2));`; `__asm__ ("" : : "r"(b0), "r"(b1));`; `__asm__ ("" : : "r"(l0), "r"(l1), "r"(l1), "r"(l1));`; `__asm__ volatile ("");`
  Same backward sched2 priority inversion on row 1.
- `src/GTMAIN/pause_menu_draw.c`, `draw_pause_menu`: `__asm__("" : "=r"(box) : "0"(&g_gtmain_pause_menu_box));`
  The repeated width measurement, tied box pointer barrier, and separate output pointer are retained because every plainer form alters the emitted instructions.
- `src/GTMAIN/prize_and_champion_screens.c`, `prize_result_init`: `__asm__("" : "=r"(menu) : "0"(menu));`; `__asm__("" : "=r"(title) : "0"(title));`
  Empty tied inline-assembly barriers on the menu and Western title pointers prevent address folding from collapsing a base-plus-offset load into a direct symbol address.
- `src/GTMAIN/race_car_models_load.c`, `load_race_car_models`: `__asm__("" : : "r"(q));`
- `src/GTMAIN/race_car_models_load.c`, `tint_car_palette`: `__asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]));`
  Tied empty asm on the load temp (output texel, inputs '0'(texel) and 'r'(&s[x])) blocks cse.c's set-swap and combine's load-into-copy merge.
- `src/GTMAIN/race_state_init.c`, `init_race_state`: `__asm__ ("" : "=r"(slot_p) : "0"(slot_p));` (2 places); `__asm__ volatile ("" : "=r"(session) : "0"((unsigned char *)g_gtmain_session_settings), "r"(event_kind));`
  o1_sched_hf folds base without barrier into 4 separate lui/lbu loads.
- `src/GTMAIN/render_shadow_mesh.c`, `render_shadow_mesh`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
- `src/GTMAIN/scene_mesh_draw.c`, `draw_scene_mesh`: `__asm__ ("" : "=r"(v1) : "0"(v1));`; `__asm__ ("" : "=r"(v2) : "0"(v2));`; `__asm__ volatile ("" : "=r"(pkt_len) : "0"(pkt_len));` (3 places); `__asm__ volatile ("");` (8 places)
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `__asm__ volatile ("" : "=r"(flg) : "0"(flg));`; `__asm__ volatile ("" : "=r"(ot_shared) : "0"(ot_shared));` (3 places); `__asm__ volatile ("" : "=r"(pass_flg) : "0"(pass_flg));`; `__asm__ volatile ("" : "=r"(pass_o0) : "0"(pass_o0));`; `__asm__ volatile ("" : "=r"(pass_r14) : "0"(pass_r14));` (2 places); `__asm__ volatile ("" : "=r"(pass_vert_off) : "0"(pass_vert_off));` (2 places); `__asm__ volatile ("" : "=r"(spkt) : "0"(spkt));`; `__asm__ volatile ("" : "=r"(tpage_hi) : "0"(tpage_hi));`; `__asm__ volatile ("" : "=r"(vert_byte_off) : "0"(vert_byte_off));`; `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (4 places)
- `src/GTMAIN/setup_row_gears_draw.c`, `setup_page_draw`: `__asm__ ("" : "=r"(y) : "0"(y) : "memory");`
- `src/GTMAIN/sky_draw_mesh.c`, `draw_sky_mesh`: `__asm__ ("" : "=r"(u2) : "0"(u2) : "memory");` (2 places); `__asm__ volatile ("" : : "r"(0));` (4 places)
- `src/GTMAIN/spu_enable_audio.c`, `spu_enable_audio`: `__asm__("" : "=r"(spu) : "0"(spu));`
  An empty inline-assembly barrier on the hardware base pointer stops common subexpression elimination from folding the base address plus 426 into an absolute memory address.
- `src/GTMAIN/spu_enable_audio.c`, `spu_enable_audio_west`: `__asm__ __volatile__("");`; `__asm__("" : "=r"(spu) : "0"(spu));`
  Two empty inline-assembly barriers keep the hardware base address live without folding into a constant or shifting the multiply registers.
- `src/GTMAIN/spu_set_cd_audio_enable.c`, `spu_set_cd_audio_enable`: `__asm__("" : "=r"(spu) : "0"((unsigned short *)0x1f801c00));`
- `src/GTMAIN/tex_table_load_tims.c`, `tex_table_load_tims`: `__asm__ ("" : : "r" (name), "r" (i * 20));`
- `src/GTMAIN/tune_icon_menu_reset.c`, `tune_icon_menu_draw`: `__asm__ ("" : "=r"(y) : "0"(y));`
  A zero-instruction inline-assembly barrier on the y coordinate prevents common subexpression elimination from replacing the third argument register with the longer-lived y register before the call.
- `src/GTMAIN/tune_pit_menu.c`, `tune_details_row_draw`: `__asm__ ("" : "=r" (c) : "0" (c));` (2 places); `__asm__ ("" : "=r" (sx0) : "0" (sx0));`; `__asm__ ("" : "=r" (sx1) : "0" (sx1));`; `__asm__ ("" : "=r" (sy) : "0" (sy));`
  In the Japanese build, an end-of-function volatile inline-assembly barrier with dead outputs marks three coordinate temporaries as assigned twice so the instruction scheduler leaves segment additions unboosted and fills the reload stall.
- `src/GTMAIN/vs_result_init.c`, `vs_result_init`: `__asm__("" : "=r"(screen) : "0"(&vs_result_screen));`; `__asm__("" : "=r"(title) : "0"(g_gtmain_loc_string_block + 0x76a));`
- `src/GTMENU/cd_dir_read.c`, `cd_dir_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
- `src/GTMENU/clip_and_light_poly.c`, `clip_poly_flat`: `__asm__ ("" : "=r"(sh_outp_vb) : "0"(sh_outp_vb), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (2 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTMENU/confirm_draw.c`, `confirm_draw`: `__asm__ volatile ("");`
  Identical draw arms keep the same conversions and calls; the compiled conditional disappears, but removing it changes conversion register allocation and the height copy.
- `src/GTMENU/cursor_hit_rects.c`, `cursor_snap_nearest_rect`: `__asm__ volatile("");`; `__asm__("" : : "r"(x));`
  The sched1 dump puts both centre sums before the empty volatile asm and both deltas after it.
- `src/GTMENU/draw_cached_glyph.c`, `draw_cached_glyph`: `__asm__("" : "=r"(state) : "0"(state));`
  An empty volatile inline-assembly barrier after computing the bottom coordinate prevents the first instruction scheduler from boosting the set-once addition and sinking it below the texture offset calculation.
- `src/GTMENU/fixed_atan2.c`, `fixed_atan2`: `__asm__("" : "=r"(oct) : "0"(oct));`
- `src/GTMENU/init_kanji_vram_cache.c`, `init_kanji_vram_cache`: `__asm__("" : "=r"(cy) : "0"(cy) : "memory");`; `__asm__("" : "=r"(data) : "0"(data));`; `__asm__("" : "=r"(tb_arg), "=r"(cx) : "0"(tb_arg), "1"(cx));`
- `src/GTMENU/load_car.c`, `load_car_preview_slots`: `__asm__("" : "=r"(p) : "0"(p));`
- `src/GTMENU/page_widget_check.c`, `page_widget_check_active`: `__asm__("" : "=r"(ret) : "0"(ret));`
- `src/GTMENU/render_ctx_set_camera.c`, `render_ctx_set_camera`: `__asm__("" : : : "memory");`
- `src/GTMENU/vs_screen_update.c`, `vs_read_card`: `__asm__("");`
- `src/GTOS/arcade_mode.c`, `arcade_load_assets`: `__asm__ volatile ("" : "=r"(table_base) : "0"(table_base));`
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
- `src/GTOS/clip_poly_flat.c`, `clip_poly_flat`: `__asm__ ("" : "=r"(sh_outp_vb) : "0"(sh_outp_vb), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (2 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/clip_poly_ft.c`, `clip_poly_ft`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (9 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (3 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_gt`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (5 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/copy_camera.c`, `copy_camera`: `__asm__("" : : : "memory");`
- `src/GTOS/fixed_atan2.c`, `fixed_atan2`: `__asm__("" : "=r"(oct) : "0"(oct));`
- `src/GTOS/iso_dir_walk.c`, `iso_dir_walk_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
- `src/GTOS/machine_select_update.c`, `machine_select_update`: `__asm__("" : "=r"(c0) : "0"(c0));`; `__asm__("" : "=r"(car) : "0"(car));`
- `src/GTOS/model_draw_clipped.c`, `model_draw_clipped`: `__asm__ volatile ("" : "=r"(_arg) : "0"(_arg) : "$23");` (8 places); `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));` (2 places); `__asm__ volatile ("" : : : "memory");` (9 places); `__asm__ volatile ("" : : : "memory", "$23");` (3 places); `__asm__ volatile ("");`
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `__asm__ volatile ("" : "=r"( sh_p1 ) : "0"( sh_p1 )) ;` (2 places); `__asm__ volatile ("" : : : "memory") ;` (15 places)
- `src/GTOS/pad_config_input.c`, `pad_draw_steer_binding`: `__asm__ volatile ("");`
- `src/GTOS/spu_set_cd_enable.c`, `spu_set_cd_enable`: `__asm__("" : "=r"(spu) : "0"((unsigned short *)0x1f801c00));`
- `src/GTOS/spu_set_cd_volume.c`, `spu_set_cd_volume`: `__asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));`

Inline assembly substituting for ordinary C operations rather than hardware-only instructions. (2)

- `src/GTMENU/draw_car_3d.c`, `draw_car_body_3d`: `__asm__ volatile ( "nop" ) ;` (2 places)
