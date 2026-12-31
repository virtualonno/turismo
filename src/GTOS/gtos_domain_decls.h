#ifndef GT_GTOS_DOMAIN_DECLS_H
#define GT_GTOS_DOMAIN_DECLS_H

#include <sys/types.h>
#include <libapi.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"
#include "frame_loop.h"

extern void glyph_draw(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size);
extern struct McEventSpec k_gtos_mc_event_specs[8];
extern void menu_init(FrameLoop *loop);


struct SettingData;
struct ScrollMenu;
struct SettingListBuffer;
extern int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade);
extern int auto_load_enter(void);
extern int auto_load_update(void);
extern int car_display_name(int index);
extern int car_table_count(void);
extern void course_movie_restart(void);
extern int course_table_count(void);
extern char *format_lap_time(char *dst, unsigned int time_ms);
extern unsigned short g_gtos_course_movie_vram_xy_jp[];
extern int language_select_draw(unsigned int *ot, int x, int y, int fb_y, int fade);
extern int language_select_enter(void);
extern void language_select_load(void);
extern int language_select_update(void);
extern int machine_name(int car);
void mc_enter_state(int state);
extern void mc_setting_delete(struct SettingData *, int);
extern void mc_setup_replay_save(int, int, int, int, int, int, int, int, void (*)(void), void (*)(int, int, int, int));
extern void movie_vlc_then_decode(int x, int y);
extern int replay_archive_load_by_name(int replay, char *name, int output);
extern void replay_blocks_init(char *, int);
void replay_list_draw(int ot, int x, int y, int state, int fade, int replay_op, int show_size);
extern void replay_name_open(void);
void scroll_menu_set_selected(struct ScrollMenu *menu, int selected);
extern void setting_name_open(char *, int);
int setting_save_list_build(struct SettingListBuffer *buf);
extern char *strip_arcade_prefix(char *str);

#endif
