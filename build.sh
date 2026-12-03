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
            printf '%s\n' 'start.obj' 'crt_start.obj' 'BOOT/boot_bss.obj' 'BOOT/gold_silver_entries.obj' 'BOOT/default_records.obj' 'BOOT/main.obj' 'BOOT/active_pad_reset.obj' 'BOOT/active_pad_find.obj' 'BOOT/active_pad_poll.obj' 'BOOT/active_pad_id.obj' 'BOOT/load_gtzip_tim.obj' 'BOOT/fullscreen_fill.obj' 'BOOT/splash_tiles.obj' 'BOOT/splash_fill_black.obj' 'BOOT/splash_page0.obj' 'BOOT/splash_page1.obj' 'BOOT/splash_draw.obj' 'BOOT/splash_vsync.obj' 'BOOT/region_screen.obj' 'BOOT/splash.obj' 'BOOT/splash_data.obj' 'BOOT/shuffle.obj' 'BOOT/cd_load_store.obj' 'common/exec_image.obj' 'BOOT/start_program.obj' 'common/gtzip_unpack.obj' 'common/load_tim.obj' 'BOOT/fill_quad.obj' 'BOOT/add_sprt.obj' 'BOOT/ot_prim_init.obj' 'BOOT/disp_mode.obj' 'BOOT/disp_ctrl.obj' 'BOOT/random_order.obj' 'BOOT/cd_file_query.obj' 'common/gtzip_decompress.obj' 'common/load_tim_block.obj' 'BOOT/ot_pool.obj' 'BOOT/timer_seed.obj' 'BOOT/lcg_next.obj' 'BOOT/cd_io.obj' 'BOOT/ot_pool_clear.obj' 'common/disp_apply_envs.obj' 'BOOT/disp_reset_prim_buf.obj' 'BOOT/disp_set_mask.obj' 'BOOT/ot_pool_draw.obj' 'BOOT/cd_reset_disc_state.obj' 'common/bcd_to_uint.obj' 'BOOT/cd_cmd.obj' 'BOOT/disp_put_disp_env.obj' 'BOOT/ot_pool_tail.obj' 'BOOT/pad_vsync.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'BOOT/vsync_add_hook.obj' 'common/pad_buttons.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'crt/heap.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getcwd.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTOS')
            printf '%s\n' 'GTOS/gtos_bss.obj' 'start.obj' 'crt_start.obj' 'GTOS/sound_vsync.obj' 'GTOS/main.obj' 'GTOS/stop_system.obj' 'GTOS/start_demo.obj' 'GTOS/start_replay.obj' 'GTOS/get_part_name.obj' 'GTOS/shell_stub_zero_us.obj' 'GTOS/auto_load_step_west.obj' 'GTOS/mc_screen_state_west.obj' 'GTOS/battle_2p_select_draw.obj' 'GTOS/mc_dialog_draw_line.obj' 'GTOS/options_meter_bar_draw.obj' 'GTOS/get_part_count.obj' 'GTOS/get_car_name_stub.obj' 'GTOS/on_ghost_loaded_noop.obj' 'GTOS/pad_input.obj' 'GTOS/fade_draw.obj' 'GTOS/opening_movie_flip_disp.obj' 'GTOS/opening_movie_vsync.obj' 'GTOS/vram_clear_screen.obj' 'GTOS/intro_movie_hook_eu.obj' 'GTOS/opening_movie.obj' 'GTOS/game_data_pack.obj' 'GTOS/replay_size.obj' 'GTOS/replay_copy_out.obj' 'GTOS/load_sfx_bank.obj' 'GTOS/decode_image.obj' 'GTOS/title_load_graphics.obj' 'GTOS/gtos_title_tbl_jp.obj' 'GTOS/title_items.obj' 'GTOS/gtos_title_jp.obj' 'GTOS/title_screen.obj' 'GTOS/replay_archive_load.obj' 'GTOS/arcade_car_table.obj' 'GTOS/arcade_mode.obj' 'GTOS/mc_auto_load_setup.obj' 'GTOS/language_select_enter.obj' 'GTOS/shell_load_arcade2_assets.obj' 'GTOS/replay_dir.obj' 'GTOS/player_car.obj' 'GTOS/gtos_arcade_tables_jp.obj' 'GTOS/carcade_loader_reset.obj' 'GTOS/carcade_read_maker_step.obj' 'GTOS/draw_menu_background.obj' 'GTOS/course_movie_frame.obj' 'GTOS/course_movie_control.obj' 'GTOS/course_movie_pause.obj' 'GTOS/invoke_callback.obj' 'GTOS/strip_arcade_prefix.obj' 'GTOS/menu_push_screen.obj' 'GTOS/pack_gray_rgb.obj' 'GTOS/menu_pulse_accent_rgb.obj' 'GTOS/numeric_text.obj' 'GTOS/machine_image.obj' 'GTOS/mc_dialog_set_font.obj' 'GTOS/machine_bind_banner_slot.obj' 'GTOS/draw_car_stat_bars.obj' 'GTOS/mc_prompt_input_eu.obj' 'GTOS/draw_car_badge.obj' 'GTOS/machine_default_color.obj' 'GTOS/course_load_preview_tim.obj' 'GTOS/carcade_queue_player_load.obj' 'GTOS/carcade_poll_player_load.obj' 'GTOS/arcade_set_screen_colors.obj' 'GTOS/draw_color_swatch.obj' 'GTOS/arcade_xa_start.obj' 'GTOS/arcade_level.obj' 'GTOS/arcade_level_enter.obj' 'GTOS/maker_select_draw.obj' 'GTOS/machine_select_update.obj' 'GTOS/machine_select_draw.obj' 'GTOS/machine_select_enter.obj' 'GTOS/course_select_update.obj' 'GTOS/course_draw_record_row.obj' 'GTOS/course_select_enter.obj' 'GTOS/battle_2p_init_player_cars.obj' 'GTOS/battle_2p_draw.obj' 'GTOS/battle_2p_return.obj' 'GTOS/root_screen_child.obj' 'GTOS/shell_xa.obj' 'GTOS/root_screen.obj' 'GTOS/exit_screen_update.obj' 'GTOS/exit_screen.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTOS/menu_init.obj' 'GTOS/menu_run.obj' 'GTOS/car_model_relocate.obj' 'GTOS/car_display_render.obj' 'GTOS/gtos_opt_data_jp.obj' 'GTOS/option_clamp_value.obj' 'GTOS/movie_tick_us.obj' 'GTOS/option_screen_update.obj' 'GTOS/option_draw_general_page.obj' 'GTOS/option_draw_view_page.obj' 'GTOS/pad_config_title.obj' 'GTOS/option_draw_page.obj' 'GTOS/option_screen_draw.obj' 'GTOS/replay_screen_update.obj' 'GTOS/draw_text_spaced.obj' 'GTOS/format_power.obj' 'GTOS/time_has_hours.obj' 'GTOS/gtos_strings_jp.obj' 'GTOS/maker_select_enter_west.obj' 'GTOS/draw_sprite.obj' 'common/font_text_width.obj' 'common/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTOS/add_poly_f3.obj' 'GTOS/font_draw_text_spaced.obj' 'GTOS/scroll_menu_reset.obj' 'GTOS/scroll_menu_draw.obj' 'GTOS/mc_call_draw_callback.obj' 'GTOS/mc_draw_notice.obj' 'GTOS/mc_clear_save_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTOS/mc_disable_cancel.obj' 'GTOS/mc_choice_input.obj' 'GTOS/gtos_mc_jp.obj' 'GTOS/view_status.obj' 'GTOS/options_enter_us.obj' 'GTOS/mc_file_setup.obj' 'GTOS/mc_game_data_setup.obj' 'GTOS/mc_setup_current_replay_save.obj' 'GTOS/clear_information.obj' 'GTOS/clear_information_exit.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTOS/arcade_bonus_makers.obj' 'GTOS/menu_list_reset.obj' 'GTOS/setting_load_slot_us.obj' 'GTOS/menu_list_draw.obj' 'GTOS/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTOS/negcon_bindings.obj' 'GTOS/pad_bind_actions.obj' 'GTOS/setting_name_draw_us.obj' 'GTOS/pad_config_input.obj' 'GTOS/int_math.obj' 'GTOS/negcon_steer_range.obj' 'GTOS/negcon_calib_enter.obj' 'GTOS/replay_blocks_draw.obj' 'GTOS/negcon_calib_update.obj' 'GTOS/gauge_scale_x.obj' 'GTOS/negcon_steer_gauge.obj' 'GTOS/negcon_draw_pedal_gauge.obj' 'GTOS/negcon_calib_draw.obj' 'GTOS/gtos_glyph_table.obj' 'GTOS/demo_replay_draw.obj' 'GTOS/indexed_font.obj' 'GTOS/gtos_icon_table.obj' 'GTOS/setting_delete_slot.obj' 'GTOS/setting_update_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTOS/setting_load_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTOS/setting_name.obj' 'GTOS/mc_edit_field.obj' 'GTOS/setting_name_input.obj' 'GTOS/name_input_buffer.obj' 'GTOS/gtos_replay_list_jp.obj' 'GTOS/replay_item_prompt_draw.obj' 'GTOS/replay_list_build.obj' 'GTOS/replay_list_draw.obj' 'GTOS/mc_draw_replay_blocks_jp.obj' 'GTOS/replay_list_input.obj' 'GTOS/replay_name_draw.obj' 'GTOS/replay_name_input.obj' 'GTOS/mc_exit_delay_update.obj' 'GTOS/mc_exit_delay_draw.obj' 'GTOS/mc_exit_delay_enter.obj' 'GTOS/car_preview_draw.obj' 'GTOS/part_mask.obj' 'GTOS/part_masks.obj' 'GTOS/parts_check.obj' 'GTOS/tune_group_refresh_labels.obj' 'GTOS/tune_all_refresh_labels.obj' 'GTOS/tune_populate_part_slots.obj' 'GTOS/keyboard_state.obj' 'GTOS/keyboard_grid.obj' 'common/keyboard_draw.obj' 'GTOS/system_data_init.obj' 'GTOS/stream_file_locate.obj' 'common/cd_load_file_retry.obj' 'GTOS/spu_state_save.obj' 'common/exec_image.obj' 'GTOS/exec_boot_image.obj' 'GTOS/add_draw_mode.obj' 'GTOS/add_rect_f4.obj' 'GTOS/ot_init_and_clear.obj' 'common/prim_buf_init.obj' 'GTOS/frame_loop.obj' 'GTOS/movie_control.obj' 'GTOS/disc_check.obj' 'GTOS/sound_play_sample_west.obj' 'GTOS/cd_set_mode.obj' 'GTOS/sound_bank.obj' 'GTOS/sound_play.obj' 'GTOS/mdec_vlc_decode.obj' 'GTOS/car_code_index.obj' 'GTOS/arc_unpack_entry.obj' 'common/load_tim.obj' 'GTOS/car_color_count.obj' 'GTOS/course_index.obj' 'GTOS/car_display_name.obj' 'GTOS/cd_pause.obj' 'GTOS/load_texture_page.obj' 'common/gtzip_decompress.obj' 'common/archive_read_header.obj' 'GTOS/cd_find_file.obj' 'GTOS/cd_read_callbacks.obj' 'GTOS/rng_next.obj' 'GTOS/cd_read_stop.obj' 'common/add_sprite_prim.obj' 'GTOS/glyph_cache_flush.obj' 'GTOS/glyph_cache_set_rect.obj' 'common/jis_to_sjis.obj' 'GTOS/glyph_draw.obj' 'GTOS/font_mono_putc.obj' 'common/font_set_pos.obj' 'GTOS/xa_set_loop.obj' 'GTOS/font_set_ot.obj' 'GTOS/bmp_font.obj' 'common/font_string_width.obj' 'GTOS/bmp_font_draw_string.obj' 'GTOS/font_init.obj' 'GTOS/xa_track.obj' 'GTOS/format_lap_time.obj' 'common/draw_rect_outline.obj' 'common/model_relocate.obj' 'GTOS/model_set_relocate.obj' 'common/camera_build_frustum.obj' 'common/transform_init.obj' 'common/rotation_from_yxz.obj' 'common/rotate_vector_long.obj' 'GTOS/machine_name_us.obj' 'GTOS/camera_build_view_rotation.obj' 'common/gt_trig_tables.obj' 'GTOS/gtos_mc_icons.obj' 'GTOS/set_camera.obj' 'GTOS/course_and_machine_eu.obj' 'GTOS/set_depth_cue.obj' 'GTOS/car_body_render.obj' 'GTOS/car_wheels_render.obj' 'GTOS/car_shadow_render.obj' 'GTOS/gtos_mode_strings.obj' 'GTOS/matrix_neg_y.obj' 'common/set_rot_matrix_neg_y.obj' 'GTOS/add_draw_area.obj' 'GTOS/add_line_f2.obj' 'GTOS/get_course_name.obj' 'GTOS/vec_sub.obj' 'GTOS/car_part_table.obj' 'GTOS/packed_skip.obj' 'GTOS/music_tracks.obj' 'GTOS/cd_load_file_sync.obj' 'common/ot_pool_init.obj' 'GTOS/disp_ot.obj' 'GTOS/movie_ring.obj' 'GTOS/mdec_slice_reset.obj' 'GTOS/xa_stream_set_mode.obj' 'GTOS/xa_set_loop_jp.obj' 'GTOS/xa_stream_control.obj' 'common/bcd_to_int.obj' 'GTOS/int_to_bcd.obj' 'common/cd_send_cmd.obj' 'GTOS/music_track_eu.obj' 'GTOS/env_get_sound_file.obj' 'common/archive_read_entry.obj' 'GTOS/course_display_name_eu.obj' 'GTOS/car_table_count.obj' 'common/load_tim_block.obj' 'GTOS/course_table_count.obj' 'GTOS/course_code_string.obj' 'GTOS/cd_read_sync.obj' 'GTOS/iso_dir_walk.obj' 'common/kanji_nibble_aa_lut.obj' 'GTOS/gtos_fonts_jp.obj' 'GTOS/gtos_post_font3_jp.obj' 'GTOS/gtos_geom_table.obj' 'common/iso_find_dir_entry.obj' 'GTOS/cd_read_set_target.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTOS/font_state_draw_string.obj' 'GTOS/font_upload_atlas.obj' 'GTOS/xa_stream_callbacks.obj' 'common/xa_can_start.obj' 'GTOS/xa_stream_start.obj' 'GTOS/model_lod_square_dists.obj' 'common/camera_frustum.obj' 'common/matrix_to_rot.obj' 'GTOS/gtos_math_tables.obj' 'GTOS/matrix_ops.obj' 'common/copy_camera.obj' 'GTOS/gte_matrix.obj' 'GTOS/matrix_shift_left.obj' 'common/matrix_shift_right.obj' 'GTOS/gte_clip.obj' 'GTOS/frustum_test_points.obj' 'GTOS/matrix_mul_svec.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTOS/wheel_apply_aspect.obj' 'GTOS/wheel_mesh_render.obj' 'common/clip_poly_flat.obj' 'GTOS/cd_lz77_stream.obj' 'common/cd_read_lz_stream.obj' 'GTOS/ot_pool_clear_buf.obj' 'common/disp_apply_envs.obj' 'GTOS/disp_prim_buf.obj' 'GTOS/cd_set_sector_cb.obj' 'GTOS/music_track_key.obj' 'GTOS/spu_set_cd_volume.obj' 'common/camera_build_horiz_planes.obj' 'common/fixed_asin.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'common/disp_put_disp_env.obj' 'common/prim_buf_select.obj' 'GTOS/ot_pool_tail.obj' 'common/vec2_normalize_q12.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/pad_sys_init.obj' 'GTOS/vsync_list_init.obj' 'GTOS/gtos_after_math.obj' 'GTOS/mc_event_sw_ioe.obj' 'GTOS/vsync_cb_register.obj' 'common/spu_set_cd_enable.obj' 'GTOS/pad_stop_west.obj' 'GTOS/vsync_cb_dispatch.obj' 'GTOS/mc_events_close.obj' 'GTOS/pad_sys_stop_jp.obj' 'common/vsync_list_stop.obj' 'common/player_pad.obj' 'GTOS/pad_update.obj' 'GTOS/vsync_cb_unregister.obj' 'GTOS/calc_edc.obj' 'GTOS/mc_io.obj' 'GTOS/gtos_sound_data.obj' 'GTOS/mc_list_files.obj' 'GTOS/mc_blocks.obj' 'GTOS/mc_read_blocks.obj' 'common/mc_format_card.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTOS/bios_open_event.obj' 'common/pad_buttons.obj' 'GTOS/pad_act_update_port.obj' 'common/mc_port_to_channel.obj' 'GTOS/mc_event_consume.obj' 'common/mc_decode_event_status.obj' 'GTOS/mc_io_create_file.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/sound_init.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/spu_reverb_volume.obj' 'sound/sound_quit.obj' 'sound/seq_stop.obj' 'sound/seq_open.obj' 'sound/seq_play.obj' 'sound/seq_bank_relocate.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/seq_fade.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/seq_set_master_volume.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtos.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memset.obj' 'common/heap_free.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'crt/rdata_pad.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_vsprintf.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_env_find.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTOS/gtos_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMENU')
            printf '%s\n' 'GTMENU/gtmenu_bss_jp.obj' 'start.obj' 'crt_start.obj' 'GTMENU/garage_unpack_ids.obj' 'GTMENU/init.obj' 'GTMENU/hw_shutdown.obj' 'GTMENU/main.obj' 'GTMENU/exit_and_save.obj' 'GTMENU/divdi3.obj' 'GTMENU/angle_wrap.obj' 'GTMENU/cursor_snap.obj' 'GTMENU/cursor_move.obj' 'GTMENU/item_list.obj' 'GTMENU/game_day_ctrl.obj' 'GTMENU/shop_lists.obj' 'GTMENU/sound_tick.obj' 'GTMENU/sound_init.obj' 'GTMENU/menu_audio.obj' 'GTMENU/menu_bgm_vol.obj' 'GTMENU/menu_sfx.obj' 'GTMENU/save_state_access.obj' 'GTMENU/save_pack_buf.obj' 'GTMENU/gtmenu_run.obj' 'GTMENU/bgm_switch.obj' 'GTMENU/car_db.obj' 'GTMENU/car_db_entry.obj' 'GTMENU/car_filter.obj' 'GTMENU/trade_select_car.obj' 'GTMENU/trade_buy.obj' 'GTMENU/trade_car_info.obj' 'GTMENU/trade_screen.obj' 'GTMENU/trade_state.obj' 'GTMENU/trade_set_page.obj' 'GTMENU/part_install.obj' 'GTMENU/part_ownership.obj' 'GTMENU/page_table_lookup.obj' 'GTMENU/carinfo_overlay.obj' 'GTMENU/carinfo_close.obj' 'GTMENU/carinfo_command.obj' 'GTMENU/carinfo_viewport.obj' 'GTMENU/carinfo_offer.obj' 'GTMENU/dealer_list_prepare.obj' 'GTMENU/dealer_list_draw.obj' 'GTMENU/garage_list_prep.obj' 'GTMENU/menu_img_open.obj' 'GTMENU/gtmenu_init.obj' 'GTMENU/submit_frame.obj' 'GTMENU/page_init.obj' 'GTMENU/press_button.obj' 'GTMENU/pal_letterbox.obj' 'GTMENU/page_widget_alloc.obj' 'GTMENU/menu_resources.obj' 'GTMENU/ui_pulse_wave.obj' 'GTMENU/draw_text_centered.obj' 'GTMENU/draw_text_in_box.obj' 'GTMENU/vs_screen.obj' 'GTMENU/scroll_list_lifecycle.obj' 'GTMENU/scroll_list_draw_part_row.obj' 'GTMENU/scroll_list_draw.obj' 'GTMENU/menu_font_emit_tpage.obj' 'GTMENU/menu_font_draw_char.obj' 'GTMENU/menu_font_kern_advance.obj' 'GTMENU/menu_font.obj' 'GTMENU/pulse_box_reset.obj' 'GTMENU/darken_box.obj' 'GTMENU/draw_kanji_text.obj' 'GTMENU/save_load_draw_choice.obj' 'GTMENU/save_load_checking.obj' 'GTMENU/save_load_draw.obj' 'GTMENU/save_load_state_machine.obj' 'GTMENU/save_load_event.obj' 'GTMENU/draw_menu_page.obj' 'GTMENU/submit_front_ot.obj' 'GTMENU/mc_request_init.obj' 'GTMENU/save_checksum_ok.obj' 'GTMENU/upload_kanji_vram.obj' 'GTMENU/flush_menu_frames.obj' 'GTMENU/parts_shop_list.obj' 'GTMENU/draw_scroll_list_node.obj' 'GTMENU/racing_mod_shop.obj' 'GTMENU/put_on_part.obj' 'GTMENU/car_power_calc.obj' 'GTMENU/is_special_race_car.obj' 'GTMENU/alloc_primary_ot_buffers.obj' 'GTMENU/menu_ot_pools.obj' 'GTMENU/get_front_ot.obj' 'GTMENU/car_preview.obj' 'GTMENU/car_preview_draw.obj' 'GTMENU/car_preview_current_car.obj' 'GTMENU/car_logo_reset.obj' 'GTMENU/car_logo.obj' 'GTMENU/menu_default_event.obj' 'GTMENU/carinfo_more_panel.obj' 'GTMENU/carinfo_more_open_jp.obj' 'GTMENU/car_spec.obj' 'GTMENU/confirm_dialog.obj' 'GTMENU/confirm_open.obj' 'GTMENU/menu_command_dispatch.obj' 'GTMENU/page_pulse_reset.obj' 'GTMENU/menu_status_widgets.obj' 'GTMENU/resource_name_index.obj' 'GTMENU/init_menu_display.obj' 'GTMENU/input_init.obj' 'GTMENU/cursor_history_set.obj' 'GTMENU/open_menu_entry_page.obj' 'GTMENU/kanji_vram_cache.obj' 'GTMENU/menu_frame_step.obj' 'GTMENU/free_page_nodes.obj' 'GTMENU/free_page_anchors.obj' 'GTMENU/cursor_rects.obj' 'GTMENU/cursor_pos_nav.obj' 'GTMENU/menu_resource_archive.obj' 'GTMENU/menu_icons.obj' 'GTMENU/menu_pad_ctrl.obj' 'GTMENU/set_game_mode.obj' 'GTMENU/add_draw_area.obj' 'GTMENU/selection_bar.obj' 'GTMENU/gtmenu_fonts.obj' 'GTMENU/draw_page_nodes.obj' 'GTMENU/page_layout.obj' 'GTMENU/page_background.obj' 'GTMENU/load_background_image.obj' 'GTMENU/load_and_draw_background_tim.obj' 'GTMENU/draw_background_tiles.obj' 'GTMENU/free_link_area_groups.obj' 'GTMENU/page_tag_parse.obj' 'GTMENU/parse_tag_body.obj' 'GTMENU/parse_tag_br.obj' 'GTMENU/parse_tag_table.obj' 'GTMENU/page_tag_table_parse.obj' 'GTMENU/append_page_text.obj' 'GTMENU/append_page_node.obj' 'GTMENU/cursor_visibility.obj' 'GTMENU/title_timeout.obj' 'GTMENU/used_sell_close.obj' 'GTMENU/carwash_draw.obj' 'GTMENU/carwash_open.obj' 'GTMENU/race_info.obj' 'GTMENU/page_cursor_draw.obj' 'GTMENU/begin_page_anchor.obj' 'GTMENU/page_box_table.obj' 'GTMENU/append_page_anchor.obj' 'GTMENU/page_stream_bg.obj' 'GTMENU/page_break.obj' 'GTMENU/page_nodes.obj' 'GTMENU/cursor_save_bg.obj' 'GTMENU/text_align.obj' 'GTMENU/page_elements.obj' 'GTMENU/append_link_area_group.obj' 'GTMENU/page_link_rects.obj' 'GTMENU/append_page_link_rect.obj' 'GTMENU/measure_text_nodes.obj' 'GTMENU/measure_text_control.obj' 'GTMENU/build_transmission_spec.obj' 'GTMENU/build_gear_chart.obj' 'GTMENU/dyno_gear_chart.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMENU/dyno_curve.obj' 'sound/sound_init.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/spu_reverb_volume.obj' 'sound/sound_quit.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/seq_bank_relocate.obj' 'sound/seq_open.obj' 'sound/seq_play.obj' 'sound/seq_fade.obj' 'sound/seq_stop.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'GTMENU/cd_dir.obj' 'common/load_system_dat.obj' 'GTMENU/gtmenu_spu_state_load.obj' 'common/cd_load_file_retry.obj' 'GTMENU/gtmenu_spu_state_save.obj' 'common/exec_image.obj' 'GTMENU/exec_overlay_image.obj' 'GTMENU/upload_tim_default.obj' 'GTMENU/draw_end_screen_strips.obj' 'GTOS/fixed_sqrt.obj' 'GTMENU/find_carcode_index.obj' 'GTMENU/lookup_car_db_entry.obj' 'common/load_carinf_db.obj' 'GTMENU/car_parts_apply.obj' 'common/table_row.obj' 'GTMENU/car_part_lookup.obj' 'GTMENU/draw_filled_rect.obj' 'GTMENU/emit_draw_area_prim.obj' 'GTMENU/car_colors.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTMENU/upload_tim_image.obj' 'common/glyph_cache_flush.obj' 'GTMENU/disp_draw_ot.obj' 'common/draw_rect_outline.obj' 'common/draw_line_f2.obj' 'GTMENU/tpage_prim.obj' 'common/jis_to_sjis.obj' 'GTMENU/draw_glyph_jp.obj' 'common/gtzip_decompress.obj' 'GTMENU/disp_reset_ot.obj' 'common/prim_buf_init.obj' 'GTMENU/gtmenu_ot_insert.obj' 'GTMENU/gtmenu_save_icon.obj' 'GTMENU/car_file_set_base.obj' 'GTMENU/gtmenu_sincos.obj' 'GTMENU/car_file_slots.obj' 'common/camera_build_frustum.obj' 'common/transform_init.obj' 'common/rotation_from_yxz.obj' 'common/rotate_vector_long.obj' 'common/camera_build_view_rotation.obj' 'common/set_camera.obj' 'GTMENU/draw_car_3d.obj' 'GTOS/car_shadow_render.obj' 'common/set_rot_matrix_neg_y.obj' 'GTMENU/emit_sprt_prim.obj' 'GTMENU/disp_set_video_mode.obj' 'GTMENU/glyph_cache_init.obj' 'GTMENU/disp_begin_frame.obj' 'GTMENU/decompress_archive_entry.obj' 'GTMENU/upload_tim_block.obj' 'GTMENU/mdec_vlc_decode.obj' 'GTMENU/draw_convex_poly_f.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_expand_1bpp_4bpp.obj' 'GTMENU/cd_set_idle_callbacks.obj' 'GTMENU/cd_pause_stream.obj' 'common/packed_str_at.obj' 'GTMENU/cd_load.obj' 'GTMENU/display_loop.obj' 'GTMENU/get_carcode_count.obj' 'GTMENU/init_carinf_subtable.obj' 'GTMENU/cd_search_file.obj' 'common/cd_read_lz_stream.obj' 'GTMENU/ot_vsync.obj' 'common/disp_apply_envs.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMENU/gtmenu_ot_reset.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMENU/car_model_load.obj' 'common/camera_frustum.obj' 'common/matrix_to_rot.obj' 'GTMENU/matrix_ops.obj' 'common/copy_camera.obj' 'GTMENU/gte_matrix.obj' 'GTMENU/matrix_shift_left.obj' 'common/matrix_shift_right.obj' 'GTMENU/gte_light_matrix.obj' 'GTMENU/frustum_test_bbox.obj' 'GTMENU/gte_vector.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMENU/wheel_build_matrix.obj' 'common/kanji_nibble_aa_lut.obj' 'GTMENU/gtmenu_meshes.obj' 'GTMENU/draw_car_wheel.obj' 'GTMENU/gtmenu_video_modes.obj' 'GTMENU/gtmenu_huff.obj' 'common/clip_poly_flat.obj' 'GTMENU/prim_buf_select_disp.obj' 'GTMENU/cd_status.obj' 'GTMENU/gtmenu_ot_last_tag.obj' 'common/disp_put_disp_env.obj' 'GTMENU/model_square_lod_dists.obj' 'common/camera_build_horiz_planes.obj' 'common/fixed_asin.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMENU/gtmenu_math_tables.obj' 'GTMENU/prim_buf_switch.obj' 'common/bcd_to_uint.obj' 'GTMENU/cd_async_cmd.obj' 'common/vec2_normalize_q12.obj' 'GTMENU/pad_hw_init.obj' 'GTMENU/vsync_mgr_init.obj' 'GTMENU/pad_hw_shutdown.obj' 'GTMENU/vsync_mgr_shutdown.obj' 'GTMENU/compute_state_checksum.obj' 'GTMENU/mc_driver.obj' 'GTMENU/pad_poll_all.obj' 'GTMENU/mc_format_slot.obj' 'GTMENU/mc_create_save_file.obj' 'GTMENU/pad_raw.obj' 'common/spu_set_transfer_mode.obj' 'common/spu_set_transfer_addr.obj' 'GTMENU/vsync_events.obj' 'common/mc_port_to_channel.obj' 'GTMENU/mc_poll_events.obj' 'common/mc_decode_event_status.obj' 'GTMENU/pad_poll_actuator.obj' 'common/pad_buttons.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtmenu.obj' 'crt/libgcc2.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_free.obj' 'common/heap_alloc.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMENU/gtmenu_realloc.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMENU/gtmenu_strcasecmp.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_merge_next.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/str_skip_token.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMENU/gtmenu_crt_buf.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTMENU/gtmenu_bss_hi_jp.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMAIN')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMAIN/gtmain_bss.obj' 'GTMAIN/course_block_draw.obj' 'GTMAIN/course_block_draw_clipped.obj' 'GTMAIN/scene_mesh_draw.obj' 'GTMAIN/scene_mesh_draw_clipped.obj' 'GTMAIN/gtmain_entry.obj' 'GTMAIN/gtmain_audio_tick.obj' 'GTMAIN/init.obj' 'GTMAIN/gtmain_shutdown.obj' 'GTMAIN/sky_draw_mesh.obj' 'GTMAIN/sky_draw.obj' 'GTMAIN/sky_or_music_file.obj' 'GTMAIN/sky_flat_textures.obj' 'GTMAIN/load_sky.obj' 'GTMAIN/camera_cycle_car.obj' 'GTMAIN/rotation_from_direction.obj' 'GTMAIN/course_camera.obj' 'GTMAIN/camera_path_sample.obj' 'GTMAIN/camera_fixed_presets.obj' 'GTMAIN/gtmain_intro_camera_jp.obj' 'GTMAIN/race_camera.obj' 'GTMAIN/camera_queries.obj' 'GTMAIN/car_spec_load.obj' 'GTMAIN/player_reset.obj' 'GTMAIN/opponent_lineup.obj' 'GTMAIN/car_color_group.obj' 'GTMAIN/opponent_qualify.obj' 'GTMAIN/car_loader_tables.obj' 'GTMAIN/race_param_index.obj' 'GTMAIN/race_entries.obj' 'GTMAIN/car_half_extents.obj' 'GTMAIN/race_grid_init.obj' 'GTMAIN/championship_points.obj' 'GTMAIN/race_cars_step.obj' 'GTMAIN/race_standings_draw.obj' 'GTMAIN/championship_standings_draw.obj' 'GTMAIN/gtmain_replay_course_names_jp.obj' 'GTMAIN/car_camera_sort.obj' 'GTMAIN/car_render_lighting.obj' 'GTMAIN/car_model_draw.obj' 'GTMAIN/race_cars_draw.obj' 'GTMAIN/ghost_replay_update.obj' 'GTMAIN/course_car_lighting.obj' 'GTMAIN/race_car_models_load.obj' 'GTMAIN/trophy_models_load.obj' 'GTMAIN/championship_theme.obj' 'GTMAIN/gt_event_record.obj' 'GTMAIN/championship_opponents.obj' 'GTMAIN/gt_event_records.obj' 'GTMAIN/race_credits_award.obj' 'GTMAIN/race_prize_award.obj' 'GTMAIN/championship_finish.obj' 'GTMAIN/championship_finish_update.obj' 'GTMAIN/speed_test_draw.obj' 'GTMAIN/gtmain_speed_test_labels_jp.obj' 'GTMAIN/free_run_records_load.obj' 'GTMAIN/speed_test_title.obj' 'GTMAIN/course_sectors.obj' 'GTMAIN/course_fog_lut.obj' 'GTMAIN/loaded_course_reset.obj' 'GTMAIN/gtmain_class_records.obj' 'GTMAIN/course_load.obj' 'GTMAIN/gtmain_crs_dbg_rdata.obj' 'GTMAIN/surface_polygon_find.obj' 'GTMAIN/course_blocks_draw.obj' 'GTMAIN/course_surface_query.obj' 'GTMAIN/arcade_opponents.obj' 'GTMAIN/arcade_finish.obj' 'GTMAIN/time_attack_finish.obj' 'GTMAIN/battle_finish.obj' 'GTMAIN/arcade_car_count.obj' 'GTMAIN/course_billboards_draw.obj' 'GTMAIN/draw_course_light_flares.obj' 'GTMAIN/course_block_matrix.obj' 'GTMAIN/course_block_lod_draw.obj' 'GTMAIN/race_session.obj' 'GTMAIN/course_2p_select.obj' 'GTMAIN/string_list_index.obj' 'GTMAIN/course_indices.obj' 'GTMAIN/arcade_session.obj' 'GTMAIN/car_dirt_level.obj' 'GTMAIN/championship_session.obj' 'GTMAIN/gt_mode_session.obj' 'GTMAIN/replay_session.obj' 'GTMAIN/session.obj' 'GTMAIN/gtmain_license_titles_jp.obj' 'GTMAIN/player_pad_axes_reset.obj' 'GTMAIN/glyph_cache_init.obj' 'GTMAIN/text_line.obj' 'GTMAIN/description_panel.obj' 'GTMAIN/gtmain_license_tests_jp.obj' 'GTMAIN/license_exam_ui.obj' 'GTMAIN/license_briefing.obj' 'GTMAIN/gtmain_license_classes_jp.obj' 'GTMAIN/license_description.obj' 'GTMAIN/license_result_draw.obj' 'GTMAIN/license_record.obj' 'GTMAIN/blank_display.obj' 'GTMAIN/race_buffers.obj' 'GTMAIN/xa_track_restart.obj' 'GTMAIN/play_xa_track.obj' 'GTMAIN/pad_vibration_stop.obj' 'GTMAIN/race_stage_load.obj' 'GTMAIN/replay_header_init.obj' 'GTMAIN/replay_times_commit.obj' 'GTMAIN/race_finish_jp.obj' 'GTMAIN/race_frame_loop.obj' 'GTMAIN/meter_point_rotate.obj' 'GTMAIN/hud_meter.obj' 'GTMAIN/gtmain_license_end_labels_jp.obj' 'GTMAIN/hud_tacho_quad.obj' 'GTMAIN/race_hud_noop.obj' 'GTMAIN/wheel_icon_tim.obj' 'GTMAIN/tire_temperature_color.obj' 'GTMAIN/save_replay_io.obj' 'GTMAIN/pause_menu_setup.obj' 'GTMAIN/gtmain_car_table.obj' 'GTMAIN/pause_menu_update.obj' 'GTMAIN/input_stream.obj' 'GTMAIN/lap_timing.obj' 'GTMAIN/lap_result.obj' 'GTMAIN/car_finish_time_record.obj' 'GTMAIN/lap_time_display.obj' 'GTMAIN/race_gap.obj' 'GTMAIN/race_timing.obj' 'GTMAIN/gtmain_race_tables.obj' 'GTMAIN/race_timers_update.obj' 'GTMAIN/quad_words_copy.obj' 'GTMAIN/tim_image_skip_load.obj' 'GTMAIN/smoke_particle_noop.obj' 'GTMAIN/smoke_billboards.obj' 'GTMAIN/draw_object_light_flares.obj' 'GTMAIN/course_objects_draw.obj' 'GTMAIN/gtmain_race_result_labels_jp.obj' 'GTMAIN/course_data_skip_entries.obj' 'GTMAIN/center_text_entries.obj' 'GTMAIN/center_race_labels.obj' 'GTMAIN/race_result_headings.obj' 'GTMAIN/race_status_banner.obj' 'GTMAIN/race_position.obj' 'GTMAIN/lap_counter_draw.obj' 'GTMAIN/lap_record_banner.obj' 'GTMAIN/hud_overlays.obj' 'GTMAIN/mode_race_hud.obj' 'GTMAIN/race_banners.obj' 'GTMAIN/gtmain_menu_panel.obj' 'GTMAIN/gtmain_replay_panel.obj' 'GTMAIN/transmission_choice_update.obj' 'GTMAIN/tim_upload.obj' 'GTMAIN/tex_table_load_tims.obj' 'GTMAIN/race_sfx.obj' 'GTMAIN/car_engines.obj' 'GTMAIN/race_audio_banks.obj' 'GTMAIN/car_banks.obj' 'GTMAIN/result_screen_ctrl.obj' 'GTMAIN/result_draw_names.obj' 'GTMAIN/result_update.obj' 'GTMAIN/result_screen.obj' 'GTMAIN/vs_result_update.obj' 'GTMAIN/vs_result_draw.obj' 'GTMAIN/vs_result_init.obj' 'GTMAIN/speed_test_result.obj' 'GTMAIN/name_entry_init.obj' 'GTMAIN/speed_test_time_result.obj' 'GTMAIN/1000m_result.obj' 'GTMAIN/max_speed_result.obj' 'GTMAIN/prize_screens.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTMAIN/arcade_unlocks.obj' 'GTMAIN/menu_call_callback.obj' 'GTMAIN/strip_arcade_course_prefix.obj' 'GTMAIN/menu_stack_push.obj' 'GTOS/menu_slide_start.obj' 'GTMAIN/menu_slide_transition.obj' 'GTMAIN/menu_system_update.obj' 'GTMAIN/draw_kanji_string.obj' 'GTMAIN/draw_mixed_kanji_string.obj' 'GTMAIN/kanji_string_width.obj' 'GTMAIN/kanji_enable.obj' 'GTMAIN/fixed_number_text_width.obj' 'GTMAIN/draw_fixed_number_text.obj' 'GTMAIN/spin_quick_menu_car.obj' 'GTMAIN/race_menu_names.obj' 'GTMAIN/quick_menu_update.obj' 'GTMAIN/quick_menu_draw.obj' 'GTMAIN/race_grid_update.obj' 'GTMAIN/record_time.obj' 'GTMAIN/quick_menu_records.obj' 'GTMAIN/quick_menu_screens.obj' 'GTMAIN/quick_menu.obj' 'GTMAIN/license_screen_noop.obj' 'GTMAIN/tuning_screen_draw_noop.obj' 'GTMAIN/license_title_header.obj' 'GTMAIN/license_result.obj' 'GTMAIN/license_menu_update.obj' 'GTMAIN/license_menu_draw.obj' 'GTMAIN/gtmain_license_screens.obj' 'GTMAIN/license_records_update.obj' 'GTMAIN/gtmain_jp_strings.obj' 'GTMAIN/pit_menu_assets.obj' 'GTMAIN/pit_menu.obj' 'GTMAIN/race_menu_root_update.obj' 'GTOS/gtmain_cup_labels_jp.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTMAIN/race_menu_loop_setup.obj' 'GTMAIN/menu_context_init.obj' 'GTMAIN/draw_spaced_text.obj' 'GTMAIN/text_fixed_pitch.obj' 'GTOS/format_power.obj' 'GTMAIN/time_has_hours.obj' 'common/font_text_width.obj' 'common/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTMAIN/draw_flat_triangle.obj' 'GTMAIN/scroll_menu_reset.obj' 'GTMAIN/scroll_menu_sync_previous.obj' 'GTMAIN/scroll_menu_height.obj' 'GTOS/gtmain_scroll_menu_jp.obj' 'GTMAIN/draw_car_preview.obj' 'GTMAIN/keyboard_state_init.obj' 'GTMAIN/keyboard_ui.obj' 'GTMAIN/keyboard_text_field.obj' 'GTMAIN/keyboard_char_slots.obj' 'common/keyboard_draw.obj' 'GTMAIN/machine_get.obj' 'GTMAIN/render_menu_model.obj' 'GTMAIN/relocate_prize_model_set.obj' 'GTOS/car_display_render.obj' 'GTMAIN/mc_invoke_draw_callback.obj' 'GTMAIN/mc_notice.obj' 'GTMAIN/mc_clear_work_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTMAIN/mc_cancel_flag.obj' 'GTMAIN/mc_choice_input.obj' 'GTOS/gtmain_memcard_data_jp.obj' 'GTMAIN/mc_state_machine.obj' 'GTMAIN/mc_choice_transition.obj' 'GTOS/gtmain_memory_card_jp.obj' 'GTMAIN/mc_set_file.obj' 'GTMAIN/mc_game_data_setup.obj' 'GTMAIN/mc_file_prepare.obj' 'GTMAIN/draw_record_row.obj' 'GTMAIN/tab_bar.obj' 'GTOS/menu_list_draw.obj' 'GTOS/gtmain_front_icons.obj' 'GTMAIN/gtmain_font_glyphs_jp.obj' 'GTMAIN/bitmap_font_text.obj' 'GTMAIN/setup_invoke_handler.obj' 'GTMAIN/setup_value_to_level.obj' 'GTMAIN/setup_suspension.obj' 'GTMAIN/setup_front_stabilizer.obj' 'GTMAIN/setup_brake.obj' 'GTMAIN/setup_part_dispatch.obj' 'GTMAIN/setting_save_gear_ratios.obj' 'GTMAIN/tune_write_downforce.obj' 'GTMAIN/tune_setting_read.obj' 'GTMAIN/tune_pit_menu.obj' 'GTMAIN/tune_file.obj' 'GTMAIN/tune_file_draw.obj' 'GTMAIN/tune_setup_page.obj' 'GTMAIN/tune_setup_input.obj' 'GTMAIN/tune_screen_draw_jp.obj' 'GTMAIN/machine_status_init.obj' 'GTMAIN/tune_group_menu.obj' 'GTMAIN/tune_part_summary_input.obj' 'GTMAIN/tune_part_summary_draw_jp.obj' 'GTMAIN/tune_part_list.obj' 'GTMAIN/tune_setting_input.obj' 'GTMAIN/tune_setting_ui.obj' 'GTOS/choice_draw.obj' 'GTMAIN/mc_setting_ops.obj' 'GTMAIN/mc_setting_slot_valid.obj' 'GTMAIN/mc_setting_load.obj' 'GTMAIN/mc_setting_set_edc.obj' 'GTMAIN/mc_setting_check_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTMAIN/mc_setting_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTMAIN/mc_setting_name_init.obj' 'GTMAIN/mc_name_keyboard_draw.obj' 'GTMAIN/mc_name_bufs.obj' 'GTOS/load_replay.obj' 'GTOS/gtmain_replay_usage_bar_draw.obj' 'GTMAIN/mc_replay_entry_draw.obj' 'GTMAIN/replay_list_build.obj' 'GTMAIN/replay_blocks_ui.obj' 'GTMAIN/replay_blocks_draw.obj' 'GTMAIN/mc_replay_list.obj' 'GTMAIN/mc_replay_name_draw.obj' 'GTMAIN/mc_replay_name_input.obj' 'GTMAIN/replay_edc.obj' 'GTMAIN/tuning_update.obj' 'GTMAIN/tuning_draw.obj' 'GTMAIN/tuning_init.obj' 'GTOS/part_mask.obj' 'GTMAIN/part_masks.obj' 'GTMAIN/gtmain_tune_data.obj' 'GTMAIN/parts_check.obj' 'GTOS/gtmain_tune_apply.obj' 'GTMAIN/tune_part_groups_refresh.obj' 'GTOS/tune_populate_part_slots.obj' 'GTMAIN/tune_icon_menu_reset.obj' 'GTMAIN/chart_line_draw.obj' 'GTMAIN/chart_draw.obj' 'GTMAIN/dyno_bounds_update.obj' 'GTMAIN/setting_slider_reset.obj' 'GTMAIN/demo_replay_input.obj' 'GTMAIN/car_speed_limit.obj' 'GTMAIN/gtmain_race_setup.obj' 'GTMAIN/car_physics_reset.obj' 'GTMAIN/car_init.obj' 'GTMAIN/game_mode_settings.obj' 'GTMAIN/car_aero_pose.obj' 'GTMAIN/steer_scale_table.obj' 'GTMAIN/step_race_physics.obj' 'GTMAIN/pit_jack_lift_height.obj' 'GTMAIN/ai_lerp_by_speed.obj' 'GTMAIN/course_lines_init.obj' 'GTMAIN/car_at_line_endpoint.obj' 'GTMAIN/course_line_pit_entry.obj' 'GTMAIN/course_line_toward_1.obj' 'GTMAIN/course_line_follow.obj' 'GTMAIN/ai_clamp_control.obj' 'GTMAIN/ai_sample_lookahead.obj' 'GTMAIN/ai_drive_race.obj' 'GTMAIN/race_progress.obj' 'GTMAIN/car_build_transmission.obj' 'GTMENU/build_gear_chart.obj' 'GTMAIN/tire_slip_physics.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMAIN/engine_calc_boost_clamped.obj' 'GTMAIN/engine_torque_curve.obj' 'GTMAIN/build_euler_basis.obj' 'GTMAIN/wheel_contacts.obj' 'GTMAIN/solve_wheel_suspension.obj' 'GTMAIN/car_suspension.obj' 'GTMAIN/catchup_params_init.obj' 'GTMAIN/battle_apply_catchup.obj' 'GTMAIN/battle_update_catchup.obj' 'GTMAIN/ai_catchup.obj' 'GTMAIN/car_update_time_step.obj' 'GTMAIN/race_standings.obj' 'GTMAIN/car_apply_player_input.obj' 'GTMAIN/car_scale_step_delta.obj' 'GTMAIN/car_collision.obj' 'GTMAIN/race_on_lead_car_noop.obj' 'GTMAIN/car_engine_torque.obj' 'GTMAIN/curve_table_lookup.obj' 'GTMAIN/car_proximity.obj' 'common/clip_poly_flat.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMAIN/spu_read_gtos_state.obj' 'common/load_system_dat.obj' 'GTMAIN/spu_write_gtos_state.obj' 'common/cd_load_file_retry.obj' 'common/exec_image.obj' 'GTMAIN/exec_overlay_from_stack.obj' 'GTMAIN/gte_mv_matrix.obj' 'GTOS/clip_poly_ft.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/vec3_lerp_q12.obj' 'common/rotation_from_yxz.obj' 'GTMAIN/angles_lerp.obj' 'common/rotate_vector_long.obj' 'common/camera_build_frustum.obj' 'common/camera_build_view_rotation.obj' 'GTMAIN/vector_subtract.obj' 'GTMAIN/short_vector_normalize.obj' 'GTMAIN/car_db_lookup.obj' 'GTMAIN/build_car_spec_from_parts.obj' 'GTMAIN/set_part_settings.obj' 'common/table_row.obj' 'GTMAIN/car_parts_owned.obj' 'common/gt_trig_tables.obj' 'common/load_carinf_db.obj' 'GTMAIN/car_name_by_index.obj' 'GTMAIN/skip_packed_entries.obj' 'GTMAIN/car_paint_colors.obj' 'GTMAIN/hex_dump.obj' 'GTMAIN/car_file.obj' 'GTMAIN/set_car_loader.obj' 'GTMAIN/clear_ots.obj' 'common/matrix_to_rot.obj' 'GTMAIN/font_draw_char.obj' 'common/font_set_pos.obj' 'GTMAIN/font_set_spacing.obj' 'GTMAIN/bmp_font.obj' 'common/font_string_width.obj' 'GTMAIN/font_print_string.obj' 'GTMAIN/font_init.obj' 'GTMAIN/format_race_time.obj' 'GTMAIN/gtmain_car_dbg_rdata.obj' 'GTOS/car_body_render.obj' 'GTMAIN/car_emit_clut_swap.obj' 'GTMAIN/wheel_apply_matrix.obj' 'GTOS/wheel_mesh_render.obj' 'GTMAIN/render_shadow_mesh.obj' 'GTMAIN/course_info_by_index.obj' 'GTMAIN/gtmain_meshes.obj' 'GTMAIN/set_car_model_bank.obj' 'GTMAIN/gtmain_atan_table.obj' 'GTMAIN/load_car_models.obj' 'GTMAIN/blend_color16.obj' 'GTMAIN/find_course_by_name.obj' 'GTMAIN/dot_long_short.obj' 'GTMAIN/lod_table_square_dists.obj' 'GTMAIN/course_archive_path.obj' 'GTMAIN/gte_load_matrix_neg_y.obj' 'GTMAIN/frustum_cull_points.obj' 'GTMAIN/video_set_mode.obj' 'GTMAIN/xa_init_stream_sector.obj' 'GTMAIN/shuffle_init.obj' 'GTMAIN/course_code_by_index.obj' 'GTMAIN/init_pad_config.obj' 'GTMAIN/glyph_cache_reset.obj' 'GTMAIN/glyph_cache_kanji.obj' 'GTMAIN/gtmain_add_draw_area.obj' 'GTMAIN/draw_rect_poly.obj' 'GTMAIN/add_tpage_prim.obj' 'common/draw_line_f2.obj' 'common/draw_rect_outline.obj' 'common/glyph_cache_flush.obj' 'GTMAIN/video_apply_draw_env.obj' 'GTMAIN/ot_init_buffers.obj' 'common/prim_buf_init.obj' 'GTMAIN/ot_register.obj' 'GTMAIN/xa_stream_callbacks.obj' 'common/xa_can_start.obj' 'GTMAIN/xa_playback.obj' 'GTMAIN/xa_start_track.obj' 'GTMAIN/xa_song_track.obj' 'GTOS/gtos_mc_icons.obj' 'GTMAIN/gtmain_octant.obj' 'GTMAIN/gtmain_fonts.obj' 'GTMAIN/xa_set_track.obj' 'GTMAIN/xa_play_track.obj' 'GTMAIN/cd_xa_stop.obj' 'GTMAIN/ot_clear_pool.obj' 'common/prim_buf_select.obj' 'GTMAIN/ot_draw.obj' 'GTMAIN/gtmain_matrix_mul.obj' 'GTMAIN/vector_add.obj' 'common/set_camera.obj' 'GTMAIN/video_set_bg_color.obj' 'GTMAIN/video_set_vsync_interval.obj' 'GTMAIN/frame_loop.obj' 'GTMAIN/tim_upload_block.obj' 'common/gtzip_unpack.obj' 'GTMAIN/tim_upload_image.obj' 'common/add_sprite_prim.obj' 'common/set_rot_matrix_neg_y.obj' 'GTMAIN/gte_matrix_scale.obj' 'GTMAIN/gtmain_matrix_shift_left.obj' 'GTMAIN/matrix_vector.obj' 'GTMAIN/course_name_by_index.obj' 'GTMAIN/sfx_play_entry.obj' 'GTMAIN/short_vector_dot.obj' 'common/vec2_normalize_q12.obj' 'GTMAIN/inst_bank_load.obj' 'GTMAIN/car_upload_texture.obj' 'GTMAIN/pack_decompress_entry.obj' 'GTMAIN/font_emit_tpage.obj' 'common/transform_init.obj' 'common/model_relocate.obj' 'GTMAIN/gtmain_post_font_data.obj' 'GTOS/model_set_relocate.obj' 'GTOS/car_wheels_render.obj' 'GTMAIN/gtmain_matrix_neg_y.obj' 'common/gtzip_decompress.obj' 'GTMAIN/atan2_long.obj' 'common/packed_str_at.obj' 'GTMAIN/cd_file_load.obj' 'common/cd_read_lz_stream.obj' 'common/camera_frustum.obj' 'GTMAIN/car_count.obj' 'GTMAIN/carinf_manifest.obj' 'common/fixed_asin.obj' 'GTMAIN/font_render_string.obj' 'GTMAIN/font_upload_sheet.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMAIN/car_archive_load_entry.obj' 'GTMAIN/course_count.obj' 'GTMAIN/music_track_count.obj' 'GTMAIN/music_archive_path.obj' 'GTMAIN/shuffle_fill_order.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'common/ot_pool_init.obj' 'GTMAIN/ot_prim_video.obj' 'GTMAIN/cd_xa_track.obj' 'GTMAIN/xa_set_repeat.obj' 'GTMAIN/xa_set_range.obj' 'GTMAIN/xa_request_stop.obj' 'GTMAIN/ot_last_tag.obj' 'common/copy_camera.obj' 'GTMAIN/video_ot.obj' 'GTMAIN/model_relocate_tail.obj' 'GTMAIN/iso_dir_cache.obj' 'common/iso_find_dir_entry.obj' 'GTMAIN/cd_read.obj' 'GTMAIN/gtmain_math_tables.obj' 'GTMAIN/cd_read_cancel.obj' 'common/camera_build_horiz_planes.obj' 'common/bcd_to_uint.obj' 'GTMAIN/uint_to_bcd.obj' 'common/cd_send_cmd.obj' 'GTMAIN/music_track_name.obj' 'GTMAIN/video_apply_envs.obj' 'GTMAIN/cd_set_read_buffer.obj' 'GTMAIN/video_apply_disp_env.obj' 'GTMAIN/pad_init_direct.obj' 'GTMAIN/vsync_system.obj' 'GTMAIN/mc_close_events.obj' 'GTMAIN/pad_stop_com.obj' 'common/vsync_list_stop.obj' 'GTMAIN/pad_set_actuator.obj' 'common/player_pad.obj' 'GTMAIN/pad_update.obj' 'GTMAIN/mc_driver_core.obj' 'GTMAIN/crt_file_constants.obj' 'GTMAIN/mc_files.obj' 'common/mc_format_card.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTMAIN/vsync_list_dispatch.obj' 'GTMAIN/spu_set_cd_audio_enable.obj' 'GTMAIN/vsync_list_remove.obj' 'GTMAIN/open_enabled_event.obj' 'common/pad_buttons.obj' 'GTMAIN/player_pad_update_actuators.obj' 'common/mc_port_to_channel.obj' 'GTMAIN/mc_read_event_flags.obj' 'common/mc_decode_event_status.obj' 'GTMAIN/mc_create_file.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memmove.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_strlen.obj' 'common/heap_alloc.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'common/heap_free.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/str_skip_token.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/gtmain_crt_data.obj' 'GTMAIN/crt_getcwd.obj' 'sound/engine_sound.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/sound_init.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/sound_quit.obj' 'sound/spu_reverb_volume.obj' 'sound/voice_pan_volume.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_play.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_reverb.obj' 'sound/spu_dma_upload.obj' 'sound/inst_bank_relocate.obj' 'sound/voice_set_priority.obj' 'sound/seq_fade.obj' 'sound/seq_play.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/seq_open.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'GTMAIN/gtmain_exit.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'crt/_exit.obj' 'crt/heap.obj' 'GTMAIN/gtmain_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/press/LIBPRESS.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTEND')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTEND/main.obj' 'GTEND/gtend_bss.obj' 'GTEND/exec_gtos.obj' 'GTEND/gtend_data_0.obj' 'GTEND/ending_pad_reset.obj' 'GTEND/ending_movie.obj' 'GTEND/gtend_data_1.obj' 'GTEND/ending_movie_update.obj' 'GTEND/ending.obj' 'GTEND/gtend_data_2_jp.obj' 'GTEND/mdec_slice_init.obj' 'GTEND/movie_decode.obj' 'GTEND/mdec_slice_stop.obj' 'GTEND/credits_layout_build.obj' 'GTEND/gtend_data_3_jp.obj' 'GTEND/credits_init.obj' 'GTEND/gtos_state_save.obj' 'common/exec_image.obj' 'GTEND/psx_exe_launch.obj' 'GTEND/inst_bank_load.obj' 'GTEND/movie.obj' 'GTEND/xa_poll_state.obj' 'GTEND/disp_init.obj' 'GTEND/cd_probe.obj' 'GTEND/disp_mode.obj' 'GTEND/font_putc_mono.obj' 'GTEND/font_set_pos.obj' 'GTEND/font_draw_string_mono.obj' 'common/font_string_width.obj' 'GTEND/font_draw_string.obj' 'GTEND/font_init.obj' 'GTEND/disp_draw_ot.obj' 'GTEND/movie_ring.obj' 'GTEND/add_flat_rect.obj' 'GTEND/skip_len8_records.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTEND/xa_ctrl.obj' 'GTEND/mdec_decode_bitstream.obj' 'GTEND/gtend_comm_0.obj' 'GTEND/gtend_comm_1.obj' 'GTEND/gtend_comm_2.obj' 'GTEND/gtend_comm_4.obj' 'GTEND/gtend_comm_6.obj' 'GTEND/gtend_comm_7.obj' 'GTEND/gtend_comm_8.obj' 'GTEND/gtend_comm_9.obj' 'GTEND/gtend_comm_11.obj' 'GTEND/gtend_comm_13.obj' 'GTEND/gtend_comm_14.obj' 'GTEND/gtend_comm_15.obj' 'GTEND/gtend_comm_16.obj' 'GTEND/gtend_comm_17.obj' 'GTEND/gtend_comm_22.obj' 'GTEND/ot_pool_setup.obj' 'GTEND/gtend_comm_24.obj' 'GTEND/gtend_comm_25.obj' 'GTEND/gtend_comm_26.obj' 'GTEND/gtend_comm_28.obj' 'GTEND/gtend_comm_30.obj' 'GTEND/gtend_comm_32.obj' 'GTEND/gtend_comm_33.obj' 'GTEND/gtend_comm_34.obj' 'GTEND/disp_clear_ot.obj' 'common/bcd_to_int.obj' 'GTEND/cd_cmd.obj' 'GTEND/ot_pool_assign_buffers.obj' 'GTEND/font_emit_tpage.obj' 'GTEND/font_load_atlas.obj' 'common/disp_apply_envs.obj' 'GTEND/disp_reset_prim_buf.obj' 'GTEND/xa_callbacks.obj' 'common/xa_can_start.obj' 'GTEND/xa_play.obj' 'GTEND/dir_lookup.obj' 'GTEND/gtend_data_4.obj' 'GTEND/dir_cached_lba.obj' 'GTEND/cd_is_idle.obj' 'common/cd_read_lz_stream.obj' 'common/gtzip_decompress.obj' 'GTEND/ot_pool_ops.obj' 'GTEND/cd_read.obj' 'GTEND/pad_vsync_init.obj' 'GTEND/gtend_data_5.obj' 'common/spu_set_cd_enable.obj' 'GTEND/pad_driver.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTEND/vsync_dispatch.obj' 'common/pad_buttons.obj' 'GTEND/pad_poll_actuator.obj' 'sound/sound_init.obj' 'sound/sound_update.obj' 'sound/sound_quit.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/voice_stop_all.obj' 'sound/spu_reverb_mode.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/voice_pan_table.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'lib/gpu/sys_37.obj' 'lib/gpu/ext_37.obj' 'lib/gpu/prim_37.obj' 'crt/exit_gtend.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'GTMAIN/heap_largest_free.obj' 'common/heap_alloc.obj' 'common/heap_free.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'crt/rdata_pad.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/crt_memcmp.obj' 'crt/heap.obj' > "$2/includes.list"
            printf '%s\n' 'lib/press/LIBPRESS.LIB' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'BOOT_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'BOOT/boot_bss.obj' 'BOOT/gold_silver_entries.obj' 'BOOT/default_records.obj' 'BOOT/main.obj' 'BOOT/active_pad_reset.obj' 'BOOT/active_pad_find.obj' 'BOOT/active_pad_poll.obj' 'BOOT/active_pad_id.obj' 'BOOT/load_gtzip_tim.obj' 'BOOT/fullscreen_fill.obj' 'BOOT/splash_tiles.obj' 'BOOT/splash_fill_black.obj' 'BOOT/splash_page0.obj' 'BOOT/splash_page1.obj' 'BOOT/splash_draw.obj' 'BOOT/splash_vsync.obj' 'BOOT/region_screen.obj' 'BOOT/splash.obj' 'BOOT/splash_data.obj' 'BOOT/shuffle.obj' 'BOOT/cd_load_store.obj' 'common/exec_image.obj' 'BOOT/start_program.obj' 'common/gtzip_unpack.obj' 'common/load_tim.obj' 'BOOT/fill_quad.obj' 'BOOT/add_sprt.obj' 'BOOT/ot_prim_init.obj' 'BOOT/disp_mode.obj' 'BOOT/disp_ctrl.obj' 'BOOT/random_order.obj' 'BOOT/cd_file_query.obj' 'common/gtzip_decompress.obj' 'common/load_tim_block.obj' 'BOOT/ot_pool.obj' 'BOOT/timer_seed.obj' 'BOOT/lcg_next.obj' 'BOOT/cd_io.obj' 'BOOT/ot_pool_clear.obj' 'common/disp_apply_envs.obj' 'BOOT/disp_reset_prim_buf.obj' 'BOOT/disp_set_mask.obj' 'BOOT/ot_pool_draw.obj' 'BOOT/cd_reset_disc_state.obj' 'common/bcd_to_uint.obj' 'BOOT/cd_cmd.obj' 'BOOT/disp_put_disp_env.obj' 'BOOT/ot_pool_tail.obj' 'BOOT/pad_vsync.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'BOOT/vsync_add_hook.obj' 'common/pad_buttons.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'crt/heap.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getcwd.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTOS_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTOS/gtos_bss.obj' 'GTOS/sound_vsync.obj' 'GTOS/main_west.obj' 'GTOS/stop_system.obj' 'GTOS/start_demo_west.obj' 'GTOS/start_replay.obj' 'GTOS/get_part_name.obj' 'GTOS/part_count_stub_west.obj' 'GTOS/shell_stub_zero_us.obj' 'GTOS/on_ghost_loaded_noop.obj' 'GTOS/pad_input.obj' 'GTOS/fade_draw.obj' 'GTOS/opening_movie_flip_disp.obj' 'GTOS/intro_movie_hook_eu.obj' 'GTOS/opening_movie_vsync.obj' 'GTOS/vram_clear_screen.obj' 'GTOS/opening_movie.obj' 'GTOS/game_data_pack.obj' 'GTOS/replay_size.obj' 'GTOS/replay_copy_out.obj' 'GTOS/load_sfx_bank.obj' 'GTOS/decode_image.obj' 'GTOS/title_load_graphics.obj' 'GTOS/title_items.obj' 'GTOS/title_screen.obj' 'GTOS/replay_archive_load.obj' 'GTOS/auto_load_step_west.obj' 'GTOS/mc_auto_load_setup.obj' 'GTOS/auto_load_update_west.obj' 'GTOS/language_select_update_eu.obj' 'GTOS/language_select_enter.obj' 'GTOS/arcade_car_table.obj' 'GTOS/arcade_mode.obj' 'GTOS/shell_load_arcade2_assets.obj' 'GTOS/replay_dir.obj' 'GTOS/invoke_callback.obj' 'GTOS/strip_arcade_prefix.obj' 'GTOS/menu_push_screen.obj' 'GTOS/pack_gray_rgb.obj' 'GTOS/menu_pulse_accent_rgb.obj' 'GTOS/numeric_text.obj' 'GTOS/mc_call_draw_callback.obj' 'GTOS/mc_dialog_set_font.obj' 'GTOS/mc_dialog_draw_line.obj' 'GTOS/mc_dialog_draw_two_lines_west.obj' 'GTOS/mc_clear_save_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTOS/mc_disable_cancel.obj' 'GTOS/mc_prompt_input_eu.obj' 'GTOS/mc_screen_state_west.obj' 'GTOS/prompt_answer.obj' 'GTOS/mc_screen.obj' 'GTOS/mc_file_setup.obj' 'GTOS/mc_setup_west.obj' 'GTOS/mc_setup_current_replay_save.obj' 'GTOS/root_screen_child.obj' 'GTOS/shell_xa.obj' 'GTOS/root_screen.obj' 'GTOS/exit_screen_update.obj' 'GTOS/exit_screen.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTOS/menu_init.obj' 'GTOS/menu_run.obj' 'GTOS/draw_menu_background.obj' 'GTOS/player_car.obj' 'GTOS/carcade_loader_reset.obj' 'GTOS/carcade_read_maker_step.obj' 'GTOS/course_movie_frame.obj' 'GTOS/course_movie_control.obj' 'GTOS/movie_tick_us.obj' 'GTOS/course_movie_pause.obj' 'GTOS/machine_image.obj' 'GTOS/machine_bind_banner_slot.obj' 'GTOS/draw_car_stat_bars.obj' 'GTOS/draw_car_badge.obj' 'GTOS/machine_default_color.obj' 'GTOS/course_load_preview_tim.obj' 'GTOS/carcade_queue_player_load.obj' 'GTOS/carcade_poll_player_load.obj' 'GTOS/arcade_set_screen_colors.obj' 'GTOS/draw_color_swatch.obj' 'GTOS/arcade_xa_start.obj' 'GTOS/arcade_level.obj' 'GTOS/arcade_level_enter.obj' 'GTOS/maker_select_draw_us.obj' 'GTOS/maker_select_enter_west.obj' 'GTOS/machine_select_update.obj' 'GTOS/machine_select_draw.obj' 'GTOS/machine_select_enter.obj' 'GTOS/course_select_update.obj' 'GTOS/course_draw_record_row.obj' 'GTOS/course_select_enter.obj' 'GTOS/battle_2p_init_player_cars.obj' 'GTOS/battle_2p_maker_draw.obj' 'GTOS/battle_2p_select_draw.obj' 'GTOS/battle_2p_enter.obj' 'GTOS/battle_2p_return.obj' 'GTOS/car_model_relocate.obj' 'GTOS/car_display_render.obj' 'GTOS/option_clamp_value.obj' 'GTOS/option_screen_update.obj' 'GTOS/options_meter_bar_draw.obj' 'GTOS/option_draw_general_page.obj' 'GTOS/view_status.obj' 'GTOS/pad_config_title.obj' 'GTOS/option_draw_page.obj' 'GTOS/option_screen_draw.obj' 'GTOS/options_enter_us.obj' 'GTOS/replay_screen_update.obj' 'GTOS/draw_text_spaced.obj' 'GTOS/format_power.obj' 'GTOS/time_has_hours.obj' 'GTOS/draw_sprite.obj' 'common/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTOS/add_poly_f3.obj' 'GTOS/font_draw_text_spaced.obj' 'GTOS/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTOS/setting_delete_slot.obj' 'GTOS/setting_load_slot_us.obj' 'GTOS/setting_update_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTOS/setting_list_west.obj' 'GTOS/setting_save_list_draw.obj' 'GTOS/setting_name.obj' 'GTOS/setting_name_draw_us.obj' 'GTOS/name_input_buffer.obj' 'GTOS/load_replay.obj' 'GTOS/replay_usage_bar_draw.obj' 'GTOS/string_truncate_ellipsis_west.obj' 'GTOS/replay_item_draw_us.obj' 'GTOS/replay_item_prompt_draw.obj' 'GTOS/replay_list_build_us.obj' 'GTOS/replay_list_draw.obj' 'GTOS/replay_blocks_draw.obj' 'GTOS/replay_list_input.obj' 'GTOS/mc_edit_field.obj' 'GTOS/replay_name_input.obj' 'GTOS/mc_exit_delay_update.obj' 'GTOS/mc_exit_delay_draw.obj' 'GTOS/get_part_count.obj' 'GTOS/mc_exit_delay_enter.obj' 'GTOS/scroll_menu_reset.obj' 'GTOS/scroll_menu_draw.obj' 'GTOS/clear_information.obj' 'GTOS/clear_information_exit.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTOS/arcade_bonus_makers.obj' 'GTOS/menu_list_reset.obj' 'GTOS/menu_list_draw.obj' 'GTOS/negcon_bindings.obj' 'GTOS/pad_bind_actions.obj' 'GTOS/pad_config_input.obj' 'GTOS/int_math.obj' 'GTOS/negcon_steer_range.obj' 'GTOS/negcon_calib_enter.obj' 'GTOS/negcon_calib_update.obj' 'GTOS/gauge_scale_x.obj' 'GTOS/negcon_steer_gauge.obj' 'GTOS/negcon_draw_pedal_gauge.obj' 'GTOS/negcon_calib_draw.obj' 'GTOS/demo_replay_draw.obj' 'GTOS/part_mask.obj' 'GTOS/gtos_icon_table.obj' 'GTOS/part_masks.obj' 'GTOS/parts_check.obj' 'GTOS/tune_group_refresh_labels.obj' 'GTOS/tune_all_refresh_labels.obj' 'GTOS/tune_populate_part_slots.obj' 'GTOS/keyboard_state.obj' 'GTOS/keyboard_grid.obj' 'common/keyboard_draw.obj' 'GTOS/car_preview_draw.obj' 'GTOS/sound_play_sample_west.obj' 'GTOS/spu_set_cd_volume.obj' 'GTOS/system_data_init.obj' 'GTOS/stream_file_locate.obj' 'common/cd_load_file_retry.obj' 'GTOS/spu_state_save.obj' 'common/exec_image.obj' 'GTOS/exec_boot_image.obj' 'GTOS/add_draw_mode.obj' 'GTOS/add_rect_f4.obj' 'GTOS/ot_init_and_clear.obj' 'common/prim_buf_init.obj' 'GTOS/frame_loop.obj' 'GTOS/rng_next.obj' 'GTOS/movie_control.obj' 'GTOS/disc_check.obj' 'GTOS/cd_set_mode.obj' 'GTOS/sound_bank.obj' 'GTOS/mdec_vlc_decode.obj' 'common/disp_apply_envs.obj' 'GTOS/font_mono_putc.obj' 'common/font_set_pos.obj' 'GTOS/font_set_pitch_west.obj' 'GTOS/font_set_ot.obj' 'GTOS/gtos_mc_icons.obj' 'GTOS/bmp_font.obj' 'common/font_string_width.obj' 'GTOS/bmp_font_draw_string.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'common/load_tim.obj' 'GTOS/cd_pause.obj' 'GTOS/car_code_index.obj' 'GTOS/arc_unpack_entry.obj' 'GTOS/car_color_count.obj' 'GTOS/course_and_machine_eu.obj' 'GTOS/course_index.obj' 'GTOS/machine_name_us.obj' 'GTOS/load_texture_page.obj' 'GTOS/glyph_cache_flush.obj' 'GTOS/glyph_cache_set_rect.obj' 'GTOS/glyph_draw.obj' 'common/jis_to_sjis.obj' 'common/gtzip_decompress.obj' 'GTOS/xa_track.obj' 'GTOS/font_init.obj' 'common/add_sprite_prim.obj' 'GTOS/cd_find_file.obj' 'GTOS/cd_read_callbacks.obj' 'GTOS/cd_read_stop.obj' 'GTOS/format_lap_time.obj' 'common/draw_rect_outline.obj' 'common/model_relocate.obj' 'GTOS/model_set_relocate.obj' 'common/camera_build_frustum.obj' 'common/transform_init.obj' 'common/rotation_from_yxz.obj' 'common/rotate_vector_long.obj' 'GTOS/camera_build_view_rotation.obj' 'common/gt_trig_tables.obj' 'GTOS/set_camera.obj' 'GTOS/set_depth_cue.obj' 'GTOS/car_body_render.obj' 'GTOS/car_wheels_render.obj' 'GTOS/car_shadow_render.obj' 'GTOS/gtos_mode_strings.obj' 'GTOS/matrix_neg_y.obj' 'common/set_rot_matrix_neg_y.obj' 'GTOS/music_track_eu.obj' 'GTOS/add_draw_area.obj' 'GTOS/course_display_name_eu.obj' 'GTOS/car_display_name.obj' 'GTOS/add_line_f2.obj' 'GTOS/car_part_table.obj' 'GTOS/vec_sub.obj' 'GTOS/packed_skip.obj' 'GTOS/music_tracks.obj' 'GTOS/cd_load_file_sync.obj' 'common/ot_pool_init.obj' 'GTOS/disp_ot.obj' 'GTOS/movie_ring.obj' 'GTOS/mdec_slice_reset.obj' 'GTOS/xa_stream_set_mode.obj' 'GTOS/xa_set_loop.obj' 'GTOS/xa_stream_control.obj' 'common/bcd_to_int.obj' 'GTOS/int_to_bcd.obj' 'common/cd_send_cmd.obj' 'GTOS/env_get_sound_file.obj' 'common/disp_put_disp_env.obj' 'GTOS/font_state_draw_string.obj' 'GTOS/cd_read_sync.obj' 'GTOS/cd_lz77_stream.obj' 'common/cd_read_lz_stream.obj' 'common/load_tim_block.obj' 'GTOS/car_table_count.obj' 'GTOS/course_table_count.obj' 'GTOS/car_code_string_eu.obj' 'GTOS/course_code_string.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTOS/xa_stream_callbacks.obj' 'common/xa_can_start.obj' 'GTOS/xa_stream_start.obj' 'GTOS/font_upload_atlas.obj' 'GTOS/gtos_fonts_us.obj' 'GTOS/gtos_post_font3_us.obj' 'GTOS/iso_dir_walk.obj' 'GTOS/gtos_geom_table.obj' 'common/iso_find_dir_entry.obj' 'GTOS/cd_read_set_target.obj' 'GTOS/model_lod_square_dists.obj' 'common/camera_frustum.obj' 'common/matrix_to_rot.obj' 'GTOS/gtos_math_tables.obj' 'GTOS/matrix_ops.obj' 'common/copy_camera.obj' 'GTOS/gte_matrix.obj' 'GTOS/matrix_shift_left.obj' 'common/matrix_shift_right.obj' 'GTOS/gte_clip.obj' 'GTOS/frustum_test_points.obj' 'GTOS/matrix_mul_svec.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTOS/wheel_apply_aspect.obj' 'GTOS/wheel_mesh_render.obj' 'common/clip_poly_flat.obj' 'GTOS/ot_pool_clear_buf.obj' 'GTOS/disp_prim_buf.obj' 'GTOS/cd_set_sector_cb.obj' 'GTOS/music_track_key.obj' 'common/camera_build_horiz_planes.obj' 'common/fixed_asin.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'common/prim_buf_select.obj' 'GTOS/ot_pool_tail.obj' 'common/vec2_normalize_q12.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/pad_sys_init.obj' 'GTOS/vsync_list_init.obj' 'GTOS/gtos_after_math.obj' 'GTOS/mc_event_sw_ioe.obj' 'GTOS/vsync_cb_register.obj' 'common/spu_set_cd_enable.obj' 'GTOS/mc_events_close.obj' 'GTOS/pad_stop_west.obj' 'common/vsync_list_stop.obj' 'GTOS/vsync_cb_dispatch.obj' 'common/player_pad.obj' 'GTOS/pad_update.obj' 'GTOS/vsync_cb_unregister.obj' 'GTOS/calc_edc.obj' 'GTOS/mc_io.obj' 'GTOS/gtos_sound_data.obj' 'GTOS/mc_list_files.obj' 'GTOS/mc_read_blocks.obj' 'GTOS/mc_blocks.obj' 'common/mc_format_card.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTOS/bios_open_event.obj' 'common/pad_buttons.obj' 'GTOS/pad_act_update_port.obj' 'common/mc_port_to_channel.obj' 'GTOS/mc_event_consume.obj' 'common/mc_decode_event_status.obj' 'GTOS/mc_io_create_file.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/seq_set_master_volume.obj' 'sound/sound_init.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/spu_reverb_volume.obj' 'sound/sound_quit.obj' 'sound/seq_stop.obj' 'sound/seq_open.obj' 'sound/seq_play.obj' 'sound/seq_bank_relocate.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/seq_fade.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtos.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'crt/rdata_pad.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'common/heap_free.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTOS/gtos_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMENU_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMENU/gtmenu_bss.obj' 'GTMENU/garage_unpack_ids.obj' 'GTMENU/startup.obj' 'GTMENU/hw_shutdown.obj' 'GTMENU/gtmenu_exit_to_exe_west.obj' 'GTMENU/main.obj' 'GTMENU/exit_and_save.obj' 'GTMENU/divdi3.obj' 'GTMENU/load_notices_dat.obj' 'GTMENU/angle_wrap.obj' 'GTMENU/cursor_snap.obj' 'GTMENU/cursor_move.obj' 'GTMENU/gtmenu_graphic_west.obj' 'GTMENU/item_list.obj' 'GTMENU/game_day_ctrl.obj' 'GTMENU/shop_lists.obj' 'GTMENU/sound_tick.obj' 'GTMENU/sound_apply_volume_options.obj' 'GTMENU/menu_audio.obj' 'GTMENU/bgm_change.obj' 'GTMENU/menu_bgm_vol.obj' 'GTMENU/menu_sfx.obj' 'GTMENU/gtmenu_run.obj' 'GTMENU/bgm_change_west.obj' 'GTMENU/save_state_access.obj' 'GTMENU/apply_loaded_save_us.obj' 'GTMENU/save_pack_buf.obj' 'GTMENU/car_db.obj' 'GTMENU/car_db_entry.obj' 'GTMENU/car_filter.obj' 'GTMENU/trade_select_car.obj' 'GTMENU/trade_buy.obj' 'GTMENU/trade_car_info.obj' 'GTMENU/trade_screen.obj' 'GTMENU/trade_state.obj' 'GTMENU/trade_set_page.obj' 'GTMENU/part_install.obj' 'GTMENU/gtmenu_bss_mid.obj' 'GTMENU/part_ownership.obj' 'GTMENU/page_table_lookup.obj' 'GTMENU/carinfo_overlay.obj' 'GTMENU/carinfo_close.obj' 'GTMENU/carinfo_command.obj' 'GTMENU/carinfo_viewport.obj' 'GTMENU/carinfo_more.obj' 'GTMENU/carinfo_offer.obj' 'GTMENU/dealer_list_prepare.obj' 'GTMENU/list_menu_draw_west.obj' 'GTMENU/garage_list_prep.obj' 'GTMENU/menu_img_open.obj' 'GTMENU/gtmenu_init.obj' 'GTMENU/submit_frame.obj' 'GTMENU/page_init.obj' 'GTMENU/press_button.obj' 'GTMENU/pal_letterbox.obj' 'GTMENU/page_widget_alloc.obj' 'GTMENU/load_files.obj' 'GTMENU/menu_resources.obj' 'GTMENU/ui_pulse_wave.obj' 'GTMENU/draw_text_in_box.obj' 'GTMENU/draw_text_centered.obj' 'GTMENU/vs_screen.obj' 'GTMENU/scroll_list_lifecycle.obj' 'GTMENU/scroll_list_draw_part_row.obj' 'GTMENU/scroll_list_draw.obj' 'GTMENU/menu_font_emit_tpage.obj' 'GTMENU/menu_font_draw_char.obj' 'GTMENU/menu_font_char_advance_us.obj' 'GTMENU/menu_font.obj' 'GTMENU/reset_save_load_slot_west.obj' 'GTMENU/darken_box.obj' 'GTMENU/draw_menu_page.obj' 'GTMENU/submit_front_ot.obj' 'GTMENU/mc_request_init.obj' 'GTMENU/save_checksum_ok.obj' 'GTMENU/upload_kanji_vram.obj' 'GTMENU/flush_menu_frames.obj' 'GTMENU/parts_shop_list.obj' 'GTMENU/dealer_list_draw.obj' 'GTMENU/racing_mod_shop.obj' 'GTMENU/put_on_part.obj' 'GTMENU/car_power_calc.obj' 'GTMENU/is_special_race_car.obj' 'GTMENU/alloc_primary_ot_buffers.obj' 'GTMENU/menu_ot_pools.obj' 'GTMENU/get_front_ot.obj' 'GTMENU/car_preview.obj' 'GTMENU/car_preview_draw.obj' 'GTMENU/car_preview_current_car.obj' 'GTMENU/car_spec.obj' 'GTMENU/unit_convert_west.obj' 'GTMENU/car_logo_reset.obj' 'GTMENU/load_car_logo_us.obj' 'GTMENU/menu_default_event.obj' 'GTMENU/carinfo_more_panel.obj' 'GTMENU/carinfo_more_open_west.obj' 'GTMENU/confirm_dialog.obj' 'GTMENU/confirm_open.obj' 'GTMENU/menu_command_dispatch.obj' 'GTMENU/pulse_box_reset.obj' 'GTMENU/menu_status_widgets.obj' 'GTMENU/resource_name_index.obj' 'GTMENU/init_menu_display.obj' 'GTMENU/input_init.obj' 'GTMENU/cursor_history_set.obj' 'GTMENU/open_menu_entry_page.obj' 'GTMENU/kanji_vram_cache.obj' 'GTMENU/menu_frame_step.obj' 'GTMENU/free_page_nodes.obj' 'GTMENU/free_page_anchors.obj' 'GTMENU/cursor_rects.obj' 'GTMENU/set_cursor_hit_pos_us.obj' 'GTMENU/cursor_pos_nav.obj' 'GTMENU/menu_resource_archive.obj' 'GTMENU/menu_icons.obj' 'GTMENU/menu_pad_ctrl.obj' 'GTMENU/set_game_mode.obj' 'GTMENU/add_draw_area.obj' 'GTMENU/selection_bar.obj' 'GTMENU/gtmenu_fonts.obj' 'GTMENU/draw_page_nodes.obj' 'GTMENU/page_layout.obj' 'GTMENU/page_background.obj' 'GTMENU/load_background_image.obj' 'GTMENU/load_and_draw_background_tim.obj' 'GTMENU/load_background_image_eu.obj' 'GTMENU/draw_background_tiles.obj' 'GTMENU/free_link_area_groups.obj' 'GTMENU/page_tag_parse.obj' 'GTMENU/parse_tag_body.obj' 'GTMENU/parse_tag_br.obj' 'GTMENU/parse_tag_table.obj' 'GTMENU/page_tag_table_parse.obj' 'GTMENU/append_page_text.obj' 'GTMENU/append_page_node.obj' 'GTMENU/cursor_visibility.obj' 'GTMENU/title_timeout.obj' 'GTMENU/used_sell_close.obj' 'GTMENU/carwash_draw.obj' 'GTMENU/carwash_open.obj' 'GTMENU/draw_kanji_text.obj' 'GTMENU/save_load_draw_choice.obj' 'GTMENU/save_load_draw_footer_us.obj' 'GTMENU/save_load_draw.obj' 'GTMENU/save_load_state_machine.obj' 'GTMENU/save_load_event.obj' 'GTMENU/race_info.obj' 'GTMENU/page_cursor_draw.obj' 'GTMENU/begin_page_anchor.obj' 'GTMENU/page_box_table.obj' 'GTMENU/append_page_anchor.obj' 'GTMENU/page_stream_bg.obj' 'GTMENU/page_break.obj' 'GTMENU/page_nodes.obj' 'GTMENU/cursor_save_bg.obj' 'GTMENU/text_align.obj' 'GTMENU/page_elements.obj' 'GTMENU/append_link_area_group.obj' 'GTMENU/page_link_rects.obj' 'GTMENU/append_page_link_rect.obj' 'GTMENU/measure_text_nodes.obj' 'GTMENU/measure_text_control.obj' 'GTMENU/build_transmission_spec.obj' 'GTMENU/build_gear_chart.obj' 'GTMENU/dyno_gear_chart.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMENU/dyno_curve.obj' 'sound/sound_init.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/seq_set_master_volume.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/spu_reverb_volume.obj' 'sound/sound_quit.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/seq_bank_relocate.obj' 'sound/seq_open.obj' 'sound/seq_play.obj' 'sound/seq_fade.obj' 'sound/seq_stop.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'GTMENU/cd_dir.obj' 'common/load_system_dat.obj' 'GTMENU/gtmenu_spu_state_load.obj' 'common/cd_load_file_retry.obj' 'GTMENU/gtmenu_spu_state_save.obj' 'common/exec_image.obj' 'GTMENU/exec_overlay_image.obj' 'GTMENU/upload_tim_default.obj' 'GTMENU/draw_end_screen_strips.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTMENU/find_carcode_index.obj' 'GTMENU/lookup_car_db_entry.obj' 'common/load_carinf_db.obj' 'GTMENU/car_parts_apply.obj' 'common/table_row.obj' 'GTMENU/car_part_lookup.obj' 'GTMENU/draw_filled_rect.obj' 'GTMENU/emit_draw_area_prim.obj' 'GTMENU/car_colors.obj' 'GTMENU/upload_tim_image.obj' 'common/glyph_cache_flush.obj' 'GTMENU/disp_draw_ot.obj' 'common/draw_rect_outline.obj' 'common/draw_line_f2.obj' 'GTMENU/tpage_prim.obj' 'GTMENU/disp_reset_ot.obj' 'common/prim_buf_init.obj' 'GTMENU/gtmenu_ot_insert.obj' 'GTMENU/car_file_set_base.obj' 'GTMENU/gtmenu_sincos.obj' 'GTMENU/car_file_slots.obj' 'common/camera_build_frustum.obj' 'common/transform_init.obj' 'common/rotation_from_yxz.obj' 'common/rotate_vector_long.obj' 'common/camera_build_view_rotation.obj' 'common/set_camera.obj' 'GTMENU/draw_car_3d.obj' 'GTOS/car_shadow_render.obj' 'common/set_rot_matrix_neg_y.obj' 'GTMENU/emit_sprt_prim.obj' 'GTMENU/format_lap_time_us.obj' 'GTMENU/disp_set_video_mode.obj' 'GTMENU/glyph_cache_init.obj' 'GTMENU/disp_begin_frame.obj' 'GTMENU/decompress_archive_entry.obj' 'GTMENU/upload_tim_block.obj' 'common/jis_to_sjis.obj' 'GTMENU/draw_glyph_16_us.obj' 'common/gtzip_decompress.obj' 'GTMENU/gtmenu_save_icon.obj' 'GTMENU/mdec_vlc_decode.obj' 'GTMENU/draw_convex_poly_f.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_expand_1bpp_4bpp.obj' 'GTMENU/cd_set_idle_callbacks.obj' 'GTMENU/cd_pause_stream.obj' 'common/packed_str_at.obj' 'GTMENU/cd_load.obj' 'GTMENU/display_loop.obj' 'GTMENU/cd_search_file.obj' 'common/cd_read_lz_stream.obj' 'GTMENU/get_carcode_count.obj' 'GTMENU/init_carinf_subtable.obj' 'GTMENU/ot_vsync.obj' 'common/disp_apply_envs.obj' 'GTMENU/gtmenu_ot_reset.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMENU/car_model_load.obj' 'common/camera_frustum.obj' 'common/matrix_to_rot.obj' 'GTMENU/matrix_ops.obj' 'common/copy_camera.obj' 'GTMENU/gte_matrix.obj' 'GTMENU/matrix_shift_left.obj' 'common/matrix_shift_right.obj' 'GTMENU/gte_light_matrix.obj' 'GTMENU/frustum_test_bbox.obj' 'GTMENU/gte_vector.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMENU/wheel_build_matrix.obj' 'GTMENU/gtmenu_meshes.obj' 'GTMENU/draw_car_wheel.obj' 'GTMENU/gtmenu_video_modes.obj' 'common/clip_poly_flat.obj' 'GTMENU/prim_buf_select_disp.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'common/kanji_nibble_aa_lut.obj' 'GTMENU/gtmenu_huff.obj' 'GTMENU/cd_status.obj' 'GTMENU/gtmenu_ot_last_tag.obj' 'common/disp_put_disp_env.obj' 'GTMENU/model_square_lod_dists.obj' 'common/camera_build_horiz_planes.obj' 'common/fixed_asin.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMENU/gtmenu_math_tables.obj' 'GTMENU/prim_buf_switch.obj' 'common/bcd_to_uint.obj' 'GTMENU/cd_async_cmd.obj' 'common/vec2_normalize_q12.obj' 'GTMENU/pad_hw_init.obj' 'GTMENU/vsync_mgr_init.obj' 'GTMENU/pad_port_is_idle.obj' 'GTMENU/pad_hw_shutdown.obj' 'GTMENU/vsync_mgr_shutdown.obj' 'GTMENU/compute_state_checksum.obj' 'GTMENU/mc_driver.obj' 'GTMENU/pad_poll_all.obj' 'GTMENU/mc_create_save_file.obj' 'GTMENU/pad_raw.obj' 'GTMENU/mc_format_slot.obj' 'common/spu_set_transfer_mode.obj' 'common/spu_set_transfer_addr.obj' 'GTMENU/vsync_events.obj' 'common/mc_port_to_channel.obj' 'GTMENU/mc_poll_events.obj' 'common/mc_decode_event_status.obj' 'GTMENU/pad_poll_actuator.obj' 'common/pad_buttons.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtmenu.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_free.obj' 'common/heap_alloc.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMENU/gtmenu_realloc.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_strcpy.obj' 'GTMENU/gtmenu_strcasecmp.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'GTMAIN/crt_atoi.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_merge_next.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/str_skip_token.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMENU/gtmenu_crt_buf.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTMENU/gtmenu_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMAIN_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMAIN/gtmain_bss.obj' 'GTMAIN/course_block_draw.obj' 'GTMAIN/course_block_draw_clipped.obj' 'GTMAIN/scene_mesh_draw.obj' 'GTMAIN/scene_mesh_draw_clipped.obj' 'GTMAIN/gtmain_entry.obj' 'GTMAIN/gtmain_audio_tick.obj' 'GTMAIN/init.obj' 'GTMAIN/gtmain_shutdown.obj' 'GTMAIN/sky_draw_mesh.obj' 'GTMAIN/sky_draw.obj' 'GTMAIN/sky_file_west.obj' 'GTMAIN/sky_flat_textures.obj' 'GTMAIN/camera_cycle_car.obj' 'GTMAIN/rotation_from_direction.obj' 'GTMAIN/course_camera.obj' 'GTMAIN/camera_path_sample.obj' 'GTMAIN/camera_fixed_presets.obj' 'GTMAIN/race_camera.obj' 'GTMAIN/camera_queries.obj' 'GTMAIN/car_spec_load.obj' 'GTMAIN/player_reset.obj' 'GTMAIN/opponent_lineup.obj' 'GTMAIN/car_color_group.obj' 'GTMAIN/opponent_qualify.obj' 'GTMAIN/car_loader_tables.obj' 'GTMAIN/race_param_index.obj' 'GTMAIN/race_entries.obj' 'GTMAIN/car_half_extents.obj' 'GTMAIN/race_grid_init.obj' 'GTMAIN/championship_points.obj' 'GTMAIN/race_cars_step.obj' 'GTMAIN/race_standings_draw.obj' 'GTMAIN/championship_standings_draw.obj' 'GTMAIN/car_camera_sort.obj' 'GTMAIN/car_render_lighting.obj' 'GTMAIN/car_model_draw.obj' 'GTMAIN/race_cars_draw.obj' 'GTMAIN/ghost_replay_update.obj' 'GTMAIN/course_car_lighting.obj' 'GTMAIN/replay_car_count_west.obj' 'GTMAIN/race_car_models_load.obj' 'GTMAIN/trophy_models_load.obj' 'GTMAIN/championship_theme.obj' 'GTMAIN/gt_event_record.obj' 'GTMAIN/championship_opponents.obj' 'GTMAIN/gt_event_records.obj' 'GTMAIN/race_credits_award.obj' 'GTMAIN/race_prize_award.obj' 'GTMAIN/championship_finish.obj' 'GTMAIN/championship_finish_update.obj' 'GTMAIN/speed_test_draw.obj' 'GTMAIN/free_run_records_load.obj' 'GTMAIN/speed_test_title.obj' 'GTMAIN/course_sectors.obj' 'GTMAIN/course_fog_lut.obj' 'GTMAIN/loaded_course_reset.obj' 'GTMAIN/gtmain_class_records.obj' 'GTMAIN/course_load.obj' 'GTMAIN/gtmain_crs_dbg_rdata.obj' 'GTMAIN/surface_polygon_find.obj' 'GTMAIN/course_blocks_draw.obj' 'GTMAIN/course_surface_query.obj' 'GTMAIN/arcade_opponents.obj' 'GTMAIN/arcade_finish.obj' 'GTMAIN/time_attack_finish.obj' 'GTMAIN/battle_finish.obj' 'GTMAIN/arcade_car_count.obj' 'GTMAIN/course_billboards_draw.obj' 'GTMAIN/draw_course_light_flares.obj' 'GTMAIN/course_block_matrix.obj' 'GTMAIN/course_block_lod_draw.obj' 'GTMAIN/font_page_load_west.obj' 'GTMAIN/race_session.obj' 'GTMAIN/course_2p_select.obj' 'GTMAIN/string_list_index.obj' 'GTMAIN/course_indices.obj' 'GTMAIN/arcade_session.obj' 'GTMAIN/car_dirt_level.obj' 'GTMAIN/championship_session.obj' 'GTMAIN/gtmain_course_keys_west.obj' 'GTMAIN/gt_mode_session.obj' 'GTMAIN/replay_session.obj' 'GTMAIN/session.obj' 'GTMAIN/loading_banner_draw.obj' 'GTMAIN/apply_volume_west.obj' 'GTMAIN/player_pad_axes_reset.obj' 'GTMAIN/description_text.obj' 'GTMAIN/description_panel.obj' 'GTMAIN/license_exam_ui.obj' 'GTMAIN/gtmain_license_tests_west.obj' 'GTMAIN/license_briefing.obj' 'GTMAIN/license_description.obj' 'GTMAIN/license_result_draw.obj' 'GTMAIN/license_record.obj' 'GTMAIN/blank_display.obj' 'GTMAIN/race_buffers.obj' 'GTMAIN/xa_track_restart.obj' 'GTMAIN/play_xa_track.obj' 'GTMAIN/pad_vibration_stop.obj' 'GTMAIN/race_stage_load.obj' 'GTMAIN/replay_header_init.obj' 'GTMAIN/replay_times_commit.obj' 'GTMAIN/race_finish.obj' 'GTMAIN/race_frame_loop.obj' 'GTMAIN/msg_dat.obj' 'GTMAIN/meter_point_rotate.obj' 'GTMAIN/hud_meter.obj' 'GTMAIN/hud_tacho_quad.obj' 'GTMAIN/pause_menu_noop_west.obj' 'GTMAIN/wheel_icon_tim.obj' 'GTMAIN/tire_temperature_color.obj' 'GTMAIN/save_replay_io.obj' 'GTMAIN/pad_connected.obj' 'GTMAIN/pause_menu_setup.obj' 'GTMAIN/pause_menu_init_eu.obj' 'GTMAIN/pause_menu_update.obj' 'GTMAIN/input_stream.obj' 'GTMAIN/lap_timing.obj' 'GTMAIN/gtmain_car_table.obj' 'GTMAIN/gtmain_selection.obj' 'GTMAIN/gtmain_race_tables.obj' 'GTMAIN/race_timers_update.obj' 'GTMAIN/quad_words_copy.obj' 'GTMAIN/tim_image_skip_load.obj' 'GTMAIN/smoke_effect_noop_west.obj' 'GTMAIN/smoke_billboards.obj' 'GTMAIN/draw_object_light_flares.obj' 'GTMAIN/course_objects_draw.obj' 'GTMAIN/course_data_skip_entries.obj' 'GTMAIN/center_text_entries.obj' 'GTMAIN/race_labels_west.obj' 'GTMAIN/race_result_headings.obj' 'GTMAIN/race_status_banner.obj' 'GTMAIN/race_position_us.obj' 'GTMAIN/lap_counter_draw.obj' 'GTMAIN/lap_record_banner.obj' 'GTMAIN/hud_overlays.obj' 'GTMAIN/mode_race_hud.obj' 'GTMAIN/race_banners.obj' 'GTMAIN/gtmain_menu_panel.obj' 'GTMAIN/gtmain_replay_panel.obj' 'GTMAIN/transmission_choice_update.obj' 'GTMAIN/tim_upload.obj' 'GTMAIN/tex_table_load_tims.obj' 'GTMAIN/race_sfx.obj' 'GTMAIN/car_engines.obj' 'GTMAIN/race_audio_banks.obj' 'GTMAIN/car_banks.obj' 'GTMAIN/result_screen_ctrl.obj' 'GTMAIN/result_draw_names.obj' 'GTMAIN/result_update.obj' 'GTMAIN/result_screen.obj' 'GTMAIN/vs_result_update.obj' 'GTMAIN/vs_result_draw.obj' 'GTMAIN/vs_result_init.obj' 'GTMAIN/speed_test_result.obj' 'GTMAIN/name_entry_draw_west.obj' 'GTMAIN/name_entry_init.obj' 'GTMAIN/400m_result.obj' 'GTMAIN/speed_test_time_result.obj' 'GTMAIN/max_speed_result.obj' 'GTMAIN/prize_screens.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTMAIN/arcade_unlocks.obj' 'GTMAIN/menu_call_callback.obj' 'GTMAIN/strip_arcade_course_prefix.obj' 'GTMAIN/menu_stack_push.obj' 'GTOS/menu_slide_start.obj' 'GTMAIN/menu_slide_transition.obj' 'GTMAIN/menu_system_update.obj' 'GTMAIN/draw_west_label_if_enabled.obj' 'GTMAIN/draw_mixed_kanji_string.obj' 'GTMAIN/west_label_width.obj' 'GTMAIN/kanji_enable.obj' 'GTMAIN/fixed_number_text_width.obj' 'GTMAIN/draw_fixed_number_text.obj' 'GTMAIN/spin_quick_menu_car.obj' 'GTMAIN/race_menu_names.obj' 'GTMAIN/quick_menu_update.obj' 'GTMAIN/quick_menu_draw.obj' 'GTMAIN/race_grid_update.obj' 'GTMAIN/record_time.obj' 'GTMAIN/quick_menu_records.obj' 'GTMAIN/quick_menu_screens.obj' 'GTMAIN/quick_menu.obj' 'GTMAIN/race_hud_noop.obj' 'GTMAIN/tuning_screen_draw_noop_west.obj' 'GTMAIN/license_title_header.obj' 'GTMAIN/license_result.obj' 'GTMAIN/license_menu_update.obj' 'GTMAIN/draw_license_test_badge_eu.obj' 'GTMAIN/license_menu_draw.obj' 'GTMAIN/gtmain_license_screens.obj' 'GTMAIN/license_records_update.obj' 'GTMAIN/gtmain_west_license_records.obj' 'GTMAIN/pit_menu_assets.obj' 'GTMAIN/gtmain_west_pit_records.obj' 'GTMAIN/pit_menu.obj' 'GTMAIN/race_menu_root_update.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTMAIN/race_menu_loop_setup.obj' 'GTMAIN/race_menu_loop_setup_eu.obj' 'GTMAIN/menu_context_init.obj' 'GTMAIN/race_menu_run_loop_eu.obj' 'GTMAIN/draw_spaced_text.obj' 'GTMAIN/text_fixed_pitch.obj' 'GTOS/format_power.obj' 'GTMAIN/time_has_hours.obj' 'common/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTMAIN/draw_flat_triangle.obj' 'GTMAIN/scroll_menu_reset.obj' 'GTMAIN/scroll_menu_sync_previous.obj' 'GTMAIN/scroll_menu_height.obj' 'GTOS/scroll_menu_draw.obj' 'GTMAIN/draw_car_preview.obj' 'GTMAIN/keyboard_state_init.obj' 'GTMAIN/keyboard_ui.obj' 'GTMAIN/keyboard_text_field.obj' 'GTMAIN/keyboard_char_slots.obj' 'common/keyboard_draw.obj' 'GTMAIN/gtmain_frontend_text.obj' 'GTMAIN/machine_get.obj' 'GTMAIN/render_menu_model.obj' 'GTMAIN/relocate_prize_model_set.obj' 'GTOS/gtmain_car_display.obj' 'GTMAIN/mc_invoke_draw_callback.obj' 'GTMAIN/mc_text_style_west.obj' 'GTMAIN/mc_notice.obj' 'GTMAIN/mc_clear_work_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTMAIN/mc_cancel_flag.obj' 'GTMAIN/mc_choice_input.obj' 'GTMAIN/mc_state_machine.obj' 'GTOS/gtmain_front_icons.obj' 'GTMAIN/gtmain_part_icons.obj' 'GTMAIN/mc_choice_transition.obj' 'GTOS/mc_screen.obj' 'GTMAIN/mc_set_file.obj' 'GTMAIN/mc_game_data_file.obj' 'GTMAIN/mc_file_prepare.obj' 'GTMAIN/draw_record_row.obj' 'GTMAIN/tab_bar.obj' 'GTOS/menu_list_draw.obj' 'GTMAIN/setup_invoke_handler.obj' 'GTMAIN/setup_value_to_level.obj' 'GTMAIN/setup_suspension.obj' 'GTMAIN/setup_stabilizer_west.obj' 'GTMAIN/setup_brake.obj' 'GTMAIN/setup_part_dispatch.obj' 'GTMAIN/setting_save_gear_ratios.obj' 'GTMAIN/tune_write_downforce.obj' 'GTMAIN/tune_setting_read.obj' 'GTMAIN/tune_pit_menu.obj' 'GTMAIN/tune_file.obj' 'GTMAIN/tune_file_draw.obj' 'GTMAIN/tune_setup_page_us.obj' 'GTMAIN/tune_setup_input.obj' 'GTMAIN/tune_screen_draw.obj' 'GTMAIN/machine_status_init.obj' 'GTMAIN/tune_setup_page.obj' 'GTMAIN/tune_part_summary_input.obj' 'GTMAIN/tune_part_summary_draw.obj' 'GTMAIN/tune_part_list.obj' 'GTMAIN/tune_setting_input.obj' 'GTMAIN/tune_setting_ui.obj' 'GTOS/choice_draw.obj' 'GTMAIN/mc_setting_ops.obj' 'GTMAIN/mc_setting_slot_valid.obj' 'GTMAIN/mc_setting_load.obj' 'GTMAIN/mc_setting_set_edc.obj' 'GTMAIN/mc_setting_check_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTMAIN/mc_setting_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTMAIN/mc_setting_name_init.obj' 'GTMAIN/setting_name_draw.obj' 'GTMAIN/mc_name_bufs.obj' 'GTOS/load_replay.obj' 'GTOS/gtmain_replay_usage_bar_draw.obj' 'GTOS/gtmain_string_truncate_ellipsis.obj' 'GTMAIN/mc_replay_entry_draw.obj' 'GTMAIN/replay_list_build.obj' 'GTMAIN/replay_blocks_ui.obj' 'GTOS/replay_blocks_draw.obj' 'GTMAIN/mc_replay_list.obj' 'GTMAIN/mc_name_keyboard_draw.obj' 'GTMAIN/mc_replay_name_input.obj' 'GTMAIN/replay_edc.obj' 'GTMAIN/tuning_update.obj' 'GTMAIN/tuning_screen_draw_noop.obj' 'GTMAIN/tuning_init.obj' 'GTOS/part_mask.obj' 'GTMAIN/part_masks.obj' 'GTMAIN/gtmain_tune_data.obj' 'GTMAIN/parts_check.obj' 'GTOS/gtmain_tune_apply.obj' 'GTMAIN/tune_part_groups_refresh.obj' 'GTOS/tune_populate_part_slots.obj' 'GTMAIN/tune_icon_menu_reset.obj' 'GTMAIN/chart_line_draw.obj' 'GTMAIN/chart_draw.obj' 'GTMAIN/dyno_bounds_update.obj' 'GTMAIN/setting_slider_reset.obj' 'GTMAIN/demo_replay_input.obj' 'GTMAIN/car_speed_limit.obj' 'GTMAIN/gtmain_race_setup.obj' 'GTMAIN/car_physics_reset.obj' 'GTMAIN/car_init.obj' 'GTMAIN/game_mode_settings.obj' 'GTMAIN/car_aero_pose.obj' 'GTMAIN/steer_scale_table.obj' 'GTMAIN/step_race_physics.obj' 'GTMAIN/pit_jack_lift_height.obj' 'GTMAIN/ai_lerp_by_speed.obj' 'GTMAIN/course_lines_init.obj' 'GTMAIN/course_line_pit_entry.obj' 'GTMAIN/course_line_toward_1.obj' 'GTMAIN/course_line_follow.obj' 'GTMAIN/ai_clamp_control.obj' 'GTMAIN/ai_sample_lookahead.obj' 'GTMAIN/ai_drive_race.obj' 'GTMAIN/race_progress.obj' 'GTMAIN/car_build_transmission.obj' 'GTMENU/build_gear_chart.obj' 'GTMAIN/tire_slip_physics.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMAIN/engine_calc_boost_clamped.obj' 'GTMAIN/engine_torque_curve.obj' 'GTMAIN/build_euler_basis.obj' 'GTMAIN/wheel_contacts.obj' 'GTMAIN/solve_wheel_suspension.obj' 'GTMAIN/car_suspension.obj' 'GTMAIN/set_catchup_base_scale.obj' 'GTMAIN/catchup_params_init.obj' 'GTMAIN/battle_apply_catchup.obj' 'GTMAIN/battle_update_catchup_us.obj' 'GTMAIN/battle_update_catchup.obj' 'GTMAIN/ai_catchup.obj' 'GTMAIN/car_update_time_step.obj' 'GTMAIN/race_standings.obj' 'GTMAIN/car_apply_player_input.obj' 'GTMAIN/car_scale_step_delta.obj' 'GTMAIN/car_collision.obj' 'GTMAIN/car_engine_torque.obj' 'GTMAIN/curve_table_lookup.obj' 'GTMAIN/car_proximity.obj' 'common/clip_poly_flat.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMAIN/spu_read_gtos_state.obj' 'common/load_system_dat.obj' 'GTMAIN/spu_write_gtos_state.obj' 'common/cd_load_file_retry.obj' 'common/exec_image.obj' 'GTMAIN/exec_overlay_from_stack.obj' 'GTMAIN/gte_mv_matrix.obj' 'GTOS/clip_poly_ft.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/vec3_lerp_q12.obj' 'common/rotation_from_yxz.obj' 'GTMAIN/angles_lerp.obj' 'common/rotate_vector_long.obj' 'common/camera_build_frustum.obj' 'common/camera_build_view_rotation.obj' 'GTMAIN/vector_subtract.obj' 'GTMAIN/short_vector_normalize.obj' 'GTMAIN/car_db_lookup.obj' 'GTMAIN/build_car_spec_from_parts.obj' 'GTMAIN/set_part_settings.obj' 'common/table_row.obj' 'GTMAIN/car_parts_owned.obj' 'common/gt_trig_tables.obj' 'common/load_carinf_db.obj' 'GTMAIN/car_name_by_index.obj' 'GTMAIN/skip_packed_entries.obj' 'BOOT/timer_seed.obj' 'GTMAIN/car_paint_colors.obj' 'GTMAIN/car_file.obj' 'GTMAIN/set_car_loader.obj' 'GTMAIN/clear_ots.obj' 'common/matrix_to_rot.obj' 'GTMAIN/font_draw_char.obj' 'common/font_set_pos.obj' 'GTMAIN/font_set_spacing_west.obj' 'GTMAIN/bmp_font.obj' 'common/font_string_width.obj' 'GTMAIN/font_print_string.obj' 'GTMAIN/format_race_time.obj' 'GTMAIN/gtmain_car_dbg_rdata.obj' 'GTOS/car_body_render.obj' 'GTMAIN/car_emit_clut_swap.obj' 'GTMAIN/wheel_apply_matrix.obj' 'GTOS/wheel_mesh_render.obj' 'GTMAIN/render_shadow_mesh.obj' 'GTMAIN/course_info_by_index.obj' 'GTMAIN/gtmain_meshes.obj' 'GTMAIN/set_car_model_bank.obj' 'GTMAIN/gtmain_atan_table.obj' 'GTMAIN/load_car_models.obj' 'GTMAIN/blend_color16.obj' 'GTMAIN/find_course_by_name.obj' 'GTMAIN/dot_long_short.obj' 'GTMAIN/lod_table_square_dists.obj' 'GTMAIN/course_code_by_index.obj' 'GTMAIN/course_name_by_index.obj' 'GTMAIN/course_archive_path.obj' 'GTMAIN/gte_load_matrix_neg_y.obj' 'GTMAIN/frustum_cull_points.obj' 'GTMAIN/font_load_gamefont_west.obj' 'GTMAIN/video_set_mode.obj' 'GTMAIN/xa_init_stream_sector.obj' 'GTMAIN/video_ot_last_tag.obj' 'GTMAIN/ot_init_buffers.obj' 'common/prim_buf_init.obj' 'GTMAIN/video_set_vsync_interval.obj' 'GTMAIN/video_set_bg_color.obj' 'GTMAIN/frame_loop.obj' 'GTMAIN/init_pad_config.obj' 'GTMAIN/gtmain_add_draw_area.obj' 'GTMAIN/draw_rect_poly.obj' 'GTMAIN/add_tpage_prim.obj' 'common/draw_line_f2.obj' 'common/draw_rect_outline.obj' 'common/glyph_cache_flush.obj' 'GTMAIN/video_apply_draw_env.obj' 'GTMAIN/ot_register.obj' 'GTMAIN/xa_stream_callbacks.obj' 'common/xa_can_start.obj' 'GTMAIN/xa_playback.obj' 'GTMAIN/xa_resume_if_active_west.obj' 'GTMAIN/xa_song_track.obj' 'GTOS/gtos_mc_icons.obj' 'GTMAIN/gtmain_octant.obj' 'GTMAIN/gtmain_fonts.obj' 'GTMAIN/xa_set_track.obj' 'GTMAIN/xa_start_track.obj' 'GTMAIN/cd_xa_stop.obj' 'GTMAIN/ot_clear_pool.obj' 'common/prim_buf_select.obj' 'GTMAIN/ot_draw.obj' 'GTMAIN/gtmain_matrix_mul.obj' 'GTMAIN/vector_add.obj' 'common/set_camera.obj' 'GTMAIN/tim_upload_block.obj' 'common/gtzip_unpack.obj' 'GTMAIN/tim_upload_image.obj' 'common/add_sprite_prim.obj' 'common/set_rot_matrix_neg_y.obj' 'GTMAIN/gte_matrix_scale.obj' 'GTMAIN/gtmain_matrix_shift_left.obj' 'GTMAIN/matrix_vector.obj' 'GTMAIN/sfx_play_entry.obj' 'GTMAIN/short_vector_dot.obj' 'common/vec2_normalize_q12.obj' 'GTMAIN/inst_bank_load.obj' 'GTMAIN/car_upload_texture.obj' 'GTMAIN/glyph_cache_reset.obj' 'GTMAIN/glyph_cache_draw_kanji_us.obj' 'GTMAIN/pack_decompress_entry.obj' 'GTMAIN/font_emit_tpage.obj' 'common/transform_init.obj' 'common/model_relocate.obj' 'GTMAIN/gtmain_post_font_data.obj' 'GTOS/model_set_relocate.obj' 'GTOS/car_wheels_render.obj' 'GTMAIN/gtmain_matrix_neg_y.obj' 'GTMAIN/glyph_cache_kanji.obj' 'common/gtzip_decompress.obj' 'GTMAIN/atan2_long.obj' 'common/packed_str_at.obj' 'GTMAIN/cd_file_load.obj' 'common/cd_read_lz_stream.obj' 'common/camera_frustum.obj' 'GTMAIN/car_count.obj' 'GTMAIN/carinf_manifest.obj' 'common/fixed_asin.obj' 'GTMAIN/font_render_string.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMAIN/car_archive_load_entry.obj' 'GTMAIN/course_count.obj' 'GTMAIN/font_upload_sheet.obj' 'GTMAIN/music_track_count.obj' 'GTMAIN/sky_or_music_file.obj' 'GTMAIN/ot_last_tag.obj' 'common/ot_pool_init.obj' 'GTMAIN/video_ot.obj' 'GTMAIN/ot_prim_video.obj' 'GTMAIN/cd_xa_track.obj' 'GTMAIN/font_set_spacing.obj' 'GTMAIN/xa_set_range.obj' 'BOOT/random_order.obj' 'GTMAIN/xa_request_stop.obj' 'common/copy_camera.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMAIN/model_relocate_tail.obj' 'GTMAIN/iso_dir_cache.obj' 'common/iso_find_dir_entry.obj' 'GTMAIN/cd_read.obj' 'GTMAIN/gtmain_math_tables.obj' 'GTMAIN/cd_read_cancel.obj' 'common/camera_build_horiz_planes.obj' 'GTMAIN/video_apply_envs.obj' 'common/bcd_to_uint.obj' 'GTMAIN/uint_to_bcd.obj' 'common/cd_send_cmd.obj' 'GTMAIN/music_track_name.obj' 'GTMAIN/cd_set_read_buffer.obj' 'GTMAIN/video_apply_disp_env.obj' 'GTMAIN/pad_init_direct.obj' 'GTMAIN/vsync_system.obj' 'GTMAIN/mc_close_events.obj' 'GTMAIN/pad_port_settled.obj' 'GTMAIN/pad_stop_com.obj' 'common/vsync_list_stop.obj' 'GTMAIN/pad_set_actuator.obj' 'common/player_pad.obj' 'GTMAIN/pad_update.obj' 'GTMAIN/mc_driver_core.obj' 'GTMAIN/crt_file_constants.obj' 'GTMAIN/mc_files.obj' 'common/mc_format_card.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTMAIN/vsync_list_dispatch.obj' 'GTMAIN/spu_set_cd_audio_enable.obj' 'GTMAIN/vsync_list_remove.obj' 'GTMAIN/open_enabled_event.obj' 'common/pad_buttons.obj' 'GTMAIN/player_pad_update_actuators.obj' 'common/mc_port_to_channel.obj' 'GTMAIN/mc_read_event_flags.obj' 'common/mc_decode_event_status.obj' 'GTMAIN/mc_create_file.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memmove.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_strlen.obj' 'common/heap_alloc.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'common/heap_free.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/str_skip_token.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/gtmain_crt_data.obj' 'GTMAIN/crt_getcwd.obj' 'sound/engine_sound.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/sound_init.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/sound_quit.obj' 'sound/spu_reverb_volume.obj' 'sound/voice_pan_volume.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_play.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_reverb.obj' 'sound/spu_dma_upload.obj' 'sound/inst_bank_relocate.obj' 'sound/voice_set_priority.obj' 'sound/seq_fade.obj' 'sound/seq_play.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/seq_open.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'GTMAIN/gtmain_exit.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'crt/_exit.obj' 'crt/heap.obj' 'GTMAIN/gtmain_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/press/LIBPRESS.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTEND_US')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTEND/main.obj' 'GTEND/gtend_bss.obj' 'GTEND/exec_gtos.obj' 'GTEND/gtend_data_0.obj' 'GTEND/ending_pad_reset.obj' 'GTEND/ending_movie.obj' 'GTEND/gtend_data_1.obj' 'GTEND/ending_movie_update.obj' 'GTEND/ending.obj' 'GTEND/gtend_data_2.obj' 'GTEND/mdec_slice_init.obj' 'GTEND/movie_decode.obj' 'GTEND/mdec_slice_stop.obj' 'GTEND/credits_layout_build.obj' 'GTEND/gtend_data_3.obj' 'GTEND/credits_init.obj' 'GTEND/gtos_state_save.obj' 'common/exec_image.obj' 'GTEND/psx_exe_launch.obj' 'GTEND/inst_bank_load.obj' 'GTEND/movie.obj' 'GTEND/xa_poll_state.obj' 'GTEND/disp_init.obj' 'GTEND/cd_probe.obj' 'GTEND/disp_mode.obj' 'GTEND/font_init.obj' 'GTEND/disp_draw_ot.obj' 'GTEND/movie_ring.obj' 'GTEND/font_putc_mono.obj' 'GTEND/font_set_pos.obj' 'GTEND/font_draw_string_mono.obj' 'common/font_string_width.obj' 'GTEND/font_draw_string.obj' 'GTEND/add_flat_rect.obj' 'GTEND/skip_len8_records.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTEND/xa_ctrl.obj' 'GTEND/mdec_decode_bitstream.obj' 'GTEND/gtend_comm_0.obj' 'GTEND/gtend_comm_1.obj' 'GTEND/gtend_comm_2.obj' 'GTEND/gtend_comm_4.obj' 'GTEND/gtend_comm_6.obj' 'GTEND/gtend_comm_7.obj' 'GTEND/gtend_comm_8.obj' 'GTEND/gtend_comm_9.obj' 'GTEND/gtend_comm_11.obj' 'GTEND/gtend_comm_13.obj' 'GTEND/gtend_comm_14.obj' 'GTEND/gtend_comm_15.obj' 'GTEND/gtend_comm_16.obj' 'GTEND/gtend_comm_17.obj' 'GTEND/gtend_comm_22.obj' 'GTEND/ot_pool_setup.obj' 'GTEND/gtend_comm_24.obj' 'GTEND/gtend_comm_25.obj' 'GTEND/gtend_comm_26.obj' 'GTEND/gtend_comm_28.obj' 'GTEND/gtend_comm_30.obj' 'GTEND/gtend_comm_32.obj' 'GTEND/gtend_comm_33.obj' 'GTEND/gtend_comm_34.obj' 'GTEND/disp_clear_ot.obj' 'common/bcd_to_int.obj' 'GTEND/cd_cmd.obj' 'GTEND/ot_pool_assign_buffers.obj' 'GTEND/font_load_atlas.obj' 'common/disp_apply_envs.obj' 'GTEND/disp_reset_prim_buf.obj' 'GTEND/xa_callbacks.obj' 'common/xa_can_start.obj' 'GTEND/xa_play.obj' 'GTEND/font_emit_tpage.obj' 'GTEND/dir_lookup.obj' 'GTEND/gtend_data_4.obj' 'GTEND/dir_cached_lba.obj' 'GTEND/cd_is_idle.obj' 'common/cd_read_lz_stream.obj' 'common/gtzip_decompress.obj' 'GTEND/ot_pool_ops.obj' 'GTEND/cd_read.obj' 'GTEND/pad_vsync_init.obj' 'GTEND/gtend_data_5.obj' 'common/spu_set_cd_enable.obj' 'GTEND/pad_driver.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTEND/vsync_dispatch.obj' 'common/pad_buttons.obj' 'GTEND/pad_poll_actuator.obj' 'sound/sound_init.obj' 'sound/sound_update.obj' 'sound/sound_quit.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/voice_stop_all.obj' 'sound/spu_reverb_mode.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/voice_pan_table.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'lib/gpu/sys.obj' 'lib/gpu/ext.obj' 'lib/gpu/p00.obj' 'lib/gpu/p01.obj' 'crt/exit_gtend.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'GTMAIN/heap_largest_free.obj' 'common/heap_alloc.obj' 'common/heap_free.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'crt/rdata_pad.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/crt_memcmp.obj' 'crt/heap.obj' > "$2/includes.list"
            printf '%s\n' 'lib/press/LIBPRESS.LIB' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'BOOT_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'BOOT/boot_bss.obj' 'BOOT/gold_silver_entries.obj' 'BOOT/default_records.obj' 'BOOT/main.obj' 'BOOT/active_pad_reset.obj' 'BOOT/active_pad_find.obj' 'BOOT/active_pad_poll.obj' 'BOOT/active_pad_id.obj' 'BOOT/load_gtzip_tim.obj' 'BOOT/fullscreen_fill.obj' 'BOOT/splash_tiles.obj' 'BOOT/splash_fill_black.obj' 'BOOT/splash_page0.obj' 'BOOT/splash_page1.obj' 'BOOT/splash_draw.obj' 'BOOT/splash_vsync.obj' 'BOOT/region_screen.obj' 'BOOT/splash.obj' 'BOOT/splash_data.obj' 'BOOT/shuffle.obj' 'BOOT/cd_load_store.obj' 'common/exec_image.obj' 'BOOT/start_program.obj' 'common/gtzip_unpack.obj' 'common/load_tim.obj' 'BOOT/fill_quad.obj' 'BOOT/add_sprt.obj' 'BOOT/disp_mode.obj' 'BOOT/disp_set_mask.obj' 'common/disp_apply_envs.obj' 'BOOT/ot_prim_init.obj' 'BOOT/disp_ctrl.obj' 'BOOT/random_order.obj' 'BOOT/cd_file_query.obj' 'common/gtzip_decompress.obj' 'common/load_tim_block.obj' 'BOOT/disp_put_disp_env.obj' 'BOOT/ot_pool.obj' 'BOOT/timer_seed.obj' 'BOOT/lcg_next.obj' 'BOOT/cd_io.obj' 'BOOT/ot_pool_clear.obj' 'BOOT/disp_reset_prim_buf.obj' 'BOOT/ot_pool_draw.obj' 'BOOT/cd_reset_disc_state.obj' 'common/bcd_to_uint.obj' 'BOOT/cd_cmd.obj' 'BOOT/ot_pool_tail.obj' 'BOOT/pad_vsync.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'BOOT/vsync_add_hook.obj' 'common/pad_buttons.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'crt/heap.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getcwd.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTOS_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTOS/gtos_bss.obj' 'GTOS/sound_vsync.obj' 'GTOS/main_west.obj' 'GTOS/stop_system.obj' 'GTOS/start_demo_west.obj' 'GTOS/start_replay.obj' 'GTOS/get_part_name.obj' 'GTOS/part_count_stub_west.obj' 'GTOS/shell_stub_zero_us.obj' 'GTOS/on_ghost_loaded_noop.obj' 'GTOS/pad_input.obj' 'GTOS/fade_draw.obj' 'GTOS/opening_movie_flip_disp.obj' 'GTOS/intro_movie_hook_eu.obj' 'GTOS/opening_movie_vsync.obj' 'GTOS/vram_clear_screen.obj' 'GTOS/opening_movie.obj' 'GTOS/game_data_pack.obj' 'GTOS/replay_size.obj' 'GTOS/replay_copy_out.obj' 'GTOS/load_sfx_bank.obj' 'GTOS/decode_image.obj' 'GTOS/title_load_graphics.obj' 'GTOS/title_items.obj' 'GTOS/title_screen.obj' 'GTOS/replay_archive_load.obj' 'GTOS/auto_load_step_west.obj' 'GTOS/mc_auto_load_setup.obj' 'GTOS/auto_load_update_west.obj' 'GTOS/language_select_update_eu.obj' 'GTOS/language_select_enter.obj' 'GTOS/arcade_car_table.obj' 'GTOS/arcade_mode.obj' 'GTOS/shell_load_arcade2_assets.obj' 'GTOS/replay_dir.obj' 'GTOS/invoke_callback.obj' 'GTOS/strip_arcade_prefix.obj' 'GTOS/menu_push_screen.obj' 'GTOS/pack_gray_rgb.obj' 'GTOS/menu_pulse_accent_rgb.obj' 'GTOS/numeric_text.obj' 'GTOS/mc_call_draw_callback.obj' 'GTOS/mc_dialog_set_font.obj' 'GTOS/mc_dialog_draw_line.obj' 'GTOS/mc_dialog_draw_two_lines_west.obj' 'GTOS/mc_clear_save_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTOS/mc_disable_cancel.obj' 'GTOS/mc_prompt_input_eu.obj' 'GTOS/mc_screen_state_west.obj' 'GTOS/prompt_answer.obj' 'GTOS/mc_screen.obj' 'GTOS/mc_file_setup.obj' 'GTOS/mc_setup_west.obj' 'GTOS/mc_setup_current_replay_save.obj' 'GTOS/root_screen_child.obj' 'GTOS/shell_xa.obj' 'GTOS/root_screen.obj' 'GTOS/exit_screen_update.obj' 'GTOS/exit_screen.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTOS/menu_init.obj' 'GTOS/menu_run.obj' 'GTOS/draw_menu_background.obj' 'GTOS/player_car.obj' 'GTOS/carcade_loader_reset.obj' 'GTOS/carcade_read_maker_step.obj' 'GTOS/course_movie_frame.obj' 'GTOS/course_movie_control.obj' 'GTOS/movie_tick_us.obj' 'GTOS/course_movie_pause.obj' 'GTOS/machine_image.obj' 'GTOS/machine_bind_banner_slot.obj' 'GTOS/draw_car_stat_bars.obj' 'GTOS/draw_car_badge.obj' 'GTOS/machine_default_color.obj' 'GTOS/course_load_preview_tim.obj' 'GTOS/carcade_queue_player_load.obj' 'GTOS/carcade_poll_player_load.obj' 'GTOS/arcade_set_screen_colors.obj' 'GTOS/draw_color_swatch.obj' 'GTOS/arcade_xa_start.obj' 'GTOS/arcade_level.obj' 'GTOS/arcade_level_enter.obj' 'GTOS/maker_select_draw_us.obj' 'GTOS/maker_select_enter_west.obj' 'GTOS/machine_select_update.obj' 'GTOS/machine_select_draw.obj' 'GTOS/machine_select_enter.obj' 'GTOS/course_select_update.obj' 'GTOS/course_draw_record_row.obj' 'GTOS/course_select_enter.obj' 'GTOS/battle_2p_init_player_cars.obj' 'GTOS/battle_2p_maker_draw.obj' 'GTOS/battle_2p_select_draw.obj' 'GTOS/battle_2p_enter.obj' 'GTOS/battle_2p_return.obj' 'GTOS/car_model_relocate.obj' 'GTOS/car_display_render.obj' 'GTOS/option_clamp_value.obj' 'GTOS/option_screen_update.obj' 'GTOS/options_meter_bar_draw.obj' 'GTOS/option_draw_general_page.obj' 'GTOS/view_status.obj' 'GTOS/pad_config_title.obj' 'GTOS/option_draw_page.obj' 'GTOS/option_screen_draw.obj' 'GTOS/options_enter_us.obj' 'GTOS/replay_screen_update.obj' 'GTOS/draw_text_spaced.obj' 'GTOS/format_power.obj' 'GTOS/time_has_hours.obj' 'GTOS/draw_sprite.obj' 'common/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTOS/add_poly_f3.obj' 'GTOS/font_draw_text_spaced.obj' 'GTOS/choice_open_first.obj' 'GTOS/choice_draw.obj' 'GTOS/setting_delete_slot.obj' 'GTOS/setting_load_slot_us.obj' 'GTOS/setting_update_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTOS/setting_list_west.obj' 'GTOS/setting_save_list_draw.obj' 'GTOS/setting_name.obj' 'GTOS/setting_name_draw_us.obj' 'GTOS/name_input_buffer.obj' 'GTOS/load_replay.obj' 'GTOS/replay_usage_bar_draw.obj' 'GTOS/string_truncate_ellipsis_west.obj' 'GTOS/replay_item_draw_us.obj' 'GTOS/replay_item_prompt_draw.obj' 'GTOS/replay_list_build_us.obj' 'GTOS/replay_list_draw.obj' 'GTOS/replay_blocks_draw.obj' 'GTOS/replay_list_input.obj' 'GTOS/mc_edit_field.obj' 'GTOS/replay_name_input.obj' 'GTOS/mc_exit_delay_update.obj' 'GTOS/mc_exit_delay_draw.obj' 'GTOS/get_part_count.obj' 'GTOS/mc_exit_delay_enter.obj' 'GTOS/scroll_menu_reset.obj' 'GTOS/scroll_menu_draw.obj' 'GTOS/clear_information.obj' 'GTOS/clear_information_exit.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTOS/arcade_bonus_makers.obj' 'GTOS/menu_list_reset.obj' 'GTOS/menu_list_draw.obj' 'GTOS/negcon_bindings.obj' 'GTOS/pad_bind_actions.obj' 'GTOS/pad_config_input.obj' 'GTOS/int_math.obj' 'GTOS/negcon_steer_range.obj' 'GTOS/negcon_calib_enter.obj' 'GTOS/negcon_calib_update.obj' 'GTOS/gauge_scale_x.obj' 'GTOS/negcon_steer_gauge.obj' 'GTOS/negcon_draw_pedal_gauge.obj' 'GTOS/negcon_calib_draw.obj' 'GTOS/demo_replay_draw.obj' 'GTOS/part_mask.obj' 'GTOS/gtos_icon_table.obj' 'GTOS/part_masks.obj' 'GTOS/parts_check.obj' 'GTOS/tune_group_refresh_labels.obj' 'GTOS/tune_all_refresh_labels.obj' 'GTOS/tune_populate_part_slots.obj' 'GTOS/keyboard_state.obj' 'GTOS/keyboard_grid.obj' 'common/keyboard_draw.obj' 'GTOS/car_preview_draw.obj' 'GTOS/sound_play_sample_west.obj' 'GTOS/spu_set_cd_volume.obj' 'GTOS/system_data_init.obj' 'GTOS/stream_file_locate.obj' 'common/cd_load_file_retry.obj' 'GTOS/spu_state_save.obj' 'common/exec_image.obj' 'GTOS/exec_boot_image.obj' 'GTOS/add_draw_mode.obj' 'GTOS/add_rect_f4.obj' 'GTOS/ot_init_and_clear.obj' 'common/prim_buf_init.obj' 'GTOS/frame_loop.obj' 'GTOS/rng_next.obj' 'GTOS/movie_control.obj' 'GTOS/disc_check.obj' 'GTOS/cd_set_mode.obj' 'GTOS/sound_bank.obj' 'GTOS/mdec_vlc_decode.obj' 'common/disp_apply_envs.obj' 'GTOS/font_mono_putc.obj' 'common/font_set_pos.obj' 'GTOS/font_set_pitch_west.obj' 'GTOS/font_set_ot.obj' 'GTOS/gtos_mc_icons.obj' 'GTOS/bmp_font.obj' 'common/font_string_width.obj' 'GTOS/bmp_font_draw_string.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'common/load_tim.obj' 'GTOS/cd_pause.obj' 'GTOS/car_code_index.obj' 'GTOS/arc_unpack_entry.obj' 'GTOS/car_color_count.obj' 'GTOS/course_and_machine_eu.obj' 'GTOS/course_index.obj' 'GTOS/machine_name_us.obj' 'GTOS/load_texture_page.obj' 'GTOS/glyph_cache_flush.obj' 'GTOS/glyph_cache_set_rect.obj' 'GTOS/glyph_draw.obj' 'common/jis_to_sjis.obj' 'common/gtzip_decompress.obj' 'GTOS/xa_track.obj' 'GTOS/font_init.obj' 'common/add_sprite_prim.obj' 'GTOS/cd_find_file.obj' 'GTOS/cd_read_callbacks.obj' 'GTOS/cd_read_stop.obj' 'GTOS/format_lap_time.obj' 'common/draw_rect_outline.obj' 'common/model_relocate.obj' 'GTOS/model_set_relocate.obj' 'common/camera_build_frustum.obj' 'common/transform_init.obj' 'common/rotation_from_yxz.obj' 'common/rotate_vector_long.obj' 'GTOS/camera_build_view_rotation.obj' 'common/gt_trig_tables.obj' 'GTOS/set_camera.obj' 'GTOS/set_depth_cue.obj' 'GTOS/car_body_render.obj' 'GTOS/car_wheels_render.obj' 'GTOS/car_shadow_render.obj' 'GTOS/gtos_mode_strings.obj' 'GTOS/matrix_neg_y.obj' 'common/set_rot_matrix_neg_y.obj' 'GTOS/music_track_eu.obj' 'GTOS/add_draw_area.obj' 'GTOS/course_display_name_eu.obj' 'GTOS/car_display_name.obj' 'GTOS/add_line_f2.obj' 'GTOS/car_part_table.obj' 'GTOS/vec_sub.obj' 'GTOS/packed_skip.obj' 'GTOS/music_tracks.obj' 'GTOS/cd_load_file_sync.obj' 'common/ot_pool_init.obj' 'GTOS/disp_ot.obj' 'GTOS/movie_ring.obj' 'GTOS/mdec_slice_reset.obj' 'GTOS/xa_stream_set_mode.obj' 'GTOS/xa_set_loop.obj' 'GTOS/xa_stream_control.obj' 'common/bcd_to_int.obj' 'GTOS/int_to_bcd.obj' 'common/cd_send_cmd.obj' 'GTOS/env_get_sound_file.obj' 'common/disp_put_disp_env.obj' 'GTOS/font_state_draw_string.obj' 'GTOS/cd_read_sync.obj' 'GTOS/cd_lz77_stream.obj' 'common/cd_read_lz_stream.obj' 'common/load_tim_block.obj' 'GTOS/car_table_count.obj' 'GTOS/course_table_count.obj' 'GTOS/car_code_string_eu.obj' 'GTOS/course_code_string.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTOS/xa_stream_callbacks.obj' 'common/xa_can_start.obj' 'GTOS/xa_stream_start.obj' 'GTOS/font_upload_atlas.obj' 'GTOS/gtos_fonts_us.obj' 'GTOS/gtos_post_font3_us.obj' 'GTOS/iso_dir_walk.obj' 'GTOS/gtos_geom_table.obj' 'common/iso_find_dir_entry.obj' 'GTOS/cd_read_set_target.obj' 'GTOS/model_lod_square_dists.obj' 'common/camera_frustum.obj' 'common/matrix_to_rot.obj' 'GTOS/gtos_math_tables.obj' 'GTOS/matrix_ops.obj' 'common/copy_camera.obj' 'GTOS/gte_matrix.obj' 'GTOS/matrix_shift_left.obj' 'common/matrix_shift_right.obj' 'GTOS/gte_clip.obj' 'GTOS/frustum_test_points.obj' 'GTOS/matrix_mul_svec.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTOS/wheel_apply_aspect.obj' 'GTOS/wheel_mesh_render.obj' 'common/clip_poly_flat.obj' 'GTOS/ot_pool_clear_buf.obj' 'GTOS/disp_prim_buf.obj' 'GTOS/cd_set_sector_cb.obj' 'GTOS/music_track_key.obj' 'common/camera_build_horiz_planes.obj' 'common/fixed_asin.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'common/prim_buf_select.obj' 'GTOS/ot_pool_tail.obj' 'common/vec2_normalize_q12.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/pad_sys_init.obj' 'GTOS/vsync_list_init.obj' 'GTOS/gtos_after_math.obj' 'GTOS/mc_event_sw_ioe.obj' 'GTOS/vsync_cb_register.obj' 'common/spu_set_cd_enable.obj' 'GTOS/mc_events_close.obj' 'GTOS/pad_stop_west.obj' 'common/vsync_list_stop.obj' 'GTOS/vsync_cb_dispatch.obj' 'common/player_pad.obj' 'GTOS/pad_update.obj' 'GTOS/vsync_cb_unregister.obj' 'GTOS/calc_edc.obj' 'GTOS/mc_io.obj' 'GTOS/gtos_sound_data.obj' 'GTOS/mc_list_files.obj' 'GTOS/mc_read_blocks.obj' 'GTOS/mc_blocks.obj' 'common/mc_format_card.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTOS/bios_open_event.obj' 'common/pad_buttons.obj' 'GTOS/pad_act_update_port.obj' 'common/mc_port_to_channel.obj' 'GTOS/mc_event_consume.obj' 'common/mc_decode_event_status.obj' 'GTOS/mc_io_create_file.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/seq_set_master_volume.obj' 'sound/sound_init.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/spu_reverb_volume.obj' 'sound/sound_quit.obj' 'sound/seq_stop.obj' 'sound/seq_open.obj' 'sound/seq_play.obj' 'sound/seq_bank_relocate.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/seq_fade.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtos.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'crt/rdata_pad.obj' 'common/heap_alloc.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'common/heap_free.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_getcwd_default.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTOS/gtos_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMENU_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMENU/gtmenu_bss.obj' 'GTMENU/garage_unpack_ids.obj' 'GTMENU/startup.obj' 'GTMENU/hw_shutdown.obj' 'GTMENU/gtmenu_exit_to_exe_west.obj' 'GTMENU/main.obj' 'GTMENU/exit_and_save.obj' 'GTMENU/divdi3.obj' 'GTMENU/load_notices_dat.obj' 'GTMENU/angle_wrap.obj' 'GTMENU/cursor_snap.obj' 'GTMENU/cursor_move.obj' 'GTMENU/gtmenu_graphic_west.obj' 'GTMENU/item_list.obj' 'GTMENU/game_day_ctrl.obj' 'GTMENU/shop_lists.obj' 'GTMENU/sound_tick.obj' 'GTMENU/sound_apply_volume_options.obj' 'GTMENU/menu_audio.obj' 'GTMENU/bgm_change.obj' 'GTMENU/menu_bgm_vol.obj' 'GTMENU/menu_sfx.obj' 'GTMENU/gtmenu_run.obj' 'GTMENU/bgm_change_west.obj' 'GTMENU/save_state_access.obj' 'GTMENU/apply_loaded_save_us.obj' 'GTMENU/save_pack_buf.obj' 'GTMENU/car_db.obj' 'GTMENU/car_db_entry.obj' 'GTMENU/car_filter.obj' 'GTMENU/trade_select_car.obj' 'GTMENU/trade_buy.obj' 'GTMENU/trade_car_info.obj' 'GTMENU/trade_screen.obj' 'GTMENU/trade_state.obj' 'GTMENU/trade_set_page.obj' 'GTMENU/part_install.obj' 'GTMENU/gtmenu_bss_mid.obj' 'GTMENU/part_ownership.obj' 'GTMENU/page_table_lookup.obj' 'GTMENU/carinfo_overlay.obj' 'GTMENU/carinfo_close.obj' 'GTMENU/carinfo_command.obj' 'GTMENU/carinfo_viewport.obj' 'GTMENU/carinfo_more.obj' 'GTMENU/carinfo_offer.obj' 'GTMENU/dealer_list_prepare.obj' 'GTMENU/list_menu_draw_west.obj' 'GTMENU/garage_list_prep.obj' 'GTMENU/menu_img_open.obj' 'GTMENU/gtmenu_init.obj' 'GTMENU/submit_frame.obj' 'GTMENU/page_init.obj' 'GTMENU/press_button.obj' 'GTMENU/pal_letterbox.obj' 'GTMENU/page_widget_alloc.obj' 'GTMENU/load_files.obj' 'GTMENU/menu_resources.obj' 'GTMENU/ui_pulse_wave.obj' 'GTMENU/draw_text_in_box.obj' 'GTMENU/draw_text_centered.obj' 'GTMENU/vs_screen.obj' 'GTMENU/scroll_list_lifecycle.obj' 'GTMENU/scroll_list_draw_part_row.obj' 'GTMENU/scroll_list_draw.obj' 'GTMENU/menu_font_emit_tpage.obj' 'GTMENU/menu_font_draw_char.obj' 'GTMENU/menu_font_char_advance_us.obj' 'GTMENU/menu_font.obj' 'GTMENU/reset_save_load_slot_west.obj' 'GTMENU/darken_box.obj' 'GTMENU/draw_menu_page.obj' 'GTMENU/submit_front_ot.obj' 'GTMENU/mc_request_init.obj' 'GTMENU/save_checksum_ok.obj' 'GTMENU/upload_kanji_vram.obj' 'GTMENU/flush_menu_frames.obj' 'GTMENU/parts_shop_list.obj' 'GTMENU/dealer_list_draw.obj' 'GTMENU/racing_mod_shop.obj' 'GTMENU/put_on_part.obj' 'GTMENU/car_power_calc.obj' 'GTMENU/is_special_race_car.obj' 'GTMENU/alloc_primary_ot_buffers.obj' 'GTMENU/menu_ot_pools.obj' 'GTMENU/get_front_ot.obj' 'GTMENU/car_preview.obj' 'GTMENU/car_preview_draw.obj' 'GTMENU/car_preview_current_car.obj' 'GTMENU/car_spec.obj' 'GTMENU/unit_convert_west.obj' 'GTMENU/car_logo_reset.obj' 'GTMENU/load_car_logo_us.obj' 'GTMENU/menu_default_event.obj' 'GTMENU/carinfo_more_panel.obj' 'GTMENU/carinfo_more_open_west.obj' 'GTMENU/confirm_dialog.obj' 'GTMENU/confirm_open.obj' 'GTMENU/menu_command_dispatch.obj' 'GTMENU/pulse_box_reset.obj' 'GTMENU/menu_status_widgets.obj' 'GTMENU/resource_name_index.obj' 'GTMENU/init_menu_display.obj' 'GTMENU/input_init.obj' 'GTMENU/cursor_history_set.obj' 'GTMENU/open_menu_entry_page.obj' 'GTMENU/kanji_vram_cache.obj' 'GTMENU/menu_frame_step.obj' 'GTMENU/free_page_nodes.obj' 'GTMENU/free_page_anchors.obj' 'GTMENU/cursor_rects.obj' 'GTMENU/set_cursor_hit_pos_us.obj' 'GTMENU/cursor_pos_nav.obj' 'GTMENU/menu_resource_archive.obj' 'GTMENU/menu_icons.obj' 'GTMENU/menu_pad_ctrl.obj' 'GTMENU/set_game_mode.obj' 'GTMENU/add_draw_area.obj' 'GTMENU/selection_bar.obj' 'GTMENU/gtmenu_fonts.obj' 'GTMENU/draw_page_nodes.obj' 'GTMENU/page_layout.obj' 'GTMENU/page_background.obj' 'GTMENU/load_background_image.obj' 'GTMENU/load_and_draw_background_tim.obj' 'GTMENU/load_background_image_eu.obj' 'GTMENU/draw_background_tiles.obj' 'GTMENU/free_link_area_groups.obj' 'GTMENU/page_tag_parse.obj' 'GTMENU/parse_tag_body.obj' 'GTMENU/parse_tag_br.obj' 'GTMENU/parse_tag_table.obj' 'GTMENU/page_tag_table_parse.obj' 'GTMENU/append_page_text.obj' 'GTMENU/append_page_node.obj' 'GTMENU/cursor_visibility.obj' 'GTMENU/title_timeout.obj' 'GTMENU/used_sell_close.obj' 'GTMENU/carwash_draw.obj' 'GTMENU/carwash_open.obj' 'GTMENU/draw_kanji_text.obj' 'GTMENU/save_load_draw_choice.obj' 'GTMENU/save_load_draw_footer_us.obj' 'GTMENU/save_load_draw.obj' 'GTMENU/save_load_state_machine.obj' 'GTMENU/save_load_event.obj' 'GTMENU/race_info.obj' 'GTMENU/page_cursor_draw.obj' 'GTMENU/begin_page_anchor.obj' 'GTMENU/page_box_table.obj' 'GTMENU/append_page_anchor.obj' 'GTMENU/page_stream_bg.obj' 'GTMENU/page_break.obj' 'GTMENU/page_nodes.obj' 'GTMENU/cursor_save_bg.obj' 'GTMENU/text_align.obj' 'GTMENU/page_elements.obj' 'GTMENU/append_link_area_group.obj' 'GTMENU/page_link_rects.obj' 'GTMENU/append_page_link_rect.obj' 'GTMENU/measure_text_nodes.obj' 'GTMENU/measure_text_control.obj' 'GTMENU/build_transmission_spec.obj' 'GTMENU/build_gear_chart.obj' 'GTMENU/dyno_gear_chart.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMENU/dyno_curve.obj' 'sound/sound_init.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/seq_set_master_volume.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/spu_reverb_volume.obj' 'sound/sound_quit.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/seq_bank_relocate.obj' 'sound/seq_open.obj' 'sound/seq_play.obj' 'sound/seq_fade.obj' 'sound/seq_stop.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'GTMENU/cd_dir.obj' 'common/load_system_dat.obj' 'GTMENU/gtmenu_spu_state_load.obj' 'common/cd_load_file_retry.obj' 'GTMENU/gtmenu_spu_state_save.obj' 'common/exec_image.obj' 'GTMENU/exec_overlay_image.obj' 'GTMENU/upload_tim_default.obj' 'GTMENU/draw_end_screen_strips.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTMENU/find_carcode_index.obj' 'GTMENU/lookup_car_db_entry.obj' 'common/load_carinf_db.obj' 'GTMENU/car_parts_apply.obj' 'common/table_row.obj' 'GTMENU/car_part_lookup.obj' 'GTMENU/draw_filled_rect.obj' 'GTMENU/emit_draw_area_prim.obj' 'GTMENU/car_colors.obj' 'GTMENU/upload_tim_image.obj' 'common/glyph_cache_flush.obj' 'GTMENU/disp_draw_ot.obj' 'common/draw_rect_outline.obj' 'common/draw_line_f2.obj' 'GTMENU/tpage_prim.obj' 'GTMENU/disp_reset_ot.obj' 'common/prim_buf_init.obj' 'GTMENU/gtmenu_ot_insert.obj' 'GTMENU/car_file_set_base.obj' 'GTMENU/gtmenu_sincos.obj' 'GTMENU/car_file_slots.obj' 'common/camera_build_frustum.obj' 'common/transform_init.obj' 'common/rotation_from_yxz.obj' 'common/rotate_vector_long.obj' 'common/camera_build_view_rotation.obj' 'common/set_camera.obj' 'GTMENU/draw_car_3d.obj' 'GTOS/car_shadow_render.obj' 'common/set_rot_matrix_neg_y.obj' 'GTMENU/emit_sprt_prim.obj' 'GTMENU/format_lap_time_us.obj' 'GTMENU/disp_set_video_mode.obj' 'GTMENU/glyph_cache_init.obj' 'GTMENU/disp_begin_frame.obj' 'GTMENU/decompress_archive_entry.obj' 'GTMENU/upload_tim_block.obj' 'common/jis_to_sjis.obj' 'GTMENU/draw_glyph_16_us.obj' 'common/gtzip_decompress.obj' 'GTMENU/gtmenu_save_icon.obj' 'GTMENU/mdec_vlc_decode.obj' 'GTMENU/draw_convex_poly_f.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_expand_1bpp_4bpp.obj' 'GTMENU/cd_set_idle_callbacks.obj' 'GTMENU/cd_pause_stream.obj' 'common/packed_str_at.obj' 'GTMENU/cd_load.obj' 'GTMENU/display_loop.obj' 'GTMENU/cd_search_file.obj' 'common/cd_read_lz_stream.obj' 'GTMENU/get_carcode_count.obj' 'GTMENU/init_carinf_subtable.obj' 'GTMENU/ot_vsync.obj' 'common/disp_apply_envs.obj' 'GTMENU/gtmenu_ot_reset.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMENU/car_model_load.obj' 'common/camera_frustum.obj' 'common/matrix_to_rot.obj' 'GTMENU/matrix_ops.obj' 'common/copy_camera.obj' 'GTMENU/gte_matrix.obj' 'GTMENU/matrix_shift_left.obj' 'common/matrix_shift_right.obj' 'GTMENU/gte_light_matrix.obj' 'GTMENU/frustum_test_bbox.obj' 'GTMENU/gte_vector.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMENU/wheel_build_matrix.obj' 'GTMENU/gtmenu_meshes.obj' 'GTMENU/draw_car_wheel.obj' 'GTMENU/gtmenu_video_modes.obj' 'common/clip_poly_flat.obj' 'GTMENU/prim_buf_select_disp.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'common/kanji_nibble_aa_lut.obj' 'GTMENU/gtmenu_huff.obj' 'GTMENU/cd_status.obj' 'GTMENU/gtmenu_ot_last_tag.obj' 'common/disp_put_disp_env.obj' 'GTMENU/model_square_lod_dists.obj' 'common/camera_build_horiz_planes.obj' 'common/fixed_asin.obj' 'GTOS/clip_poly_ft.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMENU/gtmenu_math_tables.obj' 'GTMENU/prim_buf_switch.obj' 'common/bcd_to_uint.obj' 'GTMENU/cd_async_cmd.obj' 'common/vec2_normalize_q12.obj' 'GTMENU/pad_hw_init.obj' 'GTMENU/vsync_mgr_init.obj' 'GTMENU/pad_port_is_idle.obj' 'GTMENU/pad_hw_shutdown.obj' 'GTMENU/vsync_mgr_shutdown.obj' 'GTMENU/compute_state_checksum.obj' 'GTMENU/mc_driver.obj' 'GTMENU/pad_poll_all.obj' 'GTMENU/mc_create_save_file.obj' 'GTMENU/pad_raw.obj' 'GTMENU/mc_format_slot.obj' 'common/spu_set_transfer_mode.obj' 'common/spu_set_transfer_addr.obj' 'GTMENU/vsync_events.obj' 'common/mc_port_to_channel.obj' 'GTMENU/mc_poll_events.obj' 'common/mc_decode_event_status.obj' 'GTMENU/pad_poll_actuator.obj' 'common/pad_buttons.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'crt/exit_gtmenu.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'common/heap_free.obj' 'common/heap_alloc.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMENU/gtmenu_realloc.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_strcpy.obj' 'GTMENU/gtmenu_strcasecmp.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'GTMAIN/crt_atoi.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_merge_next.obj' 'common/heap_split_block.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/str_skip_token.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMENU/gtmenu_crt_buf.obj' 'GTMAIN/fmt_emit_hex.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/crt_getcwd.obj' 'crt/heap.obj' 'GTMENU/gtmenu_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/press/LIBPRESS.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTMAIN_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTMAIN/gtmain_bss.obj' 'GTMAIN/course_block_draw.obj' 'GTMAIN/course_block_draw_clipped.obj' 'GTMAIN/scene_mesh_draw.obj' 'GTMAIN/scene_mesh_draw_clipped.obj' 'GTMAIN/gtmain_entry.obj' 'GTMAIN/gtmain_audio_tick.obj' 'GTMAIN/init.obj' 'GTMAIN/gtmain_shutdown.obj' 'GTMAIN/sky_draw_mesh.obj' 'GTMAIN/sky_draw.obj' 'GTMAIN/sky_file_west.obj' 'GTMAIN/sky_flat_textures.obj' 'GTMAIN/camera_cycle_car.obj' 'GTMAIN/rotation_from_direction.obj' 'GTMAIN/course_camera.obj' 'GTMAIN/camera_path_sample.obj' 'GTMAIN/camera_fixed_presets.obj' 'GTMAIN/race_camera.obj' 'GTMAIN/camera_queries.obj' 'GTMAIN/car_spec_load.obj' 'GTMAIN/player_reset.obj' 'GTMAIN/opponent_lineup.obj' 'GTMAIN/car_color_group.obj' 'GTMAIN/opponent_qualify.obj' 'GTMAIN/car_loader_tables.obj' 'GTMAIN/race_param_index.obj' 'GTMAIN/race_entries.obj' 'GTMAIN/car_half_extents.obj' 'GTMAIN/race_grid_init.obj' 'GTMAIN/championship_points.obj' 'GTMAIN/race_cars_step.obj' 'GTMAIN/race_standings_draw.obj' 'GTMAIN/championship_standings_draw.obj' 'GTMAIN/car_camera_sort.obj' 'GTMAIN/car_render_lighting.obj' 'GTMAIN/car_model_draw.obj' 'GTMAIN/race_cars_draw.obj' 'GTMAIN/ghost_replay_update.obj' 'GTMAIN/course_car_lighting.obj' 'GTMAIN/replay_car_count_west.obj' 'GTMAIN/race_car_models_load.obj' 'GTMAIN/trophy_models_load.obj' 'GTMAIN/championship_theme.obj' 'GTMAIN/gt_event_record.obj' 'GTMAIN/championship_opponents.obj' 'GTMAIN/gt_event_records.obj' 'GTMAIN/race_credits_award.obj' 'GTMAIN/race_prize_award.obj' 'GTMAIN/championship_finish.obj' 'GTMAIN/championship_finish_update.obj' 'GTMAIN/speed_test_draw.obj' 'GTMAIN/free_run_records_load.obj' 'GTMAIN/speed_test_title.obj' 'GTMAIN/course_sectors.obj' 'GTMAIN/course_fog_lut.obj' 'GTMAIN/loaded_course_reset.obj' 'GTMAIN/gtmain_class_records.obj' 'GTMAIN/course_load.obj' 'GTMAIN/gtmain_crs_dbg_rdata.obj' 'GTMAIN/surface_polygon_find.obj' 'GTMAIN/course_blocks_draw.obj' 'GTMAIN/course_surface_query.obj' 'GTMAIN/arcade_opponents.obj' 'GTMAIN/arcade_finish.obj' 'GTMAIN/time_attack_finish.obj' 'GTMAIN/battle_finish.obj' 'GTMAIN/arcade_car_count.obj' 'GTMAIN/course_billboards_draw.obj' 'GTMAIN/draw_course_light_flares.obj' 'GTMAIN/course_block_matrix.obj' 'GTMAIN/course_block_lod_draw.obj' 'GTMAIN/font_page_load_west.obj' 'GTMAIN/race_session.obj' 'GTMAIN/course_2p_select.obj' 'GTMAIN/string_list_index.obj' 'GTMAIN/course_indices.obj' 'GTMAIN/arcade_session.obj' 'GTMAIN/car_dirt_level.obj' 'GTMAIN/championship_session.obj' 'GTMAIN/gtmain_course_keys_west.obj' 'GTMAIN/gt_mode_session.obj' 'GTMAIN/replay_session.obj' 'GTMAIN/session.obj' 'GTMAIN/loading_banner_draw.obj' 'GTMAIN/apply_volume_west.obj' 'GTMAIN/player_pad_axes_reset.obj' 'GTMAIN/description_text.obj' 'GTMAIN/description_panel.obj' 'GTMAIN/license_exam_ui.obj' 'GTMAIN/gtmain_license_tests_west.obj' 'GTMAIN/license_briefing.obj' 'GTMAIN/license_description.obj' 'GTMAIN/license_result_draw.obj' 'GTMAIN/license_record.obj' 'GTMAIN/blank_display.obj' 'GTMAIN/race_buffers.obj' 'GTMAIN/xa_track_restart.obj' 'GTMAIN/play_xa_track.obj' 'GTMAIN/pad_vibration_stop.obj' 'GTMAIN/race_stage_load.obj' 'GTMAIN/replay_header_init.obj' 'GTMAIN/replay_times_commit.obj' 'GTMAIN/race_finish.obj' 'GTMAIN/race_frame_loop.obj' 'GTMAIN/msg_dat.obj' 'GTMAIN/meter_point_rotate.obj' 'GTMAIN/hud_meter.obj' 'GTMAIN/hud_tacho_quad.obj' 'GTMAIN/pause_menu_noop_west.obj' 'GTMAIN/wheel_icon_tim.obj' 'GTMAIN/tire_temperature_color.obj' 'GTMAIN/save_replay_io.obj' 'GTMAIN/pad_connected.obj' 'GTMAIN/pause_menu_setup.obj' 'GTMAIN/pause_menu_init_eu.obj' 'GTMAIN/pause_menu_update.obj' 'GTMAIN/input_stream.obj' 'GTMAIN/lap_timing.obj' 'GTMAIN/gtmain_car_table.obj' 'GTMAIN/gtmain_selection.obj' 'GTMAIN/gtmain_race_tables.obj' 'GTMAIN/race_timers_update.obj' 'GTMAIN/quad_words_copy.obj' 'GTMAIN/tim_image_skip_load.obj' 'GTMAIN/smoke_effect_noop_west.obj' 'GTMAIN/smoke_billboards.obj' 'GTMAIN/draw_object_light_flares.obj' 'GTMAIN/course_objects_draw.obj' 'GTMAIN/course_data_skip_entries.obj' 'GTMAIN/center_text_entries.obj' 'GTMAIN/race_labels_west.obj' 'GTMAIN/race_result_headings.obj' 'GTMAIN/race_status_banner.obj' 'GTMAIN/race_position_us.obj' 'GTMAIN/lap_counter_draw.obj' 'GTMAIN/lap_record_banner.obj' 'GTMAIN/hud_overlays.obj' 'GTMAIN/mode_race_hud.obj' 'GTMAIN/race_banners.obj' 'GTMAIN/gtmain_menu_panel.obj' 'GTMAIN/gtmain_replay_panel.obj' 'GTMAIN/transmission_choice_update.obj' 'GTMAIN/tim_upload.obj' 'GTMAIN/tex_table_load_tims.obj' 'GTMAIN/race_sfx.obj' 'GTMAIN/car_engines.obj' 'GTMAIN/race_audio_banks.obj' 'GTMAIN/car_banks.obj' 'GTMAIN/result_screen_ctrl.obj' 'GTMAIN/result_draw_names.obj' 'GTMAIN/result_update.obj' 'GTMAIN/result_screen.obj' 'GTMAIN/vs_result_update.obj' 'GTMAIN/vs_result_draw.obj' 'GTMAIN/vs_result_init.obj' 'GTMAIN/speed_test_result.obj' 'GTMAIN/name_entry_draw_west.obj' 'GTMAIN/name_entry_init.obj' 'GTMAIN/400m_result.obj' 'GTMAIN/speed_test_time_result.obj' 'GTMAIN/max_speed_result.obj' 'GTMAIN/prize_screens.obj' 'GTOS/arcade_entry_unlocked.obj' 'GTMAIN/arcade_unlocks.obj' 'GTMAIN/menu_call_callback.obj' 'GTMAIN/strip_arcade_course_prefix.obj' 'GTMAIN/menu_stack_push.obj' 'GTOS/menu_slide_start.obj' 'GTMAIN/menu_slide_transition.obj' 'GTMAIN/menu_system_update.obj' 'GTMAIN/draw_west_label_if_enabled.obj' 'GTMAIN/draw_mixed_kanji_string.obj' 'GTMAIN/west_label_width.obj' 'GTMAIN/kanji_enable.obj' 'GTMAIN/fixed_number_text_width.obj' 'GTMAIN/draw_fixed_number_text.obj' 'GTMAIN/spin_quick_menu_car.obj' 'GTMAIN/race_menu_names.obj' 'GTMAIN/quick_menu_update.obj' 'GTMAIN/quick_menu_draw.obj' 'GTMAIN/race_grid_update.obj' 'GTMAIN/record_time.obj' 'GTMAIN/quick_menu_records.obj' 'GTMAIN/quick_menu_screens.obj' 'GTMAIN/quick_menu.obj' 'GTMAIN/race_hud_noop.obj' 'GTMAIN/tuning_screen_draw_noop_west.obj' 'GTMAIN/license_title_header.obj' 'GTMAIN/license_result.obj' 'GTMAIN/license_menu_update.obj' 'GTMAIN/draw_license_test_badge_eu.obj' 'GTMAIN/license_menu_draw.obj' 'GTMAIN/gtmain_license_screens.obj' 'GTMAIN/license_records_update.obj' 'GTMAIN/gtmain_west_license_records.obj' 'GTMAIN/pit_menu_assets.obj' 'GTMAIN/gtmain_west_pit_records.obj' 'GTMAIN/pit_menu.obj' 'GTMAIN/race_menu_root_update.obj' 'GTOS/menu_setup_ot_buffers.obj' 'GTMAIN/race_menu_loop_setup.obj' 'GTMAIN/race_menu_loop_setup_eu.obj' 'GTMAIN/menu_context_init.obj' 'GTMAIN/race_menu_run_loop_eu.obj' 'GTMAIN/draw_spaced_text.obj' 'GTMAIN/text_fixed_pitch.obj' 'GTOS/format_power.obj' 'GTMAIN/time_has_hours.obj' 'common/call_draw_callback.obj' 'GTOS/menu_draw_screen.obj' 'GTMAIN/draw_flat_triangle.obj' 'GTMAIN/scroll_menu_reset.obj' 'GTMAIN/scroll_menu_sync_previous.obj' 'GTMAIN/scroll_menu_height.obj' 'GTOS/scroll_menu_draw.obj' 'GTMAIN/draw_car_preview.obj' 'GTMAIN/keyboard_state_init.obj' 'GTMAIN/keyboard_ui.obj' 'GTMAIN/keyboard_text_field.obj' 'GTMAIN/keyboard_char_slots.obj' 'common/keyboard_draw.obj' 'GTMAIN/gtmain_frontend_text.obj' 'GTMAIN/machine_get.obj' 'GTMAIN/render_menu_model.obj' 'GTMAIN/relocate_prize_model_set.obj' 'GTOS/gtmain_car_display.obj' 'GTMAIN/mc_invoke_draw_callback.obj' 'GTMAIN/mc_text_style_west.obj' 'GTMAIN/mc_notice.obj' 'GTMAIN/mc_clear_work_buffer.obj' 'GTOS/mc_init_save_header.obj' 'GTMAIN/mc_cancel_flag.obj' 'GTMAIN/mc_choice_input.obj' 'GTMAIN/mc_state_machine.obj' 'GTOS/gtmain_front_icons.obj' 'GTMAIN/gtmain_part_icons.obj' 'GTMAIN/mc_choice_transition.obj' 'GTOS/mc_screen.obj' 'GTMAIN/mc_set_file.obj' 'GTMAIN/mc_game_data_file.obj' 'GTMAIN/mc_file_prepare.obj' 'GTMAIN/draw_record_row.obj' 'GTMAIN/tab_bar.obj' 'GTOS/menu_list_draw.obj' 'GTMAIN/setup_invoke_handler.obj' 'GTMAIN/setup_value_to_level.obj' 'GTMAIN/setup_suspension.obj' 'GTMAIN/setup_stabilizer_west.obj' 'GTMAIN/setup_brake.obj' 'GTMAIN/setup_part_dispatch.obj' 'GTMAIN/setting_save_gear_ratios.obj' 'GTMAIN/tune_write_downforce.obj' 'GTMAIN/tune_setting_read.obj' 'GTMAIN/tune_pit_menu.obj' 'GTMAIN/tune_file.obj' 'GTMAIN/tune_file_draw.obj' 'GTMAIN/tune_setup_page_us.obj' 'GTMAIN/tune_setup_input.obj' 'GTMAIN/tune_screen_draw.obj' 'GTMAIN/machine_status_init.obj' 'GTMAIN/tune_setup_page.obj' 'GTMAIN/tune_part_summary_input.obj' 'GTMAIN/tune_part_summary_draw.obj' 'GTMAIN/tune_part_list.obj' 'GTMAIN/tune_setting_input.obj' 'GTMAIN/tune_setting_ui.obj' 'GTOS/choice_draw.obj' 'GTMAIN/mc_setting_ops.obj' 'GTMAIN/mc_setting_slot_valid.obj' 'GTMAIN/mc_setting_load.obj' 'GTMAIN/mc_setting_set_edc.obj' 'GTMAIN/mc_setting_check_edc.obj' 'GTOS/setting_list_draw_status.obj' 'GTMAIN/mc_setting_list.obj' 'GTOS/setting_save_list_draw.obj' 'GTMAIN/mc_setting_name_init.obj' 'GTMAIN/setting_name_draw.obj' 'GTMAIN/mc_name_bufs.obj' 'GTOS/load_replay.obj' 'GTOS/gtmain_replay_usage_bar_draw.obj' 'GTOS/gtmain_string_truncate_ellipsis.obj' 'GTMAIN/mc_replay_entry_draw.obj' 'GTMAIN/replay_list_build.obj' 'GTMAIN/replay_blocks_ui.obj' 'GTOS/replay_blocks_draw.obj' 'GTMAIN/mc_replay_list.obj' 'GTMAIN/mc_name_keyboard_draw.obj' 'GTMAIN/mc_replay_name_input.obj' 'GTMAIN/replay_edc.obj' 'GTMAIN/tuning_update.obj' 'GTMAIN/tuning_screen_draw_noop.obj' 'GTMAIN/tuning_init.obj' 'GTOS/part_mask.obj' 'GTMAIN/part_masks.obj' 'GTMAIN/gtmain_tune_data.obj' 'GTMAIN/parts_check.obj' 'GTOS/gtmain_tune_apply.obj' 'GTMAIN/tune_part_groups_refresh.obj' 'GTOS/tune_populate_part_slots.obj' 'GTMAIN/tune_icon_menu_reset.obj' 'GTMAIN/chart_line_draw.obj' 'GTMAIN/chart_draw.obj' 'GTMAIN/dyno_bounds_update.obj' 'GTMAIN/setting_slider_reset.obj' 'GTMAIN/demo_replay_input.obj' 'GTMAIN/car_speed_limit.obj' 'GTMAIN/gtmain_race_setup.obj' 'GTMAIN/car_physics_reset.obj' 'GTMAIN/car_init.obj' 'GTMAIN/game_mode_settings.obj' 'GTMAIN/car_aero_pose.obj' 'GTMAIN/steer_scale_table.obj' 'GTMAIN/step_race_physics.obj' 'GTMAIN/pit_jack_lift_height.obj' 'GTMAIN/ai_lerp_by_speed.obj' 'GTMAIN/course_lines_init.obj' 'GTMAIN/course_line_pit_entry.obj' 'GTMAIN/course_line_toward_1.obj' 'GTMAIN/course_line_follow.obj' 'GTMAIN/ai_clamp_control.obj' 'GTMAIN/ai_sample_lookahead.obj' 'GTMAIN/ai_drive_race.obj' 'GTMAIN/race_progress.obj' 'GTMAIN/car_build_transmission.obj' 'GTMENU/build_gear_chart.obj' 'GTMAIN/tire_slip_physics.obj' 'GTMAIN/engine_calc_turbo_boost.obj' 'GTMAIN/engine_calc_boost_clamped.obj' 'GTMAIN/engine_torque_curve.obj' 'GTMAIN/build_euler_basis.obj' 'GTMAIN/wheel_contacts.obj' 'GTMAIN/solve_wheel_suspension.obj' 'GTMAIN/car_suspension.obj' 'GTMAIN/set_catchup_base_scale.obj' 'GTMAIN/catchup_params_init.obj' 'GTMAIN/battle_apply_catchup.obj' 'GTMAIN/battle_update_catchup_us.obj' 'GTMAIN/battle_update_catchup.obj' 'GTMAIN/ai_catchup.obj' 'GTMAIN/car_update_time_step.obj' 'GTMAIN/race_standings.obj' 'GTMAIN/car_apply_player_input.obj' 'GTMAIN/car_scale_step_delta.obj' 'GTMAIN/car_collision.obj' 'GTMAIN/car_engine_torque.obj' 'GTMAIN/curve_table_lookup.obj' 'GTMAIN/car_proximity.obj' 'common/clip_poly_flat.obj' 'GTOS/clip_poly_gouraud.obj' 'GTMAIN/spu_read_gtos_state.obj' 'common/load_system_dat.obj' 'GTMAIN/spu_write_gtos_state.obj' 'common/cd_load_file_retry.obj' 'common/exec_image.obj' 'GTMAIN/exec_overlay_from_stack.obj' 'GTMAIN/gte_mv_matrix.obj' 'GTOS/clip_poly_ft.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTOS/fixed_sqrt.obj' 'GTOS/vec3_lerp_q12.obj' 'common/rotation_from_yxz.obj' 'GTMAIN/angles_lerp.obj' 'common/rotate_vector_long.obj' 'common/camera_build_frustum.obj' 'common/camera_build_view_rotation.obj' 'GTMAIN/vector_subtract.obj' 'GTMAIN/short_vector_normalize.obj' 'GTMAIN/car_db_lookup.obj' 'GTMAIN/build_car_spec_from_parts.obj' 'GTMAIN/set_part_settings.obj' 'common/table_row.obj' 'GTMAIN/car_parts_owned.obj' 'common/gt_trig_tables.obj' 'common/load_carinf_db.obj' 'GTMAIN/car_name_by_index.obj' 'GTMAIN/skip_packed_entries.obj' 'BOOT/timer_seed.obj' 'GTMAIN/car_paint_colors.obj' 'GTMAIN/car_file.obj' 'GTMAIN/set_car_loader.obj' 'GTMAIN/clear_ots.obj' 'common/matrix_to_rot.obj' 'GTMAIN/font_draw_char.obj' 'common/font_set_pos.obj' 'GTMAIN/font_set_spacing_west.obj' 'GTMAIN/bmp_font.obj' 'common/font_string_width.obj' 'GTMAIN/font_print_string.obj' 'GTMAIN/format_race_time.obj' 'GTMAIN/gtmain_car_dbg_rdata.obj' 'GTOS/car_body_render.obj' 'GTMAIN/car_emit_clut_swap.obj' 'GTMAIN/wheel_apply_matrix.obj' 'GTOS/wheel_mesh_render.obj' 'GTMAIN/render_shadow_mesh.obj' 'GTMAIN/course_info_by_index.obj' 'GTMAIN/gtmain_meshes.obj' 'GTMAIN/set_car_model_bank.obj' 'GTMAIN/gtmain_atan_table.obj' 'GTMAIN/load_car_models.obj' 'GTMAIN/blend_color16.obj' 'GTMAIN/find_course_by_name.obj' 'GTMAIN/dot_long_short.obj' 'GTMAIN/lod_table_square_dists.obj' 'GTMAIN/course_code_by_index.obj' 'GTMAIN/course_name_by_index.obj' 'GTMAIN/course_archive_path.obj' 'GTMAIN/gte_load_matrix_neg_y.obj' 'GTMAIN/frustum_cull_points.obj' 'GTMAIN/font_load_gamefont_west.obj' 'GTMAIN/video_set_mode.obj' 'GTMAIN/xa_init_stream_sector.obj' 'GTMAIN/video_ot_last_tag.obj' 'GTMAIN/ot_init_buffers.obj' 'common/prim_buf_init.obj' 'GTMAIN/video_set_vsync_interval.obj' 'GTMAIN/video_set_bg_color.obj' 'GTMAIN/frame_loop.obj' 'GTMAIN/init_pad_config.obj' 'GTMAIN/gtmain_add_draw_area.obj' 'GTMAIN/draw_rect_poly.obj' 'GTMAIN/add_tpage_prim.obj' 'common/draw_line_f2.obj' 'common/draw_rect_outline.obj' 'common/glyph_cache_flush.obj' 'GTMAIN/video_apply_draw_env.obj' 'GTMAIN/ot_register.obj' 'GTMAIN/xa_stream_callbacks.obj' 'common/xa_can_start.obj' 'GTMAIN/xa_playback.obj' 'GTMAIN/xa_resume_if_active_west.obj' 'GTMAIN/xa_song_track.obj' 'GTOS/gtos_mc_icons.obj' 'GTMAIN/gtmain_octant.obj' 'GTMAIN/gtmain_fonts.obj' 'GTMAIN/xa_set_track.obj' 'GTMAIN/xa_start_track.obj' 'GTMAIN/cd_xa_stop.obj' 'GTMAIN/ot_clear_pool.obj' 'common/prim_buf_select.obj' 'GTMAIN/ot_draw.obj' 'GTMAIN/gtmain_matrix_mul.obj' 'GTMAIN/vector_add.obj' 'common/set_camera.obj' 'GTMAIN/tim_upload_block.obj' 'common/gtzip_unpack.obj' 'GTMAIN/tim_upload_image.obj' 'common/add_sprite_prim.obj' 'common/set_rot_matrix_neg_y.obj' 'GTMAIN/gte_matrix_scale.obj' 'GTMAIN/gtmain_matrix_shift_left.obj' 'GTMAIN/matrix_vector.obj' 'GTMAIN/sfx_play_entry.obj' 'GTMAIN/short_vector_dot.obj' 'common/vec2_normalize_q12.obj' 'GTMAIN/inst_bank_load.obj' 'GTMAIN/car_upload_texture.obj' 'GTMAIN/glyph_cache_reset.obj' 'GTMAIN/glyph_cache_draw_kanji_us.obj' 'GTMAIN/pack_decompress_entry.obj' 'GTMAIN/font_emit_tpage.obj' 'common/transform_init.obj' 'common/model_relocate.obj' 'GTMAIN/gtmain_post_font_data.obj' 'GTOS/model_set_relocate.obj' 'GTOS/car_wheels_render.obj' 'GTMAIN/gtmain_matrix_neg_y.obj' 'GTMAIN/glyph_cache_kanji.obj' 'common/gtzip_decompress.obj' 'GTMAIN/atan2_long.obj' 'common/packed_str_at.obj' 'GTMAIN/cd_file_load.obj' 'common/cd_read_lz_stream.obj' 'common/camera_frustum.obj' 'GTMAIN/car_count.obj' 'GTMAIN/carinf_manifest.obj' 'common/fixed_asin.obj' 'GTMAIN/font_render_string.obj' 'GTOS/model_draw_unclipped.obj' 'GTOS/model_draw_clipped.obj' 'GTMAIN/car_assign_asset_slots.obj' 'GTMAIN/car_archive_load_entry.obj' 'GTMAIN/course_count.obj' 'GTMAIN/font_upload_sheet.obj' 'GTMAIN/music_track_count.obj' 'GTMAIN/sky_or_music_file.obj' 'GTMAIN/ot_last_tag.obj' 'common/ot_pool_init.obj' 'GTMAIN/video_ot.obj' 'GTMAIN/ot_prim_video.obj' 'GTMAIN/cd_xa_track.obj' 'GTMAIN/font_set_spacing.obj' 'GTMAIN/xa_set_range.obj' 'BOOT/random_order.obj' 'GTMAIN/xa_request_stop.obj' 'common/copy_camera.obj' 'common/glyph_cache_lookup.obj' 'GTOS/glyph_rasterize_4bpp.obj' 'GTMAIN/model_relocate_tail.obj' 'GTMAIN/iso_dir_cache.obj' 'common/iso_find_dir_entry.obj' 'GTMAIN/cd_read.obj' 'GTMAIN/gtmain_math_tables.obj' 'GTMAIN/cd_read_cancel.obj' 'common/camera_build_horiz_planes.obj' 'GTMAIN/video_apply_envs.obj' 'common/bcd_to_uint.obj' 'GTMAIN/uint_to_bcd.obj' 'common/cd_send_cmd.obj' 'GTMAIN/music_track_name.obj' 'GTMAIN/cd_set_read_buffer.obj' 'GTMAIN/video_apply_disp_env.obj' 'GTMAIN/pad_init_direct.obj' 'GTMAIN/vsync_system.obj' 'GTMAIN/mc_close_events.obj' 'GTMAIN/pad_port_settled.obj' 'GTMAIN/pad_stop_com.obj' 'common/vsync_list_stop.obj' 'GTMAIN/pad_set_actuator.obj' 'common/player_pad.obj' 'GTMAIN/pad_update.obj' 'GTMAIN/mc_driver_core.obj' 'GTMAIN/crt_file_constants.obj' 'GTMAIN/mc_files.obj' 'common/mc_format_card.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTMAIN/vsync_list_dispatch.obj' 'GTMAIN/spu_set_cd_audio_enable.obj' 'GTMAIN/vsync_list_remove.obj' 'GTMAIN/open_enabled_event.obj' 'common/pad_buttons.obj' 'GTMAIN/player_pad_update_actuators.obj' 'common/mc_port_to_channel.obj' 'GTMAIN/mc_read_event_flags.obj' 'common/mc_decode_event_status.obj' 'GTMAIN/mc_create_file.obj' 'GTMAIN/crt_runtime_init.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strcat.obj' 'GTMAIN/crt_strcmp.obj' 'GTMAIN/crt_sprintf.obj' 'GTMAIN/crt_memmove.obj' 'GTMAIN/crt_atoi.obj' 'GTMAIN/crt_getenv_csv_field.obj' 'common/heap_init_region.obj' 'GTMAIN/crt_strlen.obj' 'common/heap_alloc.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'common/heap_free.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_env_init.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_vsprintf.obj' 'GTMAIN/str_skip_token.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_memcmp.obj' 'GTMAIN/gtmain_crt_data.obj' 'GTMAIN/crt_getcwd.obj' 'sound/engine_sound.obj' 'sound/sound_update.obj' 'sound/seq_update.obj' 'sound/sound_init.obj' 'sound/seq_init.obj' 'sound/spu_reverb_mode.obj' 'sound/sound_quit.obj' 'sound/spu_reverb_volume.obj' 'sound/voice_pan_volume.obj' 'sound/voice_pitch_table.obj' 'sound/seq_velocity_table.obj' 'sound/voice_pan_table.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_set_pitch.obj' 'sound/voice_set_volume.obj' 'sound/voice_play.obj' 'sound/voice_key_off.obj' 'sound/voice_release.obj' 'sound/voice_set_reverb.obj' 'sound/spu_dma_upload.obj' 'sound/inst_bank_relocate.obj' 'sound/voice_set_priority.obj' 'sound/seq_fade.obj' 'sound/seq_play.obj' 'sound/voice_stop_all.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/seq_open.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'GTMAIN/gtmain_exit.obj' 'crt/ctor_pad.obj' 'crt/libgcc2.obj' 'crt/_exit.obj' 'crt/heap.obj' 'GTMAIN/gtmain_bss_hi.obj' > "$2/includes.list"
            printf '%s\n' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gpu/LIBGPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/press/LIBPRESS.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        'GTEND_EU')
            printf '%s\n' 'start.obj' 'crt_start.obj' 'GTEND/main.obj' 'GTEND/gtend_bss.obj' 'GTEND/exec_gtos.obj' 'GTEND/gtend_data_0.obj' 'GTEND/ending_pad_reset.obj' 'GTEND/ending_movie.obj' 'GTEND/gtend_data_1.obj' 'GTEND/ending_movie_update.obj' 'GTEND/ending.obj' 'GTEND/gtend_data_2.obj' 'GTEND/mdec_slice_init.obj' 'GTEND/movie_decode.obj' 'GTEND/mdec_slice_stop.obj' 'GTEND/credits_layout_build.obj' 'GTEND/gtend_data_3.obj' 'GTEND/credits_init.obj' 'GTEND/gtos_state_save.obj' 'common/exec_image.obj' 'GTEND/psx_exe_launch.obj' 'GTEND/inst_bank_load.obj' 'GTEND/movie.obj' 'GTEND/xa_poll_state.obj' 'GTEND/disp_init.obj' 'GTEND/cd_probe.obj' 'GTEND/disp_mode.obj' 'GTEND/font_init.obj' 'GTEND/disp_draw_ot.obj' 'GTEND/movie_ring.obj' 'GTEND/font_putc_mono.obj' 'GTEND/font_set_pos.obj' 'GTEND/font_draw_string_mono.obj' 'common/font_string_width.obj' 'GTEND/font_draw_string.obj' 'GTEND/add_flat_rect.obj' 'GTEND/skip_len8_records.obj' 'common/archive_read_header.obj' 'common/archive_read_entry.obj' 'GTEND/xa_ctrl.obj' 'GTEND/mdec_decode_bitstream.obj' 'GTEND/gtend_comm_0.obj' 'GTEND/gtend_comm_1.obj' 'GTEND/gtend_comm_2.obj' 'GTEND/gtend_comm_4.obj' 'GTEND/gtend_comm_6.obj' 'GTEND/gtend_comm_7.obj' 'GTEND/gtend_comm_8.obj' 'GTEND/gtend_comm_9.obj' 'GTEND/gtend_comm_11.obj' 'GTEND/gtend_comm_13.obj' 'GTEND/gtend_comm_14.obj' 'GTEND/gtend_comm_15.obj' 'GTEND/gtend_comm_16.obj' 'GTEND/gtend_comm_17.obj' 'GTEND/gtend_comm_22.obj' 'GTEND/ot_pool_setup.obj' 'GTEND/gtend_comm_24.obj' 'GTEND/gtend_comm_25.obj' 'GTEND/gtend_comm_26.obj' 'GTEND/gtend_comm_28.obj' 'GTEND/gtend_comm_30.obj' 'GTEND/gtend_comm_32.obj' 'GTEND/gtend_comm_33.obj' 'GTEND/gtend_comm_34.obj' 'GTEND/disp_clear_ot.obj' 'common/bcd_to_int.obj' 'GTEND/cd_cmd.obj' 'GTEND/ot_pool_assign_buffers.obj' 'GTEND/font_load_atlas.obj' 'common/disp_apply_envs.obj' 'GTEND/disp_reset_prim_buf.obj' 'GTEND/xa_callbacks.obj' 'common/xa_can_start.obj' 'GTEND/xa_play.obj' 'GTEND/font_emit_tpage.obj' 'GTEND/dir_lookup.obj' 'GTEND/gtend_data_4.obj' 'GTEND/dir_cached_lba.obj' 'GTEND/cd_is_idle.obj' 'common/cd_read_lz_stream.obj' 'common/gtzip_decompress.obj' 'GTEND/ot_pool_ops.obj' 'GTEND/cd_read.obj' 'GTEND/pad_vsync_init.obj' 'GTEND/gtend_data_5.obj' 'common/spu_set_cd_enable.obj' 'GTEND/pad_driver.obj' 'common/spu_set_transfer_addr.obj' 'common/spu_set_transfer_mode.obj' 'GTEND/vsync_dispatch.obj' 'common/pad_buttons.obj' 'GTEND/pad_poll_actuator.obj' 'sound/sound_init.obj' 'sound/sound_update.obj' 'sound/sound_quit.obj' 'sound/inst_bank_relocate.obj' 'sound/spu_dma_upload.obj' 'sound/voice_pan_volume.obj' 'sound/voice_note_to_pitch.obj' 'sound/voice_play.obj' 'sound/voice_stop_all.obj' 'sound/spu_reverb_mode.obj' 'sound/voice_alloc.obj' 'sound/voice_start.obj' 'sound/voice_pitch_table.obj' 'sound/voice_pan_table.obj' 'lib/libpad/padportd.obj' 'lib/libpad/padentry.obj' 'lib/libpad/padmain.obj' 'lib/libpad/padseqd.obj' 'lib/libpad/padcmd.obj' 'lib/libpad/waitrc2.obj' 'lib/libpad/padif.obj' 'lib/gpu/sys.obj' 'lib/gpu/ext.obj' 'lib/gpu/p00.obj' 'lib/gpu/p01.obj' 'crt/exit_gtend.obj' 'crt/ctor_pad.obj' 'GTMAIN/crt_runtime_init.obj' 'common/heap_init_region.obj' 'GTMAIN/heap_largest_free.obj' 'common/heap_alloc.obj' 'common/heap_free.obj' 'GTMAIN/crt_memset.obj' 'GTMAIN/crt_memcpy.obj' 'GTMAIN/fmt_emit_string.obj' 'GTMAIN/fmt_emit_hex.obj' 'crt/rdata_pad.obj' 'GTMAIN/crt_strlen.obj' 'GTMAIN/path_is_separator.obj' 'GTMAIN/crt_strcpy.obj' 'GTMAIN/crt_strrchr.obj' 'GTMAIN/crt_strlcpy.obj' 'GTMAIN/crt_getenv.obj' 'GTMAIN/crt_strcmp.obj' 'crt/_exit.obj' 'GTMAIN/crt_env_init.obj' 'common/heap_split_block.obj' 'common/heap_merge_next.obj' 'GTMAIN/crt_getcwd_default.obj' 'GTMAIN/crt_env_find.obj' 'GTMAIN/crt_getcwd.obj' 'GTMAIN/crt_memcmp.obj' 'crt/heap.obj' > "$2/includes.list"
            printf '%s\n' 'lib/press/LIBPRESS.LIB' 'lib/card/LIBCARD.LIB' 'lib/cd/LIBCD.LIB' 'lib/spu/LIBSPU.LIB' 'lib/gte/LIBGTE.LIB' 'lib/etc/LIBETC.LIB' 'lib/api/LIBAPI.LIB' 'lib/c2/LIBC.LIB' > "$2/inclibs.list"
            ;;
        *) echo "error: no GNU link recipe for $1" >&2; return 1 ;;
    esac
}

