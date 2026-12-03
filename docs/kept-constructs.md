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

391 constructs in 114 routines: 140 whose cause is established and 251 whose cause is not.

## What the original has, and why

The original's frame keeps room for a local that no instruction touches: the source declares the local and does not use it. (19)

- `src/BOOT/region_screen.c`, `show_region_screen`: `int unused[4];`
  This unused local gives the routine its 16-byte stack frame.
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
- `src/GTMAIN/race_sfx.c`, `init_car_engine`: `int unused[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTMAIN/setup_brake.c`, `setup_load_gear_ratios`: `int pad[2];`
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
  GCC 2.7.2 assigns an unused eight-byte automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/common/camera_build_horiz_planes.c`, `camera_build_horiz_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra frame bytes.
- `src/common/camera_build_horiz_planes.c`, `camera_build_vert_planes`: `int frame_pad[6];`
  GCC 2.7.2 assigns the unused automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra frame bytes.

Both arms of a test are the same statements: the compiler keeps one copy of them and the test before it. (3)

- `src/GTMAIN/car_proximity.c`, `car_update_proximity`: `if (dy < dz) { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; } else { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; }`
  An extra assignment keeps the distance temporary from looking single-set to the first instruction scheduler so the large constant load is not hoisted to the top of the block.
- `src/GTMAIN/tire_slip_physics.c`, `car_calc_drivetrain`: `break;`
  Keeping both identical lateral-acceleration arms preserves the original branch layout and register schedule in GCC 2.7.2 where collapsing the test alters the emitted instructions.
- `src/GTMENU/menu_font_draw_char.c`, `menu_font_draw_amount_char`: `if (mode == 0) { if (ch == ',') advance = 10; else advance = font->pitch - 2; } else { if (ch == ',') advance = 10; else advance = font->pitch - 2; }`
  Keeping both identical branches on mode == 0 preserves the original font-identifier load and branch layout that GCC 2.7.2 at -O1 does not collapse across separate nested conditionals.

One source serves every build: a construct that compiles to nothing in one build does work in another. (3)

- `src/GTMAIN/license_records_update.c`, `draw_license_test_records`: `int half;`; `int indent;`
  The layout temporaries indent and half are referenced in another regional build arm of this shared routine.
- `src/GTMAIN/prize_screens.c`, `prize_result_init`: `char *title;`
  Empty tied inline-assembly barriers on the menu and Western title pointers prevent address folding from collapsing a base-plus-offset load into a direct symbol address.

A loop that runs once whose body alone compiles differently; kept because the target bytes require the loop structure, without claiming whether the original source wrote the loop explicitly or expanded a macro. (6)

