#ifndef GTEND_INTERNAL_H
#define GTEND_INTERNAL_H
#include "gt_config.h"

#include "font/font_glyph.h"
#include "graphics/graphics_decls.h"
#include "input/pad_mgr.h"
#include "system/gtos_state.h"
#include "cd/cd_decls.h"

typedef struct {
    int type;
    const char *text;
} CreditSourceEntry;

/* Shared program globals. */
extern unsigned char cd_intr;
extern int (*cd_ready_hook)();
extern int credits_fade;
extern int credits_phase;
extern int dir_lba;
extern char *dir_path_next;
extern void *dir_root_buf;
extern GlyphInfo font0_glyphs[];
extern unsigned int *font0_kerns[];
extern GlyphInfo font1_glyphs[];
extern unsigned int *font1_kerns[];
extern GlyphInfo font2_glyphs[];
extern unsigned int *font2_kerns[];
extern GlyphInfo font3_glyphs[];
extern unsigned int *font3_kerns[];
extern short g_gtend_cd_audio_volume;
extern unsigned char g_gtend_cd_cmd_state;
extern unsigned char g_gtend_cd_disc_type;
extern unsigned char g_gtend_cd_error_code;
extern int g_gtend_cd_last_result;
extern unsigned char g_gtend_cd_mode_param[];
extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_probe_mode_arg;
extern unsigned char g_gtend_cd_probe_phase;
extern unsigned char g_gtend_cd_toc_track_bcd;
extern char *g_gtend_cd_read_dst_ptr;
extern int g_gtend_cd_read_lba;
extern unsigned int g_gtend_cd_read_remain;
extern int (*g_gtend_cd_sector_callback)(void);
extern unsigned char g_cd_lz_abort;
extern int g_gtend_credits_item_count;
extern int g_gtend_credits_total_height;
extern int g_gtend_ending_done;
extern BitmapFontState g_gtend_font;
extern int g_gtend_global_vsync_ticks;
extern int g_gtend_gpu_pkt_buf_size;
extern int g_gtend_gpu_pkt_bufs_buf[];
extern char g_gtend_iso_cached_path[];
extern unsigned char g_gtend_iso_dir_sector_buf[];
extern GtosSpuStateBuf g_gtend_gtos_state;
extern char g_gtend_movie_play[];  /* [0] playing, [1] frames until start */
extern void *g_gtend_movie_ring_bufs[4];
extern void *g_gtend_movie_rl_buf;
extern char *g_gtend_movie_slice_buf;
extern int g_gtend_movie_vsync;
extern int g_gtend_music_file_lba;
extern char g_gtend_pad_dma_bufs[];
extern PadMgr g_gtend_pad_mgr_buf;
extern unsigned char g_gtend_pad_packets[][64];
extern unsigned int *g_gtend_prim_buf_cur;
extern int g_gtend_session_vsync_ticks;
extern int g_sfx_master_volume;
extern int g_sound_initialized;
#if GT_LOCALE_WEST
extern int g_gtend_stream_dat_lba;
#endif
extern unsigned char g_gtend_xa_cd_mode;
extern int g_gtend_xa_current_lba;
extern int g_gtend_xa_end_lba;
extern unsigned char g_gtend_xa_filter_channel;
extern unsigned char g_gtend_xa_filter_file;
extern short g_gtend_xa_loop_flag;
extern int g_gtend_xa_sector_mask;
extern int g_gtend_xa_start_lba;
extern char g_system_dat_buf[];
extern unsigned char k_gtend_bin_to_bcd_table[];
extern unsigned char k_gtend_cd_probe_loc;
extern char k_gtend_credits_gfx_blob[];
extern CreditSourceEntry k_gtend_credits_source_table[];
extern int k_gtend_exec_stack_addr;
extern unsigned int k_gtend_mdec_vlc_table[];

/* Shared program routines. */
struct MdecSlice;
struct VoiceDesc;

unsigned int *add_flat_rect(unsigned int *ot, unsigned int *rect, unsigned int color);
void add_textured_rect(unsigned int *ot, unsigned int xy, unsigned int wh, unsigned short uv0,
                       unsigned int duv, unsigned int tpage, unsigned int clut, unsigned int color);
