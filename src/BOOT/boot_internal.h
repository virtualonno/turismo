#ifndef BOOT_INTERNAL_H
#define BOOT_INTERNAL_H

/* Globals and routines the boot program's units share with one another. */

#include "cd/cd_decls.h"
#include "system/gtos_state.h"
#include "graphics/ordering_table.h"
#include "pad_bindings.h"
#include "input/player_pad.h"

extern int g_boot_active_pad_port;
extern unsigned char g_boot_cd_disc_type;
extern unsigned char g_boot_cd_err_code;
extern unsigned char g_boot_cd_init_phase;
extern unsigned char g_boot_cd_intr_status;
extern unsigned char g_boot_cd_io_state;
extern int g_boot_cd_lba;
extern unsigned char g_boot_cd_pending_cmd;
extern char *g_boot_cd_read_dst;
extern unsigned int g_boot_cd_read_rem;
extern int g_boot_cd_result;
extern int (*g_boot_cd_sector_cb)(void);
extern int g_boot_cd_setmode_param;
extern GtosSpuStateBuf g_boot_gtos_state;
extern char g_boot_ot_buf[0x100];
extern struct OtPool g_boot_ot_pool_state;
extern unsigned int g_boot_pad_mgr_state[25];
extern int g_boot_prim_buf_base[2];
extern unsigned int *g_boot_prim_buf_cur;
extern int g_boot_prim_buf_size;
extern int g_boot_session_vsync_ticks;
extern int g_boot_splash_frame_timer;
extern int g_boot_splash_stage_idx;
extern int g_boot_vsync_inited;
extern unsigned int k_boot_splash_main_gtzip[];
extern unsigned int k_boot_splash_sub_gtzip[];
extern char k_boot_splash_eu_warning_gtzip[];

struct OtNode;

int active_pad_find(void);
unsigned int *add_dr_tpage(unsigned int *ot, unsigned short tpage);
unsigned int *add_fill_quad(unsigned int *ot, unsigned int *rect, unsigned int color);
int add_fullscreen_fill(unsigned int *ot, int color);
unsigned int *add_sprt(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);
unsigned int bcd_to_uint(unsigned int bcd);
int boot_ot_insert(struct OtNode *node);
int cd_handle_error_boot(int intr, int status);
void cd_idle_sync_cb(unsigned char intr, int *result);
int cd_is_idle(void);
void cd_issue_cmd(int com, int param);
int cd_pause_to_seek_boot(void);
int cd_pause_to_stop_boot(void);
void cd_read_lba(int lba);
int cd_read_sector_default_boot(void);
void cd_read_start(unsigned char *buf, int lba, int size);
void cd_reset_disc_state(void);
int cd_seek_sector_boot(void);
int cd_set_idle(void);
int cd_set_read_buf(char *buf, int len);
int cd_set_sector_handler(int handler);
int cd_state_can_read_boot(int state);
void disp_apply_envs(void);
void disp_begin_frame(int buf_sel);
void disp_draw_ot(int back);
void disp_put_disp_env(int use_back);
void disp_put_draw_env(int use_back);
void disp_reset_graph(void);
void disp_reset_prim_buf(int back);
void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b);
void disp_set_mask(int on);
void disp_set_mode(int flags);
void disp_set_vsync(int vsync_mode);
void disp_swap_buffers(int wait);
void disp_wait_vsync(void);
void draw_splash_page0(int xy, unsigned int rgb);
void draw_splash_page1(int xy, unsigned int rgb);
void draw_splash_tiles(unsigned int *ot, int xy, unsigned int uv, int tpage_base, unsigned int rgb);
void init_default_records(SaveRecords *board);
void init_gtos_state_tables(void);
int iso_dir_cache_lookup(char *dir_path);
unsigned char *iso_dir_find_entry(char *name, int is_dir, unsigned char *dir);
void iso_dir_reset(void);
void iso_dir_start(void);
void load_gtzip_tim(int clut_xy, int image_xy, GtZip *zip);
void load_tim(unsigned char *tim, int clut_xy, int clut_wh, int image_xy, int image_wh, int image_first);
void ot_clear_disp(int buffer_select);
void ot_init(int ot0, int ot1, int len);
void ot_pool_clear(int idx);
void ot_pool_draw(int pool_idx);
void ot_pool_init(unsigned long *ot0, unsigned long *ot1, unsigned int limit);
void ot_pool_layout(void);
unsigned char *pad_get_packet(unsigned int port_slot);
void pad_shutdown(void);
void prim_buf_init(char *pool0, char *pool1, int size);
void prim_buf_reset(int idx);
void show_boot_splash(void);
void splash_crossfade(int (*stage)(int, int), int (*next)(int, int), int level);
void splash_draw(void);
int splash_fill_black(void);
int splash_is_done(void);
void splash_update(void);
int splash_vsync(void);
int spu_set_transfer_addr(int addr);
void start_program(char *src);
unsigned int state_checksum(unsigned char *data, unsigned int size);
unsigned int uint_to_bcd(unsigned int value);
int vsync_init(int mode);
int vsync_shutdown(void);

#endif