- `src/GTMAIN/course_blocks_draw.c`, `draw_course_blocks`: `do { m11 = w->m.m[1][1]; m12 = w->m.m[1][2]; c0 = w->m.m[2][0]; } while (0);`
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMAIN/draw_record_row.c`, `draw_record_row`: `do { font_print_string(ot, maximum, y + 12, name); } while (0);`
  A single-iteration do-while wrapper around the name-render call preserves loop-depth weighting at global register allocation even though the constant-false backedge emits no instructions.
- `src/GTMAIN/frustum_cull_points.c`, `frustum_cull_points`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.
- `src/GTMENU/frustum_test_bbox.c`, `frustum_cull_points`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.
- `src/GTOS/clear_information.c`, `clear_information_draw`: `do { table = ot; } while (0);`
  Raises ot global-alloc priority above hoisted alpha >> 1 so ot stays in $s6.
- `src/GTOS/frustum_test_points.c`, `frustum_cull_points`: `do { or_mask = 0; and_mask = ~0u; } while (0);`
  Raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc.

A jump the original takes where every loop and conditional tried compiles differently. (1)

- `src/GTOS/clear_information.c`, `clear_info_draw_course_card`: `goto nextColumn;`
  Backward goto nextColumn inside a single-iteration do-while(0) keeps loop weighting active for register allocation while preventing the loop optimizer from hoisting per-column fade and sprite base calculations.

A statement or declaration that leaves no instruction of its own but decides which registers hold the routine's values or the order of its instructions. (33)

- `src/GTMAIN/course_block_draw_clipped.c`, `draw_course_block_clipped`: `int flg;`; `unsigned int uv0;`
  Volatile rgb0 casts and explicit flg and uv0 locals preserve packed packet stores and register lifetimes, while empty and tied barriers prevent GCC 2.7.2 loop hoisting, sched2 reordering across GTE saves, and $s7 spill rematerialization drift.
- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `volatile long *lt;`
  Qualifying the translation pointer as volatile prevents GCC 2.7.2 sched2 from hoisting loads across preceding GTE coprocessor instructions, while the tied, volatile, and dead-input empty asm barriers preserve the original sched2 instruction order and local-alloc register weights.
- `src/GTMAIN/sky_draw_mesh.c`, `draw_sky_mesh`: `COPY_UV3(c, pkt->uv0, pkt->uv1, pkt->uv2);, clip_poly_ft);`
  The four zero-input empty barriers preserve retail dead zero-register moves that flow analysis otherwise eliminates in SKY_QUAD_LOOP, while the tied u2 memory barriers keep backward sched2 from hoisting pkt UV loads ahead of packet stores.
- `src/GTMENU/carinfo_more_open_jp.c`, `carinfo_more_open_jp`: `volatile int *handler = (volatile int *)&g_gtmenu_active_event_handler;`
  Routing the event-handler update through a volatile int pointer stops GCC 2.7.2 CSE from folding the access into separate %hi/%lo symbol references and changing the store sequence.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `*(volatile unsigned char *)&pkt[7]`; `*(volatile unsigned int *)&q->rgb3`; `*(volatile unsigned int *)&va->rgb.w`; `*(volatile unsigned int *)&va->sxy`
  The zero-input nop GTE opcode triggers the dead zero move before LCV0, the out_base barrier raises out_base priority above plane in global-alloc, and the empty volatile barriers stop backward sched2 from hoisting shift-and-byte-store chains or pointer moves ahead of pkt and rgb packet writes.
- `src/GTOS/model_draw_clipped.c`, `model_draw_clipped`: `GTE_LWC2(3, ctx->u304.clip.v[1].pos.w.zp););`; `clip_poly_g(ctx);`; `env_flag &= cur_w0;`; `if (pass_flip_cull != 0) near_opz = -near_opz;`; `int j;`; `int n_near;` (2 places); `int sw;` (2 places); `max_z = clip_backface_test(ctx) ^ quad_flip;`
  The pass locals and $23-clobbering memory barriers prevent GCC 2.7.2 backward sched2 from hoisting address calculations and flag loads ahead of dependent ctx packet stores and preserve $s7 register reservation across environment-mapped passes.
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `*(volatile unsigned int *)&poly->nidx0`; `*(volatile unsigned int *)&poly->nidx1`; `*(volatile unsigned int *)&v3->w.xy` (4 places); `*(volatile unsigned int *)&v3->w.zp` (4 places); `unsigned int cur_w0;`
  Volatile ctx, poly, and tex vertex and packet word accesses preserve intact 32-bit loads and stores, and the empty memory and tied sh_p1 barriers prevent GCC 2.7.2 backward sched2 from hoisting pointer increments and UV loads ahead of dependent polygon stores.
- `src/common/clip_poly_flat.c`, `clip_poly_flat`: `*(volatile unsigned int *)&q->rgb`; `*(volatile unsigned int *)&q->sxy1`
  The zero-input nop GTE opcode reproduces the dead zero move before LCV0, the ctc2 extra input balances global-alloc priority so v1 outranks ctx, the out_base and sh_outp_vb barriers preserve global-alloc priority over plane and anchor vert_pool ahead of out_p++ in backward sched2, and volatile rgb and sxy1 packet accesses keep intact word stores.
- `src/common/spu_set_transfer_mode.c`, `spu_set_transfer_mode`: `if ((unsigned int)mode >= 2) { trans_mode = 0; }`
  Repeating the unsigned range check keeps the comparison predicate live across basic blocks until jump2 folds it, letting GCC 2.7.2 global-alloc preserve the original register assignments.

A test or loop the compiler removes whose presence still shapes the code around it. (3)

- `src/GTMAIN/menu_slide_transition.c`, `menu_step_slide_transition`: `if (runner->slide_x < 0) { runner->slide = MENU_SCREEN_SLIDE_NONE; }`
  GCC 2.7.2 jump2 cross-jumps the horizontal and vertical slide-reset tails onto one shared store, so removing or making the horizontal test unconditional alters the branch to that shared tail.
- `src/GTMAIN/race_camera.c`, `camera_update_driver`: `if (view) { view = result; }`
  In the landed Western path the guard on v6 assigns its existing value back to an otherwise dead local.
- `src/GTOS/menu_pulse_accent_rgb.c`, `menu_slide_step`: `if (menu->slide_x < 0) { menu->slide = MENU_SCREEN_SLIDE_NONE; }`
  GCC 2.7.2 jump2 cross-jumps the horizontal and vertical slide-reset tails onto one shared store, so removing or making the horizontal test unconditional alters the branch to that shared tail.

A declaration nothing uses whose presence still changes how the compiler lays out the routine. (1)

- `src/GTOS/fixed_sqrt.c`, `fixed_sqrt`: `int scratch[2];`
  GCC 2.7.2 reserves eight local stack bytes for the unused automatic array during RTL expansion, keeping the original stack-adjustment delay slots instead of folding the leaf routine frameless.

An operation and its inverse that compute nothing, which the original's code still reflects. (46)

- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `*(volatile unsigned int *)&p->rgb0` (2 places)
  Volatile rgb0 word casts preserve intact 32-bit packet color writes, explicit register pins hold p0, gt3_tag, and s01 where reload and global-alloc reassign registers at peak 24-GPR pressure, and empty barriers prevent loop-invariant hoisting and sched2 load-ALU reordering across GTE transfers.
- `src/GTMAIN/course_block_draw_clipped.c`, `draw_course_block_clipped`: `*(volatile unsigned int *)&poly->rgb0` (2 places)
  Volatile rgb0 casts and explicit flg and uv0 locals preserve packed packet stores and register lifetimes, while empty and tied barriers prevent GCC 2.7.2 loop hoisting, sched2 reordering across GTE saves, and $s7 spill rematerialization drift.
- `src/GTMAIN/render_shadow_mesh.c`, `car_shadow_render`: `*(volatile int *)&mesh->bbox_max`; `*(volatile int *)&mesh->bbox_min`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around geometry coprocessor waits.
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `*(volatile unsigned int *)&(((ScenePolyGT3 *)pass_r10)->rgb0)`; `*(volatile unsigned int *)&(poly->rgb[0])`
  Pinning nf_val to $23 and rtpt_flag to $17 matches GCC 2.7.2 reload $s7 spill-register selection under 24-GPR pressure, while volatile rgb and rgb0 casts and tied barriers prevent sched2 from reordering ctx->verts loads ahead of GTE vertex-save instructions.
- `src/GTMENU/draw_car_3d.c`, `draw_car_body_3d`: `*(volatile int *)&model->bbox_max`; `*(volatile int *)&model->bbox_min`; `*(volatile int *)&p1->cam_trans[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[2]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[4]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[6]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[8]`; `*(volatile unsigned int *)&p1->mv_mat[0]`; `*(volatile unsigned int *)&p1->mv_mat[2]`; `*(volatile unsigned int *)&p1->mv_mat[4]`; `*(volatile unsigned int *)&p1->mv_mat[6]`; `*(volatile unsigned int *)&p1->mv_mat[8]`
  Volatile word casts on bbox_min, bbox_max, cam_trans, mv_mat, and env_mat force intact paired 32-bit word loads across GTE register transfers and prevent GCC 2.7.2 CSE and sched2 from splitting or hoisting the matrix loads.
- `src/GTMENU/input_init.c`, `init_input`: `*(volatile unsigned short *)&r.h`; `*(volatile unsigned short *)&r.w`
  Qualified volatile reads of the inset width and height prevent GCC 2.7.2 CSE from reusing the pre-store values and preserve both original stack halfword loads.
- `src/GTOS/car_body_render.c`, `car_body_render`: `*(volatile int *)&model->bbox_max`; `*(volatile int *)&model->bbox_min`; `*(volatile int *)&p1->cam_trans[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[0]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[2]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[4]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[6]`; `*(volatile unsigned int *)&ctx->u936.ms.env_mat[8]`; `*(volatile unsigned int *)&p1->mv_mat[0]`; `*(volatile unsigned int *)&p1->mv_mat[2]`; `*(volatile unsigned int *)&p1->mv_mat[4]`; `*(volatile unsigned int *)&p1->mv_mat[6]`; `*(volatile unsigned int *)&p1->mv_mat[8]`
  Volatile word casts on bbox_min, bbox_max, cam_trans, mv_mat, and env_mat force intact paired 32-bit word loads across GTE register transfers and prevent GCC 2.7.2 CSE and sched2 from splitting or hoisting the matrix loads.
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `*(volatile int *)&mesh->bbox_max`; `*(volatile int *)&mesh->bbox_min`
  Volatile word loads on bbox_min and bbox_max keep the paired x and y words loaded intact before extracting coordinates, while the empty asm fences preserve instruction scheduling around geometry coprocessor waits.
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `*(void * volatile *)&ctx->sub_head`; `*(volatile unsigned char *)&vp[1].uv.b.u`; `*(volatile unsigned char *)&vp[1].uv.b.v`; `*(volatile unsigned char *)&vp[4].uv.b.u`; `*(volatile unsigned char *)&vp[4].uv.b.v`; `*(volatile unsigned int *)&cp->w.rgb0`; `*(volatile unsigned int *)&cp->w.uv2`; `*(volatile unsigned int *)&ctx->sub_rgb0`
  Volatile ctx, poly, and tex vertex and packet word accesses preserve intact 32-bit loads and stores, and the empty memory and tied sh_p1 barriers prevent GCC 2.7.2 backward sched2 from hoisting pointer increments and UV loads ahead of dependent polygon stores.

A declaration or form the original's code needs: each plainer one tried compiles differently. (25)

- `src/GTEND/credits_init.c`, `stream_dat_select_movie`: `clip = (MovieClip *)(movie * (int)sizeof(MovieClip) + (int)((SystemDat *)g_system_dat_buf)->movie_clips);`
  Offset + base integer add keeps clip in $a0.
- `src/GTMAIN/course_blocks_draw.c`, `draw_course_blocks`: `do {` (2 places)
  Single-iteration do-while blocks around m10, m11, and w0 keep GCC 2.7.2 loop-note scheduling boundaries between the matrix halfword loads, stores, and word loads.
- `src/GTMAIN/name_entry_init.c`, at file scope: `asm("\t.globl g_gtmain_speed_test_result_title_ptr\ng_gtmain_speed_test_result_title_ptr = speed_test_results_screen + 4\n");`
  speed_test_result_init stores the title through this scalar alias; through the field, GCC holds the field's address in a register across both stores.
- `src/GTMAIN/race_camera.c`, `camera_place_car_angle`: `do {` (2 places)
  Preserves GCC 2.7.2 register priority so fov stays in $s1 ahead of car_yaw.
- `src/GTMAIN/race_car_models_load.c`, `load_race_car_models`: `s = (unsigned char *)(((unsigned)g_gtmain_session_settings + n) - n);`
  Adding and subtracting n prevents CSE from folding s + 10098/10102 into a constant symbol relocation.
- `src/GTMAIN/race_grid_init.c`, `init_race_state`: `event_kind = *(unsigned char *)&g_gtmain_active_event_kind;`
  Reading event_kind through an unsigned byte pointer cast and placing tied barriers on session and slot_p prevent GCC 2.7.2 CSE from folding global base pointers into separate absolute loads across the session and player-slot reads.
- `src/GTMAIN/setting_slider_reset.c`, `setting_slider_row_draw`: `label = *(char **)meter;`
  Through the record the label load falls behind the rect stores and the bytes differ.
- `src/GTMAIN/tune_part_list.c`, at file scope: `asm(".extern " XSTR(g_gtmain_menu_work_area) ", 1644");`
  Emitting a file-scope .extern size directive for g_gtmain_menu_work_area before the routine prevents GNU assembler GP-relaxation fragments from inserting a load-delay nop after the byte load.
- `src/GTMENU/car_part_lookup.c`, `part_row_get_name_ref`: `return table_row(table, id, db) + *(unsigned char *)((int)&k_gtmenu_part_text_off_biased + table);`
  Indexing k_gtmenu_part_text_offsets[table - 15] relocates against the section and moves the data.
- `src/GTMENU/carinfo_command.c`, at file scope: `void car_preview_rotate_yaw(int yaw_delta);`
  The definition takes unsigned short; that prototype compiles differently here.
- `src/GTMENU/menu_font_draw_char.c`, `menu_font_set_color`: `__asm__ ("swl %1, 0(%2)" : "=m"(((unsigned char *)&g_gtmenu_ascii_font_color)[2]) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_ascii_font_color + 2));`
  Swl at byte 2 writes bytes 0..2, the colour, and leaves the primitive code in byte 3; no C form found emits it.
- `src/GTMENU/page_widget_alloc.c`, `page_widget_alloc`: `*(PageWidgetBox *)&widget->x = *box;`
  Copying a halfword-aligned RECT gives four halfword moves, not these two words.
- `src/GTOS/clip_poly_ft.c`, `clip_poly_ft`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`; `{`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_gt`: `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Unused zero input triggers the dead move $25, $0 emitted before LCV0.
- `src/GTOS/frame_loop.c`, `frame_loop_exec`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes the jump pass to copy the exit test below the loop body.
- `src/GTOS/pad_act_update_port.c`, `pad_act_poll_all`: `int bufs;`
  As a pointer, the sum puts the base first in the addu.
- `src/GTOS/pad_update.c`, `gtos_pad_update`: `if ((one << slot) & present) {`
  With a literal 1, combine rewrites the test as (present >> slot) & 1.
- `src/common/clip_poly_flat.c`, `clip_poly_flat`: `__asm__ volatile ("ctc2 %0, $10" : : "r"(w1), "r"(sh_v1_head));`; `__asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));`
  Balance global-alloc priority so v1 beats ctx ($a3 vs $t0).
- `src/lib/cd/sys.c`, at file scope: `extern u_char CD_status;`
  Declaring extern u_char CD_status causes the PSX SDK 3.7 compiler to emit an unsigned byte load matching the retail library object, whereas the signed int definition emits a word load.
- `src/lib/libpad/padcmd.c`, `_padLoadActInfo`: `if ((*(int (*)(void))_padFuncChkEng)() != 0)`
  The call passes no argument; passing pad compiles differently.

## Kept with the cause not established

An explicit register pin (`__asm__` register specifier on a declaration) that forces register allocation rather than letting the compiler choose. (32)

- `src/BOOT/active_pad_find.c`, `active_pad_find`: `register unsigned int id __asm__("$3") = packet[1];`; `register unsigned int type __asm__("$2") = id & 0xf0;`
  Pinning id to $3 and type to $2 prevents GCC 2.7.2 local-alloc from swapping the packet-byte load and mask registers across the neGcon and digital pad type test.
- `src/GTEND/mdec_slice_stop.c`, `mdec_slice_next`: `register char *next_base __asm__("$2");`; `register int left __asm__("$16") = m->slices_left - 1;`; `register int next __asm__("$2") = left - 1;`; `register int off __asm__("$5") = left * 0x1400;`
  Explicit register pins on left, off, next, and next_base plus the tied next barrier preserve GCC 2.7.2 register allocation and address-addition order across the LoadImage and DecDCTout slice handoff.
- `src/GTMAIN/ai_drive_race.c`, `ai_drive_race`: `register int dist_sq __asm__("$21");`; `register int over_spd __asm__("$2") = car->fwd_speed > spd0;`; `register int spd0 __asm__("$18");`; `register int spd1 __asm__("$17");`
  Explicit register pins on dist_sq, spd0, spd1, and over_spd prevent GCC 2.7.2 global-alloc from reassigning saved and temporary registers under peak pressure in the AI steering and braking branches.
- `src/GTMAIN/ai_sample_lookahead.c`, `ai_sample_lookahead`: `register int dx __asm__("$5");`; `register int dy __asm__("$4");`
  Global-alloc priority puts ay/min in $a0/$a1 before dx/dy without pins.
- `src/GTMAIN/car_camera_sort.c`, `sort_car_by_camera_distance`: `register int dx __asm__("$4");`; `register int dz __asm__("$6");`
  Inline division assembly emits the raw unchecked hardware divide without the divide-by-zero guard macro, and the explicit two-part address load keeps the retail list-head materialization.
- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `register CourseBlockSubdivVert *p0 __asm__("$6") = stk[0];`; `register unsigned int gt3_tag __asm__("$23") = 0x09000000;`; `register unsigned int s01 __asm__("$3");`
  Volatile rgb0 word casts preserve intact 32-bit packet color writes, explicit register pins hold p0, gt3_tag, and s01 where reload and global-alloc reassign registers at peak 24-GPR pressure, and empty barriers prevent loop-invariant hoisting and sched2 load-ALU reordering across GTE transfers.
- `src/GTMAIN/scene_mesh_draw.c`, `draw_scene_mesh`: `register unsigned int cur_hdr __asm__("$3");`
  Pinning cur_hdr to $3 preserves packet-header allocation across passes, while tied v1, v2, and pkt_len barriers stop GCC 2.7.2 global-alloc from swapping v0 and v1 across GT3 loop initialization and prevent loop-invariant hoisting of packet-length constants.
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `register int nf_val __asm__("$23") = nofog_spill;`; `register int rtpt_flag __asm__("$17");`
  Pinning nf_val to $23 and rtpt_flag to $17 matches GCC 2.7.2 reload $s7 spill-register selection under 24-GPR pressure, while volatile rgb and rgb0 casts and tied barriers prevent sched2 from reordering ctx->verts loads ahead of GTE vertex-save instructions.
- `src/GTMAIN/scroll_menu_height.c`, `scroll_menu_input`: `register unsigned char current __asm__("$16") = m->selected;`
  Pinning the menu and key-state pointers to explicit saved registers preserves the retail register assignment across the input handler.
- `src/GTMAIN/wheel_contacts.c`, `update_wheel_contacts`: `register int amp __asm__("$2") = wheel->ripple_amp;`
  Pinned register locals and direct query access preserve the register assignment and load placement around the wheel ripple division, though the exact original source form is still open.
- `src/GTMENU/cursor_save_bg.c`, `cursor_restore_bg`: `register DrMovePrim *q __asm__("$4");`
  Pinning q to $4 preserves the packet base pointer register assignment across the unaligned ordering-table link and primitive field stores.
- `src/GTMENU/cursor_save_bg.c`, `cursor_save_bg`: `register DrMovePrim *q __asm__("$4");`
  Pinning q to $4 preserves the packet base pointer register assignment across the unaligned ordering-table link and primitive field stores.
- `src/GTMENU/kanji_vram_cache.c`, `init_kanji_vram_cache`: `register KanjiVramCacheBuf *tb __asm__("$6");`; `register unsigned short cx __asm__("$2");`
- `src/GTOS/arcade_mode.c`, `arcade_load_assets`: `register TextureSprite *spr __asm__("$16");`
  Pinning spr to $16 holds the bonus-course sprite cursor across the load_tim loop, while the tied volatile barrier on table_base prevents GCC 2.7.2 CSE from folding the configuration base address into absolute loads.
- `src/GTOS/machine_select_update.c`, `machine_select_update`: `register signed char *p_c __asm__("$16") = g_gtos_car_sel_color_idx;`; `register signed char *p_tr __asm__("$16") = &g_gtos_car_sel_img_slot[0];`
- `src/GTOS/scroll_menu_reset.c`, `scroll_menu_input`: `register unsigned char cur __asm__("$16") = m->selected;`
  Pinning cur to $16 prevents GCC 2.7.2 global-alloc from swapping the saved selected-index register with the menu and pad pointers across the selection handler.
- `src/common/draw_rect_outline.c`, `draw_rect_outline`: `register int y0 __asm__("$4") = w0 >> 16;`
- `src/common/exec_image.c`, `exec_image`: `register int (*bios)(struct EXEC *, int, int) __asm__("$10");`

An empty inline assembly barrier or tied-operand steering shim that emits no instruction of its own and exists only to constrain the compiler. (219)

- `src/BOOT/cd_io.c`, `iso_dir_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
  Empty volatile memory barriers prevent GCC 2.7.2 sched2 from reordering the independent LBA and directory path or buffer global stores.
- `src/GTEND/cd_read.c`, `spu_set_cd_vol_shift`: `__asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));`
  The tied volatile empty barrier on spu prevents GCC 2.7.2 CSE from folding the SPU register base plus offset into absolute addresses across the paired CD volume writes.
- `src/GTEND/dir_lookup.c`, `dir_lookup_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
  Empty volatile memory barriers prevent GCC 2.7.2 sched2 from reordering the independent LBA and directory path or buffer global stores.
- `src/GTEND/mdec_slice_stop.c`, `mdec_slice_next`: `__asm__("" : "=r"(next) : "0"(next));`
  Explicit register pins on left, off, next, and next_base plus the tied next barrier preserve GCC 2.7.2 register allocation and address-addition order across the LoadImage and DecDCTout slice handoff.
- `src/GTMAIN/car_aero_pose.c`, `car_update_body_pose`: `__asm__ volatile ("");`
  Empty asm volatile after z_r = dr >> 12 is a sched1 barrier.
- `src/GTMAIN/cd_xa_track.c`, `xa_set_cd_volume_shift`: `__asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));`
  The tied volatile empty barrier on spu prevents GCC 2.7.2 CSE from folding the SPU register base plus offset into absolute addresses across the paired CD volume writes.
- `src/GTMAIN/course_block_draw.c`, `draw_course_block`: `__asm__ volatile ("" : "=r"(clut) : "0"(clut));`; `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(hd_cp) : "0"(hd_cp));`; `__asm__ volatile ("" : "=r"(pass_i6) : "0"(pass_i6));`; `__asm__ volatile ("" : "=r"(pass_subdiv_depth) : "0"(pass_subdiv_depth));`; `__asm__ volatile ("" : "=r"(pass_uv0_8) : "0"(pass_uv0_8));`; `__asm__ volatile ("" : "=r"(q) : "0"(q));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));`; `__asm__ volatile ("" : : : "memory");` (3 places)
- `src/GTMAIN/course_block_draw_clipped.c`, `draw_course_block_clipped`: `__asm__ ("" : "=r"(near_z) : "0"(near_z));`; `__asm__ ("" : "=r"(pass_count_flg) : "0"(pass_count_flg));`; `__asm__ ("" : "=r"(pass_flg_near_z) : "0"(pass_flg_near_z));`; `__asm__ ("" : "=r"(pass_ft4_nz_scr_h) : "0"(pass_ft4_nz_scr_h));`; `__asm__ volatile ("" : "=r"(ath) : "0"(ath));` (3 places); `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(idx) : "0"(idx));` (4 places); `__asm__ volatile ("" : "=r"(mask) : "0"(mask));`; `__asm__ volatile ("" : "=r"(near_z) : "0"(near_z));`; `__asm__ volatile ("" : "=r"(p), "=r"(srgb) : "0"(p), "1"(srgb));`; `__asm__ volatile ("" : "=r"(pass_ft3_flg_tpage) : "0"(pass_ft3_flg_tpage));`; `__asm__ volatile ("" : "=r"(tpage_hi) : "0"(tpage_hi));`; `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (2 places); `__asm__ volatile ("" : "=r"(verts_shared_p) : "0"(verts_shared_p));` (2 places); `__asm__ volatile ("" : : : "$23");`; `__asm__ volatile ("" : : : "memory");` (3 places); `__asm__ volatile ("");` (4 places)
- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `__asm__ ("" : "=r"(k4) : "0"(k4), "r"(k5));`; `__asm__ ("" : "=r"(lm) : "0"(lm), "r"(s));`; `__asm__ ("" : "=r"(q1) : "0"(q1), "r"(k2));`; `__asm__ ("" : : "r"(b0), "r"(b1));`; `__asm__ ("" : : "r"(l0), "r"(l1), "r"(l1), "r"(l1));`; `__asm__ volatile ("");`
  Same backward sched2 priority inversion on row 1.
- `src/GTMAIN/pause_menu_update.c`, `draw_pause_menu`: `__asm__("" : "=r"(box) : "0"(&g_gtmain_pause_menu_box));`
  Holds &g_gtmain_pause_menu_box in a base register across field loads.
- `src/GTMAIN/prize_screens.c`, `prize_result_init`: `__asm__("" : "=r"(menu) : "0"(menu));`; `__asm__("" : "=r"(title) : "0"(title));`
  Empty tied inline-assembly barriers on the menu and Western title pointers prevent address folding from collapsing a base-plus-offset load into a direct symbol address.
- `src/GTMAIN/race_audio_banks.c`, `spu_enable_audio`: `__asm__("" : "=r"(spu) : "0"(spu));`
  Prevents CSE from folding 0x1F801C00 + 426 into an absolute address.
- `src/GTMAIN/race_audio_banks.c`, `spu_enable_audio_west`: `__asm__ __volatile__("");`; `__asm__("" : "=r"(spu) : "0"(spu));`
  Stops sched1 hoisting the SPU base load into the multiply delay.
- `src/GTMAIN/race_car_models_load.c`, `load_race_car_models`: `__asm__("" : : "r"(q));`
- `src/GTMAIN/race_car_models_load.c`, `tint_car_palette`: `__asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]));`
  Tied empty asm on the load temp (output texel, inputs '0'(texel) and 'r'(&s[x])) blocks cse.c's set-swap and combine's load-into-copy merge.
- `src/GTMAIN/race_cars_step.c`, `update_car_render_pose`: `__asm__ volatile ("" : "=r"(z_off) : "0"(z_off));`
  Block sched2 from hoisting m[1] ahead of -c418 across the 3-cycle load-use delay.
- `src/GTMAIN/race_grid_init.c`, `init_race_state`: `__asm__ ("" : "=r"(slot_p) : "0"(slot_p));` (2 places); `__asm__ volatile ("" : "=r"(session) : "0"((unsigned char *)g_gtmain_session_settings), "r"(event_kind));`
  o1_s_nr_hf folds base without barrier into 4 separate lui/lbu loads.
- `src/GTMAIN/render_shadow_mesh.c`, `car_shadow_render`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
- `src/GTMAIN/scene_mesh_draw.c`, `draw_scene_mesh`: `__asm__ ("" : "=r"(v1) : "0"(v1));`; `__asm__ ("" : "=r"(v2) : "0"(v2));`; `__asm__ volatile ("" : "=r"(pkt_len) : "0"(pkt_len));` (3 places); `__asm__ volatile ("");` (8 places)
  Pinning cur_hdr to $3 preserves packet-header allocation across passes, while tied v1, v2, and pkt_len barriers stop GCC 2.7.2 global-alloc from swapping v0 and v1 across GT3 loop initialization and prevent loop-invariant hoisting of packet-length constants.
- `src/GTMAIN/scene_mesh_draw_clipped.c`, `draw_scene_mesh_clipped`: `__asm__ volatile ("" : "=r"(flg) : "0"(flg));`; `__asm__ volatile ("" : "=r"(ot_shared) : "0"(ot_shared));` (3 places); `__asm__ volatile ("" : "=r"(pass_flg) : "0"(pass_flg));`; `__asm__ volatile ("" : "=r"(pass_o0) : "0"(pass_o0));`; `__asm__ volatile ("" : "=r"(pass_r14) : "0"(pass_r14));` (2 places); `__asm__ volatile ("" : "=r"(pass_vert_off) : "0"(pass_vert_off));` (2 places); `__asm__ volatile ("" : "=r"(spkt) : "0"(spkt));`; `__asm__ volatile ("" : "=r"(tpage_hi) : "0"(tpage_hi));`; `__asm__ volatile ("" : "=r"(vert_byte_off) : "0"(vert_byte_off));`; `__asm__ volatile ("" : "=r"(verts) : "0"(verts));` (4 places)
  Pinning nf_val to $23 and rtpt_flag to $17 matches GCC 2.7.2 reload $s7 spill-register selection under 24-GPR pressure, while volatile rgb and rgb0 casts and tied barriers prevent sched2 from reordering ctx->verts loads ahead of GTE vertex-save instructions.
- `src/GTMAIN/sky_draw_mesh.c`, `draw_sky_mesh`: `__asm__ ("" : "=r"(u2) : "0"(u2) : "memory");` (2 places); `__asm__ volatile ("" : : "r"(0));` (4 places)
  The four zero-input empty barriers preserve retail dead zero-register moves that flow analysis otherwise eliminates in SKY_QUAD_LOOP, while the tied u2 memory barriers keep backward sched2 from hoisting pkt UV loads ahead of packet stores.
- `src/GTMAIN/spu_set_cd_audio_enable.c`, `spu_set_cd_audio_enable`: `__asm__("" : "=r"(spu) : "0"((unsigned short *)0x1f801c00));`
  The tied empty barrier on spu prevents GCC 2.7.2 CSE from folding the SPU control register base plus offset into an absolute memory address.
- `src/GTMAIN/tex_table_load_tims.c`, `tex_table_load_tims`: `__asm__ ("" : : "r" (name), "r" (i * 20));`
  The input-only empty barrier keeps both name and the 20-byte stride live across the pointer arithmetic so GCC 2.7.2 preserves the original loop induction register assignment and add order.
- `src/GTMAIN/tune_icon_menu_reset.c`, `setup_page_draw`: `__asm__ ("" : "=r"(y) : "0"(y) : "memory");`
  The tied memory barrier on y prevents GCC 2.7.2 CSE and sched2 from hoisting or folding the y coordinate addition across the border rectangle stores.
- `src/GTMAIN/tune_icon_menu_reset.c`, `tune_icon_menu_draw`: `__asm__ ("" : "=r"(y) : "0"(y));`
  Preserves y register priority ahead of the arrow-draw branch.
- `src/GTMAIN/tune_pit_menu.c`, `tune_details_row_draw`: `__asm__ ("" : "=r" (c) : "0" (c));` (2 places); `__asm__ ("" : "=r" (sx0) : "0" (sx0));`; `__asm__ ("" : "=r" (sx1) : "0" (sx1));`; `__asm__ ("" : "=r" (sy) : "0" (sy));`
  Boosts c allocation priority in JP build to preserve register assignment across the call.
- `src/GTMAIN/vs_result_init.c`, `vs_result_init`: `__asm__("" : "=r"(screen) : "0"(&vs_result_screen));`; `__asm__("" : "=r"(title) : "0"(g_gtmain_loc_string_block + 0x76a));`
  Tied empty barriers on screen and title prevent GCC 2.7.2 CSE from folding base-plus-offset stores into absolute symbol addresses across the winner title switch.
- `src/GTMENU/cd_dir.c`, `cd_dir_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
  Empty volatile memory barriers prevent GCC 2.7.2 sched2 from reordering the independent LBA and directory path or buffer global stores.