gnu_link() {
    case "$3" in
        'BOOT') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'GTOS') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj l0.a o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o419.obj ;;
        'GTMENU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj l0.a o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o349.obj ;;
        'GTMAIN') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj l0.a o605.obj o606.obj o607.obj o608.obj o609.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o610.obj ;;
        'GTEND') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'BOOT_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'GTOS_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj l0.a o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o410.obj ;;
        'GTMENU_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj l0.a o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o364.obj ;;
        'GTMAIN_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj o605.obj l0.a o606.obj o607.obj o608.obj o609.obj o610.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o611.obj ;;
        'GTEND_US') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'BOOT_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
        'GTOS_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj l0.a o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o410.obj ;;
        'GTMENU_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj l0.a o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o364.obj ;;
        'GTMAIN_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj o146.obj o147.obj o148.obj o149.obj o150.obj o151.obj o152.obj o153.obj o154.obj o155.obj o156.obj o157.obj o158.obj o159.obj o160.obj o161.obj o162.obj o163.obj o164.obj o165.obj o166.obj o167.obj o168.obj o169.obj o170.obj o171.obj o172.obj o173.obj o174.obj o175.obj o176.obj o177.obj o178.obj o179.obj o180.obj o181.obj o182.obj o183.obj o184.obj o185.obj o186.obj o187.obj o188.obj o189.obj o190.obj o191.obj o192.obj o193.obj o194.obj o195.obj o196.obj o197.obj o198.obj o199.obj o200.obj o201.obj o202.obj o203.obj o204.obj o205.obj o206.obj o207.obj o208.obj o209.obj o210.obj o211.obj o212.obj o213.obj o214.obj o215.obj o216.obj o217.obj o218.obj o219.obj o220.obj o221.obj o222.obj o223.obj o224.obj o225.obj o226.obj o227.obj o228.obj o229.obj o230.obj o231.obj o232.obj o233.obj o234.obj o235.obj o236.obj o237.obj o238.obj o239.obj o240.obj o241.obj o242.obj o243.obj o244.obj o245.obj o246.obj o247.obj o248.obj o249.obj o250.obj o251.obj o252.obj o253.obj o254.obj o255.obj o256.obj o257.obj o258.obj o259.obj o260.obj o261.obj o262.obj o263.obj o264.obj o265.obj o266.obj o267.obj o268.obj o269.obj o270.obj o271.obj o272.obj o273.obj o274.obj o275.obj o276.obj o277.obj o278.obj o279.obj o280.obj o281.obj o282.obj o283.obj o284.obj o285.obj o286.obj o287.obj o288.obj o289.obj o290.obj o291.obj o292.obj o293.obj o294.obj o295.obj o296.obj o297.obj o298.obj o299.obj o300.obj o301.obj o302.obj o303.obj o304.obj o305.obj o306.obj o307.obj o308.obj o309.obj o310.obj o311.obj o312.obj o313.obj o314.obj o315.obj o316.obj o317.obj o318.obj o319.obj o320.obj o321.obj o322.obj o323.obj o324.obj o325.obj o326.obj o327.obj o328.obj o329.obj o330.obj o331.obj o332.obj o333.obj o334.obj o335.obj o336.obj o337.obj o338.obj o339.obj o340.obj o341.obj o342.obj o343.obj o344.obj o345.obj o346.obj o347.obj o348.obj o349.obj o350.obj o351.obj o352.obj o353.obj o354.obj o355.obj o356.obj o357.obj o358.obj o359.obj o360.obj o361.obj o362.obj o363.obj o364.obj o365.obj o366.obj o367.obj o368.obj o369.obj o370.obj o371.obj o372.obj o373.obj o374.obj o375.obj o376.obj o377.obj o378.obj o379.obj o380.obj o381.obj o382.obj o383.obj o384.obj o385.obj o386.obj o387.obj o388.obj o389.obj o390.obj o391.obj o392.obj o393.obj o394.obj o395.obj o396.obj o397.obj o398.obj o399.obj o400.obj o401.obj o402.obj o403.obj o404.obj o405.obj o406.obj o407.obj o408.obj o409.obj o410.obj o411.obj o412.obj o413.obj o414.obj o415.obj o416.obj o417.obj o418.obj o419.obj o420.obj o421.obj o422.obj o423.obj o424.obj o425.obj o426.obj o427.obj o428.obj o429.obj o430.obj o431.obj o432.obj o433.obj o434.obj o435.obj o436.obj o437.obj o438.obj o439.obj o440.obj o441.obj o442.obj o443.obj o444.obj o445.obj o446.obj o447.obj o448.obj o449.obj o450.obj o451.obj o452.obj o453.obj o454.obj o455.obj o456.obj o457.obj o458.obj o459.obj o460.obj o461.obj o462.obj o463.obj o464.obj o465.obj o466.obj o467.obj o468.obj o469.obj o470.obj o471.obj o472.obj o473.obj o474.obj o475.obj o476.obj o477.obj o478.obj o479.obj o480.obj o481.obj o482.obj o483.obj o484.obj o485.obj o486.obj o487.obj o488.obj o489.obj o490.obj o491.obj o492.obj o493.obj o494.obj o495.obj o496.obj o497.obj o498.obj o499.obj o500.obj o501.obj o502.obj o503.obj o504.obj o505.obj o506.obj o507.obj o508.obj o509.obj o510.obj o511.obj o512.obj o513.obj o514.obj o515.obj o516.obj o517.obj o518.obj o519.obj o520.obj o521.obj o522.obj o523.obj o524.obj o525.obj o526.obj o527.obj o528.obj o529.obj o530.obj o531.obj o532.obj o533.obj o534.obj o535.obj o536.obj o537.obj o538.obj o539.obj o540.obj o541.obj o542.obj o543.obj o544.obj o545.obj o546.obj o547.obj o548.obj o549.obj o550.obj o551.obj o552.obj o553.obj o554.obj o555.obj o556.obj o557.obj o558.obj o559.obj o560.obj o561.obj o562.obj o563.obj o564.obj o565.obj o566.obj o567.obj o568.obj o569.obj o570.obj o571.obj o572.obj o573.obj o574.obj o575.obj o576.obj o577.obj o578.obj o579.obj o580.obj o581.obj o582.obj o583.obj o584.obj o585.obj o586.obj o587.obj o588.obj o589.obj o590.obj o591.obj o592.obj o593.obj o594.obj o595.obj o596.obj o597.obj o598.obj o599.obj o600.obj o601.obj o602.obj o603.obj o604.obj o605.obj l0.a o606.obj o607.obj o608.obj o609.obj o610.obj l1.a l2.a l3.a l4.a l5.a l6.a l7.a l8.a o611.obj ;;
        'GTEND_EU') run_tool "$1" "$2" '-N' '-G' '0' '-Ttext' '0x80010000' '-e' '_start' -Map out.map -o out.ecoff o0.obj o1.obj o2.obj o3.obj o4.obj o5.obj o6.obj o7.obj o8.obj o9.obj o10.obj o11.obj o12.obj o13.obj o14.obj o15.obj o16.obj o17.obj o18.obj o19.obj o20.obj o21.obj o22.obj o23.obj o24.obj o25.obj o26.obj o27.obj o28.obj o29.obj o30.obj o31.obj o32.obj o33.obj o34.obj o35.obj o36.obj o37.obj o38.obj o39.obj o40.obj o41.obj o42.obj o43.obj o44.obj o45.obj o46.obj o47.obj o48.obj o49.obj o50.obj o51.obj o52.obj o53.obj o54.obj o55.obj o56.obj o57.obj o58.obj o59.obj o60.obj o61.obj o62.obj o63.obj o64.obj o65.obj o66.obj o67.obj o68.obj o69.obj o70.obj o71.obj o72.obj o73.obj o74.obj o75.obj o76.obj o77.obj o78.obj o79.obj o80.obj o81.obj o82.obj o83.obj o84.obj o85.obj o86.obj o87.obj o88.obj o89.obj o90.obj o91.obj o92.obj o93.obj o94.obj o95.obj o96.obj o97.obj o98.obj o99.obj o100.obj o101.obj o102.obj o103.obj o104.obj o105.obj o106.obj o107.obj o108.obj o109.obj o110.obj o111.obj o112.obj o113.obj o114.obj o115.obj o116.obj o117.obj o118.obj o119.obj o120.obj o121.obj o122.obj o123.obj o124.obj o125.obj o126.obj o127.obj o128.obj o129.obj o130.obj o131.obj o132.obj o133.obj o134.obj o135.obj o136.obj o137.obj o138.obj o139.obj o140.obj o141.obj o142.obj o143.obj o144.obj o145.obj l0.a l1.a l2.a l3.a l4.a l5.a l6.a l7.a ;;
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
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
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
        'src/BOOT/fill_quad.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/add_flat_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_block_matrix.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_fog_lut.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/draw_rect_outline.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_rect_poly.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/frustum_cull_points.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_record.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/parts_check.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tex_table_load_tims.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/confirm_open.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_filled_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/frustum_test_bbox.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/add_rect_f4.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/clip_poly_ft.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/clip_poly_gouraud.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/frustum_test_points.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/clip_poly_flat.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_banks.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_engines.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gt_event_record.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_link_area_group.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_page_anchor.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_page_link_rect.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/append_page_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/begin_page_anchor.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_menu_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/free_link_area_groups.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_ot_pools.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/free_page_anchors.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_menu_display.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/page_break.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_body.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/parse_tag_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/text_align.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_car_info.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_select_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/main.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/main_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/start_demo_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_block_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_block_draw_clipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_standings_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/render_shadow_mesh.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/scene_mesh_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/scene_mesh_draw_clipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sky_draw_mesh.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/draw_car_wheel.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/save_load_state_machine.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_shadow_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_draw_clipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/title_load_graphics.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/wheel_mesh_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_background_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -fforce-addr -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ending_movie.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/font_putc_mono.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/gtos_state_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/arcade_session.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_blocks_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/font_draw_char.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/glyph_cache_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gt_mode_session.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_car_models_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_preview_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_more_open_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/gtmenu_spu_state_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_sfx.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/font_mono_putc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/model_draw_unclipped.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_copy_out.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/spu_state_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O1 -fschedule-insns -fschedule-insns2 -frerun-cse-after-loop -fsigned-char -G0 -mmips-as'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/BOOT/splash_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/ending_movie_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/font_set_pos.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/mdec_decode_bitstream.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTEND/movie_decode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/arcade_car_count.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/arcade_opponents.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_grid_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/battle_apply_catchup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/battle_update_catchup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/bitmap_font_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/build_euler_basis.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_cycle_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_path_sample.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/camera_queries.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_camera_sort.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_color_group.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_file.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_half_extents.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_loader_tables.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_model_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/car_scale_step_delta.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/carinf_manifest.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/cd_read_cancel.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_finish_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_opponents.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_standings_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/championship_theme.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_part_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/chart_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_setting_ui.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_2p_select.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_archive_path.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_indices.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_line_toward_1.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/quick_menu_records.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/prize_screens.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/crt_file_constants.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/crt_getcwd.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/crt_strlcpy.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/demo_replay_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_car_preview.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_fixed_number_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_flat_triangle.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_kanji_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_license_test_badge_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_mixed_kanji_string.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_record_row.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_result.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_spaced_text.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/draw_west_label_if_enabled.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/vec2_normalize_q12.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/engine_calc_turbo_boost.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/format_race_time.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/game_mode_settings.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/ghost_replay_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_car_dbg_rdata.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_course_keys_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_crs_dbg_rdata.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_license_classes_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_license_tests_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_license_titles_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_post_font_data.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_race_result_labels_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_race_tables.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/gtmain_replay_course_names_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/inst_bank_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/keyboard_char_slots.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/keyboard_ui.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/lap_record_banner.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_description.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_records_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/machine_get.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/machine_status_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_notice.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_choice_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_file_prepare.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_game_data_file.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_game_data_setup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_replay_entry_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_replay_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_replay_name_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_setting_check_edc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_setting_ops.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_setting_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_setting_name_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_state_machine.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/menu_context_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/result_screen_ctrl.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/menu_slide_transition.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/menu_stack_push.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/menu_system_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/meter_point_rotate.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mode_race_hud.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/msg_dat.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/music_archive_path.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/speed_test_result.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/name_entry_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/part_masks.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pit_menu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/player_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/quick_menu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/quick_menu_screens.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/quick_menu_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_credits_award.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_finish.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_labels_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_menu_loop_setup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_menu_root_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_menu_run_loop_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_param_index.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/race_status_banner.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/render_menu_model.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_blocks_ui.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_blocks_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_edc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setting_slider_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_times_commit.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/result_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/rotation_from_direction.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/scroll_menu_sync_previous.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/session.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setup_part_dispatch.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setup_brake.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setup_front_stabilizer.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setup_invoke_handler.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_icon_menu_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setup_stabilizer_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setup_suspension.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/short_vector_normalize.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sky_file_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/sky_or_music_file.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/solve_wheel_suspension.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/steer_scale_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/strip_arcade_course_prefix.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/time_has_hours.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tire_temperature_color.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/transmission_choice_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_file_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_part_summary_draw_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_part_summary_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_pit_menu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_screen_draw_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_setting_read.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_setup_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_setup_page_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tune_write_downforce.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/tuning_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/vs_result_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/xa_song_track.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/car_db_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/carinfo_viewport.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/cursor_snap.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/divdi3.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/init_carinf_subtable.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/load_notices_dat.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/lookup_car_db_entry.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/mc_request_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/mdec_vlc_decode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/measure_text_control.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_char_advance_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_emit_tpage.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/menu_font_kern_advance.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/put_on_part.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/scroll_list_draw_part_row.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/sound_apply_volume_options.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/submit_frame.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/add_poly_f3.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/arcade_car_table.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/arcade_level.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/auto_load_step_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/battle_2p_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/battle_2p_init_player_cars.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/battle_2p_maker_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/battle_2p_select_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_preview_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/carcade_poll_player_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/carcade_read_maker_step.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/cd_read_stop.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/choice_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/choice_open_first.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/int_math.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/clear_information.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/course_draw_record_row.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/course_load_preview_tim.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/course_movie_frame.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/demo_replay_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/draw_car_badge.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/draw_car_stat_bars.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/draw_menu_background.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/draw_sprite.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/draw_text_spaced.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/exit_screen_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/font_draw_text_spaced.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/format_power.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/glyph_cache_flush.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_replay_usage_bar_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_scroll_menu_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_string_truncate_ellipsis.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtos_replay_list_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/indexed_font.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/keyboard_grid.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/keyboard_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/language_select_update_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/load_replay.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/machine_image.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/machine_select_enter.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/machine_select_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/maker_select_draw_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_choice_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_dialog_draw_line.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_dialog_draw_two_lines_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_draw_notice.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_draw_replay_blocks_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_exit_delay_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_game_data_setup.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_init_save_header.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_prompt_input_eu.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_screen_state_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_setup_current_replay_save.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_setup_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mdec_vlc_decode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/menu_draw_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/menu_init.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/menu_list_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/menu_pulse_accent_rgb.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/menu_slide_start.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/negcon_calib_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/negcon_calib_enter.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/negcon_steer_gauge.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/option_clamp_value.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/option_draw_general_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/option_screen_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/option_screen_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/options_meter_bar_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/pad_config_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/part_mask.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/part_masks.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/player_car.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_archive_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_blocks_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_dir.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_item_draw_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_item_prompt_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_list_input.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_screen_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_size.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/scroll_menu_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/scroll_menu_reset.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_delete_slot.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_list_draw_status.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_load_slot_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_name.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_save_list_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_update_edc.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/shell_load_arcade2_assets.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/string_truncate_ellipsis_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/time_has_hours.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/tune_populate_part_slots.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/common/spu_set_transfer_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/crt_start.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/mc_setting_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/pit_menu_assets.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/replay_list_build.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/result_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/setting_save_gear_ratios.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/car_display_render.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_car_display.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtmain_memory_card_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/gtos_mc_jp.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/machine_select_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/mc_screen.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/negcon_calib_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/option_draw_page.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/pad_bind_actions.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_list_build.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_list_build_us.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_list_west.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/setting_load_list.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/course_surface_query.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -fno-rerun-cse-after-loop -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_menu_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -fno-rerun-cse-after-loop -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/license_menu_update.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -fno-rerun-cse-after-loop -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/trophy_models_load.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -fno-rerun-cse-after-loop -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMENU/trade_state.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -mhard-float -fforce-addr -fno-rerun-cse-after-loop -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/build_car_spec_from_parts.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTMAIN/quick_menu_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/arcade_mode.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/GTOS/replay_list_draw.c')
            R_CC1="$TOOL_CC1_4"; R_CC1OS="$TOOLOS_CC1_4"; R_CFLAGS='-O2 -G0 -mmips-as -fsigned-char'; R_AS='gnu-as-2.8.1'; R_ASOS=gnu-as; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/engine_sound.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/inst_bank_relocate.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_bank_relocate.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_fade.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_open.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_play.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_set_master_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_stop.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/seq_update.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/sound_init.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/sound_quit.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/sound_update.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/spu_dma_upload.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/spu_reverb_mode.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/spu_reverb_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/voice_note_to_pitch.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/voice_pan_volume.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/voice_play.c')
            R_CC1="$TOOL_CC_5"; R_CC1OS=direct; R_CFLAGS='-non_shared -G 0 -O2 -mips1 -EL'; R_AS=""; R_ASOS=none; R_DIV=yes; R_PFLAG=yes
            return 0
            ;;
        'src/sound/voice_stop_all.c')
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
