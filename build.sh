#!/bin/sh
# Standalone POSIX verification build script generated from this repository's build tables.
# Requires standard POSIX utilities, pinned build tools, and a working host rustc 1.88+ for PSLZ verification.
# The PSLZ helper compiles locally without Cargo or downloads.
# Build mode: kit-libraries (game and non-kit libraries compiled from source; kit
# libraries linked from the original SDK archives).
set -eu

TARGET='gt'
CONFIG_DIR='config/gt'
BUILD_MODE='kit-libraries'
PRIMARY_KIT_VAR='PSYQ_4_1'
NEEDS_DOS=1
NEEDS_DIRECT_CC=1
NEEDS_GNU_AS=1
NEEDS_EXTERNAL_TOOLS=1
EXTERNAL_TOOL_VARS='AS_ASPSX_2_67_WIN32 AS_NEWSOS_AS_2_11 AS_UNIX_MIPS_AS_REORDER CC1_GCC_2_6_0_SONY_NEWS CC1_GCC_2_7_2_SONY_LIB_4X'
PSYLINK_BUCKET_WALK=0
HAS_ASSETS=1
HAS_STATED=0
COMMONS_ORDER=''

gnu_input_lists() {
    case "$1" in
        'BOOT')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'BOOT/boot_bss.obj' 'BOOT/gold_silver_entries.obj' 'BOOT/default_records.obj' 'BOOT/init_state_tables.obj' 'BOOT/main.obj' 'BOOT/active_pad_reset.obj' 'BOOT/active_pad_find.obj' 'BOOT/active_pad_poll.obj' 'BOOT/active_pad_id.obj' 'BOOT/load_gtzip_tim.obj' 'BOOT/fullscreen_fill.obj' 'BOOT/splash_tiles.obj' 'BOOT/splash_fill_black.obj' 'BOOT/splash_page0.obj' 'BOOT/splash_page1.obj' 'BOOT/splash_crossfade.obj' 'BOOT/splash_draw.obj' 'BOOT/splash_vsync.obj' 'BOOT/region_screen.obj' 'BOOT/splash.obj' 'BOOT/splash_data.obj' 'BOOT/shuffle.obj' 'BOOT/pad_bindings.obj' 'BOOT/cd_load_start.obj' 'BOOT/cd_load_poll.obj' 'BOOT/store_state.obj' 'common/exec_image.obj' 'BOOT/start_program.obj' 'common/gtzip_unpack.obj' 'BOOT/load_tim.obj' 'BOOT/fill_quad.obj' 'BOOT/add_sprt.obj' 'BOOT/ot_init.obj' 'BOOT/prim_buf_init.obj' 'BOOT/disp_mode.obj' 'BOOT/disp_vsync.obj' 'BOOT/disp_bg_color.obj' 'BOOT/ot_insert.obj' 'BOOT/frame_loop_noop.obj' 'BOOT/random_order.obj' 'BOOT/cd_file_query.obj' 'BOOT/cd_sector_handler.obj' 'common/gtzip_decompress.obj' 'BOOT/load_tim_block.obj' 'BOOT/ot_pool_init.obj' 'BOOT/ot_clear_disp.obj' 'BOOT/ot_pool_layout.obj' 'BOOT/disp_reset_graph.obj' 'BOOT/disp_draw_ot.obj' 'BOOT/timer_seed.obj' 'BOOT/lcg_next.obj' 'BOOT/cd_toc.obj' 'BOOT/iso_dir.obj' 'BOOT/iso_dir_find.obj' 'BOOT/cd_set_idle.obj' 'BOOT/cd_read.obj' 'BOOT/cd_read_stop.obj' 'BOOT/ot_pool_clear.obj' 'BOOT/disp_apply_envs.obj' 'BOOT/disp_reset_prim_buf.obj' 'BOOT/disp_set_mask.obj' 'BOOT/ot_pool_draw.obj' 'BOOT/cd_reset_disc_state.obj' 'BOOT/bcd_to_uint.obj' 'BOOT/uint_to_bcd.obj' 'BOOT/cd_issue_cmd.obj' 'BOOT/disp_put_disp_env.obj' 'BOOT/prim_buf_reset.obj' 'BOOT/ot_pool_tail.obj' 'BOOT/pad_init.obj' 'BOOT/vsync_init.obj' 'BOOT/pad_port_settled.obj' 'BOOT/vsync_shutdown.obj' 'BOOT/pad_state_reset.obj' 'BOOT/pad_get_packet.obj' 'BOOT/pad_decode_packet.obj' 'BOOT/vsync_dispatch.obj' 'BOOT/state_checksum.obj' 'BOOT/spu_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'BOOT/vsync_add_hook.obj' 'common/pad_buttons_clear.obj' 'common/pad_repeat_step.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'crt/heap.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getcwd.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTOS')
            printf '%s\n' 'GTOS/gtos_bss.obj' 'start.obj' 'crt_start.obj' 'GTOS/sound_vsync.obj' 'GTOS/main.obj' 'GTOS/stop_system.obj' 'GTOS/exec_program.obj' 'GTOS/start_demo.obj' 'GTOS/start_replay.obj' 'GTOS/get_part_name.obj' 'GTOS/part_count_stub_eu.obj' 'GTOS/part_count_stub_us.obj' 'GTOS/shell_stub_zero_us.obj' 'GTOS/auto_load_step_west.obj' 'GTOS/mc_dialog_draw_two_lines_us.obj' 'GTOS/mc_dialog_draw_two_lines_eu.obj' 'GTOS/mc_screen_state_west.obj' 'GTOS/battle_2p_select_draw.obj' 'GTOS/mc_dialog_draw_line.obj' 'GTOS/options_meter_bar_draw.obj' 'GTOS/get_part_count.obj' 'GTOS/get_car_name_stub.obj' 'GTOS/on_ghost_loaded_noop.obj' 'GTOS/reset_pad.obj' 'GTOS/read_pad0_state.obj' 'GTOS/fade_draw.obj' 'GTOS/fade.obj' 'GTOS/opening_movie_flip_disp.obj' 'GTOS/opening_movie_vsync.obj' 'GTOS/vram_clear_screen.obj' 'GTOS/intro_movie_hook_eu.obj' 'GTOS/display_blank_and_clear.obj' 'GTOS/opening_movie_check_skip.obj' 'GTOS/play_opening_movie.obj' 'GTOS/game_data_unpack.obj' 'GTOS/game_data_pack.obj' 'GTOS/replay_size.obj' 'GTOS/replay_copy_out.obj' 'GTOS/load_sfx_bank.obj' 'GTOS/play_sfx_centred.obj' 'GTOS/decode_image.obj' 'GTOS/title_load_graphics.obj' 'GTOS/gtos_title_tbl_jp.obj' 'GTOS/title_show_items.obj' 'GTOS/title_blink_cursor.obj' 'GTOS/gtos_title_jp.obj' 'GTOS/title_screen_done.obj' 'GTOS/title_screen_run.obj' 'GTOS/display_mask_off.obj' 'GTOS/replay_archive_load.obj' 'GTOS/arcade_car_table.obj' 'GTOS/arcade_mode.obj' 'GTOS/mc_setup_auto_load_eu.obj' 'GTOS/mc_auto_load_setup.obj' 'GTOS/language_select_enter.obj' 'GTOS/shell_load_arcade2_assets.obj' 'GTOS/replay_fat_find_free.obj' 'GTOS/replay_dir_set_name.obj' 'GTOS/player_car.obj' 'GTOS/carcade_select_car_slot.obj' 'GTOS/carcade_upload_car_step.obj' 'GTOS/carcade.obj' 'GTOS/gtos_arcade_tables_jp.obj' 'GTOS/carcade_loader_reset.obj' 'GTOS/carcade_prepare_maker_slots.obj' 'GTOS/carcade_read_maker_step.obj' 'GTOS/draw_menu_background.obj' 'GTOS/course_movie_frame_done.obj' 'GTOS/course_movie_init.obj' 'GTOS/movie_current_buffer.obj' 'GTOS/course_movie_select.obj' 'GTOS/movie_restart.obj' 'GTOS/course_movie_pause.obj' 'GTOS/invoke_callback.obj' 'GTOS/strip_arcade_prefix.obj' 'GTOS/menu_push_screen.obj' 'GTOS/pack_gray_rgb.obj' 'GTOS/menu_pulse_accent_rgb.obj' 'GTOS/numeric_text_width.obj' 'GTOS/draw_numeric_text.obj' 'GTOS/machine_image.obj' 'GTOS/mc_dialog_set_font.obj' 'GTOS/machine_bind_banner_slot.obj' 'GTOS/machine_init_maker_stats.obj' 'GTOS/draw_car_stat_bars.obj' 'GTOS/mc_prompt_input_eu.obj' 'GTOS/draw_car_badge.obj' 'GTOS/machine_default_color.obj' 'GTOS/course_load_preview_tim.obj' 'GTOS/carcade_queue_player_load.obj' 'GTOS/carcade_poll_player_load.obj' 'GTOS/arcade_set_screen_colors.obj' 'GTOS/draw_color_swatch.obj' 'GTOS/arcade_xa_start.obj' 'GTOS/arcade_mc_bg_draw.obj' 'GTOS/arcade_level_draw.obj' 'GTOS/arcade_level_enter.obj' 'GTOS/maker_select_draw.obj' 'GTOS/machine_select_update.obj' 'GTOS/machine_select_draw.obj' 'GTOS/machine_select_enter.obj' 'GTOS/course_select_update.obj' 'GTOS/course_draw_record_row.obj' 'GTOS/course_select_enter_jp.obj' 'GTOS/battle_2p_init_player_cars.obj' 'GTOS/battle_2p_update.obj' 'GTOS/battle_2p_draw.obj' 'GTOS/battle_2p_enter_jp.obj' 'GTOS/exit_screen_draw_eu.obj' 'GTOS/battle_2p_enter_eu.obj' 'GTOS/battle_2p_return.obj' 'GTOS/exit_screen_draw_us.obj' 'GTOS/root_screen_child.obj' 'GTOS/shell_xa_mark_playing.obj' 'GTOS/bgm_play_track.obj' 'GTOS/menu_init_eu.obj' 'GTOS/shell_xa_poll.obj' 'GTOS/root_screen_update.obj' 'GTOS/menu_init_us.obj' 'GTOS/root_screen_draw.obj' 'GTOS/exit_screen_update.obj' 'GTOS/exit_screen_draw.obj' 'GTOS/exit_screen_enter.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTOS/menu_init.obj' 'GTOS/menu_run.obj' 'GTOS/car_model_relocate.obj' 'GTOS/car_display_render.obj' 'GTOS/gtos_opt_data_jp.obj' 'GTOS/option_clamp_value.obj' 'GTOS/movie_tick_us.obj' 'GTOS/option_screen_update.obj' 'GTOS/option_draw_general_page.obj' 'GTOS/option_draw_view_page.obj' 'GTOS/pad_config_title.obj' 'GTOS/option_draw_page.obj' 'GTOS/option_screen_draw.obj' 'GTOS/replay_screen_update.obj' 'GTOS/replay_screen_enter.obj' 'GTOS/draw_text_spaced.obj' 'GTOS/format_power.obj' 'GTOS/time_has_hours.obj' 'GTOS/gtos_strings_jp.obj' 'GTOS/maker_select_enter_west.obj' 'GTOS/draw_sprite.obj' 'GTOS/font_text_width.obj' 'GTOS/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTOS/add_poly_f3.obj' 'GTOS/draw_arrow_up.obj' 'GTOS/font_draw_text_spaced.obj' 'GTOS/scroll_menu_reset.obj' 'GTOS/scroll_menu_draw.obj' 'GTOS/course_select_enter.obj' 'GTOS/mc_call_draw_callback.obj' 'GTOS/mc_draw_notice.obj' 'GTOS/mc_clear_save_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTOS/mc_disable_cancel.obj' 'GTOS/mc_choice_input.obj' 'GTOS/battle_2p_enter.obj' 'GTOS/gtos_mc_jp.obj' 'GTOS/view_status.obj' 'GTOS/options_enter_us.obj' 'GTOS/mc_file_setup.obj' 'GTOS/mc_game_data_setup.obj' 'GTOS/mc_setting_setup.obj' 'GTOS/ghost_load.obj' 'GTOS/mc_setup_current_replay_save.obj' 'GTOS/clear_info_course_card.obj' 'GTOS/clear_information_enter.obj' 'GTOS/clear_information_exit.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTOS/arcade_bonus_makers.obj' 'GTOS/menu_list_reset.obj' 'GTOS/setting_load_slot_us.obj' 'GTOS/menu_list_draw.obj' 'GTOS/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTOS/negcon_btn_to_axis.obj' 'GTOS/setting_list_us.obj' 'GTOS/negcon_axis_to_btn.obj' 'GTOS/pad_reset_default_bindings.obj' 'GTOS/pad_digital_binding.obj' 'GTOS/setting_list_eu.obj' 'GTOS/pad_bind_actions.obj' 'GTOS/setting_name_draw_us.obj' 'GTOS/pad_config_input.obj' 'GTOS/clamp_int.obj' 'GTOS/min_int.obj' 'GTOS/max_int.obj' 'GTOS/negcon_clamp_steer_range.obj' 'GTOS/step_clamped_value.obj' 'GTOS/negcon_calib_enter.obj' 'GTOS/replay_blocks_draw.obj' 'GTOS/negcon_calib_update.obj' 'GTOS/gauge_scale_x.obj' 'GTOS/mc_exit_delay_draw_eu.obj' 'GTOS/negcon_draw_steer_capture_gauge.obj' 'GTOS/negcon_draw_steer_gauge.obj' 'GTOS/negcon_draw_pedal_gauge.obj' 'GTOS/negcon_calib_draw.obj' 'GTOS/gtos_glyph_table.obj' 'GTOS/demo_replay_draw.obj' 'GTOS/indexed_font.obj' 'GTOS/gtos_icon_table.obj' 'GTOS/setting_delete_slot.obj' 'GTOS/setting_update_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTOS/setting_load_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTOS/setting_name.obj' 'GTOS/mc_edit_field.obj' 'GTOS/setting_name_input.obj' 'GTOS/name_input_buffer.obj' 'GTOS/gtos_replay_list_jp.obj' 'GTOS/replay_item_prompt_draw.obj' 'GTOS/replay_list_build.obj' 'GTOS/replay_list_draw.obj' 'GTOS/mc_draw_replay_blocks_jp.obj' 'GTOS/replay_list_input.obj' 'GTOS/replay_name_draw.obj' 'GTOS/replay_name_input.obj' 'GTOS/mc_exit_delay_update.obj' 'GTOS/mc_exit_delay_draw_jp.obj' 'GTOS/mc_exit_delay_enter.obj' 'GTOS/car_preview_draw.obj' 'GTOS/car_preview_draw_pose.obj' 'GTOS/part_mask.obj' 'GTOS/part_masks.obj' 'GTOS/parts_check.obj' 'GTOS/tune_group_refresh_labels.obj' 'GTOS/tune_all_refresh_labels.obj' 'GTOS/tune_populate_part_slots.obj' 'GTOS/keyboard_state.obj' 'GTOS/kb_set_text.obj' 'GTOS/keyboard_grid_char.obj' 'GTOS/keyboard_input_update.obj' 'GTOS/keyboard_draw_field_var.obj' 'GTOS/keyboard_draw_field_fixed.obj' 'GTOS/keyboard_draw.obj' 'GTOS/spu_state_load.obj' 'GTOS/pad_config_init_default.obj' 'GTOS/system_data_load.obj' 'GTOS/stream_file_locate.obj' 'GTOS/cd_load_file_retry.obj' 'GTOS/spu_state_save.obj' 'GTOS/exec_trampoline.obj' 'GTOS/add_draw_mode.obj' 'GTOS/add_rect_f4.obj' 'GTOS/ot_init_and_clear.obj' 'GTOS/prim_buf_init.obj' 'GTOS/disp_init_mode.obj' 'GTOS/disp_set_vsync.obj' 'GTOS/disp_set_bg_color.obj' 'GTOS/ot_pool_insert.obj' 'GTOS/frame_loop_nop_cb_jp.obj' 'GTOS/frame_loop_vsync_cb.obj' 'GTOS/disp_set_mask.obj' 'GTOS/movie_sector_cb.obj' 'GTOS/movie_poll_status.obj' 'GTOS/movie_abort.obj' 'GTOS/movie_stop.obj' 'GTOS/disc_check.obj' 'GTOS/sound_play_sample_west.obj' 'GTOS/cd_set_mode.obj' 'GTOS/inst_bank_load.obj' 'GTOS/sound_play_stereo.obj' 'GTOS/sound_play.obj' 'GTOS/mdec_vlc_decode.obj' 'GTOS/car_code_index.obj' 'GTOS/arc_unpack_entry.obj' 'GTOS/load_tim.obj' 'GTOS/car_color_count.obj' 'GTOS/course_index.obj' 'GTOS/car_display_name.obj' 'GTOS/cd_pause.obj' 'GTOS/load_texture_page.obj' 'GTOS/lz77_decompress.obj' 'GTOS/arc_load_index.obj' 'GTOS/cd_find_file.obj' 'GTOS/cd_read_start.obj' 'GTOS/cd_read_callbacks.obj' 'GTOS/rng_next.obj' 'GTOS/cd_read_stop.obj' 'GTOS/add_sprt.obj' 'GTOS/glyph_cache_flush.obj' 'GTOS/glyph_cache_set_rect.obj' 'GTOS/jis_to_sjis.obj' 'GTOS/glyph_draw.obj' 'GTOS/font_mono_putc.obj' 'GTOS/font_set_pos.obj' 'GTOS/xa_set_loop.obj' 'GTOS/font_set_ot.obj' 'GTOS/font_mono_puts.obj' 'GTOS/bmp_font_select.obj' 'GTOS/font_set_code.obj' 'GTOS/bmp_font_set_color.obj' 'GTOS/font_mono_width.obj' 'GTOS/font_string_width.obj' 'GTOS/bmp_font_draw_string.obj' 'GTOS/font_init.obj' 'GTOS/music_track_from_id.obj' 'GTOS/xa_set_track.obj' 'GTOS/xa_poll_status.obj' 'GTOS/format_lap_time.obj' 'GTOS/add_rect_outline.obj' 'GTOS/model_relocate.obj' 'GTOS/model_set_clut.obj' 'GTOS/model_set_relocate.obj' 'GTOS/camera_build_frustum.obj' 'GTOS/transform_init.obj' 'GTOS/rotation_from_yxz.obj' 'GTOS/rotate_vector_long.obj' 'GTOS/machine_name_us.obj' 'GTOS/car_code_index_eu.obj' 'GTOS/camera_build_view_rotation.obj' 'GTOS/gtos_sincos.obj' 'GTOS/gtos_mc_icons.obj' 'GTOS/set_camera.obj' 'GTOS/course_and_machine_eu.obj' 'GTOS/set_depth_cue.obj' 'GTOS/car_body_render.obj' 'GTOS/car_wheels_render.obj' 'GTOS/car_shadow_render.obj' 'GTOS/gtos_mode_strings.obj' 'GTOS/matrix_neg_y.obj' 'GTOS/set_rot_matrix_neg_y.obj' 'GTOS/add_draw_area.obj' 'GTOS/add_tpage.obj' 'GTOS/add_line_f2.obj' 'GTOS/get_course_name.obj' 'GTOS/vec_sub.obj' 'GTOS/copy_car_row.obj' 'GTOS/apply_part_commands.obj' 'GTOS/build_car_params.obj' 'GTOS/set_part_settings.obj' 'GTOS/table_row.obj' 'GTOS/part_owned_bitmap.obj' 'GTOS/pstr_skip.obj' 'GTOS/phalf_list_skip.obj' 'GTOS/music_track_count.obj' 'GTOS/env_get_music_file.obj' 'GTOS/cd_load_file_sync.obj' 'GTOS/ot_pool_init.obj' 'GTOS/disp_clear_ot.obj' 'GTOS/ot_pool_layout.obj' 'GTOS/disp_reset_graph.obj' 'GTOS/disp_draw_ot.obj' 'GTOS/movie_ring_clear.obj' 'GTOS/movie_ring_push_sector.obj' 'GTOS/movie_ring_take_frame.obj' 'GTOS/mdec_slice_reset.obj' 'GTOS/xa_stream_set_mode.obj' 'GTOS/xa_set_loop_jp.obj' 'GTOS/xa_stream_set_range.obj' 'GTOS/xa_get_status.obj' 'GTOS/xa_stream_request_stop.obj' 'GTOS/bcd_to_int.obj' 'GTOS/int_to_bcd.obj' 'GTOS/cd_send_cmd.obj' 'GTOS/music_track_eu.obj' 'GTOS/env_get_sound_file.obj' 'GTOS/arc_load_entry.obj' 'GTOS/course_display_name_eu.obj' 'GTOS/car_table_count.obj' 'GTOS/car_code_string.obj' 'GTOS/load_tim_block.obj' 'GTOS/course_table_count.obj' 'GTOS/course_code_string.obj' 'GTOS/cd_read_sync.obj' 'GTOS/iso_dir_walk.obj' 'GTOS/gtos_pre_font0_jp.obj' 'GTOS/gtos_fonts_jp.obj' 'GTOS/gtos_post_font3_jp.obj' 'GTOS/gtos_geom_table.obj' 'GTOS/iso_find_dir_entry.obj' 'GTOS/cd_read_set_target.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTOS/font_state_draw_string.obj' 'GTOS/font_upload_atlas.obj' 'GTOS/music_track_index.obj' 'GTOS/cd_lba_advance.obj' 'GTOS/xa_install_callbacks_jp.obj' 'GTOS/xa_stream_finish.obj' 'GTOS/xa_check_end.obj' 'GTOS/xa_stream_on_error.obj' 'GTOS/xa_stream_sync_cb.obj' 'GTOS/xa_is_stream_state.obj' 'GTOS/model_lod_square_dists.obj' 'GTOS/model_tail_relocate.obj' 'GTOS/camera_calc_projection.obj' 'GTOS/camera_calc_edges.obj' 'GTOS/matrix_to_rot.obj' 'GTOS/gtos_math_tables.obj' 'GTOS/matrix_transpose.obj' 'GTOS/matrix_mul.obj' 'GTOS/copy_camera.obj' 'GTOS/select_lod.obj' 'GTOS/load_tim_block_us.obj' 'GTOS/gte_set_rot_neg_y.obj' 'GTOS/matrix_scale.obj' 'GTOS/load_tim_block_eu.obj' 'GTOS/matrix_shift_left.obj' 'GTOS/matrix_shift_right.obj' 'GTOS/set_mv_matrix_neg_y.obj' 'GTOS/gte_load_clip_planes.obj' 'GTOS/frustum_test_points.obj' 'GTOS/matrix_mul_svec.obj' 'GTOS/xa_install_callbacks_us.obj' 'GTOS/xa_install_callbacks_eu.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTOS/wheel_apply_aspect.obj' 'GTOS/wheel_set_world_pos.obj' 'GTOS/wheel_mesh_render.obj' 'GTOS/clip_poly_flat.obj' 'GTOS/cd_lz77_stream.obj' 'GTOS/cd_lz77_decompress.obj' 'GTOS/ot_pool_clear_buf.obj' 'GTOS/disp_apply_envs.obj' 'GTOS/disp_select_prim_buf.obj' 'GTOS/ot_pool_draw_buf.obj' 'GTOS/cd_set_sector_cb.obj' 'GTOS/music_track_key.obj' 'GTOS/spu_set_cd_volume.obj' 'GTOS/camera_calc_h_planes.obj' 'GTOS/camera_calc_v_planes.obj' 'GTOS/fixed_asin.obj' 'GTOS/fixed_atan2.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTOS/disp_put_disp_env.obj' 'GTOS/prim_buf_select.obj' 'GTOS/ot_pool_tail.obj' 'GTOS/vec2_normalize.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/pad_sys_init.obj' 'GTOS/vsync_list_init.obj' 'GTOS/gtos_after_math.obj' 'GTOS/mc_event_sw_ioe.obj' 'GTOS/mc_events_open.obj' 'GTOS/vsync_cb_register.obj' 'GTOS/spu_set_cd_enable.obj' 'GTOS/pad_stop_west.obj' 'GTOS/vsync_cb_dispatch.obj' 'GTOS/mc_events_close.obj' 'GTOS/pad_sys_stop_jp.obj' 'GTOS/vsync_list_stop.obj' 'GTOS/player_pad_init.obj' 'GTOS/pad_raw_buffer.obj' 'GTOS/player_pad_update.obj' 'GTOS/pad_update.obj' 'GTOS/vsync_cb_unregister.obj' 'GTOS/calc_edc.obj' 'GTOS/mc_io.obj' 'GTOS/gtos_sound_data.obj' 'GTOS/mc_list_files.obj' 'GTOS/mc_read_frames.obj' 'GTOS/mc_read_dir_frames.obj' 'GTOS/mc_write_blocks.obj' 'GTOS/mc_read_blocks.obj' 'GTOS/mc_format_card.obj' 'GTOS/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTOS/bios_open_event.obj' 'common/pad_btn_clear.obj' 'common/pad_repeat_step.obj' 'GTOS/pad_act_update_port.obj' 'GTOS/pad_act_poll_all.obj' 'GTOS/mc_slot_to_chan.obj' 'GTOS/mc_find_dir_entry.obj' 'GTOS/gtos_voice_update.obj' 'GTOS/seq_note_on.obj' 'GTOS/gtos_sound_init.obj' 'GTOS/seq_sys_init.obj' 'GTOS/spu_set_reverb_mode.obj' 'GTOS/spu_set_reverb_depth.obj' 'GTOS/gtos_sound_quit.obj' 'GTOS/seq_stop.obj' 'GTOS/inst_bank_relocate.obj' 'GTOS/spu_dma_upload.obj' 'GTOS/pan_volume.obj' 'GTOS/note_to_spu_pitch.obj' 'GTOS/gtos_voice_play.obj' 'GTOS/seq_fade.obj' 'GTOS/gtos_voice_key_off.obj' 'GTOS/gtos_voice_release.obj' 'GTOS/gtos_voice_set_pitch.obj' 'GTOS/gtos_voice_set_volume.obj' 'GTOS/voice_stop_all.obj' 'GTOS/gtos_voice_alloc.obj' 'GTOS/gtos_voice_start.obj' 'GTOS/seq_set_master_volume.obj' 'GTOS/gtos_sound_rdata.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtos.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memset.obj' 'common/heap_free.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'crt/rdata_pad.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_env_find.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTOS/gtos_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMENU')
            printf '%s\n' 'GTMENU/gtmenu_bss_jp.obj' 'start.obj' 'crt_start.obj' 'GTMENU/garage_unpack_ids.obj' 'GTMENU/garage_pack_ids.obj' 'GTMENU/init.obj' 'GTMENU/hw_shutdown.obj' 'GTMENU/main.obj' 'GTMENU/exit_and_save.obj' 'GTMENU/divdi3.obj' 'GTMENU/angle_wrap.obj' 'GTMENU/cursor_snap.obj' 'GTMENU/cursor_move.obj' 'GTMENU/cursor_hit_rects.obj' 'GTMENU/cursor_navigate.obj' 'GTMENU/item_list_init.obj' 'GTMENU/car_list_noop.obj' 'GTMENU/car_list_garage.obj' 'GTMENU/car_list_used.obj' 'GTMENU/car_list_dealer.obj' 'GTMENU/car_list_populate.obj' 'GTMENU/part_list_populate.obj' 'GTMENU/item_list_get.obj' 'GTMENU/game_day_set.obj' 'GTMENU/game_day_get.obj' 'GTMENU/game_day_advance.obj' 'GTMENU/used_car_cycle.obj' 'GTMENU/shop_lists_init.obj' 'GTMENU/save_state_reset.obj' 'GTMENU/shop_lists_clear.obj' 'GTMENU/garage_add_car.obj' 'GTMENU/garage_remove_car.obj' 'GTMENU/garage_car_count.obj' 'GTMENU/shop_car_list.obj' 'GTMENU/shop_clear_stub.obj' 'GTMENU/shop_part_list.obj' 'GTMENU/garage_set_current.obj' 'GTMENU/car_list_select.obj' 'GTMENU/sound_tick.obj' 'GTMENU/sound_init.obj' 'GTMENU/sound_shutdown.obj' 'GTMENU/sound_vsync.obj' 'GTMENU/sound_stop_vsync.obj' 'GTMENU/inst_bank_load.obj' 'GTMENU/bgm_select.obj' 'GTMENU/bgm_play.obj' 'GTMENU/sfx_get_vol.obj' 'GTMENU/bgm_set_vol.obj' 'GTMENU/sfx_set_vol.obj' 'GTMENU/menu_sfx.obj' 'GTMENU/credits_get.obj' 'GTMENU/license_results_ptr.obj' 'GTMENU/license_award.obj' 'GTMENU/license_has_tier.obj' 'GTMENU/cup_result.obj' 'GTMENU/return_mode.obj' 'GTMENU/save_tail_buf.obj' 'GTMENU/save_unpack_ids.obj' 'GTMENU/save_load_buf.obj' 'GTMENU/save_pack_buf.obj' 'GTMENU/gtmenu_run.obj' 'GTMENU/bgm_switch.obj' 'GTMENU/gtmenu_cleanup.obj' 'GTMENU/car_db_reset.obj' 'GTMENU/used_car_table.obj' 'GTMENU/car_db_load.obj' 'GTMENU/realloc_stub.obj' 'GTMENU/car_db_find.obj' 'GTMENU/car_db_entry.obj' 'GTMENU/fitted_parts.obj' 'GTMENU/car_race_filter.obj' 'GTMENU/car_parts_value.obj' 'GTMENU/parts_mark_traded.obj' 'GTMENU/car_matches_maker.obj' 'GTMENU/trade_select_car.obj' 'GTMENU/trade_buy_car.obj' 'GTMENU/trade_list_draw.obj' 'GTMENU/trade_car_info.obj' 'GTMENU/trade_list_event.obj' 'GTMENU/trade_list_create.obj' 'GTMENU/trade_garage_car.obj' 'GTMENU/trade_garage_price.obj' 'GTMENU/trade_choice_boxes.obj' 'GTMENU/trade_options.obj' 'GTMENU/trade_loading.obj' 'GTMENU/trade_page.obj' 'GTMENU/trade_check.obj' 'GTMENU/trade_any_btn.obj' 'GTMENU/trade_choice_noop.obj' 'GTMENU/trade_move_choice.obj' 'GTMENU/trade_state.obj' 'GTMENU/trade_set_page.obj' 'GTMENU/trade_event.obj' 'GTMENU/part_weight_stage.obj' 'GTMENU/part_install.obj' 'GTMENU/part_name.obj' 'GTMENU/part_price.obj' 'GTMENU/parts_mark_owned.obj' 'GTMENU/page_table_lookup.obj' 'GTMENU/carinfo_overlay.obj' 'GTMENU/carinfo_close.obj' 'GTMENU/carinfo_command.obj' 'GTMENU/carinfo_event.obj' 'GTMENU/carinfo_viewport.obj' 'GTMENU/carinfo_open_offer.obj' 'GTMENU/carinfo_buy.obj' 'GTMENU/carinfo_select_car.obj' 'GTMENU/carinfo_spec_buf.obj' 'GTMENU/dealer_list_prepare.obj' 'GTMENU/dealer_list_draw.obj' 'GTMENU/garage_catalog_prepare.obj' 'GTMENU/list_garage_create.obj' 'GTMENU/menu_img_open.obj' 'GTMENU/menu_img_load.obj' 'GTMENU/gtmenu_init.obj' 'GTMENU/submit_frame.obj' 'GTMENU/main_loop.obj' 'GTMENU/page_init.obj' 'GTMENU/page_layout_free.obj' 'GTMENU/page_hit_rects.obj' 'GTMENU/page_hit_invalidate.obj' 'GTMENU/press_button.obj' 'GTMENU/pal_letterbox.obj' 'GTMENU/page_widget_alloc.obj' 'GTMENU/page_widgets.obj' 'GTMENU/page_widgets_trade.obj' 'GTMENU/page_widgets_free.obj' 'GTMENU/page_widgets_count.obj' 'GTMENU/page_widgets_hit.obj' 'GTMENU/page_widget_active.obj' 'GTMENU/page_widget_check.obj' 'GTMENU/page_widget_rect_count.obj' 'GTMENU/menu_resources.obj' 'GTMENU/ui_pulse_wave.obj' 'GTMENU/draw_text_centered.obj' 'GTMENU/draw_text_in_box.obj' 'GTMENU/choice_pair.obj' 'GTMENU/vs_card_error.obj' 'GTMENU/vs_start_choice.obj' 'GTMENU/vs_draw_garage.obj' 'GTMENU/vs_draw_player.obj' 'GTMENU/vs_screen_update.obj' 'GTMENU/vs_player_input.obj' 'GTMENU/vs_screen_handle_pad.obj' 'GTMENU/vs_select.obj' 'GTMENU/vs_screen_event.obj' 'GTMENU/vs_course_event.obj' 'GTMENU/vs_screen.obj' 'GTMENU/vs_screen_free.obj' 'GTMENU/vs_course_open.obj' 'GTMENU/vs_start.obj' 'GTMENU/vs_screen_close.obj' 'GTMENU/vs_screen_enter.obj' 'GTMENU/scroll_list_alloc.obj' 'GTMENU/scroll_list_deactivate.obj' 'GTMENU/scroll_list_draw_car_row.obj' 'GTMENU/scroll_list_draw_part_row.obj' 'GTMENU/scroll_list_draw.obj' 'GTMENU/scroll_list_event.obj' 'GTMENU/scroll_list_get_slot.obj' 'GTMENU/menu_font_emit_tpage.obj' 'GTMENU/menu_font_draw_char.obj' 'GTMENU/menu_font_draw_amount_char.obj' 'GTMENU/menu_font_set_prim_code.obj' 'GTMENU/menu_font_set_color.obj' 'GTMENU/menu_font_line_height.obj' 'GTMENU/menu_font_amount_width.obj' 'GTMENU/menu_font_kern_advance.obj' 'GTMENU/menu_font_measure_text.obj' 'GTMENU/find_char_code.obj' 'GTMENU/font_add_tpage.obj' 'GTMENU/menu_font_draw_text.obj' 'GTMENU/menu_font_draw_simple.obj' 'GTMENU/load_menu_fonts.obj' 'GTMENU/font_print_amount.obj' 'GTMENU/vram_copy_interlaced_field.obj' 'GTMENU/insert_commas.obj' 'GTMENU/pulse_box_reset.obj' 'GTMENU/darken_box.obj' 'GTMENU/pulse_box.obj' 'GTMENU/draw_kanji_text.obj' 'GTMENU/save_load_draw_choice.obj' 'GTMENU/save_load_darken_choices.obj' 'GTMENU/save_load_draw_checking.obj' 'GTMENU/save_load_draw_page.obj' 'GTMENU/save_load_draw.obj' 'GTMENU/save_load_state_machine.obj' 'GTMENU/save_load_event.obj' 'GTMENU/save_load_open.obj' 'GTMENU/save_load_return_to_menu.obj' 'GTMENU/draw_menu_page.obj' 'GTMENU/submit_front_ot.obj' 'GTMENU/mc_request_init.obj' 'GTMENU/save_checksum_ok.obj' 'GTMENU/upload_kanji_vram.obj' 'GTMENU/flush_menu_frames.obj' 'GTMENU/load_menu_page.obj' 'GTMENU/parts_shop_noop.obj' 'GTMENU/create_parts_scroll_list.obj' 'GTMENU/draw_scroll_list_node.obj' 'GTMENU/toggle_racing_mod_color.obj' 'GTMENU/get_racing_mod_color.obj' 'GTMENU/setup_racing_mod_preview.obj' 'GTMENU/set_selected_shop_part.obj' 'GTMENU/buy_part.obj' 'GTMENU/put_on_part.obj' 'GTMENU/unfitted_power.obj' 'GTMENU/buy_confirm.obj' 'GTMENU/prepare_shop_part_preview.obj' 'GTMENU/get_power_before_part.obj' 'GTMENU/get_power_after_part.obj' 'GTMENU/compute_car_spec_summary.obj' 'GTMENU/is_special_race_car.obj' 'GTMENU/alloc_primary_ot_buffers.obj' 'GTMENU/init_menu_ot_pools.obj' 'GTMENU/free_menu_ot_pools.obj' 'GTMENU/get_front_ot.obj' 'GTMENU/load_car.obj' 'GTMENU/load_car_preview_env_tim.obj' 'GTMENU/car_preview_set_viewport.obj' 'GTMENU/car_preview_draw.obj' 'GTMENU/car_preview_current_car.obj' 'GTMENU/car_logo_reset.obj' 'GTMENU/car_logo_load.obj' 'GTMENU/car_logo_load_current.obj' 'GTMENU/logo_draw.obj' 'GTMENU/menu_default_event.obj' 'GTMENU/carinfo_more_close.obj' 'GTMENU/carinfo_more_command.obj' 'GTMENU/carinfo_more_draw.obj' 'GTMENU/carinfo_more_event.obj' 'GTMENU/carinfo_more_open_jp.obj' 'GTMENU/car_spec_close.obj' 'GTMENU/rotor_count.obj' 'GTMENU/car_spec_draw_fitted_parts.obj' 'GTMENU/car_spec_draw_specs.obj' 'GTMENU/car_spec_draw.obj' 'GTMENU/car_spec_event.obj' 'GTMENU/car_spec.obj' 'GTMENU/confirm_close.obj' 'GTMENU/confirm_draw.obj' 'GTMENU/confirm_event.obj' 'GTMENU/confirm_open.obj' 'GTMENU/special_car_command.obj' 'GTMENU/champ_requirement_met.obj' 'GTMENU/check_special_event_entry.obj' 'GTMENU/open_machine_test_notice.obj' 'GTMENU/check_nationality_event_entry.obj' 'GTMENU/dispatch_race_command.obj' 'GTMENU/on_menu_page_enter.obj' 'GTMENU/dispatch_menu_command.obj' 'GTMENU/page_pulse_reset.obj' 'GTMENU/draw_event_trophies.obj' 'GTMENU/credit_balance.obj' 'GTMENU/current_car_name.obj' 'GTMENU/game_day.obj' 'GTMENU/license_results.obj' 'GTMENU/page_pulse.obj' 'GTMENU/hifi_overlay.obj' 'GTMENU/resource_name_index.obj' 'GTMENU/resource_name_lookup.obj' 'GTMENU/init_menu_display.obj' 'GTMENU/input_init.obj' 'GTMENU/cursor_history_set.obj' 'GTMENU/cursor_history_find.obj' 'GTMENU/cursor_history_clear.obj' 'GTMENU/open_menu_entry_page.obj' 'GTMENU/init_kanji_vram_cache.obj' 'GTMENU/get_kanji_vram_cache.obj' 'GTMENU/menu_frame_step.obj' 'GTMENU/free_page_nodes.obj' 'GTMENU/free_page_anchors.obj' 'GTMENU/init_cursor_rect_list.obj' 'GTMENU/set_cursor_rect_list.obj' 'GTMENU/get_default_cursor_rect_list.obj' 'GTMENU/pad_buttons_to_dir9.obj' 'GTMENU/snap_cursor_to_rect.obj' 'GTMENU/move_cursor_pos.obj' 'GTMENU/save_cursor_rect_pos.obj' 'GTMENU/load_cursor_rect_pos.obj' 'GTMENU/count_link_areas.obj' 'GTMENU/circle_to_bounding_rect.obj' 'GTMENU/point_in_rect.obj' 'GTMENU/init_menu_config.obj' 'GTMENU/load_menu_resource_by_name.obj' 'GTMENU/load_menu_resource_by_id.obj' 'GTMENU/init_menu_resource_archive.obj' 'GTMENU/menu_icons.obj' 'GTMENU/pulse_sprite.obj' 'GTMENU/get_pad_state.obj' 'GTMENU/set_pad2_enabled.obj' 'GTMENU/menu_dispatch_frame.obj' 'GTMENU/set_game_mode.obj' 'GTMENU/add_draw_area.obj' 'GTMENU/selection_bar.obj' 'GTMENU/back_page.obj' 'GTMENU/gtmenu_fonts.obj' 'GTMENU/draw_page_nodes.obj' 'GTMENU/page_layout.obj' 'GTMENU/background_tim.obj' 'GTMENU/set_background_state.obj' 'GTMENU/load_archive_image.obj' 'GTMENU/load_background_image.obj' 'GTMENU/load_and_draw_background_tim.obj' 'GTMENU/draw_background_tiles.obj' 'GTMENU/free_link_area_groups.obj' 'GTMENU/alloc_page_node_list.obj' 'GTMENU/parse_tag_anchor.obj' 'GTMENU/parse_tag_area.obj' 'GTMENU/parse_tag_basefont.obj' 'GTMENU/parse_tag_body.obj' 'GTMENU/parse_tag_br.obj' 'GTMENU/parse_tag_caption.obj' 'GTMENU/parse_tag_div.obj' 'GTMENU/parse_tag_hr.obj' 'GTMENU/parse_tag_list_item.obj' 'GTMENU/parse_tag_table.obj' 'GTMENU/parse_tag_td.obj' 'GTMENU/parse_tag_th.obj' 'GTMENU/parse_tag_tr.obj' 'GTMENU/parse_tag_list_types.obj' 'GTMENU/append_page_text.obj' 'GTMENU/append_page_tag_node.obj' 'GTMENU/append_page_node.obj' 'GTMENU/set_cursor_visibility.obj' 'GTMENU/reset_cursor_timer.obj' 'GTMENU/title_timeout.obj' 'GTMENU/used_sell_close.obj' 'GTMENU/carwash_draw.obj' 'GTMENU/carwash_has_car.obj' 'GTMENU/carwash_open.obj' 'GTMENU/race_info_close.obj' 'GTMENU/race_info_draw.obj' 'GTMENU/race_info_event.obj' 'GTMENU/race_info_open.obj' 'GTMENU/free_page_node.obj' 'GTMENU/send_pad_event.obj' 'GTMENU/hit_test_cursor.obj' 'GTMENU/draw_cursor.obj' 'GTMENU/store_cursor_pos.obj' 'GTMENU/draw_page_text.obj' 'GTMENU/draw_page_image.obj' 'GTMENU/begin_page_anchor.obj' 'GTMENU/draw_page_table.obj' 'GTMENU/page_box_draw.obj' 'GTMENU/apply_page_tag.obj' 'GTMENU/link_area_free.obj' 'GTMENU/append_page_anchor.obj' 'GTMENU/read_s16.obj' 'GTMENU/link_area_add.obj' 'GTMENU/read_u24.obj' 'GTMENU/page_bg_image.obj' 'GTMENU/page_bg_color.obj' 'GTMENU/page_image.obj' 'GTMENU/page_break.obj' 'GTMENU/page_table.obj' 'GTMENU/page_cell_read.obj' 'GTMENU/link_area_group.obj' 'GTMENU/read_length.obj' 'GTMENU/page_node.obj' 'GTMENU/page_link_hit_test.obj' 'GTMENU/cursor_save_bg.obj' 'GTMENU/text_align.obj' 'GTMENU/page_align_x.obj' 'GTMENU/draw_outlined_glyph.obj' 'GTMENU/image_wrap.obj' 'GTMENU/draw_link_underline.obj' 'GTMENU/add_page_link_rect.obj' 'GTMENU/count_page_link_rects.obj' 'GTMENU/load_mdec_image.obj' 'GTMENU/find_link_area_group.obj' 'GTMENU/draw_page_rect.obj' 'GTMENU/load_page_tim_tex.obj' 'GTMENU/draw_page_tim_image.obj' 'GTMENU/draw_page_cached_image.obj' 'GTMENU/measure_page_table.obj' 'GTMENU/draw_page_table_borders.obj' 'GTMENU/link_area_append_node.obj' 'GTMENU/image_ext_flags.obj' 'GTMENU/append_link_area_group.obj' 'GTMENU/rect_contains_point.obj' 'GTMENU/link_area.obj' 'GTMENU/draw_cached_glyph.obj' 'GTMENU/alloc_page_link_rect.obj' 'GTMENU/append_page_link_rect.obj' 'GTMENU/measure_text_nodes.obj' 'GTMENU/measure_text_span.obj' 'GTMENU/measure_text_control.obj' 'GTMENU/build_transmission_spec.obj' 'GTMENU/build_gear_chart.obj' 'GTMENU/compute_car_gear_chart.obj' 'GTMENU/eval_engine_curve.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMENU/eval_turbo_boost_clamped.obj' 'GTMENU/init_turbo_boost_curve.obj' 'GTMENU/compute_dyno_curve.obj' 'GTMENU/compute_car_max_power.obj' 'GTMENU/gtmenu_sound_data.obj' 'GTMENU/spu_driver_init.obj' 'GTMENU/spu_voice_update.obj' 'GTMENU/gtmenu_seq_note_on.obj' 'GTMENU/gtmenu_seq_driver_init.obj' 'GTMENU/spu_set_reverb_preset.obj' 'GTMENU/spu_set_reverb_enable.obj' 'GTMENU/spu_set_reverb_vol.obj' 'GTMENU/spu_driver_quit.obj' 'GTMENU/inst_bank_relocate.obj' 'GTMENU/spu_dma_upload.obj' 'GTMENU/seq_bank_relocate.obj' 'GTMENU/gtmenu_seq_control.obj' 'GTMENU/seq_stop.obj' 'GTMENU/spu_pan_volume.obj' 'GTMENU/spu_note_to_pitch.obj' 'GTMENU/gtmenu_voice_play.obj' 'GTMENU/gtmenu_voice_key_off.obj' 'GTMENU/gtmenu_voice_release.obj' 'GTMENU/gtmenu_voice_set_pitch.obj' 'GTMENU/gtmenu_voice_set_volume.obj' 'GTMENU/spu_silence.obj' 'GTMENU/gtmenu_voice_alloc.obj' 'GTMENU/gtmenu_voice_start.obj' 'GTMENU/gtmenu_sound_rdata.obj' 'GTMENU/cd_dir_read.obj' 'GTMENU/cd_dir_cache.obj' 'GTMENU/cd_dir_find_entry.obj' 'GTMENU/cd_set_mode_flag.obj' 'GTMENU/load_system_dat.obj' 'GTMENU/gtmenu_spu_state_load.obj' 'GTMENU/cd_load_file_retry.obj' 'GTMENU/gtmenu_spu_state_save.obj' 'GTMENU/exec_overlay_stub.obj' 'GTMENU/upload_tim_default.obj' 'GTMENU/draw_end_screen_strips.obj' 'GTMENU/end_screen_draw.obj' 'GTMENU/end_screen.obj' 'GTMENU/handoff_state_and_reboot.obj' 'GTOS/fixed_sqrt.obj' 'GTMENU/find_carcode_index.obj' 'GTMENU/find_car_db_entry.obj' 'GTMENU/lookup_car_db_entry.obj' 'GTMENU/load_carinf_db.obj' 'GTMENU/copy_car_spec.obj' 'GTMENU/apply_part_commands.obj' 'GTMENU/build_tuned_car_spec.obj' 'GTMENU/part_settings_2.obj' 'GTMENU/table_row.obj' 'GTMENU/part_row_matches_id.obj' 'GTMENU/car_part_slot_ptr.obj' 'GTMENU/draw_filled_rect.obj' 'GTMENU/emit_draw_area_prim.obj' 'GTMENU/string_table_nth.obj' 'GTMENU/init_string_table_ptrs.obj' 'GTMENU/get_car_color_count.obj' 'GTMENU/find_car_color_by_key.obj' 'GTMENU/get_car_color_name.obj' 'GTMENU/cd_open_archive_header.obj' 'GTMENU/cd_load_archive_entry.obj' 'GTMENU/upload_tim_image.obj' 'GTMENU/glyph_cache_flush.obj' 'GTMENU/disp_draw_ot.obj' 'GTMENU/disp_swap_buffers.obj' 'GTMENU/draw_rect_outline.obj' 'GTMENU/draw_line_f2.obj' 'GTMENU/measure_kerned_string.obj' 'GTMENU/load_packed_tpage_tex.obj' 'GTMENU/emit_tpage_prim.obj' 'GTMENU/jis_to_sjis.obj' 'GTMENU/draw_glyph_jp.obj' 'GTMENU/pslz_decompress.obj' 'GTMENU/disp_reset_ot.obj' 'GTMENU/gtmenu_ot_init.obj' 'GTMENU/prim_buf_init.obj' 'GTMENU/gtmenu_ot_insert.obj' 'GTMENU/gtmenu_ot_remove.obj' 'GTMENU/gtmenu_save_icon.obj' 'GTMENU/car_file_set_base.obj' 'GTMENU/gtmenu_sincos.obj' 'GTMENU/load_car_slots.obj' 'GTMENU/car_file_path.obj' 'GTMENU/camera_build_frustum.obj' 'GTMENU/transform_init.obj' 'GTMENU/rotation_from_yxz.obj' 'GTMENU/rotate_vector_long.obj' 'GTMENU/camera_build_view_rotation.obj' 'GTMENU/set_camera.obj' 'GTMENU/draw_car_3d.obj' 'GTOS/car_shadow_render.obj' 'GTMENU/gte_load_rot_mat_neg_y.obj' 'GTMENU/emit_sprt_prim.obj' 'GTMENU/disp_set_video_mode.obj' 'GTMENU/disp_reset_and_apply.obj' 'GTMENU/glyph_cache_init.obj' 'GTMENU/glyph_cache_set_rect.obj' 'GTMENU/disp_begin_frame.obj' 'GTMENU/decompress_archive_entry.obj' 'GTMENU/upload_tim_block.obj' 'GTMENU/mdec_vlc_decode.obj' 'GTMENU/draw_convex_poly_f.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_expand_1bpp_4bpp.obj' 'GTMENU/cd_set_idle_callbacks.obj' 'GTMENU/cd_pause_stream.obj' 'GTMENU/cd_seek_current_sector.obj' 'GTMENU/cd_read_async.obj' 'GTMENU/skip_byte_records.obj' 'GTMENU/cd_load.obj' 'GTMENU/cd_load_retry_hook.obj' 'GTMENU/disp_set_vsync_mode.obj' 'GTMENU/disp_set_clear_color.obj' 'GTMENU/loop_default_vsync_hook.obj' 'GTMENU/loop_vsync_trampoline.obj' 'GTMENU/run_display_loop.obj' 'GTMENU/get_carcode_count.obj' 'GTMENU/get_carcode_entry.obj' 'GTMENU/get_carinf_filename.obj' 'GTMENU/init_carinf_subtable.obj' 'GTMENU/cd_search_file.obj' 'GTMENU/cd_read_sectors_sync.obj' 'GTMENU/cd_read_lz_stream.obj' 'GTMENU/gtmenu_ot_draw.obj' 'GTMENU/disp_wait_vsync.obj' 'GTMENU/disp_apply_envs.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMENU/gtmenu_ot_reset.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMENU/car_file_load_entry.obj' 'GTMENU/car_model_mesh.obj' 'GTMENU/camera_frustum.obj' 'GTMENU/matrix_to_euler_yxz.obj' 'GTMENU/gtmenu_matrix_transpose.obj' 'GTMENU/gtmenu_matrix_mul.obj' 'GTMENU/render_ctx_set_camera.obj' 'GTMENU/select_model_lod.obj' 'GTMENU/gte_set_rot_mat_neg_y.obj' 'GTMENU/gtmenu_matrix_scale.obj' 'GTMENU/matrix_shift_left.obj' 'GTMENU/matrix_shift_right.obj' 'GTMENU/gtmenu_set_mv_matrix_neg_y.obj' 'GTMENU/gte_load_light_matrices.obj' 'GTMENU/frustum_test_bbox.obj' 'GTMENU/gte_rotate_svector.obj' 'GTMENU/matrix_negate_y_row.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMENU/wheel_build_matrix.obj' 'GTMENU/gtmenu_mesh_hdr.obj' 'GTMENU/gtmenu_meshes.obj' 'GTMENU/draw_car_wheel.obj' 'GTMENU/gtmenu_video_modes.obj' 'GTMENU/gtmenu_huff.obj' 'GTMENU/clip_and_light_poly.obj' 'GTMENU/prim_buf_select_disp.obj' 'GTMENU/cd_idle_sync_cb.obj' 'GTMENU/cd_on_lid_open.obj' 'GTMENU/cd_toc_check.obj' 'GTMENU/cd_is_idle.obj' 'GTMENU/cd_wait_read_done.obj' 'GTMENU/gtmenu_ot_last_tag.obj' 'GTMENU/disp_put_disp_env.obj' 'GTMENU/model_square_lod_dists.obj' 'GTMENU/model_relocate_wheel_data.obj' 'GTMENU/camera_build_horiz_planes.obj' 'GTMENU/fixed_asin.obj' 'GTMENU/fixed_atan2.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMENU/gtmenu_math_tables.obj' 'GTMENU/prim_buf_switch.obj' 'GTMENU/bcd_to_uint.obj' 'GTMENU/uint_to_bcd.obj' 'GTMENU/cd_send_cmd_async.obj' 'GTMENU/vec2_normalize_q12.obj' 'GTMENU/pad_hw_init.obj' 'GTMENU/vsync_mgr_init.obj' 'GTMENU/mc_sw_ioe_cb.obj' 'GTMENU/mc_events.obj' 'GTMENU/pad_hw_shutdown.obj' 'GTMENU/vsync_mgr_shutdown.obj' 'GTMENU/compute_state_checksum.obj' 'GTMENU/mc_driver.obj' 'GTMENU/pad_poll_all.obj' 'GTMENU/mc_format_slot.obj' 'GTMENU/mc_create_save_file.obj' 'GTMENU/reset_pad_state.obj' 'GTMENU/mouse_state_init.obj' 'GTMENU/pad_get_raw_buf.obj' 'GTMENU/pad_update_buttons.obj' 'common/spu_set_transfer_mode.obj' 'GTMENU/spu_set_transfer_addr.obj' 'GTMENU/vsync_cb_dispatch.obj' 'GTMENU/vsync_cb_unregister.obj' 'GTMENU/open_and_enable_event.obj' 'GTMENU/mc_slot_to_channel.obj' 'common/mc_decode_event_status.obj' 'GTMENU/pad_poll_actuator.obj' 'GTMENU/pad_scan_ports.obj' 'GTMENU/pad_clear_edges.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtmenu.obj' 'crt/libgcc2.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'common/heap_free.obj' 'common/heap_alloc.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMENU/gtmenu_realloc.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMENU/gtmenu_strcasecmp.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_merge_next.obj' 'common/heap_split_block.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/str_skip_token.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMENU/gtmenu_crt_buf.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTMENU/gtmenu_bss_hi_jp.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMAIN')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMAIN/gtmain_bss.obj' 'GTMAIN/course_block_draw.obj' 'GTMAIN/course_block_draw_clipped.obj' 'GTMAIN/scene_mesh_draw.obj' 'GTMAIN/scene_mesh_draw_clipped.obj' 'GTMAIN/gtmain_entry_jp.obj' 'GTMAIN/gtmain_audio_tick.obj' 'GTMAIN/init.obj' 'GTMAIN/gtmain_shutdown.obj' 'GTMAIN/gtmain_exec_next.obj' 'GTMAIN/sky_draw_mesh.obj' 'GTMAIN/sky_draw.obj' 'GTMAIN/sky_or_music_file.obj' 'GTMAIN/sky_flat_textures.obj' 'GTMAIN/sky_load_west.obj' 'GTMAIN/load_sky.obj' 'GTMAIN/camera_cycle_car.obj' 'GTMAIN/rotation_from_direction.obj' 'GTMAIN/course_camera.obj' 'GTMAIN/camera_distance.obj' 'GTMAIN/camera_path_linear.obj' 'GTMAIN/camera_path_spline.obj' 'GTMAIN/camera_path_sample.obj' 'GTMAIN/fixed_camera.obj' 'GTMAIN/preset_camera.obj' 'GTMAIN/zoom_camera.obj' 'GTMAIN/gtmain_intro_camera_jp.obj' 'GTMAIN/camera_chase_intro.obj' 'GTMAIN/camera_countdown.obj' 'GTMAIN/camera_projection.obj' 'GTMAIN/car_view.obj' 'GTMAIN/race_camera.obj' 'GTMAIN/split_mode.obj' 'GTMAIN/camera_leading_view.obj' 'GTMAIN/camera_mode.obj' 'GTMAIN/car_camera_visibility.obj' 'GTMAIN/camera_queries.obj' 'GTMAIN/car_spec_lookup.obj' 'GTMAIN/car_model_id_resolve.obj' 'GTMAIN/garage_player_car_load.obj' 'GTMAIN/player_car_record_load.obj' 'GTMAIN/player_car_record_save.obj' 'GTMAIN/opponent_car_specs.obj' 'GTMAIN/player_reset.obj' 'GTMAIN/garage_add_car.obj' 'GTMAIN/opponent_lineup_clear.obj' 'GTMAIN/car_group_find.obj' 'GTMAIN/ptr_list_length.obj' 'GTMAIN/car_color_group.obj' 'GTMAIN/opponent_car_pick.obj' 'GTMAIN/opponent_lineup_gen.obj' 'GTMAIN/qualifying_times_gen.obj' 'GTMAIN/car_loader_tables.obj' 'GTMAIN/race_param_index.obj' 'GTMAIN/race_params_load.obj' 'GTMAIN/opponent_grid_shift.obj' 'GTMAIN/player_race_entry.obj' 'GTMAIN/ghost_race_entry.obj' 'GTMAIN/opponent_race_entries.obj' 'GTMAIN/car_setup.obj' 'GTMAIN/car_front_overhang.obj' 'GTMAIN/car_half_extents.obj' 'GTMAIN/car_grid_place.obj' 'GTMAIN/race_state_init.obj' 'GTMAIN/player_transmission_set.obj' 'GTMAIN/input_recording_finish.obj' 'GTMAIN/race_session_finalize.obj' 'GTMAIN/championship_points_log.obj' 'GTMAIN/championship_points_clear.obj' 'GTMAIN/championship_points_load.obj' 'GTMAIN/player_rank_promote.obj' 'GTMAIN/championship_grid_reorder.obj' 'GTMAIN/car_vibration.obj' 'GTMAIN/car_controls_decode.obj' 'GTMAIN/car_pose_convert.obj' 'GTMAIN/car_render_pose.obj' 'GTMAIN/race_cars_update.obj' 'GTMAIN/course_surface_probe.obj' 'GTMAIN/race_standings_sort.obj' 'GTMAIN/race_standings_draw.obj' 'GTMAIN/championship_standings_draw.obj' 'GTMAIN/gtmain_replay_course_names_jp.obj' 'GTMAIN/car_camera_sort.obj' 'GTMAIN/car_render_lighting.obj' 'GTMAIN/car_model_draw.obj' 'GTMAIN/race_cars_draw.obj' 'GTMAIN/mirror_cars_draw.obj' 'GTMAIN/car_rank_find.obj' 'GTMAIN/ghost_replay_validate.obj' 'GTMAIN/ghost_replay_update.obj' 'GTMAIN/course_car_lighting.obj' 'GTMAIN/race_car_models_load.obj' 'GTMAIN/trophy_models_load.obj' 'GTMAIN/championship_theme.obj' 'GTMAIN/gt_event_record.obj' 'GTMAIN/championship_opponents.obj' 'GTMAIN/gt_event_records_load.obj' 'GTMAIN/race_record.obj' 'GTMAIN/race_credits_award.obj' 'GTMAIN/race_prize_award.obj' 'GTMAIN/championship_finish_jp.obj' 'GTMAIN/championship_finish_update.obj' 'GTMAIN/speed_test_draw.obj' 'GTMAIN/gtmain_speed_test_labels_jp.obj' 'GTMAIN/free_run_records_load.obj' 'GTMAIN/speed_test_title.obj' 'GTMAIN/speed_test_record.obj' 'GTMAIN/grid_sector.obj' 'GTMAIN/course_grid_pos.obj' 'GTMAIN/course_grid_origin.obj' 'GTMAIN/sector_origin.obj' 'GTMAIN/find_course_sector.obj' 'GTMAIN/course_sector.obj' 'GTMAIN/sector_normal.obj' 'GTMAIN/wall_probe.obj' 'GTMAIN/course_distance.obj' 'GTMAIN/course_walls_intersect.obj' 'GTMAIN/camera_event_find.obj' 'GTMAIN/course_header_fixup.obj' 'GTMAIN/course_wall_edges_skip.obj' 'GTMAIN/course_surface_grid_fixup.obj' 'GTMAIN/course_vis_list_skip.obj' 'GTMAIN/course_blocks_fixup.obj' 'GTMAIN/course_camera_path_skip.obj' 'GTMAIN/course_camera_events_fixup.obj' 'GTMAIN/course_data.obj' 'GTMAIN/course_fog_lut.obj' 'GTMAIN/loaded_course_reset.obj' 'GTMAIN/gtmain_class_records_jp.obj' 'GTMAIN/course_load.obj' 'GTMAIN/gtmain_crs_dbg_rdata.obj' 'GTMAIN/surface_polygon_find.obj' 'GTMAIN/course_blocks_draw.obj' 'GTMAIN/course_surface_query.obj' 'GTMAIN/arcade_opponents.obj' 'GTMAIN/load_arcade_records.obj' 'GTMAIN/arcade_race_result.obj' 'GTMAIN/arcade_finish.obj' 'GTMAIN/arcade_finish_update.obj' 'GTMAIN/load_time_attack_records.obj' 'GTMAIN/time_attack_result.obj' 'GTMAIN/time_attack_finish.obj' 'GTMAIN/time_attack_finish_update.obj' 'GTMAIN/clear_battle_times.obj' 'GTMAIN/battle_result.obj' 'GTMAIN/battle_finish.obj' 'GTMAIN/battle_finish_update.obj' 'GTMAIN/arcade_car_count.obj' 'GTMAIN/course_billboards_draw.obj' 'GTMAIN/draw_course_light_flares.obj' 'GTMAIN/course_block_matrix.obj' 'GTMAIN/course_block_lod_draw.obj' 'GTMAIN/session_state_init.obj' 'GTMAIN/session_init.obj' 'GTMAIN/race_assets_reset.obj' 'GTMAIN/race_and_replay_jp.obj' 'GTMAIN/course_2p_select.obj' 'GTMAIN/string_list_index.obj' 'GTMAIN/course_indices.obj' 'GTMAIN/arcade_session.obj' 'GTMAIN/car_dirt_level.obj' 'GTMAIN/championship_session.obj' 'GTMAIN/gt_mode_session.obj' 'GTMAIN/replay_session.obj' 'GTMAIN/session.obj' 'GTMAIN/gtmain_license_titles_jp.obj' 'GTMAIN/player_pad_axes_reset.obj' 'GTMAIN/player_pad_clear.obj' 'GTMAIN/player_pads.obj' 'GTMAIN/player_pad_map.obj' 'GTMAIN/player_pad_poll.obj' 'GTMAIN/player_pads_update.obj' 'GTMAIN/glyph_cache_init.obj' 'GTMAIN/text_line.obj' 'GTMAIN/description_panel.obj' 'GTMAIN/gtmain_license_tests_jp.obj' 'GTMAIN/description_shade.obj' 'GTMAIN/license_examination_draw.obj' 'GTMAIN/license_header_bars.obj' 'GTMAIN/license_scroll_limit_jp.obj' 'GTMAIN/license_cursor_colour.obj' 'GTMAIN/license_screen_confirm.obj' 'GTMAIN/license_banner_jp.obj' 'GTMAIN/license_briefing_begin.obj' 'GTMAIN/gtmain_license_classes_jp.obj' 'GTMAIN/license_description.obj' 'GTMAIN/license_result_draw.obj' 'GTMAIN/license_test_hud.obj' 'GTMAIN/license_group_info.obj' 'GTMAIN/license_completion_masks.obj' 'GTMAIN/license_passed.obj' 'GTMAIN/license_names.obj' 'GTMAIN/license_title.obj' 'GTMAIN/license_setup.obj' 'GTMAIN/license_record.obj' 'GTMAIN/blank_display.obj' 'GTMAIN/race_buffers.obj' 'GTMAIN/race_display.obj' 'GTMAIN/xa_track_restart.obj' 'GTMAIN/play_xa_track.obj' 'GTMAIN/pad_vibration_stop.obj' 'GTMAIN/race_stage_load_jp.obj' 'GTMAIN/replay_header_init.obj' 'GTMAIN/replay_times_commit.obj' 'GTMAIN/race_finish_jp.obj' 'GTMAIN/split_screen_begin.obj' 'GTMAIN/race_frame_finish.obj' 'GTMAIN/rear_view_mirror_draw.obj' 'GTMAIN/race_frame_draw.obj' 'GTMAIN/race_loop.obj' 'GTMAIN/meter_point_rotate.obj' 'GTMAIN/tachometer_dial_draw.obj' 'GTMAIN/meter_gear.obj' 'GTMAIN/meter.obj' 'GTMAIN/gtmain_license_end_labels_jp.obj' 'GTMAIN/tachometer.obj' 'GTMAIN/tim_pixels.obj' 'GTMAIN/hud_textured_quad.obj' 'GTMAIN/race_hud_noop.obj' 'GTMAIN/wheel_icon_tim.obj' 'GTMAIN/tire_temperature_color.obj' 'GTMAIN/save_game_load.obj' 'GTMAIN/save_game_store.obj' 'GTMAIN/replay_block_size.obj' 'GTMAIN/replay_buffer_save.obj' 'GTMAIN/pause_menu_setup.obj' 'GTMAIN/gtmain_car_table.obj' 'GTMAIN/pause_menu_update.obj' 'GTMAIN/pause_menu_draw.obj' 'GTMAIN/car_buffer.obj' 'GTMAIN/input_stream_play.obj' 'GTMAIN/input_stream_record.obj' 'GTMAIN/input_stream_finish.obj' 'GTMAIN/total_time.obj' 'GTMAIN/lap_times.obj' 'GTMAIN/lap_time_append.obj' 'GTMAIN/current_lap_time.obj' 'GTMAIN/lap_time_list.obj' 'GTMAIN/distance_checkpoints_clear.obj' 'GTMAIN/lap_result.obj' 'GTMAIN/car_finish_time_record.obj' 'GTMAIN/lap_time_display.obj' 'GTMAIN/race_gap.obj' 'GTMAIN/race_timing.obj' 'GTMAIN/gtmain_race_tables.obj' 'GTMAIN/race_timers_update.obj' 'GTMAIN/lap_time_banner_draw.obj' 'GTMAIN/quad_words_copy.obj' 'GTMAIN/tim_image_skip_load.obj' 'GTMAIN/smoke_particle_noop.obj' 'GTMAIN/smoke_particles_clear.obj' 'GTMAIN/smoke_particles_update.obj' 'GTMAIN/smoke_particle_alloc.obj' 'GTMAIN/smoke_particles_draw.obj' 'GTMAIN/draw_billboard_polys.obj' 'GTMAIN/draw_object_light_flares.obj' 'GTMAIN/course_objects_draw.obj' 'GTMAIN/course_mesh_pool_relocate.obj' 'GTMAIN/gtmain_race_result_labels_jp.obj' 'GTMAIN/course_data_skip_entries.obj' 'GTMAIN/center_text_entries.obj' 'GTMAIN/center_race_labels.obj' 'GTMAIN/race_result_headings.obj' 'GTMAIN/set_race_title_text.obj' 'GTMAIN/race_status_banner.obj' 'GTMAIN/race_position.obj' 'GTMAIN/lap_counter_draw.obj' 'GTMAIN/lap_record_banner.obj' 'GTMAIN/split_time_delta.obj' 'GTMAIN/replay_label.obj' 'GTMAIN/split_hud.obj' 'GTMAIN/race_message.obj' 'GTMAIN/course_map.obj' 'GTMAIN/race_hud_draw.obj' 'GTMAIN/replay_start_captions.obj' 'GTMAIN/mode_race_hud.obj' 'GTMAIN/start_countdown.obj' 'GTMAIN/championship_start_caption.obj' 'GTMAIN/race_title_countdown.obj' 'GTMAIN/result_banner.obj' 'GTMAIN/choice_box_blink.obj' 'GTMAIN/gtmain_menu_panel.obj' 'GTMAIN/gtmain_replay_panel_jp.obj' 'GTMAIN/transmission_choice_update.obj' 'GTMAIN/tex_table_init.obj' 'GTMAIN/tex_table_find.obj' 'GTMAIN/tim_upload_clut.obj' 'GTMAIN/tim_upload_pixels.obj' 'GTMAIN/tex_table_load_tims.obj' 'GTMAIN/car_voice_update.obj' 'GTMAIN/play_sfx_pan.obj' 'GTMAIN/play_race_sfx.obj' 'GTMAIN/for_each_car.obj' 'GTMAIN/engine_reverb.obj' 'GTMAIN/car_engines.obj' 'GTMAIN/car_sound_stop.obj' 'GTMAIN/car_audio_update.obj' 'GTMAIN/all_car_audio_update.obj' 'GTMAIN/spu_enable_audio.obj' 'GTMAIN/load_race_sfx_bank.obj' 'GTMAIN/reset_engine_bank_cache.obj' 'GTMAIN/eng_bank_load.obj' 'GTMAIN/car_banks.obj' 'GTMAIN/result_start_music.obj' 'GTMAIN/text_slide_in_fast.obj' 'GTMAIN/result_animate.obj' 'GTMAIN/menu_layout_find.obj' 'GTMAIN/result_draw_names.obj' 'GTMAIN/result_update.obj' 'GTMAIN/result_screen.obj' 'GTMAIN/vs_result_update.obj' 'GTMAIN/vs_result_draw.obj' 'GTMAIN/vs_result_init.obj' 'GTMAIN/speed_test_result_update.obj' 'GTMAIN/speed_test_result_screen.obj' 'GTMAIN/name_entry.obj' 'GTMAIN/name_entry_init.obj' 'GTMAIN/speed_test_time_result.obj' 'GTMAIN/1000m_result.obj' 'GTMAIN/max_speed_result.obj' 'GTMAIN/text_slide_in.obj' 'GTMAIN/format_credit_amount.obj' 'GTMAIN/prize_result_update.obj' 'GTMAIN/credit_amount.obj' 'GTMAIN/prize_result_draw.obj' 'GTMAIN/prize_and_champion_screens.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTMAIN/count_unlocked_bonus_tracks.obj' 'GTMAIN/arcade_tracks_cleared_normal.obj' 'GTMAIN/menu_call_callback.obj' 'GTMAIN/strip_arcade_course_prefix.obj' 'GTMAIN/menu_stack_push.obj' 'GTOS/menu_slide_start.obj' 'GTMAIN/menu_slide_transition.obj' 'GTMAIN/menu_system_update.obj' 'GTMAIN/draw_kanji_string.obj' 'GTMAIN/draw_mixed_kanji_string.obj' 'GTMAIN/kanji_string_width.obj' 'GTMAIN/kanji_enable.obj' 'GTMAIN/fixed_number_text_width.obj' 'GTMAIN/draw_fixed_number_text.obj' 'GTMAIN/spin_quick_menu_car.obj' 'GTMAIN/race_menu_names.obj' 'GTMAIN/quick_menu_update.obj' 'GTMAIN/quick_menu_draw.obj' 'GTMAIN/race_grid_update.obj' 'GTMAIN/backdrop.obj' 'GTMAIN/ranking_records.obj' 'GTMAIN/challenge_records_screen.obj' 'GTMAIN/record_time.obj' 'GTMAIN/course_times_jp.obj' 'GTMAIN/time_records_draw.obj' 'GTMAIN/quick_menu_screens.obj' 'GTMAIN/quick_menu.obj' 'GTMAIN/license_screen_noop.obj' 'GTMAIN/tuning_screen_draw_noop.obj' 'GTMAIN/step_title_animation.obj' 'GTMAIN/draw_license_header.obj' 'GTMAIN/draw_sliding_title.obj' 'GTMAIN/draw_full_screen_image.obj' 'GTMAIN/license_result_update.obj' 'GTMAIN/license_menu_update.obj' 'GTMAIN/license_menu_draw.obj' 'GTMAIN/gtmain_license_screens_jp.obj' 'GTMAIN/license_records_update.obj' 'GTMAIN/gtmain_jp_strings.obj' 'GTMAIN/pit_menu_assets.obj' 'GTMAIN/pit_menu.obj' 'GTMAIN/race_menu_root_update.obj' 'GTOS/gtmain_cup_labels_jp.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTMAIN/race_menu_loop_setup.obj' 'GTMAIN/menu_context_init.obj' 'GTMAIN/draw_spaced_text.obj' 'GTMAIN/text_width_spaced.obj' 'GTMAIN/draw_text_fixed_pitch.obj' 'GTOS/format_power.obj' 'GTMAIN/time_has_hours.obj' 'GTMAIN/font_text_width.obj' 'GTMAIN/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTMAIN/draw_flat_triangle.obj' 'GTMAIN/scroll_menu_reset.obj' 'GTMAIN/scroll_menu_clamp_window.obj' 'GTMAIN/scroll_menu_set_selected.obj' 'GTMAIN/scroll_menu_sync_previous.obj' 'GTMAIN/scroll_menu_height.obj' 'GTMAIN/scroll_menu_input.obj' 'GTOS/gtmain_scroll_menu_jp.obj' 'GTMAIN/draw_car_preview.obj' 'GTMAIN/keyboard_state_init.obj' 'GTMAIN/keyboard_set_text.obj' 'GTMAIN/keyboard_input.obj' 'GTMAIN/keyboard_text_field.obj' 'GTMAIN/keyboard_char_slots.obj' 'GTOS/keyboard_draw.obj' 'GTMAIN/machine_get.obj' 'GTMAIN/render_menu_model.obj' 'GTMAIN/spin_object_init.obj' 'GTMAIN/relocate_prize_model_set.obj' 'GTOS/car_display_render.obj' 'GTMAIN/mc_invoke_draw_callback.obj' 'GTMAIN/mc_centered_notice.obj' 'GTMAIN/mc_two_line_notice.obj' 'GTMAIN/mc_clear_work_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTMAIN/mc_cancel_flag.obj' 'GTMAIN/mc_choice_input.obj' 'GTOS/gtmain_memcard_data_jp.obj' 'GTMAIN/mc_state_machine.obj' 'GTMAIN/mc_choice_transition.obj' 'GTOS/gtmain_memory_card_jp.obj' 'GTMAIN/mc_set_file.obj' 'GTMAIN/mc_game_data_setup.obj' 'GTMAIN/mc_file_prepare.obj' 'GTMAIN/draw_record_row.obj' 'GTMAIN/tab_bar_reset.obj' 'GTMAIN/draw_tab_bar_item.obj' 'GTOS/menu_list_draw.obj' 'GTOS/gtmain_front_icons.obj' 'GTMAIN/gtmain_font_glyphs_jp.obj' 'GTMAIN/bitmap_font_text.obj' 'GTMAIN/setup_invoke_handler.obj' 'GTMAIN/setup_value_to_level.obj' 'GTMAIN/setup_level_to_value.obj' 'GTMAIN/setup_suspension.obj' 'GTMAIN/setup_front_stabilizer.obj' 'GTMAIN/setup_brake.obj' 'GTMAIN/setup_part_dispatch.obj' 'GTMAIN/setting_load_spring_rate.obj' 'GTMAIN/setting_save_gear_ratios.obj' 'GTMAIN/tune_write_downforce.obj' 'GTMAIN/tune_setting_read.obj' 'GTMAIN/tune_pit_menu.obj' 'GTMAIN/tune_details_init.obj' 'GTMAIN/tune_file_input.obj' 'GTMAIN/tune_file_draw.obj' 'GTMAIN/tune_setup_page.obj' 'GTMAIN/tune_setup_input.obj' 'GTMAIN/tune_screen_draw_jp.obj' 'GTMAIN/machine_status_init.obj' 'GTMAIN/tune_group_menu.obj' 'GTMAIN/tune_part_summary_input.obj' 'GTMAIN/tune_part_summary_draw_jp.obj' 'GTMAIN/change_parts_init.obj' 'GTMAIN/tune_part_list_input.obj' 'GTMAIN/tire_compound_draw.obj' 'GTMAIN/tune_part_list_draw.obj' 'GTMAIN/tune_part_list_init.obj' 'GTMAIN/tune_setting_input.obj' 'GTMAIN/tune_setting_draw.obj' 'GTMAIN/tune_setting_init.obj' 'GTMAIN/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTMAIN/mc_setting_delete.obj' 'GTMAIN/mc_setting_save.obj' 'GTMAIN/mc_setting_slot_valid.obj' 'GTMAIN/mc_setting_load.obj' 'GTMAIN/mc_setting_set_edc.obj' 'GTMAIN/mc_setting_check_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTMAIN/mc_setting_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTMAIN/mc_setting_name_init.obj' 'GTMAIN/mc_name_keyboard_draw.obj' 'GTMAIN/mc_setting_name_input.obj' 'GTMAIN/mc_replay_name_buf.obj' 'GTOS/load_replay.obj' 'GTOS/gtmain_replay_usage_bar_draw.obj' 'GTMAIN/mc_replay_entry_draw.obj' 'GTMAIN/replay_list_build.obj' 'GTMAIN/replay_list_draw.obj' 'GTMAIN/replay_blocks_init.obj' 'GTMAIN/replay_blocks.obj' 'GTMAIN/replay_blocks_draw.obj' 'GTMAIN/mc_replay_list_input.obj' 'GTMAIN/mc_replay_name_init.obj' 'GTMAIN/mc_replay_name_draw.obj' 'GTMAIN/mc_replay_name_input.obj' 'GTMAIN/replay_edc.obj' 'GTMAIN/tuning_update.obj' 'GTMAIN/tuning_draw.obj' 'GTMAIN/tuning_init.obj' 'GTOS/part_mask.obj' 'GTMAIN/part_masks.obj' 'GTMAIN/gtmain_tune_data.obj' 'GTMAIN/parts_check.obj' 'GTOS/gtmain_tune_apply.obj' 'GTMAIN/tune_part_groups_refresh.obj' 'GTOS/tune_populate_part_slots.obj' 'GTMAIN/tune_icon_menu_reset.obj' 'GTMAIN/setup_row_gears_draw.obj' 'GTMAIN/chart_line_draw.obj' 'GTMAIN/gear_chart_draw.obj' 'GTMAIN/chart_curve_draw.obj' 'GTMAIN/dyno_peak_draw.obj' 'GTMAIN/dyno_chart_draw.obj' 'GTMAIN/dyno_bounds_update.obj' 'GTMAIN/setting_slider_reset.obj' 'GTMAIN/setting_slider_list_draw.obj' 'GTMAIN/replay_theater_menu.obj' 'GTMAIN/demo_replay_input.obj' 'GTMAIN/car_speed_limit.obj' 'GTMAIN/car_build_tire_curves.obj' 'GTMAIN/car_set_physics_mode.obj' 'GTMAIN/car_set_transmission_mode.obj' 'GTMAIN/gtmain_race_setup.obj' 'GTMAIN/car_physics_init.obj' 'GTMAIN/car_tires.obj' 'GTMAIN/car_wheels.obj' 'GTMAIN/car_place.obj' 'GTMAIN/car_reset_heading.obj' 'GTMAIN/car_reset.obj' 'GTMAIN/car_init.obj' 'GTMAIN/game_mode_settings.obj' 'GTMAIN/race_cars.obj' 'GTMAIN/tire_temperature_level.obj' 'GTMAIN/catchup_boost_level.obj' 'GTMAIN/speed_squared.obj' 'GTMAIN/drag.obj' 'GTMAIN/downforce.obj' 'GTMAIN/pedal_levels.obj' 'GTMAIN/car_set_ai_pedal_flags.obj' 'GTMAIN/update_car_physics.obj' 'GTMAIN/car_update_body_pose.obj' 'GTMAIN/update_car_body_poses.obj' 'GTMAIN/steer_scale_table.obj' 'GTMAIN/step_race_physics.obj' 'GTMAIN/pit_jack_lift_height.obj' 'GTMAIN/ai_lerp_by_speed.obj' 'GTMAIN/course_lines_init.obj' 'GTMAIN/car_at_line_endpoint.obj' 'GTMAIN/course_line_pit_entry.obj' 'GTMAIN/course_line_pick.obj' 'GTMAIN/course_line_toward_1.obj' 'GTMAIN/course_line_follow.obj' 'GTMAIN/car_set_line.obj' 'GTMAIN/car_set_drive_mode.obj' 'GTMAIN/car_enter_finish_mode.obj' 'GTMAIN/car_enter_event_mode.obj' 'GTMAIN/car_toggle_finish_mode.obj' 'GTMAIN/car_mark_finished.obj' 'GTMAIN/car_update_pit_state.obj' 'GTMAIN/car_apply_abs.obj' 'GTMAIN/car_apply_tcs.obj' 'GTMAIN/car_start.obj' 'GTMAIN/ai_clamp_control.obj' 'GTMAIN/ai_sample_lookahead.obj' 'GTMAIN/ai_drive_race.obj' 'GTMAIN/race_ctrl.obj' 'GTMAIN/car_count_offtrack_wheels.obj' 'GTMAIN/car_corner_course_span.obj' 'GTMAIN/race_ctrl_abort.obj' 'GTMAIN/race_ctrl_finish.obj' 'GTMAIN/race_ctrl_check.obj' 'GTMAIN/car_lap_timing.obj' 'GTMAIN/car_update_progress.obj' 'GTMAIN/update_race_progress.obj' 'GTMAIN/race_clock_tick.obj' 'GTMAIN/car_build_transmission.obj' 'GTMENU/build_gear_chart.obj' 'GTMAIN/car_calc_gear_chart.obj' 'GTMAIN/physics_tables.obj' 'GTMAIN/car_drivetrain.obj' 'GTMAIN/car_update_wheel_grip.obj' 'GTMAIN/tire_curve_eval_angle.obj' 'GTMAIN/car_find_peak_slip_angle.obj' 'GTMAIN/car_wheel_loads.obj' 'GTMAIN/calc_slip_angle.obj' 'GTMAIN/car_calc_slip_angles.obj' 'GTMAIN/car_update_tire_wear.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMAIN/engine_calc_boost_clamped.obj' 'GTMAIN/engine_init_turbo_curve.obj' 'GTMAIN/engine_torque_curve.obj' 'GTMAIN/engine_calc_peak_power.obj' 'GTMAIN/build_euler_basis.obj' 'GTMAIN/wrap_angle.obj' 'GTMAIN/oval_track_distance.obj' 'GTMAIN/update_wheel_offsets.obj' 'GTMAIN/build_wheel_surface_queries.obj' 'GTMAIN/probe_wheel_surfaces.obj' 'GTMAIN/update_wheel_contacts.obj' 'GTMAIN/solve_wheel_suspension.obj' 'GTMAIN/chassis_height.obj' 'GTMAIN/update_car_suspensions.obj' 'GTMAIN/car_update_corners.obj' 'GTMAIN/catchup_params_init.obj' 'GTMAIN/battle_apply_catchup.obj' 'GTMAIN/battle_update_catchup.obj' 'GTMAIN/ai_catchup_slowdown.obj' 'GTMAIN/ai_update_catchup.obj' 'GTMAIN/car_update_time_step.obj' 'GTMAIN/car_collision_reset.obj' 'GTMAIN/car_collision_project_corners.obj' 'GTMAIN/car_collision_detect.obj' 'GTMAIN/car_collision_resolve.obj' 'GTMAIN/car_collision_separate.obj' 'GTMAIN/car_progress.obj' 'GTMAIN/race_standings.obj' 'GTMAIN/car_apply_player_input.obj' 'GTMAIN/car_set_notice.obj' 'GTMAIN/car_update_player_controls.obj' 'GTMAIN/car_scale_step_delta.obj' 'GTMAIN/car_update_telemetry.obj' 'GTMAIN/car_wall_hit_response.obj' 'GTMAIN/car_collisions.obj' 'GTMAIN/race_on_lead_car_noop.obj' 'GTMAIN/car_engine_torque.obj' 'GTMAIN/car_select_gear.obj' 'GTMAIN/curve_table_lookup.obj' 'GTMAIN/car_proximity.obj' 'GTOS/clip_poly_flat.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMAIN/spu_read_gtos_state.obj' 'GTMAIN/load_system_dat.obj' 'GTMAIN/spu_write_gtos_state.obj' 'GTMAIN/cd_load_file_retry.obj' 'GTMAIN/exec_psx_buffer.obj' 'GTMAIN/clip_box_plane_2d.obj' 'GTMAIN/gte_set_translation.obj' 'GTMAIN/gtmain_set_mv_matrix_neg_y.obj' 'GTOS/clip_poly_ft.obj' 'GTMAIN/archive_read_header.obj' 'GTMAIN/archive_load_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/vec3_lerp_q12.obj' 'GTMAIN/rotation_from_yxz.obj' 'GTMAIN/angles_lerp.obj' 'GTMAIN/rotate_vector_long.obj' 'GTMAIN/camera_build_frustum.obj' 'GTMAIN/camera_build_view_rotation.obj' 'GTMAIN/vector_subtract.obj' 'GTMAIN/short_vector_normalize.obj' 'GTMAIN/car_code_by_index.obj' 'GTMAIN/db_find_entry_by_name.obj' 'GTMAIN/db_find_car_entry.obj' 'GTMAIN/find_car_index_by_code.obj' 'GTMAIN/copy_car_base_spec.obj' 'GTMAIN/apply_part_commands.obj' 'GTMAIN/build_car_spec_from_parts.obj' 'GTMAIN/set_part_settings.obj' 'GTMAIN/table_row.obj' 'GTMAIN/gtmain_part_fits_car.obj' 'GTMAIN/part_owned_bits.obj' 'GTMAIN/gtmain_trig_tables.obj' 'GTMAIN/load_carinf_db.obj' 'GTMAIN/car_name_by_index.obj' 'GTMAIN/skip_packed_entries.obj' 'GTMAIN/index_packed_table.obj' 'GTMAIN/car_paint_count.obj' 'GTMAIN/random.obj' 'GTMAIN/car_color_table.obj' 'GTMAIN/color_code.obj' 'GTMAIN/hex_dump.obj' 'GTMAIN/car_file.obj' 'GTMAIN/set_car_loader.obj' 'GTMAIN/clear_ots.obj' 'GTMAIN/rotation_from_matrix.obj' 'GTMAIN/font_draw_char.obj' 'GTMAIN/font_set_pos.obj' 'GTMAIN/font_set_spacing.obj' 'GTMAIN/font_set_ot.obj' 'GTMAIN/font_printf.obj' 'GTMAIN/font_draw_mono_string.obj' 'GTMAIN/font_set_face.obj' 'GTMAIN/font_set_mode.obj' 'GTMAIN/font_set_tint.obj' 'GTMAIN/font_mono_string_width.obj' 'GTMAIN/font_string_width.obj' 'GTMAIN/font_print_string.obj' 'GTMAIN/font_init.obj' 'GTMAIN/format_race_time.obj' 'GTMAIN/gtmain_car_dbg_rdata.obj' 'GTOS/car_body_render.obj' 'GTMAIN/car_emit_clut_swap.obj' 'GTMAIN/wheel_apply_matrix.obj' 'GTMAIN/wheel_world_pos.obj' 'GTOS/wheel_mesh_render.obj' 'GTMAIN/render_shadow_mesh.obj' 'GTMAIN/course_info_by_index.obj' 'GTMAIN/gtmain_meshes.obj' 'GTMAIN/set_car_model_bank.obj' 'GTMAIN/gtmain_atan_table.obj' 'GTMAIN/load_car_models.obj' 'GTMAIN/load_car_archive_header.obj' 'GTMAIN/blend_color16.obj' 'GTMAIN/find_course_by_name.obj' 'GTMAIN/dot_long_short.obj' 'GTMAIN/lod_table_square_dists.obj' 'GTMAIN/course_archive_path.obj' 'GTMAIN/gte_load_matrix_neg_y.obj' 'GTMAIN/gte_load_frustum_matrices.obj' 'GTMAIN/frustum_cull_points.obj' 'GTMAIN/video_set_mode.obj' 'GTMAIN/video_set_disp_mask.obj' 'GTMAIN/xa_init_stream_sector.obj' 'GTMAIN/shuffle_init.obj' 'GTMAIN/course_code_by_index.obj' 'GTMAIN/init_pad_config.obj' 'GTMAIN/glyph_cache_reset.obj' 'GTMAIN/glyph_cache_set_rect.obj' 'GTMAIN/glyph_cache_kanji.obj' 'GTMAIN/gtmain_add_draw_area.obj' 'GTMAIN/draw_rect_poly.obj' 'GTMAIN/add_tpage_prim.obj' 'GTMAIN/draw_line_f2.obj' 'GTMAIN/draw_rect_outline.obj' 'GTMAIN/glyph_cache_flush.obj' 'GTMAIN/video_apply_draw_env.obj' 'GTMAIN/ot_init_buffers.obj' 'GTMAIN/prim_buf_init.obj' 'GTMAIN/ot_register.obj' 'GTMAIN/ot_begin_frame.obj' 'GTMAIN/xa_set_cd_callbacks.obj' 'GTMAIN/xa_check_end.obj' 'GTMAIN/xa_disc_error.obj' 'GTMAIN/xa_sync.obj' 'common/xa_can_start.obj' 'GTMAIN/xa_play.obj' 'GTMAIN/xa_resume.obj' 'GTMAIN/xa_start_track.obj' 'GTMAIN/xa_song_track.obj' 'GTOS/gtos_mc_icons.obj' 'GTMAIN/gtmain_octant.obj' 'GTMAIN/gtmain_fonts.obj' 'GTMAIN/xa_set_track.obj' 'GTMAIN/xa_play_track.obj' 'GTMAIN/shuffle_next.obj' 'GTMAIN/cd_set_drive_mode.obj' 'GTMAIN/xa_stop.obj' 'GTMAIN/ot_clear_pool.obj' 'GTMAIN/prim_buf_select.obj' 'GTMAIN/ot_draw.obj' 'GTMAIN/gtmain_matrix_mul.obj' 'GTMAIN/vector_add.obj' 'GTMAIN/set_camera.obj' 'GTMAIN/video_set_bg_color.obj' 'GTMAIN/video_set_vsync_interval.obj' 'GTMAIN/frame_loop_noop_vsync.obj' 'GTMAIN/run_frame_loop.obj' 'GTMAIN/tim_upload_block.obj' 'GTMAIN/lz_decompress_block.obj' 'GTMAIN/tim_upload_image.obj' 'GTMAIN/add_sprite_prim.obj' 'GTMAIN/gtmain_set_rot_matrix_neg_y.obj' 'GTMAIN/matrix_scale_vec.obj' 'GTMAIN/gtmain_select_lod.obj' 'GTMAIN/gtmain_matrix_scale.obj' 'GTMAIN/gtmain_matrix_shift_left.obj' 'GTMAIN/gtmain_matrix_shift.obj' 'GTMAIN/gtmain_matrix_transpose.obj' 'GTMAIN/rotate_vector_short.obj' 'GTMAIN/course_name_by_index.obj' 'GTMAIN/sfx_play_entry.obj' 'GTMAIN/sfx_play_stereo.obj' 'GTMAIN/short_vector_dot.obj' 'GTMAIN/dvector_normalize.obj' 'GTMAIN/inst_bank_load.obj' 'GTMAIN/car_upload_texture.obj' 'GTMAIN/pack_decompress_entry.obj' 'GTMAIN/font_emit_tpage.obj' 'GTMAIN/transform_init.obj' 'GTMAIN/model_relocate.obj' 'GTMAIN/gtmain_post_font_data.obj' 'GTOS/model_set_relocate.obj' 'GTOS/car_wheels_render.obj' 'GTMAIN/gtmain_matrix_neg_y.obj' 'GTMAIN/lz_decompress.obj' 'GTMAIN/atan2_long.obj' 'GTMAIN/packed_str_at.obj' 'GTMAIN/cd_file_load.obj' 'GTMAIN/cd_read_sectors_sync.obj' 'GTMAIN/cd_read_lz_sync.obj' 'GTMAIN/camera_frustum.obj' 'common/camera_update_viewport_bounds.obj' 'GTMAIN/car_count.obj' 'GTMAIN/carinf_manifest.obj' 'GTMAIN/asin_fixed.obj' 'GTMAIN/atan2_short.obj' 'GTMAIN/font_render_string.obj' 'GTMAIN/font_upload_sheet.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMAIN/car_archive_load_entry.obj' 'GTMAIN/course_count.obj' 'GTMAIN/music_track_count.obj' 'GTMAIN/music_archive_path.obj' 'GTMAIN/shuffle_fill_order.obj' 'GTMAIN/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMAIN/ot_pool_init.obj' 'GTMAIN/ot_pool_rebuild.obj' 'GTMAIN/prim_buf_select_video.obj' 'GTMAIN/cd_default_sync_cb.obj' 'GTMAIN/cd_toc_poll.obj' 'GTMAIN/cd_check_xa_status.obj' 'GTMAIN/xa_find_track.obj' 'GTMAIN/xa_set_repeat.obj' 'GTMAIN/xa_set_range.obj' 'GTMAIN/xa_request_stop.obj' 'GTMAIN/ot_last_tag.obj' 'GTMAIN/copy_camera.obj' 'GTMAIN/video_reset.obj' 'GTMAIN/video_draw_ot.obj' 'GTMAIN/model_relocate_tail.obj' 'GTMAIN/iso_dir_sector_cb.obj' 'GTMAIN/iso_dir_cache_reset.obj' 'GTMAIN/iso_find_dir_entry.obj' 'GTMAIN/cd_read_is_idle.obj' 'GTMAIN/cd_read_async.obj' 'GTMAIN/gtmain_math_tables.obj' 'GTMAIN/cd_read_cancel.obj' 'GTMAIN/camera_build_horiz_planes.obj' 'GTMAIN/bcd_to_uint.obj' 'GTMAIN/uint_to_bcd.obj' 'GTMAIN/cd_send_cmd.obj' 'GTMAIN/music_track_name.obj' 'GTMAIN/video_apply_envs.obj' 'GTMAIN/video_wait_vsync.obj' 'GTMAIN/cd_set_read_buffer.obj' 'GTMAIN/video_apply_disp_env.obj' 'GTMAIN/pad_init_direct.obj' 'GTMAIN/vsync_system_init.obj' 'GTMAIN/mc_events.obj' 'GTMAIN/vsync_list_add.obj' 'GTMAIN/mc_close_events.obj' 'GTMAIN/pad_stop_com.obj' 'GTMAIN/vsync_list_stop.obj' 'GTMAIN/pad_set_actuator.obj' 'GTMAIN/player_pad_init.obj' 'GTMAIN/pad_raw_buffer.obj' 'GTMAIN/player_pad_update.obj' 'GTMAIN/pad_update.obj' 'GTMAIN/edc_checksum.obj' 'GTMAIN/mc_driver.obj' 'GTMAIN/crt_file_constants.obj' 'GTMAIN/mc_list_files.obj' 'GTMAIN/mc_read_file_sectors.obj' 'GTMAIN/mc_erase_file.obj' 'GTMAIN/mc_read_directory.obj' 'GTMAIN/mc_save_file.obj' 'GTMAIN/mc_file_sector_to_card.obj' 'GTMAIN/mc_write_sector.obj' 'GTMAIN/mc_write_file_sectors.obj' 'GTMAIN/mc_read_sector.obj' 'GTMAIN/mc_load_file.obj' 'GTMAIN/mc_format_card.obj' 'GTMAIN/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTMAIN/vsync_list_dispatch.obj' 'GTMAIN/spu_set_cd_audio_enable.obj' 'GTMAIN/vsync_list_remove.obj' 'GTMAIN/open_enabled_event.obj' 'common/pad_buttons_clear.obj' 'GTMAIN/key_repeat_step.obj' 'GTMAIN/player_pad_update_actuators.obj' 'GTMAIN/pad_poll_ports.obj' 'common/mc_port_to_channel.obj' 'GTMAIN/mc_read_event_flags.obj' 'common/mc_decode_event_status.obj' 'GTMAIN/mc_create_file.obj' 'GTMAIN/mc_find_file.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memmove.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_strlen.obj' 'common/heap_alloc.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'common/heap_free.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/str_skip_token.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/gtmain_crt_data.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/engine_sound.obj' 'GTMAIN/sound_update.obj' 'GTMAIN/seq_trigger_note.obj' 'GTMAIN/sound_init.obj' 'GTMAIN/seq_driver_init.obj' 'GTMAIN/spu_set_reverb_mode.obj' 'GTMAIN/sound_quit.obj' 'GTMAIN/spu_set_reverb_volume.obj' 'GTMAIN/voice_pan_volume.obj' 'GTMAIN/gtmain_sound_rdata.obj' 'GTMAIN/voice_note_to_pitch.obj' 'GTMAIN/voice_set_pitch.obj' 'GTMAIN/voice_set_volume.obj' 'GTMAIN/voice_play.obj' 'GTMAIN/voice_key_off.obj' 'GTMAIN/voice_release.obj' 'GTMAIN/voice_set_reverb.obj' 'GTMAIN/spu_upload_samples.obj' 'GTMAIN/inst_bank_relocate.obj' 'GTMAIN/voice_set_priority.obj' 'GTMAIN/seq_fade.obj' 'GTMAIN/seq_play.obj' 'GTMAIN/sound_stop_all.obj' 'GTMAIN/gtmain_voice_alloc.obj' 'GTMAIN/gtmain_voice_start.obj' 'GTMAIN/seq_open.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'GTMAIN/gtmain_exit.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'crt/_exit.obj' 'crt/heap.obj' 'GTMAIN/gtmain_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/press/LIBPRESS.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTEND')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTEND/main.obj' 'GTEND/gtend_bss.obj' 'GTEND/exec_gtos.obj' 'GTEND/gtend_data_0.obj' 'GTEND/ending_pad_reset.obj' 'GTEND/ending_movie.obj' 'GTEND/gtend_data_1.obj' 'GTEND/ending_movie_update.obj' 'GTEND/movie_request_stop.obj' 'GTEND/movie_close.obj' 'GTEND/textured_rect.obj' 'GTEND/ending_draw.obj' 'GTEND/ending_update.obj' 'GTEND/wait_one_second.obj' 'GTEND/ending_wait_vblank.obj' 'GTEND/clear_screen.obj' 'GTEND/ending.obj' 'GTEND/frame_loop.obj' 'GTEND/gtend_data_2_jp.obj' 'GTEND/mdec_slice_init.obj' 'GTEND/movie_decode.obj' 'GTEND/mdec_slice_stop.obj' 'GTEND/mdec_slice_next.obj' 'GTEND/credits_layout_build.obj' 'GTEND/gtend_data_3_jp.obj' 'GTEND/credits_reset.obj' 'GTEND/credits_draw_text.obj' 'GTEND/credits_roll.obj' 'GTEND/credits_remaining_scroll.obj' 'GTEND/gtos_state_load.obj' 'GTEND/system_dat_load.obj' 'GTEND/stream_dat_locate.obj' 'GTEND/cd_file_load_retry.obj' 'GTEND/gtos_state_save.obj' 'GTEND/psx_exe_exec_trampoline.obj' 'GTEND/inst_bank_load.obj' 'GTEND/sound_entry_play_stereo.obj' 'GTEND/movie_cd_ready_hook.obj' 'GTEND/movie.obj' 'GTEND/movie_stop.obj' 'GTEND/movie_detach_callbacks.obj' 'GTEND/xa_poll_state.obj' 'GTEND/disp_put_draw_env.obj' 'GTEND/ot_pool_init.obj' 'GTEND/prim_buf_init.obj' 'GTEND/disp_set_mode.obj' 'GTEND/cd_probe.obj' 'GTEND/cd_set_speed_mode.obj' 'GTEND/disp_set_vsync_mode.obj' 'GTEND/ot_layer_add.obj' 'GTEND/disp_set_mask.obj' 'GTEND/disp_set_bg_color.obj' 'GTEND/font_putc_mono.obj' 'GTEND/font_set_pos.obj' 'GTEND/font_draw_string_mono.obj' 'GTEND/font_select.obj' 'GTEND/font_measure_string.obj' 'GTEND/font_draw_string.obj' 'GTEND/font_init.obj' 'GTEND/disp_draw_ot.obj' 'GTEND/disp_reset_envs.obj' 'GTEND/movie_ring_init.obj' 'GTEND/movie_ring_read_sector.obj' 'GTEND/movie_ring_dequeue.obj' 'GTEND/add_flat_rect.obj' 'GTEND/skip_len8_records.obj' 'GTEND/cd_file_query.obj' 'GTEND/system_dat_music_count.obj' 'GTEND/get_music_file_path.obj' 'GTEND/cd_file_load.obj' 'GTEND/get_sound_archive_path.obj' 'GTEND/archive_read_header.obj' 'GTEND/archive_read_entry.obj' 'GTEND/sound_entry_play.obj' 'GTEND/xa_set_cd_mode.obj' 'GTEND/cd_set_ready_hook.obj' 'GTEND/xa_request_stop.obj' 'GTEND/mdec_decode_bitstream.obj' 'GTEND/gtend_comm_0.obj' 'GTEND/gtend_comm_1.obj' 'GTEND/gtend_comm_2.obj' 'GTEND/gtend_comm_3.obj' 'GTEND/gtend_comm_4.obj' 'GTEND/gtend_comm_5.obj' 'GTEND/gtend_comm_6.obj' 'GTEND/gtend_comm_7.obj' 'GTEND/gtend_comm_8.obj' 'GTEND/gtend_comm_9.obj' 'GTEND/gtend_comm_10.obj' 'GTEND/gtend_comm_11.obj' 'GTEND/gtend_comm_12.obj' 'GTEND/gtend_comm_13.obj' 'GTEND/gtend_comm_14.obj' 'GTEND/gtend_comm_15.obj' 'GTEND/gtend_comm_16.obj' 'GTEND/gtend_comm_17.obj' 'GTEND/gtend_comm_18.obj' 'GTEND/gtend_comm_19.obj' 'GTEND/gtend_comm_20.obj' 'GTEND/gtend_comm_21.obj' 'GTEND/gtend_comm_22.obj' 'GTEND/gtend_comm_23.obj' 'GTEND/ot_pool_setup.obj' 'GTEND/gtend_comm_24.obj' 'GTEND/gtend_comm_25.obj' 'GTEND/gtend_comm_26.obj' 'GTEND/gtend_comm_27.obj' 'GTEND/gtend_comm_28.obj' 'GTEND/gtend_comm_29.obj' 'GTEND/gtend_comm_30.obj' 'GTEND/gtend_comm_31.obj' 'GTEND/gtend_comm_32.obj' 'GTEND/gtend_comm_33.obj' 'GTEND/gtend_comm_34.obj' 'GTEND/disp_clear_ot.obj' 'GTEND/cd_on_shell_open.obj' 'GTEND/bcd_to_int.obj' 'GTEND/int_to_bcd.obj' 'GTEND/cd_issue_cmd.obj' 'GTEND/ot_pool_assign_buffers.obj' 'GTEND/font_emit_tpage.obj' 'GTEND/font_load_atlas.obj' 'GTEND/ot_pool_draw.obj' 'GTEND/disp_apply_envs.obj' 'GTEND/disp_reset_prim_buf.obj' 'GTEND/xa_install_callbacks.obj' 'GTEND/xa_check_end.obj' 'GTEND/cd_disk_error.obj' 'GTEND/cd_sync.obj' 'common/xa_can_start.obj' 'GTEND/xa_play.obj' 'GTEND/xa_resume.obj' 'GTEND/dir_lookup.obj' 'GTEND/gtend_data_4.obj' 'GTEND/dir_cached_lba.obj' 'GTEND/dir_find_record.obj' 'GTEND/cd_is_idle.obj' 'GTEND/cd_lzss_decompress.obj' 'GTEND/lzss_decompress.obj' 'GTEND/ot_pool_ops.obj' 'GTEND/disp_put_disp_env.obj' 'GTEND/prim_buf_select.obj' 'GTEND/cd_idle_sync_callback.obj' 'GTEND/cd_read.obj' 'GTEND/cd_read_abort.obj' 'GTEND/pad_init.obj' 'GTEND/vsync_list.obj' 'GTEND/gtend_data_5.obj' 'GTEND/spu_set_cd_enable.obj' 'GTEND/pad_shutdown.obj' 'GTEND/vsync_list_shutdown.obj' 'GTEND/player_pad_reset.obj' 'GTEND/pad_get_raw_packet.obj' 'GTEND/player_pad_decode.obj' 'GTEND/pad_update.obj' 'GTEND/event_open_enable.obj' 'GTEND/vsync_list_remove.obj' 'GTEND/event_disable_close.obj' 'GTEND/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTEND/gtos_state_checksum.obj' 'GTEND/vsync_list_dispatch.obj' 'common/pad_btn_clear.obj' 'common/pad_repeat_step.obj' 'GTEND/pad_poll_actuator.obj' 'GTEND/pad_scan_ports.obj' 'GTEND/sound_driver_init.obj' 'GTEND/sound_driver_tick.obj' 'GTEND/sound_driver_quit.obj' 'GTEND/inst_bank_relocate.obj' 'GTEND/spu_dma_upload.obj' 'GTEND/sound_calc_pan_vol.obj' 'GTEND/sound_calc_pitch.obj' 'GTEND/voice_play.obj' 'GTEND/sound_stop_all.obj' 'GTEND/spu_reverb_set_mode.obj' 'GTEND/voice_alloc.obj' 'GTEND/voice_start.obj' 'GTEND/sound_rdata.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'lib/gpu/sys_37.obj' 'lib/gpu/ext_37.obj' 'lib/gpu/prim_37.obj' 'crt/exit_gtend.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/heap_largest_free.obj' 'common/heap_alloc.obj' 'common/heap_free.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'crt/rdata_pad.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/crt_memcmp.obj' 'crt/heap.obj' > "$2/includes.list"
            printf '%s\n' 'lib/press/LIBPRESS.LIB' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'BOOT_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'BOOT/boot_bss.obj' 'BOOT/gold_silver_entries.obj' 'BOOT/default_records.obj' 'BOOT/init_state_tables.obj' 'BOOT/main.obj' 'BOOT/active_pad_reset.obj' 'BOOT/active_pad_find.obj' 'BOOT/active_pad_poll.obj' 'BOOT/active_pad_id.obj' 'BOOT/load_gtzip_tim.obj' 'BOOT/fullscreen_fill.obj' 'BOOT/splash_tiles.obj' 'BOOT/splash_fill_black.obj' 'BOOT/splash_page0.obj' 'BOOT/splash_page1.obj' 'BOOT/splash_crossfade.obj' 'BOOT/splash_draw.obj' 'BOOT/splash_vsync.obj' 'BOOT/region_screen.obj' 'BOOT/splash.obj' 'BOOT/splash_data.obj' 'BOOT/shuffle.obj' 'BOOT/pad_bindings.obj' 'BOOT/cd_load_start.obj' 'BOOT/cd_load_poll.obj' 'BOOT/store_state.obj' 'common/exec_image.obj' 'BOOT/start_program.obj' 'common/gtzip_unpack.obj' 'BOOT/load_tim.obj' 'BOOT/fill_quad.obj' 'BOOT/add_sprt.obj' 'BOOT/ot_init.obj' 'BOOT/prim_buf_init.obj' 'BOOT/disp_mode.obj' 'BOOT/disp_vsync.obj' 'BOOT/disp_bg_color.obj' 'BOOT/ot_insert.obj' 'BOOT/frame_loop_noop.obj' 'BOOT/random_order.obj' 'BOOT/cd_file_query.obj' 'BOOT/cd_sector_handler.obj' 'common/gtzip_decompress.obj' 'BOOT/load_tim_block.obj' 'BOOT/ot_pool_init.obj' 'BOOT/ot_clear_disp.obj' 'BOOT/ot_pool_layout.obj' 'BOOT/disp_reset_graph.obj' 'BOOT/disp_draw_ot.obj' 'BOOT/timer_seed.obj' 'BOOT/lcg_next.obj' 'BOOT/cd_toc.obj' 'BOOT/iso_dir.obj' 'BOOT/iso_dir_find.obj' 'BOOT/cd_set_idle.obj' 'BOOT/cd_read.obj' 'BOOT/cd_read_stop.obj' 'BOOT/ot_pool_clear.obj' 'BOOT/disp_apply_envs.obj' 'BOOT/disp_reset_prim_buf.obj' 'BOOT/disp_set_mask.obj' 'BOOT/ot_pool_draw.obj' 'BOOT/cd_reset_disc_state.obj' 'BOOT/bcd_to_uint.obj' 'BOOT/uint_to_bcd.obj' 'BOOT/cd_issue_cmd.obj' 'BOOT/disp_put_disp_env.obj' 'BOOT/prim_buf_reset.obj' 'BOOT/ot_pool_tail.obj' 'BOOT/pad_init.obj' 'BOOT/vsync_init.obj' 'BOOT/pad_port_settled.obj' 'BOOT/vsync_shutdown.obj' 'BOOT/pad_state_reset.obj' 'BOOT/pad_get_packet.obj' 'BOOT/pad_decode_packet.obj' 'BOOT/vsync_dispatch.obj' 'BOOT/state_checksum.obj' 'BOOT/spu_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'BOOT/vsync_add_hook.obj' 'common/pad_buttons_clear.obj' 'common/pad_repeat_step.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'crt/heap.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getcwd.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTOS_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTOS/gtos_bss.obj' 'GTOS/sound_vsync.obj' 'GTOS/main_west.obj' 'GTOS/stop_system.obj' 'GTOS/exec_program.obj' 'GTOS/start_demo_west.obj' 'GTOS/start_replay.obj' 'GTOS/get_part_name.obj' 'GTOS/part_count_stub_eu.obj' 'GTOS/part_count_stub_us.obj' 'GTOS/shell_stub_zero_us.obj' 'GTOS/on_ghost_loaded_noop.obj' 'GTOS/reset_pad.obj' 'GTOS/read_pad0_state.obj' 'GTOS/fade_draw.obj' 'GTOS/fade.obj' 'GTOS/opening_movie_flip_disp.obj' 'GTOS/intro_movie_hook_eu.obj' 'GTOS/opening_movie_vsync.obj' 'GTOS/vram_clear_screen.obj' 'GTOS/display_blank_and_clear.obj' 'GTOS/opening_movie_check_skip.obj' 'GTOS/play_opening_movie.obj' 'GTOS/game_data_unpack.obj' 'GTOS/game_data_pack.obj' 'GTOS/replay_size.obj' 'GTOS/replay_copy_out.obj' 'GTOS/load_sfx_bank.obj' 'GTOS/play_sfx_centred.obj' 'GTOS/decode_image.obj' 'GTOS/title_load_graphics.obj' 'GTOS/title_show_items.obj' 'GTOS/title_blink_cursor.obj' 'GTOS/title_screen_done.obj' 'GTOS/title_screen_run.obj' 'GTOS/display_mask_off.obj' 'GTOS/replay_archive_load.obj' 'GTOS/auto_load_step_west.obj' 'GTOS/mc_setup_auto_load_eu.obj' 'GTOS/auto_load_update_eu.obj' 'GTOS/auto_load_draw_eu.obj' 'GTOS/mc_auto_load_setup.obj' 'GTOS/auto_load_update_us.obj' 'GTOS/auto_load_draw_us.obj' 'GTOS/language_select_update_eu.obj' 'GTOS/language_select_enter.obj' 'GTOS/arcade_car_table.obj' 'GTOS/arcade_mode.obj' 'GTOS/shell_load_arcade2_assets.obj' 'GTOS/replay_fat_find_free.obj' 'GTOS/replay_dir_set_name.obj' 'GTOS/invoke_callback.obj' 'GTOS/strip_arcade_prefix.obj' 'GTOS/menu_push_screen.obj' 'GTOS/pack_gray_rgb.obj' 'GTOS/menu_pulse_accent_rgb.obj' 'GTOS/numeric_text_width.obj' 'GTOS/draw_numeric_text.obj' 'GTOS/mc_call_draw_callback.obj' 'GTOS/mc_dialog_set_font.obj' 'GTOS/mc_dialog_draw_line.obj' 'GTOS/mc_dialog_draw_two_lines_eu.obj' 'GTOS/mc_dialog_draw_two_lines_us.obj' 'GTOS/mc_clear_save_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTOS/mc_disable_cancel.obj' 'GTOS/mc_prompt_input_eu.obj' 'GTOS/mc_screen_state_west.obj' 'GTOS/prompt_answer.obj' 'GTOS/mc_screen.obj' 'GTOS/mc_file_setup.obj' 'GTOS/mc_setup_west.obj' 'GTOS/mc_setup_current_replay_save.obj' 'GTOS/root_screen_child.obj' 'GTOS/shell_xa_mark_playing.obj' 'GTOS/bgm_play_track.obj' 'GTOS/shell_xa_poll.obj' 'GTOS/root_screen_update.obj' 'GTOS/root_screen_draw.obj' 'GTOS/exit_screen_update.obj' 'GTOS/exit_screen_draw_eu.obj' 'GTOS/exit_screen_draw_us.obj' 'GTOS/exit_screen_enter.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTOS/menu_init_eu.obj' 'GTOS/menu_init_us.obj' 'GTOS/menu_run.obj' 'GTOS/draw_menu_background.obj' 'GTOS/player_car.obj' 'GTOS/carcade_select_car_slot.obj' 'GTOS/carcade_upload_car_step.obj' 'GTOS/carcade.obj' 'GTOS/carcade_loader_reset.obj' 'GTOS/carcade_prepare_maker_slots.obj' 'GTOS/carcade_read_maker_step.obj' 'GTOS/course_movie_frame_done.obj' 'GTOS/course_movie_init.obj' 'GTOS/movie_current_buffer.obj' 'GTOS/course_movie_select.obj' 'GTOS/movie_restart.obj' 'GTOS/movie_tick_us.obj' 'GTOS/course_movie_pause.obj' 'GTOS/machine_image.obj' 'GTOS/machine_bind_banner_slot.obj' 'GTOS/machine_init_maker_stats.obj' 'GTOS/draw_car_stat_bars.obj' 'GTOS/draw_car_badge.obj' 'GTOS/machine_default_color.obj' 'GTOS/course_load_preview_tim.obj' 'GTOS/carcade_queue_player_load.obj' 'GTOS/carcade_poll_player_load.obj' 'GTOS/arcade_set_screen_colors.obj' 'GTOS/draw_color_swatch.obj' 'GTOS/arcade_xa_start.obj' 'GTOS/arcade_mc_bg_draw.obj' 'GTOS/arcade_level_draw.obj' 'GTOS/arcade_level_enter.obj' 'GTOS/maker_select_draw_us.obj' 'GTOS/maker_select_enter_west.obj' 'GTOS/machine_select_update.obj' 'GTOS/machine_select_draw.obj' 'GTOS/machine_select_enter.obj' 'GTOS/course_select_update.obj' 'GTOS/course_draw_record_row.obj' 'GTOS/course_select_enter.obj' 'GTOS/battle_2p_init_player_cars.obj' 'GTOS/battle_2p_update.obj' 'GTOS/battle_2p_maker_draw.obj' 'GTOS/battle_2p_select_draw.obj' 'GTOS/battle_2p_enter_eu.obj' 'GTOS/battle_2p_enter.obj' 'GTOS/battle_2p_return.obj' 'GTOS/car_model_relocate.obj' 'GTOS/car_display_render.obj' 'GTOS/option_clamp_value.obj' 'GTOS/option_screen_update.obj' 'GTOS/options_meter_bar_draw.obj' 'GTOS/option_draw_general_page.obj' 'GTOS/view_status.obj' 'GTOS/pad_config_title.obj' 'GTOS/option_draw_page.obj' 'GTOS/option_screen_draw.obj' 'GTOS/options_enter_us.obj' 'GTOS/replay_screen_update.obj' 'GTOS/replay_screen_enter.obj' 'GTOS/draw_text_spaced.obj' 'GTOS/format_power.obj' 'GTOS/time_has_hours.obj' 'GTOS/draw_sprite.obj' 'GTOS/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTOS/add_poly_f3.obj' 'GTOS/draw_arrow_up.obj' 'GTOS/font_draw_text_spaced.obj' 'GTOS/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTOS/setting_delete_slot.obj' 'GTOS/setting_load_slot_us.obj' 'GTOS/setting_update_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTOS/setting_list_eu.obj' 'GTOS/setting_list_us.obj' 'GTOS/setting_save_list_draw.obj' 'GTOS/setting_name.obj' 'GTOS/setting_name_draw_us.obj' 'GTOS/name_input_buffer.obj' 'GTOS/load_replay.obj' 'GTOS/replay_usage_bar_draw.obj' 'GTOS/string_truncate_ellipsis_west.obj' 'GTOS/replay_item_draw_us.obj' 'GTOS/replay_item_prompt_draw.obj' 'GTOS/replay_list_build_us.obj' 'GTOS/replay_list_draw.obj' 'GTOS/replay_blocks_draw.obj' 'GTOS/replay_list_input.obj' 'GTOS/mc_edit_field.obj' 'GTOS/replay_name_input.obj' 'GTOS/mc_exit_delay_update.obj' 'GTOS/mc_exit_delay_draw_eu.obj' 'GTOS/get_part_count.obj' 'GTOS/mc_exit_delay_enter.obj' 'GTOS/scroll_menu_reset.obj' 'GTOS/scroll_menu_draw.obj' 'GTOS/clear_info_course_card.obj' 'GTOS/clear_information_enter.obj' 'GTOS/clear_information_exit.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTOS/arcade_bonus_makers.obj' 'GTOS/menu_list_reset.obj' 'GTOS/menu_list_draw.obj' 'GTOS/negcon_btn_to_axis.obj' 'GTOS/negcon_axis_to_btn.obj' 'GTOS/pad_reset_default_bindings.obj' 'GTOS/pad_digital_binding.obj' 'GTOS/pad_bind_actions.obj' 'GTOS/pad_config_input.obj' 'GTOS/clamp_int.obj' 'GTOS/min_int.obj' 'GTOS/max_int.obj' 'GTOS/negcon_clamp_steer_range.obj' 'GTOS/step_clamped_value.obj' 'GTOS/negcon_calib_enter.obj' 'GTOS/negcon_calib_update.obj' 'GTOS/gauge_scale_x.obj' 'GTOS/negcon_draw_steer_capture_gauge.obj' 'GTOS/negcon_draw_steer_gauge.obj' 'GTOS/negcon_draw_pedal_gauge.obj' 'GTOS/negcon_calib_draw.obj' 'GTOS/demo_replay_draw.obj' 'GTOS/part_mask.obj' 'GTOS/gtos_icon_table.obj' 'GTOS/part_masks.obj' 'GTOS/parts_check.obj' 'GTOS/tune_group_refresh_labels.obj' 'GTOS/tune_all_refresh_labels.obj' 'GTOS/tune_populate_part_slots.obj' 'GTOS/keyboard_state.obj' 'GTOS/kb_set_text.obj' 'GTOS/keyboard_grid_char.obj' 'GTOS/keyboard_input_update.obj' 'GTOS/keyboard_draw_field_var.obj' 'GTOS/keyboard_draw_field_fixed.obj' 'GTOS/keyboard_draw_west.obj' 'GTOS/car_preview_draw.obj' 'GTOS/car_preview_draw_pose.obj' 'GTOS/sound_play_sample_west.obj' 'GTOS/spu_set_cd_volume.obj' 'GTOS/spu_state_load.obj' 'GTOS/pad_config_init_default.obj' 'GTOS/system_data_load.obj' 'GTOS/stream_file_locate.obj' 'GTOS/cd_load_file_retry.obj' 'GTOS/spu_state_save.obj' 'GTOS/exec_trampoline.obj' 'GTOS/add_draw_mode.obj' 'GTOS/add_rect_f4.obj' 'GTOS/ot_init_and_clear.obj' 'GTOS/prim_buf_init.obj' 'GTOS/disp_init_mode.obj' 'GTOS/disp_set_vsync.obj' 'GTOS/disp_set_bg_color.obj' 'GTOS/ot_pool_insert.obj' 'GTOS/frame_loop_nop_cb_west.obj' 'GTOS/frame_loop_vsync_cb.obj' 'GTOS/disp_set_mask.obj' 'GTOS/rng_next.obj' 'GTOS/movie_sector_cb.obj' 'GTOS/movie_poll_status.obj' 'GTOS/movie_abort.obj' 'GTOS/movie_stop.obj' 'GTOS/disc_check.obj' 'GTOS/cd_set_mode.obj' 'GTOS/inst_bank_load.obj' 'GTOS/sound_play_stereo.obj' 'GTOS/mdec_vlc_decode.obj' 'GTOS/disp_apply_envs.obj' 'GTOS/font_mono_putc.obj' 'GTOS/font_set_pos.obj' 'GTOS/font_set_pitch_west.obj' 'GTOS/font_set_ot.obj' 'GTOS/font_mono_puts.obj' 'GTOS/gtos_mc_icons.obj' 'GTOS/bmp_font_select.obj' 'GTOS/font_set_code.obj' 'GTOS/bmp_font_set_color.obj' 'GTOS/font_mono_width.obj' 'GTOS/font_string_width.obj' 'GTOS/bmp_font_draw_string.obj' 'GTOS/arc_load_index.obj' 'GTOS/arc_load_entry.obj' 'GTOS/load_tim.obj' 'GTOS/cd_pause.obj' 'GTOS/car_code_index_eu.obj' 'GTOS/car_code_index.obj' 'GTOS/arc_unpack_entry.obj' 'GTOS/car_color_count.obj' 'GTOS/course_and_machine_eu.obj' 'GTOS/course_index.obj' 'GTOS/machine_name_us.obj' 'GTOS/load_texture_page.obj' 'GTOS/glyph_cache_flush.obj' 'GTOS/glyph_cache_set_rect.obj' 'GTOS/glyph_draw.obj' 'GTOS/jis_to_sjis.obj' 'GTOS/lz77_decompress.obj' 'GTOS/music_track_from_id.obj' 'GTOS/xa_set_track.obj' 'GTOS/xa_poll_status.obj' 'GTOS/font_init.obj' 'GTOS/add_sprt.obj' 'GTOS/cd_find_file.obj' 'GTOS/cd_read_start.obj' 'GTOS/cd_read_callbacks.obj' 'GTOS/cd_read_stop.obj' 'GTOS/format_lap_time.obj' 'GTOS/add_rect_outline.obj' 'GTOS/model_relocate.obj' 'GTOS/model_set_clut.obj' 'GTOS/model_set_relocate.obj' 'GTOS/camera_build_frustum.obj' 'GTOS/transform_init.obj' 'GTOS/rotation_from_yxz.obj' 'GTOS/rotate_vector_long.obj' 'GTOS/camera_build_view_rotation.obj' 'GTOS/gtos_sincos.obj' 'GTOS/set_camera.obj' 'GTOS/set_depth_cue.obj' 'GTOS/car_body_render.obj' 'GTOS/car_wheels_render.obj' 'GTOS/car_shadow_render.obj' 'GTOS/gtos_mode_strings.obj' 'GTOS/matrix_neg_y.obj' 'GTOS/set_rot_matrix_neg_y.obj' 'GTOS/music_track_eu.obj' 'GTOS/add_draw_area.obj' 'GTOS/add_tpage.obj' 'GTOS/course_display_name_eu.obj' 'GTOS/car_display_name.obj' 'GTOS/add_line_f2.obj' 'GTOS/copy_car_row.obj' 'GTOS/apply_part_commands.obj' 'GTOS/build_car_params.obj' 'GTOS/set_part_settings.obj' 'GTOS/table_row.obj' 'GTOS/part_owned_bitmap.obj' 'GTOS/vec_sub.obj' 'GTOS/pstr_skip.obj' 'GTOS/phalf_list_skip.obj' 'GTOS/music_track_count.obj' 'GTOS/env_get_music_file.obj' 'GTOS/cd_load_file_sync.obj' 'GTOS/ot_pool_init.obj' 'GTOS/disp_clear_ot.obj' 'GTOS/ot_pool_layout.obj' 'GTOS/disp_reset_graph.obj' 'GTOS/disp_draw_ot.obj' 'GTOS/movie_ring_clear.obj' 'GTOS/movie_ring_push_sector.obj' 'GTOS/movie_ring_take_frame.obj' 'GTOS/mdec_slice_reset.obj' 'GTOS/xa_stream_set_mode.obj' 'GTOS/xa_set_loop.obj' 'GTOS/xa_stream_set_range.obj' 'GTOS/xa_get_status.obj' 'GTOS/xa_stream_request_stop.obj' 'GTOS/bcd_to_int.obj' 'GTOS/int_to_bcd.obj' 'GTOS/cd_send_cmd.obj' 'GTOS/env_get_sound_file.obj' 'GTOS/disp_put_disp_env.obj' 'GTOS/font_state_draw_string.obj' 'GTOS/cd_read_sync.obj' 'GTOS/cd_lz77_stream.obj' 'GTOS/cd_lz77_decompress.obj' 'GTOS/load_tim_block_eu.obj' 'GTOS/load_tim_block_us.obj' 'GTOS/car_table_count.obj' 'GTOS/car_code_string.obj' 'GTOS/course_table_count.obj' 'GTOS/car_code_string_eu.obj' 'GTOS/car_table_eu.obj' 'GTOS/course_code_string.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTOS/music_track_index.obj' 'GTOS/cd_lba_advance.obj' 'GTOS/xa_install_callbacks_eu.obj' 'GTOS/xa_install_callbacks_us.obj' 'GTOS/xa_stream_finish.obj' 'GTOS/xa_check_end.obj' 'GTOS/xa_stream_on_error.obj' 'GTOS/xa_stream_sync_cb.obj' 'GTOS/xa_is_stream_state.obj' 'GTOS/font_upload_atlas.obj' 'GTOS/gtos_fonts_us.obj' 'GTOS/gtos_post_font3_us.obj' 'GTOS/iso_dir_walk.obj' 'GTOS/gtos_geom_table.obj' 'GTOS/iso_find_dir_entry.obj' 'GTOS/cd_read_set_target.obj' 'GTOS/model_lod_square_dists.obj' 'GTOS/model_tail_relocate.obj' 'GTOS/camera_calc_projection.obj' 'GTOS/camera_calc_edges.obj' 'GTOS/matrix_to_rot.obj' 'GTOS/gtos_math_tables.obj' 'GTOS/matrix_transpose.obj' 'GTOS/matrix_mul.obj' 'GTOS/copy_camera.obj' 'GTOS/select_lod.obj' 'GTOS/gte_set_rot_neg_y.obj' 'GTOS/matrix_scale.obj' 'GTOS/matrix_shift_left.obj' 'GTOS/matrix_shift_right.obj' 'GTOS/set_mv_matrix_neg_y.obj' 'GTOS/gte_load_clip_planes.obj' 'GTOS/frustum_test_points.obj' 'GTOS/matrix_mul_svec.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTOS/wheel_apply_aspect.obj' 'GTOS/wheel_set_world_pos.obj' 'GTOS/wheel_mesh_render.obj' 'GTOS/clip_poly_flat.obj' 'GTOS/ot_pool_clear_buf.obj' 'GTOS/disp_select_prim_buf.obj' 'GTOS/ot_pool_draw_buf.obj' 'GTOS/cd_set_sector_cb.obj' 'GTOS/music_track_key.obj' 'GTOS/camera_calc_h_planes.obj' 'GTOS/camera_calc_v_planes.obj' 'GTOS/fixed_asin.obj' 'GTOS/fixed_atan2.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTOS/prim_buf_select.obj' 'GTOS/ot_pool_tail.obj' 'GTOS/vec2_normalize.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/pad_sys_init.obj' 'GTOS/vsync_list_init.obj' 'GTOS/gtos_after_math.obj' 'GTOS/mc_event_sw_ioe.obj' 'GTOS/mc_events_open.obj' 'GTOS/vsync_cb_register.obj' 'GTOS/spu_set_cd_enable.obj' 'GTOS/mc_events_close.obj' 'GTOS/pad_stop_west.obj' 'GTOS/vsync_list_stop.obj' 'GTOS/vsync_cb_dispatch.obj' 'GTOS/player_pad_init.obj' 'GTOS/pad_raw_buffer.obj' 'GTOS/player_pad_update.obj' 'GTOS/pad_update.obj' 'GTOS/vsync_cb_unregister.obj' 'GTOS/calc_edc.obj' 'GTOS/mc_io.obj' 'GTOS/gtos_sound_data.obj' 'GTOS/mc_list_files.obj' 'GTOS/mc_read_blocks.obj' 'GTOS/mc_read_frames.obj' 'GTOS/mc_read_dir_frames.obj' 'GTOS/mc_write_blocks.obj' 'GTOS/mc_format_card.obj' 'GTOS/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTOS/bios_open_event.obj' 'common/pad_btn_clear.obj' 'common/pad_repeat_step.obj' 'GTOS/pad_act_update_port.obj' 'GTOS/pad_act_poll_all.obj' 'GTOS/mc_slot_to_chan.obj' 'GTOS/mc_find_dir_entry.obj' 'GTOS/gtos_voice_update.obj' 'GTOS/seq_note_on.obj' 'GTOS/seq_set_master_volume.obj' 'GTOS/gtos_sound_init.obj' 'GTOS/seq_sys_init.obj' 'GTOS/spu_set_reverb_mode.obj' 'GTOS/spu_set_reverb_depth.obj' 'GTOS/gtos_sound_quit.obj' 'GTOS/seq_stop.obj' 'GTOS/pan_volume.obj' 'GTOS/note_to_spu_pitch.obj' 'GTOS/gtos_voice_play.obj' 'GTOS/inst_bank_relocate.obj' 'GTOS/spu_dma_upload.obj' 'GTOS/seq_fade.obj' 'GTOS/gtos_voice_key_off.obj' 'GTOS/gtos_voice_release.obj' 'GTOS/gtos_voice_set_pitch.obj' 'GTOS/gtos_voice_set_volume.obj' 'GTOS/voice_stop_all.obj' 'GTOS/gtos_voice_alloc.obj' 'GTOS/gtos_voice_start.obj' 'GTOS/gtos_sound_rdata.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtos.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'crt/rdata_pad.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'common/heap_free.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTOS/gtos_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMENU_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMENU/gtmenu_bss.obj' 'GTMENU/garage_unpack_ids.obj' 'GTMENU/garage_pack_ids.obj' 'GTMENU/startup.obj' 'GTMENU/hw_shutdown.obj' 'GTMENU/gtmenu_exit_to_exe_west.obj' 'GTMENU/main.obj' 'GTMENU/exit_and_save.obj' 'GTMENU/divdi3.obj' 'GTMENU/load_notices_dat.obj' 'GTMENU/angle_wrap.obj' 'GTMENU/cursor_snap.obj' 'GTMENU/cursor_move.obj' 'GTMENU/cursor_hit_rects.obj' 'GTMENU/cursor_navigate.obj' 'GTMENU/gtmenu_graphic_west.obj' 'GTMENU/item_list_init.obj' 'GTMENU/garage_cache_refresh_stub.obj' 'GTMENU/car_list_garage.obj' 'GTMENU/car_list_used.obj' 'GTMENU/car_list_dealer.obj' 'GTMENU/car_list_populate.obj' 'GTMENU/part_list_populate.obj' 'GTMENU/item_list_get.obj' 'GTMENU/game_day_set.obj' 'GTMENU/game_day_get.obj' 'GTMENU/game_day_advance.obj' 'GTMENU/used_car_cycle.obj' 'GTMENU/shop_lists_init.obj' 'GTMENU/save_state_reset.obj' 'GTMENU/shop_lists_clear.obj' 'GTMENU/garage_add_car.obj' 'GTMENU/garage_remove_car.obj' 'GTMENU/garage_car_count.obj' 'GTMENU/shop_car_list.obj' 'GTMENU/reset_garage_catalogs_west.obj' 'GTMENU/rebuild_garage_catalogs_west.obj' 'GTMENU/shop_part_list.obj' 'GTMENU/garage_set_current.obj' 'GTMENU/car_list_select.obj' 'GTMENU/sound_tick.obj' 'GTMENU/sound_apply_volume_options.obj' 'GTMENU/sound_shutdown.obj' 'GTMENU/sound_vsync.obj' 'GTMENU/sound_stop_vsync.obj' 'GTMENU/inst_bank_load.obj' 'GTMENU/bgm_select.obj' 'GTMENU/bgm_change.obj' 'GTMENU/bgm_play.obj' 'GTMENU/get_sfx_volume_west.obj' 'GTMENU/bgm_set_vol.obj' 'GTMENU/set_sfx_volume_west.obj' 'GTMENU/menu_sfx.obj' 'GTMENU/gtmenu_run.obj' 'GTMENU/bgm_change_west.obj' 'GTMENU/credits_get.obj' 'GTMENU/get_player_credits_us.obj' 'GTMENU/set_player_credits_us.obj' 'GTMENU/license_results_ptr.obj' 'GTMENU/license_award.obj' 'GTMENU/license_has_tier.obj' 'GTMENU/get_race_trophy_west.obj' 'GTMENU/return_mode.obj' 'GTMENU/save_tail_buf.obj' 'GTMENU/save_unpack_ids.obj' 'GTMENU/save_load_buf.obj' 'GTMENU/apply_loaded_save_us.obj' 'GTMENU/save_pack_buf.obj' 'GTMENU/gtmenu_cleanup.obj' 'GTMENU/car_db_reset.obj' 'GTMENU/used_car_table.obj' 'GTMENU/car_db_load.obj' 'GTMENU/realloc_wrapper_eu.obj' 'GTMENU/car_db_find.obj' 'GTMENU/car_db_entry.obj' 'GTMENU/fitted_parts.obj' 'GTMENU/car_race_filter.obj' 'GTMENU/car_parts_value.obj' 'GTMENU/parts_mark_traded.obj' 'GTMENU/car_matches_maker.obj' 'GTMENU/trade_select_car.obj' 'GTMENU/trade_buy_car.obj' 'GTMENU/trade_list_draw.obj' 'GTMENU/trade_car_info.obj' 'GTMENU/trade_list_event.obj' 'GTMENU/trade_list_create.obj' 'GTMENU/trade_garage_car.obj' 'GTMENU/trade_garage_price.obj' 'GTMENU/trade_choice_boxes.obj' 'GTMENU/trade_options.obj' 'GTMENU/trade_loading.obj' 'GTMENU/trade_page.obj' 'GTMENU/trade_check.obj' 'GTMENU/trade_any_btn.obj' 'GTMENU/trade_adjust_stub_west.obj' 'GTMENU/trade_move_choice.obj' 'GTMENU/trade_state.obj' 'GTMENU/trade_set_page.obj' 'GTMENU/trade_event.obj' 'GTMENU/part_weight_stage.obj' 'GTMENU/part_install.obj' 'GTMENU/part_name.obj' 'GTMENU/gtmenu_bss_mid.obj' 'GTMENU/part_price.obj' 'GTMENU/parts_mark_owned.obj' 'GTMENU/page_table_lookup.obj' 'GTMENU/carinfo_overlay.obj' 'GTMENU/carinfo_close.obj' 'GTMENU/carinfo_command.obj' 'GTMENU/carinfo_event.obj' 'GTMENU/carinfo_viewport.obj' 'GTMENU/carinfo_more.obj' 'GTMENU/carinfo_open_offer.obj' 'GTMENU/carinfo_buy.obj' 'GTMENU/carinfo_select_car.obj' 'GTMENU/get_menu_work_buf_west.obj' 'GTMENU/dealer_list_prepare.obj' 'GTMENU/list_menu_draw_west.obj' 'GTMENU/garage_catalog_prepare.obj' 'GTMENU/list_garage_create.obj' 'GTMENU/menu_img_open.obj' 'GTMENU/menu_img_load.obj' 'GTMENU/gtmenu_init.obj' 'GTMENU/submit_frame.obj' 'GTMENU/main_loop.obj' 'GTMENU/page_init.obj' 'GTMENU/page_layout_free.obj' 'GTMENU/page_hit_rects.obj' 'GTMENU/page_hit_invalidate.obj' 'GTMENU/press_button.obj' 'GTMENU/pal_letterbox.obj' 'GTMENU/page_widget_alloc.obj' 'GTMENU/page_widgets.obj' 'GTMENU/page_widgets_trade.obj' 'GTMENU/page_widgets_free.obj' 'GTMENU/page_widgets_count.obj' 'GTMENU/page_widgets_hit.obj' 'GTMENU/page_widget_active.obj' 'GTMENU/page_widget_check.obj' 'GTMENU/page_widget_rect_count.obj' 'GTMENU/load_files.obj' 'GTMENU/menu_resources.obj' 'GTMENU/ui_pulse_wave.obj' 'GTMENU/draw_text_in_box.obj' 'GTMENU/draw_text_centered_west.obj' 'GTMENU/choice_pair.obj' 'GTMENU/vs_card_error.obj' 'GTMENU/draw_start_choice_west.obj' 'GTMENU/transmission_choice.obj' 'GTMENU/vs_draw_garage.obj' 'GTMENU/vs_draw_player.obj' 'GTMENU/vs_screen_update.obj' 'GTMENU/vs_player_input.obj' 'GTMENU/vs_screen_handle_pad.obj' 'GTMENU/vs_select.obj' 'GTMENU/vs_screen_frame_us.obj' 'GTMENU/vs_course_event.obj' 'GTMENU/vs_screen.obj' 'GTMENU/vs_screen_free.obj' 'GTMENU/vs_course_open.obj' 'GTMENU/vs_start.obj' 'GTMENU/vs_screen_close.obj' 'GTMENU/vs_screen_enter_us.obj' 'GTMENU/vs_screen_enter.obj' 'GTMENU/alloc_scroll_list_us.obj' 'GTMENU/scroll_list_deactivate.obj' 'GTMENU/scroll_list_draw_car_row.obj' 'GTMENU/scroll_list_draw_part_row.obj' 'GTMENU/scroll_list_draw.obj' 'GTMENU/scroll_list_event.obj' 'GTMENU/scroll_list_get_slot.obj' 'GTMENU/menu_font_emit_tpage.obj' 'GTMENU/menu_font_draw_char.obj' 'GTMENU/menu_font_draw_amount_char.obj' 'GTMENU/menu_font_set_prim_code.obj' 'GTMENU/menu_font_set_color.obj' 'GTMENU/menu_font_line_height.obj' 'GTMENU/menu_font_amount_width.obj' 'GTMENU/menu_font_char_advance_us.obj' 'GTMENU/menu_font_measure_text.obj' 'GTMENU/find_char_code.obj' 'GTMENU/font_add_tpage.obj' 'GTMENU/menu_font_draw_text.obj' 'GTMENU/menu_font_draw_simple.obj' 'GTMENU/load_menu_fonts.obj' 'GTMENU/font_print_amount.obj' 'GTMENU/vram_copy_interlaced_field.obj' 'GTMENU/insert_commas.obj' 'GTMENU/reset_save_load_slot_west.obj' 'GTMENU/darken_box.obj' 'GTMENU/pulse_box.obj' 'GTMENU/draw_menu_page.obj' 'GTMENU/submit_front_ot.obj' 'GTMENU/mc_request_init.obj' 'GTMENU/save_checksum_ok.obj' 'GTMENU/upload_kanji_vram.obj' 'GTMENU/flush_menu_frames.obj' 'GTMENU/load_menu_page.obj' 'GTMENU/save_load_idle_stub_west.obj' 'GTMENU/create_parts_scroll_list.obj' 'GTMENU/dealer_list_draw.obj' 'GTMENU/toggle_racing_mod_color.obj' 'GTMENU/get_selected_car_color_west.obj' 'GTMENU/setup_racing_mod_preview.obj' 'GTMENU/set_selected_shop_part.obj' 'GTMENU/buy_part.obj' 'GTMENU/put_on_part.obj' 'GTMENU/unfitted_power.obj' 'GTMENU/buy_confirm.obj' 'GTMENU/prepare_shop_part_preview.obj' 'GTMENU/get_power_before_part.obj' 'GTMENU/power_after_part_west.obj' 'GTMENU/compute_car_spec_summary.obj' 'GTMENU/is_special_race_car.obj' 'GTMENU/alloc_primary_ot_buffers.obj' 'GTMENU/init_menu_ot_pools.obj' 'GTMENU/free_menu_ot_pools.obj' 'GTMENU/get_front_ot.obj' 'GTMENU/load_car.obj' 'GTMENU/load_car_preview_env_tim.obj' 'GTMENU/car_preview_set_viewport.obj' 'GTMENU/car_preview_draw.obj' 'GTMENU/car_preview_current_car.obj' 'GTMENU/car_spec_close.obj' 'GTMENU/rotor_count.obj' 'GTMENU/car_spec_draw_fitted_parts.obj' 'GTMENU/car_spec_draw_specs.obj' 'GTMENU/car_spec_draw.obj' 'GTMENU/car_spec_event.obj' 'GTMENU/car_spec.obj' 'GTMENU/unit_convert_west.obj' 'GTMENU/car_logo_reset.obj' 'GTMENU/load_car_logo_us.obj' 'GTMENU/logo_draw_us.obj' 'GTMENU/menu_default_event.obj' 'GTMENU/carinfo_more_close.obj' 'GTMENU/carinfo_more_command.obj' 'GTMENU/carinfo_more_draw_us.obj' 'GTMENU/carinfo_more_event.obj' 'GTMENU/carinfo_more_open_west.obj' 'GTMENU/confirm_close.obj' 'GTMENU/confirm_draw.obj' 'GTMENU/confirm_event.obj' 'GTMENU/confirm_open.obj' 'GTMENU/special_car_command.obj' 'GTMENU/champ_requirement_met.obj' 'GTMENU/check_special_event_entry.obj' 'GTMENU/open_machine_test_notice.obj' 'GTMENU/check_nationality_event_entry.obj' 'GTMENU/dispatch_race_command.obj' 'GTMENU/on_menu_page_enter.obj' 'GTMENU/dispatch_menu_command.obj' 'GTMENU/pulse_box_reset.obj' 'GTMENU/draw_event_trophies.obj' 'GTMENU/credit_balance.obj' 'GTMENU/current_car_name.obj' 'GTMENU/draw_game_day_us.obj' 'GTMENU/license_results.obj' 'GTMENU/page_pulse.obj' 'GTMENU/hifi_overlay.obj' 'GTMENU/resource_name_index.obj' 'GTMENU/resource_name_lookup.obj' 'GTMENU/init_menu_display.obj' 'GTMENU/input_init.obj' 'GTMENU/cursor_history_set.obj' 'GTMENU/cursor_history_find.obj' 'GTMENU/cursor_history_clear.obj' 'GTMENU/open_menu_entry_page.obj' 'GTMENU/init_kanji_vram_cache.obj' 'GTMENU/get_kanji_vram_cache.obj' 'GTMENU/menu_frame_step.obj' 'GTMENU/free_page_nodes.obj' 'GTMENU/free_page_anchors.obj' 'GTMENU/init_cursor_rect_list.obj' 'GTMENU/set_cursor_rect_list.obj' 'GTMENU/get_default_cursor_rect_list.obj' 'GTMENU/pad_buttons_to_dir9.obj' 'GTMENU/snap_cursor_to_rect.obj' 'GTMENU/set_cursor_hit_pos_us.obj' 'GTMENU/move_cursor_pos.obj' 'GTMENU/save_cursor_rect_pos.obj' 'GTMENU/load_cursor_rect_pos.obj' 'GTMENU/count_link_areas.obj' 'GTMENU/circle_to_bounding_rect.obj' 'GTMENU/point_in_rect.obj' 'GTMENU/init_menu_config.obj' 'GTMENU/load_menu_resource_by_name.obj' 'GTMENU/load_menu_resource_by_id.obj' 'GTMENU/init_menu_resource_archive.obj' 'GTMENU/menu_icons.obj' 'GTMENU/pulse_sprite.obj' 'GTMENU/get_pad_state.obj' 'GTMENU/set_pad2_enabled.obj' 'GTMENU/menu_dispatch_frame.obj' 'GTMENU/set_game_mode.obj' 'GTMENU/add_draw_area.obj' 'GTMENU/selection_bar.obj' 'GTMENU/back_page.obj' 'GTMENU/gtmenu_fonts.obj' 'GTMENU/draw_page_nodes.obj' 'GTMENU/page_layout.obj' 'GTMENU/background_tim.obj' 'GTMENU/set_background_state.obj' 'GTMENU/load_archive_image.obj' 'GTMENU/load_background_image.obj' 'GTMENU/load_and_draw_background_tim.obj' 'GTMENU/load_background_image_eu.obj' 'GTMENU/draw_background_tiles.obj' 'GTMENU/free_link_area_groups.obj' 'GTMENU/alloc_page_node_list.obj' 'GTMENU/parse_tag_anchor.obj' 'GTMENU/parse_tag_area.obj' 'GTMENU/parse_tag_basefont.obj' 'GTMENU/parse_tag_body.obj' 'GTMENU/parse_tag_br.obj' 'GTMENU/parse_tag_caption.obj' 'GTMENU/parse_tag_div.obj' 'GTMENU/parse_tag_hr.obj' 'GTMENU/parse_tag_list_item.obj' 'GTMENU/parse_tag_table.obj' 'GTMENU/parse_tag_td.obj' 'GTMENU/parse_tag_th.obj' 'GTMENU/parse_tag_tr.obj' 'GTMENU/parse_tag_list_types.obj' 'GTMENU/append_page_text.obj' 'GTMENU/append_page_tag_node.obj' 'GTMENU/append_page_node.obj' 'GTMENU/set_cursor_visibility.obj' 'GTMENU/reset_cursor_timer.obj' 'GTMENU/title_timeout.obj' 'GTMENU/used_sell_close.obj' 'GTMENU/carwash_draw.obj' 'GTMENU/get_save_load_flag_west.obj' 'GTMENU/carwash_open.obj' 'GTMENU/draw_kanji_text_west.obj' 'GTMENU/save_load_draw_choice.obj' 'GTMENU/save_load_darken_choices.obj' 'GTMENU/save_load_draw_footer_us.obj' 'GTMENU/save_load_draw_page_west.obj' 'GTMENU/save_load_draw.obj' 'GTMENU/save_load_state_machine.obj' 'GTMENU/save_load_event.obj' 'GTMENU/save_load_open.obj' 'GTMENU/save_load_return_to_menu_us.obj' 'GTMENU/save_load_return_to_menu.obj' 'GTMENU/race_info_close.obj' 'GTMENU/race_info_draw.obj' 'GTMENU/race_info_event.obj' 'GTMENU/race_info_open.obj' 'GTMENU/free_page_node.obj' 'GTMENU/send_pad_event.obj' 'GTMENU/hit_test_cursor.obj' 'GTMENU/draw_cursor.obj' 'GTMENU/store_cursor_pos.obj' 'GTMENU/draw_page_text.obj' 'GTMENU/draw_page_image.obj' 'GTMENU/begin_page_anchor.obj' 'GTMENU/draw_page_table.obj' 'GTMENU/page_box_draw.obj' 'GTMENU/apply_page_tag.obj' 'GTMENU/link_area_free.obj' 'GTMENU/append_page_anchor.obj' 'GTMENU/read_s16.obj' 'GTMENU/link_area_add.obj' 'GTMENU/read_u24.obj' 'GTMENU/page_bg_image.obj' 'GTMENU/page_bg_color.obj' 'GTMENU/page_image.obj' 'GTMENU/page_break.obj' 'GTMENU/page_table.obj' 'GTMENU/page_cell_read.obj' 'GTMENU/link_area_group.obj' 'GTMENU/read_length.obj' 'GTMENU/page_node.obj' 'GTMENU/page_link_hit_test.obj' 'GTMENU/cursor_save_bg.obj' 'GTMENU/text_align.obj' 'GTMENU/page_align_x.obj' 'GTMENU/draw_outlined_glyph.obj' 'GTMENU/image_wrap.obj' 'GTMENU/draw_link_underline.obj' 'GTMENU/add_page_link_rect.obj' 'GTMENU/count_page_link_rects.obj' 'GTMENU/load_mdec_image.obj' 'GTMENU/find_link_area_group.obj' 'GTMENU/draw_page_rect.obj' 'GTMENU/load_page_tim_tex.obj' 'GTMENU/draw_page_tim_image.obj' 'GTMENU/draw_page_cached_image.obj' 'GTMENU/measure_page_table.obj' 'GTMENU/draw_page_table_borders.obj' 'GTMENU/link_area_append_node.obj' 'GTMENU/image_ext_flags.obj' 'GTMENU/append_link_area_group.obj' 'GTMENU/rect_contains_point.obj' 'GTMENU/link_area.obj' 'GTMENU/draw_cached_glyph.obj' 'GTMENU/alloc_page_link_rect.obj' 'GTMENU/append_page_link_rect.obj' 'GTMENU/measure_text_nodes.obj' 'GTMENU/measure_text_span.obj' 'GTMENU/measure_text_control.obj' 'GTMENU/build_transmission_spec.obj' 'GTMENU/build_gear_chart.obj' 'GTMENU/compute_car_gear_chart.obj' 'GTMENU/eval_engine_curve.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMENU/eval_turbo_boost_clamped.obj' 'GTMENU/init_turbo_boost_curve.obj' 'GTMENU/compute_dyno_curve.obj' 'GTMENU/compute_car_max_power.obj' 'GTMENU/gtmenu_sound_data.obj' 'GTMENU/spu_driver_init.obj' 'GTMENU/spu_voice_update.obj' 'GTMENU/gtmenu_seq_note_on.obj' 'GTMENU/gtmenu_seq_set_master_vol.obj' 'GTMENU/gtmenu_seq_driver_init.obj' 'GTMENU/spu_set_reverb_preset.obj' 'GTMENU/spu_set_reverb_enable.obj' 'GTMENU/spu_set_reverb_vol.obj' 'GTMENU/spu_driver_quit.obj' 'GTMENU/inst_bank_relocate.obj' 'GTMENU/spu_dma_upload.obj' 'GTMENU/seq_bank_relocate.obj' 'GTMENU/gtmenu_seq_control.obj' 'GTMENU/seq_stop.obj' 'GTMENU/spu_pan_volume.obj' 'GTMENU/spu_note_to_pitch.obj' 'GTMENU/gtmenu_voice_play.obj' 'GTMENU/gtmenu_voice_key_off.obj' 'GTMENU/gtmenu_voice_release.obj' 'GTMENU/gtmenu_voice_set_pitch.obj' 'GTMENU/gtmenu_voice_set_volume.obj' 'GTMENU/spu_silence.obj' 'GTMENU/gtmenu_voice_alloc.obj' 'GTMENU/gtmenu_voice_start.obj' 'GTMENU/gtmenu_sound_rdata.obj' 'GTMENU/cd_dir_read.obj' 'GTMENU/cd_dir_cache.obj' 'GTMENU/cd_dir_find_entry.obj' 'GTMENU/cd_set_mode_flag.obj' 'GTMENU/load_system_dat.obj' 'GTMENU/gtmenu_spu_state_load.obj' 'GTMENU/cd_load_file_retry.obj' 'GTMENU/gtmenu_spu_state_save.obj' 'GTMENU/exec_overlay_stub.obj' 'GTMENU/upload_tim_default.obj' 'GTMENU/draw_end_screen_strips.obj' 'GTMENU/end_screen_draw.obj' 'GTMENU/end_screen.obj' 'GTMENU/handoff_state_and_reboot.obj' 'GTMENU/cd_open_archive_header.obj' 'GTMENU/cd_load_archive_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTMENU/find_carcode_index.obj' 'GTMENU/find_car_db_entry.obj' 'GTMENU/lookup_car_db_entry.obj' 'GTMENU/load_carinf_db.obj' 'GTMENU/copy_car_spec.obj' 'GTMENU/apply_part_commands.obj' 'GTMENU/build_tuned_car_spec.obj' 'GTMENU/part_settings_2.obj' 'GTMENU/table_row.obj' 'GTMENU/part_row_matches_id.obj' 'GTMENU/car_part_slot_ptr.obj' 'GTMENU/draw_filled_rect.obj' 'GTMENU/emit_draw_area_prim.obj' 'GTMENU/string_table_nth.obj' 'GTMENU/init_string_table_ptrs.obj' 'GTMENU/get_car_color_count.obj' 'GTMENU/find_car_color_by_key.obj' 'GTMENU/get_car_color_name.obj' 'GTMENU/upload_tim_image.obj' 'GTMENU/glyph_cache_flush.obj' 'GTMENU/disp_draw_ot.obj' 'GTMENU/disp_swap_buffers.obj' 'GTMENU/draw_rect_outline.obj' 'GTMENU/draw_line_f2.obj' 'GTMENU/measure_kerned_string.obj' 'GTMENU/load_packed_tpage_tex.obj' 'GTMENU/emit_tpage_prim.obj' 'GTMENU/disp_reset_ot.obj' 'GTMENU/gtmenu_ot_init.obj' 'GTMENU/prim_buf_init.obj' 'GTMENU/gtmenu_ot_insert.obj' 'GTMENU/gtmenu_ot_remove.obj' 'GTMENU/car_file_set_base.obj' 'GTMENU/gtmenu_sincos.obj' 'GTMENU/load_car_slots.obj' 'GTMENU/car_file_path.obj' 'GTMENU/camera_build_frustum.obj' 'GTMENU/transform_init.obj' 'GTMENU/rotation_from_yxz.obj' 'GTMENU/rotate_vector_long.obj' 'GTMENU/camera_build_view_rotation.obj' 'GTMENU/set_camera.obj' 'GTMENU/draw_car_3d.obj' 'GTOS/car_shadow_render.obj' 'GTMENU/gte_load_rot_mat_neg_y.obj' 'GTMENU/emit_sprt_prim.obj' 'GTMENU/format_lap_time_us.obj' 'GTMENU/disp_set_video_mode.obj' 'GTMENU/disp_reset_and_apply.obj' 'GTMENU/glyph_cache_init.obj' 'GTMENU/glyph_cache_set_rect.obj' 'GTMENU/disp_begin_frame.obj' 'GTMENU/decompress_archive_entry.obj' 'GTMENU/upload_tim_block.obj' 'GTMENU/jis_to_sjis.obj' 'GTMENU/draw_glyph_16_us.obj' 'GTMENU/pslz_decompress.obj' 'GTMENU/gtmenu_save_icon.obj' 'GTMENU/mdec_vlc_decode.obj' 'GTMENU/draw_convex_poly_f.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_expand_1bpp_4bpp.obj' 'GTMENU/cd_set_idle_callbacks.obj' 'GTMENU/cd_pause_stream.obj' 'GTMENU/cd_seek_current_sector.obj' 'GTMENU/cd_read_async.obj' 'GTMENU/skip_byte_records.obj' 'GTMENU/cd_load.obj' 'GTMENU/cd_load_retry_hook.obj' 'GTMENU/disp_set_vsync_mode.obj' 'GTMENU/disp_set_vsync_mode_eu.obj' 'GTMENU/disp_set_clear_color.obj' 'GTMENU/loop_idle_hook_west.obj' 'GTMENU/loop_vsync_trampoline.obj' 'GTMENU/run_display_loop.obj' 'GTMENU/cd_search_file.obj' 'GTMENU/cd_read_sectors_sync.obj' 'GTMENU/cd_read_lz_stream.obj' 'GTMENU/get_carcode_count.obj' 'GTMENU/get_carcode_entry.obj' 'GTMENU/get_carinf_filename.obj' 'GTMENU/init_carinf_subtable.obj' 'GTMENU/gtmenu_ot_draw.obj' 'GTMENU/disp_wait_vsync.obj' 'GTMENU/disp_apply_envs.obj' 'GTMENU/gtmenu_ot_reset.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMENU/car_file_load_entry.obj' 'GTMENU/car_model_mesh.obj' 'GTMENU/camera_frustum.obj' 'GTMENU/matrix_to_euler_yxz.obj' 'GTMENU/gtmenu_matrix_transpose.obj' 'GTMENU/gtmenu_matrix_mul.obj' 'GTMENU/render_ctx_set_camera.obj' 'GTMENU/select_model_lod.obj' 'GTMENU/gte_set_rot_mat_neg_y.obj' 'GTMENU/gtmenu_matrix_scale.obj' 'GTMENU/matrix_shift_left.obj' 'GTMENU/matrix_shift_right.obj' 'GTMENU/gtmenu_set_mv_matrix_neg_y.obj' 'GTMENU/gte_load_light_matrices.obj' 'GTMENU/frustum_test_bbox.obj' 'GTMENU/gte_rotate_svector.obj' 'GTMENU/matrix_negate_y_row.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMENU/wheel_build_matrix.obj' 'GTMENU/gtmenu_meshes.obj' 'GTMENU/draw_car_wheel.obj' 'GTMENU/gtmenu_video_modes.obj' 'GTMENU/clip_and_light_poly.obj' 'GTMENU/prim_buf_select_disp.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMENU/gtmenu_mesh_hdr.obj' 'GTMENU/gtmenu_huff.obj' 'GTMENU/cd_idle_sync_cb.obj' 'GTMENU/cd_on_lid_open.obj' 'GTMENU/cd_toc_check.obj' 'GTMENU/cd_is_idle.obj' 'GTMENU/cd_wait_read_done.obj' 'GTMENU/gtmenu_ot_last_tag.obj' 'GTMENU/disp_put_disp_env.obj' 'GTMENU/model_square_lod_dists.obj' 'GTMENU/model_relocate_wheel_data.obj' 'GTMENU/camera_build_horiz_planes.obj' 'GTMENU/fixed_asin.obj' 'GTMENU/fixed_atan2.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMENU/gtmenu_math_tables.obj' 'GTMENU/prim_buf_switch.obj' 'GTMENU/bcd_to_uint.obj' 'GTMENU/uint_to_bcd.obj' 'GTMENU/cd_send_cmd_async.obj' 'GTMENU/vec2_normalize_q12.obj' 'GTMENU/pad_hw_init.obj' 'GTMENU/vsync_mgr_init.obj' 'GTMENU/mc_sw_ioe_cb.obj' 'GTMENU/mc_events.obj' 'GTMENU/pad_port_is_idle.obj' 'GTMENU/pad_hw_shutdown.obj' 'GTMENU/vsync_mgr_shutdown.obj' 'GTMENU/compute_state_checksum.obj' 'GTMENU/mc_driver.obj' 'GTMENU/pad_poll_all.obj' 'GTMENU/mc_create_save_file.obj' 'GTMENU/reset_pad_state.obj' 'GTMENU/mouse_state_init.obj' 'GTMENU/pad_get_raw_buf.obj' 'GTMENU/pad_update_buttons.obj' 'GTMENU/mc_format_slot.obj' 'common/spu_set_transfer_mode.obj' 'GTMENU/spu_set_transfer_addr.obj' 'GTMENU/vsync_cb_dispatch.obj' 'GTMENU/vsync_cb_unregister.obj' 'GTMENU/open_and_enable_event.obj' 'GTMENU/mc_slot_to_channel.obj' 'common/mc_decode_event_status.obj' 'GTMENU/pad_poll_actuator.obj' 'GTMENU/pad_scan_ports.obj' 'GTMENU/pad_clear_edges.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtmenu.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'common/heap_free.obj' 'common/heap_alloc.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMENU/gtmenu_realloc.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_strcpy.obj' 'GTMENU/gtmenu_strcasecmp.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'GTMAIN/crt_atoi.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_merge_next.obj' 'common/heap_split_block.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/str_skip_token.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMENU/gtmenu_crt_buf.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTMENU/gtmenu_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMAIN_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMAIN/gtmain_bss.obj' 'GTMAIN/course_block_draw.obj' 'GTMAIN/course_block_draw_clipped.obj' 'GTMAIN/scene_mesh_draw.obj' 'GTMAIN/scene_mesh_draw_clipped.obj' 'GTMAIN/gtmain_entry_us.obj' 'GTMAIN/gtmain_audio_tick.obj' 'GTMAIN/init.obj' 'GTMAIN/gtmain_shutdown.obj' 'GTMAIN/gtmain_exec_next.obj' 'GTMAIN/sky_draw_mesh.obj' 'GTMAIN/sky_draw.obj' 'GTMAIN/sky_file_west.obj' 'GTMAIN/sky_flat_textures.obj' 'GTMAIN/sky_load_west.obj' 'GTMAIN/camera_cycle_car.obj' 'GTMAIN/rotation_from_direction.obj' 'GTMAIN/course_camera.obj' 'GTMAIN/camera_distance.obj' 'GTMAIN/camera_path_linear.obj' 'GTMAIN/camera_path_spline.obj' 'GTMAIN/camera_path_sample.obj' 'GTMAIN/fixed_camera.obj' 'GTMAIN/preset_camera.obj' 'GTMAIN/zoom_camera.obj' 'GTMAIN/camera_chase_intro.obj' 'GTMAIN/camera_countdown.obj' 'GTMAIN/camera_projection.obj' 'GTMAIN/car_view.obj' 'GTMAIN/race_camera.obj' 'GTMAIN/split_mode.obj' 'GTMAIN/camera_leading_view.obj' 'GTMAIN/camera_mode.obj' 'GTMAIN/car_camera_visibility.obj' 'GTMAIN/camera_queries.obj' 'GTMAIN/car_spec_lookup.obj' 'GTMAIN/car_model_id_resolve.obj' 'GTMAIN/garage_player_car_load.obj' 'GTMAIN/player_car_record_load.obj' 'GTMAIN/player_car_record_save.obj' 'GTMAIN/opponent_car_specs.obj' 'GTMAIN/player_reset.obj' 'GTMAIN/garage_add_car.obj' 'GTMAIN/opponent_lineup_clear.obj' 'GTMAIN/car_group_find.obj' 'GTMAIN/ptr_list_length.obj' 'GTMAIN/car_color_group.obj' 'GTMAIN/opponent_car_pick.obj' 'GTMAIN/opponent_lineup_gen.obj' 'GTMAIN/qualifying_times_gen.obj' 'GTMAIN/car_loader_tables.obj' 'GTMAIN/race_param_index.obj' 'GTMAIN/race_params_load.obj' 'GTMAIN/opponent_grid_shift.obj' 'GTMAIN/player_race_entry.obj' 'GTMAIN/ghost_race_entry.obj' 'GTMAIN/opponent_race_entries.obj' 'GTMAIN/car_setup.obj' 'GTMAIN/car_front_overhang.obj' 'GTMAIN/car_half_extents.obj' 'GTMAIN/car_grid_place.obj' 'GTMAIN/race_state_init.obj' 'GTMAIN/player_transmission_set.obj' 'GTMAIN/input_recording_finish.obj' 'GTMAIN/race_session_finalize.obj' 'GTMAIN/championship_points_log.obj' 'GTMAIN/championship_points_clear.obj' 'GTMAIN/championship_points_load.obj' 'GTMAIN/player_rank_promote.obj' 'GTMAIN/championship_grid_reorder.obj' 'GTMAIN/car_vibration.obj' 'GTMAIN/car_controls_decode.obj' 'GTMAIN/car_pose_convert.obj' 'GTMAIN/car_render_pose.obj' 'GTMAIN/race_cars_update.obj' 'GTMAIN/course_surface_probe.obj' 'GTMAIN/race_standings_sort.obj' 'GTMAIN/race_standings_draw.obj' 'GTMAIN/championship_standings_draw.obj' 'GTMAIN/car_camera_sort.obj' 'GTMAIN/car_render_lighting.obj' 'GTMAIN/car_model_draw.obj' 'GTMAIN/race_cars_draw.obj' 'GTMAIN/mirror_cars_draw.obj' 'GTMAIN/car_rank_find.obj' 'GTMAIN/ghost_replay_validate.obj' 'GTMAIN/ghost_replay_update.obj' 'GTMAIN/course_car_lighting.obj' 'GTMAIN/replay_car_count_west.obj' 'GTMAIN/race_car_models_load.obj' 'GTMAIN/trophy_models_load.obj' 'GTMAIN/championship_theme.obj' 'GTMAIN/gt_event_record.obj' 'GTMAIN/championship_opponents.obj' 'GTMAIN/gt_event_records_load.obj' 'GTMAIN/race_record.obj' 'GTMAIN/race_credits_award.obj' 'GTMAIN/race_prize_award.obj' 'GTMAIN/championship_finish.obj' 'GTMAIN/championship_finish_update.obj' 'GTMAIN/speed_test_draw.obj' 'GTMAIN/free_run_records_load.obj' 'GTMAIN/speed_test_title.obj' 'GTMAIN/speed_test_record.obj' 'GTMAIN/grid_sector.obj' 'GTMAIN/course_grid_pos.obj' 'GTMAIN/course_grid_origin.obj' 'GTMAIN/sector_origin.obj' 'GTMAIN/find_course_sector.obj' 'GTMAIN/course_sector.obj' 'GTMAIN/sector_normal.obj' 'GTMAIN/wall_probe.obj' 'GTMAIN/course_distance.obj' 'GTMAIN/course_walls_intersect.obj' 'GTMAIN/camera_event_find.obj' 'GTMAIN/course_header_fixup.obj' 'GTMAIN/course_wall_edges_skip.obj' 'GTMAIN/course_surface_grid_fixup.obj' 'GTMAIN/course_vis_list_skip.obj' 'GTMAIN/course_blocks_fixup.obj' 'GTMAIN/course_camera_path_skip.obj' 'GTMAIN/course_camera_events_fixup.obj' 'GTMAIN/course_data.obj' 'GTMAIN/course_fog_lut.obj' 'GTMAIN/loaded_course_reset.obj' 'GTMAIN/gtmain_class_records_jp.obj' 'GTMAIN/course_load.obj' 'GTMAIN/gtmain_crs_dbg_rdata.obj' 'GTMAIN/surface_polygon_find.obj' 'GTMAIN/course_blocks_draw.obj' 'GTMAIN/course_surface_query.obj' 'GTMAIN/arcade_opponents.obj' 'GTMAIN/load_arcade_records.obj' 'GTMAIN/arcade_race_result.obj' 'GTMAIN/arcade_finish_west.obj' 'GTMAIN/arcade_finish_update.obj' 'GTMAIN/load_time_attack_records.obj' 'GTMAIN/time_attack_result.obj' 'GTMAIN/time_attack_finish_west.obj' 'GTMAIN/time_attack_finish_update.obj' 'GTMAIN/clear_battle_times.obj' 'GTMAIN/battle_result.obj' 'GTMAIN/battle_finish_west.obj' 'GTMAIN/battle_finish_update.obj' 'GTMAIN/arcade_car_count.obj' 'GTMAIN/course_billboards_draw.obj' 'GTMAIN/draw_course_light_flares.obj' 'GTMAIN/course_block_matrix.obj' 'GTMAIN/course_block_lod_draw.obj' 'GTMAIN/font_page_load_west.obj' 'GTMAIN/session_state_init.obj' 'GTMAIN/session_init.obj' 'GTMAIN/race_assets_reset.obj' 'GTMAIN/race_and_replay_west.obj' 'GTMAIN/course_2p_select.obj' 'GTMAIN/string_list_index.obj' 'GTMAIN/course_indices.obj' 'GTMAIN/arcade_session.obj' 'GTMAIN/car_dirt_level.obj' 'GTMAIN/championship_session.obj' 'GTMAIN/gtmain_course_keys_west.obj' 'GTMAIN/gt_mode_session.obj' 'GTMAIN/replay_session.obj' 'GTMAIN/session.obj' 'GTMAIN/loading_banner_draw.obj' 'GTMAIN/apply_volume_west.obj' 'GTMAIN/player_pad_axes_reset.obj' 'GTMAIN/player_pad_clear.obj' 'GTMAIN/player_pads.obj' 'GTMAIN/player_pad_map.obj' 'GTMAIN/player_pad_poll.obj' 'GTMAIN/player_pads_update.obj' 'GTMAIN/description_text.obj' 'GTMAIN/description_panel.obj' 'GTMAIN/description_shade.obj' 'GTMAIN/license_examination_draw.obj' 'GTMAIN/license_header_bars.obj' 'GTMAIN/license_scroll_limit_west.obj' 'GTMAIN/license_cursor_colour.obj' 'GTMAIN/gtmain_license_tests_west.obj' 'GTMAIN/license_screen_confirm.obj' 'GTMAIN/license_banner_us.obj' 'GTMAIN/license_screen_init_west.obj' 'GTMAIN/license_briefing_begin.obj' 'GTMAIN/license_description.obj' 'GTMAIN/license_result_draw.obj' 'GTMAIN/license_test_hud.obj' 'GTMAIN/license_group_info.obj' 'GTMAIN/license_completion_masks.obj' 'GTMAIN/license_passed.obj' 'GTMAIN/license_names.obj' 'GTMAIN/license_title.obj' 'GTMAIN/license_setup.obj' 'GTMAIN/license_record.obj' 'GTMAIN/blank_display.obj' 'GTMAIN/race_buffers.obj' 'GTMAIN/race_display.obj' 'GTMAIN/xa_track_restart.obj' 'GTMAIN/play_xa_track.obj' 'GTMAIN/pad_vibration_stop.obj' 'GTMAIN/race_stage_load_west.obj' 'GTMAIN/replay_header_init.obj' 'GTMAIN/replay_times_commit.obj' 'GTMAIN/race_finish.obj' 'GTMAIN/split_screen_begin.obj' 'GTMAIN/race_frame_finish.obj' 'GTMAIN/rear_view_mirror_draw.obj' 'GTMAIN/race_frame_draw.obj' 'GTMAIN/race_loop.obj' 'GTMAIN/msg_dat.obj' 'GTMAIN/meter_point_rotate.obj' 'GTMAIN/tachometer_dial_draw.obj' 'GTMAIN/meter_gear.obj' 'GTMAIN/meter.obj' 'GTMAIN/tachometer.obj' 'GTMAIN/tim_pixels.obj' 'GTMAIN/hud_textured_quad.obj' 'GTMAIN/pause_menu_noop_west.obj' 'GTMAIN/wheel_icon_tim.obj' 'GTMAIN/tire_temperature_color.obj' 'GTMAIN/save_game_load.obj' 'GTMAIN/save_game_store.obj' 'GTMAIN/replay_block_size.obj' 'GTMAIN/replay_buffer_save.obj' 'GTMAIN/pad_connected.obj' 'GTMAIN/pause_menu_setup.obj' 'GTMAIN/pause_menu_init_eu.obj' 'GTMAIN/pause_menu_update.obj' 'GTMAIN/pause_menu_draw.obj' 'GTMAIN/car_buffer.obj' 'GTMAIN/input_stream_play.obj' 'GTMAIN/input_stream_record.obj' 'GTMAIN/input_stream_finish.obj' 'GTMAIN/total_time.obj' 'GTMAIN/lap_times.obj' 'GTMAIN/lap_time_append.obj' 'GTMAIN/current_lap_time.obj' 'GTMAIN/lap_time_list.obj' 'GTMAIN/distance_checkpoints_clear.obj' 'GTMAIN/gtmain_car_table.obj' 'GTMAIN/gtmain_selection.obj' 'GTMAIN/gtmain_race_tables.obj' 'GTMAIN/race_timers_update.obj' 'GTMAIN/lap_time_banner_draw.obj' 'GTMAIN/quad_words_copy.obj' 'GTMAIN/tim_image_skip_load.obj' 'GTMAIN/smoke_effect_noop_west.obj' 'GTMAIN/smoke_particles_clear.obj' 'GTMAIN/smoke_particles_update.obj' 'GTMAIN/smoke_particle_alloc.obj' 'GTMAIN/smoke_particles_draw.obj' 'GTMAIN/draw_billboard_polys.obj' 'GTMAIN/draw_object_light_flares.obj' 'GTMAIN/course_objects_draw.obj' 'GTMAIN/course_mesh_pool_relocate.obj' 'GTMAIN/course_data_skip_entries.obj' 'GTMAIN/center_text_entries.obj' 'GTMAIN/race_labels_west.obj' 'GTMAIN/race_result_headings.obj' 'GTMAIN/set_race_title_text.obj' 'GTMAIN/race_status_banner.obj' 'GTMAIN/race_position_us.obj' 'GTMAIN/lap_counter_draw.obj' 'GTMAIN/lap_record_banner.obj' 'GTMAIN/split_time_delta.obj' 'GTMAIN/replay_label_us.obj' 'GTMAIN/split_hud.obj' 'GTMAIN/race_message.obj' 'GTMAIN/course_map.obj' 'GTMAIN/race_hud_draw.obj' 'GTMAIN/replay_start_captions.obj' 'GTMAIN/mode_race_hud.obj' 'GTMAIN/start_countdown.obj' 'GTMAIN/championship_start_caption.obj' 'GTMAIN/race_title_countdown.obj' 'GTMAIN/result_banner.obj' 'GTMAIN/result_banner_eu.obj' 'GTMAIN/choice_box_blink.obj' 'GTMAIN/gtmain_menu_panel.obj' 'GTMAIN/gtmain_replay_panel_west.obj' 'GTMAIN/transmission_choice_update.obj' 'GTMAIN/tex_table_init.obj' 'GTMAIN/tex_table_find.obj' 'GTMAIN/tim_upload_clut.obj' 'GTMAIN/tim_upload_pixels.obj' 'GTMAIN/tex_table_load_tims.obj' 'GTMAIN/car_voice_update.obj' 'GTMAIN/play_sfx_pan_west.obj' 'GTMAIN/play_race_sfx.obj' 'GTMAIN/for_each_car.obj' 'GTMAIN/engine_reverb.obj' 'GTMAIN/car_engines.obj' 'GTMAIN/car_sound_stop.obj' 'GTMAIN/car_audio_update.obj' 'GTMAIN/all_car_audio_update.obj' 'GTMAIN/spu_enable_audio.obj' 'GTMAIN/load_race_sfx_bank.obj' 'GTMAIN/reset_engine_bank_cache.obj' 'GTMAIN/eng_bank_load.obj' 'GTMAIN/car_banks.obj' 'GTMAIN/result_start_music.obj' 'GTMAIN/text_slide_in_fast.obj' 'GTMAIN/result_animate.obj' 'GTMAIN/menu_layout_find.obj' 'GTMAIN/result_draw_names.obj' 'GTMAIN/result_update.obj' 'GTMAIN/result_screen.obj' 'GTMAIN/vs_result_update.obj' 'GTMAIN/vs_result_draw.obj' 'GTMAIN/vs_result_init.obj' 'GTMAIN/speed_test_result_update.obj' 'GTMAIN/speed_test_result_screen.obj' 'GTMAIN/name_entry.obj' 'GTMAIN/name_entry_draw_west.obj' 'GTMAIN/name_entry_init.obj' 'GTMAIN/400m_result.obj' 'GTMAIN/speed_test_time_result.obj' 'GTMAIN/max_speed_result.obj' 'GTMAIN/text_slide_in.obj' 'GTMAIN/format_credit_amount.obj' 'GTMAIN/prize_result_update.obj' 'GTMAIN/credit_amount.obj' 'GTMAIN/prize_result_draw_west.obj' 'GTMAIN/prize_and_champion_screens.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTMAIN/count_unlocked_bonus_tracks.obj' 'GTMAIN/arcade_tracks_cleared_normal.obj' 'GTMAIN/menu_call_callback.obj' 'GTMAIN/strip_arcade_course_prefix.obj' 'GTMAIN/menu_stack_push.obj' 'GTOS/menu_slide_start.obj' 'GTMAIN/menu_slide_transition.obj' 'GTMAIN/menu_system_update.obj' 'GTMAIN/draw_west_label_if_enabled.obj' 'GTMAIN/draw_mixed_kanji_string.obj' 'GTMAIN/west_label_width.obj' 'GTMAIN/kanji_enable.obj' 'GTMAIN/fixed_number_text_width.obj' 'GTMAIN/draw_fixed_number_text.obj' 'GTMAIN/spin_quick_menu_car.obj' 'GTMAIN/race_menu_names.obj' 'GTMAIN/quick_menu_update.obj' 'GTMAIN/quick_menu_draw.obj' 'GTMAIN/race_grid_update.obj' 'GTMAIN/backdrop.obj' 'GTMAIN/ranking_records.obj' 'GTMAIN/challenge_records_screen.obj' 'GTMAIN/record_time.obj' 'GTMAIN/course_times.obj' 'GTMAIN/time_records_draw.obj' 'GTMAIN/quick_menu_screens.obj' 'GTMAIN/quick_menu.obj' 'GTMAIN/race_hud_noop.obj' 'GTMAIN/tuning_screen_draw_noop_west.obj' 'GTMAIN/step_title_animation.obj' 'GTMAIN/draw_license_header.obj' 'GTMAIN/draw_sliding_title.obj' 'GTMAIN/draw_full_screen_image.obj' 'GTMAIN/license_result_update.obj' 'GTMAIN/license_menu_update.obj' 'GTMAIN/draw_license_test_badge_eu.obj' 'GTMAIN/license_menu_draw.obj' 'GTMAIN/gtmain_license_screens_jp.obj' 'GTMAIN/license_records_update.obj' 'GTMAIN/gtmain_west_license_records.obj' 'GTMAIN/pit_menu_assets.obj' 'GTMAIN/gtmain_west_pit_records.obj' 'GTMAIN/pit_menu.obj' 'GTMAIN/race_menu_root_update.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTMAIN/race_menu_loop_setup.obj' 'GTMAIN/race_menu_loop_setup_eu.obj' 'GTMAIN/menu_context_init.obj' 'GTMAIN/race_menu_run_loop_eu.obj' 'GTMAIN/draw_spaced_text.obj' 'GTMAIN/text_width_spaced.obj' 'GTMAIN/draw_text_fixed_pitch.obj' 'GTOS/format_power.obj' 'GTMAIN/time_has_hours.obj' 'GTMAIN/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTMAIN/draw_flat_triangle.obj' 'GTMAIN/scroll_menu_reset.obj' 'GTMAIN/scroll_menu_clamp_window.obj' 'GTMAIN/scroll_menu_set_selected.obj' 'GTMAIN/scroll_menu_sync_previous.obj' 'GTMAIN/scroll_menu_height.obj' 'GTMAIN/scroll_menu_input.obj' 'GTOS/scroll_menu_draw.obj' 'GTMAIN/draw_car_preview.obj' 'GTMAIN/keyboard_state_init.obj' 'GTMAIN/keyboard_set_text.obj' 'GTMAIN/keyboard_input.obj' 'GTMAIN/keyboard_text_field.obj' 'GTMAIN/keyboard_char_slots.obj' 'GTOS/keyboard_draw.obj' 'GTMAIN/gtmain_frontend_text.obj' 'GTMAIN/machine_get.obj' 'GTMAIN/render_menu_model.obj' 'GTMAIN/spin_object_init.obj' 'GTMAIN/relocate_prize_model_set.obj' 'GTOS/gtmain_car_display.obj' 'GTMAIN/mc_invoke_draw_callback.obj' 'GTMAIN/mc_text_style_west.obj' 'GTMAIN/mc_centered_notice.obj' 'GTMAIN/mc_two_line_notice.obj' 'GTMAIN/mc_clear_work_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTMAIN/mc_cancel_flag.obj' 'GTMAIN/mc_choice_input.obj' 'GTMAIN/mc_state_machine.obj' 'GTOS/gtmain_front_icons.obj' 'GTMAIN/gtmain_part_icons.obj' 'GTMAIN/mc_choice_transition.obj' 'GTOS/mc_screen.obj' 'GTMAIN/mc_set_file.obj' 'GTMAIN/mc_game_data_file.obj' 'GTMAIN/mc_file_prepare.obj' 'GTMAIN/draw_record_row.obj' 'GTMAIN/tab_bar_reset.obj' 'GTMAIN/draw_tab_bar_item.obj' 'GTOS/menu_list_draw.obj' 'GTMAIN/setup_invoke_handler.obj' 'GTMAIN/setup_value_to_level.obj' 'GTMAIN/setup_level_to_value.obj' 'GTMAIN/setup_suspension.obj' 'GTMAIN/setup_stabilizer_west.obj' 'GTMAIN/setup_brake.obj' 'GTMAIN/setup_part_dispatch.obj' 'GTMAIN/setting_load_spring_rate.obj' 'GTMAIN/setting_save_gear_ratios.obj' 'GTMAIN/tune_write_downforce.obj' 'GTMAIN/tune_setting_read.obj' 'GTMAIN/tune_pit_menu.obj' 'GTMAIN/tune_details_init_west.obj' 'GTMAIN/tune_file_input.obj' 'GTMAIN/tune_file_draw.obj' 'GTMAIN/tune_setup_page_us.obj' 'GTMAIN/tune_setup_input.obj' 'GTMAIN/tune_screen_draw.obj' 'GTMAIN/machine_status_init.obj' 'GTMAIN/tune_setup_page.obj' 'GTMAIN/tune_part_summary_input.obj' 'GTMAIN/tune_part_summary_draw.obj' 'GTMAIN/change_parts_init.obj' 'GTMAIN/tune_part_list_input.obj' 'GTMAIN/tire_compound_draw.obj' 'GTMAIN/tune_part_list_draw.obj' 'GTMAIN/tune_part_list_init.obj' 'GTMAIN/tune_setting_input.obj' 'GTMAIN/tune_setting_draw.obj' 'GTMAIN/tune_setting_init.obj' 'GTMAIN/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTMAIN/mc_setting_delete.obj' 'GTMAIN/mc_setting_save.obj' 'GTMAIN/mc_setting_slot_valid.obj' 'GTMAIN/mc_setting_load.obj' 'GTMAIN/mc_setting_set_edc.obj' 'GTMAIN/mc_setting_check_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTMAIN/mc_setting_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTMAIN/mc_setting_name_init.obj' 'GTMAIN/setting_name_draw.obj' 'GTMAIN/mc_setting_name_input.obj' 'GTMAIN/mc_replay_name_buf.obj' 'GTOS/load_replay.obj' 'GTOS/gtmain_replay_usage_bar_draw.obj' 'GTOS/gtmain_string_truncate_ellipsis.obj' 'GTMAIN/mc_replay_entry_draw.obj' 'GTMAIN/replay_list_build.obj' 'GTMAIN/replay_list_draw.obj' 'GTMAIN/replay_blocks_init.obj' 'GTMAIN/replay_blocks.obj' 'GTOS/replay_blocks_draw.obj' 'GTMAIN/mc_replay_list_input.obj' 'GTMAIN/mc_replay_name_init.obj' 'GTMAIN/mc_name_keyboard_draw.obj' 'GTMAIN/mc_replay_name_input.obj' 'GTMAIN/replay_edc.obj' 'GTMAIN/tuning_update.obj' 'GTMAIN/tuning_screen_draw_noop.obj' 'GTMAIN/tuning_init.obj' 'GTOS/part_mask.obj' 'GTMAIN/part_masks.obj' 'GTMAIN/gtmain_tune_data.obj' 'GTMAIN/parts_check.obj' 'GTOS/gtmain_tune_apply.obj' 'GTMAIN/tune_part_groups_refresh.obj' 'GTOS/tune_populate_part_slots.obj' 'GTMAIN/tune_icon_menu_reset.obj' 'GTMAIN/setup_row_gears_draw.obj' 'GTMAIN/chart_line_draw.obj' 'GTMAIN/gear_chart_draw.obj' 'GTMAIN/chart_curve_draw.obj' 'GTMAIN/dyno_peak_draw_us.obj' 'GTMAIN/dyno_chart_draw.obj' 'GTMAIN/dyno_bounds_update.obj' 'GTMAIN/setting_slider_reset.obj' 'GTMAIN/setting_slider_list_draw.obj' 'GTMAIN/replay_theater_menu.obj' 'GTMAIN/demo_replay_input.obj' 'GTMAIN/car_speed_limit.obj' 'GTMAIN/car_build_tire_curves.obj' 'GTMAIN/car_set_physics_mode.obj' 'GTMAIN/car_set_transmission_mode.obj' 'GTMAIN/gtmain_race_setup.obj' 'GTMAIN/car_physics_init.obj' 'GTMAIN/car_tires.obj' 'GTMAIN/car_wheels.obj' 'GTMAIN/car_place.obj' 'GTMAIN/car_reset_heading.obj' 'GTMAIN/car_reset.obj' 'GTMAIN/car_init.obj' 'GTMAIN/game_mode_settings.obj' 'GTMAIN/race_cars.obj' 'GTMAIN/tire_temperature_level.obj' 'GTMAIN/catchup_boost_level.obj' 'GTMAIN/speed_squared.obj' 'GTMAIN/drag.obj' 'GTMAIN/downforce.obj' 'GTMAIN/pedal_levels.obj' 'GTMAIN/car_set_ai_pedal_flags.obj' 'GTMAIN/update_car_physics.obj' 'GTMAIN/car_update_body_pose.obj' 'GTMAIN/update_car_body_poses.obj' 'GTMAIN/steer_scale_table.obj' 'GTMAIN/step_race_physics.obj' 'GTMAIN/pit_jack_lift_height.obj' 'GTMAIN/ai_lerp_by_speed.obj' 'GTMAIN/course_lines_init.obj' 'GTMAIN/course_line_pit_entry.obj' 'GTMAIN/course_line_pick.obj' 'GTMAIN/course_line_toward_1.obj' 'GTMAIN/course_line_follow.obj' 'GTMAIN/car_set_line.obj' 'GTMAIN/car_set_drive_mode.obj' 'GTMAIN/car_enter_finish_mode.obj' 'GTMAIN/car_enter_event_mode.obj' 'GTMAIN/car_toggle_finish_mode.obj' 'GTMAIN/car_mark_finished.obj' 'GTMAIN/car_update_pit_state.obj' 'GTMAIN/car_apply_abs.obj' 'GTMAIN/car_apply_tcs.obj' 'GTMAIN/car_start.obj' 'GTMAIN/ai_clamp_control.obj' 'GTMAIN/ai_sample_lookahead.obj' 'GTMAIN/ai_drive_race.obj' 'GTMAIN/race_ctrl.obj' 'GTMAIN/car_count_offtrack_wheels.obj' 'GTMAIN/car_corner_course_span.obj' 'GTMAIN/race_ctrl_abort.obj' 'GTMAIN/race_ctrl_finish.obj' 'GTMAIN/race_ctrl_check.obj' 'GTMAIN/car_lap_timing.obj' 'GTMAIN/car_update_progress.obj' 'GTMAIN/update_race_progress.obj' 'GTMAIN/race_clock_tick.obj' 'GTMAIN/race_clock_tick_eu.obj' 'GTMAIN/car_build_transmission.obj' 'GTMENU/build_gear_chart.obj' 'GTMAIN/car_calc_gear_chart.obj' 'GTMAIN/physics_tables.obj' 'GTMAIN/car_drivetrain.obj' 'GTMAIN/car_update_wheel_grip.obj' 'GTMAIN/tire_curve_eval_angle.obj' 'GTMAIN/car_find_peak_slip_angle.obj' 'GTMAIN/car_wheel_loads.obj' 'GTMAIN/calc_slip_angle.obj' 'GTMAIN/car_calc_slip_angles.obj' 'GTMAIN/car_update_tire_wear.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMAIN/engine_calc_boost_clamped.obj' 'GTMAIN/engine_init_turbo_curve.obj' 'GTMAIN/engine_torque_curve.obj' 'GTMAIN/engine_calc_peak_power.obj' 'GTMAIN/build_euler_basis.obj' 'GTMAIN/wrap_angle.obj' 'GTMAIN/oval_track_distance.obj' 'GTMAIN/update_wheel_offsets.obj' 'GTMAIN/build_wheel_surface_queries.obj' 'GTMAIN/probe_wheel_surfaces.obj' 'GTMAIN/update_wheel_contacts.obj' 'GTMAIN/solve_wheel_suspension.obj' 'GTMAIN/chassis_height.obj' 'GTMAIN/update_car_suspensions.obj' 'GTMAIN/car_update_corners.obj' 'GTMAIN/set_catchup_base_scale.obj' 'GTMAIN/catchup_params_init.obj' 'GTMAIN/battle_apply_catchup.obj' 'GTMAIN/battle_update_catchup_us.obj' 'GTMAIN/battle_update_catchup.obj' 'GTMAIN/ai_catchup_slowdown.obj' 'GTMAIN/ai_update_catchup.obj' 'GTMAIN/car_update_time_step.obj' 'GTMAIN/car_collision_reset.obj' 'GTMAIN/car_collision_project_corners.obj' 'GTMAIN/car_collision_detect.obj' 'GTMAIN/car_collision_resolve.obj' 'GTMAIN/car_collision_separate.obj' 'GTMAIN/car_progress.obj' 'GTMAIN/race_standings.obj' 'GTMAIN/car_apply_player_input.obj' 'GTMAIN/car_set_notice.obj' 'GTMAIN/car_update_player_controls.obj' 'GTMAIN/car_scale_step_delta.obj' 'GTMAIN/car_update_telemetry.obj' 'GTMAIN/car_wall_hit_response.obj' 'GTMAIN/car_collisions.obj' 'GTMAIN/car_engine_torque.obj' 'GTMAIN/car_select_gear.obj' 'GTMAIN/curve_table_lookup.obj' 'GTMAIN/car_proximity.obj' 'GTOS/clip_poly_flat.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMAIN/spu_read_gtos_state.obj' 'GTMAIN/load_system_dat.obj' 'GTMAIN/spu_write_gtos_state.obj' 'GTMAIN/cd_load_file_retry.obj' 'GTMAIN/exec_psx_buffer.obj' 'GTMAIN/clip_box_plane_2d.obj' 'GTMAIN/gte_set_translation.obj' 'GTMAIN/gtmain_set_mv_matrix_neg_y.obj' 'GTOS/clip_poly_ft.obj' 'GTMAIN/archive_read_header.obj' 'GTMAIN/archive_load_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/vec3_lerp_q12.obj' 'GTMAIN/rotation_from_yxz.obj' 'GTMAIN/angles_lerp.obj' 'GTMAIN/rotate_vector_long.obj' 'GTMAIN/camera_build_frustum.obj' 'GTMAIN/camera_build_view_rotation.obj' 'GTMAIN/vector_subtract.obj' 'GTMAIN/short_vector_normalize.obj' 'GTMAIN/car_code_by_index.obj' 'GTMAIN/db_find_entry_by_name.obj' 'GTMAIN/db_find_car_entry.obj' 'GTMAIN/find_car_index_by_code.obj' 'GTMAIN/copy_car_base_spec.obj' 'GTMAIN/apply_part_commands.obj' 'GTMAIN/build_car_spec_from_parts.obj' 'GTMAIN/set_part_settings.obj' 'GTMAIN/table_row.obj' 'GTMAIN/gtmain_part_fits_car.obj' 'GTMAIN/part_owned_bits.obj' 'GTMAIN/gtmain_trig_tables.obj' 'GTMAIN/load_carinf_db.obj' 'GTMAIN/car_name_by_index.obj' 'GTMAIN/skip_packed_entries.obj' 'GTMAIN/index_packed_table.obj' 'BOOT/timer_seed.obj' 'GTMAIN/car_paint_count.obj' 'GTMAIN/random.obj' 'GTMAIN/car_color_table.obj' 'GTMAIN/color_code.obj' 'GTMAIN/car_file.obj' 'GTMAIN/set_car_loader.obj' 'GTMAIN/clear_ots.obj' 'GTMAIN/rotation_from_matrix.obj' 'GTMAIN/font_draw_char.obj' 'GTMAIN/font_set_pos.obj' 'GTMAIN/font_set_spacing_west.obj' 'GTMAIN/font_set_ot.obj' 'GTMAIN/font_printf.obj' 'GTMAIN/font_draw_mono_string.obj' 'GTMAIN/font_set_face.obj' 'GTMAIN/font_set_mode.obj' 'GTMAIN/font_set_tint.obj' 'GTMAIN/font_mono_string_width.obj' 'GTMAIN/font_string_width.obj' 'GTMAIN/font_print_string.obj' 'GTMAIN/format_race_time.obj' 'GTMAIN/gtmain_car_dbg_rdata.obj' 'GTOS/car_body_render.obj' 'GTMAIN/car_emit_clut_swap.obj' 'GTMAIN/wheel_apply_matrix.obj' 'GTMAIN/wheel_world_pos.obj' 'GTOS/wheel_mesh_render.obj' 'GTMAIN/render_shadow_mesh.obj' 'GTMAIN/course_info_by_index.obj' 'GTMAIN/gtmain_meshes.obj' 'GTMAIN/set_car_model_bank.obj' 'GTMAIN/gtmain_atan_table.obj' 'GTMAIN/load_car_models.obj' 'GTMAIN/load_car_archive_header.obj' 'GTMAIN/blend_color16.obj' 'GTMAIN/find_course_by_name.obj' 'GTMAIN/dot_long_short.obj' 'GTMAIN/lod_table_square_dists.obj' 'GTMAIN/course_code_by_index.obj' 'GTMAIN/course_name_by_index.obj' 'GTMAIN/course_archive_path.obj' 'GTMAIN/gte_load_matrix_neg_y.obj' 'GTMAIN/gte_load_frustum_matrices.obj' 'GTMAIN/frustum_cull_points.obj' 'GTMAIN/font_load_gamefont_west.obj' 'GTMAIN/video_set_mode.obj' 'GTMAIN/video_set_disp_mask.obj' 'GTMAIN/xa_init_stream_sector_west.obj' 'GTMAIN/video_ot_last_tag.obj' 'GTMAIN/ot_init_buffers.obj' 'GTMAIN/prim_buf_init.obj' 'GTMAIN/video_set_vsync_interval.obj' 'GTMAIN/video_set_bg_color.obj' 'GTMAIN/frame_loop_noop_vsync.obj' 'GTMAIN/run_frame_loop_west.obj' 'GTMAIN/init_pad_config.obj' 'GTMAIN/gtmain_add_draw_area.obj' 'GTMAIN/draw_rect_poly.obj' 'GTMAIN/add_tpage_prim.obj' 'GTMAIN/draw_line_f2.obj' 'GTMAIN/draw_rect_outline.obj' 'GTMAIN/glyph_cache_flush.obj' 'GTMAIN/video_apply_draw_env.obj' 'GTMAIN/ot_register.obj' 'GTMAIN/ot_begin_frame.obj' 'GTMAIN/xa_set_cd_callbacks.obj' 'GTMAIN/xa_check_end.obj' 'GTMAIN/xa_disc_error.obj' 'GTMAIN/xa_sync.obj' 'common/xa_can_start.obj' 'GTMAIN/xa_play.obj' 'GTMAIN/xa_resume.obj' 'GTMAIN/xa_resume_if_active_west.obj' 'GTMAIN/xa_song_track.obj' 'GTOS/gtos_mc_icons.obj' 'GTMAIN/gtmain_octant.obj' 'GTMAIN/gtmain_fonts.obj' 'GTMAIN/xa_set_track.obj' 'GTMAIN/xa_start_track.obj' 'GTMAIN/shuffle_next.obj' 'GTMAIN/cd_set_drive_mode.obj' 'GTMAIN/xa_stop.obj' 'GTMAIN/ot_clear_pool.obj' 'GTMAIN/prim_buf_select.obj' 'GTMAIN/ot_draw.obj' 'GTMAIN/gtmain_matrix_mul.obj' 'GTMAIN/vector_add.obj' 'GTMAIN/set_camera.obj' 'GTMAIN/tim_upload_block.obj' 'GTMAIN/lz_decompress_block.obj' 'GTMAIN/tim_upload_image.obj' 'GTMAIN/add_sprite_prim.obj' 'GTMAIN/gtmain_set_rot_matrix_neg_y.obj' 'GTMAIN/matrix_scale_vec.obj' 'GTMAIN/gtmain_select_lod.obj' 'GTMAIN/gtmain_matrix_scale.obj' 'GTMAIN/gtmain_matrix_shift_left.obj' 'GTMAIN/gtmain_matrix_shift.obj' 'GTMAIN/gtmain_matrix_transpose.obj' 'GTMAIN/rotate_vector_short.obj' 'GTMAIN/sfx_play_entry.obj' 'GTMAIN/sfx_play_stereo.obj' 'GTMAIN/short_vector_dot.obj' 'GTMAIN/dvector_normalize.obj' 'GTMAIN/inst_bank_load.obj' 'GTMAIN/car_upload_texture.obj' 'GTMAIN/glyph_cache_reset.obj' 'GTMAIN/glyph_cache_set_rect.obj' 'GTMAIN/glyph_cache_draw_kanji_us.obj' 'GTMAIN/pack_decompress_entry.obj' 'GTMAIN/font_emit_tpage.obj' 'GTMAIN/transform_init.obj' 'GTMAIN/model_relocate.obj' 'GTMAIN/gtmain_post_font_data.obj' 'GTOS/model_set_relocate.obj' 'GTOS/car_wheels_render.obj' 'GTMAIN/gtmain_matrix_neg_y.obj' 'GTMAIN/glyph_cache_kanji.obj' 'GTMAIN/lz_decompress.obj' 'GTMAIN/atan2_long.obj' 'GTMAIN/packed_str_at.obj' 'GTMAIN/cd_file_load.obj' 'GTMAIN/cd_read_sectors_sync.obj' 'GTMAIN/cd_read_lz_sync.obj' 'GTMAIN/camera_frustum.obj' 'common/camera_update_viewport_bounds.obj' 'GTMAIN/car_count.obj' 'GTMAIN/carinf_manifest.obj' 'GTMAIN/asin_fixed.obj' 'GTMAIN/atan2_short.obj' 'GTMAIN/font_render_string.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMAIN/car_archive_load_entry.obj' 'GTMAIN/course_count.obj' 'GTMAIN/font_upload_sheet.obj' 'GTMAIN/music_track_count.obj' 'GTMAIN/sky_or_music_file.obj' 'GTMAIN/ot_last_tag.obj' 'GTMAIN/ot_pool_init.obj' 'GTMAIN/video_reset.obj' 'GTMAIN/video_draw_ot.obj' 'GTMAIN/ot_pool_rebuild.obj' 'GTMAIN/prim_buf_select_video.obj' 'GTMAIN/cd_default_sync_cb.obj' 'GTMAIN/cd_toc_poll.obj' 'GTMAIN/cd_check_xa_status.obj' 'GTMAIN/xa_find_track.obj' 'GTMAIN/font_set_spacing.obj' 'GTMAIN/xa_set_range.obj' 'BOOT/random_order.obj' 'GTMAIN/xa_request_stop.obj' 'GTMAIN/copy_camera.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMAIN/model_relocate_tail.obj' 'GTMAIN/iso_dir_sector_cb.obj' 'GTMAIN/iso_dir_cache_reset.obj' 'GTMAIN/iso_find_dir_entry.obj' 'GTMAIN/cd_read_is_idle.obj' 'GTMAIN/cd_read_async.obj' 'GTMAIN/gtmain_math_tables.obj' 'GTMAIN/cd_read_cancel.obj' 'GTMAIN/camera_build_horiz_planes.obj' 'GTMAIN/video_apply_envs.obj' 'GTMAIN/video_wait_vsync.obj' 'GTMAIN/bcd_to_uint.obj' 'GTMAIN/uint_to_bcd.obj' 'GTMAIN/cd_send_cmd.obj' 'GTMAIN/music_track_name.obj' 'GTMAIN/cd_set_read_buffer.obj' 'GTMAIN/video_apply_disp_env.obj' 'GTMAIN/pad_init_direct.obj' 'GTMAIN/vsync_system_init.obj' 'GTMAIN/mc_events.obj' 'GTMAIN/vsync_list_add.obj' 'GTMAIN/mc_close_events.obj' 'GTMAIN/pad_port_settled.obj' 'GTMAIN/pad_stop_com.obj' 'GTMAIN/vsync_list_stop.obj' 'GTMAIN/pad_set_actuator.obj' 'GTMAIN/player_pad_init.obj' 'GTMAIN/pad_raw_buffer.obj' 'GTMAIN/player_pad_update.obj' 'GTMAIN/pad_update.obj' 'GTMAIN/edc_checksum.obj' 'GTMAIN/mc_driver.obj' 'GTMAIN/crt_file_constants.obj' 'GTMAIN/mc_list_files.obj' 'GTMAIN/mc_read_file_sectors.obj' 'GTMAIN/mc_erase_file.obj' 'GTMAIN/mc_read_directory.obj' 'GTMAIN/mc_save_file.obj' 'GTMAIN/mc_file_sector_to_card.obj' 'GTMAIN/mc_write_sector.obj' 'GTMAIN/mc_write_file_sectors.obj' 'GTMAIN/mc_read_sector.obj' 'GTMAIN/mc_load_file.obj' 'GTMAIN/mc_format_card.obj' 'GTMAIN/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTMAIN/vsync_list_dispatch.obj' 'GTMAIN/spu_set_cd_audio_enable.obj' 'GTMAIN/vsync_list_remove.obj' 'GTMAIN/open_enabled_event.obj' 'common/pad_buttons_clear.obj' 'GTMAIN/key_repeat_step.obj' 'GTMAIN/player_pad_update_actuators.obj' 'GTMAIN/pad_poll_ports.obj' 'common/mc_port_to_channel.obj' 'GTMAIN/mc_read_event_flags.obj' 'common/mc_decode_event_status.obj' 'GTMAIN/mc_create_file.obj' 'GTMAIN/mc_find_file.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memmove.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_strlen.obj' 'common/heap_alloc.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'common/heap_free.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/str_skip_token.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/gtmain_crt_data.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/engine_sound.obj' 'GTMAIN/sound_update.obj' 'GTMAIN/seq_trigger_note.obj' 'GTMAIN/sound_init.obj' 'GTMAIN/seq_driver_init.obj' 'GTMAIN/spu_set_reverb_mode.obj' 'GTMAIN/sound_quit.obj' 'GTMAIN/spu_set_reverb_volume.obj' 'GTMAIN/voice_pan_volume.obj' 'GTMAIN/gtmain_sound_rdata.obj' 'GTMAIN/voice_note_to_pitch.obj' 'GTMAIN/voice_set_pitch.obj' 'GTMAIN/voice_set_volume.obj' 'GTMAIN/voice_play.obj' 'GTMAIN/voice_key_off.obj' 'GTMAIN/voice_release.obj' 'GTMAIN/voice_set_reverb.obj' 'GTMAIN/spu_upload_samples.obj' 'GTMAIN/inst_bank_relocate.obj' 'GTMAIN/voice_set_priority.obj' 'GTMAIN/seq_fade.obj' 'GTMAIN/seq_play.obj' 'GTMAIN/sound_stop_all.obj' 'GTMAIN/gtmain_voice_alloc.obj' 'GTMAIN/gtmain_voice_start.obj' 'GTMAIN/seq_open.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'GTMAIN/gtmain_exit.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'crt/_exit.obj' 'crt/heap.obj' 'GTMAIN/gtmain_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/press/LIBPRESS.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTEND_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTEND/main.obj' 'GTEND/gtend_bss.obj' 'GTEND/exec_gtos.obj' 'GTEND/gtend_data_0.obj' 'GTEND/ending_pad_reset.obj' 'GTEND/ending_movie.obj' 'GTEND/gtend_data_1.obj' 'GTEND/ending_movie_update.obj' 'GTEND/movie_request_stop.obj' 'GTEND/movie_close.obj' 'GTEND/textured_rect.obj' 'GTEND/ending_draw.obj' 'GTEND/ending_update.obj' 'GTEND/wait_one_second.obj' 'GTEND/ending_wait_vblank.obj' 'GTEND/clear_screen.obj' 'GTEND/ending.obj' 'GTEND/frame_loop.obj' 'GTEND/gtend_data_2.obj' 'GTEND/mdec_slice_init.obj' 'GTEND/movie_decode.obj' 'GTEND/mdec_slice_stop.obj' 'GTEND/mdec_slice_next.obj' 'GTEND/credits_layout_build.obj' 'GTEND/gtend_data_3.obj' 'GTEND/credits_reset.obj' 'GTEND/credits_draw_text.obj' 'GTEND/credits_roll.obj' 'GTEND/credits_remaining_scroll.obj' 'GTEND/gtos_state_load.obj' 'GTEND/system_dat_load.obj' 'GTEND/stream_dat_locate.obj' 'GTEND/cd_file_load_retry.obj' 'GTEND/gtos_state_save.obj' 'GTEND/psx_exe_exec_trampoline.obj' 'GTEND/inst_bank_load.obj' 'GTEND/sound_entry_play_stereo.obj' 'GTEND/movie_cd_ready_hook.obj' 'GTEND/movie.obj' 'GTEND/movie_stop.obj' 'GTEND/movie_detach_callbacks.obj' 'GTEND/xa_poll_state.obj' 'GTEND/disp_put_draw_env.obj' 'GTEND/ot_pool_init.obj' 'GTEND/prim_buf_init.obj' 'GTEND/disp_set_mode.obj' 'GTEND/cd_probe.obj' 'GTEND/cd_set_speed_mode.obj' 'GTEND/disp_set_vsync_mode.obj' 'GTEND/ot_layer_add.obj' 'GTEND/disp_set_mask.obj' 'GTEND/disp_set_bg_color.obj' 'GTEND/font_init.obj' 'GTEND/disp_draw_ot.obj' 'GTEND/disp_reset_envs.obj' 'GTEND/movie_ring_init.obj' 'GTEND/movie_ring_read_sector.obj' 'GTEND/movie_ring_dequeue.obj' 'GTEND/font_putc_mono.obj' 'GTEND/font_set_pos.obj' 'GTEND/font_draw_string_mono.obj' 'GTEND/font_select.obj' 'GTEND/font_measure_string.obj' 'GTEND/font_draw_string.obj' 'GTEND/add_flat_rect.obj' 'GTEND/skip_len8_records.obj' 'GTEND/cd_file_query.obj' 'GTEND/system_dat_music_count.obj' 'GTEND/get_music_file_path.obj' 'GTEND/cd_file_load.obj' 'GTEND/get_sound_archive_path.obj' 'GTEND/archive_read_header.obj' 'GTEND/archive_read_entry.obj' 'GTEND/sound_entry_play.obj' 'GTEND/xa_set_cd_mode.obj' 'GTEND/cd_set_ready_hook.obj' 'GTEND/xa_request_stop.obj' 'GTEND/mdec_decode_bitstream.obj' 'GTEND/gtend_comm_0.obj' 'GTEND/gtend_comm_1.obj' 'GTEND/gtend_comm_2.obj' 'GTEND/gtend_comm_3.obj' 'GTEND/gtend_comm_4.obj' 'GTEND/gtend_comm_5.obj' 'GTEND/gtend_comm_6.obj' 'GTEND/gtend_comm_7.obj' 'GTEND/gtend_comm_8.obj' 'GTEND/gtend_comm_9.obj' 'GTEND/gtend_comm_10.obj' 'GTEND/gtend_comm_11.obj' 'GTEND/gtend_comm_12.obj' 'GTEND/gtend_comm_13.obj' 'GTEND/gtend_comm_14.obj' 'GTEND/gtend_comm_15.obj' 'GTEND/gtend_comm_16.obj' 'GTEND/gtend_comm_17.obj' 'GTEND/gtend_comm_18.obj' 'GTEND/gtend_comm_19.obj' 'GTEND/gtend_comm_20.obj' 'GTEND/gtend_comm_21.obj' 'GTEND/gtend_comm_22.obj' 'GTEND/gtend_comm_23.obj' 'GTEND/ot_pool_setup.obj' 'GTEND/gtend_comm_24.obj' 'GTEND/gtend_comm_25.obj' 'GTEND/gtend_comm_26.obj' 'GTEND/gtend_comm_27.obj' 'GTEND/gtend_comm_28.obj' 'GTEND/gtend_comm_29.obj' 'GTEND/gtend_comm_30.obj' 'GTEND/gtend_comm_31.obj' 'GTEND/gtend_comm_32.obj' 'GTEND/gtend_comm_33.obj' 'GTEND/gtend_comm_34.obj' 'GTEND/disp_clear_ot.obj' 'GTEND/cd_on_shell_open.obj' 'GTEND/bcd_to_int.obj' 'GTEND/int_to_bcd.obj' 'GTEND/cd_issue_cmd.obj' 'GTEND/ot_pool_assign_buffers.obj' 'GTEND/font_load_atlas.obj' 'GTEND/ot_pool_draw.obj' 'GTEND/disp_apply_envs.obj' 'GTEND/disp_reset_prim_buf.obj' 'GTEND/xa_install_callbacks.obj' 'GTEND/xa_check_end.obj' 'GTEND/cd_disk_error.obj' 'GTEND/cd_sync.obj' 'common/xa_can_start.obj' 'GTEND/xa_play.obj' 'GTEND/xa_resume.obj' 'GTEND/font_emit_tpage.obj' 'GTEND/dir_lookup.obj' 'GTEND/gtend_data_4.obj' 'GTEND/dir_cached_lba.obj' 'GTEND/dir_find_record.obj' 'GTEND/cd_is_idle.obj' 'GTEND/cd_lzss_decompress.obj' 'GTEND/lzss_decompress.obj' 'GTEND/ot_pool_ops.obj' 'GTEND/disp_put_disp_env.obj' 'GTEND/prim_buf_select.obj' 'GTEND/cd_idle_sync_callback.obj' 'GTEND/cd_read.obj' 'GTEND/cd_read_abort.obj' 'GTEND/pad_init.obj' 'GTEND/vsync_list.obj' 'GTEND/gtend_data_5.obj' 'GTEND/spu_set_cd_enable.obj' 'GTEND/pad_shutdown.obj' 'GTEND/vsync_list_shutdown.obj' 'GTEND/player_pad_reset.obj' 'GTEND/pad_get_raw_packet.obj' 'GTEND/player_pad_decode.obj' 'GTEND/pad_update.obj' 'GTEND/event_open_enable.obj' 'GTEND/vsync_list_remove.obj' 'GTEND/event_disable_close.obj' 'GTEND/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTEND/gtos_state_checksum.obj' 'GTEND/vsync_list_dispatch.obj' 'common/pad_btn_clear.obj' 'common/pad_repeat_step.obj' 'GTEND/pad_poll_actuator.obj' 'GTEND/pad_scan_ports.obj' 'GTEND/sound_driver_init.obj' 'GTEND/sound_driver_tick.obj' 'GTEND/sound_driver_quit.obj' 'GTEND/inst_bank_relocate.obj' 'GTEND/spu_dma_upload.obj' 'GTEND/sound_calc_pan_vol.obj' 'GTEND/sound_calc_pitch.obj' 'GTEND/voice_play.obj' 'GTEND/sound_stop_all.obj' 'GTEND/spu_reverb_set_mode.obj' 'GTEND/voice_alloc.obj' 'GTEND/voice_start.obj' 'GTEND/sound_rdata.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'lib/gpu/sys.obj' 'lib/gpu/ext.obj' 'lib/gpu/p00.obj' 'lib/gpu/p01.obj' 'crt/exit_gtend.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/heap_largest_free.obj' 'common/heap_alloc.obj' 'common/heap_free.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'crt/rdata_pad.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/crt_memcmp.obj' 'crt/heap.obj' > "$2/includes.list"
            printf '%s\n' 'lib/press/LIBPRESS.LIB' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'BOOT_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'BOOT/boot_bss.obj' 'BOOT/gold_silver_entries.obj' 'BOOT/default_records.obj' 'BOOT/init_state_tables.obj' 'BOOT/main.obj' 'BOOT/active_pad_reset.obj' 'BOOT/active_pad_find.obj' 'BOOT/active_pad_poll.obj' 'BOOT/active_pad_id.obj' 'BOOT/load_gtzip_tim.obj' 'BOOT/fullscreen_fill.obj' 'BOOT/splash_tiles.obj' 'BOOT/splash_fill_black.obj' 'BOOT/splash_page0.obj' 'BOOT/splash_page1.obj' 'BOOT/splash_crossfade.obj' 'BOOT/splash_draw.obj' 'BOOT/splash_vsync.obj' 'BOOT/region_screen.obj' 'BOOT/splash.obj' 'BOOT/splash_data.obj' 'BOOT/shuffle.obj' 'BOOT/pad_bindings.obj' 'BOOT/cd_load_start.obj' 'BOOT/cd_load_poll.obj' 'BOOT/store_state.obj' 'common/exec_image.obj' 'BOOT/start_program.obj' 'common/gtzip_unpack.obj' 'BOOT/load_tim.obj' 'BOOT/fill_quad.obj' 'BOOT/add_sprt.obj' 'BOOT/disp_mode.obj' 'BOOT/disp_set_mask.obj' 'BOOT/disp_apply_envs.obj' 'BOOT/ot_init.obj' 'BOOT/prim_buf_init.obj' 'BOOT/disp_vsync.obj' 'BOOT/disp_bg_color.obj' 'BOOT/ot_insert.obj' 'BOOT/frame_loop_noop.obj' 'BOOT/random_order.obj' 'BOOT/cd_file_query.obj' 'BOOT/cd_sector_handler.obj' 'common/gtzip_decompress.obj' 'BOOT/load_tim_block.obj' 'BOOT/disp_put_disp_env.obj' 'BOOT/ot_pool_init.obj' 'BOOT/ot_clear_disp.obj' 'BOOT/ot_pool_layout.obj' 'BOOT/disp_reset_graph.obj' 'BOOT/disp_draw_ot.obj' 'BOOT/timer_seed.obj' 'BOOT/lcg_next.obj' 'BOOT/cd_toc.obj' 'BOOT/iso_dir.obj' 'BOOT/iso_dir_find.obj' 'BOOT/cd_set_idle.obj' 'BOOT/cd_read.obj' 'BOOT/cd_read_stop.obj' 'BOOT/ot_pool_clear.obj' 'BOOT/disp_reset_prim_buf.obj' 'BOOT/ot_pool_draw.obj' 'BOOT/cd_reset_disc_state.obj' 'BOOT/bcd_to_uint.obj' 'BOOT/uint_to_bcd.obj' 'BOOT/cd_issue_cmd.obj' 'BOOT/prim_buf_reset.obj' 'BOOT/ot_pool_tail.obj' 'BOOT/pad_init.obj' 'BOOT/vsync_init.obj' 'BOOT/pad_port_settled.obj' 'BOOT/vsync_shutdown.obj' 'BOOT/pad_state_reset.obj' 'BOOT/pad_get_packet.obj' 'BOOT/pad_decode_packet.obj' 'BOOT/vsync_dispatch.obj' 'BOOT/state_checksum.obj' 'BOOT/spu_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'BOOT/vsync_add_hook.obj' 'common/pad_buttons_clear.obj' 'common/pad_repeat_step.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'crt/heap.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getcwd.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTOS_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTOS/gtos_bss.obj' 'GTOS/sound_vsync.obj' 'GTOS/main_west.obj' 'GTOS/stop_system.obj' 'GTOS/exec_program.obj' 'GTOS/start_demo_west.obj' 'GTOS/start_replay.obj' 'GTOS/get_part_name.obj' 'GTOS/part_count_stub_eu.obj' 'GTOS/part_count_stub_us.obj' 'GTOS/shell_stub_zero_us.obj' 'GTOS/on_ghost_loaded_noop.obj' 'GTOS/reset_pad.obj' 'GTOS/read_pad0_state.obj' 'GTOS/fade_draw.obj' 'GTOS/fade.obj' 'GTOS/opening_movie_flip_disp.obj' 'GTOS/intro_movie_hook_eu.obj' 'GTOS/opening_movie_vsync.obj' 'GTOS/vram_clear_screen.obj' 'GTOS/display_blank_and_clear.obj' 'GTOS/opening_movie_check_skip.obj' 'GTOS/play_opening_movie.obj' 'GTOS/game_data_unpack.obj' 'GTOS/game_data_pack.obj' 'GTOS/replay_size.obj' 'GTOS/replay_copy_out.obj' 'GTOS/load_sfx_bank.obj' 'GTOS/play_sfx_centred.obj' 'GTOS/decode_image.obj' 'GTOS/title_load_graphics.obj' 'GTOS/title_show_items.obj' 'GTOS/title_blink_cursor.obj' 'GTOS/title_screen_done.obj' 'GTOS/title_screen_run.obj' 'GTOS/display_mask_off.obj' 'GTOS/replay_archive_load.obj' 'GTOS/auto_load_step_west.obj' 'GTOS/mc_setup_auto_load_eu.obj' 'GTOS/auto_load_update_eu.obj' 'GTOS/auto_load_draw_eu.obj' 'GTOS/mc_auto_load_setup.obj' 'GTOS/auto_load_update_us.obj' 'GTOS/auto_load_draw_us.obj' 'GTOS/language_select_update_eu.obj' 'GTOS/language_select_enter.obj' 'GTOS/arcade_car_table.obj' 'GTOS/arcade_mode.obj' 'GTOS/shell_load_arcade2_assets.obj' 'GTOS/replay_fat_find_free.obj' 'GTOS/replay_dir_set_name.obj' 'GTOS/invoke_callback.obj' 'GTOS/strip_arcade_prefix.obj' 'GTOS/menu_push_screen.obj' 'GTOS/pack_gray_rgb.obj' 'GTOS/menu_pulse_accent_rgb.obj' 'GTOS/numeric_text_width.obj' 'GTOS/draw_numeric_text.obj' 'GTOS/mc_call_draw_callback.obj' 'GTOS/mc_dialog_set_font.obj' 'GTOS/mc_dialog_draw_line.obj' 'GTOS/mc_dialog_draw_two_lines_eu.obj' 'GTOS/mc_dialog_draw_two_lines_us.obj' 'GTOS/mc_clear_save_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTOS/mc_disable_cancel.obj' 'GTOS/mc_prompt_input_eu.obj' 'GTOS/mc_screen_state_west.obj' 'GTOS/prompt_answer.obj' 'GTOS/mc_screen.obj' 'GTOS/mc_file_setup.obj' 'GTOS/mc_setup_west.obj' 'GTOS/mc_setup_current_replay_save.obj' 'GTOS/root_screen_child.obj' 'GTOS/shell_xa_mark_playing.obj' 'GTOS/bgm_play_track.obj' 'GTOS/shell_xa_poll.obj' 'GTOS/root_screen_update.obj' 'GTOS/root_screen_draw.obj' 'GTOS/exit_screen_update.obj' 'GTOS/exit_screen_draw_eu.obj' 'GTOS/exit_screen_draw_us.obj' 'GTOS/exit_screen_enter.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTOS/menu_init_eu.obj' 'GTOS/menu_init_us.obj' 'GTOS/menu_run.obj' 'GTOS/draw_menu_background.obj' 'GTOS/player_car.obj' 'GTOS/carcade_select_car_slot.obj' 'GTOS/carcade_upload_car_step.obj' 'GTOS/carcade.obj' 'GTOS/carcade_loader_reset.obj' 'GTOS/carcade_prepare_maker_slots.obj' 'GTOS/carcade_read_maker_step.obj' 'GTOS/course_movie_frame_done.obj' 'GTOS/course_movie_init.obj' 'GTOS/movie_current_buffer.obj' 'GTOS/course_movie_select.obj' 'GTOS/movie_restart.obj' 'GTOS/movie_tick_us.obj' 'GTOS/course_movie_pause.obj' 'GTOS/machine_image.obj' 'GTOS/machine_bind_banner_slot.obj' 'GTOS/machine_init_maker_stats.obj' 'GTOS/draw_car_stat_bars.obj' 'GTOS/draw_car_badge.obj' 'GTOS/machine_default_color.obj' 'GTOS/course_load_preview_tim.obj' 'GTOS/carcade_queue_player_load.obj' 'GTOS/carcade_poll_player_load.obj' 'GTOS/arcade_set_screen_colors.obj' 'GTOS/draw_color_swatch.obj' 'GTOS/arcade_xa_start.obj' 'GTOS/arcade_mc_bg_draw.obj' 'GTOS/arcade_level_draw.obj' 'GTOS/arcade_level_enter.obj' 'GTOS/maker_select_draw_us.obj' 'GTOS/maker_select_enter_west.obj' 'GTOS/machine_select_update.obj' 'GTOS/machine_select_draw.obj' 'GTOS/machine_select_enter.obj' 'GTOS/course_select_update.obj' 'GTOS/course_draw_record_row.obj' 'GTOS/course_select_enter.obj' 'GTOS/battle_2p_init_player_cars.obj' 'GTOS/battle_2p_update.obj' 'GTOS/battle_2p_maker_draw.obj' 'GTOS/battle_2p_select_draw.obj' 'GTOS/battle_2p_enter_eu.obj' 'GTOS/battle_2p_enter.obj' 'GTOS/battle_2p_return.obj' 'GTOS/car_model_relocate.obj' 'GTOS/car_display_render.obj' 'GTOS/option_clamp_value.obj' 'GTOS/option_screen_update.obj' 'GTOS/options_meter_bar_draw.obj' 'GTOS/option_draw_general_page.obj' 'GTOS/view_status.obj' 'GTOS/pad_config_title.obj' 'GTOS/option_draw_page.obj' 'GTOS/option_screen_draw.obj' 'GTOS/options_enter_us.obj' 'GTOS/replay_screen_update.obj' 'GTOS/replay_screen_enter.obj' 'GTOS/draw_text_spaced.obj' 'GTOS/format_power.obj' 'GTOS/time_has_hours.obj' 'GTOS/draw_sprite.obj' 'GTOS/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTOS/add_poly_f3.obj' 'GTOS/draw_arrow_up.obj' 'GTOS/font_draw_text_spaced.obj' 'GTOS/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTOS/setting_delete_slot.obj' 'GTOS/setting_load_slot_us.obj' 'GTOS/setting_update_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTOS/setting_list_eu.obj' 'GTOS/setting_list_us.obj' 'GTOS/setting_save_list_draw.obj' 'GTOS/setting_name.obj' 'GTOS/setting_name_draw_us.obj' 'GTOS/name_input_buffer.obj' 'GTOS/load_replay.obj' 'GTOS/replay_usage_bar_draw.obj' 'GTOS/string_truncate_ellipsis_west.obj' 'GTOS/replay_item_draw_us.obj' 'GTOS/replay_item_prompt_draw.obj' 'GTOS/replay_list_build_us.obj' 'GTOS/replay_list_draw.obj' 'GTOS/replay_blocks_draw.obj' 'GTOS/replay_list_input.obj' 'GTOS/mc_edit_field.obj' 'GTOS/replay_name_input.obj' 'GTOS/mc_exit_delay_update.obj' 'GTOS/mc_exit_delay_draw_eu.obj' 'GTOS/get_part_count.obj' 'GTOS/mc_exit_delay_enter.obj' 'GTOS/scroll_menu_reset.obj' 'GTOS/scroll_menu_draw.obj' 'GTOS/clear_info_course_card.obj' 'GTOS/clear_information_enter.obj' 'GTOS/clear_information_exit.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTOS/arcade_bonus_makers.obj' 'GTOS/menu_list_reset.obj' 'GTOS/menu_list_draw.obj' 'GTOS/negcon_btn_to_axis.obj' 'GTOS/negcon_axis_to_btn.obj' 'GTOS/pad_reset_default_bindings.obj' 'GTOS/pad_digital_binding.obj' 'GTOS/pad_bind_actions.obj' 'GTOS/pad_config_input.obj' 'GTOS/clamp_int.obj' 'GTOS/min_int.obj' 'GTOS/max_int.obj' 'GTOS/negcon_clamp_steer_range.obj' 'GTOS/step_clamped_value.obj' 'GTOS/negcon_calib_enter.obj' 'GTOS/negcon_calib_update.obj' 'GTOS/gauge_scale_x.obj' 'GTOS/negcon_draw_steer_capture_gauge.obj' 'GTOS/negcon_draw_steer_gauge.obj' 'GTOS/negcon_draw_pedal_gauge.obj' 'GTOS/negcon_calib_draw.obj' 'GTOS/demo_replay_draw.obj' 'GTOS/part_mask.obj' 'GTOS/gtos_icon_table.obj' 'GTOS/part_masks.obj' 'GTOS/parts_check.obj' 'GTOS/tune_group_refresh_labels.obj' 'GTOS/tune_all_refresh_labels.obj' 'GTOS/tune_populate_part_slots.obj' 'GTOS/keyboard_state.obj' 'GTOS/kb_set_text.obj' 'GTOS/keyboard_grid_char.obj' 'GTOS/keyboard_input_update.obj' 'GTOS/keyboard_draw_field_var.obj' 'GTOS/keyboard_draw_field_fixed.obj' 'GTOS/keyboard_draw_west.obj' 'GTOS/car_preview_draw.obj' 'GTOS/car_preview_draw_pose.obj' 'GTOS/sound_play_sample_west.obj' 'GTOS/spu_set_cd_volume.obj' 'GTOS/spu_state_load.obj' 'GTOS/pad_config_init_default.obj' 'GTOS/system_data_load.obj' 'GTOS/stream_file_locate.obj' 'GTOS/cd_load_file_retry.obj' 'GTOS/spu_state_save.obj' 'GTOS/exec_trampoline.obj' 'GTOS/add_draw_mode.obj' 'GTOS/add_rect_f4.obj' 'GTOS/ot_init_and_clear.obj' 'GTOS/prim_buf_init.obj' 'GTOS/disp_init_mode.obj' 'GTOS/disp_set_vsync.obj' 'GTOS/disp_set_bg_color.obj' 'GTOS/ot_pool_insert.obj' 'GTOS/frame_loop_nop_cb_west.obj' 'GTOS/frame_loop_vsync_cb.obj' 'GTOS/disp_set_mask.obj' 'GTOS/rng_next.obj' 'GTOS/movie_sector_cb.obj' 'GTOS/movie_poll_status.obj' 'GTOS/movie_abort.obj' 'GTOS/movie_stop.obj' 'GTOS/disc_check.obj' 'GTOS/cd_set_mode.obj' 'GTOS/inst_bank_load.obj' 'GTOS/sound_play_stereo.obj' 'GTOS/mdec_vlc_decode.obj' 'GTOS/disp_apply_envs.obj' 'GTOS/font_mono_putc.obj' 'GTOS/font_set_pos.obj' 'GTOS/font_set_pitch_west.obj' 'GTOS/font_set_ot.obj' 'GTOS/font_mono_puts.obj' 'GTOS/gtos_mc_icons.obj' 'GTOS/bmp_font_select.obj' 'GTOS/font_set_code.obj' 'GTOS/bmp_font_set_color.obj' 'GTOS/font_mono_width.obj' 'GTOS/font_string_width.obj' 'GTOS/bmp_font_draw_string.obj' 'GTOS/arc_load_index.obj' 'GTOS/arc_load_entry.obj' 'GTOS/load_tim.obj' 'GTOS/cd_pause.obj' 'GTOS/car_code_index_eu.obj' 'GTOS/car_code_index.obj' 'GTOS/arc_unpack_entry.obj' 'GTOS/car_color_count.obj' 'GTOS/course_and_machine_eu.obj' 'GTOS/course_index.obj' 'GTOS/machine_name_us.obj' 'GTOS/load_texture_page.obj' 'GTOS/glyph_cache_flush.obj' 'GTOS/glyph_cache_set_rect.obj' 'GTOS/glyph_draw.obj' 'GTOS/jis_to_sjis.obj' 'GTOS/lz77_decompress.obj' 'GTOS/music_track_from_id.obj' 'GTOS/xa_set_track.obj' 'GTOS/xa_poll_status.obj' 'GTOS/font_init.obj' 'GTOS/add_sprt.obj' 'GTOS/cd_find_file.obj' 'GTOS/cd_read_start.obj' 'GTOS/cd_read_callbacks.obj' 'GTOS/cd_read_stop.obj' 'GTOS/format_lap_time.obj' 'GTOS/add_rect_outline.obj' 'GTOS/model_relocate.obj' 'GTOS/model_set_clut.obj' 'GTOS/model_set_relocate.obj' 'GTOS/camera_build_frustum.obj' 'GTOS/transform_init.obj' 'GTOS/rotation_from_yxz.obj' 'GTOS/rotate_vector_long.obj' 'GTOS/camera_build_view_rotation.obj' 'GTOS/gtos_sincos.obj' 'GTOS/set_camera.obj' 'GTOS/set_depth_cue.obj' 'GTOS/car_body_render.obj' 'GTOS/car_wheels_render.obj' 'GTOS/car_shadow_render.obj' 'GTOS/gtos_mode_strings.obj' 'GTOS/matrix_neg_y.obj' 'GTOS/set_rot_matrix_neg_y.obj' 'GTOS/music_track_eu.obj' 'GTOS/add_draw_area.obj' 'GTOS/add_tpage.obj' 'GTOS/course_display_name_eu.obj' 'GTOS/car_display_name.obj' 'GTOS/add_line_f2.obj' 'GTOS/copy_car_row.obj' 'GTOS/apply_part_commands.obj' 'GTOS/build_car_params.obj' 'GTOS/set_part_settings.obj' 'GTOS/table_row.obj' 'GTOS/part_owned_bitmap.obj' 'GTOS/vec_sub.obj' 'GTOS/pstr_skip.obj' 'GTOS/phalf_list_skip.obj' 'GTOS/music_track_count.obj' 'GTOS/env_get_music_file.obj' 'GTOS/cd_load_file_sync.obj' 'GTOS/ot_pool_init.obj' 'GTOS/disp_clear_ot.obj' 'GTOS/ot_pool_layout.obj' 'GTOS/disp_reset_graph.obj' 'GTOS/disp_draw_ot.obj' 'GTOS/movie_ring_clear.obj' 'GTOS/movie_ring_push_sector.obj' 'GTOS/movie_ring_take_frame.obj' 'GTOS/mdec_slice_reset.obj' 'GTOS/xa_stream_set_mode.obj' 'GTOS/xa_set_loop.obj' 'GTOS/xa_stream_set_range.obj' 'GTOS/xa_get_status.obj' 'GTOS/xa_stream_request_stop.obj' 'GTOS/bcd_to_int.obj' 'GTOS/int_to_bcd.obj' 'GTOS/cd_send_cmd.obj' 'GTOS/env_get_sound_file.obj' 'GTOS/disp_put_disp_env.obj' 'GTOS/font_state_draw_string.obj' 'GTOS/cd_read_sync.obj' 'GTOS/cd_lz77_stream.obj' 'GTOS/cd_lz77_decompress.obj' 'GTOS/load_tim_block_eu.obj' 'GTOS/load_tim_block_us.obj' 'GTOS/car_table_count.obj' 'GTOS/car_code_string.obj' 'GTOS/course_table_count.obj' 'GTOS/car_code_string_eu.obj' 'GTOS/car_table_eu.obj' 'GTOS/course_code_string.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTOS/music_track_index.obj' 'GTOS/cd_lba_advance.obj' 'GTOS/xa_install_callbacks_eu.obj' 'GTOS/xa_install_callbacks_us.obj' 'GTOS/xa_stream_finish.obj' 'GTOS/xa_check_end.obj' 'GTOS/xa_stream_on_error.obj' 'GTOS/xa_stream_sync_cb.obj' 'GTOS/xa_is_stream_state.obj' 'GTOS/font_upload_atlas.obj' 'GTOS/gtos_fonts_us.obj' 'GTOS/gtos_post_font3_us.obj' 'GTOS/iso_dir_walk.obj' 'GTOS/gtos_geom_table.obj' 'GTOS/iso_find_dir_entry.obj' 'GTOS/cd_read_set_target.obj' 'GTOS/model_lod_square_dists.obj' 'GTOS/model_tail_relocate.obj' 'GTOS/camera_calc_projection.obj' 'GTOS/camera_calc_edges.obj' 'GTOS/matrix_to_rot.obj' 'GTOS/gtos_math_tables.obj' 'GTOS/matrix_transpose.obj' 'GTOS/matrix_mul.obj' 'GTOS/copy_camera.obj' 'GTOS/select_lod.obj' 'GTOS/gte_set_rot_neg_y.obj' 'GTOS/matrix_scale.obj' 'GTOS/matrix_shift_left.obj' 'GTOS/matrix_shift_right.obj' 'GTOS/set_mv_matrix_neg_y.obj' 'GTOS/gte_load_clip_planes.obj' 'GTOS/frustum_test_points.obj' 'GTOS/matrix_mul_svec.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTOS/wheel_apply_aspect.obj' 'GTOS/wheel_set_world_pos.obj' 'GTOS/wheel_mesh_render.obj' 'GTOS/clip_poly_flat.obj' 'GTOS/ot_pool_clear_buf.obj' 'GTOS/disp_select_prim_buf.obj' 'GTOS/ot_pool_draw_buf.obj' 'GTOS/cd_set_sector_cb.obj' 'GTOS/music_track_key.obj' 'GTOS/camera_calc_h_planes.obj' 'GTOS/camera_calc_v_planes.obj' 'GTOS/fixed_asin.obj' 'GTOS/fixed_atan2.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTOS/prim_buf_select.obj' 'GTOS/ot_pool_tail.obj' 'GTOS/vec2_normalize.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/pad_sys_init.obj' 'GTOS/vsync_list_init.obj' 'GTOS/gtos_after_math.obj' 'GTOS/mc_event_sw_ioe.obj' 'GTOS/mc_events_open.obj' 'GTOS/vsync_cb_register.obj' 'GTOS/spu_set_cd_enable.obj' 'GTOS/mc_events_close.obj' 'GTOS/pad_stop_west.obj' 'GTOS/vsync_list_stop.obj' 'GTOS/vsync_cb_dispatch.obj' 'GTOS/player_pad_init.obj' 'GTOS/pad_raw_buffer.obj' 'GTOS/player_pad_update.obj' 'GTOS/pad_update.obj' 'GTOS/vsync_cb_unregister.obj' 'GTOS/calc_edc.obj' 'GTOS/mc_io.obj' 'GTOS/gtos_sound_data.obj' 'GTOS/mc_list_files.obj' 'GTOS/mc_read_blocks.obj' 'GTOS/mc_read_frames.obj' 'GTOS/mc_read_dir_frames.obj' 'GTOS/mc_write_blocks.obj' 'GTOS/mc_format_card.obj' 'GTOS/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTOS/bios_open_event.obj' 'common/pad_btn_clear.obj' 'common/pad_repeat_step.obj' 'GTOS/pad_act_update_port.obj' 'GTOS/pad_act_poll_all.obj' 'GTOS/mc_slot_to_chan.obj' 'GTOS/mc_find_dir_entry.obj' 'GTOS/gtos_voice_update.obj' 'GTOS/seq_note_on.obj' 'GTOS/seq_set_master_volume.obj' 'GTOS/gtos_sound_init.obj' 'GTOS/seq_sys_init.obj' 'GTOS/spu_set_reverb_mode.obj' 'GTOS/spu_set_reverb_depth.obj' 'GTOS/gtos_sound_quit.obj' 'GTOS/seq_stop.obj' 'GTOS/pan_volume.obj' 'GTOS/note_to_spu_pitch.obj' 'GTOS/gtos_voice_play.obj' 'GTOS/inst_bank_relocate.obj' 'GTOS/spu_dma_upload.obj' 'GTOS/seq_fade.obj' 'GTOS/gtos_voice_key_off.obj' 'GTOS/gtos_voice_release.obj' 'GTOS/gtos_voice_set_pitch.obj' 'GTOS/gtos_voice_set_volume.obj' 'GTOS/voice_stop_all.obj' 'GTOS/gtos_voice_alloc.obj' 'GTOS/gtos_voice_start.obj' 'GTOS/gtos_sound_rdata.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtos.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'crt/rdata_pad.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'common/heap_free.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTOS/gtos_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMENU_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMENU/gtmenu_bss.obj' 'GTMENU/garage_unpack_ids.obj' 'GTMENU/garage_pack_ids.obj' 'GTMENU/startup.obj' 'GTMENU/hw_shutdown.obj' 'GTMENU/gtmenu_exit_to_exe_west.obj' 'GTMENU/main.obj' 'GTMENU/exit_and_save.obj' 'GTMENU/divdi3.obj' 'GTMENU/load_notices_dat.obj' 'GTMENU/angle_wrap.obj' 'GTMENU/cursor_snap.obj' 'GTMENU/cursor_move.obj' 'GTMENU/cursor_hit_rects.obj' 'GTMENU/cursor_navigate.obj' 'GTMENU/gtmenu_graphic_west.obj' 'GTMENU/item_list_init.obj' 'GTMENU/garage_cache_refresh_stub.obj' 'GTMENU/car_list_garage.obj' 'GTMENU/car_list_used.obj' 'GTMENU/car_list_dealer.obj' 'GTMENU/car_list_populate.obj' 'GTMENU/part_list_populate.obj' 'GTMENU/item_list_get.obj' 'GTMENU/game_day_set.obj' 'GTMENU/game_day_get.obj' 'GTMENU/game_day_advance.obj' 'GTMENU/used_car_cycle.obj' 'GTMENU/shop_lists_init.obj' 'GTMENU/save_state_reset.obj' 'GTMENU/shop_lists_clear.obj' 'GTMENU/garage_add_car.obj' 'GTMENU/garage_remove_car.obj' 'GTMENU/garage_car_count.obj' 'GTMENU/shop_car_list.obj' 'GTMENU/reset_garage_catalogs_west.obj' 'GTMENU/rebuild_garage_catalogs_west.obj' 'GTMENU/shop_part_list.obj' 'GTMENU/garage_set_current.obj' 'GTMENU/car_list_select.obj' 'GTMENU/sound_tick.obj' 'GTMENU/sound_apply_volume_options.obj' 'GTMENU/sound_shutdown.obj' 'GTMENU/sound_vsync.obj' 'GTMENU/sound_stop_vsync.obj' 'GTMENU/inst_bank_load.obj' 'GTMENU/bgm_select.obj' 'GTMENU/bgm_change.obj' 'GTMENU/bgm_play.obj' 'GTMENU/get_sfx_volume_west.obj' 'GTMENU/bgm_set_vol.obj' 'GTMENU/set_sfx_volume_west.obj' 'GTMENU/menu_sfx.obj' 'GTMENU/gtmenu_run.obj' 'GTMENU/bgm_change_west.obj' 'GTMENU/credits_get.obj' 'GTMENU/get_player_credits_us.obj' 'GTMENU/set_player_credits_us.obj' 'GTMENU/license_results_ptr.obj' 'GTMENU/license_award.obj' 'GTMENU/license_has_tier.obj' 'GTMENU/get_race_trophy_west.obj' 'GTMENU/return_mode.obj' 'GTMENU/save_tail_buf.obj' 'GTMENU/save_unpack_ids.obj' 'GTMENU/save_load_buf.obj' 'GTMENU/apply_loaded_save_us.obj' 'GTMENU/save_pack_buf.obj' 'GTMENU/gtmenu_cleanup.obj' 'GTMENU/car_db_reset.obj' 'GTMENU/used_car_table.obj' 'GTMENU/car_db_load.obj' 'GTMENU/realloc_wrapper_eu.obj' 'GTMENU/car_db_find.obj' 'GTMENU/car_db_entry.obj' 'GTMENU/fitted_parts.obj' 'GTMENU/car_race_filter.obj' 'GTMENU/car_parts_value.obj' 'GTMENU/parts_mark_traded.obj' 'GTMENU/car_matches_maker.obj' 'GTMENU/trade_select_car.obj' 'GTMENU/trade_buy_car.obj' 'GTMENU/trade_list_draw.obj' 'GTMENU/trade_car_info.obj' 'GTMENU/trade_list_event.obj' 'GTMENU/trade_list_create.obj' 'GTMENU/trade_garage_car.obj' 'GTMENU/trade_garage_price.obj' 'GTMENU/trade_choice_boxes.obj' 'GTMENU/trade_options.obj' 'GTMENU/trade_loading.obj' 'GTMENU/trade_page.obj' 'GTMENU/trade_check.obj' 'GTMENU/trade_any_btn.obj' 'GTMENU/trade_adjust_stub_west.obj' 'GTMENU/trade_move_choice.obj' 'GTMENU/trade_state.obj' 'GTMENU/trade_set_page.obj' 'GTMENU/trade_event.obj' 'GTMENU/part_weight_stage.obj' 'GTMENU/part_install.obj' 'GTMENU/part_name.obj' 'GTMENU/gtmenu_bss_mid.obj' 'GTMENU/part_price.obj' 'GTMENU/parts_mark_owned.obj' 'GTMENU/page_table_lookup.obj' 'GTMENU/carinfo_overlay.obj' 'GTMENU/carinfo_close.obj' 'GTMENU/carinfo_command.obj' 'GTMENU/carinfo_event.obj' 'GTMENU/carinfo_viewport.obj' 'GTMENU/carinfo_more.obj' 'GTMENU/carinfo_open_offer.obj' 'GTMENU/carinfo_buy.obj' 'GTMENU/carinfo_select_car.obj' 'GTMENU/get_menu_work_buf_west.obj' 'GTMENU/dealer_list_prepare.obj' 'GTMENU/list_menu_draw_west.obj' 'GTMENU/garage_catalog_prepare.obj' 'GTMENU/list_garage_create.obj' 'GTMENU/menu_img_open.obj' 'GTMENU/menu_img_load.obj' 'GTMENU/gtmenu_init.obj' 'GTMENU/submit_frame.obj' 'GTMENU/main_loop.obj' 'GTMENU/page_init.obj' 'GTMENU/page_layout_free.obj' 'GTMENU/page_hit_rects.obj' 'GTMENU/page_hit_invalidate.obj' 'GTMENU/press_button.obj' 'GTMENU/pal_letterbox.obj' 'GTMENU/page_widget_alloc.obj' 'GTMENU/page_widgets.obj' 'GTMENU/page_widgets_trade.obj' 'GTMENU/page_widgets_free.obj' 'GTMENU/page_widgets_count.obj' 'GTMENU/page_widgets_hit.obj' 'GTMENU/page_widget_active.obj' 'GTMENU/page_widget_check.obj' 'GTMENU/page_widget_rect_count.obj' 'GTMENU/load_files.obj' 'GTMENU/menu_resources.obj' 'GTMENU/ui_pulse_wave.obj' 'GTMENU/draw_text_in_box.obj' 'GTMENU/draw_text_centered_west.obj' 'GTMENU/choice_pair.obj' 'GTMENU/vs_card_error.obj' 'GTMENU/draw_start_choice_west.obj' 'GTMENU/transmission_choice.obj' 'GTMENU/vs_draw_garage.obj' 'GTMENU/vs_draw_player.obj' 'GTMENU/vs_screen_update.obj' 'GTMENU/vs_player_input.obj' 'GTMENU/vs_screen_handle_pad.obj' 'GTMENU/vs_select.obj' 'GTMENU/vs_screen_frame_us.obj' 'GTMENU/vs_course_event.obj' 'GTMENU/vs_screen.obj' 'GTMENU/vs_screen_free.obj' 'GTMENU/vs_course_open.obj' 'GTMENU/vs_start.obj' 'GTMENU/vs_screen_close.obj' 'GTMENU/vs_screen_enter_us.obj' 'GTMENU/vs_screen_enter.obj' 'GTMENU/alloc_scroll_list_us.obj' 'GTMENU/scroll_list_deactivate.obj' 'GTMENU/scroll_list_draw_car_row.obj' 'GTMENU/scroll_list_draw_part_row.obj' 'GTMENU/scroll_list_draw.obj' 'GTMENU/scroll_list_event.obj' 'GTMENU/scroll_list_get_slot.obj' 'GTMENU/menu_font_emit_tpage.obj' 'GTMENU/menu_font_draw_char.obj' 'GTMENU/menu_font_draw_amount_char.obj' 'GTMENU/menu_font_set_prim_code.obj' 'GTMENU/menu_font_set_color.obj' 'GTMENU/menu_font_line_height.obj' 'GTMENU/menu_font_amount_width.obj' 'GTMENU/menu_font_char_advance_us.obj' 'GTMENU/menu_font_measure_text.obj' 'GTMENU/find_char_code.obj' 'GTMENU/font_add_tpage.obj' 'GTMENU/menu_font_draw_text.obj' 'GTMENU/menu_font_draw_simple.obj' 'GTMENU/load_menu_fonts.obj' 'GTMENU/font_print_amount.obj' 'GTMENU/vram_copy_interlaced_field.obj' 'GTMENU/insert_commas.obj' 'GTMENU/reset_save_load_slot_west.obj' 'GTMENU/darken_box.obj' 'GTMENU/pulse_box.obj' 'GTMENU/draw_menu_page.obj' 'GTMENU/submit_front_ot.obj' 'GTMENU/mc_request_init.obj' 'GTMENU/save_checksum_ok.obj' 'GTMENU/upload_kanji_vram.obj' 'GTMENU/flush_menu_frames.obj' 'GTMENU/load_menu_page.obj' 'GTMENU/save_load_idle_stub_west.obj' 'GTMENU/create_parts_scroll_list.obj' 'GTMENU/dealer_list_draw.obj' 'GTMENU/toggle_racing_mod_color.obj' 'GTMENU/get_selected_car_color_west.obj' 'GTMENU/setup_racing_mod_preview.obj' 'GTMENU/set_selected_shop_part.obj' 'GTMENU/buy_part.obj' 'GTMENU/put_on_part.obj' 'GTMENU/unfitted_power.obj' 'GTMENU/buy_confirm.obj' 'GTMENU/prepare_shop_part_preview.obj' 'GTMENU/get_power_before_part.obj' 'GTMENU/power_after_part_west.obj' 'GTMENU/compute_car_spec_summary.obj' 'GTMENU/is_special_race_car.obj' 'GTMENU/alloc_primary_ot_buffers.obj' 'GTMENU/init_menu_ot_pools.obj' 'GTMENU/free_menu_ot_pools.obj' 'GTMENU/get_front_ot.obj' 'GTMENU/load_car.obj' 'GTMENU/load_car_preview_env_tim.obj' 'GTMENU/car_preview_set_viewport.obj' 'GTMENU/car_preview_draw.obj' 'GTMENU/car_preview_current_car.obj' 'GTMENU/car_spec_close.obj' 'GTMENU/rotor_count.obj' 'GTMENU/car_spec_draw_fitted_parts.obj' 'GTMENU/car_spec_draw_specs.obj' 'GTMENU/car_spec_draw.obj' 'GTMENU/car_spec_event.obj' 'GTMENU/car_spec.obj' 'GTMENU/unit_convert_west.obj' 'GTMENU/car_logo_reset.obj' 'GTMENU/load_car_logo_us.obj' 'GTMENU/logo_draw_us.obj' 'GTMENU/menu_default_event.obj' 'GTMENU/carinfo_more_close.obj' 'GTMENU/carinfo_more_command.obj' 'GTMENU/carinfo_more_draw_us.obj' 'GTMENU/carinfo_more_event.obj' 'GTMENU/carinfo_more_open_west.obj' 'GTMENU/confirm_close.obj' 'GTMENU/confirm_draw.obj' 'GTMENU/confirm_event.obj' 'GTMENU/confirm_open.obj' 'GTMENU/special_car_command.obj' 'GTMENU/champ_requirement_met.obj' 'GTMENU/check_special_event_entry.obj' 'GTMENU/open_machine_test_notice.obj' 'GTMENU/check_nationality_event_entry.obj' 'GTMENU/dispatch_race_command.obj' 'GTMENU/on_menu_page_enter.obj' 'GTMENU/dispatch_menu_command.obj' 'GTMENU/pulse_box_reset.obj' 'GTMENU/draw_event_trophies.obj' 'GTMENU/credit_balance.obj' 'GTMENU/current_car_name.obj' 'GTMENU/draw_game_day_us.obj' 'GTMENU/license_results.obj' 'GTMENU/page_pulse.obj' 'GTMENU/hifi_overlay.obj' 'GTMENU/resource_name_index.obj' 'GTMENU/resource_name_lookup.obj' 'GTMENU/init_menu_display.obj' 'GTMENU/input_init.obj' 'GTMENU/cursor_history_set.obj' 'GTMENU/cursor_history_find.obj' 'GTMENU/cursor_history_clear.obj' 'GTMENU/open_menu_entry_page.obj' 'GTMENU/init_kanji_vram_cache.obj' 'GTMENU/get_kanji_vram_cache.obj' 'GTMENU/menu_frame_step.obj' 'GTMENU/free_page_nodes.obj' 'GTMENU/free_page_anchors.obj' 'GTMENU/init_cursor_rect_list.obj' 'GTMENU/set_cursor_rect_list.obj' 'GTMENU/get_default_cursor_rect_list.obj' 'GTMENU/pad_buttons_to_dir9.obj' 'GTMENU/snap_cursor_to_rect.obj' 'GTMENU/set_cursor_hit_pos_us.obj' 'GTMENU/move_cursor_pos.obj' 'GTMENU/save_cursor_rect_pos.obj' 'GTMENU/load_cursor_rect_pos.obj' 'GTMENU/count_link_areas.obj' 'GTMENU/circle_to_bounding_rect.obj' 'GTMENU/point_in_rect.obj' 'GTMENU/init_menu_config.obj' 'GTMENU/load_menu_resource_by_name.obj' 'GTMENU/load_menu_resource_by_id.obj' 'GTMENU/init_menu_resource_archive.obj' 'GTMENU/menu_icons.obj' 'GTMENU/pulse_sprite.obj' 'GTMENU/get_pad_state.obj' 'GTMENU/set_pad2_enabled.obj' 'GTMENU/menu_dispatch_frame.obj' 'GTMENU/set_game_mode.obj' 'GTMENU/add_draw_area.obj' 'GTMENU/selection_bar.obj' 'GTMENU/back_page.obj' 'GTMENU/gtmenu_fonts.obj' 'GTMENU/draw_page_nodes.obj' 'GTMENU/page_layout.obj' 'GTMENU/background_tim.obj' 'GTMENU/set_background_state.obj' 'GTMENU/load_archive_image.obj' 'GTMENU/load_background_image.obj' 'GTMENU/load_and_draw_background_tim.obj' 'GTMENU/load_background_image_eu.obj' 'GTMENU/draw_background_tiles.obj' 'GTMENU/free_link_area_groups.obj' 'GTMENU/alloc_page_node_list.obj' 'GTMENU/parse_tag_anchor.obj' 'GTMENU/parse_tag_area.obj' 'GTMENU/parse_tag_basefont.obj' 'GTMENU/parse_tag_body.obj' 'GTMENU/parse_tag_br.obj' 'GTMENU/parse_tag_caption.obj' 'GTMENU/parse_tag_div.obj' 'GTMENU/parse_tag_hr.obj' 'GTMENU/parse_tag_list_item.obj' 'GTMENU/parse_tag_table.obj' 'GTMENU/parse_tag_td.obj' 'GTMENU/parse_tag_th.obj' 'GTMENU/parse_tag_tr.obj' 'GTMENU/parse_tag_list_types.obj' 'GTMENU/append_page_text.obj' 'GTMENU/append_page_tag_node.obj' 'GTMENU/append_page_node.obj' 'GTMENU/set_cursor_visibility.obj' 'GTMENU/reset_cursor_timer.obj' 'GTMENU/title_timeout.obj' 'GTMENU/used_sell_close.obj' 'GTMENU/carwash_draw.obj' 'GTMENU/get_save_load_flag_west.obj' 'GTMENU/carwash_open.obj' 'GTMENU/draw_kanji_text_west.obj' 'GTMENU/save_load_draw_choice.obj' 'GTMENU/save_load_darken_choices.obj' 'GTMENU/save_load_draw_footer_us.obj' 'GTMENU/save_load_draw_page_west.obj' 'GTMENU/save_load_draw.obj' 'GTMENU/save_load_state_machine.obj' 'GTMENU/save_load_event.obj' 'GTMENU/save_load_open.obj' 'GTMENU/save_load_return_to_menu_us.obj' 'GTMENU/save_load_return_to_menu.obj' 'GTMENU/race_info_close.obj' 'GTMENU/race_info_draw.obj' 'GTMENU/race_info_event.obj' 'GTMENU/race_info_open.obj' 'GTMENU/free_page_node.obj' 'GTMENU/send_pad_event.obj' 'GTMENU/hit_test_cursor.obj' 'GTMENU/draw_cursor.obj' 'GTMENU/store_cursor_pos.obj' 'GTMENU/draw_page_text.obj' 'GTMENU/draw_page_image.obj' 'GTMENU/begin_page_anchor.obj' 'GTMENU/draw_page_table.obj' 'GTMENU/page_box_draw.obj' 'GTMENU/apply_page_tag.obj' 'GTMENU/link_area_free.obj' 'GTMENU/append_page_anchor.obj' 'GTMENU/read_s16.obj' 'GTMENU/link_area_add.obj' 'GTMENU/read_u24.obj' 'GTMENU/page_bg_image.obj' 'GTMENU/page_bg_color.obj' 'GTMENU/page_image.obj' 'GTMENU/page_break.obj' 'GTMENU/page_table.obj' 'GTMENU/page_cell_read.obj' 'GTMENU/link_area_group.obj' 'GTMENU/read_length.obj' 'GTMENU/page_node.obj' 'GTMENU/page_link_hit_test.obj' 'GTMENU/cursor_save_bg.obj' 'GTMENU/text_align.obj' 'GTMENU/page_align_x.obj' 'GTMENU/draw_outlined_glyph.obj' 'GTMENU/image_wrap.obj' 'GTMENU/draw_link_underline.obj' 'GTMENU/add_page_link_rect.obj' 'GTMENU/count_page_link_rects.obj' 'GTMENU/load_mdec_image.obj' 'GTMENU/find_link_area_group.obj' 'GTMENU/draw_page_rect.obj' 'GTMENU/load_page_tim_tex.obj' 'GTMENU/draw_page_tim_image.obj' 'GTMENU/draw_page_cached_image.obj' 'GTMENU/measure_page_table.obj' 'GTMENU/draw_page_table_borders.obj' 'GTMENU/link_area_append_node.obj' 'GTMENU/image_ext_flags.obj' 'GTMENU/append_link_area_group.obj' 'GTMENU/rect_contains_point.obj' 'GTMENU/link_area.obj' 'GTMENU/draw_cached_glyph.obj' 'GTMENU/alloc_page_link_rect.obj' 'GTMENU/append_page_link_rect.obj' 'GTMENU/measure_text_nodes.obj' 'GTMENU/measure_text_span.obj' 'GTMENU/measure_text_control.obj' 'GTMENU/build_transmission_spec.obj' 'GTMENU/build_gear_chart.obj' 'GTMENU/compute_car_gear_chart.obj' 'GTMENU/eval_engine_curve.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMENU/eval_turbo_boost_clamped.obj' 'GTMENU/init_turbo_boost_curve.obj' 'GTMENU/compute_dyno_curve.obj' 'GTMENU/compute_car_max_power.obj' 'GTMENU/gtmenu_sound_data.obj' 'GTMENU/spu_driver_init.obj' 'GTMENU/spu_voice_update.obj' 'GTMENU/gtmenu_seq_note_on.obj' 'GTMENU/gtmenu_seq_set_master_vol.obj' 'GTMENU/gtmenu_seq_driver_init.obj' 'GTMENU/spu_set_reverb_preset.obj' 'GTMENU/spu_set_reverb_enable.obj' 'GTMENU/spu_set_reverb_vol.obj' 'GTMENU/spu_driver_quit.obj' 'GTMENU/inst_bank_relocate.obj' 'GTMENU/spu_dma_upload.obj' 'GTMENU/seq_bank_relocate.obj' 'GTMENU/gtmenu_seq_control.obj' 'GTMENU/seq_stop.obj' 'GTMENU/spu_pan_volume.obj' 'GTMENU/spu_note_to_pitch.obj' 'GTMENU/gtmenu_voice_play.obj' 'GTMENU/gtmenu_voice_key_off.obj' 'GTMENU/gtmenu_voice_release.obj' 'GTMENU/gtmenu_voice_set_pitch.obj' 'GTMENU/gtmenu_voice_set_volume.obj' 'GTMENU/spu_silence.obj' 'GTMENU/gtmenu_voice_alloc.obj' 'GTMENU/gtmenu_voice_start.obj' 'GTMENU/gtmenu_sound_rdata.obj' 'GTMENU/cd_dir_read.obj' 'GTMENU/cd_dir_cache.obj' 'GTMENU/cd_dir_find_entry.obj' 'GTMENU/cd_set_mode_flag.obj' 'GTMENU/load_system_dat.obj' 'GTMENU/gtmenu_spu_state_load.obj' 'GTMENU/cd_load_file_retry.obj' 'GTMENU/gtmenu_spu_state_save.obj' 'GTMENU/exec_overlay_stub.obj' 'GTMENU/upload_tim_default.obj' 'GTMENU/draw_end_screen_strips.obj' 'GTMENU/end_screen_draw.obj' 'GTMENU/end_screen.obj' 'GTMENU/handoff_state_and_reboot.obj' 'GTMENU/cd_open_archive_header.obj' 'GTMENU/cd_load_archive_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTMENU/find_carcode_index.obj' 'GTMENU/find_car_db_entry.obj' 'GTMENU/lookup_car_db_entry.obj' 'GTMENU/load_carinf_db.obj' 'GTMENU/copy_car_spec.obj' 'GTMENU/apply_part_commands.obj' 'GTMENU/build_tuned_car_spec.obj' 'GTMENU/part_settings_2.obj' 'GTMENU/table_row.obj' 'GTMENU/part_row_matches_id.obj' 'GTMENU/car_part_slot_ptr.obj' 'GTMENU/draw_filled_rect.obj' 'GTMENU/emit_draw_area_prim.obj' 'GTMENU/string_table_nth.obj' 'GTMENU/init_string_table_ptrs.obj' 'GTMENU/get_car_color_count.obj' 'GTMENU/find_car_color_by_key.obj' 'GTMENU/get_car_color_name.obj' 'GTMENU/upload_tim_image.obj' 'GTMENU/glyph_cache_flush.obj' 'GTMENU/disp_draw_ot.obj' 'GTMENU/disp_swap_buffers.obj' 'GTMENU/draw_rect_outline.obj' 'GTMENU/draw_line_f2.obj' 'GTMENU/measure_kerned_string.obj' 'GTMENU/load_packed_tpage_tex.obj' 'GTMENU/emit_tpage_prim.obj' 'GTMENU/disp_reset_ot.obj' 'GTMENU/gtmenu_ot_init.obj' 'GTMENU/prim_buf_init.obj' 'GTMENU/gtmenu_ot_insert.obj' 'GTMENU/gtmenu_ot_remove.obj' 'GTMENU/car_file_set_base.obj' 'GTMENU/gtmenu_sincos.obj' 'GTMENU/load_car_slots.obj' 'GTMENU/car_file_path.obj' 'GTMENU/camera_build_frustum.obj' 'GTMENU/transform_init.obj' 'GTMENU/rotation_from_yxz.obj' 'GTMENU/rotate_vector_long.obj' 'GTMENU/camera_build_view_rotation.obj' 'GTMENU/set_camera.obj' 'GTMENU/draw_car_3d.obj' 'GTOS/car_shadow_render.obj' 'GTMENU/gte_load_rot_mat_neg_y.obj' 'GTMENU/emit_sprt_prim.obj' 'GTMENU/format_lap_time_us.obj' 'GTMENU/disp_set_video_mode.obj' 'GTMENU/disp_reset_and_apply.obj' 'GTMENU/glyph_cache_init.obj' 'GTMENU/glyph_cache_set_rect.obj' 'GTMENU/disp_begin_frame.obj' 'GTMENU/decompress_archive_entry.obj' 'GTMENU/upload_tim_block.obj' 'GTMENU/jis_to_sjis.obj' 'GTMENU/draw_glyph_16_us.obj' 'GTMENU/pslz_decompress.obj' 'GTMENU/gtmenu_save_icon.obj' 'GTMENU/mdec_vlc_decode.obj' 'GTMENU/draw_convex_poly_f.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_expand_1bpp_4bpp.obj' 'GTMENU/cd_set_idle_callbacks.obj' 'GTMENU/cd_pause_stream.obj' 'GTMENU/cd_seek_current_sector.obj' 'GTMENU/cd_read_async.obj' 'GTMENU/skip_byte_records.obj' 'GTMENU/cd_load.obj' 'GTMENU/cd_load_retry_hook.obj' 'GTMENU/disp_set_vsync_mode.obj' 'GTMENU/disp_set_vsync_mode_eu.obj' 'GTMENU/disp_set_clear_color.obj' 'GTMENU/loop_idle_hook_west.obj' 'GTMENU/loop_vsync_trampoline.obj' 'GTMENU/run_display_loop.obj' 'GTMENU/cd_search_file.obj' 'GTMENU/cd_read_sectors_sync.obj' 'GTMENU/cd_read_lz_stream.obj' 'GTMENU/get_carcode_count.obj' 'GTMENU/get_carcode_entry.obj' 'GTMENU/get_carinf_filename.obj' 'GTMENU/init_carinf_subtable.obj' 'GTMENU/gtmenu_ot_draw.obj' 'GTMENU/disp_wait_vsync.obj' 'GTMENU/disp_apply_envs.obj' 'GTMENU/gtmenu_ot_reset.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMENU/car_file_load_entry.obj' 'GTMENU/car_model_mesh.obj' 'GTMENU/camera_frustum.obj' 'GTMENU/matrix_to_euler_yxz.obj' 'GTMENU/gtmenu_matrix_transpose.obj' 'GTMENU/gtmenu_matrix_mul.obj' 'GTMENU/render_ctx_set_camera.obj' 'GTMENU/select_model_lod.obj' 'GTMENU/gte_set_rot_mat_neg_y.obj' 'GTMENU/gtmenu_matrix_scale.obj' 'GTMENU/matrix_shift_left.obj' 'GTMENU/matrix_shift_right.obj' 'GTMENU/gtmenu_set_mv_matrix_neg_y.obj' 'GTMENU/gte_load_light_matrices.obj' 'GTMENU/frustum_test_bbox.obj' 'GTMENU/gte_rotate_svector.obj' 'GTMENU/matrix_negate_y_row.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMENU/wheel_build_matrix.obj' 'GTMENU/gtmenu_meshes.obj' 'GTMENU/draw_car_wheel.obj' 'GTMENU/gtmenu_video_modes.obj' 'GTMENU/clip_and_light_poly.obj' 'GTMENU/prim_buf_select_disp.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMENU/gtmenu_mesh_hdr.obj' 'GTMENU/gtmenu_huff.obj' 'GTMENU/cd_idle_sync_cb.obj' 'GTMENU/cd_on_lid_open.obj' 'GTMENU/cd_toc_check.obj' 'GTMENU/cd_is_idle.obj' 'GTMENU/cd_wait_read_done.obj' 'GTMENU/gtmenu_ot_last_tag.obj' 'GTMENU/disp_put_disp_env.obj' 'GTMENU/model_square_lod_dists.obj' 'GTMENU/model_relocate_wheel_data.obj' 'GTMENU/camera_build_horiz_planes.obj' 'GTMENU/fixed_asin.obj' 'GTMENU/fixed_atan2.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMENU/gtmenu_math_tables.obj' 'GTMENU/prim_buf_switch.obj' 'GTMENU/bcd_to_uint.obj' 'GTMENU/uint_to_bcd.obj' 'GTMENU/cd_send_cmd_async.obj' 'GTMENU/vec2_normalize_q12.obj' 'GTMENU/pad_hw_init.obj' 'GTMENU/vsync_mgr_init.obj' 'GTMENU/mc_sw_ioe_cb.obj' 'GTMENU/mc_events.obj' 'GTMENU/pad_port_is_idle.obj' 'GTMENU/pad_hw_shutdown.obj' 'GTMENU/vsync_mgr_shutdown.obj' 'GTMENU/compute_state_checksum.obj' 'GTMENU/mc_driver.obj' 'GTMENU/pad_poll_all.obj' 'GTMENU/mc_create_save_file.obj' 'GTMENU/reset_pad_state.obj' 'GTMENU/mouse_state_init.obj' 'GTMENU/pad_get_raw_buf.obj' 'GTMENU/pad_update_buttons.obj' 'GTMENU/mc_format_slot.obj' 'common/spu_set_transfer_mode.obj' 'GTMENU/spu_set_transfer_addr.obj' 'GTMENU/vsync_cb_dispatch.obj' 'GTMENU/vsync_cb_unregister.obj' 'GTMENU/open_and_enable_event.obj' 'GTMENU/mc_slot_to_channel.obj' 'common/mc_decode_event_status.obj' 'GTMENU/pad_poll_actuator.obj' 'GTMENU/pad_scan_ports.obj' 'GTMENU/pad_clear_edges.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtmenu.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'common/heap_free.obj' 'common/heap_alloc.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMENU/gtmenu_realloc.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_strcpy.obj' 'GTMENU/gtmenu_strcasecmp.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'GTMAIN/crt_atoi.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_merge_next.obj' 'common/heap_split_block.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/str_skip_token.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMENU/gtmenu_crt_buf.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTMENU/gtmenu_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMAIN_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMAIN/gtmain_bss.obj' 'GTMAIN/course_block_draw.obj' 'GTMAIN/course_block_draw_clipped.obj' 'GTMAIN/scene_mesh_draw.obj' 'GTMAIN/scene_mesh_draw_clipped.obj' 'GTMAIN/gtmain_entry_us.obj' 'GTMAIN/gtmain_audio_tick.obj' 'GTMAIN/init.obj' 'GTMAIN/gtmain_shutdown.obj' 'GTMAIN/gtmain_exec_next.obj' 'GTMAIN/sky_draw_mesh.obj' 'GTMAIN/sky_draw.obj' 'GTMAIN/sky_file_west.obj' 'GTMAIN/sky_flat_textures.obj' 'GTMAIN/sky_load_west.obj' 'GTMAIN/camera_cycle_car.obj' 'GTMAIN/rotation_from_direction.obj' 'GTMAIN/course_camera.obj' 'GTMAIN/camera_distance.obj' 'GTMAIN/camera_path_linear.obj' 'GTMAIN/camera_path_spline.obj' 'GTMAIN/camera_path_sample.obj' 'GTMAIN/fixed_camera.obj' 'GTMAIN/preset_camera.obj' 'GTMAIN/zoom_camera.obj' 'GTMAIN/camera_chase_intro.obj' 'GTMAIN/camera_countdown.obj' 'GTMAIN/camera_projection.obj' 'GTMAIN/car_view.obj' 'GTMAIN/race_camera.obj' 'GTMAIN/split_mode.obj' 'GTMAIN/camera_leading_view.obj' 'GTMAIN/camera_mode.obj' 'GTMAIN/car_camera_visibility.obj' 'GTMAIN/camera_queries.obj' 'GTMAIN/car_spec_lookup.obj' 'GTMAIN/car_model_id_resolve.obj' 'GTMAIN/garage_player_car_load.obj' 'GTMAIN/player_car_record_load.obj' 'GTMAIN/player_car_record_save.obj' 'GTMAIN/opponent_car_specs.obj' 'GTMAIN/player_reset.obj' 'GTMAIN/garage_add_car.obj' 'GTMAIN/opponent_lineup_clear.obj' 'GTMAIN/car_group_find.obj' 'GTMAIN/ptr_list_length.obj' 'GTMAIN/car_color_group.obj' 'GTMAIN/opponent_car_pick.obj' 'GTMAIN/opponent_lineup_gen.obj' 'GTMAIN/qualifying_times_gen.obj' 'GTMAIN/car_loader_tables.obj' 'GTMAIN/race_param_index.obj' 'GTMAIN/race_params_load.obj' 'GTMAIN/opponent_grid_shift.obj' 'GTMAIN/player_race_entry.obj' 'GTMAIN/ghost_race_entry.obj' 'GTMAIN/opponent_race_entries.obj' 'GTMAIN/car_setup.obj' 'GTMAIN/car_front_overhang.obj' 'GTMAIN/car_half_extents.obj' 'GTMAIN/car_grid_place.obj' 'GTMAIN/race_state_init.obj' 'GTMAIN/player_transmission_set.obj' 'GTMAIN/input_recording_finish.obj' 'GTMAIN/race_session_finalize.obj' 'GTMAIN/championship_points_log.obj' 'GTMAIN/championship_points_clear.obj' 'GTMAIN/championship_points_load.obj' 'GTMAIN/player_rank_promote.obj' 'GTMAIN/championship_grid_reorder.obj' 'GTMAIN/car_vibration.obj' 'GTMAIN/car_controls_decode.obj' 'GTMAIN/car_pose_convert.obj' 'GTMAIN/car_render_pose.obj' 'GTMAIN/race_cars_update.obj' 'GTMAIN/course_surface_probe.obj' 'GTMAIN/race_standings_sort.obj' 'GTMAIN/race_standings_draw.obj' 'GTMAIN/championship_standings_draw.obj' 'GTMAIN/car_camera_sort.obj' 'GTMAIN/car_render_lighting.obj' 'GTMAIN/car_model_draw.obj' 'GTMAIN/race_cars_draw.obj' 'GTMAIN/mirror_cars_draw.obj' 'GTMAIN/car_rank_find.obj' 'GTMAIN/ghost_replay_validate.obj' 'GTMAIN/ghost_replay_update.obj' 'GTMAIN/course_car_lighting.obj' 'GTMAIN/replay_car_count_west.obj' 'GTMAIN/race_car_models_load.obj' 'GTMAIN/trophy_models_load.obj' 'GTMAIN/championship_theme.obj' 'GTMAIN/gt_event_record.obj' 'GTMAIN/championship_opponents.obj' 'GTMAIN/gt_event_records_load.obj' 'GTMAIN/race_record.obj' 'GTMAIN/race_credits_award.obj' 'GTMAIN/race_prize_award.obj' 'GTMAIN/championship_finish.obj' 'GTMAIN/championship_finish_update.obj' 'GTMAIN/speed_test_draw.obj' 'GTMAIN/free_run_records_load.obj' 'GTMAIN/speed_test_title.obj' 'GTMAIN/speed_test_record.obj' 'GTMAIN/grid_sector.obj' 'GTMAIN/course_grid_pos.obj' 'GTMAIN/course_grid_origin.obj' 'GTMAIN/sector_origin.obj' 'GTMAIN/find_course_sector.obj' 'GTMAIN/course_sector.obj' 'GTMAIN/sector_normal.obj' 'GTMAIN/wall_probe.obj' 'GTMAIN/course_distance.obj' 'GTMAIN/course_walls_intersect.obj' 'GTMAIN/camera_event_find.obj' 'GTMAIN/course_header_fixup.obj' 'GTMAIN/course_wall_edges_skip.obj' 'GTMAIN/course_surface_grid_fixup.obj' 'GTMAIN/course_vis_list_skip.obj' 'GTMAIN/course_blocks_fixup.obj' 'GTMAIN/course_camera_path_skip.obj' 'GTMAIN/course_camera_events_fixup.obj' 'GTMAIN/course_data.obj' 'GTMAIN/course_fog_lut.obj' 'GTMAIN/loaded_course_reset.obj' 'GTMAIN/gtmain_class_records_jp.obj' 'GTMAIN/course_load.obj' 'GTMAIN/gtmain_crs_dbg_rdata.obj' 'GTMAIN/surface_polygon_find.obj' 'GTMAIN/course_blocks_draw.obj' 'GTMAIN/course_surface_query.obj' 'GTMAIN/arcade_opponents.obj' 'GTMAIN/load_arcade_records.obj' 'GTMAIN/arcade_race_result.obj' 'GTMAIN/arcade_finish_west.obj' 'GTMAIN/arcade_finish_update.obj' 'GTMAIN/load_time_attack_records.obj' 'GTMAIN/time_attack_result.obj' 'GTMAIN/time_attack_finish_west.obj' 'GTMAIN/time_attack_finish_update.obj' 'GTMAIN/clear_battle_times.obj' 'GTMAIN/battle_result.obj' 'GTMAIN/battle_finish_west.obj' 'GTMAIN/battle_finish_update.obj' 'GTMAIN/arcade_car_count.obj' 'GTMAIN/course_billboards_draw.obj' 'GTMAIN/draw_course_light_flares.obj' 'GTMAIN/course_block_matrix.obj' 'GTMAIN/course_block_lod_draw.obj' 'GTMAIN/font_page_load_west.obj' 'GTMAIN/session_state_init.obj' 'GTMAIN/session_init.obj' 'GTMAIN/race_assets_reset.obj' 'GTMAIN/race_and_replay_west.obj' 'GTMAIN/course_2p_select.obj' 'GTMAIN/string_list_index.obj' 'GTMAIN/course_indices.obj' 'GTMAIN/arcade_session.obj' 'GTMAIN/car_dirt_level.obj' 'GTMAIN/championship_session.obj' 'GTMAIN/gtmain_course_keys_west.obj' 'GTMAIN/gt_mode_session.obj' 'GTMAIN/replay_session.obj' 'GTMAIN/session.obj' 'GTMAIN/loading_banner_draw.obj' 'GTMAIN/apply_volume_west.obj' 'GTMAIN/player_pad_axes_reset.obj' 'GTMAIN/player_pad_clear.obj' 'GTMAIN/player_pads.obj' 'GTMAIN/player_pad_map.obj' 'GTMAIN/player_pad_poll.obj' 'GTMAIN/player_pads_update.obj' 'GTMAIN/description_text.obj' 'GTMAIN/description_panel.obj' 'GTMAIN/description_shade.obj' 'GTMAIN/license_examination_draw.obj' 'GTMAIN/license_header_bars.obj' 'GTMAIN/license_scroll_limit_west.obj' 'GTMAIN/license_cursor_colour.obj' 'GTMAIN/gtmain_license_tests_west.obj' 'GTMAIN/license_screen_confirm.obj' 'GTMAIN/license_banner_us.obj' 'GTMAIN/license_screen_init_west.obj' 'GTMAIN/license_briefing_begin.obj' 'GTMAIN/license_description.obj' 'GTMAIN/license_result_draw.obj' 'GTMAIN/license_test_hud.obj' 'GTMAIN/license_group_info.obj' 'GTMAIN/license_completion_masks.obj' 'GTMAIN/license_passed.obj' 'GTMAIN/license_names.obj' 'GTMAIN/license_title.obj' 'GTMAIN/license_setup.obj' 'GTMAIN/license_record.obj' 'GTMAIN/blank_display.obj' 'GTMAIN/race_buffers.obj' 'GTMAIN/race_display.obj' 'GTMAIN/xa_track_restart.obj' 'GTMAIN/play_xa_track.obj' 'GTMAIN/pad_vibration_stop.obj' 'GTMAIN/race_stage_load_west.obj' 'GTMAIN/replay_header_init.obj' 'GTMAIN/replay_times_commit.obj' 'GTMAIN/race_finish.obj' 'GTMAIN/split_screen_begin.obj' 'GTMAIN/race_frame_finish.obj' 'GTMAIN/rear_view_mirror_draw.obj' 'GTMAIN/race_frame_draw.obj' 'GTMAIN/race_loop.obj' 'GTMAIN/msg_dat.obj' 'GTMAIN/meter_point_rotate.obj' 'GTMAIN/tachometer_dial_draw.obj' 'GTMAIN/meter_gear.obj' 'GTMAIN/meter.obj' 'GTMAIN/tachometer.obj' 'GTMAIN/tim_pixels.obj' 'GTMAIN/hud_textured_quad.obj' 'GTMAIN/pause_menu_noop_west.obj' 'GTMAIN/wheel_icon_tim.obj' 'GTMAIN/tire_temperature_color.obj' 'GTMAIN/save_game_load.obj' 'GTMAIN/save_game_store.obj' 'GTMAIN/replay_block_size.obj' 'GTMAIN/replay_buffer_save.obj' 'GTMAIN/pad_connected.obj' 'GTMAIN/pause_menu_setup.obj' 'GTMAIN/pause_menu_init_eu.obj' 'GTMAIN/pause_menu_update.obj' 'GTMAIN/pause_menu_draw.obj' 'GTMAIN/car_buffer.obj' 'GTMAIN/input_stream_play.obj' 'GTMAIN/input_stream_record.obj' 'GTMAIN/input_stream_finish.obj' 'GTMAIN/total_time.obj' 'GTMAIN/lap_times.obj' 'GTMAIN/lap_time_append.obj' 'GTMAIN/current_lap_time.obj' 'GTMAIN/lap_time_list.obj' 'GTMAIN/distance_checkpoints_clear.obj' 'GTMAIN/gtmain_car_table.obj' 'GTMAIN/gtmain_selection.obj' 'GTMAIN/gtmain_race_tables.obj' 'GTMAIN/race_timers_update.obj' 'GTMAIN/lap_time_banner_draw.obj' 'GTMAIN/quad_words_copy.obj' 'GTMAIN/tim_image_skip_load.obj' 'GTMAIN/smoke_effect_noop_west.obj' 'GTMAIN/smoke_particles_clear.obj' 'GTMAIN/smoke_particles_update.obj' 'GTMAIN/smoke_particle_alloc.obj' 'GTMAIN/smoke_particles_draw.obj' 'GTMAIN/draw_billboard_polys.obj' 'GTMAIN/draw_object_light_flares.obj' 'GTMAIN/course_objects_draw.obj' 'GTMAIN/course_mesh_pool_relocate.obj' 'GTMAIN/course_data_skip_entries.obj' 'GTMAIN/center_text_entries.obj' 'GTMAIN/race_labels_west.obj' 'GTMAIN/race_result_headings.obj' 'GTMAIN/set_race_title_text.obj' 'GTMAIN/race_status_banner.obj' 'GTMAIN/race_position_us.obj' 'GTMAIN/lap_counter_draw.obj' 'GTMAIN/lap_record_banner.obj' 'GTMAIN/split_time_delta.obj' 'GTMAIN/replay_label_us.obj' 'GTMAIN/split_hud.obj' 'GTMAIN/race_message.obj' 'GTMAIN/course_map.obj' 'GTMAIN/race_hud_draw.obj' 'GTMAIN/replay_start_captions.obj' 'GTMAIN/mode_race_hud.obj' 'GTMAIN/start_countdown.obj' 'GTMAIN/championship_start_caption.obj' 'GTMAIN/race_title_countdown.obj' 'GTMAIN/result_banner.obj' 'GTMAIN/result_banner_eu.obj' 'GTMAIN/choice_box_blink.obj' 'GTMAIN/gtmain_menu_panel.obj' 'GTMAIN/gtmain_replay_panel_west.obj' 'GTMAIN/transmission_choice_update.obj' 'GTMAIN/tex_table_init.obj' 'GTMAIN/tex_table_find.obj' 'GTMAIN/tim_upload_clut.obj' 'GTMAIN/tim_upload_pixels.obj' 'GTMAIN/tex_table_load_tims.obj' 'GTMAIN/car_voice_update.obj' 'GTMAIN/play_sfx_pan_west.obj' 'GTMAIN/play_race_sfx.obj' 'GTMAIN/for_each_car.obj' 'GTMAIN/engine_reverb.obj' 'GTMAIN/car_engines.obj' 'GTMAIN/car_sound_stop.obj' 'GTMAIN/car_audio_update.obj' 'GTMAIN/all_car_audio_update.obj' 'GTMAIN/spu_enable_audio.obj' 'GTMAIN/load_race_sfx_bank.obj' 'GTMAIN/reset_engine_bank_cache.obj' 'GTMAIN/eng_bank_load.obj' 'GTMAIN/car_banks.obj' 'GTMAIN/result_start_music.obj' 'GTMAIN/text_slide_in_fast.obj' 'GTMAIN/result_animate.obj' 'GTMAIN/menu_layout_find.obj' 'GTMAIN/result_draw_names.obj' 'GTMAIN/result_update.obj' 'GTMAIN/result_screen.obj' 'GTMAIN/vs_result_update.obj' 'GTMAIN/vs_result_draw.obj' 'GTMAIN/vs_result_init.obj' 'GTMAIN/speed_test_result_update.obj' 'GTMAIN/speed_test_result_screen.obj' 'GTMAIN/name_entry.obj' 'GTMAIN/name_entry_draw_west.obj' 'GTMAIN/name_entry_init.obj' 'GTMAIN/400m_result.obj' 'GTMAIN/speed_test_time_result.obj' 'GTMAIN/max_speed_result.obj' 'GTMAIN/text_slide_in.obj' 'GTMAIN/format_credit_amount.obj' 'GTMAIN/prize_result_update.obj' 'GTMAIN/credit_amount.obj' 'GTMAIN/prize_result_draw_west.obj' 'GTMAIN/prize_and_champion_screens.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTMAIN/count_unlocked_bonus_tracks.obj' 'GTMAIN/arcade_tracks_cleared_normal.obj' 'GTMAIN/menu_call_callback.obj' 'GTMAIN/strip_arcade_course_prefix.obj' 'GTMAIN/menu_stack_push.obj' 'GTOS/menu_slide_start.obj' 'GTMAIN/menu_slide_transition.obj' 'GTMAIN/menu_system_update.obj' 'GTMAIN/draw_west_label_if_enabled.obj' 'GTMAIN/draw_mixed_kanji_string.obj' 'GTMAIN/west_label_width.obj' 'GTMAIN/kanji_enable.obj' 'GTMAIN/fixed_number_text_width.obj' 'GTMAIN/draw_fixed_number_text.obj' 'GTMAIN/spin_quick_menu_car.obj' 'GTMAIN/race_menu_names.obj' 'GTMAIN/quick_menu_update.obj' 'GTMAIN/quick_menu_draw.obj' 'GTMAIN/race_grid_update.obj' 'GTMAIN/backdrop.obj' 'GTMAIN/ranking_records.obj' 'GTMAIN/challenge_records_screen.obj' 'GTMAIN/record_time.obj' 'GTMAIN/course_times.obj' 'GTMAIN/time_records_draw.obj' 'GTMAIN/quick_menu_screens.obj' 'GTMAIN/quick_menu.obj' 'GTMAIN/race_hud_noop.obj' 'GTMAIN/tuning_screen_draw_noop_west.obj' 'GTMAIN/step_title_animation.obj' 'GTMAIN/draw_license_header.obj' 'GTMAIN/draw_sliding_title.obj' 'GTMAIN/draw_full_screen_image.obj' 'GTMAIN/license_result_update.obj' 'GTMAIN/license_menu_update.obj' 'GTMAIN/draw_license_test_badge_eu.obj' 'GTMAIN/license_menu_draw.obj' 'GTMAIN/gtmain_license_screens_jp.obj' 'GTMAIN/license_records_update.obj' 'GTMAIN/gtmain_west_license_records.obj' 'GTMAIN/pit_menu_assets.obj' 'GTMAIN/gtmain_west_pit_records.obj' 'GTMAIN/pit_menu.obj' 'GTMAIN/race_menu_root_update.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTMAIN/race_menu_loop_setup.obj' 'GTMAIN/race_menu_loop_setup_eu.obj' 'GTMAIN/menu_context_init.obj' 'GTMAIN/race_menu_run_loop_eu.obj' 'GTMAIN/draw_spaced_text.obj' 'GTMAIN/text_width_spaced.obj' 'GTMAIN/draw_text_fixed_pitch.obj' 'GTOS/format_power.obj' 'GTMAIN/time_has_hours.obj' 'GTMAIN/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTMAIN/draw_flat_triangle.obj' 'GTMAIN/scroll_menu_reset.obj' 'GTMAIN/scroll_menu_clamp_window.obj' 'GTMAIN/scroll_menu_set_selected.obj' 'GTMAIN/scroll_menu_sync_previous.obj' 'GTMAIN/scroll_menu_height.obj' 'GTMAIN/scroll_menu_input.obj' 'GTOS/scroll_menu_draw.obj' 'GTMAIN/draw_car_preview.obj' 'GTMAIN/keyboard_state_init.obj' 'GTMAIN/keyboard_set_text.obj' 'GTMAIN/keyboard_input.obj' 'GTMAIN/keyboard_text_field.obj' 'GTMAIN/keyboard_char_slots.obj' 'GTOS/keyboard_draw.obj' 'GTMAIN/gtmain_frontend_text.obj' 'GTMAIN/machine_get.obj' 'GTMAIN/render_menu_model.obj' 'GTMAIN/spin_object_init.obj' 'GTMAIN/relocate_prize_model_set.obj' 'GTOS/gtmain_car_display.obj' 'GTMAIN/mc_invoke_draw_callback.obj' 'GTMAIN/mc_text_style_west.obj' 'GTMAIN/mc_centered_notice.obj' 'GTMAIN/mc_two_line_notice.obj' 'GTMAIN/mc_clear_work_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTMAIN/mc_cancel_flag.obj' 'GTMAIN/mc_choice_input.obj' 'GTMAIN/mc_state_machine.obj' 'GTOS/gtmain_front_icons.obj' 'GTMAIN/gtmain_part_icons.obj' 'GTMAIN/mc_choice_transition.obj' 'GTOS/mc_screen.obj' 'GTMAIN/mc_set_file.obj' 'GTMAIN/mc_game_data_file.obj' 'GTMAIN/mc_file_prepare.obj' 'GTMAIN/draw_record_row.obj' 'GTMAIN/tab_bar_reset.obj' 'GTMAIN/draw_tab_bar_item.obj' 'GTOS/menu_list_draw.obj' 'GTMAIN/setup_invoke_handler.obj' 'GTMAIN/setup_value_to_level.obj' 'GTMAIN/setup_level_to_value.obj' 'GTMAIN/setup_suspension.obj' 'GTMAIN/setup_stabilizer_west.obj' 'GTMAIN/setup_brake.obj' 'GTMAIN/setup_part_dispatch.obj' 'GTMAIN/setting_load_spring_rate.obj' 'GTMAIN/setting_save_gear_ratios.obj' 'GTMAIN/tune_write_downforce.obj' 'GTMAIN/tune_setting_read.obj' 'GTMAIN/tune_pit_menu.obj' 'GTMAIN/tune_details_init_west.obj' 'GTMAIN/tune_file_input.obj' 'GTMAIN/tune_file_draw.obj' 'GTMAIN/tune_setup_page_us.obj' 'GTMAIN/tune_setup_input.obj' 'GTMAIN/tune_screen_draw.obj' 'GTMAIN/machine_status_init.obj' 'GTMAIN/tune_setup_page.obj' 'GTMAIN/tune_part_summary_input.obj' 'GTMAIN/tune_part_summary_draw.obj' 'GTMAIN/change_parts_init.obj' 'GTMAIN/tune_part_list_input.obj' 'GTMAIN/tire_compound_draw.obj' 'GTMAIN/tune_part_list_draw.obj' 'GTMAIN/tune_part_list_init.obj' 'GTMAIN/tune_setting_input.obj' 'GTMAIN/tune_setting_draw.obj' 'GTMAIN/tune_setting_init.obj' 'GTMAIN/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTMAIN/mc_setting_delete.obj' 'GTMAIN/mc_setting_save.obj' 'GTMAIN/mc_setting_slot_valid.obj' 'GTMAIN/mc_setting_load.obj' 'GTMAIN/mc_setting_set_edc.obj' 'GTMAIN/mc_setting_check_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTMAIN/mc_setting_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTMAIN/mc_setting_name_init.obj' 'GTMAIN/setting_name_draw.obj' 'GTMAIN/mc_setting_name_input.obj' 'GTMAIN/mc_replay_name_buf.obj' 'GTOS/load_replay.obj' 'GTOS/gtmain_replay_usage_bar_draw.obj' 'GTOS/gtmain_string_truncate_ellipsis.obj' 'GTMAIN/mc_replay_entry_draw.obj' 'GTMAIN/replay_list_build.obj' 'GTMAIN/replay_list_draw.obj' 'GTMAIN/replay_blocks_init.obj' 'GTMAIN/replay_blocks.obj' 'GTOS/replay_blocks_draw.obj' 'GTMAIN/mc_replay_list_input.obj' 'GTMAIN/mc_replay_name_init.obj' 'GTMAIN/mc_name_keyboard_draw.obj' 'GTMAIN/mc_replay_name_input.obj' 'GTMAIN/replay_edc.obj' 'GTMAIN/tuning_update.obj' 'GTMAIN/tuning_screen_draw_noop.obj' 'GTMAIN/tuning_init.obj' 'GTOS/part_mask.obj' 'GTMAIN/part_masks.obj' 'GTMAIN/gtmain_tune_data.obj' 'GTMAIN/parts_check.obj' 'GTOS/gtmain_tune_apply.obj' 'GTMAIN/tune_part_groups_refresh.obj' 'GTOS/tune_populate_part_slots.obj' 'GTMAIN/tune_icon_menu_reset.obj' 'GTMAIN/setup_row_gears_draw.obj' 'GTMAIN/chart_line_draw.obj' 'GTMAIN/gear_chart_draw.obj' 'GTMAIN/chart_curve_draw.obj' 'GTMAIN/dyno_peak_draw_us.obj' 'GTMAIN/dyno_chart_draw.obj' 'GTMAIN/dyno_bounds_update.obj' 'GTMAIN/setting_slider_reset.obj' 'GTMAIN/setting_slider_list_draw.obj' 'GTMAIN/replay_theater_menu.obj' 'GTMAIN/demo_replay_input.obj' 'GTMAIN/car_speed_limit.obj' 'GTMAIN/car_build_tire_curves.obj' 'GTMAIN/car_set_physics_mode.obj' 'GTMAIN/car_set_transmission_mode.obj' 'GTMAIN/gtmain_race_setup.obj' 'GTMAIN/car_physics_init.obj' 'GTMAIN/car_tires.obj' 'GTMAIN/car_wheels.obj' 'GTMAIN/car_place.obj' 'GTMAIN/car_reset_heading.obj' 'GTMAIN/car_reset.obj' 'GTMAIN/car_init.obj' 'GTMAIN/game_mode_settings.obj' 'GTMAIN/race_cars.obj' 'GTMAIN/tire_temperature_level.obj' 'GTMAIN/catchup_boost_level.obj' 'GTMAIN/speed_squared.obj' 'GTMAIN/drag.obj' 'GTMAIN/downforce.obj' 'GTMAIN/pedal_levels.obj' 'GTMAIN/car_set_ai_pedal_flags.obj' 'GTMAIN/update_car_physics.obj' 'GTMAIN/car_update_body_pose.obj' 'GTMAIN/update_car_body_poses.obj' 'GTMAIN/steer_scale_table.obj' 'GTMAIN/step_race_physics.obj' 'GTMAIN/pit_jack_lift_height.obj' 'GTMAIN/ai_lerp_by_speed.obj' 'GTMAIN/course_lines_init.obj' 'GTMAIN/course_line_pit_entry.obj' 'GTMAIN/course_line_pick.obj' 'GTMAIN/course_line_toward_1.obj' 'GTMAIN/course_line_follow.obj' 'GTMAIN/car_set_line.obj' 'GTMAIN/car_set_drive_mode.obj' 'GTMAIN/car_enter_finish_mode.obj' 'GTMAIN/car_enter_event_mode.obj' 'GTMAIN/car_toggle_finish_mode.obj' 'GTMAIN/car_mark_finished.obj' 'GTMAIN/car_update_pit_state.obj' 'GTMAIN/car_apply_abs.obj' 'GTMAIN/car_apply_tcs.obj' 'GTMAIN/car_start.obj' 'GTMAIN/ai_clamp_control.obj' 'GTMAIN/ai_sample_lookahead.obj' 'GTMAIN/ai_drive_race.obj' 'GTMAIN/race_ctrl.obj' 'GTMAIN/car_count_offtrack_wheels.obj' 'GTMAIN/car_corner_course_span.obj' 'GTMAIN/race_ctrl_abort.obj' 'GTMAIN/race_ctrl_finish.obj' 'GTMAIN/race_ctrl_check.obj' 'GTMAIN/car_lap_timing.obj' 'GTMAIN/car_update_progress.obj' 'GTMAIN/update_race_progress.obj' 'GTMAIN/race_clock_tick.obj' 'GTMAIN/race_clock_tick_eu.obj' 'GTMAIN/car_build_transmission.obj' 'GTMENU/build_gear_chart.obj' 'GTMAIN/car_calc_gear_chart.obj' 'GTMAIN/physics_tables.obj' 'GTMAIN/car_drivetrain.obj' 'GTMAIN/car_update_wheel_grip.obj' 'GTMAIN/tire_curve_eval_angle.obj' 'GTMAIN/car_find_peak_slip_angle.obj' 'GTMAIN/car_wheel_loads.obj' 'GTMAIN/calc_slip_angle.obj' 'GTMAIN/car_calc_slip_angles.obj' 'GTMAIN/car_update_tire_wear.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMAIN/engine_calc_boost_clamped.obj' 'GTMAIN/engine_init_turbo_curve.obj' 'GTMAIN/engine_torque_curve.obj' 'GTMAIN/engine_calc_peak_power.obj' 'GTMAIN/build_euler_basis.obj' 'GTMAIN/wrap_angle.obj' 'GTMAIN/oval_track_distance.obj' 'GTMAIN/update_wheel_offsets.obj' 'GTMAIN/build_wheel_surface_queries.obj' 'GTMAIN/probe_wheel_surfaces.obj' 'GTMAIN/update_wheel_contacts.obj' 'GTMAIN/solve_wheel_suspension.obj' 'GTMAIN/chassis_height.obj' 'GTMAIN/update_car_suspensions.obj' 'GTMAIN/car_update_corners.obj' 'GTMAIN/set_catchup_base_scale.obj' 'GTMAIN/catchup_params_init.obj' 'GTMAIN/battle_apply_catchup.obj' 'GTMAIN/battle_update_catchup_us.obj' 'GTMAIN/battle_update_catchup.obj' 'GTMAIN/ai_catchup_slowdown.obj' 'GTMAIN/ai_update_catchup.obj' 'GTMAIN/car_update_time_step.obj' 'GTMAIN/car_collision_reset.obj' 'GTMAIN/car_collision_project_corners.obj' 'GTMAIN/car_collision_detect.obj' 'GTMAIN/car_collision_resolve.obj' 'GTMAIN/car_collision_separate.obj' 'GTMAIN/car_progress.obj' 'GTMAIN/race_standings.obj' 'GTMAIN/car_apply_player_input.obj' 'GTMAIN/car_set_notice.obj' 'GTMAIN/car_update_player_controls.obj' 'GTMAIN/car_scale_step_delta.obj' 'GTMAIN/car_update_telemetry.obj' 'GTMAIN/car_wall_hit_response.obj' 'GTMAIN/car_collisions.obj' 'GTMAIN/car_engine_torque.obj' 'GTMAIN/car_select_gear.obj' 'GTMAIN/curve_table_lookup.obj' 'GTMAIN/car_proximity.obj' 'GTOS/clip_poly_flat.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMAIN/spu_read_gtos_state.obj' 'GTMAIN/load_system_dat.obj' 'GTMAIN/spu_write_gtos_state.obj' 'GTMAIN/cd_load_file_retry.obj' 'GTMAIN/exec_psx_buffer.obj' 'GTMAIN/clip_box_plane_2d.obj' 'GTMAIN/gte_set_translation.obj' 'GTMAIN/gtmain_set_mv_matrix_neg_y.obj' 'GTOS/clip_poly_ft.obj' 'GTMAIN/archive_read_header.obj' 'GTMAIN/archive_load_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/vec3_lerp_q12.obj' 'GTMAIN/rotation_from_yxz.obj' 'GTMAIN/angles_lerp.obj' 'GTMAIN/rotate_vector_long.obj' 'GTMAIN/camera_build_frustum.obj' 'GTMAIN/camera_build_view_rotation.obj' 'GTMAIN/vector_subtract.obj' 'GTMAIN/short_vector_normalize.obj' 'GTMAIN/car_code_by_index.obj' 'GTMAIN/db_find_entry_by_name.obj' 'GTMAIN/db_find_car_entry.obj' 'GTMAIN/find_car_index_by_code.obj' 'GTMAIN/copy_car_base_spec.obj' 'GTMAIN/apply_part_commands.obj' 'GTMAIN/build_car_spec_from_parts.obj' 'GTMAIN/set_part_settings.obj' 'GTMAIN/table_row.obj' 'GTMAIN/gtmain_part_fits_car.obj' 'GTMAIN/part_owned_bits.obj' 'GTMAIN/gtmain_trig_tables.obj' 'GTMAIN/load_carinf_db.obj' 'GTMAIN/car_name_by_index.obj' 'GTMAIN/skip_packed_entries.obj' 'GTMAIN/index_packed_table.obj' 'BOOT/timer_seed.obj' 'GTMAIN/car_paint_count.obj' 'GTMAIN/random.obj' 'GTMAIN/car_color_table.obj' 'GTMAIN/color_code.obj' 'GTMAIN/car_file.obj' 'GTMAIN/set_car_loader.obj' 'GTMAIN/clear_ots.obj' 'GTMAIN/rotation_from_matrix.obj' 'GTMAIN/font_draw_char.obj' 'GTMAIN/font_set_pos.obj' 'GTMAIN/font_set_spacing_west.obj' 'GTMAIN/font_set_ot.obj' 'GTMAIN/font_printf.obj' 'GTMAIN/font_draw_mono_string.obj' 'GTMAIN/font_set_face.obj' 'GTMAIN/font_set_mode.obj' 'GTMAIN/font_set_tint.obj' 'GTMAIN/font_mono_string_width.obj' 'GTMAIN/font_string_width.obj' 'GTMAIN/font_print_string.obj' 'GTMAIN/format_race_time.obj' 'GTMAIN/gtmain_car_dbg_rdata.obj' 'GTOS/car_body_render.obj' 'GTMAIN/car_emit_clut_swap.obj' 'GTMAIN/wheel_apply_matrix.obj' 'GTMAIN/wheel_world_pos.obj' 'GTOS/wheel_mesh_render.obj' 'GTMAIN/render_shadow_mesh.obj' 'GTMAIN/course_info_by_index.obj' 'GTMAIN/gtmain_meshes.obj' 'GTMAIN/set_car_model_bank.obj' 'GTMAIN/gtmain_atan_table.obj' 'GTMAIN/load_car_models.obj' 'GTMAIN/load_car_archive_header.obj' 'GTMAIN/blend_color16.obj' 'GTMAIN/find_course_by_name.obj' 'GTMAIN/dot_long_short.obj' 'GTMAIN/lod_table_square_dists.obj' 'GTMAIN/course_code_by_index.obj' 'GTMAIN/course_name_by_index.obj' 'GTMAIN/course_archive_path.obj' 'GTMAIN/gte_load_matrix_neg_y.obj' 'GTMAIN/gte_load_frustum_matrices.obj' 'GTMAIN/frustum_cull_points.obj' 'GTMAIN/font_load_gamefont_west.obj' 'GTMAIN/video_set_mode.obj' 'GTMAIN/video_set_disp_mask.obj' 'GTMAIN/xa_init_stream_sector_west.obj' 'GTMAIN/video_ot_last_tag.obj' 'GTMAIN/ot_init_buffers.obj' 'GTMAIN/prim_buf_init.obj' 'GTMAIN/video_set_vsync_interval.obj' 'GTMAIN/video_set_bg_color.obj' 'GTMAIN/frame_loop_noop_vsync.obj' 'GTMAIN/run_frame_loop_west.obj' 'GTMAIN/init_pad_config.obj' 'GTMAIN/gtmain_add_draw_area.obj' 'GTMAIN/draw_rect_poly.obj' 'GTMAIN/add_tpage_prim.obj' 'GTMAIN/draw_line_f2.obj' 'GTMAIN/draw_rect_outline.obj' 'GTMAIN/glyph_cache_flush.obj' 'GTMAIN/video_apply_draw_env.obj' 'GTMAIN/ot_register.obj' 'GTMAIN/ot_begin_frame.obj' 'GTMAIN/xa_set_cd_callbacks.obj' 'GTMAIN/xa_check_end.obj' 'GTMAIN/xa_disc_error.obj' 'GTMAIN/xa_sync.obj' 'common/xa_can_start.obj' 'GTMAIN/xa_play.obj' 'GTMAIN/xa_resume.obj' 'GTMAIN/xa_resume_if_active_west.obj' 'GTMAIN/xa_song_track.obj' 'GTOS/gtos_mc_icons.obj' 'GTMAIN/gtmain_octant.obj' 'GTMAIN/gtmain_fonts.obj' 'GTMAIN/xa_set_track.obj' 'GTMAIN/xa_start_track.obj' 'GTMAIN/shuffle_next.obj' 'GTMAIN/cd_set_drive_mode.obj' 'GTMAIN/xa_stop.obj' 'GTMAIN/ot_clear_pool.obj' 'GTMAIN/prim_buf_select.obj' 'GTMAIN/ot_draw.obj' 'GTMAIN/gtmain_matrix_mul.obj' 'GTMAIN/vector_add.obj' 'GTMAIN/set_camera.obj' 'GTMAIN/tim_upload_block.obj' 'GTMAIN/lz_decompress_block.obj' 'GTMAIN/tim_upload_image.obj' 'GTMAIN/add_sprite_prim.obj' 'GTMAIN/gtmain_set_rot_matrix_neg_y.obj' 'GTMAIN/matrix_scale_vec.obj' 'GTMAIN/gtmain_select_lod.obj' 'GTMAIN/gtmain_matrix_scale.obj' 'GTMAIN/gtmain_matrix_shift_left.obj' 'GTMAIN/gtmain_matrix_shift.obj' 'GTMAIN/gtmain_matrix_transpose.obj' 'GTMAIN/rotate_vector_short.obj' 'GTMAIN/sfx_play_entry.obj' 'GTMAIN/sfx_play_stereo.obj' 'GTMAIN/short_vector_dot.obj' 'GTMAIN/dvector_normalize.obj' 'GTMAIN/inst_bank_load.obj' 'GTMAIN/car_upload_texture.obj' 'GTMAIN/glyph_cache_reset.obj' 'GTMAIN/glyph_cache_set_rect.obj' 'GTMAIN/glyph_cache_draw_kanji_us.obj' 'GTMAIN/pack_decompress_entry.obj' 'GTMAIN/font_emit_tpage.obj' 'GTMAIN/transform_init.obj' 'GTMAIN/model_relocate.obj' 'GTMAIN/gtmain_post_font_data.obj' 'GTOS/model_set_relocate.obj' 'GTOS/car_wheels_render.obj' 'GTMAIN/gtmain_matrix_neg_y.obj' 'GTMAIN/glyph_cache_kanji.obj' 'GTMAIN/lz_decompress.obj' 'GTMAIN/atan2_long.obj' 'GTMAIN/packed_str_at.obj' 'GTMAIN/cd_file_load.obj' 'GTMAIN/cd_read_sectors_sync.obj' 'GTMAIN/cd_read_lz_sync.obj' 'GTMAIN/camera_frustum.obj' 'common/camera_update_viewport_bounds.obj' 'GTMAIN/car_count.obj' 'GTMAIN/carinf_manifest.obj' 'GTMAIN/asin_fixed.obj' 'GTMAIN/atan2_short.obj' 'GTMAIN/font_render_string.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMAIN/car_archive_load_entry.obj' 'GTMAIN/course_count.obj' 'GTMAIN/font_upload_sheet.obj' 'GTMAIN/music_track_count.obj' 'GTMAIN/sky_or_music_file.obj' 'GTMAIN/ot_last_tag.obj' 'GTMAIN/ot_pool_init.obj' 'GTMAIN/video_reset.obj' 'GTMAIN/video_draw_ot.obj' 'GTMAIN/ot_pool_rebuild.obj' 'GTMAIN/prim_buf_select_video.obj' 'GTMAIN/cd_default_sync_cb.obj' 'GTMAIN/cd_toc_poll.obj' 'GTMAIN/cd_check_xa_status.obj' 'GTMAIN/xa_find_track.obj' 'GTMAIN/font_set_spacing.obj' 'GTMAIN/xa_set_range.obj' 'BOOT/random_order.obj' 'GTMAIN/xa_request_stop.obj' 'GTMAIN/copy_camera.obj' 'GTOS/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMAIN/model_relocate_tail.obj' 'GTMAIN/iso_dir_sector_cb.obj' 'GTMAIN/iso_dir_cache_reset.obj' 'GTMAIN/iso_find_dir_entry.obj' 'GTMAIN/cd_read_is_idle.obj' 'GTMAIN/cd_read_async.obj' 'GTMAIN/gtmain_math_tables.obj' 'GTMAIN/cd_read_cancel.obj' 'GTMAIN/camera_build_horiz_planes.obj' 'GTMAIN/video_apply_envs.obj' 'GTMAIN/video_wait_vsync.obj' 'GTMAIN/bcd_to_uint.obj' 'GTMAIN/uint_to_bcd.obj' 'GTMAIN/cd_send_cmd.obj' 'GTMAIN/music_track_name.obj' 'GTMAIN/cd_set_read_buffer.obj' 'GTMAIN/video_apply_disp_env.obj' 'GTMAIN/pad_init_direct.obj' 'GTMAIN/vsync_system_init.obj' 'GTMAIN/mc_events.obj' 'GTMAIN/vsync_list_add.obj' 'GTMAIN/mc_close_events.obj' 'GTMAIN/pad_port_settled.obj' 'GTMAIN/pad_stop_com.obj' 'GTMAIN/vsync_list_stop.obj' 'GTMAIN/pad_set_actuator.obj' 'GTMAIN/player_pad_init.obj' 'GTMAIN/pad_raw_buffer.obj' 'GTMAIN/player_pad_update.obj' 'GTMAIN/pad_update.obj' 'GTMAIN/edc_checksum.obj' 'GTMAIN/mc_driver.obj' 'GTMAIN/crt_file_constants.obj' 'GTMAIN/mc_list_files.obj' 'GTMAIN/mc_read_file_sectors.obj' 'GTMAIN/mc_erase_file.obj' 'GTMAIN/mc_read_directory.obj' 'GTMAIN/mc_save_file.obj' 'GTMAIN/mc_file_sector_to_card.obj' 'GTMAIN/mc_write_sector.obj' 'GTMAIN/mc_write_file_sectors.obj' 'GTMAIN/mc_read_sector.obj' 'GTMAIN/mc_load_file.obj' 'GTMAIN/mc_format_card.obj' 'GTMAIN/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTMAIN/vsync_list_dispatch.obj' 'GTMAIN/spu_set_cd_audio_enable.obj' 'GTMAIN/vsync_list_remove.obj' 'GTMAIN/open_enabled_event.obj' 'common/pad_buttons_clear.obj' 'GTMAIN/key_repeat_step.obj' 'GTMAIN/player_pad_update_actuators.obj' 'GTMAIN/pad_poll_ports.obj' 'common/mc_port_to_channel.obj' 'GTMAIN/mc_read_event_flags.obj' 'common/mc_decode_event_status.obj' 'GTMAIN/mc_create_file.obj' 'GTMAIN/mc_find_file.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memmove.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/crt_strlen.obj' 'common/heap_alloc.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'common/heap_free.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/fmt_buf_putc.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/str_skip_token.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/gtmain_crt_data.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/engine_sound.obj' 'GTMAIN/sound_update.obj' 'GTMAIN/seq_trigger_note.obj' 'GTMAIN/sound_init.obj' 'GTMAIN/seq_driver_init.obj' 'GTMAIN/spu_set_reverb_mode.obj' 'GTMAIN/sound_quit.obj' 'GTMAIN/spu_set_reverb_volume.obj' 'GTMAIN/voice_pan_volume.obj' 'GTMAIN/gtmain_sound_rdata.obj' 'GTMAIN/voice_note_to_pitch.obj' 'GTMAIN/voice_set_pitch.obj' 'GTMAIN/voice_set_volume.obj' 'GTMAIN/voice_play.obj' 'GTMAIN/voice_key_off.obj' 'GTMAIN/voice_release.obj' 'GTMAIN/voice_set_reverb.obj' 'GTMAIN/spu_upload_samples.obj' 'GTMAIN/inst_bank_relocate.obj' 'GTMAIN/voice_set_priority.obj' 'GTMAIN/seq_fade.obj' 'GTMAIN/seq_play.obj' 'GTMAIN/sound_stop_all.obj' 'GTMAIN/gtmain_voice_alloc.obj' 'GTMAIN/gtmain_voice_start.obj' 'GTMAIN/seq_open.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'GTMAIN/gtmain_exit.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'crt/_exit.obj' 'crt/heap.obj' 'GTMAIN/gtmain_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/press/LIBPRESS.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTEND_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTEND/main.obj' 'GTEND/gtend_bss.obj' 'GTEND/exec_gtos.obj' 'GTEND/gtend_data_0.obj' 'GTEND/ending_pad_reset.obj' 'GTEND/ending_movie.obj' 'GTEND/gtend_data_1.obj' 'GTEND/ending_movie_update.obj' 'GTEND/movie_request_stop.obj' 'GTEND/movie_close.obj' 'GTEND/textured_rect.obj' 'GTEND/ending_draw.obj' 'GTEND/ending_update.obj' 'GTEND/wait_one_second.obj' 'GTEND/ending_wait_vblank.obj' 'GTEND/clear_screen.obj' 'GTEND/ending.obj' 'GTEND/frame_loop.obj' 'GTEND/gtend_data_2.obj' 'GTEND/mdec_slice_init.obj' 'GTEND/movie_decode.obj' 'GTEND/mdec_slice_stop.obj' 'GTEND/mdec_slice_next.obj' 'GTEND/credits_layout_build.obj' 'GTEND/gtend_data_3.obj' 'GTEND/credits_reset.obj' 'GTEND/credits_draw_text.obj' 'GTEND/credits_roll.obj' 'GTEND/credits_remaining_scroll.obj' 'GTEND/gtos_state_load.obj' 'GTEND/system_dat_load.obj' 'GTEND/stream_dat_locate.obj' 'GTEND/cd_file_load_retry.obj' 'GTEND/gtos_state_save.obj' 'GTEND/psx_exe_exec_trampoline.obj' 'GTEND/inst_bank_load.obj' 'GTEND/sound_entry_play_stereo.obj' 'GTEND/movie_cd_ready_hook.obj' 'GTEND/movie.obj' 'GTEND/movie_stop.obj' 'GTEND/movie_detach_callbacks.obj' 'GTEND/xa_poll_state.obj' 'GTEND/disp_put_draw_env.obj' 'GTEND/ot_pool_init.obj' 'GTEND/prim_buf_init.obj' 'GTEND/disp_set_mode.obj' 'GTEND/cd_probe.obj' 'GTEND/cd_set_speed_mode.obj' 'GTEND/disp_set_vsync_mode.obj' 'GTEND/ot_layer_add.obj' 'GTEND/disp_set_mask.obj' 'GTEND/disp_set_bg_color.obj' 'GTEND/font_init.obj' 'GTEND/disp_draw_ot.obj' 'GTEND/disp_reset_envs.obj' 'GTEND/movie_ring_init.obj' 'GTEND/movie_ring_read_sector.obj' 'GTEND/movie_ring_dequeue.obj' 'GTEND/font_putc_mono.obj' 'GTEND/font_set_pos.obj' 'GTEND/font_draw_string_mono.obj' 'GTEND/font_select.obj' 'GTEND/font_measure_string.obj' 'GTEND/font_draw_string.obj' 'GTEND/add_flat_rect.obj' 'GTEND/skip_len8_records.obj' 'GTEND/cd_file_query.obj' 'GTEND/system_dat_music_count.obj' 'GTEND/get_music_file_path.obj' 'GTEND/cd_file_load.obj' 'GTEND/get_sound_archive_path.obj' 'GTEND/archive_read_header.obj' 'GTEND/archive_read_entry.obj' 'GTEND/sound_entry_play.obj' 'GTEND/xa_set_cd_mode.obj' 'GTEND/cd_set_ready_hook.obj' 'GTEND/xa_request_stop.obj' 'GTEND/mdec_decode_bitstream.obj' 'GTEND/gtend_comm_0.obj' 'GTEND/gtend_comm_1.obj' 'GTEND/gtend_comm_2.obj' 'GTEND/gtend_comm_3.obj' 'GTEND/gtend_comm_4.obj' 'GTEND/gtend_comm_5.obj' 'GTEND/gtend_comm_6.obj' 'GTEND/gtend_comm_7.obj' 'GTEND/gtend_comm_8.obj' 'GTEND/gtend_comm_9.obj' 'GTEND/gtend_comm_10.obj' 'GTEND/gtend_comm_11.obj' 'GTEND/gtend_comm_12.obj' 'GTEND/gtend_comm_13.obj' 'GTEND/gtend_comm_14.obj' 'GTEND/gtend_comm_15.obj' 'GTEND/gtend_comm_16.obj' 'GTEND/gtend_comm_17.obj' 'GTEND/gtend_comm_18.obj' 'GTEND/gtend_comm_19.obj' 'GTEND/gtend_comm_20.obj' 'GTEND/gtend_comm_21.obj' 'GTEND/gtend_comm_22.obj' 'GTEND/gtend_comm_23.obj' 'GTEND/ot_pool_setup.obj' 'GTEND/gtend_comm_24.obj' 'GTEND/gtend_comm_25.obj' 'GTEND/gtend_comm_26.obj' 'GTEND/gtend_comm_27.obj' 'GTEND/gtend_comm_28.obj' 'GTEND/gtend_comm_29.obj' 'GTEND/gtend_comm_30.obj' 'GTEND/gtend_comm_31.obj' 'GTEND/gtend_comm_32.obj' 'GTEND/gtend_comm_33.obj' 'GTEND/gtend_comm_34.obj' 'GTEND/disp_clear_ot.obj' 'GTEND/cd_on_shell_open.obj' 'GTEND/bcd_to_int.obj' 'GTEND/int_to_bcd.obj' 'GTEND/cd_issue_cmd.obj' 'GTEND/ot_pool_assign_buffers.obj' 'GTEND/font_load_atlas.obj' 'GTEND/ot_pool_draw.obj' 'GTEND/disp_apply_envs.obj' 'GTEND/disp_reset_prim_buf.obj' 'GTEND/xa_install_callbacks.obj' 'GTEND/xa_check_end.obj' 'GTEND/cd_disk_error.obj' 'GTEND/cd_sync.obj' 'common/xa_can_start.obj' 'GTEND/xa_play.obj' 'GTEND/xa_resume.obj' 'GTEND/font_emit_tpage.obj' 'GTEND/dir_lookup.obj' 'GTEND/gtend_data_4.obj' 'GTEND/dir_cached_lba.obj' 'GTEND/dir_find_record.obj' 'GTEND/cd_is_idle.obj' 'GTEND/cd_lzss_decompress.obj' 'GTEND/lzss_decompress.obj' 'GTEND/ot_pool_ops.obj' 'GTEND/disp_put_disp_env.obj' 'GTEND/prim_buf_select.obj' 'GTEND/cd_idle_sync_callback.obj' 'GTEND/cd_read.obj' 'GTEND/cd_read_abort.obj' 'GTEND/pad_init.obj' 'GTEND/vsync_list.obj' 'GTEND/gtend_data_5.obj' 'GTEND/spu_set_cd_enable.obj' 'GTEND/pad_shutdown.obj' 'GTEND/vsync_list_shutdown.obj' 'GTEND/player_pad_reset.obj' 'GTEND/pad_get_raw_packet.obj' 'GTEND/player_pad_decode.obj' 'GTEND/pad_update.obj' 'GTEND/event_open_enable.obj' 'GTEND/vsync_list_remove.obj' 'GTEND/event_disable_close.obj' 'GTEND/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTEND/gtos_state_checksum.obj' 'GTEND/vsync_list_dispatch.obj' 'common/pad_btn_clear.obj' 'common/pad_repeat_step.obj' 'GTEND/pad_poll_actuator.obj' 'GTEND/pad_scan_ports.obj' 'GTEND/sound_driver_init.obj' 'GTEND/sound_driver_tick.obj' 'GTEND/sound_driver_quit.obj' 'GTEND/inst_bank_relocate.obj' 'GTEND/spu_dma_upload.obj' 'GTEND/sound_calc_pan_vol.obj' 'GTEND/sound_calc_pitch.obj' 'GTEND/voice_play.obj' 'GTEND/sound_stop_all.obj' 'GTEND/spu_reverb_set_mode.obj' 'GTEND/voice_alloc.obj' 'GTEND/voice_start.obj' 'GTEND/sound_rdata.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'lib/gpu/sys.obj' 'lib/gpu/ext.obj' 'lib/gpu/p00.obj' 'lib/gpu/p01.obj' 'crt/exit_gtend.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_init.obj' 'GTMAIN/heap_largest_free.obj' 'common/heap_alloc.obj' 'common/heap_free.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/fmt_parse_uint.obj' 'GTMAIN/fmt_vformat.obj' 'crt/rdata_pad.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/path_resolve.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/crt_memcmp.obj' 'crt/heap.obj' > "$2/includes.list"
            printf '%s\n' 'lib/press/LIBPRESS.LIB' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        *) echo "error: no GNU link recipe for $1" >&2; return 1 ;;
    esac
}

gnu_link() {
    case "$3" in
        'BOOT') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'GTOS') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj l0.a o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o538.obj ;;
        'GTMENU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj l0.a o604.obj o605.obj o606.obj o607.obj o608.obj o609.obj o610.obj o611.obj o612.obj o613.obj o614.obj o615.obj o616.obj o617.obj o618.obj o619.obj o620.obj o621.obj o622.obj o623.obj o624.obj o625.obj o626.obj o627.obj o628.obj o629.obj o630.obj o631.obj o632.obj o633.obj o634.obj o635.obj o636.obj o637.obj o638.obj o639.obj o640.obj o641.obj o642.obj o643.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o644.obj ;;
        'GTMAIN') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj o605.obj o606.obj o607.obj o608.obj o609.obj o610.obj o611.obj o612.obj o613.obj o614.obj o615.obj o616.obj o617.obj o618.obj o619.obj o620.obj o621.obj o622.obj o623.obj o624.obj o625.obj o626.obj o627.obj o628.obj o629.obj o630.obj o631.obj o632.obj o633.obj o634.obj o635.obj o636.obj o637.obj o638.obj o639.obj o640.obj o641.obj o642.obj o643.obj o644.obj o645.obj o646.obj o647.obj o648.obj o649.obj o650.obj o651.obj o652.obj o653.obj o654.obj o655.obj o656.obj o657.obj o658.obj o659.obj o660.obj o661.obj o662.obj o663.obj o664.obj o665.obj o666.obj o667.obj o668.obj o669.obj o670.obj o671.obj o672.obj o673.obj o674.obj o675.obj o676.obj o677.obj o678.obj o679.obj o680.obj o681.obj o682.obj o683.obj o684.obj o685.obj o686.obj o687.obj o688.obj o689.obj o690.obj o691.obj o692.obj o693.obj o694.obj o695.obj o696.obj o697.obj o698.obj o699.obj o700.obj o701.obj o702.obj o703.obj o704.obj o705.obj o706.obj o707.obj o708.obj o709.obj o710.obj o711.obj o712.obj o713.obj o714.obj o715.obj o716.obj o717.obj o718.obj o719.obj o720.obj o721.obj o722.obj o723.obj o724.obj o725.obj o726.obj o727.obj o728.obj o729.obj o730.obj o731.obj o732.obj o733.obj o734.obj o735.obj o736.obj o737.obj o738.obj o739.obj o740.obj o741.obj o742.obj o743.obj o744.obj o745.obj o746.obj o747.obj o748.obj o749.obj o750.obj o751.obj o752.obj o753.obj o754.obj o755.obj o756.obj o757.obj o758.obj o759.obj o760.obj o761.obj o762.obj o763.obj o764.obj o765.obj o766.obj o767.obj o768.obj o769.obj o770.obj o771.obj o772.obj o773.obj o774.obj o775.obj o776.obj o777.obj o778.obj o779.obj o780.obj o781.obj o782.obj o783.obj o784.obj o785.obj o786.obj o787.obj o788.obj o789.obj o790.obj o791.obj o792.obj o793.obj o794.obj o795.obj o796.obj o797.obj o798.obj o799.obj o800.obj o801.obj o802.obj o803.obj o804.obj o805.obj o806.obj o807.obj o808.obj o809.obj o810.obj o811.obj o812.obj o813.obj o814.obj o815.obj o816.obj o817.obj o818.obj o819.obj o820.obj o821.obj o822.obj o823.obj o824.obj o825.obj o826.obj o827.obj o828.obj o829.obj o830.obj o831.obj o832.obj o833.obj o834.obj o835.obj o836.obj o837.obj o838.obj o839.obj o840.obj o841.obj o842.obj o843.obj o844.obj o845.obj o846.obj o847.obj o848.obj o849.obj o850.obj o851.obj o852.obj o853.obj o854.obj o855.obj o856.obj o857.obj o858.obj o859.obj o860.obj o861.obj o862.obj o863.obj o864.obj o865.obj o866.obj o867.obj o868.obj o869.obj o870.obj o871.obj o872.obj o873.obj o874.obj o875.obj o876.obj o877.obj o878.obj o879.obj o880.obj o881.obj o882.obj o883.obj o884.obj o885.obj o886.obj o887.obj o888.obj o889.obj o890.obj o891.obj o892.obj o893.obj o894.obj o895.obj o896.obj o897.obj o898.obj o899.obj o900.obj o901.obj o902.obj o903.obj o904.obj o905.obj o906.obj o907.obj o908.obj o909.obj o910.obj o911.obj o912.obj o913.obj o914.obj o915.obj o916.obj o917.obj o918.obj o919.obj o920.obj o921.obj o922.obj o923.obj o924.obj o925.obj o926.obj o927.obj o928.obj o929.obj o930.obj o931.obj o932.obj o933.obj l0.a o934.obj o935.obj o936.obj o937.obj o938.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o939.obj ;;
        'GTEND') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'BOOT_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'GTOS_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj l0.a o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o520.obj ;;
        'GTMENU_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj o605.obj o606.obj o607.obj o608.obj o609.obj o610.obj o611.obj o612.obj o613.obj o614.obj o615.obj o616.obj o617.obj o618.obj o619.obj o620.obj o621.obj o622.obj o623.obj l0.a o624.obj o625.obj o626.obj o627.obj o628.obj o629.obj o630.obj o631.obj o632.obj o633.obj o634.obj o635.obj o636.obj o637.obj o638.obj o639.obj o640.obj o641.obj o642.obj o643.obj o644.obj o645.obj o646.obj o647.obj o648.obj o649.obj o650.obj o651.obj o652.obj o653.obj o654.obj o655.obj o656.obj o657.obj o658.obj o659.obj o660.obj o661.obj o662.obj o663.obj o664.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o665.obj ;;
        'GTMAIN_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj o605.obj o606.obj o607.obj o608.obj o609.obj o610.obj o611.obj o612.obj o613.obj o614.obj o615.obj o616.obj o617.obj o618.obj o619.obj o620.obj o621.obj o622.obj o623.obj o624.obj o625.obj o626.obj o627.obj o628.obj o629.obj o630.obj o631.obj o632.obj o633.obj o634.obj o635.obj o636.obj o637.obj o638.obj o639.obj o640.obj o641.obj o642.obj o643.obj o644.obj o645.obj o646.obj o647.obj o648.obj o649.obj o650.obj o651.obj o652.obj o653.obj o654.obj o655.obj o656.obj o657.obj o658.obj o659.obj o660.obj o661.obj o662.obj o663.obj o664.obj o665.obj o666.obj o667.obj o668.obj o669.obj o670.obj o671.obj o672.obj o673.obj o674.obj o675.obj o676.obj o677.obj o678.obj o679.obj o680.obj o681.obj o682.obj o683.obj o684.obj o685.obj o686.obj o687.obj o688.obj o689.obj o690.obj o691.obj o692.obj o693.obj o694.obj o695.obj o696.obj o697.obj o698.obj o699.obj o700.obj o701.obj o702.obj o703.obj o704.obj o705.obj o706.obj o707.obj o708.obj o709.obj o710.obj o711.obj o712.obj o713.obj o714.obj o715.obj o716.obj o717.obj o718.obj o719.obj o720.obj o721.obj o722.obj o723.obj o724.obj o725.obj o726.obj o727.obj o728.obj o729.obj o730.obj o731.obj o732.obj o733.obj o734.obj o735.obj o736.obj o737.obj o738.obj o739.obj o740.obj o741.obj o742.obj o743.obj o744.obj o745.obj o746.obj o747.obj o748.obj o749.obj o750.obj o751.obj o752.obj o753.obj o754.obj o755.obj o756.obj o757.obj o758.obj o759.obj o760.obj o761.obj o762.obj o763.obj o764.obj o765.obj o766.obj o767.obj o768.obj o769.obj o770.obj o771.obj o772.obj o773.obj o774.obj o775.obj o776.obj o777.obj o778.obj o779.obj o780.obj o781.obj o782.obj o783.obj o784.obj o785.obj o786.obj o787.obj o788.obj o789.obj o790.obj o791.obj o792.obj o793.obj o794.obj o795.obj o796.obj o797.obj o798.obj o799.obj o800.obj o801.obj o802.obj o803.obj o804.obj o805.obj o806.obj o807.obj o808.obj o809.obj o810.obj o811.obj o812.obj o813.obj o814.obj o815.obj o816.obj o817.obj o818.obj o819.obj o820.obj o821.obj o822.obj o823.obj o824.obj o825.obj o826.obj o827.obj o828.obj o829.obj o830.obj o831.obj o832.obj o833.obj o834.obj o835.obj o836.obj o837.obj o838.obj o839.obj o840.obj o841.obj o842.obj o843.obj o844.obj o845.obj o846.obj o847.obj o848.obj o849.obj o850.obj o851.obj o852.obj o853.obj o854.obj o855.obj o856.obj o857.obj o858.obj o859.obj o860.obj o861.obj o862.obj o863.obj o864.obj o865.obj o866.obj o867.obj o868.obj o869.obj o870.obj o871.obj o872.obj o873.obj o874.obj o875.obj o876.obj o877.obj o878.obj o879.obj o880.obj o881.obj o882.obj o883.obj o884.obj o885.obj o886.obj o887.obj o888.obj o889.obj o890.obj o891.obj o892.obj o893.obj o894.obj o895.obj o896.obj o897.obj o898.obj o899.obj o900.obj o901.obj o902.obj o903.obj o904.obj o905.obj o906.obj o907.obj o908.obj o909.obj o910.obj o911.obj o912.obj o913.obj o914.obj o915.obj o916.obj o917.obj o918.obj o919.obj o920.obj o921.obj o922.obj o923.obj o924.obj o925.obj o926.obj o927.obj o928.obj o929.obj o930.obj o931.obj o932.obj o933.obj o934.obj o935.obj o936.obj o937.obj l0.a o938.obj o939.obj o940.obj o941.obj o942.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o943.obj ;;
        'GTEND_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'BOOT_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'GTOS_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj l0.a o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o520.obj ;;
        'GTMENU_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj o605.obj o606.obj o607.obj o608.obj o609.obj o610.obj o611.obj o612.obj o613.obj o614.obj o615.obj o616.obj o617.obj o618.obj o619.obj o620.obj o621.obj o622.obj o623.obj l0.a o624.obj o625.obj o626.obj o627.obj o628.obj o629.obj o630.obj o631.obj o632.obj o633.obj o634.obj o635.obj o636.obj o637.obj o638.obj o639.obj o640.obj o641.obj o642.obj o643.obj o644.obj o645.obj o646.obj o647.obj o648.obj o649.obj o650.obj o651.obj o652.obj o653.obj o654.obj o655.obj o656.obj o657.obj o658.obj o659.obj o660.obj o661.obj o662.obj o663.obj o664.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o665.obj ;;
        'GTMAIN_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj o605.obj o606.obj o607.obj o608.obj o609.obj o610.obj o611.obj o612.obj o613.obj o614.obj o615.obj o616.obj o617.obj o618.obj o619.obj o620.obj o621.obj o622.obj o623.obj o624.obj o625.obj o626.obj o627.obj o628.obj o629.obj o630.obj o631.obj o632.obj o633.obj o634.obj o635.obj o636.obj o637.obj o638.obj o639.obj o640.obj o641.obj o642.obj o643.obj o644.obj o645.obj o646.obj o647.obj o648.obj o649.obj o650.obj o651.obj o652.obj o653.obj o654.obj o655.obj o656.obj o657.obj o658.obj o659.obj o660.obj o661.obj o662.obj o663.obj o664.obj o665.obj o666.obj o667.obj o668.obj o669.obj o670.obj o671.obj o672.obj o673.obj o674.obj o675.obj o676.obj o677.obj o678.obj o679.obj o680.obj o681.obj o682.obj o683.obj o684.obj o685.obj o686.obj o687.obj o688.obj o689.obj o690.obj o691.obj o692.obj o693.obj o694.obj o695.obj o696.obj o697.obj o698.obj o699.obj o700.obj o701.obj o702.obj o703.obj o704.obj o705.obj o706.obj o707.obj o708.obj o709.obj o710.obj o711.obj o712.obj o713.obj o714.obj o715.obj o716.obj o717.obj o718.obj o719.obj o720.obj o721.obj o722.obj o723.obj o724.obj o725.obj o726.obj o727.obj o728.obj o729.obj o730.obj o731.obj o732.obj o733.obj o734.obj o735.obj o736.obj o737.obj o738.obj o739.obj o740.obj o741.obj o742.obj o743.obj o744.obj o745.obj o746.obj o747.obj o748.obj o749.obj o750.obj o751.obj o752.obj o753.obj o754.obj o755.obj o756.obj o757.obj o758.obj o759.obj o760.obj o761.obj o762.obj o763.obj o764.obj o765.obj o766.obj o767.obj o768.obj o769.obj o770.obj o771.obj o772.obj o773.obj o774.obj o775.obj o776.obj o777.obj o778.obj o779.obj o780.obj o781.obj o782.obj o783.obj o784.obj o785.obj o786.obj o787.obj o788.obj o789.obj o790.obj o791.obj o792.obj o793.obj o794.obj o795.obj o796.obj o797.obj o798.obj o799.obj o800.obj o801.obj o802.obj o803.obj o804.obj o805.obj o806.obj o807.obj o808.obj o809.obj o810.obj o811.obj o812.obj o813.obj o814.obj o815.obj o816.obj o817.obj o818.obj o819.obj o820.obj o821.obj o822.obj o823.obj o824.obj o825.obj o826.obj o827.obj o828.obj o829.obj o830.obj o831.obj o832.obj o833.obj o834.obj o835.obj o836.obj o837.obj o838.obj o839.obj o840.obj o841.obj o842.obj o843.obj o844.obj o845.obj o846.obj o847.obj o848.obj o849.obj o850.obj o851.obj o852.obj o853.obj o854.obj o855.obj o856.obj o857.obj o858.obj o859.obj o860.obj o861.obj o862.obj o863.obj o864.obj o865.obj o866.obj o867.obj o868.obj o869.obj o870.obj o871.obj o872.obj o873.obj o874.obj o875.obj o876.obj o877.obj o878.obj o879.obj o880.obj o881.obj o882.obj o883.obj o884.obj o885.obj o886.obj o887.obj o888.obj o889.obj o890.obj o891.obj o892.obj o893.obj o894.obj o895.obj o896.obj o897.obj o898.obj o899.obj o900.obj o901.obj o902.obj o903.obj o904.obj o905.obj o906.obj o907.obj o908.obj o909.obj o910.obj o911.obj o912.obj o913.obj o914.obj o915.obj o916.obj o917.obj o918.obj o919.obj o920.obj o921.obj o922.obj o923.obj o924.obj o925.obj o926.obj o927.obj o928.obj o929.obj o930.obj o931.obj o932.obj o933.obj o934.obj o935.obj o936.obj o937.obj l0.a o938.obj o939.obj o940.obj o941.obj o942.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o943.obj ;;
        'GTEND_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        *) echo "error: no GNU link recipe for $3" >&2; return 1 ;;
    esac
}

usage() {
    cat <<'EOF'
Usage: sh build.sh [--build-dir DIR] [--report DIR] [PROGRAM...]

  RUSTC            Host Rust compiler for PSLZ verification (default: rustc)

Environment variables (one per PsyQ kit release):
  PSYQ_4_1         Root directory of psyq-4.1 (holds PSX/INCLUDE and tools)
  GNU_LD_2_9_1_ECOFF_ALIGN4 Root directory of the matching PsyQ kit
  IDO              Root directory of the matching PsyQ kit
  PSYQ_ROOTS       Optional space-separated extra kit directories to search
  LIB_DIR          Optional extra directory searched for per-build library archives
  GNU_AS           GNU MIPS assembler executable (default: mipsel-unknown-elf-as)

External unit tools (required when compiling units that use them):
  AS_ASPSX_2_67_WIN32      Command prefix/executable for aspsx-2.67-win32
  AS_NEWSOS_AS_2_11        Command prefix/executable for newsos-as-2.11
  AS_UNIX_MIPS_AS_REORDER  Command prefix/executable for unix-mips-as-reorder
  CC1_GCC_2_6_0_SONY_NEWS  Command prefix/executable for gcc-2.6.0-sony-news
  CC1_GCC_2_7_2_SONY_LIB_4X Command prefix/executable for gcc-2.7.2-sony-lib-4x

Retail executables (for data arrays / stated sections):
  BOOT_EXE         Path to retail SCPS_100.45 (BOOT)
  GTOS_EXE         Path to retail GTOS.EXE (GTOS)
  GTMENU_EXE       Path to retail GTMENU.EXE (GTMENU)
  GTMAIN_EXE       Path to retail GTMAIN.EXE (GTMAIN)
  GTEND_EXE        Path to retail GTEND.EXE (GTEND)
  BOOT_US_EXE      Path to retail SCUS_941.94 (BOOT_US)
  GTOS_US_EXE      Path to retail GTOS.EXE (GTOS_US)
  GTMENU_US_EXE    Path to retail GTMENU.EXE (GTMENU_US)
  GTMAIN_US_EXE    Path to retail GTMAIN.EXE (GTMAIN_US)
  GTEND_US_EXE     Path to retail GTEND.EXE (GTEND_US)
  BOOT_EU_EXE      Path to retail SCES_009.84 (BOOT_EU)
  GTOS_EU_EXE      Path to retail GTOS.EXE (GTOS_EU)
  GTMENU_EU_EXE    Path to retail GTMENU.EXE (GTMENU_EU)
  GTMAIN_EU_EXE    Path to retail GTMAIN.EXE (GTMAIN_EU)
  GTEND_EU_EXE     Path to retail GTEND.EXE (GTEND_EU)
  ORIG_DIR         Optional directory searched for the retail executable(s)

Runners (on non-Windows hosts or for DOS tools):
  WIN32_RUNNER     Command prefix to run a Win32 executable (default: native on Windows).
                   Interface: $WIN32_RUNNER <exe> [args...] executed in the current directory.
  DOS_RUNNER       Command prefix to run a DOS/X-32 executable (required for this target).
                   Interface: $DOS_RUNNER <exe> [args...] executed in the current directory.
  CC_RUNNER        Optional command prefix for direct C compiler drivers (e.g. IRIX runner).
                   Interface: $CC_RUNNER <cc> [args...] executed in the current directory.

Options:
  --build-dir DIR  Working/output directory (default: ./build-verify)
  --report DIR     Copy verified match report JSON(s) into DIR after SHA-256 passes
  PROGRAM...       Build only the named program(s), executable(s), or build(s); default builds all
EOF
}

export MSYS_NO_PATHCONV=1
export MSYS2_ARG_CONV_EXCL='*'
unset C_INCLUDE_PATH CPLUS_INCLUDE_PATH GCC_EXEC_PREFIX COMPILER_PATH SN_PATH PSYQ_PATH

IS_WINDOWS=0
case "$(uname -s 2>/dev/null || echo unknown)" in
    MINGW*|MSYS*|CYGWIN*) IS_WINDOWS=1 ;;
    *) [ "${OS:-}" = "Windows_NT" ] && IS_WINDOWS=1 ;;
esac

host_path() {
    if [ "$IS_WINDOWS" = "1" ] && command -v cygpath >/dev/null 2>&1; then
        cygpath -w "$1"
    else
        printf '%s\n' "$1"
    fi
}

file_sha256() {
    if command -v sha256sum >/dev/null 2>&1; then
        sha256sum "$1" | awk '{print tolower($1)}'
    elif command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$1" | awk '{print tolower($1)}'
    else
        echo "error: sha256sum or shasum is required" >&2
        exit 1
    fi
}

run_win32() {
    if [ -n "${WIN32_RUNNER:-}" ]; then
        # shellcheck disable=SC2086
        $WIN32_RUNNER "$@"
    elif [ "$IS_WINDOWS" = "1" ]; then
        "$@"
    else
        echo "error: Win32 tool requires WIN32_RUNNER on this host (interface: \$WIN32_RUNNER <exe> [args...] in cwd)" >&2
        exit 1
    fi
}

run_dos() {
    if [ -n "${DOS_RUNNER:-}" ]; then
        # shellcheck disable=SC2086
        $DOS_RUNNER "$@"
    else
        echo "error: DOS tool requires DOS_RUNNER (interface: \$DOS_RUNNER <exe> [args...] in cwd)" >&2
        exit 1
    fi
}

run_tool() {
    _os="$1"; shift
    if [ "$_os" = "dos" ]; then
        run_dos "$@"
    else
        run_win32 "$@"
    fi
}

run_direct_cc() {
    if [ -n "${CC_RUNNER:-}" ]; then
        # shellcheck disable=SC2086
        $CC_RUNNER "$@"
    else
        "$@"
    fi
}

run_external_tool() {
    _et_var="$1" _et_pers="$2"; shift 2
    eval "_et_cmd=\${${_et_var}:-}"
    if [ -z "$_et_cmd" ]; then
        echo "error: tool for $_et_pers requires $_et_var to be set" >&2
        exit 1
    fi
    # shellcheck disable=SC2086
    $_et_cmd "$@"
}

# Parse command-line arguments
BUILD_DIR="${BUILD_DIR:-}"
REPORT_DIR=""
WANT_BUILDS=""
while [ "$#" -gt 0 ]; do
    case "$1" in
        -h|--help) usage; exit 0 ;;
        --build-dir) BUILD_DIR="$2"; shift 2 ;;
        --report) REPORT_DIR="$2"; shift 2 ;;
        -*) echo "error: unknown option $1" >&2; usage >&2; exit 2 ;;
        *) WANT_BUILDS="$WANT_BUILDS $1"; shift ;;
    esac
done

ROOT="$(pwd)"
[ -n "$BUILD_DIR" ] || BUILD_DIR="$ROOT/build-verify"
mkdir -p "$BUILD_DIR/tmp" "$BUILD_DIR/gen" "$BUILD_DIR/work" "$BUILD_DIR/out" "$BUILD_DIR/libobjs"
export TMPDIR="$(host_path "$BUILD_DIR/tmp")"

if [ "$NEEDS_DOS" = "1" ] && [ -z "${DOS_RUNNER:-}" ]; then
    echo "error: this target uses DOS period tools and requires DOS_RUNNER (interface: \$DOS_RUNNER <exe> [args...] in cwd)" >&2
    exit 1
fi

# Locate a tool by filename and SHA-256 across the given kit directories.
find_tool() {
    _fname="$1" _want="$2" _kvar="$3"; shift 3
    _listf="$BUILD_DIR/tmp/find_tool.list"
    _wrong=""
    for _dir in "$@"; do
        [ -n "$_dir" ] && [ -d "$_dir" ] || continue
        find "$_dir" -type f -iname "$_fname" 2>/dev/null > "$_listf" || true
        while IFS= read -r _cand; do
            [ -n "$_cand" ] || continue
            _got=$(file_sha256 "$_cand")
            if [ "$_got" = "$_want" ]; then
                printf '%s\n' "$_cand"
                return 0
            fi
            _wrong="$_wrong $_cand($_got)"
        done < "$_listf"
    done
    if [ -n "$_wrong" ]; then
        echo "error: $_fname expected sha256 $_want (set $_kvar), found mismatched:$_wrong" >&2
    else
        echo "error: $_fname (sha256 $_want) not found (set $_kvar or PSYQ_ROOTS)" >&2
    fi
    return 1
}

# Verify every required period tool by SHA-256
TOOL_ERR=0
TOOL_CPP_0=$(find_tool 'CPPPSX.EXE' '2eef12fc06c6f02844e2679d3fb42dab88886b84a1a7ca1fb01cc713c466c78d' PSYQ_4_1 "${PSYQ_4_1:-}" ${PSYQ_ROOTS:-}) || TOOL_ERR=1
TOOLOS_CPP_0=win32
TOOL_ASMPSX_1=$(find_tool 'ASMPSX.EXE' '48dbf425831d4c7d7086e12ce6ab92c92770ebbea4d2939e0d0f8e8b2abfd74f' PSYQ_4_1 "${PSYQ_4_1:-}" ${PSYQ_ROOTS:-}) || TOOL_ERR=1
TOOLOS_ASMPSX_1=win32
TOOL_DMPSX_2=$(find_tool 'DMPSX.EXE' 'd651d94d7a346d8e723436ce3264a5d3c29f52eb0874e8e4927811c38e8936a9' PSYQ_4_1 "${PSYQ_4_1:-}" ${PSYQ_ROOTS:-}) || TOOL_ERR=1
TOOLOS_DMPSX_2=dos
TOOL_LINK_3=$(find_tool 'ld.exe' 'dde2f1c1c93dae8282eb875c12e8c634e737c0d3f61210656b696969115ab9aa' GNU_LD_2_9_1_ECOFF_ALIGN4 "${GNU_LD_2_9_1_ECOFF_ALIGN4:-}" ${PSYQ_ROOTS:-}) || TOOL_ERR=1
TOOLOS_LINK_3=win32
TOOL_CC1_4=$(find_tool 'CC1PSX.EXE' '17b0d9dc6a80b2aaec90f912bb442321ec8bc5cecaf7071f5bd187e1d6525d49' PSYQ_4_1 "${PSYQ_4_1:-}" ${PSYQ_ROOTS:-}) || TOOL_ERR=1
TOOLOS_CC1_4=win32
TOOL_CC_5=$(find_tool 'cc' 'b4e1567a86ef8bf909ba5cc46052525255c22756fba187d30a6ac04daa12ec4c' IDO "${IDO:-}" ${PSYQ_ROOTS:-}) || TOOL_ERR=1
TOOLOS_CC_5=win32
[ "$TOOL_ERR" = "0" ] || { echo "error: one or more required period tools are missing or mismatched" >&2; exit 1; }

T_CPP="$TOOL_CPP_0"
T_ASMPSX="$TOOL_ASMPSX_1"
T_DMPSX="$TOOL_DMPSX_2"
T_LINK="$TOOL_LINK_3"
T_LINK_OS="$TOOLOS_LINK_3"

eval "PRIMARY_KIT=\${PSYQ_4_1:-}"
SDK_INC=""
for _root in "$PRIMARY_KIT" ${PSYQ_ROOTS:-}; do
    [ -n "$_root" ] && [ -d "$_root" ] || continue
    for _sub in "PSX/INCLUDE" "psx/include" "INCLUDE" "include"; do
        if [ -d "$_root/$_sub" ]; then SDK_INC="$_root/$_sub"; break 2; fi
    done
done
[ -n "$SDK_INC" ] || { echo "error: PSX/INCLUDE not found under $PRIMARY_KIT_VAR" >&2; exit 1; }

HDR_ERR=0
while read -r _hsha _hrel; do
    [ -n "$_hsha" ] || continue
    _hfile="$SDK_INC/$_hrel"
    if [ ! -f "$_hfile" ]; then
        _hfile="$SDK_INC/$(printf '%s' "$_hrel" | tr '[:upper:]' '[:lower:]')"
    fi
    if [ ! -f "$_hfile" ]; then
        echo "error: missing SDK header $_hrel in $SDK_INC" >&2
        HDR_ERR=1
        continue
    fi
    _got=$(file_sha256 "$_hfile")
    if [ "$_got" != "$_hsha" ]; then
        echo "error: SDK header $_hrel sha256 $_got != $_hsha" >&2
        HDR_ERR=1
    fi
done < "$CONFIG_DIR/headers.sha256"
[ "$HDR_ERR" = "0" ] || exit 1
echo "Verified tools and SDK headers."

find_kit_lib() {
    _file="$1" _want="$2"
    _stem="${_file%.*}"
    _listf="$BUILD_DIR/tmp/find_lib.list"
    _wrong=""
    for _dir in "${PSYQ_4_1:-}" "${GNU_LD_2_9_1_ECOFF_ALIGN4:-}" "${IDO:-}" ${PSYQ_ROOTS:-} "${LIB_DIR:-}"; do
        [ -n "$_dir" ] && [ -d "$_dir" ] || continue
        find "$_dir" -type f \( -iname "$_file" -o -iname "${_stem}.a" -o -iname "${_stem}.lib" \) 2>/dev/null > "$_listf" || true
        while IFS= read -r _cand; do
            [ -n "$_cand" ] || continue
            _got=$(file_sha256 "$_cand")
            if [ "$_got" = "$_want" ]; then
                printf '%s\n' "$_cand"
                return 0
            fi
            _wrong="$_wrong $_cand($_got)"
        done < "$_listf"
    done
    if [ -n "$_wrong" ]; then
        echo "error: kit library $_file expected sha256 $_want, found mismatched:$_wrong" >&2
    else
        echo "error: kit library $_file (sha256 $_want) not found (set PSYQ_ROOTS or LIB_DIR)" >&2
    fi
    return 1
}

read_u32_le() {
    _ru_f="$1" _ru_off="$2"
    dd if="$_ru_f" bs=1 skip="$_ru_off" count=4 2>/dev/null | LC_ALL=C od -An -tx1 -v | awk '
    BEGIN { hex = "0123456789ABCDEF" }
    {
        for (i=1; i<=NF; i++) {
            s = toupper($i)
            b[n++] = (index(hex, substr(s,1,1))-1)*16 + (index(hex, substr(s,2,1))-1)
        }
    }
    END { printf "%.0f\n", b[0] + b[1]*256 + b[2]*65536 + b[3]*16777216 }
    '
}

extract_slice() {
    # sh has no locals: names of its own, so a caller's `_out` stays its own.
    _xs_in="$1" _xs_off="$2" _xs_sz="$3" _xs_out="$4"
    if [ "$_xs_sz" -eq 0 ]; then
        : > "$_xs_out"
        return 0
    fi
    _xs_bs=4096
    _xs_full=$((_xs_off / _xs_bs))
    _xs_rem=$((_xs_off % _xs_bs))
    if [ "$_xs_rem" -eq 0 ] && [ $((_xs_sz % _xs_bs)) -eq 0 ]; then
        dd if="$_xs_in" of="$_xs_out" bs="$_xs_bs" skip="$_xs_full" count=$((_xs_sz / _xs_bs)) 2>/dev/null
    else
        dd if="$_xs_in" of="$_xs_out" bs=1 skip="$_xs_off" count="$_xs_sz" 2>/dev/null
    fi
}

hex_to_dec() {
    awk -v h="$1" 'BEGIN {
        hex = "0123456789ABCDEF"
        sub(/^0[xX]/, "", h); h = toupper(h); v = 0
        for (i=1; i<=length(h); i++) v = v*16 + index(hex, substr(h,i,1)) - 1
        printf "%.0f\n", v
    }'
}

# Parse SN LNK v2 object -> EXP, DEF, COM, REF, SEC, PLACEHOLDER lines
inspect_sn_obj() {
    LC_ALL=C od -An -tx1 -v "$1" | LC_ALL=C awk '
    BEGIN {
        hex = "0123456789ABCDEF"
        for (i=0; i<16; i++) h[substr(hex, i+1, 1)] = i
        n = 0
    }
    function hb(s) { s = toupper(s); return h[substr(s,1,1)]*16 + h[substr(s,2,1)] }
    function u16(p) { return b[p] + b[p+1]*256 }
    function u32(p) { return b[p] + b[p+1]*256 + b[p+2]*65536 + b[p+3]*16777216 }
    function pstr(p,   len, s, k) {
        len = b[p]; s = ""
        for (k=1; k<=len; k++) s = s sprintf("%c", b[p+k])
        pstr_next = p + 1 + len
        return s
    }
    function skip_expr(p,   op) {
        op = b[p]; p++
        if (op == 0) return p + 4
        if (op <= 24) return p + 2
        p = skip_expr(p)
        return skip_expr(p)
    }
    { for (i=1; i<=NF; i++) b[n++] = hb($i) }
    END {
        if (n < 4 || b[0] != 76 || b[1] != 78 || b[2] != 75 || b[3] != 2) exit 1
        p = 4; cur_sec = -1; has_ph = 0; nexp = 0; nsec = 0
        while (p < n) {
            tag = b[p]; p++
            if (tag == 0) break
            else if (tag == 2) {
                len = u16(p); p += 2
                if (cur_sec in sec_name && sec_name[cur_sec] == ".text") {
                    base = sec_sz[cur_sec]
                    for (off = 0; off + 4 <= len; off++) {
                        if ((base + off) % 4 == 0) {
                            w = u32(p + off)
                            if (int(w / 67108864) == 0 && (w % 64) == 63) has_ph = 1
                        }
                    }
                }
                if (cur_sec in sec_sz) sec_sz[cur_sec] += len
                p += len
            }
            else if (tag == 4) { p += 6 }
            else if (tag == 6) { cur_sec = u16(p); p += 2 }
            else if (tag == 8) { sz = u32(p); p += 4; if (cur_sec in sec_sz) sec_sz[cur_sec] += sz }
            else if (tag == 10) { p += 3; p = skip_expr(p) }
            else if (tag == 12) {
                sec = u16(p+2); nm = pstr(p+8); p = pstr_next
                exp_kind[++nexp] = "XDEF"; exp_name[nexp] = nm
                def_sec[nexp] = sec
            }
            else if (tag == 14) { nm = pstr(p+2); p = pstr_next; refs[++nref] = nm }
            else if (tag == 16) {
                sym = u16(p); nm = pstr(p+5); p = pstr_next
                sec_name[sym] = nm; sec_sz[sym] = 0; sec_ord[++nsec] = sym
            }
            else if (tag == 18 || tag == 40) { pstr(p+6); p = pstr_next }
            else if (tag == 20) { pstr(p+3); p = pstr_next }
            else if (tag == 22 || tag == 24 || tag == 26 || tag == 42) { p = skip_expr(p); p += 2 }
            else if (tag == 28) { pstr(p+2); p = pstr_next }
            else if (tag == 30) { p += 6 }
            else if (tag == 32) { p += 4 }
            else if (tag == 34) { }
            else if (tag == 36) { p += 1 }
            else if (tag == 38) { p += 2 }
            else if (tag == 44) { p += 3 }
            else if (tag == 46) { p += 1 }
            else if (tag == 48) {
                sec = u16(p+2); sz = u32(p+4); nm = pstr(p+8); p = pstr_next
                exp_kind[++nexp] = "XBSS"; exp_name[nexp] = nm
                com_sec[nexp] = sec; com_sz[nexp] = sz
            }
            else if (tag == 50 || tag == 60) { p += 2 }
            else if (tag == 52) { p += 3 }
            else if (tag == 54) { p += 4 }
            else if (tag == 56) { p += 6 }
            else if (tag == 58) { p += 8 }
            else if (tag == 62 || tag == 64 || tag == 66 || tag == 72) { p = skip_expr(p); p += 4 }
            else if (tag == 68) { p += 11 }
            else if (tag == 70) { p += 10 }
            else if (tag == 74) { pstr(p+24); p = pstr_next }
            else if (tag == 76 || tag == 78 || tag == 80) { p += 10 }
            else if (tag == 82) { pstr(p+14); p = pstr_next }
            else if (tag == 84) {
                nd = u16(p+14); p += 16 + nd*4
                pstr(p); p = pstr_next
                pstr(p); p = pstr_next
            }
            else exit 2
        }
        for (i=1; i<=nexp; i++) {
            print "EXP\t" exp_kind[i] "\t" exp_name[i]
            if (exp_kind[i] == "XDEF") print "DEF\t" sec_name[def_sec[i]] "\t" exp_name[i]
            else print "COM\t" sec_name[com_sec[i]] "\t" com_sz[i] "\t" exp_name[i]
        }
        for (i=1; i<=nref; i++) print "REF\t" refs[i]
        for (i=1; i<=nsec; i++) print "SEC\t" sec_name[sec_ord[i]] "\t" sec_sz[sec_ord[i]]
        if (has_ph) print "PLACEHOLDER"
    }'
}

# Pack SN LIB v1 archive (plain or marked commons). Skips 0-XDEF modules unless
# an explicit export override is supplied.
pack_lib_fast() {
    _out="$1" _mode="$2" _spec="$3"
    printf 'LIB\001' > "$_out"
    while IFS="$(printf '\t')" read -r _stem _obj _meta _expov; do
        [ -n "$_stem" ] || continue
        if [ "$_expov" = "-" ] || [ -z "$_expov" ]; then
            grep -q '^EXP	XDEF	' "$_meta" || continue
        fi
        _objsz=$(wc -c < "$_obj" | tr -d ' \r\n')
        if [ "$_expov" != "-" ] && [ -n "$_expov" ]; then
            printf '%s\n' "$_expov"
        else
            awk -F '\t' -v mode="$_mode" '$1=="EXP" { print ($2=="XBSS" && mode=="marked" ? "C" : "D") "\t" $3 }' "$_meta"
        fi | LC_ALL=C awk -F '\t' -v stem="$_stem" -v objsz="$_objsz" '
        BEGIN {
            ascii = " !\"#$%&'\''()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~"
            s = toupper(stem); while (length(s)<8) s = s " "; s = substr(s, 1, 8)
            elen = 0
        }
        NF >= 2 {
            nm = $2; nl = length(nm)
            if ($1 == "C") { e[elen++] = nl + 1; e[elen++] = 0 }
            else { e[elen++] = nl }
            for (k=1; k<=nl; k++) e[elen++] = index(ascii, substr(nm, k, 1)) + 31
        }
        END {
            e[elen++] = 0
            hl = 20 + elen; ent = hl + objsz
            printf "%s%c%c%c%c", s, 0, 0, 0, 0
            printf "%c%c%c%c", hl%256, int(hl/256)%256, int(hl/65536)%256, int(hl/16777216)%256
            printf "%c%c%c%c", ent%256, int(ent/256)%256, int(ent/65536)%256, int(ent/16777216)%256
            for (i=0; i<elen; i++) printf "%c", e[i]
        }
        ' >> "$_out"
        cat "$_obj" >> "$_out"
    done < "$_spec"
}

# Convert PSYLINK CPE to PS-X EXE (1-pass pure POSIX awk)
cpe_to_exe_fast() {
    _cpe="$1" _exe="$2" _marker="$3"
    LC_ALL=C od -An -tx1 -v "$_cpe" | LC_ALL=C awk -v marker="$_marker" '
    BEGIN {
        hex = "0123456789ABCDEF"
        for (i=0; i<16; i++) h[substr(hex, i+1, 1)] = i
        n = 0; low = 4294967295; high = 0; pc = -1
        ascii = " !\"#$%&'\''()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~"
    }
    function hb(s) { s = toupper(s); return h[substr(s,1,1)]*16 + h[substr(s,2,1)] }
    function u16(p) { return b[p] + b[p+1]*256 }
    function u32(p) { return b[p] + b[p+1]*256 + b[p+2]*65536 + b[p+3]*16777216 }
    function put32(arr, off, v) {
        arr[off] = v % 256; arr[off+1] = int(v / 256) % 256
        arr[off+2] = int(v / 65536) % 256; arr[off+3] = int(v / 16777216) % 256
    }
    { for (i=1; i<=NF; i++) b[n++] = hb($i) }
    END {
        if (n < 4 || b[0]!=67 || b[1]!=80 || b[2]!=69 || b[3]!=1) exit 1
        p = 4; nl = 0
        while (p < n) {
            t = b[p]; p++
            if (t == 0) break
            else if (t == 1) {
                a = u32(p); l = u32(p+4); p += 8
                if (l > 0) {
                    if (a < low) low = a
                    if (a + l > high) high = a + l
                    lf[++nl] = p; la[nl] = a; ll[nl] = l
                }
                p += l
            }
            else if (t == 2) p += 4
            else if (t == 3) { reg = u16(p); val = u32(p+2); p += 6; if (reg == 144) pc = val }
            else if (t == 4) p += 4
            else if (t == 5) p += 3
            else if (t == 6) p += 5
            else if (t == 7) p += 4
            else if (t == 8) p += 1
            else exit 1
        }
        sz = int((high - low + 2047) / 2048) * 2048
        for (i=0; i<2048; i++) hdr[i] = 0
        m = "PS-X EXE"
        for (i=1; i<=length(m); i++) hdr[i-1] = index(ascii, substr(m,i,1)) + 31
        put32(hdr, 16, pc); put32(hdr, 24, low); put32(hdr, 28, sz); put32(hdr, 48, 2149580784)
        for (i=1; i<=length(marker); i++) hdr[76 + i - 1] = index(ascii, substr(marker,i,1)) + 31
        for (i=0; i<2048; i++) printf "%c", hdr[i]
        for (i=1; i<=nl; i++) {
            off = la[i] - low; src = lf[i]; len = ll[i]
            for (k=0; k<len; k++) img[off + k] = b[src + k]
        }
        for (i=0; i<sz; i++) printf "%c", (i in img ? img[i] : 0)
    }
    ' > "$_exe"
}

# Envelope the GNU linker's loaded sections, as ps1-build/gnu/image.rs does.
# Inspect the header and section table only; copy payloads as binary ranges.
ecoff_to_exe() (
    set -e
    _input="$1" _output="$2" _region="$3"
    _plan="${_output}.sections"
    _bytes=$(LC_ALL=C wc -c < "$_input" | tr -d ' \t\r\n')
    _count=$(LC_ALL=C od -An -tu1 -N4 "$_input" |
        LC_ALL=C awk 'NF == 4 {
            if ($1 == 1) printf "%d", 256 * $3 + $4
            else printf "%d", $3 + 256 * $4
        }')
    [ -n "$_count" ] || exit 1
    _limit=$((76 + 40 * _count))
    [ "$_bytes" -ge "$_limit" ] || exit 1
    LC_ALL=C od -An -v -tu1 -N"$_limit" "$_input" |
        LC_ALL=C awk -v bytes="$_bytes" -v limit="$_limit" '
        function u16(p) { return big ? 256*b[p] + b[p+1] : b[p] + 256*b[p+1] }
        function u32(p) { return big ? 65536*u16(p) + u16(p+2) : u16(p) + 65536*u16(p+2) }
        { for (i=1; i<=NF; i++) b[n++] = $i }
        END {
            big = b[0] == 1
            magic = u16(0)
            if (n != limit || (magic != 354 && magic != 358 && magic != 322) ||
                u16(16) != 56 || int(u16(18)/2)%2 != 1 ||
                76 + 40*u16(2) != limit) exit 1
            base = u32(40); high = 0
            for (p=76; p<limit; p+=40) {
                addr = u32(p+12); size = u32(p+16); off = u32(p+20); f = u32(p+36)
                if (!size || int(f/128)%2 || int(f/1024)%2) continue
                if (addr < base || addr+size > 4294967296 || off < limit ||
                    off+size > bytes) exit 1
                start = addr-base; end = start+size
                if (end > high) high = end
                printf "%.0f %.0f %.0f\n", start, off, size
            }
            padded = int((high+2047)/2048)*2048
            if (padded > 16777216 || base+padded > 4294967296) exit 1
            printf "H %.0f %.0f %.0f %.0f\n", u32(36), u32(72), base, padded
        }' > "$_plan" || exit 1
    _meta=$(sed -n 's/^H //p' "$_plan")
    [ -n "$_meta" ] || exit 1
    # Decimal metadata is produced above, not obtained from an input string.
    set -- $_meta
    _body="$4" _markersz=$(printf '%s' "$_region" | LC_ALL=C wc -c | tr -d ' \t\r\n')
    [ "$_markersz" -lt 1972 ] || exit 1
    LC_ALL=C awk -v pc="$1" -v gp="$2" -v base="$3" -v size="$4" '
        function le(v) {
            printf "%c%c%c%c", v%256, int(v/256)%256, int(v/65536)%256, int(v/16777216)%256
        }
        BEGIN {
            printf "PS-X EXE"; le(0); le(0); le(pc); le(gp); le(base); le(size)
            for (i=32; i<76; i++) printf "%c", 0
        }' > "$_output" || exit 1
    printf '%s' "$_region" >> "$_output" || exit 1
    dd if=/dev/zero bs=1 count=$((1972 - _markersz)) 2>/dev/null >> "$_output" || exit 1

    sed '/^H /d' "$_plan" | LC_ALL=C sort -n > "${_plan}.sorted" || exit 1
    # GNU dd can use byte counts with large I/O; the stock POSIX fallback has
    # the same semantics on hosts without those flags.
    _fast=0
    if dd if=/dev/null of=/dev/null bs=65536 count=0 iflag=skip_bytes,count_bytes 2>/dev/null; then
        _fast=1
    fi
    _pos=0
    while read -r _start _offset _size; do
        [ "$_start" -ge "$_pos" ] || exit 1
        _gap=$((_start - _pos))
        if [ "$_gap" -ne 0 ]; then
            dd if=/dev/zero bs=2048 count=$((_gap / 2048)) 2>/dev/null >> "$_output" || exit 1
            dd if=/dev/zero bs=1 count=$((_gap % 2048)) 2>/dev/null >> "$_output" || exit 1
        fi
        if [ "$_fast" = 1 ]; then
            dd if="$_input" bs=65536 skip="$_offset" count="$_size" iflag=skip_bytes,count_bytes 2>/dev/null >> "$_output" || exit 1
        else
            dd if="$_input" bs=1 skip="$_offset" count="$_size" 2>/dev/null >> "$_output" || exit 1
        fi
        _pos=$((_start + _size))
    done < "${_plan}.sorted"
    _gap=$((_body - _pos))
    dd if=/dev/zero bs=2048 count=$((_gap / 2048)) 2>/dev/null >> "$_output" || exit 1
    dd if=/dev/zero bs=1 count=$((_gap % 2048)) 2>/dev/null >> "$_output" || exit 1
    [ "$(LC_ALL=C wc -c < "$_output" | tr -d ' \t\r\n')" -eq $((2048 + _body)) ] || exit 1
    rm -f "$_plan" "${_plan}.sorted"
)

# Build the exact shared compressor with the host compiler once per invocation.
# No unpacking stub, target toolchain or original binary is part of this helper.
PSLZ_WORDS=
prepare_pslz_words() {
    [ -z "$PSLZ_WORDS" ] || return 0
    _pslz_dir="$BUILD_DIR/pslz"
    mkdir -p "$_pslz_dir"
    cat > "$_pslz_dir/compress.rs" <<'PSLZ_COMPRESSOR_SOURCE'
//! Exact PSLZ byte stream and packed-layout math, shared with standalone proof.
use super::HEADER_SIZE;

/// Bytes of descriptor and stub the stub copies, the descriptor's sixth word.
pub(super) const STUB_SIZE: u32 = 0x18c;

/// The farthest a match reaches: a two-byte distance's 15 bits, plus one.
pub(super) const WINDOW: usize = 0x8000;
pub(super) const LONGEST: usize = 258;
/// The packer's search: earlier positions sharing the next two bytes, nearest first,
/// at most 128 of them, 32 after a match of 8 or more, ending at a match of 128.
const CHAIN: usize = 128;
const CHAIN_AFTER_GOOD: usize = 32;
const GOOD: usize = 8;
const NICE: usize = 128;
/// A three-byte match is taken only within a one-byte distance.
const SHORT_REACH: usize = 0x80;

fn match_length(r: &[u8], at: usize, candidate: usize, cap: usize) -> usize {
    // The hash-chain key is exactly the first two bytes of each slice.
    // Compare subsequent bytes in order; little-endian XOR finds the first
    // difference even on a big-endian host or where the two slices overlap.
    let a = &r[at + 2..at + cap];
    let b = &r[candidate + 2..candidate + cap];
    let (a, tail_a) = a.as_chunks::<8>();
    let (b, tail_b) = b.as_chunks::<8>();
    for (n, (a, b)) in a.iter().zip(b).enumerate() {
        let different = u64::from_le_bytes(*a) ^ u64::from_le_bytes(*b);
        if different != 0 {
            return 2 + n * 8 + different.trailing_zeros() as usize / 8;
        }
    }
    2 + a.len() * 8
        + tail_a
            .iter()
            .zip(tail_b)
            .take_while(|(a, b)| a == b)
            .count()
}

/// The stream as the stub reads it (descending), written ascending from the
/// image's last byte: greedy, at each byte the longest earlier match of 3 to 258
/// bytes found by the packer's search (`CHAIN`), the nearest of equally long
/// ones, a three-byte one only within 128 bytes, else a literal; unused flag bits
/// are zero.
pub(super) fn compress(body: &[u8]) -> Vec<u8> {
    const NIL: u32 = u32::MAX;
    let r: Vec<u8> = body.iter().rev().copied().collect();
    let n = r.len();
    let key = |at: usize| usize::from(r[at]) << 8 | usize::from(r[at + 1]);
    let mut head = vec![NIL; 1 << 16];
    // Only candidates in the last WINDOW bytes have predecessors read.
    // A slot at exactly WINDOW distance is still live: the current position
    // has not yet been inserted. Keep only this power-of-two ring.
    let mut prev = vec![NIL; n.min(WINDOW)];
    let slot = |pos: usize| pos & (WINDOW - 1);
    let mut out = Vec::with_capacity(n);
    let (mut flags_at, mut items) = (0, 8);
    let (mut pos, mut inserted, mut last) = (0, 0, 0);
    while pos < n {
        while inserted < pos {
            if inserted + 1 < n {
                let k = key(inserted);
                prev[slot(inserted)] = head[k];
                head[k] = inserted as u32;
            }
            inserted += 1;
        }
        let cap = LONGEST.min(n - pos);
        let (mut length, mut distance) = (2, 0);
        if cap >= 3 {
            let mut budget = if last >= GOOD {
                CHAIN_AFTER_GOOD
            } else {
                CHAIN
            };
            let mut candidate = head[key(pos)];
            while candidate != NIL && budget > 0 {
                let c = candidate as usize;
                if pos - c > WINDOW {
                    break;
                }
                // A tie keeps the nearer candidate already selected. If
                // this byte differs, the candidate cannot beat that length.
                if r[pos + length] == r[c + length] {
                    let m = match_length(&r, pos, c, cap);
                    if m > length {
                        (length, distance) = (m, pos - c);
                        if m >= NICE.min(cap) {
                            break;
                        }
                    }
                }
                budget -= 1;
                candidate = prev[slot(c)];
            }
        }
        if items == 8 {
            flags_at = out.len();
            out.push(0);
            items = 0;
        }
        if length >= 3 && !(length == 3 && distance > SHORT_REACH) {
            out[flags_at] |= 1 << items;
            out.push((length - 3) as u8);
            let d = distance - 1;
            if d < 0x80 {
                out.push(d as u8);
            } else {
                out.push(((d >> 8) as u8) | 0x80);
                out.push(d as u8);
            }
            pos += length;
            last = length;
        } else {
            out.push(r[pos]);
            pos += 1;
            last = 0;
        }
        items += 1;
    }
    out.reverse();
    out
}

pub(super) struct Layout {
    pub(super) descriptor: usize,
    pub(super) stub_end: usize,
    pub(super) words: [u32; 2],
}

/// Compute where the descriptor starts and the two words retained by unpack.
/// The stub copies its own length rounded to 16 bytes to the unpacked end.
pub(super) fn layout(stream_len: usize, body_len: usize) -> Option<Layout> {
    let descriptor = stream_len.checked_next_multiple_of(4)?;
    if descriptor.checked_add((STUB_SIZE as usize).next_multiple_of(16))? > body_len {
        return None;
    }
    let stub_end = descriptor.checked_add(STUB_SIZE as usize)?;
    Some(Layout {
        descriptor,
        stub_end,
        words: [
            HEADER_SIZE as u32,
            HEADER_SIZE.checked_add(stub_end)?.try_into().ok()?,
        ],
    })
}
PSLZ_COMPRESSOR_SOURCE
    cat > "$_pslz_dir/main.rs" <<'PSLZ_ENTRY_SOURCE'
// Entrypoint assembled with the exact ps1-core PSLZ compressor at export time.
use std::fs::OpenOptions;
use std::io::{self, Read, Seek, SeekFrom, Write};

const HEADER_SIZE: usize = 0x800;
const MAX_BODY: usize = 16 * 1024 * 1024;
#[allow(dead_code)] // This entrypoint only needs the layout words.
mod compress;

fn invalid(msg: &str) -> io::Error {
    io::Error::new(io::ErrorKind::InvalidData, msg)
}

fn stamp(path: &std::ffi::OsStr) -> io::Result<()> {
    let mut file = OpenOptions::new().read(true).write(true).open(path)?;
    let mut header = [0u8; HEADER_SIZE];
    file.read_exact(&mut header)?;
    let word = |at| u32::from_le_bytes(header[at..at + 4].try_into().unwrap());
    let body_len = word(0x1c) as usize;
    if &header[..8] != b"PS-X EXE"
        || body_len == 0
        || body_len > MAX_BODY
        || body_len % HEADER_SIZE != 0
        || file.metadata()?.len() != (HEADER_SIZE + body_len) as u64
        || word(0x20) != 0
        || word(0x24) != 0
    {
        return Err(invalid("invalid unpacked PS-X EXE image for PSLZ"));
    }
    let mut body = vec![0; body_len];
    file.read_exact(&mut body)?;
    let stream = compress::compress(&body);
    let Some(layout) = compress::layout(stream.len(), body_len) else {
        return Err(invalid("packed text does not fit below the unpacked end"));
    };
    let mut stamp = [0u8; 8];
    for (i, value) in layout.words.into_iter().enumerate() {
        let prior = word(8 + i * 4);
        if prior != 0 && prior != value {
            return Err(invalid("unpacked PS-X EXE contains a conflicting PSLZ word"));
        }
        stamp[i * 4..i * 4 + 4].copy_from_slice(&value.to_le_bytes());
    }
    file.seek(SeekFrom::Start(8))?;
    file.write_all(&stamp)
}

fn main() {
    let mut args = std::env::args_os().skip(1);
    let Some(path) = args.next().filter(|_| args.next().is_none()) else {
        eprintln!("usage: pslz-words UNPACKED_PSX_EXE");
        std::process::exit(2);
    };
    if let Err(error) = stamp(&path) {
        eprintln!("error: PSLZ header: {error}");
        std::process::exit(1);
    }
}
PSLZ_ENTRY_SOURCE
    PSLZ_WORDS="$_pslz_dir/pslz-words.exe"
    if ! "${RUSTC:-rustc}" --edition=2021 -O "$(host_path "$_pslz_dir/main.rs")" -o "$(host_path "$PSLZ_WORDS")"; then
        echo "error: PSLZ verification requires rustc 1.88 or newer and a host linker" >&2
        exit 1
    fi
}

emit_asset_inc() {
    _raw="$1" _out="$2" _layout="$3"
    LC_ALL=C od -An -tx1 -v "$_raw" | awk -v layout="$_layout" '
    BEGIN {
        hex = "0123456789ABCDEF"
        for (i=0; i<16; i++) h[substr(hex, i+1, 1)] = i
        n = 0; row_el = 0
        if (index(layout, ", rows of ") > 0) {
            split(layout, rp, ", rows of ")
            layout = rp[1]; row_el = rp[2] + 0
        }
        lang = "c"
        if (substr(layout, 1, 8) == "asm_psx ") { lang = "asm_psx"; layout = substr(layout, 9) }
        else if (substr(layout, 1, 4) == "asm ") { lang = "asm"; layout = substr(layout, 5) }
        split(layout, lp, " ")
        elem = lp[1]; endi = lp[2]
        w = (elem == "u8" || elem == "s8") ? 1 : ((elem == "u16" || elem == "s16") ? 2 : 4)
        cols = (w == 1) ? 16 : ((w == 2) ? 8 : 4)
    }
    function hb(s) { s = toupper(s); return h[substr(s,1,1)]*16 + h[substr(s,2,1)] }
    function fmt(v) {
        if (lang == "asm_psx") {
            if (w == 1) return sprintf("$%02X", v)
            if (w == 2) return sprintf("$%04X", v)
            return sprintf("$%08X", v)
        }
        if (w == 1) return sprintf("0x%02X", v)
        if (w == 2) return sprintf("0x%04X", v)
        return sprintf("0x%08X", v)
    }
    { for (i=1; i<=NF; i++) b[n++] = hb($i) }
    END {
        nel = int(n / w)
        for (i=0; i<nel; i++) {
            p = i * w
            if (w == 1) val = b[p]
            else if (w == 2) val = (endi == "big-endian") ? (b[p]*256 + b[p+1]) : (b[p] + b[p+1]*256)
            else val = (endi == "big-endian") ? (b[p]*16777216 + b[p+1]*65536 + b[p+2]*256 + b[p+3]) : (b[p] + b[p+1]*256 + b[p+2]*65536 + b[p+3]*16777216)
            els[i] = fmt(val)
        }
        if (lang == "c") {
            if (row_el > 0) {
                for (r=0; r<nel; r+=row_el) {
                    printf "    { "
                    for (j=0; j<row_el && r+j<nel; j++) printf "%s%s", (j>0?", ":""), els[r+j]
                    printf " }%s\n", (r+row_el<nel ? "," : "")
                }
            } else {
                for (i=0; i<nel; i+=cols) {
                    printf "    "
                    for (j=0; j<cols && i+j<nel; j++) {
                        sep = (j>0 ? ", " : "")
                        printf "%s%s", sep, els[i+j]
                    }
                    printf "%s\n", (i+cols<nel ? "," : "")
                }
            }
        } else {
            dir = (lang == "asm_psx") ? (w==1 ? "db" : (w==2 ? "dh" : "dw")) : (w==1 ? ".byte" : (w==2 ? ".half" : ".word"))
            for (i=0; i<nel; i+=cols) {
                printf "\t%s\t", dir
                for (j=0; j<cols && i+j<nel; j++) printf "%s%s", (j>0?", ":""), els[i+j]
                printf "\n"
            }
        }
    }' > "$_out"
}

materialize_assets() {
    _prog="$1" _exe="$2"
    [ -f "$CONFIG_DIR/assets.tsv" ] || return 0
    _taddr=$(read_u32_le "$_exe" 24)
    awk -F '\t' -v p="$_prog" '!/^#/ && $1!="include" && NF>=10 && $4==p { print $1 "\t" $5 "\t" $6 "\t" $8 "\t" $10 }' "$CONFIG_DIR/assets.tsv" > "$BUILD_DIR/tmp/assets.list"
    while IFS="$(printf '\t')" read -r _inc _addr _sz _asha _layout; do
        [ -n "$_inc" ] || continue
        _dec=$(hex_to_dec "$_addr")
        _off=$((2048 + _dec - _taddr))
        mkdir -p "$BUILD_DIR/gen/$(dirname "$_inc")"
        _raw="$BUILD_DIR/tmp/asset.bin"
        extract_slice "$_exe" "$_off" "$_sz" "$_raw"
        _got=$(file_sha256 "$_raw")
        [ "$_got" = "$_asha" ] || { echo "error: asset $_inc sha256 $_got != $_asha" >&2; exit 1; }
        emit_asset_inc "$_raw" "$BUILD_DIR/gen/$_inc" "$_layout"
    done < "$BUILD_DIR/tmp/assets.list"
}

H_GEN="$(host_path "$BUILD_DIR/gen")"
H_SDK="$(host_path "$SDK_INC")"

compile_c() {
    _src="$1" _out="$2" _cc1="$3" _cc1os="$4" _cflags="$5" _as="$6" _asos="$7" _div="$8" _pflag="$9"
    shift 9
    _def="$1" _hinc="$2"
    _w="$BUILD_DIR/work"
    _sdir="$(host_path "$(dirname "$_src")")"
    _gflag=$(printf '%s\n' "$_cflags" | awk '{for(i=1;i<=NF;i++) if($i~/^-G[0-9]+$/) print $i}')
    _opt_def=""
    case " $_cflags " in *" -O0 "*) ;; *) _opt_def="-D__OPTIMIZE__" ;; esac
    _dflag=""
    [ "$_def" = "-" ] || for _d in $_def; do _dflag="$_dflag -D$_d"; done
    _divflag=""
    [ "$_div" = "no" ] && _divflag="-0"
    _as_p=""
    [ "$_pflag" = "yes" ] && _as_p="-P"
    (
        cd "$_w"
        if [ "$_cc1os" = "direct" ]; then
            # shellcheck disable=SC2086
            run_direct_cc "$_cc1" -c $_cflags $_dflag "-I${_sdir}" "-I${_hinc}" "-I${H_GEN}" "-I${H_SDK}" "$_src" -o "out.obj"
            cp "out.obj" "$_out"
            : > "${_out}.meta"
            exit 0
        fi
        case "$_cc1os" in
            external-cc:*)
                # shellcheck disable=SC2086
                run_external_tool "$_cc1" "${_cc1os#external-cc:}" -c $_cflags $_dflag "-I${_sdir}" "-I${_hinc}" "-I${H_GEN}" "-I${H_SDK}" "$_src" -o "out.obj"
                cp "out.obj" "$_out"
                : > "${_out}.meta"
                exit 0
                ;;
        esac
        # shellcheck disable=SC2086
        run_win32 "$T_CPP" -undef -lang-c \
            -D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx \
            -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_C -DLANGUAGE_C \
            $_opt_def $_dflag \
            "-I${_sdir}/" "-I${_hinc}/" "-I${H_GEN}/" "-I${H_SDK}/" \
            "$(host_path "$_src")" "in.i"
        case "$_cc1os" in
            external:*)
                # shellcheck disable=SC2086
                run_external_tool "$_cc1" "${_cc1os#external:}" -quiet $_cflags "in.i" -o "in.s"
                ;;
            *)
                # shellcheck disable=SC2086
                run_tool "$_cc1os" "$_cc1" -quiet $_cflags "in.i" -o "in.s"
                ;;
        esac
        case "$_asos" in
            gnu-as)
                _gas="${GNU_AS:-mipsel-unknown-elf-as}"
                # shellcheck disable=SC2086
                "$_gas" -EL -mips1 $_gflag "in.s" -o "out.obj"
                cp "out.obj" "$_out"
                : > "${_out}.meta"
                exit 0
                ;;
            external:*)
                # shellcheck disable=SC2086
                run_external_tool "$_as" "${_asos#external:}" -EL -mips1 $_gflag "in.s" -o "out.obj"
                cp "out.obj" "$_out"
                : > "${_out}.meta"
                exit 0
                ;;
        esac
        # shellcheck disable=SC2086
        run_tool "$_asos" "$_as" -q $_as_p $_gflag $_divflag "in.s" -o "out.obj"
        inspect_sn_obj "out.obj" > "out.meta"
        if [ -n "$T_DMPSX" ] && grep -q '^PLACEHOLDER' "out.meta"; then
            run_win32 "$T_DMPSX" "out.obj" -b >/dev/null
            inspect_sn_obj "out.obj" > "out.meta"
        fi
        cp "out.obj" "$_out"
        cp "out.meta" "${_out}.meta"
    )
}

assemble_s() {
    _src="$1" _out="$2" _as="$3" _asos="$4" _cflags="$5" _div="$6" _pflag="$7" _def="$8" _hinc="$9"
    _w="$BUILD_DIR/work"
    _sdir="$(host_path "$(dirname "$_src")")"
    _gflag=$(printf '%s\n' "$_cflags" | awk '{for(i=1;i<=NF;i++) if($i~/^-G[0-9]+$/) print $i}')
    _opt_def=""
    case " $_cflags " in *" -O0 "*) ;; *) _opt_def="-D__OPTIMIZE__" ;; esac
    _divflag=""
    [ "$_div" = "no" ] && _divflag="-0"
    _as_p=""
    [ "$_pflag" = "yes" ] && _as_p="-P"
    (
        cd "$_w"
        cp "$_src" "raw.s"
        _in="raw.s"
        if grep -Eq '^[[:space:]]*#[[:space:]]*(include|define|undef|if|ifdef|ifndef|elif|else|endif)\b' "raw.s"; then
            _dflag=""
            [ "$_def" = "-" ] || for _d in $_def; do _dflag="$_dflag -D$_d"; done
            # shellcheck disable=SC2086
            run_win32 "$T_CPP" -undef -lang-asm -traditional -P \
                -D__GNUC__=2 -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx \
                -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_ASSEMBLY -DLANGUAGE_ASSEMBLY \
                $_opt_def $_dflag \
                "-I${_sdir}/" "-I${_hinc}/" "-I${H_GEN}/" "-I${H_SDK}/" \
                "raw.s" "pp.s"
            _in="pp.s"
        fi
        if [ -z "$T_ASMPSX" ] || grep -Eiq '^[[:space:]]*\.globl\b' "$_in"; then
            case "$_asos" in
                gnu-as)
                    _gas="${GNU_AS:-mipsel-unknown-elf-as}"
                    # shellcheck disable=SC2086
                    "$_gas" -EL -mips1 $_gflag "$_in" -o "out.obj"
                    cp "out.obj" "$_out"
                    : > "${_out}.meta"
                    exit 0
                    ;;
                external:*)
                    # shellcheck disable=SC2086
                    run_external_tool "$_as" "${_asos#external:}" -EL -mips1 $_gflag "$_in" -o "out.obj"
                    cp "out.obj" "$_out"
                    : > "${_out}.meta"
                    exit 0
                    ;;
            esac
        fi
        if [ -z "$T_ASMPSX" ] || grep -Eiq '^[[:space:]]*\.globl\b' "$_in"; then
            # shellcheck disable=SC2086
            run_tool "$_asos" "$_as" -q $_as_p $_gflag $_divflag "$_in" -o "out.obj"
            inspect_sn_obj "out.obj" > "out.meta"
            if [ -n "$T_DMPSX" ] && grep -q '^PLACEHOLDER' "out.meta"; then
                run_win32 "$T_DMPSX" "out.obj" -b >/dev/null
                inspect_sn_obj "out.obj" > "out.meta"
            fi
        else
            _eflag=""
            [ "$_def" = "-" ] || for _d in $_def; do
                case "$_d" in
                    *=*) _eflag="${_eflag:+$_eflag }/e $_d" ;;
                    *) _eflag="${_eflag:+$_eflag }/e ${_d}=1" ;;
                esac
            done
            printf '/l /q %s /j %s /j %s /j %s /j %s %s,out.obj\r\n' "$_eflag" "$_sdir" "$_hinc" "$H_GEN" "$H_SDK" "$_in" > "asmpsx.rsp"
            run_win32 "$T_ASMPSX" "@asmpsx.rsp"
            inspect_sn_obj "out.obj" > "out.meta"
            if [ -n "$T_DMPSX" ] && grep -Eiq '^[[:space:]]*#?[[:space:]]*include\b' "raw.s" && grep -q '^PLACEHOLDER' "out.meta"; then
                run_win32 "$T_DMPSX" "out.obj" -b >/dev/null
                inspect_sn_obj "out.obj" > "out.meta"
            fi
        fi
        cp "out.obj" "$_out"
        cp "out.meta" "${_out}.meta"
    )
}

select_program_recipe() {
    case "$1" in
        *)
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            ;;
    esac
}

select_unit_recipe() {
    _uprog="$1" _upath="$2"
    case "$_upath" in
        'src/crt/libgcc2.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -fsigned-char'; R_AS='AS_ASPSX_2_67_WIN32'; R_ASOS='external:aspsx-2.67-win32'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/ext.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/ktrans.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/p00.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/p01.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/sys.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/ext_37.c')
            R_CC1='CC1_GCC_2_6_0_SONY_NEWS'; R_CC1OS='external:gcc-2.6.0-sony-news'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_NEWSOS_AS_2_11'; R_ASOS='external:newsos-as-2.11'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/prim_37.c')
            R_CC1='CC1_GCC_2_6_0_SONY_NEWS'; R_CC1OS='external:gcc-2.6.0-sony-news'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_NEWSOS_AS_2_11'; R_ASOS='external:newsos-as-2.11'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/gpu/sys_37.c')
            R_CC1='CC1_GCC_2_6_0_SONY_NEWS'; R_CC1OS='external:gcc-2.6.0-sony-news'; R_CFLAGS='-O2 -G0 -fno-builtin -fsigned-char -mmips-as -mhard-float'; R_AS='AS_NEWSOS_AS_2_11'; R_ASOS='external:newsos-as-2.11'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/libpad/padcmd.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/libpad/padentry.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/libpad/padif.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/libpad/padmain.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/libpad/padportd.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/libpad/padseqd.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/lib/libpad/waitrc2.c')
            R_CC1='CC1_GCC_2_7_2_SONY_LIB_4X'; R_CC1OS='external:gcc-2.7.2-sony-lib-4x'; R_CFLAGS='-O2 -G0 -fsigned-char -mmips-as -mhard-float'; R_AS='AS_UNIX_MIPS_AS_REORDER'; R_ASOS='external:unix-mips-as-reorder'; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/gold_silver_entries.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/default_records.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/splash_tiles.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/splash_page0.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/splash_page1.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/cd_load_poll.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/store_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/disp_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/disp_bg_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/cd_file_query.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/load_tim_block.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/ot_clear_disp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/disp_draw_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/iso_dir_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/cd_read.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/disp_reset_prim_buf.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/uint_to_bcd.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/disp_put_disp_env.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/pad_state_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/pad_decode_packet.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/state_checksum.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/random_order.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/region_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/timer_seed.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ending_movie.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/textured_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ending_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/mdec_slice_next.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/gtos_state_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/system_dat_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/gtos_state_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/xa_poll_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/disp_put_draw_env.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/disp_set_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ot_layer_add.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/disp_set_bg_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/font_putc_mono.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/font_measure_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/disp_draw_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/movie_ring_read_sector.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/cd_file_query.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/archive_read_header.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/disp_clear_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/int_to_bcd.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/font_emit_tpage.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/disp_reset_prim_buf.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/xa_check_end.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/cd_sync.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/dir_find_record.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/cd_lzss_decompress.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/disp_put_disp_env.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/cd_read.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/spu_set_cd_enable.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/player_pad_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/player_pad_decode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/gtos_state_checksum.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/pad_scan_ports.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/movie.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_block_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_block_draw_clipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/scene_mesh_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/scene_mesh_draw_clipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_exec_next.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sky_draw_mesh.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_path_spline.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/zoom_camera.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_chase_intro.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_camera.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_leading_view.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_spec_lookup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/garage_player_car_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/opponent_car_specs.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/garage_add_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_group_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ptr_list_length.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/opponent_lineup_gen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_params_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/opponent_grid_shift.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_race_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/opponent_race_entries.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_front_overhang.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_grid_place.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/input_recording_finish.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_points_log.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_points_clear.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_rank_promote.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_cars_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_standings_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_rank_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_car_models_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_prize_award.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/speed_test_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/speed_test_record.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_grid_pos.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_event_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_header_fixup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_blocks_fixup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/surface_polygon_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/time_attack_result.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/session_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/string_list_index.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/arcade_session.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gt_mode_session.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_pad_clear.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_pad_map.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_pads_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/glyph_cache_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/description_panel.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_examination_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_title.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_header_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/rear_view_mirror_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_loop.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/meter.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_buffer_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pause_menu_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/input_stream_record.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/lap_times.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/lap_result.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_selection.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_timers_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/smoke_particles_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_mesh_pool_relocate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/center_text_entries.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/split_hud.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tex_table_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tim_upload_clut.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/play_race_sfx.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_audio_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setup_value_to_level.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_file_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_build_tire_curves.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_set_transmission_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_physics_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_tires.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_wheels.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pedal_levels.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ai_lerp_by_speed.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_at_line_endpoint.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_line_pick.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_set_drive_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_update_pit_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_apply_abs.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_apply_tcs.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ai_sample_lookahead.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ai_drive_race.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_count_offtrack_wheels.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_update_progress.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_drivetrain.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_wheel_loads.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_calc_slip_angles.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/engine_init_turbo_curve.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/oval_track_distance.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/probe_wheel_surfaces.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_update_corners.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ai_catchup_slowdown.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_standings.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_apply_player_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_update_player_controls.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_wall_hit_response.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_select_gear.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_proximity.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/spu_read_gtos_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/load_system_dat.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/spu_write_gtos_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/clip_box_plane_2d.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/archive_read_header.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_build_view_rotation.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_code_by_index.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/db_find_entry_by_name.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/set_part_settings.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/load_carinf_db.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/index_packed_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/hex_dump.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/clear_ots.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/font_draw_char.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/font_string_width.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_emit_clut_swap.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/render_shadow_mesh.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/lod_table_square_dists.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gte_load_matrix_neg_y.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/video_set_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/glyph_cache_set_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/glyph_cache_kanji.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/video_apply_draw_env.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ot_register.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/xa_check_end.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/xa_sync.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/xa_set_track.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/shuffle_next.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/video_set_bg_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tim_upload_block.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_set_rot_matrix_neg_y.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_matrix_transpose.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/font_emit_tpage.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/model_relocate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/cd_file_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/cd_read_lz_sync.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/asin_fixed.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/font_render_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/font_upload_sheet.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/shuffle_fill_order.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/glyph_cache_lookup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/prim_buf_select_video.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/cd_check_xa_status.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/video_draw_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/iso_find_dir_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/cd_read_async.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/uint_to_bcd.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/video_wait_vsync.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/video_apply_disp_env.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_events.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_close_events.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_pad_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_pad_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/edc_checksum.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_driver.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_read_directory.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/spu_set_cd_audio_enable.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pad_poll_ports.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_find_file.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/heap_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/heap_alloc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/fmt_emit_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/fmt_emit_hex.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/path_resolve.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/crt_vsprintf.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/heap_split_block.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/crt_memcmp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_start.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_view.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_blocks_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sky_flat_textures.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/video_ot_last_tag.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/glyph_cache_draw_kanji_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/exit_and_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cursor_move.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cursor_hit_rects.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/garage_add_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/shop_part_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/inst_bank_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_sfx.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/license_award.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_unpack_ids.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_pack_buf.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_db_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_race_filter.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_matches_maker.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_list_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_garage_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_loading.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_move_choice.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/part_install.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/part_name.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_table_lookup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_overlay.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_command.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_buy.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_img_open.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_hit_rects.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/press_button.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_widget_alloc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_text_centered.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_card_error.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_draw_garage.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_screen_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_player_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_select.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_course_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vs_start.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/scroll_list_draw_car_row.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/scroll_list_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/scroll_list_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_draw_char.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_draw_amount_char.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_set_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_amount_width.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/find_char_code.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/font_add_tpage.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/font_print_amount.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/vram_copy_interlaced_field.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/pulse_box.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_load_open.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/buy_part.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/unfitted_power.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/compute_car_spec_summary.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/is_special_race_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_preview_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_logo_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_default_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_more_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_more_open_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_spec_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_spec_draw_fitted_parts.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_spec_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/confirm_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/special_car_command.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/check_special_event_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/check_nationality_event_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_event_trophies.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/current_car_name.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_pulse.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/hifi_overlay.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/resource_name_lookup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cursor_history_find.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_kanji_vram_cache.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_menu_resource_by_name.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_anchor.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/title_timeout.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carwash_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/race_info_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/link_area_group.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/add_page_link_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_mdec_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/build_gear_chart.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_turbo_boost_curve.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_dir_find_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_system_dat.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_spu_state_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_spu_state_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_end_screen_strips.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/find_car_db_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_carinf_db.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/part_settings_2.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_string_table_ptrs.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_open_archive_header.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/disp_draw_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/jis_to_sjis.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_glyph_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/disp_reset_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_ot_insert.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/camera_build_view_rotation.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_car_3d.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/disp_set_video_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/glyph_cache_set_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/upload_tim_block.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_convex_poly_f.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_read_async.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/disp_set_clear_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/get_carcode_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_search_file.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_read_lz_stream.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/disp_wait_vsync.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_model_mesh.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_matrix_transpose.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gte_set_rot_mat_neg_y.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_car_wheel.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/prim_buf_select_disp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/disp_put_disp_env.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/model_square_lod_dists.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/fixed_asin.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/uint_to_bcd.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/mc_events.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/compute_state_checksum.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/mc_driver.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/reset_pad_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/pad_update_buttons.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/pad_scan_ports.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_strcasecmp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/logo_draw_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_glyph_16_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_text_centered_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/unit_convert_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_more_open_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_copy_out.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/title_load_graphics.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/title_show_items.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/carcade_prepare_maker_slots.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/machine_init_maker_stats.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/machine_default_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/course_select_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/negcon_draw_pedal_gauge.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/parts_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/spu_state_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/system_data_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/spu_state_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/disp_init_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/disp_set_bg_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/ot_pool_insert.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/movie_poll_status.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/arc_load_index.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/cd_find_file.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/cd_read_callbacks.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/glyph_cache_set_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/jis_to_sjis.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/glyph_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/font_mono_putc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/font_string_width.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/xa_set_track.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_relocate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_set_clut.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_set_relocate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/camera_build_view_rotation.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_body_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_wheels_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_shadow_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/set_rot_matrix_neg_y.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/add_tpage.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/set_part_settings.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/disp_clear_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/disp_draw_ot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/movie_ring_push_sector.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/xa_get_status.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/int_to_bcd.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_code_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/load_tim_block.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/iso_find_dir_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/glyph_cache_lookup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/font_state_draw_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/xa_check_end.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/xa_stream_sync_cb.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_lod_square_dists.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/matrix_transpose.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gte_set_rot_neg_y.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_draw_unclipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_draw_clipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/wheel_mesh_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/cd_lz77_decompress.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/disp_select_prim_buf.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/fixed_asin.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/disp_put_disp_env.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/fixed_sqrt.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_events_open.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/spu_set_cd_enable.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_events_close.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/player_pad_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/player_pad_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/calc_edc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_io.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_read_dir_frames.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/pad_act_poll_all.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_find_dir_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_code_string_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/auto_load_update_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/load_tim_block_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/auto_load_update_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/load_tim_block_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/wheel_apply_matrix.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/wheel_apply_aspect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/wheel_build_matrix.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_render_pose.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_projection.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/iso_dir.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/dir_lookup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/iso_dir_sector_cb.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/wheel_world_pos.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_dir_read.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_widget_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/iso_dir_walk.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/wheel_set_world_pos.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gte_load_rot_mat_neg_y.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_block_matrix.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_record.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tex_table_load_tims.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/parts_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_rect_outline.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_fog_lut.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_more_command.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_rect_outline.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/add_rect_outline.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/frustum_cull_points.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/frustum_test_bbox.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/frustum_test_points.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/clip_poly_flat.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/clip_and_light_poly.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/clip_poly_ft.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/clip_poly_gouraud.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/confirm_open.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/fill_quad.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/add_flat_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_rect_poly.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_filled_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/add_rect_f4.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/credits_layout_build.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/qualifying_times_gen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_state_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_grid_reorder.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_cars_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_walls_intersect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_camera_events_fixup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_billboards_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/smoke_particles_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_billboard_polys.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_place.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_cars.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/update_car_physics.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/update_car_body_poses.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_lines_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_ctrl_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_build_transmission.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_update_tire_wear.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_collision_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_collision_detect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_collision_separate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_collisions.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/apply_part_commands.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_assign_asset_slots.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_speed_limit.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cursor_navigate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_list_used.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/part_list_populate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_draw_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/dispatch_race_command.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/selection_bar.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/race_info_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_link_hit_test.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/build_transmission_spec.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/compute_dyno_curve.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/apply_part_commands.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/play_opening_movie.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/draw_numeric_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/apply_part_commands.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_update_body_pose.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/glyph_rasterize_4bpp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/engine_torque_curve.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/main.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/splash.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/prim_buf_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/ot_insert.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/ot_pool_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/ot_pool_layout.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/cd_toc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/ot_pool_clear.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/ot_pool_tail.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/main.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ending.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/cd_probe.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ot_pool_setup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ot_pool_assign_buffers.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/font_load_atlas.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ot_pool_ops.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_path_linear.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/split_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_standings_sort.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ghost_replay_validate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_surface_grid_fixup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/arcade_race_result.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_session.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_group_info.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_passed.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_display.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tachometer_dial_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pause_menu_setup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/lap_counter_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_map.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_start_captions.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/start_countdown.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/reset_engine_bank_cache.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tire_temperature_level.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/catchup_boost_level.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/step_race_physics.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_line_follow.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_ctrl.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_ctrl_finish.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_lap_timing.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/physics_tables.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/curve_table_lookup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/color_code.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/load_car_models.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ot_clear_pool.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ot_pool_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ot_pool_rebuild.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/cd_toc_poll.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ot_last_tag.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/fmt_vformat.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/str_skip_token.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pause_menu_init_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_points_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_controls_decode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/find_course_sector.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_screen_init_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_state_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/garage_remove_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/sound_vsync.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_buy_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_open_offer.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_widgets.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_measure_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/insert_commas.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_kanji_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_load_draw_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_load_state_machine.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/upload_kanji_vram.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_menu_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/setup_racing_mod_preview.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/alloc_primary_ot_buffers.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_preview_set_viewport.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/rotor_count.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_spec_draw_specs.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/license_results.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/resource_name_index.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_cursor_rect_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/pad_buttons_to_dir9.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_menu_config.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/pulse_sprite.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_dispatch_frame.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/background_tim.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/set_background_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_background_tiles.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_area.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_hr.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_tr.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/set_cursor_visibility.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/send_pad_event.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_cursor.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/store_cursor_pos.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_page_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_box_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/apply_page_tag.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_bg_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_cell_read.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_align_x.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/image_wrap.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_page_tim_tex.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_page_cached_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_page_table_borders.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/measure_text_span.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/eval_engine_curve.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/end_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/find_car_color_by_key.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/get_car_color_name.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/measure_kerned_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_packed_tpage_tex.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/prim_buf_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_ot_remove.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_car_slots.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_ot_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cd_toc_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_ot_last_tag.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_kanji_text_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_layout.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_load_draw_page_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/decode_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/title_screen_run.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/disc_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/ot_pool_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/ot_pool_layout.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/font_upload_atlas.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/ot_pool_clear_buf.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/ot_pool_tail.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/fade.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_set_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/credits_roll.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_result_headings.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/catchup_params_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_car_info.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_background_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_page_anchor.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_page_tag_node.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_page_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_link_area_group.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_page_link_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/free_link_area_groups.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/free_page_anchors.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_menu_display.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_menu_ot_pools.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/free_menu_ot_pools.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/license_has_tier.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_break.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_body.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/text_align.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_select_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/main_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/start_demo_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/credits_draw_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/opponent_car_pick.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tachometer.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_objects_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/update_race_progress.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/build_wheel_surface_queries.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/update_wheel_contacts.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/update_car_suspensions.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_collision_project_corners.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_collision_resolve.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_update_telemetry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_engine_torque.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/description_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/update_wheel_offsets.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_list_dealer.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/prepare_shop_part_preview.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_icons.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_page_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_page_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cursor_save_bg.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_page_tim_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/measure_page_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/measure_text_nodes.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_banks.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fsigned-char -G0 -mmips-as -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_car_record_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/trophy_models_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gt_event_record.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_surface_query.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_result_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_start_caption.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_engines.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_menu_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_menu_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_menu_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_preview_current_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/input_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/begin_page_anchor.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_outlined_glyph.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/main.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fforce-addr -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/mdec_decode_bitstream.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_session.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_fixed_number_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_setting_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gear_chart_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/dyno_chart_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setting_slider_list_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_find_peak_slip_angle.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pause_menu_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_page_nodes.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/mdec_vlc_decode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/draw_car_stat_bars.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/scroll_menu_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_scroll_menu_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mdec_vlc_decode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/result_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pit_menu_assets.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setting_save_gear_ratios.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_list_build.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_setting_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_part_list_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/machine_select_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_display_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/option_draw_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/pad_bind_actions.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/negcon_calib_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_load_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_list_build.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_car_display.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_memory_card_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_list_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtos_mc_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_list_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_list_build_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -mhard-float -fforce-addr'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_pads.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char -fno-rerun-cse-after-loop'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/sound_driver_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/sound_driver_tick.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/sound_driver_quit.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/inst_bank_relocate.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/spu_dma_upload.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/sound_calc_pan_vol.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/sound_calc_pitch.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/voice_play.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/spu_reverb_set_mode.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/engine_sound.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sound_update.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/seq_trigger_note.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sound_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/seq_driver_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/spu_set_reverb_mode.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sound_quit.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/spu_set_reverb_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/voice_pan_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/voice_note_to_pitch.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/voice_play.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/spu_upload_samples.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/inst_bank_relocate.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/seq_fade.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/seq_play.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/seq_open.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_driver_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_voice_update.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_seq_note_on.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_seq_set_master_vol.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_seq_driver_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_set_reverb_preset.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_set_reverb_enable.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_set_reverb_vol.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_driver_quit.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/inst_bank_relocate.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_dma_upload.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/seq_bank_relocate.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_seq_control.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/seq_stop.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_pan_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_note_to_pitch.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_voice_play.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/spu_silence.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtos_voice_update.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/seq_note_on.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtos_sound_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/seq_sys_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/spu_set_reverb_mode.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/spu_set_reverb_depth.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtos_sound_quit.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/seq_stop.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/inst_bank_relocate.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/pan_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/note_to_spu_pitch.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtos_voice_play.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/seq_fade.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/voice_stop_all.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/spu_dma_upload.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/seq_set_master_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
    esac
    select_program_recipe "$_uprog"
}

select_library_recipe() {
    _lib="$1" _mod="$2"
    case "$_lib" in
        *)
            echo "error: no compiled library recipe for $_lib" >&2
            exit 1
            ;;
    esac
}

H_LIB_INC="$(host_path "$ROOT/include")"
# Build source libraries once (shared across builds)
LIB_BUILT_COUNT=0
LIB_MOD_COUNT=0
awk -F '\t' -v mode="$BUILD_MODE" \
    '!/^#/ && $1!="build" && $3!="-" && (mode=="full-source" || $4=="-") && !seen[$2 "\t" $3]++ { print $2 "\t" $3 "\t" $6 }' \
    "$CONFIG_DIR/libraries.tsv" > "$BUILD_DIR/tmp/src_libs.list"

while IFS="$(printf '\t')" read -r _lib _lst _clisting; do
    [ -n "$_lib" ] || continue
    _ldir="$(dirname "$_lst")"
    _outlib="$BUILD_DIR/libobjs/${_lib}.LIB"
    _spec="$BUILD_DIR/libobjs/${_lib}.spec"
    : > "$_spec"
    awk '!/^[[:space:]]*;/ && NF>0 { gsub(/\r/, ""); print $1 }' "$_lst" > "$BUILD_DIR/tmp/lib_members.list"
    while IFS= read -r _mobj; do
        [ -n "$_mobj" ] || continue
        _stem="${_mobj%.obj}"
        _mname=$(basename "$_stem")
        _flat=$(printf '%s' "$_stem" | tr '/\\' '__')
        _dst="$BUILD_DIR/libobjs/${_lib}_${_flat}.obj"
        select_library_recipe "$_lib" "$(printf '%s' "$_mname" | tr '[:lower:]' '[:upper:]')"
        if [ -f "$ROOT/$_ldir/${_stem}.c" ]; then
            compile_c "$ROOT/$_ldir/${_stem}.c" "$_dst" "$R_CC1" "$R_CC1OS" "$R_CFLAGS" "$R_AS" "$R_ASOS" "$R_DIV" "$R_PFLAG" "-" "$H_LIB_INC"
        elif [ -f "$ROOT/$_ldir/${_stem}.s" ]; then
            assemble_s "$ROOT/$_ldir/${_stem}.s" "$_dst" "$R_AS" "$R_ASOS" "$R_CFLAGS" "$R_DIV" "$R_PFLAG" "-" "$H_LIB_INC"
        else
            echo "error: missing library source for $_lib:$_stem in $_ldir" >&2
            exit 1
        fi
        printf '%s\t%s\t%s\t-\n' "$_mname" "$_dst" "${_dst}.meta" >> "$_spec"
        LIB_MOD_COUNT=$((LIB_MOD_COUNT + 1))
    done < "$BUILD_DIR/tmp/lib_members.list"
    pack_lib_fast "$_outlib" "$_clisting" "$_spec"
    LIB_BUILT_COUNT=$((LIB_BUILT_COUNT + 1))
    echo "  built library ${_lib}.LIB"
done < "$BUILD_DIR/tmp/src_libs.list"

# Locate the exact executable for this build. Filename alone is not enough
# when regions ship identically named executables.
find_orig_exe() {
    _evar="$1" _ename="$2" _eself="$3" _expected="$4"
    if [ -n "$_eself" ]; then
        [ -f "$_eself" ] || { echo "error: $_evar does not name a file: $_eself" >&2; return 1; }
        _source_sha=$(file_sha256 "$_eself")
        [ "$_source_sha" = "$_expected" ] || {
            echo "error: $_evar sha256 $_source_sha != expected $_expected" >&2
            return 1
        }
        printf '%s\n' "$_eself"
        return 0
    fi
    if [ -n "${ORIG_DIR:-}" ] && [ -d "$ORIG_DIR" ]; then
        _listf="$BUILD_DIR/tmp/find_exe.list"
        find "$ORIG_DIR" -type f -iname "$_ename" 2>/dev/null > "$_listf" || true
        while IFS= read -r _cand; do
            [ -n "$_cand" ] || continue
            [ "$(file_sha256 "$_cand")" = "$_expected" ] || continue
            printf '%s\n' "$_cand"
            return 0
        done < "$_listf"
    fi
    echo "error: retail $_ename with sha256 $_expected not found (set $_evar or ORIG_DIR)" >&2
    return 1
}

table_has_program() {
    awk -F '\t' -v col="$2" -v fields="$3" -v p="$4" \
        '!/^#/ && NF>=fields && $col==p { found=1; exit } END { exit !found }' "$1"
}

build_program() {
    _prog="$1" _exename="$2" _evar="$3" _eself="$4" _cmdfile="$5" _objsin="$6" _hdrsin="$7" _def="$8" _wantsha="$9"
    shift 9
    _marker="$1" _repstem="$2"
    _bname="${3:--}" _blink="${4:-$T_LINK}" _blinkos="${5:-$T_LINK_OS}" _bcorder="${6:-$COMMONS_ORDER}" _bbwalk="${7:-$PSYLINK_BUCKET_WALK}" _outsub="${8:-}" _ldef="${9:--}"

    if [ -n "$WANT_BUILDS" ]; then
        _want_ok=0
        case " $WANT_BUILDS " in
            *" $_prog "*|*" $_exename "*) _want_ok=1 ;;
        esac
        if [ "$_want_ok" = "0" ] && [ "$_bname" != "-" ]; then
            case " $WANT_BUILDS " in
                *" $_bname "*) _want_ok=1 ;;
            esac
        fi
        [ "$_want_ok" = "1" ] || return 0
    fi

    prepare_pslz_words
    echo "Building $_prog ($_exename)..."
    _exe_in="" _use_assets=0 _use_stated=0
    if [ "$HAS_ASSETS" = "1" ]; then
        [ -r "$CONFIG_DIR/assets.tsv" ] || { echo "error: missing assets.tsv" >&2; exit 1; }
        if table_has_program "$CONFIG_DIR/assets.tsv" 4 10 "$_prog"; then _use_assets=1; fi
    fi
    if [ "$HAS_STATED" = "1" ]; then
        [ -r "$CONFIG_DIR/stated.tsv" ] || { echo "error: missing stated.tsv" >&2; exit 1; }
        if table_has_program "$CONFIG_DIR/stated.tsv" 1 9 "$_prog"; then _use_stated=1; fi
    fi
    if [ "$_use_assets" = "1" ] || [ "$_use_stated" = "1" ]; then
        _exe_in=$(find_orig_exe "$_evar" "$_exename" "$_eself" "$_wantsha")
    fi
    if [ "$_use_assets" = "1" ]; then
        materialize_assets "$_prog" "$_exe_in"
    fi

    _hinc="$(host_path "$ROOT/$_hdrsin")"
    select_program_recipe "$_prog"
    _ldir="$BUILD_DIR/link_${_prog}"
    rm -rf "$_ldir" && mkdir -p "$_ldir"

    # Compile every included unit in command-file order
    _oi=0
    : > "$_ldir/all.meta"
    : > "$_ldir/inc.meta"
    gnu_input_lists "$_prog" "$_ldir"
    while IFS= read -r _relobj; do
        [ -n "$_relobj" ] || continue
        _stem="${_relobj%.obj}"
        _dst="$_ldir/o${_oi}.obj"
        _udef="$_def"
        case "$_stem" in
            lib/*)
                if [ "$_ldef" != "-" ] && [ -n "$_ldef" ]; then
                    if [ "$_udef" = "-" ] || [ -z "$_udef" ]; then
                        _udef="$_ldef"
                    else
                        _udef="$_udef $_ldef"
                    fi
                fi
                ;;
        esac
        if [ -f "$ROOT/$_objsin/${_stem}.c" ]; then
            select_unit_recipe "$_prog" "$_objsin/${_stem}.c"
            compile_c "$ROOT/$_objsin/${_stem}.c" "$_dst" "$R_CC1" "$R_CC1OS" "$R_CFLAGS" "$R_AS" "$R_ASOS" "$R_DIV" "$R_PFLAG" "$_udef" "$_hinc"
        elif [ -f "$ROOT/$_objsin/${_stem}.s" ]; then
            select_unit_recipe "$_prog" "$_objsin/${_stem}.s"
            assemble_s "$ROOT/$_objsin/${_stem}.s" "$_dst" "$R_AS" "$R_ASOS" "$R_CFLAGS" "$R_DIV" "$R_PFLAG" "$_udef" "$_hinc"
        else
            echo "error: missing source for $_objsin/$_stem" >&2
            exit 1
        fi
        cat "${_dst}.meta" >> "$_ldir/all.meta"
        awk -v idx="$_oi" '{ print idx "\t" $0 }' "${_dst}.meta" >> "$_ldir/inc.meta"
        _oi=$((_oi + 1))
    done < "$_ldir/includes.list"

    # Resolve library archives in command-file order for GNU ld
    _li=0
    _kit_libs=0
    while IFS= read -r _rellib; do
        [ -n "$_rellib" ] || continue
        _lfile=$(basename "$_rellib" | tr '[:lower:]' '[:upper:]')
        _lname="${_lfile%.LIB}"
        if [ "$BUILD_MODE" = "full-source" ] || [ -f "$BUILD_DIR/libobjs/$_lfile" ]; then
            cp "$BUILD_DIR/libobjs/$_lfile" "$_ldir/l${_li}.a"
        else
            _lrow=$(awk -F '\t' -v p="program $_prog" -v l="$_lname" '!/^#/ && $1==p && $2==l { print $4 "\t" $5; exit }' "$CONFIG_DIR/libraries.tsv")
            [ -n "$_lrow" ] || [ "$_bname" = "-" ] || _lrow=$(awk -F '\t' -v b="$_bname" -v l="$_lname" '!/^#/ && $1==b && $2==l { print $4 "\t" $5; exit }' "$CONFIG_DIR/libraries.tsv")
            [ -n "$_lrow" ] || _lrow=$(awk -F '\t' -v l="$_lname" '!/^#/ && $1=="-" && $2==l && $8=="-" { print $4 "\t" $5; exit }' "$CONFIG_DIR/libraries.tsv")
            _kfile=$(printf '%s\n' "$_lrow" | cut -f1)
            _ksha=$(printf '%s\n' "$_lrow" | cut -f2)
            _kpath=$(find_kit_lib "$_kfile" "$_ksha")
            _kit_libs=$((_kit_libs + 1))
            cp "$_kpath" "$_ldir/l${_li}.a"
        fi
        _li=$((_li + 1))
    done < "$_ldir/inclibs.list"

    _outsub="${_outsub:-}"
    _outpath="$BUILD_DIR/out/${_outsub:+${_outsub}/}$_exename"
    mkdir -p "$(dirname "$_outpath")"
    (
        cd "$_ldir"
        if ! gnu_link "$_blinkos" "$_blink" "$_prog" > "ld.log" 2>&1; then
            cat "ld.log" >&2
            exit 1
        fi
    )
    if ! ecoff_to_exe "$_ldir/out.ecoff" "$_ldir/out.psx" "$_marker"; then
        echo "error: $_prog ($_exename): invalid linked ECOFF" >&2
        exit 1
    fi
    "$PSLZ_WORDS" "$(host_path "$_ldir/out.psx")"
    _gotsha=$(file_sha256 "$_ldir/out.psx")
    if [ "$_gotsha" != "$_wantsha" ]; then
        echo "error: $_prog ($_exename) sha256 mismatch: got $_gotsha, expected $_wantsha (retail disc executable is PSLZ packed; expected sha256 is unpacked image)" >&2
        exit 1
    fi
    mv "$_ldir/out.psx" "$_outpath"
    echo "  $_prog ($_exename): $_gotsha OK ($_oi units; $_kit_libs kit libraries)"
    if [ -n "$REPORT_DIR" ]; then
        _rep="$CONFIG_DIR/reports/${_repstem}.json"
        if [ -f "$_rep" ]; then
            mkdir -p "$REPORT_DIR"
            cp "$_rep" "$REPORT_DIR/${_repstem}.json"
            echo "  report: $REPORT_DIR/${_repstem}.json"
        fi
    fi
    VERIFIED=$((VERIFIED + 1))
}

VERIFIED=0
build_program 'BOOT' 'SCPS_100.45' 'BOOT_EXE' "${BOOT_EXE:-}" 'config/gt/BOOT.LNK' 'src' 'include' '-' 'f55df9ca94c8d1e14fe1e32d6c0cb2cc3f7c71309992a66e682a717489c57ea5' 'Sony Computer Entertainment Inc. for Japan area' 'SCPS_100.45' 'japan' "$T_LINK" "$T_LINK_OS" '' '0' '' 'LIBPAD_PRE42 LIBSPU_JP_ID'
build_program 'GTOS' 'GTOS.EXE' 'GTOS_EXE' "${GTOS_EXE:-}" 'config/gt/GTOS.LNK' 'src' 'include' '-' 'c1ce5959a3538910addaf49fd1ab283c4e1b5b6489021ac12f0d4c2463a904fb' 'Sony Computer Entertainment Inc. for Japan area' 'GTOS' 'japan' "$T_LINK" "$T_LINK_OS" '' '0' 'japan' 'LIBPAD_PRE42 LIBSPU_JP_ID'
build_program 'GTMENU' 'GTMENU.EXE' 'GTMENU_EXE' "${GTMENU_EXE:-}" 'config/gt/GTMENU.LNK' 'src' 'include' '-' '95845a088cfdee00691b4b311a3ba6ad4a2b4cca7139293c9af4e32ef7f9c505' 'Sony Computer Entertainment Inc. for Japan area' 'GTMENU' 'japan' "$T_LINK" "$T_LINK_OS" '' '0' 'japan' 'LIBPAD_PRE42 LIBSPU_JP_ID'
build_program 'GTMAIN' 'GTMAIN.EXE' 'GTMAIN_EXE' "${GTMAIN_EXE:-}" 'config/gt/GTMAIN.LNK' 'src' 'include' '-' '8a7f3a90fa13d1afb4a040d5fdb3c2e49dfb54a507189e17b2f0f6e0d4800c8c' 'Sony Computer Entertainment Inc. for Japan area' 'GTMAIN' 'japan' "$T_LINK" "$T_LINK_OS" '' '0' 'japan' 'LIBPAD_PRE42 LIBSPU_JP_ID'
build_program 'GTEND' 'GTEND.EXE' 'GTEND_EXE' "${GTEND_EXE:-}" 'config/gt/GTEND.LNK' 'src' 'include' '-' '50a50f66f0e0759cfb20d9b08c05af3463013117b70bca225d8655e9467aa6be' 'Sony Computer Entertainment Inc. for Japan area' 'GTEND' 'japan' "$T_LINK" "$T_LINK_OS" '' '0' 'japan' 'LIBPAD_PRE42 LIBSPU_JP_ID'
build_program 'BOOT_US' 'SCUS_941.94' 'BOOT_US_EXE' "${BOOT_US_EXE:-}" 'config/gt/BOOT.LNK' 'src' 'include' 'VERSION_US VERSION_WEST' '8e6da08572a4d24eb9b030bf5e086c54d38a0ec2bf7fad0e5dbf1b3eeaf2a416' 'Sony Computer Entertainment Inc. for North America area' 'SCUS_941.94' 'usa' "$T_LINK" "$T_LINK_OS" '' '0' '' '-'
build_program 'GTOS_US' 'GTOS.EXE' 'GTOS_US_EXE' "${GTOS_US_EXE:-}" 'config/gt/GTOS_US.LNK' 'src' 'include' 'VERSION_US VERSION_WEST' '0dad20d8091002d532b3ea645dfcad4f6da5cd6105cc49cca1fba17a923bcbe1' 'Sony Computer Entertainment Inc. for North America area' 'GTOS_US' 'usa' "$T_LINK" "$T_LINK_OS" '' '0' 'usa' '-'
build_program 'GTMENU_US' 'GTMENU.EXE' 'GTMENU_US_EXE' "${GTMENU_US_EXE:-}" 'config/gt/GTMENU_US.LNK' 'src' 'include' 'VERSION_US VERSION_WEST' 'f6be1c68f1d59b93d2f8e53e067585e857c8d3a2a2d03fe604ebad270c5be2ee' 'Sony Computer Entertainment Inc. for North America area' 'GTMENU_US' 'usa' "$T_LINK" "$T_LINK_OS" '' '0' 'usa' '-'
build_program 'GTMAIN_US' 'GTMAIN.EXE' 'GTMAIN_US_EXE' "${GTMAIN_US_EXE:-}" 'config/gt/GTMAIN_US.LNK' 'src' 'include' 'VERSION_US VERSION_WEST' 'ee33d00e13422ef3daed201d2e17e9e635e71b3181827932841b696da4b3e535' 'Sony Computer Entertainment Inc. for North America area' 'GTMAIN_US' 'usa' "$T_LINK" "$T_LINK_OS" '' '0' 'usa' '-'
build_program 'GTEND_US' 'GTEND.EXE' 'GTEND_US_EXE' "${GTEND_US_EXE:-}" 'config/gt/GTEND_US.LNK' 'src' 'include' 'VERSION_US VERSION_WEST' '8f92fb7c17ace4e3024f9abdd5a1b72dd7da22a47f98206c18a777494351e3df' 'Sony Computer Entertainment Inc. for North America area' 'GTEND_US' 'usa' "$T_LINK" "$T_LINK_OS" '' '0' 'usa' '-'
build_program 'BOOT_EU' 'SCES_009.84' 'BOOT_EU_EXE' "${BOOT_EU_EXE:-}" 'config/gt/BOOT_EU.LNK' 'src' 'include' 'VERSION_EU VERSION_WEST REGION_PAL' '1a901301c1fdd136834d2844d978c363f14f17d6f3e090c1b1595c76c666f1ed' 'Sony Computer Entertainment Inc. for Europe area' 'SCES_009.84' 'europe' "$T_LINK" "$T_LINK_OS" '' '0' '' '-'
build_program 'GTOS_EU' 'GTOS.EXE' 'GTOS_EU_EXE' "${GTOS_EU_EXE:-}" 'config/gt/GTOS_US.LNK' 'src' 'include' 'VERSION_EU VERSION_WEST REGION_PAL' '47b1424db54e552dc0a669b8b2f58825c2ce2c13cef537e6ae88a84d25cec085' 'Sony Computer Entertainment Inc. for Europe area' 'GTOS_EU' 'europe' "$T_LINK" "$T_LINK_OS" '' '0' 'europe' '-'
build_program 'GTMENU_EU' 'GTMENU.EXE' 'GTMENU_EU_EXE' "${GTMENU_EU_EXE:-}" 'config/gt/GTMENU_US.LNK' 'src' 'include' 'VERSION_EU VERSION_WEST REGION_PAL' '6d3e773655eb5912098ef18b5aa0622f33a025ebd0e5a654fd31d011c1cf9406' 'Sony Computer Entertainment Inc. for Europe area' 'GTMENU_EU' 'europe' "$T_LINK" "$T_LINK_OS" '' '0' 'europe' '-'
build_program 'GTMAIN_EU' 'GTMAIN.EXE' 'GTMAIN_EU_EXE' "${GTMAIN_EU_EXE:-}" 'config/gt/GTMAIN_US.LNK' 'src' 'include' 'VERSION_EU VERSION_WEST REGION_PAL' 'ca964e95a1dda8e4f8826919b572da28c0d76078a333d378d3c5a646ab29267e' 'Sony Computer Entertainment Inc. for Europe area' 'GTMAIN_EU' 'europe' "$T_LINK" "$T_LINK_OS" '' '0' 'europe' '-'
build_program 'GTEND_EU' 'GTEND.EXE' 'GTEND_EU_EXE' "${GTEND_EU_EXE:-}" 'config/gt/GTEND_US.LNK' 'src' 'include' 'VERSION_EU VERSION_WEST REGION_PAL' 'e53b289eb1e413bcb886f9eaafc40ab8b3a939dca1bc0d9c0db8a4c2e80506f6' 'Sony Computer Entertainment Inc. for Europe area' 'GTEND_EU' 'europe' "$T_LINK" "$T_LINK_OS" '' '0' 'europe' '-'

if [ "$VERIFIED" -eq 0 ]; then
    echo "error: no matching program selected ($WANT_BUILDS)" >&2
    exit 1
fi
echo "Verified $VERIFIED executable(s) cleanly."