- `src/GTMENU/confirm_dialog.c`, `confirm_draw`: `__asm__ volatile ("");`
  Identical draw arms keep the same conversions and calls; the compiled conditional disappears, but removing it changes conversion register allocation and the height copy.
- `src/GTMENU/cursor_move.c`, `cursor_snap_nearest_rect`: `__asm__ volatile("");`; `__asm__("" : : "r"(x));`
  The sched1 dump puts both centre sums before the empty volatile asm and both deltas after it.
- `src/GTMENU/kanji_vram_cache.c`, `init_kanji_vram_cache`: `__asm__("" : "=r"(cy) : "0"(cy) : "memory");`; `__asm__("" : "=r"(data) : "0"(data));`; `__asm__("" : "=r"(tb_arg), "=r"(cx) : "0"(tb_arg), "1"(cx));`
- `src/GTMENU/page_link_rects.c`, `draw_cached_glyph`: `__asm__("" : "=r"(state) : "0"(state));`
  An empty volatile inline-assembly barrier after computing the bottom coordinate prevents the first instruction scheduler from boosting the set-once addition and sinking it below the texture offset calculation.
- `src/GTMENU/page_widget_alloc.c`, `page_widget_check_active`: `__asm__("" : "=r"(ret) : "0"(ret));`
  The tied empty barrier on ret prevents GCC 2.7.2 from collapsing the post-call return zero with the fallthrough return path.
