#ifndef GT_UI_DECLS_H
#define GT_UI_DECLS_H

#include "gt_config.h"
#include "graphics/texture_sprite.h"

struct ScrollMenu;
typedef struct MenuListItem {
    unsigned char flags;
    TextureSprite *sprite;
    int arg;
} MenuListItem;
typedef enum MenuPulseChannel {
    PULSE_CH_R = 0,
    PULSE_CH_G = 1,
    PULSE_CH_B = 2
} MenuPulseChannel;

extern void draw_menu_background(int ot, int x, int y, int r, int g, int b);
extern int scroll_menu_total_height(const struct ScrollMenu *menu);
/* The low six flag bits select the drawing mode. Bit 6 disables selection. */
/* RGB channel selectors passed to menu_pulse_channel(). */
int menu_gray_color(int level);
int menu_palette_color(int index, int level);
int menu_pulse_channel(int channel, int scale);
extern void menu_draw_frame(void);
extern int menu_is_exiting(void);
extern int menu_update_frame(void);
extern int invoke_callback(int (*fn)(void));
extern void menu_setup_ot_buffers(void);
extern const char menu_escape_debug[20];


struct KbState;
void draw_time(int ot, int x, int y, unsigned char *str);
extern char k_osk_end_key_str[4];
void keyboard_draw(int ot, struct KbState *edit, int x, int y, int shade);
void load_as_replay(char *data, int unused_size);
extern void mc_prepare_replay_save(int replay_size, int replay_op, int car_id, int course, int run_mode, int exec_mode, int mode_detail, int best_time, int vsync_func, int draw_func);
int menu_screen_noop(void);
extern int replay_load_list_input(void *input, void *unused_dir);
extern void setting_list_draw_row(int ot, int x, int y, int brightness, int slot, int dim, int highlight, int alternate);
extern void setting_list_draw_status(int ot, int x, int y, int status);

#if GT_LOCALE_JP
extern unsigned short g_gtmain_ui_font_clut_id;
#endif
extern int g_gtmain_active_draw_buf_idx;

#endif