int bcd_to_int(unsigned int bcd);
void cd_disk_error(unsigned char intr, int status);
int cd_file_load(char *name, int buf, unsigned int src_len, unsigned int out_len);
int cd_file_load_retry(char *name, int buf, unsigned int src_len, unsigned int out_len);
void cd_idle_sync_callback(unsigned char intr, int *result);
int cd_is_idle(void);
void cd_issue_cmd(int com, int param);
int cd_read_lz_stream(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len);
void cd_on_shell_open(void);
int cd_poll_disc_ready(void);
void cd_read_async(unsigned char *dst, int lba, int size);
int cd_read_can_start(int cmd_state);
int cd_read_default_sector_cb(void);
int cd_read_disk_error(int intr, int status);
int cd_read_finish_idle(void);
int cd_read_seek(void);
CdSectorCb cd_set_sector_cb(CdSectorCb callback);
void cd_read_start_lba(int lba);
int cd_read_stop_to_idle(void);
int cd_read_stop_to_reseek(void);
int cd_read_sync(unsigned char *dst, int lba, unsigned int size);
int cd_read_wait(void);
void cd_ready_callback(unsigned char intr, int *result);
void cd_retry_hook_noop(void);
int cd_set_ready_hook(int hook);
void cd_set_speed_mode(unsigned char mode);
void cd_sync_callback(unsigned char intr, int *result);
void clear_screen(void);
void credits_layout_build(void);
int credits_remaining_scroll(void);
void credits_reset(void);
int dir_cached_lba(char *path);
void dir_lookup_reset(void);
void dir_lookup_start(void);
void disp_apply_envs(void);
void disp_begin_frame(int buf_sel);
void disp_clear_ot(int which);
void disp_draw_ot(int back);
void disp_put_disp_env(int use_back);
void disp_put_draw_env(int use_back);
void disp_reset_envs(void);
void disp_reset_prim_buf(int back);
void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b);
void disp_set_mode(int flags);
void disp_set_vsync_mode(int mode);
void disp_swap_buffers(int wait);
void disp_wait_vsync(void);
void ending_draw(void);
int ending_is_done(void);
void ending_load_inst_bank(void);
void ending_movie_begin(void);
void ending_movie_init(void);
void ending_movie_open(int movie);
int ending_movie_ready_frame(void);
void ending_movie_update(void);
int ending_pad_read(void);
void ending_pad_reset(void);
void ending_run(void);
void ending_update(void);
void event_disable_close(int event_desc);
int event_open_enable(int desc, int spec, int mode, int func);
void exec_gtos(void);
void font_begin_ot(unsigned int *ot);
void font_draw_string(unsigned int *ot, int x, int y, char *s);
unsigned int *font_emit_tpage(unsigned short *font, unsigned int *ot);
void font_init_alias(int page);
int font_string_width(int font, char *str);
int font_putc_mono(int ch);
void font_render_string(BitmapFontState *fs, unsigned int *ot, int x, int y, char *s);
void font_select(int font);
void font_set_color(unsigned int rgb);
void font_set_pos(int x, int y);
void font_set_prim_flags(int flags);
int get_music_file_path_gtend(void);
int get_sound_archive_path(void);
unsigned int gtos_state_checksum(const unsigned char *buf, unsigned int len);
unsigned int int_to_bcd(unsigned int number);
void mdec_decode_bitstream(unsigned short *in_hdr, unsigned short *out);
void mdec_slice_init(struct MdecSlice *slice);
int movie_cd_ready_hook(void);
void movie_close(void);
void movie_decode_and_kick(int x, int y);
void movie_detach_callbacks(void);
int movie_poll_status(void);
void movie_set_sectors(int first, int count);
void movie_set_slice_buffers(int buf0, int buf1);
void movie_start(void);
void music_file_locate(void);
void ot_pool_assign_buffers(void);
void ot_pool_clear(int idx);
void ot_pool_draw(int pool_idx);
void ot_pool_init(unsigned long *ot0, unsigned long *ot1, unsigned int limit);
void ot_pool_setup(unsigned long *ot0, unsigned long *ot1, unsigned int limit);
unsigned long *ot_pool_tail(int idx);
unsigned char *pad_get_raw_packet(unsigned int port_slot);
void pad_init(void);
void pad_shutdown(void);
int pad_update(void);
void prim_buf_init(char *pool0, char *pool1, int size);
void prim_buf_select(int idx);
int psx_exe_launch(int image);
char *skip_len8_records(char *p, int count);
char *skip_len8_u16_records(char *p, int count);
struct VolPair;
void voice_pan_volume(struct VolPair *dst, int vol, int pan);
unsigned short voice_note_to_pitch(int note, int base);
void sound_init(void);
void sound_quit(void);
void sound_update(void);
void spu_dma_upload(int addr, unsigned char *data, unsigned long size);
void spu_set_reverb_enable(int on);
int spu_set_reverb_mode(int mode, ...);
void spu_set_cd_enable(int en);
void spu_set_cd_vol_shift(int shift);
int spu_set_transfer_addr(int addr);
void stream_dat_locate(void);
void stream_dat_select_movie(int movie);
int system_dat_music_count_gtend(void);
void voice_play(signed char *handle, struct VoiceDesc *param);
void vsync_list_dispatch_gtend(void);
int vsync_list_shutdown(void);
void wait_one_second(void);
int xa_check_end(void *loc);
int xa_finish_idle(void);
void xa_set_cd_callbacks(void);
int xa_pause_to_idle(void);
int xa_pause_to_restart(void);
void xa_play(void);
int cd_check_xa_status(int advance_state);
void xa_request_stop(void);
void xa_set_cd_mode(int mode);
void xa_set_filter(int file, int chan);
void xa_set_loop(int enable);
void xa_set_sector_range(int start, int end, int mask);
int xa_send_filter(void);

extern VideoModeInfo k_gtend_display_mode_table[];

#endif