- `src/GTMENU/vs_screen.c`, `vs_read_card`: `__asm__("");`
  The empty barrier in the corrupt-save branch prevents GCC 2.7.2 jump2 from cross-jumping the error state and code assignments with sibling error arms.
- `src/GTOS/arcade_mode.c`, `arcade_load_assets`: `__asm__ volatile ("" : "=r"(table_base) : "0"(table_base));`
  Preserves shared base register for table_base[61] in US/EU.
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `__asm__ ("" : "=r"(qv) : "0"(qv));`; `__asm__ ("" : "=r"(v) : "0"(v));`; `__asm__ ("" : : "r"(ot));`; `__asm__ ("" : : "r"(shift));`; `__asm__ ("" : : "r"(sz3));`; `__asm__ volatile ("");` (3 places)
- `src/GTOS/clip_poly_ft.c`, `clip_poly_ft`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (9 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_g`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (3 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/clip_poly_gouraud.c`, `clip_poly_gt`: `__asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (5 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/GTOS/iso_dir_walk.c`, `iso_dir_walk_sector_cb`: `__asm__ volatile("" : : : "memory");` (2 places)
  Empty volatile memory barriers prevent GCC 2.7.2 sched2 from reordering the independent LBA and directory path or buffer global stores.
- `src/GTOS/machine_select_update.c`, `machine_select_update`: `__asm__("" : "=r"(c0) : "0"(c0));`; `__asm__("" : "=r"(car) : "0"(car));`
- `src/GTOS/model_draw_clipped.c`, `model_draw_clipped`: `__asm__ volatile ("" : "=r"(_arg) : "0"(_arg) : "$23");` (8 places); `__asm__ volatile ("" : "=r"(cp) : "0"(cp));`; `__asm__ volatile ("" : "=r"(tpage) : "0"(tpage));` (2 places); `__asm__ volatile ("" : : : "memory");` (9 places); `__asm__ volatile ("" : : : "memory", "$23");` (3 places); `__asm__ volatile ("");`
  The pass locals and $23-clobbering memory barriers prevent GCC 2.7.2 backward sched2 from hoisting address calculations and flag loads ahead of dependent ctx packet stores and preserve $s7 register reservation across environment-mapped passes.
- `src/GTOS/model_draw_unclipped.c`, `model_draw_unclipped`: `__asm__ volatile ("" : "=r"(sh_p1) : "0"(sh_p1));` (2 places); `__asm__ volatile ("" : : : "memory");` (15 places)
  Volatile ctx, poly, and tex vertex and packet word accesses preserve intact 32-bit loads and stores, and the empty memory and tied sh_p1 barriers prevent GCC 2.7.2 backward sched2 from hoisting pointer increments and UV loads ahead of dependent polygon stores.
- `src/GTOS/pad_config_input.c`, `pad_draw_steer_binding`: `__asm__ volatile ("");`
  The empty volatile barrier prevents GCC 2.7.2 sched1 and sched2 from hoisting the palette color call or width shift across the digital-label arrow coordinate calculation.
- `src/GTOS/spu_set_cd_volume.c`, `spu_set_cd_volume`: `__asm__ volatile("" : "=r"(spu) : "0"((short *)0x1f801c00));`
  The tied volatile empty barrier on spu prevents GCC 2.7.2 CSE from folding the SPU register base plus offset into absolute addresses across the paired CD volume writes.
- `src/common/clip_poly_flat.c`, `clip_poly_flat`: `__asm__ ("" : "=r"(sh_outp_vb) : "0"(sh_outp_vb), "r"(new_v));`; `__asm__ ("" : : "r"(out_base), "r"(out_base));`; `__asm__ volatile ("");` (2 places)
  Anchor vert_pool load ahead of out_p++ in backward sched2.
- `src/common/copy_camera.c`, `copy_camera`: `__asm__("" : : : "memory");`
  The empty memory barrier between the shifted screen-center stores prevents GCC 2.7.2 sched2 from hoisting the second coordinate shift or subsequent camera loads ahead of the first store.
- `src/common/fixed_asin.c`, `fixed_atan2`: `__asm__("" : "=r"(oct) : "0"(oct));`
  The tied empty barrier on oct prevents GCC 2.7.2 CSE from propagating constant zero into the conditional octant assignments, preserving oct register allocation across the hardware divide latency window.
- `src/common/set_rot_matrix_neg_y.c`, `set_rot_matrix_neg_y`: `__asm__("" : "=r"(lo) : "0"(lo));`
- `src/common/spu_set_cd_enable.c`, `spu_set_cd_enable`: `__asm__("" : "=r"(spu) : "0"((unsigned short *)0x1f801c00));`
  The tied empty barrier on spu prevents GCC 2.7.2 CSE from folding the SPU control register base plus offset into an absolute memory address.
